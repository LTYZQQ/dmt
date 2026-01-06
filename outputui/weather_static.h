#ifndef WEATHER_STATIC_H
#define WEATHER_STATIC_H

// 静态天气数据：避免运行时访问 API
// 文本格式直接匹配 UI 三行预报 label
typedef struct {
    const char *city;      // 顶部显示用，例如 "广州"
    const char *now;       // 顶部天气，例如 "广州 多云 25℃"
    const char *future[3]; // 0=今天 1=明天 2=后天，示例："01-06 周二 多云 12~18℃ 东风"
} static_weather_t;

static const static_weather_t g_static_weather_table[] = {
    {
        "广州",
        "广州 多云 25℃",
        {"01-06 周二 多云 18~25℃ 东风", "01-07 周三 小雨 17~23℃ 东北风", "01-08 周四 阴 16~22℃ 东北风"}
    },
    {
        "上海",
        "上海 晴 12℃",
        {"01-06 周二 晴 6~12℃ 北风", "01-07 周三 多云 5~11℃ 北风", "01-08 周四 阴 4~10℃ 东北风"}
    },
    {
        "北京",
        "北京 晴 2℃",
        {"01-06 周二 晴 -4~2℃ 西北风", "01-07 周三 多云 -5~3℃ 北风", "01-08 周四 阴 -3~4℃ 东北风"}
    }
};

#define STATIC_WEATHER_COUNT (sizeof(g_static_weather_table)/sizeof(g_static_weather_table[0]))

#endif // WEATHER_STATIC_H
