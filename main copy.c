#include "lvgl/lvgl.h"
#include "lvgl/demos/lv_demos.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>
#include <stdio.h>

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
    lv_indev_t * mouse_indev = lv_indev_drv_register(&indev_drv_1); // / 输入事件设备注册

    /*Set a cursor for the mouse   鼠标指针图标*/
    // LV_IMG_DECLARE(mouse_cursor_icon)
    // lv_obj_t * cursor_obj = lv_img_create(lv_scr_act()); /*Create an image object for the cursor */
    // lv_img_set_src(cursor_obj, &mouse_cursor_icon);      /*Set the image source*/
    // lv_indev_set_cursor(mouse_indev, cursor_obj);        /*Connect the image  object to the driver*/

    // =============从这里开始是显示的核心代码==============================
    /*Create a Demo*/
    // lv_demo_widgets();

    /* 多屏幕切换 */
    // 创建两个屏幕
    scr1 = lv_obj_create(NULL); // NULL 表示创建根屏幕
    scr2 = lv_obj_create(NULL);

    // 切换到 scr1（scr1 变为活动屏幕）
    lv_scr_load(scr1);

    /* 类似css样式 */
    static lv_style_t style;        // 创建Styles样式
    lv_style_init(&style);          // 初始化样式
    lv_style_set_radius(&style, 5); // 设置圆角

    /*Make a gradient*/
    // lv_style_set_width(&style, 150); // 宽度
    lv_style_set_width(&style, 300); // 宽度
    // lv_style_set_height(&style, LV_SIZE_CONTENT);
    lv_style_set_height(&style, 300); // 高度

    // 应用这个样式的对象 的子对象 距离父对象的内边距
    lv_style_set_pad_ver(&style, 50);
    lv_style_set_pad_left(&style, 50);

    // lv_style_set_x(&style, lv_pct(50));
    lv_style_set_x(&style, 0); // 应用这个样式的对象 从父级对象的 左上角（0，0）点开始显示
    lv_style_set_y(&style, 0);

    /* ===== 要获取当前活动屏幕 lv_scr_act() */
    // 所有创建的对象 都是 lv_obj_t*
    lv_obj_t * screen = lv_scr_act();

    /*Create an object with the new style*/
    // 创建一个lv通用对象 lv_obj_create（把这个新创建的对象 放到哪里去）
    lv_obj_t * obj = lv_obj_create(screen);

    // 使用某个样式
    lv_obj_add_style(obj, &style, LV_PART_MAIN);

    // 创建按一个文本对象 lv_label_create  obj就是文本对象的父对象
    lv_obj_t * label = lv_label_create(obj);

    // 给文本对象设置文字
    lv_label_set_text(label, "Hello世界World");

    /* == 学习小部件 slider ===== */
    lv_obj_t * slider1 = lv_slider_create(screen);
    lv_obj_set_x(slider1, 350);                   // 设置基本属性
    lv_obj_set_y(slider1, 20);                    // 位置
    lv_obj_set_size(slider1, 200, 50);            // 尺寸
    lv_slider_set_value(slider1, 70, LV_ANIM_ON); // 70

    // 自定义样式 应用在 部件（组件）的 部分（零件）
    static lv_style_t mystyle;
    lv_style_init(&mystyle);
    lv_style_set_bg_color(&mystyle, lv_color_hex(0xff0000));
    //
    lv_obj_add_style(slider1, &mystyle, LV_PART_INDICATOR | LV_STATE_PRESSED);

    /* 使用btn配合事件 */
    lv_obj_t * btn1 = lv_btn_create(screen);
    lv_obj_align(btn1, LV_ALIGN_CENTER, 0, -40); // 对齐方式 位置
    lv_obj_t * label1 = lv_label_create(btn1);
    lv_label_set_text(label1, "Button");
    lv_obj_center(label1); // 居中
    lv_obj_add_flag(btn1, LV_OBJ_FLAG_CHECKABLE);

    // lv_obj_add_event_cb(btn1, btn_event_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(btn1, btn_event_cb, LV_EVENT_ALL, NULL);
    /* btn 给那个小部件添加事件
       btn_event_cb  事件触发之后干什么事
       LV_EVENT_CLICKED  LV_EVENT_ALL  什么事件 拖动 滑动 触摸。。。
    */

    /* ==============给屏幕2显示xxx======= */
    static lv_style_t style22;
    lv_style_init(&style22);
    lv_style_set_radius(&style22, 5);

    /*Make a gradient*/
    lv_style_set_bg_opa(&style22, LV_OPA_COVER);
    lv_style_set_bg_color(&style22, lv_palette_lighten(LV_PALETTE_GREY, 1));
    lv_style_set_bg_grad_color(&style22, lv_palette_main(LV_PALETTE_BLUE));
    lv_style_set_bg_grad_dir(&style22, LV_GRAD_DIR_VER);

    /*Shift the gradient to the bottom*/
    lv_style_set_bg_main_stop(&style22, 128);
    lv_style_set_bg_grad_stop(&style22, 192);

    /*Create an object with the new style*/
    lv_obj_t * obj22 = lv_obj_create(scr2);
    lv_obj_add_style(obj22, &style22, 0);
    lv_obj_center(obj22);
    lv_obj_set_align(obj22, LV_ALIGN_TOP_MID)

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
