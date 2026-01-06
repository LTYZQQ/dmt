#include "light_mqtt.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdarg.h>

#include "base/MQTTAsync.h"
#include "cJSON.h"

// 引入 ui.h，内部已经包含了 lvgl 类型定义和 ui_light.h
#include "ui.h"

// 由 UI 层实现：根据云端或本地命令结果刷新灯图标
void ui_light_apply_state_from_cloud(int light_index, int on);

//==================== MQTT 基本配置（来自 quickStartC） ====================

// 为避免开发板上 DNS 解析失败，这里直接使用你提供的云端 IP
// 原域名: e84c5db617.st1.iotda-device.cn-south-1.myhuaweicloud.com
static const char *g_uri      = "tcp://116.205.178.237:1883";
static const int   g_port     = 1883;
static const char *g_username = "6954816bc00ccb6d4b2fbacd_Light001";
static const char *g_password = "1cf2986852c7d12fac7165195f8e2db32fa96fa3a8a8ae76f8e2d2841ba36786";
static const char *g_clientId = "6954816bc00ccb6d4b2fbacd_Light001_0_0_2025123108";

static int g_qos              = 1;

// 记录 4 盏灯当前状态（0 关，1 开），同时用于上报属性
static unsigned char g_light_status[4] = {0};

//==================== MQTT 客户端与线程控制 ====================

static MQTTAsync client = NULL;
static MQTTAsync_connectOptions conn_opts = MQTTAsync_connectOptions_initializer;

static pthread_t g_mqtt_thread;
static int       g_thread_running     = 0; // 线程 while 循环标志
static int       g_mqtt_connected     = 0; // 是否连接成功

//==================== 工具函数 ====================

// 拼接 MQTT 主题字符串，调用者需要 free 返回值
static char *combine_strings(int count, ...)
{
    va_list args;
    int     i;
    size_t  total = 0;

    va_start(args, count);
    for(i = 0; i < count; i++) {
        const char *s = va_arg(args, const char *);
        if(s) total += strlen(s);
    }
    va_end(args);

    char *res = (char *)malloc(total + 1);
    if(!res) return NULL;

    va_start(args, count);
    size_t pos = 0;
    for(i = 0; i < count; i++) {
        const char *s = va_arg(args, const char *);
        if(s) {
            size_t len = strlen(s);
            memcpy(res + pos, s, len);
            pos += len;
        }
    }
    va_end(args);

    res[pos] = '\0';
    return res;
}

//==================== MQTT 回调 ====================

static void mqtt_connect_success(void *context, MQTTAsync_successData *response)
{
    (void)context;
    (void)response;
    g_mqtt_connected = 1;
    printf("[light_mqtt] connect success.\n");

    // 连接成功后订阅命令下行主题，便于通过云端控制灯
    char *cmd_topic = combine_strings(3, "$oc/devices/", g_username, "/sys/commands/#");
    if(cmd_topic) {
        MQTTAsync_responseOptions opts = MQTTAsync_responseOptions_initializer;
        int qos                         = 1;
        int ret = MQTTAsync_subscribe(client, cmd_topic, qos, &opts);
        if(ret != MQTTASYNC_SUCCESS) {
            printf("[light_mqtt] subscribe failed, ret=%d, topic=%s\n", ret, cmd_topic);
        } else {
            printf("[light_mqtt] subscribe ok, topic=%s\n", cmd_topic);
        }
        free(cmd_topic);
    }
}

static void mqtt_connect_failure(void *context, MQTTAsync_failureData *response)
{
    (void)context;
    g_mqtt_connected = 0;
    printf("[light_mqtt] connect failed, code=%d, message=%s\n",
           response ? response->code : -1,
           (response && response->message) ? response->message : "");
}

static void mqtt_connection_lost(void *context, char *cause)
{
    (void)context;
    g_mqtt_connected = 0;
    printf("[light_mqtt] connection lost, cause=%s\n", cause ? cause : "");
}

