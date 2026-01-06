#ifndef LIGHT_MQTT_H
#define LIGHT_MQTT_H

#ifdef __cplusplus
extern "C" {
#endif

// 发送灯控 MQTT 命令：light_index 取值 1~4，on=1 开灯，on=0 关灯
void light_mqtt_send(int light_index, int on);

// 进入 light 屏幕时调用：启动 MQTT 线程并保持连接/上报
void light_mqtt_start(void);

// 离开 light 屏幕时调用：停止 MQTT 线程并断开连接
void light_mqtt_stop(void);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
