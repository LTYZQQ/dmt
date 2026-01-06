#include "group_chat.h"
#include "ui.h"
#include "ui_helpers.h"

#include <pthread.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* 与 README 中保持一致的服务器配置 */
#define SERVER_IP   "8.163.1.28"
#define SERVER_PORT 30001

#define MAX_MESSAGES 50

/* 待处理消息队列（接收线程 -> UI 线程） */
typedef struct {
    int sender_id;
    char content[512];
    int is_mine;
    int valid; /* 1 有效，0 空 */
} pending_msg_t;

/* 聊天消息结构，用于 UI 显示 */
typedef struct {
    int sender_id;
    int is_mine;
    char content[512];
    char time_str[16];
} chat_message_t;

static chat_message_t g_messages[MAX_MESSAGES];
static int g_msg_count = 0;
static int g_rendered_count = 0; /* 已渲染到 UI 的消息条数 */
static int g_need_full_refresh = 0; /* 当触发截断时强制重建 UI */

static pending_msg_t g_pending[16];
static pthread_mutex_t g_pending_mutex = PTHREAD_MUTEX_INITIALIZER;

static int g_socket_fd = -1;
static pthread_t g_recv_thread;
static int g_thread_running = 0;
static int g_my_user_id = 0;
static int g_initialized = 0;
static int g_limit_single = 0;
static int g_allowed_sender = -1;

/* UI 相关对象（从 ui_chat.c 中导入） */
extern lv_obj_t * ui_chat;
extern lv_obj_t * ui_Panel10;
extern lv_obj_t * ui_TextArea13;

static lv_obj_t * g_chat_container = NULL;
static lv_obj_t * g_send_btn = NULL;
static lv_obj_t * g_jump_btn = NULL; /* \ / 按钮，点击回到底部 */
static lv_timer_t * g_update_timer = NULL;

/* ---------------- 工具函数 ---------------- */

static void add_message(int sender_id, const char *content, int is_mine)
{
    if(!content) return;
    if(g_msg_count >= MAX_MESSAGES) {
        /* 简单滚动：丢弃最旧的一条 */
        memmove(&g_messages[0], &g_messages[1], sizeof(chat_message_t) * (MAX_MESSAGES - 1));
        g_msg_count = MAX_MESSAGES - 1;
        g_need_full_refresh = 1; /* 数据截断后需要重建 UI */
    }

    chat_message_t *msg = &g_messages[g_msg_count++];
    msg->sender_id = sender_id;
    msg->is_mine = is_mine;
    strncpy(msg->content, content, sizeof(msg->content) - 1);
    msg->content[sizeof(msg->content) - 1] = '\0';

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    if(tm_info) {
        strftime(msg->time_str, sizeof(msg->time_str), "%H:%M", tm_info);
    } else {
        strcpy(msg->time_str, "--:--");
    }
}