// 最多打印一次驱动缺失，避免刷屏
static int log_led_missing_once(void)
{
    static int logged = 0;
    if(!logged) {
        printf("[light_mqtt] /dev/led_drv not found, skip local toggle.\n");
        logged = 1;
    }
    return -1;
}

// 尝试写 /dev/led_drv；无设备时静默跳过
static int write_led_drv(int light_index, int on)
{
    char buf[2] = {0};
    buf[0]      = on ? 1 : 0;
    buf[1]      = (char)(light_index + 6); // 与 quickStartC 驱动协议保持一致

    int fd = open("/dev/led_drv", O_RDWR);
    if(fd < 0) {
        return log_led_missing_once();
    }
    (void)write(fd, buf, sizeof(buf));
    close(fd);
    return 0;
}

// 云端下发命令时触发：按 quickStartC 逻辑控制 /dev/led_drv，并刷新 UI
static int mqtt_message_arrive(void *context, char *topicName, int topicLen, MQTTAsync_message *message)
{
    (void)context;
    (void)topicLen;

    printf("[light_mqtt] message arrive, topic=%s, payload=%s\n",
           topicName ? topicName : "",
           message && message->payload ? (char *)message->payload : "");

    if(!message || !message->payload) {
        return 1;
    }

    cJSON *root = cJSON_Parse((char *)message->payload);
    if(!root) {
        printf("[light_mqtt] cJSON_Parse failed.\n");
        return 1;
    }

    cJSON *service_id   = cJSON_GetObjectItem(root, "service_id");
    cJSON *command_name = cJSON_GetObjectItem(root, "command_name");
    cJSON *paras        = cJSON_GetObjectItem(root, "paras");
    cJSON *value        = paras ? cJSON_GetObjectItem(paras, "value") : NULL;

    if(!service_id || !command_name || !value) {
        cJSON_Delete(root);
        return 1;
    }

    int light_index = value->valueint; // 1~4
    if(light_index < 1 || light_index > 4) {
        cJSON_Delete(root);
        return 1;
    }

    int on = 0;
    if(strcmp(command_name->valuestring, "Light_ON") == 0) {
        on = 1;
    } else if(strcmp(command_name->valuestring, "Light_OFF") == 0) {
        on = 0;
    } else {
        cJSON_Delete(root);
        return 1;
    }

    /* 尝试本地驱动，缺失时不报错，只更新状态和 UI */
    (void)write_led_drv(light_index, on);
    g_light_status[light_index - 1] = (unsigned char)on;

    // 根据云端命令结果刷新 UI 图标
    ui_light_apply_state_from_cloud(light_index, on ? 1 : 0);

    cJSON_Delete(root);
    return 1; // 必须返回非 0，避免消息重复处理
}

//==================== MQTT 连接与发布 ====================

static int mqtt_connect_internal(void)
{
    if(!client) {
        int rc = MQTTAsync_create(&client, g_uri, g_clientId,
                                  MQTTCLIENT_PERSISTENCE_NONE, NULL);
        if(rc != MQTTASYNC_SUCCESS) {
            printf("[light_mqtt] MQTTAsync_create failed, rc=%d\n", rc);
            client = NULL;
            return -1;
        }
        MQTTAsync_setCallbacks(client, NULL, mqtt_connection_lost, mqtt_message_arrive, NULL);
    }

    conn_opts.cleansession    = 1;
    conn_opts.keepAliveInterval = 120;
    conn_opts.connectTimeout  = 30;
    conn_opts.retryInterval   = 10;
    conn_opts.onSuccess       = mqtt_connect_success;
    conn_opts.onFailure       = mqtt_connect_failure;
    conn_opts.username        = (char *)g_username;
    conn_opts.password        = (char *)g_password;

    printf("[light_mqtt] begin connect to server.\n");
    int ret = MQTTAsync_connect(client, &conn_opts);
    if(ret != MQTTASYNC_SUCCESS) {
        printf("[light_mqtt] MQTTAsync_connect failed, rc=%d\n", ret);
        return -1;
    }

    return 0;
}

