#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <time.h>

#include "outputui/ui_helpers.h"
#include "outputui/weather_static.h"
#include "cJSON.h"

// 全局缓存一份天气字符串，供 UI 显示使用
// 前面会加上时间(年/月/日/时/分)，所以长度适当增大
static char g_weather_text[128] = "2025/01/01/00/00 广州 多云 25℃";

// 最近一次从 HTTP 响应头解析到的时间字符串（Date 头），格式：YYYY/MM/DD/HH/MM
static char g_time_from_http[32] = {0};

// 未来三天的预报文本：索引 0=今天 1=明天 2=后天
// 直接拼好用于 UI 显示的字符串，格式类似："01-05 周一 多云 6/16℃ 东风"
static char g_future_text[3][96] = {{0}};

// 当前城市索引：0-广州 1-上海 2-北京（需与下拉框顺序保持一致）
static int g_city_index = 0;

// 与 roller 选项保持一致的城市 URL 编码参数（用于 HTTP 请求）
static const char *g_city_param_list[] = {
    "%E5%B9%BF%E5%B7%9E", // 广州
    "%E4%B8%8A%E6%B5%B7", // 上海
    "%E5%8C%97%E4%BA%AC"  // 北京
};

static const char *weekday_from_ymd(int y, int m, int d)
{
    static const char *wstr[] = {"周日", "周一", "周二", "周三", "周四", "周五", "周六"};
    if(y < 1970 || m < 1 || m > 12 || d < 1 || d > 31) return "";
    struct tm t;
    memset(&t, 0, sizeof(t));
    t.tm_year = y - 1900;
    t.tm_mon  = m - 1;
    t.tm_mday = d;
    if(mktime(&t) == (time_t)-1) return "";
    int w = t.tm_wday;
    if(w < 0 || w > 6) return "";
    return wstr[w];
}

// 将三字符英文月份转换为数字 1-12（失败返回 0）
static int month_str_to_int(const char *mon)
{
    if(!mon) return 0;
    if(strcmp(mon, "Jan") == 0) return 1;
    if(strcmp(mon, "Feb") == 0) return 2;
    if(strcmp(mon, "Mar") == 0) return 3;
    if(strcmp(mon, "Apr") == 0) return 4;
    if(strcmp(mon, "May") == 0) return 5;
    if(strcmp(mon, "Jun") == 0) return 6;
    if(strcmp(mon, "Jul") == 0) return 7;
    if(strcmp(mon, "Aug") == 0) return 8;
    if(strcmp(mon, "Sep") == 0) return 9;
    if(strcmp(mon, "Oct") == 0) return 10;
    if(strcmp(mon, "Nov") == 0) return 11;
    if(strcmp(mon, "Dec") == 0) return 12;
    return 0;
}

const char * ui_get_weather_text_runtime(void)
{
    return g_weather_text;
}

// 给 UI 使用：获取今天/明天/后天的预报文本
// day_index: 0=今天 1=明天 2=后天
const char * weather_get_future_text(int day_index)
{
    if(day_index < 0 || day_index >= 3) return "";
    if(g_future_text[day_index][0] == '\0') return "";
    return g_future_text[day_index];
}

// 由 UI 调用：切换城市索引并刷新一次天气
void weather_set_city_index(int index)
{
    if(index < 0 || index >= (int)(sizeof(g_city_param_list) / sizeof(g_city_param_list[0]))) {
        return;
    }

    g_city_index = index;

    // 重新从 HTTP 获取一次天气数据
    weather_update_from_http();
}

