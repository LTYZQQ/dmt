#include "lvgl/lvgl.h"
#include "lvgl/demos/lv_demos.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>
#include <stdio.h>
#include "lvgl/lvgl.h"
#include "outputui/ui.h"
#include "outputui/ui_helpers.h"
#include "outputui/light_mqtt.h"


#include <sys/types.h>
#include <dirent.h>
#include <string.h>
#include <stdio.h>


void btn_event_cb(lv_event_t * e);

#define DISP_BUF_SIZE (128 * 1024)

lv_obj_t * scr1;
lv_obj_t * scr2;

// 触发事件的对象 （包括了 哪个部件触发的 ？有坐标）
void btn_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e); // 使用事件对象获取 触发的事件类型

    if(code == LV_EVENT_CLICKED) {
        printf("Clicked %d\n", code);
        // 切换屏幕
        // lv_scr_load(scr2);

        // 使用事件对象获取 触发的组件对象
        lv_obj_t * btn = lv_event_get_target(e);

        // 从某个对象里面 获取 下标为0的 子对象
        lv_obj_t * label = lv_obj_get_child(btn, 0);
        // 设置文本
        lv_label_set_text(label, "Hello World");

    } else if(code == LV_EVENT_VALUE_CHANGED) {
        printf("Toggle %d\n", code);
    }
}
void btn_event_cb(lv_event_t * e);
uint32_t custom_tick_get(void);

int main(void)
{
    /*LittlevGL init*/
    lv_init(); // 核心初始化

    /*Linux frame buffer device init*/
    fbdev_init(); // fb0帧缓存框架初始化


    /*A small buffer for LittlevGL to draw the screen's content*/
    static lv_color_t buf[DISP_BUF_SIZE];

    /*Initialize a descriptor for the buffer*/
    static lv_disp_draw_buf_t disp_buf;
    lv_disp_draw_buf_init(&disp_buf, buf, NULL, DISP_BUF_SIZE);

    /*Initialize and register a display driver*/
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv); // 显示器驱动器初始化
    disp_drv.draw_buf = &disp_buf;
    disp_drv.flush_cb = fbdev_flush;
    disp_drv.hor_res  = 800;
    disp_drv.ver_res  = 480;
    lv_disp_drv_register(&disp_drv); // 注册已配置的显示驱动器

    evdev_init(); // 输入事件设备驱动初始化
    static lv_indev_drv_t indev_drv_1;
    lv_indev_drv_init(&indev_drv_1); /*Basic initialization*/ // 输入事件设备驱动器初始化
    indev_drv_1.type = LV_INDEV_TYPE_POINTER;

    /*This function will be called periodically (by the library) to get the mouse position and state*/
    indev_drv_1.read_cb      = evdev_read;
    lv_indev_drv_register(&indev_drv_1);

    /*Set a cursor for the mouse   鼠标指针图标*/
    // LV_IMG_DECLARE(mouse_cursor_icon)
    // lv_obj_t * cursor_obj = lv_img_create(lv_scr_act()); /*Create an image object for the cursor */
    // lv_img_set_src(cursor_obj, &mouse_cursor_icon);      /*Set the image source*/
    // lv_indev_set_cursor(mouse_indev, cursor_obj);        /*Connect the image  object to the driver*/

    // =============从这里开始是显示的核心代码==============================
    /*Create a Demo*/
    // lv_demo_widgets();
    // UI 初始化
    ui_init();
    
    // 初始化用户数据文件
    init_user_data_file();
    
    // 创建一个屏幕
    // lv_obj_t * screen = lv_scr_act();
    // lv_obj_t * label1 = lv_label_create(screen);




//  //1、打开目录文件
//     DIR *dir = opendir("/Photo");
//     if(dir == NULL) {
//         perror("opendir");
//         return -1;
//     }
//     //2、读取目录中的目录项
//     while(1)
//     {
//         struct dirent *info = readdir(dir);
//         if(info == NULL) {
//             break;
//         }
//         if(info->d_type == DT_REG)//判断是一个普通文件
//         {
//             printf("i-node:%lu 文件类型:%hhu 文件名:%s\n",info->d_ino,info->d_type,info->d_name);    
//         }
//     }
 
//     //3、关闭目录文件
//     closedir(dir);



    // ====================================================================

    /*Handle LitlevGL tasks (tickless mode)  应用程序主循环*/
    while(1) {
        lv_timer_handler(); // 处理LVGL的任务 lvgl心跳节拍
        usleep(5000);       // 秒 毫秒 微秒  1秒 = 1000毫秒 1毫秒 = 1000微秒
    }

    return 0;
}

/*Set in lv_conf.h as `LV_TICK_CUSTOM_SYS_TIME_EXPR`*/
uint32_t custom_tick_get(void)
{
    static uint64_t start_ms = 0;
    if(start_ms == 0) {
        struct timeval tv_start;
        gettimeofday(&tv_start, NULL);
        start_ms = (tv_start.tv_sec * 1000000 + tv_start.tv_usec) / 1000;
    }

    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    uint64_t now_ms;
    now_ms = (tv_now.tv_sec * 1000000 + tv_now.tv_usec) / 1000;

    uint32_t time_ms = now_ms - start_ms;
    return time_ms;
}
