/*******************************************************************************
 * Size: 16 px
 * Bpp: 1
 * Opts: --bpp 1 --size 16 --font C:/Users/LTYandZQ/SquareLine/assets/FONT/SiYuanSongTiRegular/SourceHanSerifCN-Bold-2.otf -o C:/Users/LTYandZQ/SquareLine/assets/FONT/SiYuanSongTiRegular\ui_font_Font2.c --format lvgl -r 0x20-0x7f --symbols 用户名清再次输入密码成功确认注册登陆 --no-compress --no-prefilter
 ******************************************************************************/

#include "../ui.h"

#ifndef UI_FONT_FONT2
#define UI_FONT_FONT2 1
#endif

#if UI_FONT_FONT2

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */
    0x0,

    /* U+0021 "!" */
    0xff, 0xe8, 0x2f,

    /* U+0022 "\"" */
    0xde, 0xf7, 0xb4, 0x80,

    /* U+0023 "#" */
    0x12, 0x9, 0x4, 0x8f, 0xf7, 0xf9, 0x20, 0x91,
    0xfe, 0xff, 0x12, 0x9, 0x8, 0x80,

    /* U+0024 "$" */
    0x10, 0x7c, 0xd6, 0xd3, 0xd0, 0xf0, 0x78, 0x3e,
    0x17, 0x13, 0x93, 0xd2, 0x7c, 0x10, 0x10,

    /* U+0025 "%" */
    0x70, 0x23, 0x61, 0xd, 0x84, 0x36, 0x20, 0xd9,
    0x33, 0x65, 0x25, 0x2c, 0xcd, 0x33, 0x4, 0xcc,
    0x23, 0x31, 0xc, 0xc4, 0x1e,

    /* U+0026 "&" */
    0x3e, 0x6, 0x30, 0x63, 0x6, 0x30, 0x34, 0x71,
    0x82, 0x6c, 0x4c, 0x64, 0xc3, 0x8c, 0x1c, 0xe2,
    0xe3, 0xc7,

    /* U+0027 "'" */
    0xff, 0x40,

    /* U+0028 "(" */
    0x11, 0x88, 0xc4, 0x63, 0x18, 0xc6, 0x30, 0x86,
    0x10, 0xc2,

    /* U+0029 ")" */
    0x43, 0x8, 0x61, 0xc, 0x63, 0x18, 0xc6, 0x23,
    0x11, 0x88,

    /* U+002A "*" */
    0x18, 0x33, 0x6b, 0xf1, 0x85, 0x99, 0x0,

    /* U+002B "+" */
    0x8, 0x4, 0x2, 0x1, 0xf, 0xf8, 0x40, 0x20,
    0x10, 0x8, 0x0,

    /* U+002C "," */
    0x6c, 0x95, 0x0,

    /* U+002D "-" */
    0xf0,

    /* U+002E "." */
    0x3c,

    /* U+002F "/" */
    0x4, 0x10, 0x82, 0x8, 0x61, 0x4, 0x30, 0x82,
    0x8, 0x41, 0x4, 0x30,

    /* U+0030 "0" */
    0x3c, 0x66, 0x42, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,
    0xc3, 0x42, 0x66, 0x3c,

    /* U+0031 "1" */
    0x72, 0xc3, 0xc, 0x30, 0xc3, 0xc, 0x30, 0xc3,
    0x3f,

    /* U+0032 "2" */
    0x7c, 0xc6, 0xc6, 0x6, 0x6, 0xc, 0x8, 0x10,
    0x20, 0x40, 0xff, 0xff,

    /* U+0033 "3" */
    0x7d, 0x8f, 0x18, 0x30, 0xc7, 0x3, 0x3, 0x7,
    0xf, 0x33, 0xc0,

    /* U+0034 "4" */
    0x6, 0xe, 0x16, 0x16, 0x26, 0x46, 0x86, 0xff,
    0x6, 0x6, 0x6, 0x6,

    /* U+0035 "5" */
    0x7f, 0x7f, 0x40, 0x40, 0x7c, 0x6, 0x3, 0x3,
    0x83, 0xc3, 0xc6, 0x7c,

    /* U+0036 "6" */
    0x6, 0x18, 0x30, 0x60, 0x40, 0xdc, 0xe6, 0xc3,
    0xc3, 0xc3, 0xc3, 0x62, 0x3c,

    /* U+0037 "7" */
    0xff, 0xfc, 0x8, 0x20, 0x41, 0x2, 0xc, 0x10,
    0x60, 0xc3, 0x0,

    /* U+0038 "8" */
    0x3e, 0xc3, 0xc3, 0xc3, 0xe6, 0x7c, 0x3e, 0x47,
    0xc3, 0xc3, 0xc2, 0x7c,

    /* U+0039 "9" */
    0x3c, 0x66, 0xc3, 0xc3, 0xc3, 0xc3, 0x63, 0x3f,
    0x6, 0x6, 0xc, 0x18, 0x60,

    /* U+003A ":" */
    0xfc, 0x3, 0xc0,

    /* U+003B ";" */
    0x6d, 0x80, 0x3, 0x64, 0xa8,

    /* U+003C "<" */
    0x3, 0xc, 0x30, 0xc0, 0xc0, 0x30, 0xc, 0x2,

    /* U+003D "=" */
    0xff, 0x0, 0x0, 0x0, 0xff,

    /* U+003E ">" */
    0xc0, 0x30, 0xc, 0x3, 0x3, 0xc, 0x30, 0x40,

    /* U+003F "?" */
    0x7, 0x1c, 0x10, 0x9d, 0xd8, 0x80, 0x21, 0x8c,
    0x0,

    /* U+0040 "@" */
    0x7, 0xe0, 0x60, 0x42, 0x0, 0x90, 0xf1, 0x44,
    0xc6, 0x33, 0x19, 0x8c, 0x66, 0x21, 0x98, 0x8a,
    0x76, 0x28, 0xe7, 0x10, 0x0, 0x60, 0x0, 0xc1,
    0x0, 0x78, 0x0,

    /* U+0041 "A" */
    0x6, 0x0, 0x60, 0xe, 0x0, 0xb0, 0x13, 0x1,
    0x38, 0x11, 0x81, 0xf8, 0x21, 0xc2, 0xc, 0x20,
    0xcf, 0x1f,

    /* U+0042 "B" */
    0xff, 0x8c, 0x33, 0xc, 0xc3, 0x31, 0x8f, 0x83,
    0x18, 0xc3, 0x30, 0xcc, 0x33, 0x1b, 0xfc,

    /* U+0043 "C" */
    0xf, 0x8c, 0x36, 0xf, 0x1, 0xc0, 0x30, 0xc,
    0x3, 0x0, 0xc0, 0x58, 0x33, 0xc, 0x7e,

    /* U+0044 "D" */
    0xff, 0x6, 0x30, 0xc3, 0x18, 0x33, 0x6, 0x60,
    0xcc, 0x19, 0x83, 0x30, 0x66, 0x18, 0xc6, 0x7f,
    0x80,

    /* U+0045 "E" */
    0xff, 0xcc, 0x33, 0xc, 0xc0, 0x31, 0xf, 0xc3,
    0x10, 0xc4, 0x30, 0xc, 0x13, 0xf, 0xff,

    /* U+0046 "F" */
    0xff, 0xcc, 0x33, 0xc, 0xc0, 0x31, 0xf, 0xc3,
    0x10, 0xc4, 0x30, 0xc, 0x3, 0x3, 0xf0,

    /* U+0047 "G" */
    0x1f, 0x86, 0x19, 0x81, 0x60, 0x2c, 0x1, 0x80,
    0x30, 0xfe, 0x6, 0xc0, 0xcc, 0x18, 0xc3, 0xf,
    0xc0,

    /* U+0048 "H" */
    0xfd, 0xf9, 0x83, 0xc, 0x18, 0x60, 0xc3, 0x6,
    0x1f, 0xf0, 0xc1, 0x86, 0xc, 0x30, 0x61, 0x83,
    0xc, 0x19, 0xfb, 0xf0,

    /* U+0049 "I" */
    0xfc, 0xc3, 0xc, 0x30, 0xc3, 0xc, 0x30, 0xc3,
    0x3f,

    /* U+004A "J" */
    0x3f, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc,
    0xc, 0xc, 0xc, 0xc, 0x8, 0xe8, 0x70,

    /* U+004B "K" */
    0xfd, 0xe3, 0x8, 0x31, 0x3, 0x20, 0x32, 0x3,
    0x60, 0x3b, 0x3, 0x38, 0x31, 0x83, 0x1c, 0x30,
    0xcf, 0x9f,

    /* U+004C "L" */
    0xfc, 0xc, 0x3, 0x0, 0xc0, 0x30, 0xc, 0x3,
    0x0, 0xc0, 0x30, 0x4c, 0x33, 0xf, 0xff,

    /* U+004D "M" */
    0xf8, 0x1e, 0x70, 0x70, 0xe0, 0xe1, 0x62, 0xc2,
    0xc5, 0x85, 0x8b, 0x9, 0xa6, 0x13, 0x4c, 0x27,
    0x98, 0x46, 0x30, 0x8c, 0x67, 0xc9, 0xf0,

    /* U+004E "N" */
    0x70, 0xf9, 0xc1, 0xf, 0x8, 0x58, 0x42, 0x62,
    0x13, 0x90, 0x8c, 0x84, 0x34, 0x21, 0xe1, 0x7,
    0x8, 0x19, 0xf0, 0xc0,

    /* U+004F "O" */
    0x1f, 0x4, 0x11, 0x83, 0x60, 0x3c, 0x7, 0x80,
    0xf0, 0x1e, 0x3, 0xc0, 0x6c, 0x18, 0x82, 0xf,
    0x80,

    /* U+0050 "P" */
    0xff, 0xc, 0x63, 0xc, 0xc3, 0x30, 0xcc, 0x63,
    0xe0, 0xc0, 0x30, 0xc, 0x3, 0x3, 0xf0,

    /* U+0051 "Q" */
    0x1f, 0x4, 0x31, 0x83, 0x60, 0x3c, 0x7, 0x80,
    0xf0, 0x1e, 0x3, 0xc0, 0x6c, 0x19, 0x83, 0x18,
    0x80, 0xe0, 0x18, 0x1, 0x80, 0x1e,

    /* U+0052 "R" */
    0xff, 0x6, 0x18, 0xc3, 0x18, 0x63, 0x18, 0x7c,
    0xc, 0xe1, 0x8c, 0x31, 0x86, 0x38, 0xc3, 0x7e,
    0x70,

    /* U+0053 "S" */
    0x3e, 0xc2, 0xc2, 0xc0, 0xe0, 0x7c, 0x1e, 0x7,
    0x3, 0x83, 0x82, 0x7c,

    /* U+0054 "T" */
    0xff, 0xf1, 0x8e, 0x31, 0x86, 0x0, 0xc0, 0x18,
    0x3, 0x0, 0x60, 0xc, 0x1, 0x80, 0x30, 0x1f,
    0x80,

    /* U+0055 "U" */
    0xf9, 0xf6, 0x4, 0x60, 0x46, 0x4, 0x60, 0x46,
    0x4, 0x60, 0x46, 0x4, 0x60, 0x47, 0xc, 0x39,
    0x81, 0xf0,

    /* U+0056 "V" */
    0xf8, 0xf3, 0x4, 0x30, 0x43, 0x88, 0x18, 0x81,
    0x88, 0x1d, 0x0, 0xd0, 0xd, 0x0, 0xe0, 0x6,
    0x0, 0x60,

    /* U+0057 "W" */
    0xf9, 0xf7, 0x98, 0x60, 0x8c, 0x38, 0x86, 0x2c,
    0x43, 0x96, 0x20, 0xcb, 0xa0, 0x68, 0xd0, 0x3c,
    0x68, 0xe, 0x34, 0x7, 0xc, 0x3, 0x6, 0x0,
    0x83, 0x0,

    /* U+0058 "X" */
    0xfd, 0xe7, 0x10, 0x64, 0xe, 0x80, 0xe0, 0x1c,
    0x1, 0x80, 0x78, 0x13, 0x2, 0x30, 0x87, 0x79,
    0xf0,

    /* U+0059 "Y" */
    0xf9, 0xdc, 0x23, 0x10, 0xe4, 0x1a, 0x6, 0x80,
    0xc0, 0x30, 0xc, 0x3, 0x0, 0xc0, 0xfc,

    /* U+005A "Z" */
    0xff, 0xc1, 0xe1, 0xc0, 0xc0, 0xe0, 0x60, 0x60,
    0x70, 0x30, 0x30, 0x78, 0x3f, 0xf0,

    /* U+005B "[" */
    0xfc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcf,

    /* U+005C "\\" */
    0xc1, 0x4, 0x10, 0x20, 0x82, 0xc, 0x10, 0x41,
    0x82, 0x8, 0x20, 0x41,

    /* U+005D "]" */
    0xf3, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x3f,

    /* U+005E "^" */
    0x18, 0x70, 0x92, 0x24, 0x20,

    /* U+005F "_" */
    0xff,

    /* U+0060 "`" */
    0xd9, 0x80,

    /* U+0061 "a" */
    0x3c, 0x23, 0x31, 0x80, 0xc3, 0xe6, 0x33, 0x19,
    0x9c, 0x73, 0x0,

    /* U+0062 "b" */
    0xe0, 0x30, 0x18, 0xc, 0x6, 0xe3, 0x99, 0x86,
    0xc3, 0x61, 0xb0, 0xd8, 0x6c, 0x6f, 0xe0,

    /* U+0063 "c" */
    0x3c, 0x66, 0xc2, 0xc0, 0xc0, 0xc0, 0xe0, 0x62,
    0x3c,

    /* U+0064 "d" */
    0x7, 0x1, 0x80, 0xc0, 0x63, 0xb3, 0x3b, 0xd,
    0x86, 0xc3, 0x61, 0xb0, 0xcc, 0x63, 0xf8,

    /* U+0065 "e" */
    0x3c, 0x62, 0xc3, 0xc3, 0xff, 0xc0, 0xc0, 0x61,
    0x3e,

    /* U+0066 "f" */
    0x1e, 0x4d, 0x83, 0xf, 0x8c, 0x18, 0x30, 0x60,
    0xc1, 0x83, 0xf, 0x80,

    /* U+0067 "g" */
    0x7d, 0xe3, 0x31, 0x98, 0xc4, 0x61, 0xc3, 0x1,
    0xfe, 0x7f, 0xa0, 0xf0, 0x78, 0x27, 0xe0,

    /* U+0068 "h" */
    0xe0, 0x18, 0x6, 0x1, 0x80, 0x6f, 0x1c, 0xe6,
    0x19, 0x86, 0x61, 0x98, 0x66, 0x19, 0x86, 0xf3,
    0xc0,

    /* U+0069 "i" */
    0x66, 0x0, 0x2e, 0x66, 0x66, 0x66, 0xf0,

    /* U+006A "j" */
    0x18, 0xc0, 0x0, 0x9c, 0x63, 0x18, 0xc6, 0x31,
    0x8c, 0x7a, 0xe0,

    /* U+006B "k" */
    0x20, 0x70, 0x18, 0xc, 0x6, 0x3, 0x3d, 0x88,
    0xc8, 0x6c, 0x3e, 0x19, 0x8c, 0xc6, 0x37, 0x9c,

    /* U+006C "l" */
    0xe6, 0x66, 0x66, 0x66, 0x66, 0x66, 0xf0,

    /* U+006D "m" */
    0x6e, 0x73, 0xde, 0x66, 0x31, 0x98, 0xc6, 0x63,
    0x19, 0x8c, 0x66, 0x31, 0x98, 0xc6, 0xf7, 0xbc,

    /* U+006E "n" */
    0x6f, 0x3c, 0xe6, 0x19, 0x86, 0x61, 0x98, 0x66,
    0x19, 0x86, 0xf3, 0xc0,

    /* U+006F "o" */
    0x3e, 0x31, 0xb0, 0x78, 0x3c, 0x1e, 0xf, 0x6,
    0xc6, 0x3e, 0x0,

    /* U+0070 "p" */
    0x6e, 0x79, 0x98, 0x6c, 0x36, 0x1b, 0xd, 0x86,
    0xc6, 0x7e, 0x30, 0x18, 0xc, 0xf, 0x0,

    /* U+0071 "q" */
    0x39, 0x33, 0xb0, 0xd8, 0x6c, 0x36, 0x1b, 0xc,
    0xc6, 0x3f, 0x1, 0x80, 0xc0, 0x60, 0x78,

    /* U+0072 "r" */
    0x6f, 0xed, 0x83, 0x6, 0xc, 0x18, 0x30, 0xf0,

    /* U+0073 "s" */
    0x7d, 0x8b, 0x17, 0x87, 0xc3, 0xe1, 0xc3, 0x7c,

    /* U+0074 "t" */
    0x23, 0x19, 0xf6, 0x31, 0x8c, 0x63, 0x18, 0x70,

    /* U+0075 "u" */
    0xe3, 0x98, 0x66, 0x19, 0x86, 0x61, 0x98, 0x66,
    0x19, 0xce, 0x3d, 0xc0,

    /* U+0076 "v" */
    0xf3, 0xb0, 0x8c, 0x86, 0x43, 0xa0, 0xe0, 0x70,
    0x38, 0x8, 0x0,

    /* U+0077 "w" */
    0xf3, 0xdd, 0x86, 0x47, 0x39, 0xd, 0x64, 0x34,
    0xd0, 0xd3, 0x81, 0x8e, 0x6, 0x18, 0x8, 0x40,

    /* U+0078 "x" */
    0xfb, 0x98, 0x8e, 0x83, 0x80, 0xc0, 0xf0, 0x98,
    0x4e, 0xe7, 0x80,

    /* U+0079 "y" */
    0xfb, 0xb8, 0x8c, 0x46, 0x41, 0xa0, 0xd0, 0x70,
    0x18, 0x8, 0x4, 0x2, 0x1a, 0xe, 0x0,

    /* U+007A "z" */
    0xff, 0x1a, 0x30, 0xc3, 0x86, 0x18, 0xb1, 0xfe,

    /* U+007B "{" */
    0x3d, 0x86, 0x18, 0x30, 0xc3, 0x18, 0xe0, 0xc3,
    0xc, 0x61, 0x86, 0xf,

    /* U+007C "|" */
    0xff, 0xff, 0x80,

    /* U+007D "}" */
    0xe1, 0x8c, 0x63, 0x18, 0xc3, 0x19, 0x8c, 0x63,
    0x18, 0xdc,

    /* U+007E "~" */
    0x61, 0x99, 0x86,

    /* U+5165 "入" */
    0x4, 0x0, 0x6, 0x0, 0x3, 0x0, 0x1, 0x80,
    0x1, 0x80, 0x1, 0x80, 0x1, 0xc0, 0x3, 0xc0,
    0x3, 0x60, 0x6, 0x60, 0x6, 0x30, 0xc, 0x38,
    0x18, 0x1e, 0x30, 0x1e, 0x40, 0xc,

    /* U+518C "册" */
    0x24, 0x88, 0x3e, 0xfc, 0x36, 0xcc, 0x36, 0xcc,
    0x36, 0xcc, 0x36, 0xcc, 0x36, 0xce, 0xff, 0xff,
    0x36, 0xcc, 0x36, 0xcc, 0x36, 0xcc, 0x36, 0xcc,
    0x26, 0x8c, 0x66, 0x8c, 0x4f, 0x1c, 0x5, 0x18,

    /* U+518D "再" */
    0x0, 0xc, 0xff, 0xfc, 0xc, 0x1, 0xff, 0xc3,
    0x31, 0x86, 0x63, 0xf, 0xfe, 0x19, 0x8c, 0x33,
    0x1f, 0xff, 0xfc, 0xc0, 0x61, 0x80, 0xc3, 0x7,
    0x86, 0x6, 0x0,

    /* U+529F "功" */
    0x0, 0x60, 0x2, 0x60, 0x7f, 0x60, 0x18, 0x64,
    0x1b, 0xfe, 0x18, 0x66, 0x18, 0x66, 0x18, 0x66,
    0x18, 0x66, 0x1f, 0xc6, 0xf8, 0xc6, 0x61, 0x86,
    0x1, 0xe, 0x6, 0x3c, 0x8, 0x18,

    /* U+540D "名" */
    0x7, 0x0, 0x38, 0xc0, 0xff, 0x6, 0xc, 0x18,
    0x60, 0x9b, 0x84, 0x7c, 0x20, 0xe0, 0x6, 0x10,
    0x7f, 0xe7, 0xc1, 0x83, 0x6, 0xc, 0x18, 0x3f,
    0xe0, 0xc1, 0x80,

    /* U+5BC6 "密" */
    0x1, 0x80, 0x10, 0xc2, 0xf, 0xff, 0xc, 0x0,
    0x8e, 0xdb, 0x80, 0x6b, 0x40, 0x73, 0x58, 0xff,
    0x2c, 0x6f, 0xf0, 0x38, 0xc0, 0xe, 0x67, 0x6,
    0x33, 0x3, 0x19, 0x81, 0x8c, 0xc1, 0xff, 0xe0,

    /* U+6210 "成" */
    0x0, 0xd8, 0x0, 0xc4, 0x7f, 0xfe, 0x70, 0xc0,
    0x70, 0xcc, 0x7e, 0xcc, 0x77, 0x78, 0x76, 0x78,
    0x76, 0x70, 0x76, 0x30, 0x6e, 0x7a, 0x64, 0xde,
    0xc1, 0xe, 0x82, 0x6,

    /* U+6237 "户" */
    0x2, 0x0, 0x3, 0x0, 0x86, 0x21, 0xff, 0xe3,
    0x0, 0xc6, 0x1, 0x8c, 0x3, 0x1f, 0xfe, 0x30,
    0xc, 0x60, 0x0, 0xc0, 0x1, 0x0, 0x6, 0x0,
    0x8, 0x0, 0x20, 0x0, 0x0,

    /* U+6B21 "次" */
    0x3, 0x81, 0x6, 0x1, 0x8c, 0x23, 0x3f, 0xe1,
    0x60, 0xc2, 0xb1, 0xa, 0x74, 0x18, 0xe0, 0x41,
    0xc1, 0x83, 0x81, 0x6, 0x82, 0x19, 0x86, 0x61,
    0x8d, 0x83, 0x94, 0x2, 0x0,

    /* U+6CE8 "注" */
    0x0, 0x0, 0x30, 0xc0, 0x18, 0x60, 0x18, 0x66,
    0x6f, 0xfe, 0x30, 0x60, 0x10, 0x60, 0x10, 0x64,
    0x27, 0xfe, 0x20, 0x60, 0x60, 0x60, 0x20, 0x60,
    0x30, 0x60, 0x30, 0x66, 0x2f, 0xff,

    /* U+6E05 "清" */
    0x30, 0x64, 0x1f, 0xfe, 0x0, 0x64, 0xb, 0xfe,
    0x70, 0x66, 0x33, 0x98, 0x13, 0xfc, 0x13, 0xc,
    0x23, 0xfc, 0x63, 0xc, 0x23, 0xfc, 0x23, 0xc,
    0x33, 0x7c, 0x23, 0x18,

    /* U+7528 "用" */
    0x20, 0x8, 0x7f, 0xf8, 0xc6, 0x31, 0x8c, 0x63,
    0x18, 0xc7, 0xff, 0x8c, 0x63, 0x18, 0xc6, 0x31,
    0x8c, 0x7f, 0xf8, 0xc6, 0x31, 0xc, 0x66, 0x18,
    0xc8, 0x33, 0xa0, 0x66, 0x0,

    /* U+767B "登" */
    0x0, 0x0, 0xd, 0x20, 0x7a, 0xe1, 0xb2, 0x63,
    0xc2, 0x83, 0xff, 0xc, 0x7, 0xaf, 0xfa, 0x18,
    0x30, 0x30, 0x60, 0x7f, 0xc0, 0x63, 0x80, 0x64,
    0x0, 0x91, 0xbf, 0xff, 0x80,

    /* U+7801 "码" */
    0x0, 0x0, 0x7, 0xfc, 0xfe, 0x18, 0x31, 0x98,
    0x31, 0x98, 0x61, 0x90, 0x6d, 0x90, 0x7d, 0x14,
    0xef, 0xfe, 0xec, 0x6, 0x6c, 0x36, 0x6d, 0xc6,
    0x7c, 0x6, 0x68, 0x3c, 0x60, 0x1c,

    /* U+786E "确" */
    0x1, 0x0, 0x1b, 0x3, 0xf7, 0xc1, 0x99, 0x82,
    0x22, 0x8c, 0xff, 0x9a, 0xdb, 0x3d, 0xfe, 0x6b,
    0x6d, 0xd6, 0xd9, 0xaf, 0xf3, 0x5b, 0x67, 0xa6,
    0xcd, 0x4d, 0x91, 0x1b, 0x0, 0x20,

    /* U+8BA4 "认" */
    0x30, 0xc0, 0x31, 0x80, 0x63, 0x0, 0x6, 0xf,
    0xc, 0x6, 0x18, 0xc, 0x38, 0x18, 0x70, 0x31,
    0xa0, 0x63, 0x60, 0xd6, 0x41, 0xd8, 0xc7, 0x21,
    0xc4, 0x81, 0xc2, 0x1, 0x0,

    /* U+8F93 "输" */
    0x18, 0x20, 0x30, 0x70, 0x34, 0x68, 0x7e, 0xc4,
    0x21, 0x1b, 0x78, 0x20, 0x79, 0xea, 0x5f, 0x2a,
    0x79, 0x2a, 0x19, 0xea, 0x1f, 0x2a, 0x79, 0xea,
    0x79, 0x2a, 0x19, 0x22, 0x19, 0x26,

    /* U+9646 "陆" */
    0x80, 0x61, 0xf8, 0xc3, 0x61, 0xb6, 0xbf, 0xfd,
    0x6, 0x1c, 0xc, 0x38, 0x19, 0x6b, 0xff, 0xd8,
    0x61, 0xbe, 0xcb, 0x79, 0x97, 0xf3, 0x2c, 0x66,
    0x58, 0xff, 0xb0, 0x81, 0x0
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 64, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 90, .box_w = 2, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 4, .adv_w = 113, .box_w = 5, .box_h = 6, .ofs_x = 1, .ofs_y = 7},
    {.bitmap_index = 8, .adv_w = 156, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 22, .adv_w = 150, .box_w = 8, .box_h = 15, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 37, .adv_w = 249, .box_w = 14, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 58, .adv_w = 206, .box_w = 12, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 76, .adv_w = 59, .box_w = 2, .box_h = 6, .ofs_x = 1, .ofs_y = 7},
    {.bitmap_index = 78, .adv_w = 102, .box_w = 5, .box_h = 16, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 88, .adv_w = 102, .box_w = 5, .box_h = 16, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 98, .adv_w = 125, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 105, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 116, .adv_w = 86, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -4},
    {.bitmap_index = 119, .adv_w = 94, .box_w = 4, .box_h = 1, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 120, .adv_w = 86, .box_w = 2, .box_h = 3, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 121, .adv_w = 102, .box_w = 6, .box_h = 16, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 133, .adv_w = 150, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 145, .adv_w = 150, .box_w = 6, .box_h = 12, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 154, .adv_w = 150, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 166, .adv_w = 150, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 177, .adv_w = 150, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 189, .adv_w = 150, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 201, .adv_w = 150, .box_w = 8, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 214, .adv_w = 150, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 225, .adv_w = 150, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 237, .adv_w = 150, .box_w = 8, .box_h = 13, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 250, .adv_w = 86, .box_w = 2, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 253, .adv_w = 86, .box_w = 3, .box_h = 13, .ofs_x = 0, .ofs_y = -4},
    {.bitmap_index = 258, .adv_w = 154, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 266, .adv_w = 154, .box_w = 8, .box_h = 5, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 271, .adv_w = 154, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 279, .adv_w = 121, .box_w = 5, .box_h = 13, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 288, .adv_w = 247, .box_w = 14, .box_h = 15, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 315, .adv_w = 191, .box_w = 12, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 333, .adv_w = 182, .box_w = 10, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 348, .adv_w = 179, .box_w = 10, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 363, .adv_w = 202, .box_w = 11, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 380, .adv_w = 171, .box_w = 10, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 395, .adv_w = 166, .box_w = 10, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 410, .adv_w = 194, .box_w = 11, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 427, .adv_w = 222, .box_w = 13, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 447, .adv_w = 108, .box_w = 6, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 456, .adv_w = 110, .box_w = 8, .box_h = 15, .ofs_x = -1, .ofs_y = -3},
    {.bitmap_index = 471, .adv_w = 196, .box_w = 12, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 489, .adv_w = 166, .box_w = 10, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 504, .adv_w = 257, .box_w = 15, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 527, .adv_w = 209, .box_w = 13, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 547, .adv_w = 201, .box_w = 11, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 564, .adv_w = 172, .box_w = 10, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 579, .adv_w = 201, .box_w = 11, .box_h = 16, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 601, .adv_w = 191, .box_w = 11, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 618, .adv_w = 152, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 630, .adv_w = 177, .box_w = 11, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 647, .adv_w = 209, .box_w = 12, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 665, .adv_w = 189, .box_w = 12, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 683, .adv_w = 279, .box_w = 17, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 709, .adv_w = 186, .box_w = 11, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 726, .adv_w = 179, .box_w = 10, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 741, .adv_w = 160, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 755, .adv_w = 95, .box_w = 4, .box_h = 16, .ofs_x = 2, .ofs_y = -3},
    {.bitmap_index = 763, .adv_w = 102, .box_w = 6, .box_h = 16, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 775, .adv_w = 95, .box_w = 4, .box_h = 16, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 783, .adv_w = 154, .box_w = 7, .box_h = 5, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 788, .adv_w = 151, .box_w = 8, .box_h = 1, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 789, .adv_w = 114, .box_w = 3, .box_h = 4, .ofs_x = 2, .ofs_y = 10},
    {.bitmap_index = 791, .adv_w = 149, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 802, .adv_w = 171, .box_w = 9, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 817, .adv_w = 144, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 826, .adv_w = 167, .box_w = 9, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 841, .adv_w = 147, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 850, .adv_w = 103, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 862, .adv_w = 152, .box_w = 9, .box_h = 13, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 877, .adv_w = 175, .box_w = 10, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 894, .adv_w = 89, .box_w = 4, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 901, .adv_w = 85, .box_w = 5, .box_h = 17, .ofs_x = -1, .ofs_y = -4},
    {.bitmap_index = 912, .adv_w = 165, .box_w = 9, .box_h = 14, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 928, .adv_w = 90, .box_w = 4, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 935, .adv_w = 258, .box_w = 14, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 951, .adv_w = 175, .box_w = 10, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 963, .adv_w = 159, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 974, .adv_w = 171, .box_w = 9, .box_h = 13, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 989, .adv_w = 163, .box_w = 9, .box_h = 13, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 1004, .adv_w = 127, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1012, .adv_w = 127, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1020, .adv_w = 99, .box_w = 5, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1028, .adv_w = 172, .box_w = 10, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1040, .adv_w = 147, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1051, .adv_w = 223, .box_w = 14, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1067, .adv_w = 153, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1078, .adv_w = 149, .box_w = 9, .box_h = 13, .ofs_x = 0, .ofs_y = -4},
    {.bitmap_index = 1093, .adv_w = 132, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1101, .adv_w = 97, .box_w = 6, .box_h = 16, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1113, .adv_w = 75, .box_w = 1, .box_h = 17, .ofs_x = 2, .ofs_y = -4},
    {.bitmap_index = 1116, .adv_w = 97, .box_w = 5, .box_h = 16, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1126, .adv_w = 154, .box_w = 8, .box_h = 3, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1129, .adv_w = 256, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1159, .adv_w = 256, .box_w = 16, .box_h = 16, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1191, .adv_w = 256, .box_w = 15, .box_h = 14, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1218, .adv_w = 256, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1248, .adv_w = 256, .box_w = 14, .box_h = 15, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 1275, .adv_w = 256, .box_w = 17, .box_h = 15, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1307, .adv_w = 256, .box_w = 16, .box_h = 14, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1335, .adv_w = 256, .box_w = 15, .box_h = 15, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 1364, .adv_w = 256, .box_w = 15, .box_h = 15, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 1393, .adv_w = 256, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1423, .adv_w = 256, .box_w = 16, .box_h = 14, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1451, .adv_w = 256, .box_w = 15, .box_h = 15, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1480, .adv_w = 256, .box_w = 15, .box_h = 15, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1509, .adv_w = 256, .box_w = 16, .box_h = 15, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 1539, .adv_w = 256, .box_w = 15, .box_h = 16, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 1569, .adv_w = 256, .box_w = 15, .box_h = 15, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1598, .adv_w = 256, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1628, .adv_w = 256, .box_w = 15, .box_h = 15, .ofs_x = 1, .ofs_y = -1}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/