// 根据当前时间和天气信息，构造最终显示字符串
static void build_weather_display_text(const char *city_str,
                                       const char *weather_str,
                                       const char *temp_str)
{
    if(!city_str) city_str = "";
    if(!weather_str) weather_str = "";
    if(!temp_str) temp_str = "";

    char time_buf[32] = {0};

    // 优先使用 HTTP 响应头中的 Date 时间，避免板子本地时钟错误导致年份是 2015
    if(g_time_from_http[0] != '\0') {
        strncpy(time_buf, g_time_from_http, sizeof(time_buf) - 1);
        time_buf[sizeof(time_buf) - 1] = '\0';
    } else {
        // 兜底：还是使用本地时间（可能不准确，但总比空好）
        time_t now = time(NULL);
        struct tm *t = gmtime(&now);
        if(t) {
            snprintf(time_buf, sizeof(time_buf), "%04d/%02d/%02d/%02d/%02d",
                     t->tm_year + 1900,
                     t->tm_mon + 1,
                     t->tm_mday,
                     t->tm_hour,
                     t->tm_min);
        } else {
            snprintf(time_buf, sizeof(time_buf), "0000/00/00/00/00");
        }
    }

    // 按“广州 晴 15℃”这种格式生成顶端天气文本
    snprintf(g_weather_text, sizeof(g_weather_text), "%s %s %s℃",
             city_str,
             weather_str,
             temp_str);
}

// 从聚合数据 simpleWeather/query 接口获取天气 JSON
static int fetch_weather_json(char *buf, size_t buf_size)
{
    if(buf == NULL || buf_size == 0) return -1;

    printf("[weather] fetch_weather_json start\n");

    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(socket_fd < 0) return -1;

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    // 直接使用固定 IP，绕过 DNS 解析问题
    // apis.juhe.cn 当前解析得到的 IP: 203.107.54.210
    server_addr.sin_addr.s_addr = inet_addr("203.107.54.210");
    server_addr.sin_port = htons(80);

    if(connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("[weather] connect failed");
        close(socket_fd);
        return -1;
    }

    // 使用聚合数据天气接口：根据城市查询天气（实时）
    // 文档：http://apis.juhe.cn/simpleWeather/query
    // 城市从 g_city_param_list[g_city_index] 中获取，已做 URL 编码
    const char *city_param = g_city_param_list[g_city_index];
    char request[256] = {0};
    snprintf(request, sizeof(request),
             "GET /simpleWeather/query?city=%s&key=81e99a2848416bd6bba0e510fcd17412 HTTP/1.1\r\n"
             "Host: apis.juhe.cn\r\n"
             "Connection: close\r\n\r\n",
             city_param);

    if(send(socket_fd, request, strlen(request), 0) < 0) {
        perror("[weather] send failed");
        close(socket_fd);
        return -1;
    }

    ssize_t n = recv(socket_fd, buf, buf_size - 1, 0);
    if(n <= 0) {
        perror("[weather] recv failed or no data");
        close(socket_fd);
        return -1;
    }
    buf[n] = '\0';

    close(socket_fd);
    return 0;
}

static const char *find_http_body(const char *response)
{
    const char *p = strstr(response, "\r\n\r\n");
    if(!p) return NULL;
    return p + 4;
}

// 从 HTTP 响应头中解析 Date 字段，保存到 g_time_from_http（格式：YYYY/MM/DD/HH/MM）
static void update_time_from_http_header(const char *response)
{
    if(!response) return;

    const char *hdr_end = strstr(response, "\r\n\r\n");
    if(!hdr_end) return;

    const char *p = strstr(response, "Date: ");
    if(!p || p > hdr_end) return;
    p += 6; // 跳过 "Date: "

    // Date 典型格式: "Mon, 05 Jan 2026 07:45:12 GMT"
    char wk[4] = {0};
    char mon[4] = {0};
    int day = 0, year = 0, hour = 0, min = 0, sec = 0;

    if(sscanf(p, "%3s, %d %3s %d %d:%d:%d", wk, &day, mon, &year, &hour, &min, &sec) != 7) {
        return;
    }

    int month = month_str_to_int(mon);
    if(month <= 0) return;

    snprintf(g_time_from_http, sizeof(g_time_from_http), "%04d/%02d/%02d/%02d/%02d",
             year, month, day, hour, min);
}

