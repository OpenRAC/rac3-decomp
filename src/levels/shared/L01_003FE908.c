#include "common.h"

typedef struct {
    s32 v[10];
} S_003FF4E8;

typedef struct WeightTap_00400390 {
    u8 row;
    u8 col;
    s16 weight;
} WeightTap_00400390;

typedef struct {
    char pad00[0x22];
    s16 f22;
    char pad24[0x8];
    s32 f2C;
    char pad30[0x340];
    s32 f370;
    s32 f374;
} S_004001E8;

ASM_FUNC("asm/levels", func_L01_003FE908);

/* localdecomp:start func_L01_003FE938 */
extern s32 D_L01_001E64C0[];
extern s32 D_L01_001EA940[];
extern s32 D_L01_001DF948;
extern s32 D_L01_001E1070;
extern s32 D_L01_001D66A4;
extern s32 D_L01_001D4BB4;
extern f32 D_L01_001DF950;
extern void func_003A92F0(s32);
extern s32 func_0012C908(s32);
extern void func_003A9108(void);
extern void func_003A5430(void);

/* from rac2-decomp's func_00278EB0 */
void func_L01_003FE938(void) {
    s32 *screen;
    s32 x, y, old_packet_size;
    func_003A92F0(1);
    func_0012C908(0);
    D_L01_001DF948++;
    y = D_L01_001EA940[4];
    x = D_L01_001EA940[3];
    old_packet_size = D_L01_001E1070;
    screen = D_L01_001E64C0;
    screen[5] = old_packet_size - 0x60000;
    D_L01_001E1070 = 0x60000;
    screen[0] = x + 0x60000;
    screen[1] = y + 0x60000;
    screen[2] = screen[0] + 0xD0800;
    D_L01_001D66A4 = 0x2000;
    func_003A9108();
    func_003A5430();
    screen[6] = D_L01_001D4BB4;
    D_L01_001DF950 = 1.0f;
}
/* localdecomp:end func_L01_003FE938 */

/* localdecomp:start func_L01_003FEA00 */
extern s32 D_L01_001E64C0[];
extern s32 D_L01_001D4BB4;
extern s32 D_001D4CEC_sda;
__asm__(".extern D_L01_001D4BB4, 4");
__asm__(".extern D_001D4CEC_sda, 4");
/* Leaves the text screen: restores the saved value of D_L01_001D4BB4 and fades to black; under a
   debug-like condition (D_001D4CEC bit 0) it also resets the screen's state. */
void func_L01_003FEA00(void) {
    extern void func_003A92F0(s32);
    extern void func_003A9050(void);
    extern void func_003A9108(void);
    extern void func_0038A238(s32);
    extern s32 func_003A0EA8(s32);
    u8 *screen;
    func_003A92F0(1);
    func_003A9050();
    func_003A9108();
    screen=(u8 *)D_L01_001E64C0;
    D_L01_001D4BB4=*(s32 *)(screen+0x18);
    func_0038A238(30);
    if(func_003A0EA8(4) && (D_001D4CEC_sda&1)) *(s16 *)(screen+0x28)=0;
}
/* localdecomp:end func_L01_003FEA00 */

/* localdecomp:start func_L01_003FEA68 */
typedef struct {
    s32 buffers[7];     /* 0x00 */
    s16 buffer;         /* 0x1C */
    s16 frame;          /* 0x1E */
    s16 tries;          /* 0x20 */
    s16 row;            /* 0x22 */
    s16 subrow;         /* 0x24 */
    s16 ready;          /* 0x26 */
    s16 state;          /* 0x28 */
    s32 timer;          /* 0x2C */
    u8 pad30[0x370 - 0x30];
    s32 step;           /* 0x370 */
    s32 base;           /* 0x374 */
    f32 duration;       /* 0x378 */
    f32 rate;           /* 0x37C */
    s32 repeats;        /* 0x380 */
    f32 speed;          /* 0x384 */
    s32 limit;          /* 0x388 */
} S_003FEA68;

typedef struct { s32 offset, size; } TocFile_003FEA68;
typedef struct {
    u8 pad0[0x694];
    s32 base;                       /* 0x694 */
    u8 pad698[0xC50 - 0x698];
    TocFile_003FEA68 intro[6];      /* 0xC50 */
    TocFile_003FEA68 frames[13];    /* 0xC80 */
} Toc_003FEA68;

extern Toc_003FEA68 D_00160C40;
extern u8 D_00143A07[];
extern s16 D_001CCFD4[];
extern u32 D_00142BBC __attribute__((section(".data")));
extern s32 D_001D4CEC;
extern u8 *D_001D52FC;
extern s32 D_001D4BC0;
extern u8 D_L01_001D60C4;
__asm__(".extern D_L01_001D60C4, 1");
extern S_003FF4E8 D_L01_001E6850[];
extern u8 D_L01_001EA7C0[];