static const uint16_t unicode_list_1[] = {
    0x0, 0x27, 0x28, 0x13a, 0x2a8, 0xa61, 0x10ab, 0x10d2,
    0x19bc, 0x1b83, 0x1ca0, 0x23c3, 0x2516, 0x269c, 0x2709, 0x3a3f,
    0x3e2e, 0x44e1
};

/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 32, .range_length = 95, .glyph_id_start = 1,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    },
    {
        .range_start = 20837, .range_length = 17634, .glyph_id_start = 96,
        .unicode_list = unicode_list_1, .glyph_id_ofs_list = NULL, .list_length = 18, .type = LV_FONT_FMT_TXT_CMAP_SPARSE_TINY
    }
};

/*-----------------
 *    KERNING
 *----------------*/


/*Map glyph_ids to kern left classes*/
static const uint8_t kern_left_class_mapping[] =
{
    0, 0, 0, 1, 2, 0, 0, 3,
    1, 4, 5, 6, 0, 7, 8, 7,
    9, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 10, 10, 0, 0, 0,
    11, 12, 13, 14, 15, 16, 17, 18,
    19, 20, 20, 21, 22, 23, 20, 24,
    25, 26, 25, 27, 28, 29, 30, 31,
    32, 33, 34, 35, 4, 36, 5, 0,
    37, 0, 38, 39, 40, 41, 42, 43,
    44, 45, 46, 47, 48, 41, 45, 45,
    39, 39, 49, 50, 51, 52, 53, 54,
    54, 55, 54, 56, 4, 0, 5, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0
};