static lv_obj_t * create_message_bubble(lv_obj_t *parent, chat_message_t *msg)
{
    /* 1. 行容器 */
    lv_obj_t *row = lv_obj_create(parent);
    lv_obj_remove_style_all(row);
    lv_obj_set_width(row, lv_pct(100));
    lv_obj_set_height(row, LV_SIZE_CONTENT);

    /* 2. 气泡 */
    lv_obj_t *bubble = lv_obj_create(row);
    lv_obj_remove_style_all(bubble);
    lv_obj_set_style_min_width(bubble, 80, LV_PART_MAIN);
    lv_obj_set_style_max_width(bubble, 400, LV_PART_MAIN);
    lv_obj_set_style_pad_all(bubble, 10, LV_PART_MAIN);
    lv_obj_set_style_radius(bubble, 12, LV_PART_MAIN);

    if(msg->is_mine) {
        lv_obj_align(bubble, LV_ALIGN_RIGHT_MID, 0, 0);
        lv_obj_set_style_bg_color(bubble, lv_color_hex(0x0084FF), LV_PART_MAIN);
    } else {
        lv_obj_align(bubble, LV_ALIGN_LEFT_MID, 0, 0);
        lv_obj_set_style_bg_color(bubble, lv_color_hex(0x3A3A3C), LV_PART_MAIN);
    }

    lv_obj_set_flex_flow(bubble, LV_FLEX_FLOW_COLUMN);

    /* 发送者标签（他人消息） */
    if(!msg->is_mine && msg->sender_id > 0) {
        lv_obj_t *sender_label = lv_label_create(bubble);
        char sender_str[32];
        snprintf(sender_str, sizeof(sender_str), "User%d", msg->sender_id);
        lv_label_set_text(sender_label, sender_str);
        lv_obj_set_style_text_color(sender_label, lv_color_hex(0x00D4FF), LV_PART_MAIN);
        lv_obj_set_style_text_font(sender_label, &ui_font_weather, LV_PART_MAIN);
    }

    /* 内容 */
    lv_obj_t *content_label = lv_label_create(bubble);
    lv_label_set_text(content_label, msg->content);
    lv_label_set_long_mode(content_label, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_font(content_label, &ui_font_weather, LV_PART_MAIN);

    /* 时间 */
    lv_obj_t *time_label = lv_label_create(bubble);
    lv_label_set_text(time_label, msg->time_str);
    lv_obj_set_style_text_align(time_label, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_color(time_label, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_font(time_label, &ui_font_weather, LV_PART_MAIN);

    return row;
}

static void update_chat_display(int scroll_to_bottom)
{
    if(!g_chat_container) return;
    if(g_need_full_refresh) {
        lv_obj_clean(g_chat_container);
        g_rendered_count = 0;
        g_need_full_refresh = 0;
    }

    /* 增量渲染：只为新消息创建气泡，避免反复清空导致滚动抖动 */
    for(int i = g_rendered_count; i < g_msg_count; i++) {
        create_message_bubble(g_chat_container, &g_messages[i]);
    }
    g_rendered_count = g_msg_count;

    /* 仅在需要时才自动滚动，避免打扰用户查看历史 */
    if(scroll_to_bottom) {
        lv_obj_scroll_to_y(g_chat_container, LV_COORD_MAX, LV_ANIM_OFF);
        if(g_jump_btn) {
            lv_obj_add_flag(g_jump_btn, LV_OBJ_FLAG_HIDDEN);
        }
    } else if(g_jump_btn) {
        /* 让用户手动点击按钮跳到底部 */
        lv_obj_clear_flag(g_jump_btn, LV_OBJ_FLAG_HIDDEN);
    }
}

static void queue_message(int sender_id, const char *content, int is_mine)
{
    if(!content) return;
    pthread_mutex_lock(&g_pending_mutex);
    for(int i = 0; i < (int)(sizeof(g_pending)/sizeof(g_pending[0])); i++) {
        if(!g_pending[i].valid) {
            g_pending[i].sender_id = sender_id;
            strncpy(g_pending[i].content, content, sizeof(g_pending[i].content) - 1);
            g_pending[i].content[sizeof(g_pending[i].content) - 1] = '\0';
            g_pending[i].is_mine = is_mine;
            g_pending[i].valid = 1;
            break;
        }
    }
    pthread_mutex_unlock(&g_pending_mutex);
}

static void update_timer_cb(lv_timer_t *timer)
{
    (void)timer;
    int has_new = 0;
    pthread_mutex_lock(&g_pending_mutex);
    for(int i = 0; i < (int)(sizeof(g_pending)/sizeof(g_pending[0])); i++) {
        if(g_pending[i].valid) {
            add_message(g_pending[i].sender_id, g_pending[i].content, g_pending[i].is_mine);
            g_pending[i].valid = 0;
            has_new = 1;
        }
    }
    pthread_mutex_unlock(&g_pending_mutex);

    /* 收到他人消息时不强制滚动，允许用户停留在历史；出现跳转按钮 */
    if(has_new) {
        update_chat_display(0);
    }
}

/* ---------------- 网络线程 ---------------- */

static void * recv_routine(void *arg)
{
    (void)arg;
    char recv_buf[1024];

    while(g_thread_running && g_socket_fd >= 0) {
        ssize_t n = recv(g_socket_fd, recv_buf, sizeof(recv_buf) - 1, 0);
        if(n > 0) {
            recv_buf[n] = '\0';

            if(strncmp(recv_buf, "CONNFD:", 7) == 0) {
                g_my_user_id = atoi(recv_buf + 7);
                continue;
            }

            int sender_id = 0;
            char msg_content[512] = {0};
            if(sscanf(recv_buf, "from%d-msg:%511[^\n]", &sender_id, msg_content) == 2) {
                if(sender_id != g_my_user_id) {
                    int drop = 0;
                    pthread_mutex_lock(&g_pending_mutex);
                    if(g_limit_single) {
                        if(g_allowed_sender == -1) {
                            g_allowed_sender = sender_id; /* 第一个来信的用户被锁定 */
                        } else if(sender_id != g_allowed_sender) {
                            drop = 1; /* 其他用户被忽略 */
                        }
                    }
                    pthread_mutex_unlock(&g_pending_mutex);

                    if(!drop) {
                        queue_message(sender_id, msg_content, 0);
                    }
                }
            }
        } else if(n == 0) {
            break; /* 服务器关闭 */
        } else {
            break; /* 出错 */
        }
    }

    g_thread_running = 0;
    if(g_socket_fd >= 0) {
        close(g_socket_fd);
        g_socket_fd = -1;
    }
    return NULL;
}

static int connect_to_server(void)
{
    g_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(g_socket_fd < 0) {
        perror("[GroupChat] socket");
        return -1;
    }

    g_msg_count = 0;
    g_rendered_count = 0;
    g_need_full_refresh = 0;


    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    server_addr.sin_port = htons(SERVER_PORT);

    if(connect(g_socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("[GroupChat] connect");
        close(g_socket_fd);
        g_socket_fd = -1;
        return -1;
    }

    g_thread_running = 1;
    if(pthread_create(&g_recv_thread, NULL, recv_routine, NULL) != 0) {
        perror("[GroupChat] pthread_create");
        close(g_socket_fd);
        g_socket_fd = -1;
        g_thread_running = 0;
        return -1;
    }

    return 0;
}

/* ---------------- 事件回调 ---------------- */

static void send_btn_cb(lv_event_t *e)
{
    (void)e;
    if(!ui_TextArea13) return;
    const char *text = lv_textarea_get_text(ui_TextArea13);
    if(!text || text[0] == '\0') return;

    if(g_socket_fd >= 0) {
        char send_buf[528];
        snprintf(send_buf, sizeof(send_buf), "BROADCAST:%s", text);
        send(g_socket_fd, send_buf, strlen(send_buf), 0);
    }

    /* 本地立即显示 */
    add_message(g_my_user_id, text, 1);
    update_chat_display(1); /* 自己发送时自动定位到底部 */

    lv_textarea_set_text(ui_TextArea13, "");
}

static void jump_btn_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    if(!g_chat_container) return;
    lv_obj_scroll_to_y(g_chat_container, LV_COORD_MAX, LV_ANIM_ON);
    if(g_jump_btn) {
        lv_obj_add_flag(g_jump_btn, LV_OBJ_FLAG_HIDDEN);
    }
}

static void textarea_event_ready_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_READY) {
        send_btn_cb(NULL);
    }
}

/* ---------------- 对外接口 ---------------- */

void group_chat_init(void)
{
    if(g_initialized) return;
    if(!ui_chat || !ui_Panel10) return;

    /* 创建消息容器 */
    g_chat_container = lv_obj_create(ui_Panel10);
    lv_obj_remove_style_all(g_chat_container);
    lv_obj_set_size(g_chat_container, lv_pct(100), lv_pct(100));
    lv_obj_set_align(g_chat_container, LV_ALIGN_CENTER);
    lv_obj_set_flex_flow(g_chat_container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_scroll_dir(g_chat_container, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(g_chat_container, LV_SCROLLBAR_MODE_ACTIVE); /* 始终显示滚动条，便于查看历史 */
    lv_obj_set_style_pad_row(g_chat_container, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_top(g_chat_container, 6, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(g_chat_container, 6, LV_PART_MAIN);
    lv_obj_set_style_bg_color(g_chat_container, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(g_chat_container, LV_OPA_0, LV_PART_MAIN);

    /* 跳转到底部的小按钮，放在输入框上方，默认隐藏 */
    g_jump_btn = lv_btn_create(ui_chat);
    lv_obj_set_size(g_jump_btn, 48, 28);
    /* 放在聊天记录区域的右下角，紧贴消息列表 */
    lv_obj_align_to(g_jump_btn, g_chat_container, LV_ALIGN_BOTTOM_RIGHT, -6, -6);
    lv_obj_set_style_bg_color(g_jump_btn, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(g_jump_btn, LV_OPA_60, LV_PART_MAIN);
    lv_obj_set_style_radius(g_jump_btn, 12, LV_PART_MAIN);
    lv_obj_add_flag(g_jump_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(g_jump_btn);

    lv_obj_t *jump_label = lv_label_create(g_jump_btn);
    lv_label_set_text(jump_label, "\\/");
    lv_obj_set_style_text_font(jump_label, &ui_font_weather, LV_PART_MAIN);
    lv_obj_center(jump_label);

    lv_obj_add_event_cb(g_jump_btn, jump_btn_cb, LV_EVENT_CLICKED, NULL);

    /* 创建发送按钮 */
    g_send_btn = lv_btn_create(ui_chat);
    lv_obj_set_size(g_send_btn, 90, 40);
    lv_obj_align(g_send_btn, LV_ALIGN_BOTTOM_RIGHT, -20, -20);
    lv_obj_set_style_bg_color(g_send_btn, lv_color_hex(0x0084FF), LV_PART_MAIN);
    lv_obj_set_style_radius(g_send_btn, 18, LV_PART_MAIN);

    lv_obj_t *label = lv_label_create(g_send_btn);
    lv_label_set_text(label, "Send");
    lv_obj_set_style_text_font(label, &ui_font_weather, LV_PART_MAIN);
    lv_obj_center(label);

    lv_obj_add_event_cb(g_send_btn, send_btn_cb, LV_EVENT_CLICKED, NULL);

    /* 文本框回车事件发送 */
    if(ui_TextArea13) {
        lv_obj_add_event_cb(ui_TextArea13, textarea_event_ready_cb, LV_EVENT_ALL, NULL);
    }

    /* 定时器：从队列取消息并刷新 UI */
    g_update_timer = lv_timer_create(update_timer_cb, 100, NULL);

    g_initialized = 1;

    /* 建立到服务器的连接 */
    if(connect_to_server() == 0) {
        printf("[GroupChat] connected to server %s:%d\n", SERVER_IP, SERVER_PORT);
    } else {
        printf("[GroupChat] connect to server failed, UI still available\n");
    }
}

void group_chat_deinit(void)
{
    if(!g_initialized) return;

    if(g_update_timer) {
        lv_timer_del(g_update_timer);
        g_update_timer = NULL;
    }

    if(g_send_btn) {
        lv_obj_del(g_send_btn);
        g_send_btn = NULL;
    }

    if(g_chat_container) {
        lv_obj_del(g_chat_container);
        g_chat_container = NULL;
    }

    if(g_thread_running) {
        g_thread_running = 0;
        pthread_join(g_recv_thread, NULL);
    }

    if(g_socket_fd >= 0) {
        close(g_socket_fd);
        g_socket_fd = -1;
    }

    g_initialized = 0;
}

void group_chat_set_single_user_mode(int enable)
{
    pthread_mutex_lock(&g_pending_mutex);
    g_limit_single = enable ? 1 : 0;
    g_allowed_sender = -1; /* 重置已绑定的用户 */
    pthread_mutex_unlock(&g_pending_mutex);
}