extern s32 func_003A0EC0(s32, s32, s32, s32, s32);
extern void func_L01_003FF4E8(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u32);
extern s32 func_L01_0045A6F0(void);
extern s32 func_003A2598(s32, s32, s32);
extern void func_L01_00400100(void);
void func_0038CAD0(void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L01_004001C8(void);
extern void func_L01_004001E8(void);
extern s32 func_003A0F98(s32, s32);
extern s32 func_00392B20(void *, s32);
extern s32 func_00392C78(void *);
extern s32 func_L01_004BA800(void);
extern void func_003A4288(void);

/* from rac2-decomp's func_00278FC0 */
void func_L01_003FEA68(void)
{
    s32 lang;
    s32 page_count;

    D_L01_001D60C4 = 0;
    if (D_001D4CEC & 1) {
        D_L01_001D60C4 = 1;
        func_003A0EC0(4, 1, 1, 0, 0);
        return;
    }

    if (((S_003FEA68 *)D_L01_001E64C0)->state >= 1 && ((S_003FEA68 *)D_L01_001E64C0)->state <= 4 && (*(unsigned long *)(D_001D52FC + 0x1A0) & 0xF000000000UL)) {
        ((S_003FEA68 *)D_L01_001E64C0)->state = 5;
    }
    switch (((S_003FEA68 *)D_L01_001E64C0)->state) {
    case 0:
        if (D_001CCFD4[0])
            break;
        page_count = 0;
        /* each page: title, first and last line text ids, number, title y, first line y, style,
           lines on screen, line height, hold time, index */
        func_L01_003FF4E8(0x1FDC, 0x1FDD, 0x2056, 1, 40, 80, 1, 10, 32, 0, page_count++);
        func_L01_003FF4E8(0x20B9, 0x20BA, 0x20BB, 2, 40, 80, 0, 2, 130, 2, page_count++);
        func_L01_003FF4E8(0x2090, 0x2091, 0x2096, 3, 40, 80, 0, 6, 56, 6, page_count++);
        func_L01_003FF4E8(0x2097, 0x2098, 0x2099, 4, 40, 80, 0, 2, 80, 2, page_count++);
        func_L01_003FF4E8(0x209A, 0x209B, 0x20A4, 5, 40, 80, 0, 10, 32, 10, page_count++);
        func_L01_003FF4E8(0x2090, 0x20A5, 0x20B4, 6, 40, 80, 0, 2, 160, 6, page_count++);
        func_L01_003FF4E8(0x20B5, 0x20B6, 0x20B8, 7, 40, 80, 0, 2, 160, 6, page_count++);
        func_L01_003FF4E8(0x20C2, 0x20C3, 0x20D0, 8, 40, 80, 0, 2, 150, 5, page_count++);
        func_L01_003FF4E8(0x20BC, 0x20BD, 0x20C1, 9, 40, 80, 0, 5, 56, 5, page_count++);
        func_L01_003FF4E8(0, 0x208B, 0x208B, 10, 0, 160, 0, 1, 100, 1, page_count++);
        func_L01_003FF4E8(0, 0x20E8, 0x20E8, 11, 0, 160, 0, 1, 100, 1, page_count++);
        func_L01_003FF4E8(0, 0x208A, 0x208A, 12, 0, 160, 0, 1, 100, 1, page_count++);
        func_L01_003FF4E8(0, 0x20D2, 0x20D2, 13, 0, 160, 0, 1, 100, 1, page_count++);
        func_L01_003FF4E8(0, 0x20D4, 0x20D4, 14, 0, 80, 0, 1, 200, 6, page_count++);
        func_L01_003FF4E8(0x20D5, 0x20D6, 0x20E5, 15, 40, 80, 0, 5, 56, 5, page_count++);
        func_L01_003FF4E8(0x20D5, 0x20E6, 0x20E7, 16, 40, 80, 0, 2, 150, 9, page_count++);
        func_L01_003FF4E8(0, 0x20E9, 0x20E9, 17, 0, 80, 0, 1, 200, 6, page_count++);
        D_L01_001E6850[32].v[0] = page_count;
        ((S_003FEA68 *)D_L01_001E64C0)->frame = 0;
        ((S_003FEA68 *)D_L01_001E64C0)->buffer = 0;
        ((S_003FEA68 *)D_L01_001E64C0)->ready = 0;
        if (func_L01_0045A6F0() == 3)
            ((S_003FEA68 *)D_L01_001E64C0)->timer = 0;
        else
            ((S_003FEA68 *)D_L01_001E64C0)->timer = 100;
        ((S_003FEA68 *)D_L01_001E64C0)->row = -1;
        ((S_003FEA68 *)D_L01_001E64C0)->subrow = -1;
        ((S_003FEA68 *)D_L01_001E64C0)->step = 8;
        ((S_003FEA68 *)D_L01_001E64C0)->base = 383;
        ((S_003FEA68 *)D_L01_001E64C0)->duration = (f32)D_001D4BC0 * 2.2f * 1.2f;
        ((S_003FEA68 *)D_L01_001E64C0)->rate = 0.1305483f;
        ((S_003FEA68 *)D_L01_001E64C0)->repeats = 5;
        ((S_003FEA68 *)D_L01_001E64C0)->speed = 0.03f;
        ((S_003FEA68 *)D_L01_001E64C0)->limit = 18;
        lang = D_00143A07[0];
        func_003A2598(((S_003FEA68 *)D_L01_001E64C0)->buffers[2], D_00160C40.intro[lang].offset + D_00160C40.base,
                      D_00160C40.intro[lang].size);
        ((S_003FEA68 *)D_L01_001E64C0)->state = 1;
        break;
    case 1:
        if (D_001CCFD4[0])
            break;
        func_L01_00400100();
        ((S_003FEA68 *)D_L01_001E64C0)->state = 2;
        break;
    case 2:
        func_003A2598(((S_003FEA68 *)D_L01_001E64C0)->buffers[((S_003FEA68 *)D_L01_001E64C0)->buffer], D_00160C40.frames[((S_003FEA68 *)D_L01_001E64C0)->frame].offset + D_00160C40.base,
                      D_00160C40.frames[((S_003FEA68 *)D_L01_001E64C0)->frame].size);
        ((S_003FEA68 *)D_L01_001E64C0)->state = 3;
        break;
    case 3:
        if (D_001CCFD4[0])
            break;
        if (((s32 (*)(void *))func_0038CAD0)(&((S_003FEA68 *)D_L01_001E64C0)->timer)) {
            ((S_003FEA68 *)D_L01_001E64C0)->ready = 1;
            ((S_003FEA68 *)D_L01_001E64C0)->buffer ^= 1;
            ((S_003FEA68 *)D_L01_001E64C0)->frame++;
            if (((S_003FEA68 *)D_L01_001E64C0)->frame >= 13)
                ((S_003FEA68 *)D_L01_001E64C0)->frame -= 13;
            func_003A2598(((S_003FEA68 *)D_L01_001E64C0)->buffers[((S_003FEA68 *)D_L01_001E64C0)->buffer], D_00160C40.frames[((S_003FEA68 *)D_L01_001E64C0)->frame].offset + D_00160C40.base,
                          D_00160C40.frames[((S_003FEA68 *)D_L01_001E64C0)->frame].size);
            ((S_003FEA68 *)D_L01_001E64C0)->state = 4;
        }
        break;
    case 4:
        func_003C4138(&D_L01_001DF950, 0.0f, 0.080000006f);
        if (((s32 (*)(void))func_L01_004001C8)()) {
            func_L01_004001E8();
            if (((S_003FEA68 *)D_L01_001E64C0)->state != 5) {
                if (++((S_003FEA68 *)D_L01_001E64C0)->tries >= 5) {
                    ((S_003FEA68 *)D_L01_001E64C0)->tries = 0;
                    ((S_003FEA68 *)D_L01_001E64C0)->state = 3;
                }
            }
        }
        break;
    case 5:
        if (func_L01_0045A6F0() == 3) {
            func_003A0F98(0, 0);
            ((S_003FEA68 *)D_L01_001E64C0)->state = 0;
        } else if (func_00392B20(D_L01_001EA7C0, 0x1C)) {
            func_00392C78(D_L01_001EA7C0);
            ((S_003FEA68 *)D_L01_001E64C0)->state = 6;
        }
        break;
    case 6:
        if (D_00142BBC & 0x10000000) {
            if (!func_L01_004BA800()) {
                func_003A0EC0(3, 1, 7, 0, 0);
                ((S_003FEA68 *)D_L01_001E64C0)->state = 0;
            }
        }
        break;
    }
    func_003A4288();
}
/* localdecomp:end func_L01_003FEA68 */

/* localdecomp:start func_L01_003FF240 */
typedef struct {
    s32 buffers[7];     /* 0x00 */
    u16 buffer;         /* 0x1C: the buffer drawn last */
    u8 pad1E[0x22 - 0x1E];
    s16 layout;         /* 0x22: index into D_L01_001E6850 */
    u8 pad24[0x26 - 0x24];
    s16 active;         /* 0x26 */
    u8 pad28[0x2C - 0x28];
    s32 timer;          /* 0x2C */
    u8 pad30[0x370 - 0x30];
    s32 delay;          /* 0x370 */
    s32 fade;           /* 0x374 */
} TextScreen_003FF240;
extern S_003FF4E8 D_L01_001E6850[];
extern s32 D_001A1ED4[];
extern s32 D_L01_001D60C0;
__asm__(".extern D_L01_001D60C0, 4");
extern void func_00389240(s32);
extern long func_003A9830(s32, s32, s32, s32);
extern void func_L01_003FFED0(void);
extern void func_L01_003FFC88(s32, f32);
extern void func_L01_003FF570(s32, f32);
extern void func_00389370(void);
extern void func_0038AE20(s32, s32, s32, s32);

/* Draws the text screen: the background picture, the page title and the lines, each fading
   (style 0) or sliding (styles 1 and 2) by the page timer, then the black fade over it. */
void func_L01_003FF240(void)
{
    TextScreen_003FF240 *screen = (TextScreen_003FF240 *)D_L01_001E64C0;
    s32 i, fade;
    f32 t;

    if (screen->active) {
        func_00389240(0);
        func_003A9830(screen->buffers[(s16)(screen->buffer ^ 1)] + 16, D_001A1ED4[0], 512, 416);
        func_L01_003FFED0();
        switch (D_L01_001E6850[screen->layout].v[6]) {
        case 0:
            for (i = 0; i < D_L01_001E6850[screen->layout].v[7]; i++) {
                fade = (D_L01_001D60C0 * 5 + 2) / 6;
                if (screen->timer < fade)
                    t = (f32)screen->timer / (f32)fade;
                else if (D_L01_001E6850[screen->layout].v[9] - fade < screen->timer)
                    t = (f32)(D_L01_001E6850[screen->layout].v[9] - screen->timer) / (f32)fade;
                else
                    t = 1.0f;
                func_L01_003FFC88(i, t);
            }
            break;
        case 1:
        case 2: {
            TextScreen_003FF240 *current;
            s32 j, n;
            for (j = 0; j < D_L01_001E6850[((TextScreen_003FF240 *)D_L01_001E64C0)->layout].v[7]; j = n) {
                n = j + 1;
                current = (TextScreen_003FF240 *)D_L01_001E64C0;
                func_L01_003FF570(j, 1.0f - ((f32)current->timer - (f32)(D_L01_001E6850[current->layout].v[7] - n) * (f32)current->delay) / (f32)current->fade);
            }
            break;
        }
        }
        func_00389370();
    }
    func_0038AE20(0, 0, 0, (s32)(D_L01_001DF950 * 128.0f));
}
/* localdecomp:end func_L01_003FF240 */

/* localdecomp:start func_L01_003FF4E8 */
extern S_003FF4E8 D_L01_001E6850[];

/* Fills entry page (0-31) of the text page table: title, first and last line text ids, page
   number, title y, first line y, style, lines on screen, line height, and a duration of hold *
   37 + 200 frames. */
void func_L01_003FF4E8(s32 title_text, s32 first_text, s32 last_text, s32 number, s32 title_y, s32 lines_y,
                       s32 style, s32 line_count, s32 line_height, s32 hold, u32 page)
{
    if (page >= 32u)
        return;
    D_L01_001E6850[page].v[0] = title_text;
    D_L01_001E6850[page].v[1] = first_text;
    D_L01_001E6850[page].v[2] = last_text;
    D_L01_001E6850[page].v[3] = number;
    D_L01_001E6850[page].v[4] = title_y;
    D_L01_001E6850[page].v[5] = lines_y;
    D_L01_001E6850[page].v[6] = style;
    D_L01_001E6850[page].v[7] = line_count;
    D_L01_001E6850[page].v[8] = line_height;
    D_L01_001E6850[page].v[9] = hold * 37 + 200;
}
/* localdecomp:end func_L01_003FF4E8 */

/* localdecomp:start func_L01_003FF570 */
typedef struct {
    u8 pad0[0x22]; s16 current; u8 pad24[0x358];
    f32 duration; s32 copies; f32 spacing;
} Vars_003FF570;
extern s32 D_L01_001E64C0[];
extern S_003FF4E8 D_L01_001E6850[];
extern u32 D_L01_001D60B8_003FF570;
extern f32 D_L01_001D60BC_003FF570;
__asm__(".extern D_L01_001D60B8_003FF570, 4");
__asm__(".extern D_L01_001D60BC_003FF570, 4");
/* Draws one line of the current page at a point in its life, progress running from 0 to 1: it
   slides in with fading trail copies, stays with a dark outline, then slides out. */
void func_L01_003FF570(s32 line, f32 progress) {
    extern s32 func_L01_00400160(s32, s32 *, s32 *);
    extern s32 func_L01_004000C0(s32);
    extern void func_L01_003FF9F0_003FF570(u8 *text, f32 t, s32 mode, s32 color, s32 x, s32 style);
    s32 page, first_line, string, y, i;
    f32 alpha, ratio;
    u32 color;
    if (!func_L01_00400160(line, &page, &first_line)) return;
    string = func_L01_004000C0(D_L01_001E6850[page].v[1] + first_line);
    if (string == 0) return;
    y = D_L01_001E6850[((Vars_003FF570 *)D_L01_001E64C0)->current].v[5] + line * D_L01_001E6850[((Vars_003FF570 *)D_L01_001E64C0)->current].v[8];
    if (progress > 1.0f - ((Vars_003FF570 *)D_L01_001E64C0)->duration) {
        alpha = (progress - 1.0f + ((Vars_003FF570 *)D_L01_001E64C0)->duration) / ((Vars_003FF570 *)D_L01_001E64C0)->duration;
        if (alpha > 1.0f) alpha = 1.0f;
        else if (alpha < 0.0f) alpha = 0.0f;
        func_L01_003FF9F0_003FF570((u8 *)string, alpha, 3, D_L01_001D60B8_003FF570, y, 1);
        for (i = ((Vars_003FF570 *)D_L01_001E64C0)->copies; i >= 0; i--) {
            f32 trail_progress = (progress - 1.0f + ((Vars_003FF570 *)D_L01_001E64C0)->duration) / ((Vars_003FF570 *)D_L01_001E64C0)->duration + (f32)i * ((Vars_003FF570 *)D_L01_001E64C0)->spacing;
            s32 grey;
            ratio = (f32)(((Vars_003FF570 *)D_L01_001E64C0)->copies - i) / (f32)((Vars_003FF570 *)D_L01_001E64C0)->copies;
            grey = (s32)(D_L01_001D60BC_003FF570 * ratio);
            color = ((grey << 16) | 0x80000000) | (grey << 8) | grey;
            if (trail_progress > 1.0f) trail_progress = 1.0f;
            else if (trail_progress < 0.0f) trail_progress = 0.0f;
            func_L01_003FF9F0_003FF570((u8 *)string, trail_progress, 3, color, y, 0);
        }
    } else if (progress < ((Vars_003FF570 *)D_L01_001E64C0)->duration) {
        alpha = progress / ((Vars_003FF570 *)D_L01_001E64C0)->duration;
        if (alpha > 1.0f) alpha = 1.0f;
        else if (alpha < 0.0f) alpha = 0.0f;
        func_L01_003FF9F0_003FF570((u8 *)string, alpha, 2, D_L01_001D60B8_003FF570, y, 1);
        for (i = ((Vars_003FF570 *)D_L01_001E64C0)->copies; i >= 0; i--) {
            f32 trail_progress = progress / ((Vars_003FF570 *)D_L01_001E64C0)->duration - (f32)i * ((Vars_003FF570 *)D_L01_001E64C0)->spacing;
            s32 grey;
            ratio = (f32)(((Vars_003FF570 *)D_L01_001E64C0)->copies - i) / (f32)((Vars_003FF570 *)D_L01_001E64C0)->copies;
            grey = (s32)(D_L01_001D60BC_003FF570 * ratio);
            color = ((grey << 16) | 0x80000000) | (grey << 8) | grey;
            if (trail_progress > 1.0f) trail_progress = 1.0f;
            else if (trail_progress < 0.0f) trail_progress = 0.0f;
            func_L01_003FF9F0_003FF570((u8 *)string, trail_progress, 2, color, y, 0);
        }
    } else {
        func_L01_003FF9F0_003FF570((u8 *)string, 1.0f, 0, D_L01_001D60B8_003FF570, y, 1);
        func_L01_003FF9F0_003FF570((u8 *)string, -2.2f, 1, 0x80000000, y - 2, 0);
        func_L01_003FF9F0_003FF570((u8 *)string, 0.0f, 1, 0x80000000, y - 2, 0);
        func_L01_003FF9F0_003FF570((u8 *)string, 2.2f, 1, 0x80000000, y - 2, 0);
        func_L01_003FF9F0_003FF570((u8 *)string, -2.2f, 1, 0x80000000, y + 2, 0);
        func_L01_003FF9F0_003FF570((u8 *)string, 0.0f, 1, 0x80000000, y + 2, 0);
        func_L01_003FF9F0_003FF570((u8 *)string, 2.2f, 1, 0x80000000, y + 2, 0);
        func_L01_003FF9F0_003FF570((u8 *)string, 1.0f, 0, D_L01_001D60B8_003FF570, y, 0);
    }
}
/* localdecomp:end func_L01_003FF570 */

/* localdecomp:start func_L01_003FF9F0 */
extern s32 D_001D4BC0;
extern f32 D_L01_001E6838[];
typedef struct { u8 pad0[0x22]; s16 index; u8 pad24[0x364]; s32 value; } State_003FF9F0;
extern s32 D_L01_001E64C0[];
extern S_003FF4E8 D_L01_001E6850[];
/* Draws a text line at height y, or with style 1 the faint bar behind it. Mode 0 centers it, 1
   offsets the center by t pixels, and 2 and 3 slide it in and out as t goes from 0 to 1. */
void func_L01_003FF9F0(u8 *text,s32 mode,s32 color,s32 y,s32 style,f32 t) {
    extern s32 func_0011B868_003FF9F0(u8 *) __asm__("func_0011B868");
    extern s32 func_L01_00412708_003FF9F0(u8 *,s32);
    extern s32 func_L01_00400368(f32,f32,f32);
    extern void func_003910C0(void *,s32,s32,s32,s32,s32,s32,s32,s32);
    extern void func_0038FA18(void *,s32,s32,s32,long,f32,f32);
    extern void func_0038AF30_003FF9F0(s32,s32,s32,s32,unsigned long);
    u8 rect[32] __attribute__((aligned(16)));
    s32 center_x=0;
    s32 width;
    f32 alpha=0.0f;
    width=func_L01_00412708_003FF9F0(text,func_0011B868_003FF9F0(text));
    switch(mode) {
    case 1: center_x=(s32)t;
    case 0: center_x+=D_001D4BC0/2; alpha=1.0f; break;
    case 2: center_x=func_L01_00400368(D_L01_001E6838[0],(f32)(D_001D4BC0/2)+(f32)width,t)-width; alpha=t; break;
    case 3: { f32 u=1.0f-t; center_x=width+D_001D4BC0-func_L01_00400368(D_L01_001E6838[0],(f32)(D_001D4BC0/2)+(f32)width,u); alpha=u; break; }
    }
    if(style==0) {
        State_003FF9F0 *screen=(State_003FF9F0 *)D_L01_001E64C0;
        s32 line_height=D_L01_001E6850[((State_003FF9F0 *)D_L01_001E64C0)->index].v[8];
        func_003910C0(rect,y,y+line_height,-D_001D4BC0,D_001D4BC0*2,center_x,y+line_height/2,screen->value,3);
        func_0038FA18(rect,color,(s32)text,-1,0x80000000L,1.0f,1.0f);
    } else if(style==1) {
        s16 index = ((State_003FF9F0 *)D_L01_001E64C0)->index;
        f32 intensity = alpha * 96.0f;
        s32 center = D_001D4BC0;
        func_0038AF30_003FF9F0(y + 2, y + D_L01_001E6850[index].v[8] - 2, -center, center * 2, (s32)intensity << 24);
    }
}
/* localdecomp:end func_L01_003FF9F0 */

/* localdecomp:start func_L01_003FFC88 */
typedef struct {
    char pad00[0x22];
    s16 f22;
    char pad24[0x364];
    s32 f388;
} S_003FFC88;
extern s32 D_L01_001E64C0[];
extern s32 D_L01_001D4BC0;
extern s32 D_L01_001D60B8;
__asm__(".extern D_L01_001D60B8, 4");
extern s32 func_L01_00400160(s32 a0, s32 *a1, s32 *a2);
extern s32 func_L01_004000C0(s32);
extern void func_003A9440(s32, unsigned long);
extern void func_0038AF30_003FFC88(s32, s32, s32, s32, unsigned long);
extern void func_003910C0(void *,s32,s32,s32,s32,s32,s32,s32,s32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_0038FA18(void *,s32,s32,s32,long,f32,f32);

/* Draws line row of the current page with a shadow and a backing bar, all faded by t (0 to 1). */
void func_L01_003FFC88(s32 row, f32 t) {
    s32 rect[8];
    s32 page, first_line;
    s32 text;
    s32 y;
    S_003FFC88 *screen;
    if (func_L01_00400160(row, &page, &first_line)) {
        text = func_L01_004000C0(D_L01_001E6850[page].v[1] + first_line);
        if (text) {
            func_003A9440(0x47, 0x33001);
            screen = (S_003FFC88 *)D_L01_001E64C0;
            y = D_L01_001E6850[screen->f22].v[5] + row * D_L01_001E6850[screen->f22].v[8];
            func_0038AF30_003FFC88(y + 2, y + D_L01_001E6850[screen->f22].v[8] - 2,
                                   0, D_L01_001D4BC0, (s32)(t * 96.0f) << 24);
            func_003910C0(rect, y, y + D_L01_001E6850[screen->f22].v[8], 0, D_L01_001D4BC0, D_L01_001D4BC0 / 2 + 2,
                          y + D_L01_001E6850[screen->f22].v[8] / 2 + 1, screen->f388, 3);
            func_0038FA18(rect, func_0038DBD8(0, 0x80000000, t), text, -1, 0x80000000L, 1.0f, 1.0f);
            func_003910C0(rect, y, y + D_L01_001E6850[screen->f22].v[8], 0, D_L01_001D4BC0, D_L01_001D4BC0 / 2,
                          y + D_L01_001E6850[screen->f22].v[8] / 2, screen->f388, 3);
            func_0038FA18(rect, func_0038DBD8(D_L01_001D60B8 & 0xFFFFFF, D_L01_001D60B8, t), text, -1, 0x80000000L, 1.0f, 1.0f);
        }
    }
}
/* localdecomp:end func_L01_003FFC88 */

/* localdecomp:start func_L01_003FFED0 */
extern s32 D_L01_001E64C0[];
extern s32 D_L01_001D4BC0;
extern s32 D_L01_001D60B8;
__asm__(".extern D_L01_001D60B8, 4");
/* Draws the current page's title, with six translucent bands of shrinking height above the first
   line's position. */
void func_L01_003FFED0(void) {
    extern s32 func_L01_004000C0(s32);
    extern void func_003910C0(void *,s32,s32,s32,s32,s32,s32,s32,s32);
    extern void func_0038FA18(void *,s32,s32,s32,long,f32,f32);
    extern void func_0038AF30(s32,s32,s32,s32,u32);
    s32 rect[8];
    s32 text;
    s32 bottom,height,i,divisor;
    text=func_L01_004000C0(D_L01_001E6850[((S_004001E8 *)D_L01_001E64C0)->f22].v[0]);
    if(text) {
        { S_004001E8 *screen=(S_004001E8 *)D_L01_001E64C0;
        func_003910C0(rect,0,D_L01_001E6850[((S_004001E8 *)D_L01_001E64C0)->f22].v[5],0,D_L01_001D4BC0,D_L01_001D4BC0/2,D_L01_001E6850[((S_004001E8 *)D_L01_001E64C0)->f22].v[4],18,1);
        func_0038FA18(rect,D_L01_001D60B8,text,-1,0x80000000L,1.0f,1.0f);
        }
        bottom=D_L01_001E6850[((S_004001E8 *)D_L01_001E64C0)->f22].v[5]-2;
        height=D_L01_001E6850[((S_004001E8 *)D_L01_001E64C0)->f22].v[5]-4;
        divisor=6;
        for(i=5;i>=0;i--) {
            func_0038AF30(bottom-height,bottom,-D_L01_001D4BC0,D_L01_001D4BC0*2,0x18000000);
            height=height*5/divisor;
        }
        { S_004001E8 *screen=(S_004001E8 *)D_L01_001E64C0;
        func_003910C0(rect,0,D_L01_001E6850[screen->f22].v[5],0,D_L01_001D4BC0,D_L01_001D4BC0/2,D_L01_001E6850[screen->f22].v[4],18,1);
        func_0038FA18(rect,D_L01_001D60B8,text,-1,0x80000000L,1.0f,1.0f);
        }
    }
}
/* localdecomp:end func_L01_003FFED0 */

/* localdecomp:start func_L01_004000C0 */
typedef struct {
    s32 value;          
    s32 key;            
    char pad08[8];
} Rec_2e36f8;
extern s32 D_L01_001E64C0[];

/* from rac2-decomp's func_L00_002E36F8, renamed */
s32 func_L01_004000C0(s32 text_id)
{
    Rec_2e36f8 *entry;
    s32 count = D_L01_001E64C0[4];
    s32 i;
    if (count > 0) {
        i = 0;
        entry = (Rec_2e36f8 *)D_L01_001E64C0[3];
        do {
            if (entry->key == text_id)
                return entry->value;
            entry++;
            i++;
        } while (i < count);
    }
    return 0;
}
/* localdecomp:end func_L01_004000C0 */

/* localdecomp:start func_L01_00400100 */
/* Sets up the loaded text table: the entry count is its first word over 16, and each entry's
   string offset becomes a pointer. */
void func_L01_00400100(void) {
    s32 i;

    D_L01_001E64C0[3] = D_L01_001E64C0[2];
    D_L01_001E64C0[4] = *(u32 *)D_L01_001E64C0[3] >> 4;
    for (i = 0; i < D_L01_001E64C0[4]; i++) {
        ((Rec_2e36f8 *)D_L01_001E64C0[3])[i].value += D_L01_001E64C0[3];
    }
}
/* localdecomp:end func_L01_00400100 */

/* localdecomp:start func_L01_00400160 */
/* Writes the current page to page and the text offset of screen row row to line; returns 1 if
   the page is valid and has a line there. */
s32 func_L01_00400160(s32 row, s32 *page, s32 *line) {
    u8 *screen = (u8 *)D_L01_001E64C0;

    *page = *(s16 *)(screen + 0x22);
    *line = *(s16 *)(screen + 0x24) + row;
    if (*page >= 0 && *page < D_L01_001E6850[32].v[0]) {
        return !(D_L01_001E6850[*page].v[2] < D_L01_001E6850[*page].v[1] + *line);
    }
    return 0;
}
/* localdecomp:end func_L01_00400160 */

/* localdecomp:start func_L01_004001C8 */
void func_0038CAD0(void *);
extern u8 D_L01_001E64EC[];

/* Ticks the text screen's frame timer (+0x2C) with timer_tick, leaving its result for the
   caller. */
void func_L01_004001C8(void) {
    func_0038CAD0(D_L01_001E64EC);
}
/* localdecomp:end func_L01_004001C8 */

/* localdecomp:start func_L01_004001E8 */
extern s32 D_L01_001E64C0[];
extern s16 D_L01_001E64E8[];
extern s32 func_L01_00400280(void);

/* Moves the text screen on to the next lines and sets the timer to how long they stay; after the
   last page, sets the screen's state to 5 (leave). */
void func_L01_004001E8(void)
{
    S_004001E8 *screen;
    s32 style;
    if (func_L01_00400280() != 0) {
        screen = (S_004001E8 *)D_L01_001E64C0;
        style = D_L01_001E6850[screen->f22].v[6];
        if (style == 0) {
            screen->f2C = D_L01_001E6850[screen->f22].v[9];
        } else if (style >= 0) {
            if (style < 3) {
                screen->f2C = screen->f374 + screen->f370 * (D_L01_001E6850[screen->f22].v[7] - 1);
            }
        }
    } else {
        D_L01_001E64E8[0] = 5;
    }
}
/* localdecomp:end func_L01_004001E8 */

/* localdecomp:start func_L01_00400280 */
/* Advances to the next screenful of the current page, or to the next page. Returns 0 when there
   are no pages left. */
s32 func_L01_00400280(void) {
    extern s32 func_L01_00400160(s32 a0, s32 *a1, s32 *a2);
    s32 page, line;
    S_004001E8 *screen = (S_004001E8 *)D_L01_001E64C0;
    if (screen->f22 == -1) {
        screen->f22 = 0;
        ((s16 *)screen)[18] = 0;
        return 1;
    }
    if (func_L01_00400160(D_L01_001E6850[screen->f22].v[7], &page, &line)) {
        if (D_L01_001E6850[screen->f22].v[7] != 0) {
            screen->f22 = page;
            ((s16 *)screen)[18] = line;
            return 1;
        }
    }
    ((S_004001E8 *)D_L01_001E64C0)->f22++;
    ((s16 *)D_L01_001E64C0)[18] = 0;
    return ((S_004001E8 *)D_L01_001E64C0)->f22 < D_L01_001E6850[32].v[0];
}
/* localdecomp:end func_L01_00400280 */

/* localdecomp:start func_L01_00400368 */
/* from rac2-decomp's func_L00_002E3A68, renamed */
s32 func_L01_00400368(f32 a,f32 b,f32 t) {
 f32 difference=b-a;
 f32 squared=t*t;
 a=a*t;
 difference=difference*squared;
 a=a+difference;
 return (s32)a;
}
/* localdecomp:end func_L01_00400368 */

/* localdecomp:start func_L01_00400390 */
extern u8 D_00142692[];
extern WeightTap_00400390 D_L01_002C0160[][16][10];
extern s32 D_1C5290[][16];

/* Returns the help measure for a level and area: the sum over 10 weighted records of weight
   times the area's death count. It is 0 in challenge mode or out of range. */
s32 func_L01_00400390(s32 level, s32 area) {
    WeightTap_00400390 *entry;
    s32 sum;
    s32 i;

    if (D_00142692[0] != 0) {
        return 0;
    }
    if (level >= 30) {
        return 0;
    }
    if (area >= 16) {
        return 0;
    }
    entry = D_L01_002C0160[level][area];
    sum = 0;
    for (i = 9; i >= 0; i--) {
        sum += entry->weight * D_1C5290[entry->row][entry->col];
        entry++;
    }
    return sum;
}
/* localdecomp:end func_L01_00400390 */

/* localdecomp:start func_L01_00400430 */
extern u8 D_00142692[];
extern s32 D_001D545C;
extern s32 func_L01_00400390(s32 a0, s32 a1);
/* Returns 3 in challenge mode; otherwise 3 minus the current level's help measure for the area
   over 100, but at least 1. */
s32 func_L01_00400430(s32 area) {
    u8 challenge = D_00142692[0];
    s32 amount;
    if (challenge != 0) {
        return 3;
    }
    amount = 3 - func_L01_00400390(D_001D545C, area) / 100;
    if (challenge < amount) {
        return amount;
    }
    return 1;
}
/* localdecomp:end func_L01_00400430 */

/* localdecomp:start func_L01_00400490 */
extern u8 D_00142692[];
extern s32 D_001D545C;          /* the level number: no size hint, so Ps2EeAs reads it with `lui` here */
extern WeightTap_00400390 D_L01_002C0160[][16][10];

/* help_checkpoint_refund: 100 / the area's first help weight, rounded up; 0 in challenge mode. */
s32 func_L01_00400490(s32 area) {
    WeightTap_00400390 *tap;
    s32 refund;

    if (D_00142692[0] != 0) {
        return 0;
    }
    tap = D_L01_002C0160[D_001D545C][area];
    refund = 100 / tap->weight;
    if (100 % tap->weight != 0) {
        return refund + 1;
    }
    return refund;
}
/* localdecomp:end func_L01_00400490 */

/* localdecomp:start func_L01_004004F8 */
typedef struct { u8 pad[0x46]; u8 kind; } Parent_004004F8;
typedef struct {
    u8 pad[0x24]; Parent_004004F8 *parent;
    u8 pad28[0x82]; s16 kind;
} Object_004004F8;
typedef struct {
    f32 value; s16 amount; u8 pad06[0xE]; u8 color[3];
} Result_004004F8;
extern u8 D_00142692[];
extern u8 D_0014275B[];
extern s32 D_001D545C;
extern f32 D_L01_002F16F0[];
extern f32 D_L01_002F1510[];
extern f32 D_L01_001DAA38;
extern f32 D_L01_001DAA30;
__asm__(".extern D_L01_001DAA38, 4");
__asm__(".extern D_L01_001DAA30, 4");
/* In challenge mode, scales a new moby's damage record by per-level factors: the amount at +4
   (also copied as a float to +0) and the three bytes at +0x14, capped at 255. Mobys of class
   category 13 use the two tables the other way round. */
void func_L01_004004F8(Object_004004F8 *moby) {
    extern Result_004004F8 *func_00382348(void);
    Result_004004F8 *record;
    f32 amount_scale, color_scale;
    s32 byte_ptr, end;
    s32 scaled;
    s32 limit;
    if (D_00142692[0] == 0) return;
    if (moby->kind == 500 || moby->kind == 502 || moby->kind == 505 || moby->kind == 512) return;
    if (D_001D545C >= 60) return;
    record = func_00382348();
    if (record == 0) return;
    if (moby->parent != 0 && moby->parent->kind == 13) {
        amount_scale = D_001D545C == 7 && D_0014275B[0] ? D_L01_001DAA38 : D_L01_002F16F0[D_001D545C];
        color_scale = D_001D545C == 7 && D_0014275B[0] ? D_L01_001DAA30 : D_L01_002F1510[D_001D545C];
    } else {
        amount_scale = D_001D545C == 7 && D_0014275B[0] ? D_L01_001DAA30 : D_L01_002F1510[D_001D545C];
        color_scale = D_001D545C == 7 && D_0014275B[0] ? D_L01_001DAA38 : D_L01_002F16F0[D_001D545C];
    }
    limit = 255;
    byte_ptr = (s32)record->color;
    record->amount = (s32)(record->amount * amount_scale);
    record->value = record->amount;
    end = byte_ptr + 3;
    do {
        scaled = (s32)(*(u8 *)byte_ptr * color_scale);
        if (scaled >= 256) scaled = limit;
        *(u8 *)byte_ptr = scaled;
        byte_ptr++;
    } while (byte_ptr < end);
}
/* localdecomp:end func_L01_004004F8 */

/* localdecomp:start func_L01_004006C8 */
extern u8 D_1BBE90[][1024];

/* Returns value times the percentage the table gives for how often the moby with this UID has
   been killed (0 to 7), divided by 100. */
s32 func_L01_004006C8(u8 *table, s32 value, s32 uid) {
    s32 kill_counts = D_1BBE90[*(s32 *)0x1D545C][uid >> 1];

    return (table[(uid & 1) ? ((kill_counts >> 4) & 7) : (kill_counts & 7)] * value) / 100;
}
/* localdecomp:end func_L01_004006C8 */
