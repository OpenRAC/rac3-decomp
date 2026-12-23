#include "common.h"

typedef struct {
    u8 p0[4];
    s32 n[16];
    s32 b[16];
    s32 a[16];
    u8 p1[0x188 - 0xC4];
} Rec188;

/* localdecomp:start func_L22_003B7380 */
extern s32 D_L22_001DE510;
extern f32 D_L22_001DE4B8;
extern f32 D_L22_001DE4BC;
extern f32 D_L22_001DE4C0;
extern f32 D_L22_001DE4C4;
extern f32 D_L22_001DE4C8;
extern f32 D_L22_001DE4CC;
extern f32 D_L22_001DE4D0;
extern f32 D_L22_001DE4D4;
extern f32 D_L22_001DE4D8;
extern f32 D_L22_001DE514;
extern f32 D_L22_001DE4A0;
extern f32 D_L22_001DE4A4;
extern s32 D_L22_001DE4FC;
__asm__(".extern D_L22_001DE510, 4");
__asm__(".extern D_L22_001DE4B8, 4");
__asm__(".extern D_L22_001DE4BC, 4");
__asm__(".extern D_L22_001DE4C0, 4");
__asm__(".extern D_L22_001DE4C4, 4");
__asm__(".extern D_L22_001DE4C8, 4");
__asm__(".extern D_L22_001DE4CC, 4");
__asm__(".extern D_L22_001DE4D0, 4");
__asm__(".extern D_L22_001DE4D4, 4");
__asm__(".extern D_L22_001DE4D8, 4");
__asm__(".extern D_L22_001DE514, 4");
__asm__(".extern D_L22_001DE4A0, 4");
__asm__(".extern D_L22_001DE4A4, 4");
__asm__(".extern D_L22_001DE4FC, 4");
extern void func_L01_004D8BB0_003B7380(s32);
extern s32 func_003B5060(s32);
extern s32 func_003E8630(s32, s32);
extern s32 func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E51F8(s32);
extern s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517190(s32, s32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_003E8348(s32, s32);

/* Creates the GUI elements of the button conversation under one root group: the text panel, two
   time-line backgrounds, the center markers and two rows of 16 note slots (the pattern to play
   and the player's own input). */
void func_L22_003B7380(void) {
    s32 i;

    func_L01_004D8BB0_003B7380(0);
    func_003B5060(0x120094);
    func_003B5060(0x120093);
    func_003E8630(0x120094, 0x120093);
    func_003B5060(0x120076);
    func_003E8630(0x120094, 0x120076);
    func_003B5060(0x120087);
    func_003E8630(0x120094, 0x120087);
    func_003B5060(0x120065);
    func_003E8630(0x120094, 0x120065);
    func_003B5060(0x120054);
    func_003E8630(0x120094, 0x120054);
    func_003B5060(0x120032);
    func_003E8630(0x120094, 0x120032);
    func_003B5060(0x120043);
    func_003E8630(0x120094, 0x120043);
    func_003B5060(0x120021);
    func_003E8630(0x120094, 0x120021);
    func_003B5060(0x120010);
    func_003E8630(0x120094, 0x120010);
    func_003E8EF0(0x120091, 0x7B, D_L22_001DE510, D_L22_001DE4B8, D_L22_001DE4BC, 1.0f, 1.0f, 0.0f);
    func_003E8630(0x120093, 0x120091);
    func_003E8EF0(0x120089, 0x7A, 0x331465B7, D_L22_001DE4B8, D_L22_001DE4BC, 1.0f, 1.0f, 0.0f);
    func_003E8630(0x120093, 0x120089);
    func_003E8EF0(0x120088, 0x78, 0x332299DE, D_L22_001DE4B8, D_L22_001DE4BC, 1.0f, 1.0f, 0.0f);
    func_003E8630(0x120093, 0x120088);
    func_003E8EF0(0x12008A, 0x79, 0x8066CCFF, D_L22_001DE4B8, D_L22_001DE4BC, 1.0f, 1.0f, 0.0f);
    func_003E8630(0x120093, 0x12008A);
    func_003E51F8(0x12008B);
    func_L01_005170B8(0x12008B, 0x8066CCFF);
    func_L01_00517538(0x12008B, D_L22_001DE4C0, D_L22_001DE4C0 * D_L22_001DE514);
    func_L01_00516470(0x12008B, D_L22_001DE4C4, D_L22_001DE4CC);
    func_L01_00517190(0x12008B, 0xED43);
    func_L01_00516B90(0x12008B, 3, 3);
    func_003E8630(0x120093, 0x12008B);
    func_003E51F8(0x12008C);
    func_L01_005170B8(0x12008C, 0x8066CCFF);
    func_L01_00517538(0x12008C, -D_L22_001DE4C0, D_L22_001DE4C0 * D_L22_001DE514);
    func_L01_00516470(0x12008C, D_L22_001DE4C8, D_L22_001DE4CC);
    func_L01_00517190(0x12008C, 0xED43);
    func_L01_00516B90(0x12008C, 3, 3);
    func_003E8630(0x120093, 0x12008C);
    func_003E51F8(0x12008D);
    func_L01_005170B8(0x12008D, func_0038DBD8(0x8066CCFF, 0x80008000, 0.75f));
    func_L01_00517538(0x12008D, D_L22_001DE4D0, D_L22_001DE4D0 * D_L22_001DE514);
    func_L01_00516470(0x12008D, D_L22_001DE4D4, D_L22_001DE4D8);
    func_L01_00517190(0x12008D, 0xED44);
    func_L01_00516B90(0x12008D, 3, 3);
    func_003E8630(0x120093, 0x12008D);
    func_003E51F8(0x12008E);
    func_L01_005170B8(0x12008E, func_0038DBD8(0x8066CCFF, 0x80000080, 0.75f));
    func_L01_00517538(0x12008E, D_L22_001DE4D0, D_L22_001DE4D0 * D_L22_001DE514);
    func_L01_00516470(0x12008E, D_L22_001DE4D4, D_L22_001DE4D8);
    func_L01_00517190(0x12008E, 0xED45);
    func_L01_00516B90(0x12008E, 3, 3);
    func_003E8630(0x120093, 0x12008E);
    for (i = 0; i < 16; i++) {
        func_003E51F8(i + 0x120044);
        func_L01_00517538(i + 0x120044, D_L22_001DE4A0, D_L22_001DE4A0);
        func_003E8630(0x120054, i + 0x120044);
        func_003E51F8(i + 0x120055);
        func_L01_00517538(i + 0x120055, D_L22_001DE4A0, D_L22_001DE4A0);
        func_L01_005170B8(i + 0x120055, D_L22_001DE4FC);
        func_003E8630(0x120065, i + 0x120055);
        func_003E8EF0(i + 0x120066, 0x7C, 0x332299DE, -1.0f, -1.0f, D_L22_001DE4A4, D_L22_001DE4A4, 0.0f);
        func_003E8630(0x120076, i + 0x120066);
        func_003E8EF0(i + 0x120077, 0x7D, 0x332299DE, -1.0f, -1.0f, D_L22_001DE4A4, D_L22_001DE4A4, 0.0f);
        func_003E8630(0x120087, i + 0x120077);
        func_003E51F8(i + 0x120000);
        func_L01_00517538(i + 0x120000, D_L22_001DE4A0, D_L22_001DE4A0);
        func_003E8630(0x120010, i + 0x120000);
        func_003E51F8(i + 0x120011);
        func_L01_00517538(i + 0x120011, D_L22_001DE4A0, D_L22_001DE4A0);
        func_L01_005170B8(i + 0x120011, D_L22_001DE4FC);
        func_003E8630(0x120021, i + 0x120011);
        func_003E8EF0(i + 0x120022, 0x7C, 0x332299DE, -1.0f, -1.0f, D_L22_001DE4A4, D_L22_001DE4A4, 0.0f);
        func_003E8630(0x120032, i + 0x120022);
        func_003E8EF0(i + 0x120033, 0x7D, 0x332299DE, -1.0f, -1.0f, D_L22_001DE4A4, D_L22_001DE4A4, 0.0f);
        func_003E8630(0x120043, i + 0x120033);
    }
    func_003E8348(0, 0x120094);
}
/* localdecomp:end func_L22_003B7380 */

/* localdecomp:start func_L22_003B7A70 */
extern void func_0038E150(s32);
extern s32 func_0038E548(u8 *, s32, f32);
extern u8 D_L22_002A21B0[];
extern s32 D_L22_001DE518;
__asm__(".extern D_L22_001DE518, 4");

/* Copies a string into the buffer D_L22_002A21B0 (at most 255 bytes), breaking lines at spaces
   with byte 1 so that no line is wider than D_L22_001DE518 pixels. Bytes with the top bit set
   start a two-byte character. */
void func_L22_003B7A70(s32 text) {
    u8 *src;
    u8 *text_start;
    s32 line_width;
    u8 *dst;
    u8 *dst_end;

    func_0038E150(1);
    src = (u8 *)text;
    text_start = src;
    line_width = 0;
    dst = D_L22_002A21B0;
    dst_end = dst + 0xFF;
    for (; *src != 0 && dst != dst_end; dst++) {
        *dst = *src;
        if (*dst & 0x80) {
            if (dst <= dst_end) {
                dst[1] = src[1];
            }
        }
        if (*dst & 0x80) {
            if (dst < dst_end) {
                dst[2] = 0;
            }
        } else {
            if (dst <= dst_end) {
                dst[1] = 0;
            }
        }
        if (func_0038E548(dst, (*dst & 0x80) ? 2 : 1, 1.0f) <= 20) {
            line_width += func_0038E548(dst, (*dst & 0x80) ? 2 : 1, 1.0f);
        } else {
            line_width += 20;
        }
        if (D_L22_001DE518 < line_width) {
            if (*src != ' ') {
                if (src == text_start) {
                    *dst = 0;
                    return;
                }
                do {
                    src--;
                    dst--;
                } while (*src != ' ' && src != text_start);
            }
            if (src == text_start) {
                break;
            }
            line_width = 0;
            *dst = 1;
        }
        if (*dst & 0x80) {
            dst++;
            src++;
        }
        src++;
    }
    *dst = 0;
}
/* localdecomp:end func_L22_003B7A70 */

/* localdecomp:start func_L22_003B7C20 */
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_0038DBD8_003B7C20(s32, s32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L01_00517190(s32, s32);
extern s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_005168F0(s32, f32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_005169C8(s32, f32);
extern s32 D_L22_001DF8C0;
__asm__(".extern D_L22_001DF8C0, 16");
extern s32 D_L22_001DE490;
__asm__(".extern D_L22_001DE490, 4");
extern f32 D_L22_001DE494;
__asm__(".extern D_L22_001DE494, 4");
extern f32 D_L22_001DE498;
__asm__(".extern D_L22_001DE498, 4");
extern f32 D_L22_001DE49C;
__asm__(".extern D_L22_001DE49C, 4");
extern f32 D_L22_001DE4A8;
__asm__(".extern D_L22_001DE4A8, 4");
extern f32 D_L22_001DE4AC;
__asm__(".extern D_L22_001DE4AC, 4");
extern f32 D_L22_001DE4B0;
__asm__(".extern D_L22_001DE4B0, 4");
extern f32 D_L22_001DE4B4;
__asm__(".extern D_L22_001DE4B4, 4");
extern f32 D_L22_001DE4F8;
__asm__(".extern D_L22_001DE4F8, 4");
extern s32 D_L22_001DE51C;
__asm__(".extern D_L22_001DE51C, 4");
extern s32 D_L22_001DE520;
__asm__(".extern D_L22_001DE520, 4");
extern s32 D_L22_001DE524;
__asm__(".extern D_L22_001DE524, 4");

/* Lowers *alpha to the fraction (from - to) / fade_width where that is smaller. */
static __inline__ void fade_003B7C20(f32 *alpha, f32 from, f32 to, f32 fade_width) {
    f32 fraction = (from - to) / fade_width;
    if (!(*alpha < fraction)) {
        *alpha = fraction;
    }
}

/* Draws one note of the conversation time-line as an icon and a bar from x0 to x1 (screen
   fractions), fading it near the ends of the line. kind picks the button icon (1 to 8; 0 or -1
   hides the note) and pulse makes the bar flash red. */
void func_L22_003B7C20(s32 id, s32 kind, s32 pulse, f32 x0, f32 x1, f32 y) {
    f32 alpha;
    f32 pulse_amount;
    f32 icon_angle;
    f32 icon_x;
    f32 length;
    s32 sprite;
    s32 icon_colour;
    s32 visible;
    s32 bar_colour;
    s32 bar_colour2;

    alpha = 1.0f;
    if (x0 < D_L22_001DE498 + D_L22_001DE494) {
        fade_003B7C20(&alpha, x1, D_L22_001DE498, D_L22_001DE494);
        if (x0 < D_L22_001DE498) {
            x0 = D_L22_001DE498;
        }
    } else if (D_L22_001DE49C - D_L22_001DE494 < x1) {
        fade_003B7C20(&alpha, D_L22_001DE49C, x0, D_L22_001DE494);
        if (D_L22_001DE49C < x1) {
            x1 = D_L22_001DE49C;
        }
    }

    sprite = 0;
    visible = 1;
    icon_angle = 0.0f;
    icon_colour = 0;
    switch (kind) {
    case -1:
    case 0:
        visible = 0;
        break;
    case 1:
        icon_colour = 0x80808080;
        sprite = 0xED29;
        break;
    case 2:
        icon_colour = 0x80808080;
        sprite = 0xED27;
        break;
    case 3:
        icon_colour = 0x80808080;
        sprite = 0xED2A;
        break;
    case 4:
        icon_colour = 0x80808080;
        sprite = 0xED28;
        break;
    case 5:
        sprite = 0xED2B;
        icon_colour = D_L22_001DE490;
        break;
    case 6:
        sprite = 0xED2B;
        icon_angle = -1.5707964f;
        icon_colour = D_L22_001DE490;
        break;
    case 7:
        sprite = 0xED2B;
        icon_angle = 3.1415927f;
        icon_colour = D_L22_001DE490;
        break;
    case 8:
        icon_colour = D_L22_001DE490;
        sprite = 0xED2B;
        icon_angle = 1.5707964f;
        break;
    }

    if (alpha <= 0.0f || !visible) {
        func_L01_00516AA0(id, 1, 0);
        func_L01_00516AA0(id + 0x11, 1, 0);
        func_L01_00516AA0(id + 0x22, 1, 0);
        func_L01_00516AA0(id + 0x33, 1, 0);
        return;
    }

    func_L01_00516AA0(id, 1, 1);
    func_L01_00516AA0(id + 0x11, 1, 1);
    func_L01_00516AA0(id + 0x22, 1, 1);
    func_L01_00516AA0(id + 0x33, 1, 1);
    bar_colour = 0x332299DE;
    bar_colour2 = func_0038DBD8_003B7C20(0x8066CCFF, 0x332299DE, 0.5f);
    if (pulse) {
        pulse_amount = (func_0038D0B0((f32)(D_L22_001DF8C0 % 60) / 60.0f * 6.2831855f - 3.1415927f) * 0.5f + 0.5f) * 0.75f;
        bar_colour = func_0038DBD8_003B7C20(0x332299DE, 0x80000080, pulse_amount);
        bar_colour2 = func_0038DBD8_003B7C20(bar_colour2, 0x80000080, pulse_amount * 0.75f);
    }
    func_L01_00517190(id, sprite);
    func_L01_00517190(id + D_L22_001DE51C, sprite);
    func_L01_005170B8(id, func_0038DBD8_003B7C20(icon_colour & 0xFFFFFF, icon_colour, alpha));
    func_L01_005170B8(id + D_L22_001DE51C, func_0038DBD8_003B7C20(0, 0, alpha));
    func_L01_005170B8(id + D_L22_001DE520, func_0038DBD8_003B7C20(bar_colour & 0xFFFFFF, bar_colour, alpha));
    func_L01_005170B8(id + D_L22_001DE524, func_0038DBD8_003B7C20(bar_colour2 & 0xFFFFFF, bar_colour2, alpha));
    func_L01_005168F0(id, icon_angle);
    func_L01_005168F0(id + D_L22_001DE51C, icon_angle);
    if (0.5f < x0) {
        icon_x = x0;
    } else if (0.5f < x1) {
        icon_x = 0.5f;
    } else {
        icon_x = x1;
    }
    length = x1 - x0;
    func_L01_00516470(id, icon_x + D_L22_001DE4A8, y + D_L22_001DE4AC);
    func_L01_00516470(id + D_L22_001DE51C, icon_x + D_L22_001DE4B0, y + D_L22_001DE4B4);
    func_L01_00516470(id + D_L22_001DE520, x0, y);
    func_L01_00516470(id + D_L22_001DE524, x0, y);
    func_L01_005169C8(id + D_L22_001DE520, length * D_L22_001DE4F8);
    func_L01_005169C8(id + D_L22_001DE524, length * D_L22_001DE4F8);
}
/* localdecomp:end func_L22_003B7C20 */