/*Map glyph_ids to kern right classes*/
static const uint8_t kern_right_class_mapping[] =
{
    0, 0, 1, 2, 3, 0, 0, 4,
    2, 5, 6, 7, 0, 8, 9, 10,
    11, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 12, 13, 0, 0, 0,
    14, 15, 16, 17, 18, 17, 17, 17,
    18, 17, 17, 19, 17, 17, 20, 20,
    18, 17, 18, 17, 21, 22, 23, 24,
    25, 26, 27, 28, 5, 29, 6, 0,
    30, 0, 31, 32, 33, 33, 33, 34,
    35, 32, 36, 37, 32, 32, 38, 38,
    33, 39, 33, 38, 40, 41, 42, 43,
    43, 44, 45, 46, 5, 0, 6, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0
};

/*Kern values between classes*/
static const int8_t kern_class_values[] =
{
    0, 0, 0, 0, -4, 0, 0, -35,
    0, -35, -23, 0, 0, 0, 0, -38,
    0, -5, -3, 0, -4, 6, -2, 0,
    0, -1, 0, 0, 0, 0, -11, 0,
    -13, -6, -14, -3, 0, -3, -6, -11,
    -3, -3, 0, -3, 0, -4, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -4, 0, 0, 0, 0, -11, 0, 5,
    0, 0, 3, 0, 0, -3, -3, -3,
    -4, 0, 0, 0, 0, 0, 0, -1,
    -1, 0, 0, 0, 0, 0, 2, 0,
    5, 0, 5, 0, 0, 0, 0, 0,
    0, -9, 0, -1, -5, -1, 0, 0,
    0, 0, 0, 0, 0, 0, -3, 0,
    0, -17, -9, -19, -18, 0, -18, 0,
    0, 0, 0, 0, -3, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -3, -8, -18, 3,
    0, 0, -11, 0, 0, -9, -9, 0,
    0, -7, 0, -6, 19, 0, -4, 0,
    -2, 0, 0, 0, -1, 0, 0, 0,
    -3, 0, -8, -4, 0, 0, 33, -3,
    0, -6, -3, -6, -6, -4, 3, -4,
    0, 0, 0, 0, -3, -18, 0, -11,
    0, -11, -5, 0, 0, 0, 0, -1,
    0, 0, 0, 0, 0, -6, -6, -9,
    -9, -6, -9, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -28, 0, -28,
    0, 0, 0, 0, 0, -35, 0, -4,
    -4, 0, 0, 5, 0, 0, 0, -1,
    0, 0, 0, 0, -11, 0, -10, -6,
    -13, 0, 0, -1, -2, -8, 0, -3,
    0, -3, 0, -5, 0, -23, 0, 0,
    -12, -10, -35, 0, -9, 0, 0, 0,
    0, 0, 0, 0, 0, -12, 3, 0,
    0, -25, -18, -37, -35, 0, -30, 0,
    -35, 0, -5, -1, -7, -3, -3, 0,
    7, 0, -8, -2, -10, -12, -25, 0,
    -11, -3, 0, 0, 0, 0, 0, -11,
    0, -9, 0, -9, -8, 0, 0, 0,
    0, -7, 0, 3, -6, -3, -1, -18,
    -3, -16, -15, -13, -17, -2, -9, 0,
    0, -2, 2, -1, 1, 0, 0, 0,
    0, 0, 0, 0, -1, -6, -2, 0,
    0, 0, -6, -9, -9, 0, 0, -37,
    -17, -37, -29, -6, -6, 0, -9, -23,
    0, 0, 0, 0, 0, 1, 0, 2,
    2, 0, 0, 0, 0, 0, -13, 0,
    -9, -1, -12, 0, 0, -6, -5, -8,
    0, -6, 0, -5, 0, -8, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    4, 0, 0, -1, -4, -8, -8, -1,
    -12, 0, 0, 0, 0, 0, -2, 0,
    0, 0, 0, 0, -1, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -13, 0, -28, 0, -28, -19, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -8, 0, -8, 0, 0, 0, 0,
    0, -10, -3, 4, -4, -4, 0, -3,
    -5, -7, -7, -7, -6, 0, 0, -23,
    0, -3, 0, -3, -2, 0, 0, 0,
    -2, 0, 0, 0, 0, -1, 1, 0,
    0, -35, 0, 0, 0, -7, -32, 0,
    -8, 0, 0, 0, 0, -1, 0, 2,
    -2, -8, -4, -1, 0, -19, -17, -31,
    -26, 0, -26, 0, -17, 0, -2, 0,
    -5, 0, -2, -1, -3, 0, -8, 0,
    -7, -8, -15, 0, -14, 0, 0, -7,
    0, 0, 0, -4, -4, -5, 3, -5,
    -8, 0, 0, 0, 3, -9, -5, -1,
    -3, -3, 0, -6, -7, -13, -9, -8,
    -13, -1, -4, -12, 0, -3, 1, -3,
    -1, 0, 0, 0, -3, 0, 0, -3,
    -3, -4, -2, 0, 0, 6, 0, 0,
    0, 2, 2, 0, 0, 0, 0, 1,
    1, 0, 1, -1, 0, -1, 0, 0,
    0, 0, -4, -2, -2, 0, -3, 0,
    0, -1, 0, 0, 0, 0, 0, 0,
    0, 0, -3, 0, 0, -4, -4, -1,
    -4, 0, 0, -3, 0, -3, 0, -6,
    -1, -12, 2, -12, -9, 0, 0, 0,
    2, -16, -6, 4, -4, -5, 0, -5,
    -6, -11, -12, -12, -14, -2, -4, -24,
    -3, -3, 0, 0, -3, 0, 0, 0,
    -3, -3, 0, 0, 0, -3, 0, -1,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -3, -1, 0, 0, 0, -5, -3,
    -3, -1, -3, 0, 0, 0, 0, 0,
    -1, 0, -1, 0, 0, 0, -5, 0,
    -3, -4, -8, 0, -7, 0, 0, 3,
    0, -8, -5, 0, 2, -28, -7, -28,
    -21, -4, -4, 0, -11, -25, -2, -3,
    -1, -1, 0, 3, -1, 0, 0, -1,
    0, -1, 5, -37, -14, -2, -14, -9,
    -16, -5, -4, -8, -13, -14, -3, -8,
    -8, -11, -8, -9, 0, -3, 0, 0,
    0, 0, -3, -3, 4, -3, -6, 0,
    0, 0, 2, -6, -2, 3, -3, -3,
    0, -6, -6, -10, -10, -5, -10, -5,
    -3, -11, 0, -1, 0, 0, 0, 0,
    0, 0, -3, 0, 0, -1, -4, -5,
    -4, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -4, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -6, 0, -8, -3, -4, 0, -1, 0,
    -9, -4, -4, -9, -9, 0, -8, 0,
    0, 0, 0, -6, -5, 0, 0, -17,
    -3, -17, -13, -6, -6, 0, -7, -13,
    -1, -4, -1, -3, -3, 0, -3, 0,
    0, -3, 0, -3, 0, -23, -10, 0,
    -8, -9, -9, -3, -3, -6, -11, -8,
    -6, -9, -9, -8, -8, -8, 0, -3,
    0, 0, -3, 0, -4, 0, -8, 0,
    0, 0, 0, -1, 0, 3, 0, -8,
    -3, 1, 0, -3, -5, -2, -2, 0,
    -3, 2, 0, 0, -2, 0, -7, 0,
    -2, 0, -3, 0, -8, 0, -8, -8,
    -14, 0, -14, 0, 0, -37, 0, 0,
    0, -5, -28, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -3, -3, -4, -1,
    -2, -20, -13, -29, -25, -2, -24, -1,
    -13, 0, 0, 0, 0, -1, 0, 0,
    0, 0, -4, 0, -2, -4, -13, 0,
    -11, 0, 0, 0, 0, -6, -3, 0,
    0, -12, -3, -12, -14, -5, -5, 0,
    -4, -13, -2, -5, -1, 0, -2, 0,
    -3, 0, 0, -4, 0, -3, 0, -17,
    -8, 0, -8, -7, -8, -5, -5, -6,
    -11, -8, -6, -8, -8, -9, -8, -8,
    0, -5, 0, 0, 0, -6, -4, -10,
    3, -10, -3, 0, 0, 0, 6, -10,
    -4, 4, -3, -4, 0, -3, -5, -9,
    -6, -8, -9, 0, -1, -17, 0, -1,
    0, -1, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 3,
    0, -7, -3, -4, 6, -33, -1, -33,
    -18, 2, 2, -1, -3, -22, -3, 1,
    -3, -1, 1, 2, -4, -3, -3, -7,
    -5, 0, 2, -46, -4, -3, -6, 0,
    -4, 0, 0, -1, 0, -3, 2, 0,
    3, 0, 4, 0, 0, -13, 0, 0,
    -3, -3, -7, 0, -5, 0, 0, 0,
    0, -1, 0, 3, 0, -5, -4, 1,
    0, -11, -13, -16, -14, 1, -14, 1,
    -8, 4, -1, 0, -4, 0, -1, 0,
    0, 0, -5, 0, -4, -6, -7, 0,
    -7, 0, 0, -3, 0, 0, 0, -4,
    0, -4, 0, -4, -3, 0, 0, 0,
    1, -6, -1, 0, -2, -1, -2, -4,
    -6, -6, -6, -4, -7, -3, 0, -14,
    0, -1, 0, -2, -1, 0, 0, 0,
    -3, 0, -3, -3, -5, -3, -5, 0,
    0, 6, 0, -9, -6, 0, 5, -25,
    -18, -25, -19, -1, -1, 0, -9, -20,
    0, -3, -1, -1, -1, 2, -3, 0,
    0, -2, 0, 0, 7, -28, -15, 0,
    -20, -5, -14, -3, -3, -9, -17, -14,
    -3, -13, -13, -15, -13, -17, 0, -1,
    0, -11, -6, -3, 0, -24, -5, -24,
    -21, -6, -6, -1, -6, -22, -5, -8,
    -4, -3, -5, -3, -4, -3, -1, -3,
    0, -3, 0, -27, -14, -2, -12, -8,
    -14, -8, -5, -7, -13, -11, -8, -12,
    -9, -13, -11, -12, 0, 0, 0, -18,
    -12, 0, 0, -41, -18, -41, -26, -11,
    -11, 0, -18, -33, 0, -12, 0, 0,
    -6, 0, -2, 1, 1, 0, 1, -3,
    3, -48, -23, -1, -23, -12, -25, -9,
    -8, -18, -19, -23, -11, -18, -14, -20,
    -16, -19, 0, 0, 0, -17, -11, 0,
    0, -37, -17, -37, -25, -11, -11, 0,
    -20, -30, 0, -10, 0, -1, -6, 0,
    -2, 1, 1, 0, 1, -3, 3, -42,
    -23, -1, -24, -11, -26, -8, -7, -14,
    -17, -20, -8, -17, -13, -18, -13, -19,
    0, -1, 0, -3, -6, 0, -1, 0,
    -13, 0, 0, -1, -1, 0, 0, 0,
    0, -8, -1, 0, -2, -3, -3, 0,
    0, 0, 0, 1, 3, 0, -3, 0,
    -9, 0, 0, -1, -2, 0, -9, -2,
    -8, -11, -19, 0, -15, 0, 0, 0,
    0, -16, -12, -1, 0, -27, -20, -27,
    -25, -14, -14, 0, -17, -26, 0, -13,
    0, 0, -9, 1, 0, 1, 1, 0,
    0, 0, 6, -30, -22, -1, -25, -14,
    -24, -11, -8, -17, -22, -23, -16, -21,
    -17, -20, -17, -24, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 1, 0, 0, -1, 0, 0,
    -1, -3, -4, -2, -2, 0, -2, 0,
    0, 0, 0, 0, -1, 0, 0, 0,
    0, 0, -3, 0, -1, -5, -6, 0,
    -6, 0, 0, -23, 0, 0, 0, 0,
    0, 2, -8, 2, 0, 0, 0, 0,
    0, 0, 0, -7, 24, -3, -3, -20,
    -18, -26, -23, -3, -20, -3, -29, 0,
    -3, 0, -3, -3, 4, 0, 31, 0,
    0, -3, -5, -5, -9, 0, 6, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -3, 0,
    0, -18, 18, 0, -6, -28, -28, -45,
    -42, 0, -31, 0, 0, 0, -8, 0,
    -15, 0, 0, 0, 13, 0, -6, -6,
    -17, -14, -24, 0, -12, 0, -1, -18,
    0, 0, 0, -4, -13, 0, -2, 0,
    0, 0, 0, -2, 0, 1, -2, -5,
    -5, 0, 0, -17, -12, -24, -23, 0,
    -22, 0, -13, 0, 0, 0, 0, 0,
    -2, 0, 0, 0, -5, 0, 0, -2,
    -5, 0, -4, 0, -1, -14, 0, 0,
    0, -6, -10, -7, 2, -7, -5, -2,
    -2, -3, 1, -13, -6, 0, -7, -5,
    -1, -17, -11, -22, -20, -8, -22, -1,
    -8, -15, -1, -1, 1, 0, 0, 0,
    0, 0, -2, 0, -1, -1, -1, -5,
    -3, 0, 0, -3, 0, 0, 0, -5,
    -2, -3, 0, -3, -3, 0, 0, -1,
    -1, -5, -6, 0, -8, -3, -1, -13,
    -9, -19, -18, -7, -18, -1, -6, -9,
    -1, -5, -1, 0, 0, 0, 0, 0,
    -3, 0, -1, -1, -3, -4, -1, 0,
    0, -6, 0, -3, 0, -2, -6, -1,
    -3, -1, 0, 0, 0, -5, -1, 0,
    0, -1, -2, 0, 0, -6, -6, -9,
    -9, 0, -12, 0, -1, 0, -2, 0,
    0, 0, -2, 0, 0, 0, -4, 0,
    0, -2, -3, 0, -3, 0, 0, -8,
    0, 0, 0, -6, -7, -4, 0, -4,
    -2, 0, 0, -2, 0, -5, -3, 0,
    -6, -3, -1, -15, -8, -19, -16, -6,
    -20, -1, -8, -11, -1, -4, 0, -1,
    0, 0, 0, 0, -2, 0, 0, 0,
    -1, -1, -1, 0, 13, 27, 0, 0,
    0, 27, 20, -8, -7, -8, -3, 0,
    0, 13, -1, -3, 14, 1, 15, 16,
    7, 20, 17, 22, 22, 18, 22, 16,
    30, -4, 0, -3, -4, 0, -1, 9,
    9, 0, 0, 0, 0, -2, 3, 0,
    3, 0, -1, 0, 0, -7, 0, -1,
    -1, 0, -4, 0, 6, 0, 0, -1,
    -1, 0, -4, 0, 20, -1, 0, -6,
    -9, -11, -13, 0, -16, 0, -6, 0,
    -4, -2, -3, 0, -2, 0, 15, 0,
    -1, 0, 0, 0, 2, 0, 3, 0,
    -1, -17, 0, -1, 0, -6, -16, 0,
    0, 0, 0, 0, 0, -3, 0, 0,
    -1, -2, -6, 0, 0, -18, -10, -25,
    -22, 0, -21, 0, -14, 0, -1, 0,
    0, 0, 0, 0, 0, 0, -4, 0,
    -1, -1, -7, 0, -7, 0, -1, -2,
    0, -3, 0, 0, -3, 0, 0, 0,
    0, 0, 0, -2, 0, 0, -1, 0,
    0, 0, 0, -7, -7, -8, -7, 0,
    -7, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -2, 0, 0, 0,
    -3, 0, -3, 0, 0, -1, 0, -4,
    0, 3, -3, -6, -1, -6, -2, -5,
    -5, -2, 0, -5, -3, -2, 6, -3,
    0, -3, -6, -7, -6, -3, -6, 0,
    0, -12, -1, -2, 0, 0, -2, 0,
    5, 0, -2, 0, 0, 0, 0, -1,
    0, -1, -3, -5, 0, -3, 0, -6,
    -4, -1, -9, -1, 0, -3, -3, -4,
    0, 3, -1, -2, -8, 1, 0, -15,
    -11, -18, -15, 0, -19, 2, -6, 0,
    0, 0, -5, 0, 0, 0, 0, 0,
    -4, -1, -1, -3, 0, 0, 0, 1,
    0, -8, 0, -3, 0, 2, -5, 1,
    -1, -2, 5, -1, 9, -2, 0, -5,
    -6, -1, 14, -4, 0, -14, -12, -20,
    -17, -4, -20, -1, -6, -3, -3, -1,
    -1, 0, 0, 0, 18, -1, 0, 0,
    0, 0, 0, -1, 3, -1, -1, 1,
    0, -10, 0, -9, 0, -27, -7, -27,
    -15, -2, -2, -4, -4, -18, -8, 0,
    -8, -6, 0, -3, -8, -12, -11, -16,
    -15, -3, -3, -26, -5, -5, -5, 0,
    -5, 0, 0, 0, 0, -2, 3, 0,
    4, 0, 4, 0, -1, -9, 0, 0,
    0, -7, -5, -5, 0, -5, -3, 0,
    0, -3, 0, -4, -4, 0, -7, -4,
    0, -10, -8, -19, -16, -1, -23, -1,
    -10, -12, -1, -4, 0, 0, -1, 0,
    0, 0, -3, 0, 0, -1, -1, -1,
    -1, 0, 0, -2, 0, 0, 0, 0,
    0, 0, -6, 0, 0, 0, 0, -3,
    0, 2, -1, 0, -4, 0, 0, -4,
    -6, -10, -8, 0, -11, 1, -2, 1,
    0, 0, 0, 0, 0, 0, 0, 0,
    -1, 1, 0, -1, 2, 0, 0, 1,
    0, -10, 0, -1, 0, -3, -8, 0,
    0, 0, 0, -2, -2, -3, 0, 0,
    0, -2, -6, 0, 0, -14, -8, -18,
    -16, 0, -17, 0, -7, 0, 0, 0,
    -1, 0, 0, 0, 0, 0, -3, 1,
    0, 0, -4, 0, -4, 0, -1, -2,
    0, -12, 0, -12, -2, -29, -7, -29,
    -15, -3, -3, -6, -6, -23, -9, 0,
    -12, -8, -1, -12, -9, -14, -12, -15,
    -17, -7, 0, -29, -6, -7, -6, 0,
    -6, 0, 0, 0, 0, -4, 1, 0,
    2, 0, 0, 0, 0, -3, 0, -3,
    0, -5, -5, 0, -10, 0, 0, 0,
    0, -3, -1, 1, 0, -3, -8, 0,
    0, -15, -11, -19, -17, 0, -20, 0,
    -3, 0, -1, 0, -5, 0, -2, 0,
    -2, 0, -5, 0, -1, -3, 0, 1,
    0, 0, 0, -1, 0, 0, 0, -4,
    -3, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -3, 0, 0, -11,
    -8, -17, -15, 0, -18, 0, -3, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -2, 0, 0, 0, 1, 0, 1, 0
};


/*Collect the kern class' data in one place*/
static const lv_font_fmt_txt_kern_classes_t kern_classes =
{
    .class_pair_values   = kern_class_values,
    .left_class_mapping  = kern_left_class_mapping,
    .right_class_mapping = kern_right_class_mapping,
    .left_class_cnt      = 56,
    .right_class_cnt     = 46,
};

/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = &kern_classes,
    .kern_scale = 16,
    .cmap_num = 2,
    .bpp = 1,
    .kern_classes = 1,
    .bitmap_format = 0,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif
};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t ui_font_Font2 = {
#else
lv_font_t ui_font_Font2 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 18,          /*The maximum line height required by the font*/
    .base_line = 4,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -2,
    .underline_thickness = 1,
#endif
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if UI_FONT_FONT2*/