// 简单从原始 JSON 字符串中提取 "key":"value" 形式的字段
static int extract_json_string_field(const char *json, const char *key,
                                     char *out, size_t out_size)
{
    if(!json || !key || !out || out_size == 0) return -1;

    char pattern[32] = {0};
    snprintf(pattern, sizeof(pattern), "\"%s\":\"", key); // 生成形如 "city":"

    const char *p = strstr(json, pattern);
    if(!p) return -1;
    p += strlen(pattern);

    const char *q = strchr(p, '"');
    if(!q) return -1;

    size_t len = (size_t)(q - p);
    if(len >= out_size) len = out_size - 1;

    memcpy(out, p, len);
    out[len] = '\0';
    return 0;
}

void weather_update_from_http(void)
{
    char response[1024 * 8] = {0};
    int fetch_ok = (fetch_weather_json(response, sizeof(response)) == 0);

    if(fetch_ok) {
        // 先尝试从响应头中解析当前时间
        memset(g_time_from_http, 0, sizeof(g_time_from_http));
        update_time_from_http_header(response);

        const char *body = find_http_body(response);
        if(body) {
            cJSON *root = cJSON_Parse(body);
            if(root) {
                cJSON *result = cJSON_GetObjectItem(root, "result");
                if(result) {
                    cJSON *city = cJSON_GetObjectItem(result, "city");
                    cJSON *realtime = cJSON_GetObjectItem(result, "realtime");
                    if(city && realtime) {
                        cJSON *temperature = cJSON_GetObjectItem(realtime, "temperature");
                        cJSON *weather = cJSON_GetObjectItem(realtime, "info");
                        const char *city_str = city->valuestring ? city->valuestring : "";
                        const char *weather_str = weather && weather->valuestring ? weather->valuestring : "";
                        const char *temp_str = temperature && temperature->valuestring ? temperature->valuestring : "";

                        build_weather_display_text(city_str, weather_str, temp_str);

                        memset(g_future_text, 0, sizeof(g_future_text));
                        cJSON *future = cJSON_GetObjectItem(result, "future");
                        if(future) {
                            for(int i = 0; i < 3; i++) {
                                cJSON *item = cJSON_GetArrayItem(future, i);
                                if(!item) continue;
                                cJSON *f_date   = cJSON_GetObjectItem(item, "date");
                                cJSON *f_weather = cJSON_GetObjectItem(item, "weather");
                                cJSON *f_temp   = cJSON_GetObjectItem(item, "temperature");
                                cJSON *f_direct = cJSON_GetObjectItem(item, "direct");

                                const char *sd = f_date && f_date->valuestring ? f_date->valuestring : "";
                                const char *swth = f_weather && f_weather->valuestring ? f_weather->valuestring : "";
                                const char *st = f_temp && f_temp->valuestring ? f_temp->valuestring : "";
                                const char *sdirect = f_direct && f_direct->valuestring ? f_direct->valuestring : "";

                                char date_short[16] = {0};
                                const char *sd_use = sd;
                                if(sd && strlen(sd) >= 10 && sd[4] == '-' && sd[7] == '-') {
                                    snprintf(date_short, sizeof(date_short), "%.2s-%.2s", sd + 5, sd + 8);
                                    sd_use = date_short;
                                }

                                snprintf(g_future_text[i], sizeof(g_future_text[i]), "%s %s %s %s",
                                         sd_use,
                                         swth,
                                         st,
                                         sdirect);
                            }
                        }

                        printf("[weather] live update city=%s\n", city_str);
                        cJSON_Delete(root);
                        return;
                    }
                }
                cJSON_Delete(root);
            }
        }
    }

    // fallback: 静态数据
    if(g_city_index < 0 || g_city_index >= (int)STATIC_WEATHER_COUNT) {
        printf("[weather] invalid city index %d\n", g_city_index);
        return;
    }

    const static_weather_t *entry = &g_static_weather_table[g_city_index];
    build_weather_display_text(entry->city, entry->now ? entry->now : "", "");
    memset(g_future_text, 0, sizeof(g_future_text));
    for(int i = 0; i < 3; i++) {
        if(entry->future[i]) snprintf(g_future_text[i], sizeof(g_future_text[i]), "%s", entry->future[i]);
    }
    printf("[weather] static update city=%s\n", entry->city);
}
