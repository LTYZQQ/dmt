#ifndef OUTPUTUI_GROUP_CHAT_H
#define OUTPUTUI_GROUP_CHAT_H

#include "lvgl/lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 初始化群聊功能，需要在 ui_chat_screen_init 之后调用一次 */
void group_chat_init(void);

/* 可选：在退出程序前或销毁 chat 界面时调用 */
void group_chat_deinit(void);

/* 开/关单人限制模式；开启时仅接受第一个来信的用户，其他人被忽略 */
void group_chat_set_single_user_mode(int enable);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /* OUTPUTUI_GROUP_CHAT_H */