static int mqtt_publish_properties(void)
{
    if(!client || !g_mqtt_connected) {
        return -1;
    }

    cJSON *root      = cJSON_CreateObject();
    cJSON *services  = cJSON_CreateArray();
    cJSON *service0  = cJSON_CreateObject();
    cJSON *properties = cJSON_CreateObject();

    if(!root || !services || !service0 || !properties) {
        cJSON_Delete(root);
        cJSON_Delete(services);
        cJSON_Delete(service0);
        cJSON_Delete(properties);
        return -1;
    }

    cJSON_AddStringToObject(service0, "service_id", "SmartLight");
    cJSON_AddNumberToObject(properties, "luminance", rand() % 100);
    cJSON_AddBoolToObject(properties, "led1", g_light_status[0]);
    cJSON_AddBoolToObject(properties, "led2", g_light_status[1]);
    cJSON_AddBoolToObject(properties, "led3", g_light_status[2]);
    cJSON_AddBoolToObject(properties, "led4", g_light_status[3]);

    cJSON_AddItemToObject(service0, "properties", properties);
    cJSON_AddItemToArray(services, service0);
    cJSON_AddItemToObject(root, "services", services);

    char *json_string = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);

    if(!json_string) {
        return -1;
    }

    char *report_topic = combine_strings(3, "$oc/devices/", g_username, "/sys/properties/report");
    if(!report_topic) {
        free(json_string);
        return -1;
    }

    MQTTAsync_responseOptions opts = MQTTAsync_responseOptions_initializer;
    MQTTAsync_message         msg  = MQTTAsync_message_initializer;

    msg.payload    = json_string;
    msg.payloadlen = (int)strlen(json_string);
    msg.qos        = g_qos;
    msg.retained   = 0;

    int ret = MQTTAsync_sendMessage(client, report_topic, &msg, &opts);
    if(ret != MQTTASYNC_SUCCESS) {
        printf("[light_mqtt] send properties failed, rc=%d\n", ret);
    } else {
        printf("[light_mqtt] report properties ok, topic=%s, payload=%s\n", report_topic, json_string);
    }

    free(report_topic);
    free(json_string);
    return ret;
}

//==================== 线程体：while 循环监听 / 周期上报 ====================

static void *mqtt_thread_func(void *arg)
{
    (void)arg;

    // 连接 MQTT 服务器
    if(mqtt_connect_internal() != 0) {
        printf("[light_mqtt] mqtt_connect_internal failed, thread exit.\n");
        g_thread_running = 0;
        return NULL;
    }

    // 等待一小段时间，让连接和订阅完成
    sleep(3);

    while(g_thread_running) {
        // 周期性上报当前 4 盏灯状态到云端
        (void)mqtt_publish_properties();
        sleep(10);
    }

    // 线程结束前断开连接并销毁客户端
    if(client) {
        MQTTAsync_disconnect(client, NULL);
        MQTTAsync_destroy(&client);
        client = NULL;
        g_mqtt_connected = 0;
    }

    printf("[light_mqtt] mqtt thread exit.\n");
    return NULL;
}

//==================== 对外接口：start/stop/send ====================

void light_mqtt_start(void)
{
    if(g_thread_running) {
        return;
    }

    g_thread_running = 1;
    int ret          = pthread_create(&g_mqtt_thread, NULL, mqtt_thread_func, NULL);
    if(ret != 0) {
        printf("[light_mqtt] pthread_create failed, ret=%d\n", ret);
        g_thread_running = 0;
    } else {
        printf("[light_mqtt] mqtt thread started.\n");
    }
}

void light_mqtt_stop(void)
{
    if(!g_thread_running) {
        return;
    }

    g_thread_running = 0;
    pthread_join(g_mqtt_thread, NULL);
}

// 点击灯泡时调用：本地控制 /dev/led_drv，更新灯状态，并尽量立即上报一次属性
void light_mqtt_send(int light_index, int on)
{
    if(light_index < 1 || light_index > 4) {
        return;
    }

    (void)write_led_drv(light_index, on);
    g_light_status[light_index - 1] = (unsigned char)on;

    // 如果已经连接上 MQTT，尝试立即上报一次状态
    (void)mqtt_publish_properties();
}

