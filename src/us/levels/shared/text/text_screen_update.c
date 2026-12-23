#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003FEA68 (src/levels/shared/L01_003FE908.c) */
typedef struct {
    s32 v[10];
} TextPage;
extern s32 text_screen_state_us[];
extern f32 screen_fade_level_us;
extern s32 text_screen_state_us[];

/* localdecomp:start func_L01_003FC8C0 */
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
} TextScreen;

typedef struct { s32 offset, size; } DiscFileEntry;
typedef struct {
    u8 pad0[0x694];
    s32 base;                       /* 0x694 */
    u8 pad698[0xC50 - 0x698];
    DiscFileEntry intro[6];      /* 0xC50 */
    DiscFileEntry frames[13];    /* 0xC80 */
} DiscToc;

extern DiscToc disc_toc_us;
extern u8 movie_language_us[];
extern s16 D_001CCFD4[];
extern u32 D_00142BBC __attribute__((section(".data")));
extern s32 save_screen_flags_us;
extern u8 *hero_pad_us;
extern s32 screen_width_us;
extern u8 D_L01_001D60C4_003FC8C0;
__asm__(".extern D_L01_001D60C4_003FC8C0, 1");
extern TextPage text_screen_pages_us[];
extern u8 popup_queue_us[];

extern s32 func_0039BEC0(s32, s32, s32, s32, s32);
extern void text_screen_set_page(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u32);
extern s32 game_mode_stacked(void);
extern s32 func_0039D510(s32, s32, s32);
extern void text_screen_fix_table(void);
void func_00388398(void *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void text_screen_timer_tick(void);
extern void text_screen_next(void);
extern s32 func_0039BF98(s32, s32);
extern s32 func_0038E2E8(void *, s32);
extern s32 func_0038E440(void *);
extern s32 game_mode_in_cutscene(void);
extern void func_0039EE68(void);

/* from rac2-decomp's func_00278FC0 */
void text_screen_update(void)
{
    s32 lang;
    s32 n;

    D_L01_001D60C4_003FC8C0 = 0;
    if (save_screen_flags_us & 1) {
        D_L01_001D60C4_003FC8C0 = 1;
        func_0039BEC0(4, 1, 1, 0, 0);
        return;
    }

    if (((TextScreen *)text_screen_state_us)->state >= 1 && ((TextScreen *)text_screen_state_us)->state <= 4 && (*(unsigned long *)(hero_pad_us + 0x1A0) & 0xF000000000UL)) {
        ((TextScreen *)text_screen_state_us)->state = 5;
    }
    switch (((TextScreen *)text_screen_state_us)->state) {
    case 0:
        if (D_001CCFD4[0])
            break;
        n = 0;
        text_screen_set_page(0x1EC1, 0x1EC2, 0x1F3B, 1, 40, 80, 1, 10, 32, 0, n++);
        text_screen_set_page(0x1F9E, 0x1F9F, 0x1FA0, 2, 40, 80, 0, 2, 130, 2, n++);
        text_screen_set_page(0, 0x1F3C, 0x1F3C, 3, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page(0x1F3D, 0x1F3E, 0x1F41, 4, 40, 80, 0, 4, 80, 5, n++);
        text_screen_set_page(0x1F42, 0x1F43, 0x1F45, 5, 40, 80, 0, 3, 104, 4, n++);
        text_screen_set_page(0x1F42, 0x1F46, 0x1F46, 6, 40, 80, 0, 1, 200, 5, n++);
        text_screen_set_page(0x1F47, 0x1F48, 0x1F49, 7, 40, 80, 0, 2, 84, 2, n++);
        text_screen_set_page(0x1F4A, 0x1F4B, 0x1F4F, 8, 40, 80, 0, 2, 160, 1, n++);
        text_screen_set_page(0x1F50, 0x1F51, 0x1F55, 9, 40, 80, 0, 5, 64, 6, n++);
        text_screen_set_page(0x1F50, 0x1F56, 0x1F57, 10, 40, 80, 0, 2, 160, 6, n++);
        text_screen_set_page(0x1F50, 0x1F58, 0x1F5A, 11, 40, 80, 0, 1, 0x12C, 10, n++);
        text_screen_set_page(0x1F5B, 0x1F5C, 0x1F60, 12, 40, 80, 0, 5, 56, 6, n++);
        text_screen_set_page(0x1F5B, 0x1F61, 0x1F61, 13, 40, 80, 0, 1, 200, 9, n++);
        text_screen_set_page(0x1F5B, 0x1F62, 0x1F65, 14, 40, 80, 0, 4, 56, 4, n++);
        text_screen_set_page(0x1F5B, 0x1F66, 0x1F66, 15, 40, 80, 0, 1, 200, 6, n++);
        text_screen_set_page(0x1F5B, 0x1F67, 0x1F69, 16, 40, 80, 0, 3, 84, 3, n++);
        text_screen_set_page(0x1F5B, 0x1F6A, 0x1F6A, 17, 40, 80, 0, 1, 200, 4, n++);
        text_screen_set_page(0x1F5B, 0x1F6B, 0x1F6E, 18, 40, 80, 0, 4, 56, 4, n++);
        text_screen_set_page(0x1FA7, 0x1FA8, 0x1FB5, 19, 40, 80, 0, 2, 150, 5, n++);
        text_screen_set_page(0x1FA1, 0x1FA2, 0x1FA6, 20, 40, 80, 0, 5, 56, 5, n++);
        text_screen_set_page(0, 0x1F70, 0x1F70, 21, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page(0, 0x1FCC, 0x1FCC, 22, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page(0, 0x1F6F, 0x1F6F, 23, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page(0, 0x1FB6, 0x1FB6, 24, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page(0, 0x1FB8, 0x1FB8, 25, 0, 80, 0, 1, 200, 6, n++);
        text_screen_set_page(0x1FB9, 0x1FBA, 0x1FC9, 26, 40, 80, 0, 5, 56, 5, n++);
        text_screen_set_page(0x1FB9, 0x1FCA, 0x1FCB, 27, 40, 80, 0, 2, 150, 9, n++);
        text_screen_set_page(0, 0x1FCD, 0x1FCD, 28, 0, 80, 0, 1, 200, 6, n++);
        text_screen_pages_us[32].v[0] = n;
        ((TextScreen *)text_screen_state_us)->frame = 0;
        ((TextScreen *)text_screen_state_us)->buffer = 0;
        ((TextScreen *)text_screen_state_us)->ready = 0;
        if (game_mode_stacked() == 3)
            ((TextScreen *)text_screen_state_us)->timer = 0;
        else
            ((TextScreen *)text_screen_state_us)->timer = 120;
        ((TextScreen *)text_screen_state_us)->row = -1;
        ((TextScreen *)text_screen_state_us)->subrow = -1;
        ((TextScreen *)text_screen_state_us)->step = 10;
        ((TextScreen *)text_screen_state_us)->base = 460;
        ((TextScreen *)text_screen_state_us)->duration = (f32)screen_width_us * 2.2f;
        ((TextScreen *)text_screen_state_us)->rate = 0.10869565f;
        ((TextScreen *)text_screen_state_us)->repeats = 5;
        ((TextScreen *)text_screen_state_us)->speed = 0.03f;
        ((TextScreen *)text_screen_state_us)->limit = 18;
        lang = movie_language_us[0];
        func_0039D510(((TextScreen *)text_screen_state_us)->buffers[2], disc_toc_us.intro[lang].offset + disc_toc_us.base,
                      disc_toc_us.intro[lang].size);
        ((TextScreen *)text_screen_state_us)->state = 1;
        break;
    case 1:
        if (D_001CCFD4[0])
            break;
        text_screen_fix_table();
        ((TextScreen *)text_screen_state_us)->state = 2;
        break;
    case 2:
        func_0039D510(((TextScreen *)text_screen_state_us)->buffers[((TextScreen *)text_screen_state_us)->buffer], disc_toc_us.frames[((TextScreen *)text_screen_state_us)->frame].offset + disc_toc_us.base,
                      disc_toc_us.frames[((TextScreen *)text_screen_state_us)->frame].size);
        ((TextScreen *)text_screen_state_us)->state = 3;
        break;
    case 3:
        if (D_001CCFD4[0])
            break;
        if (((s32 (*)(void *))func_00388398)(&((TextScreen *)text_screen_state_us)->timer)) {
            ((TextScreen *)text_screen_state_us)->ready = 1;
            ((TextScreen *)text_screen_state_us)->buffer ^= 1;
            ((TextScreen *)text_screen_state_us)->frame++;
            if (((TextScreen *)text_screen_state_us)->frame >= 13)
                ((TextScreen *)text_screen_state_us)->frame -= 13;
            func_0039D510(((TextScreen *)text_screen_state_us)->buffers[((TextScreen *)text_screen_state_us)->buffer], disc_toc_us.frames[((TextScreen *)text_screen_state_us)->frame].offset + disc_toc_us.base,
                          disc_toc_us.frames[((TextScreen *)text_screen_state_us)->frame].size);
            ((TextScreen *)text_screen_state_us)->state = 4;
        }
        break;
    case 4:
        func_003BEBF8(&screen_fade_level_us, 0.0f, 0.06666667f);
        if (((s32 (*)(void))text_screen_timer_tick)()) {
            text_screen_next();
            if (((TextScreen *)text_screen_state_us)->state != 5) {
                if (++((TextScreen *)text_screen_state_us)->tries >= 5) {
                    ((TextScreen *)text_screen_state_us)->tries = 0;
                    ((TextScreen *)text_screen_state_us)->state = 3;
                }
            }
        }
        break;
    case 5:
        if (game_mode_stacked() == 3) {
            func_0039BF98(0, 0);
            ((TextScreen *)text_screen_state_us)->state = 0;
        } else if (func_0038E2E8(popup_queue_us, 0x1C)) {
            func_0038E440(popup_queue_us);
            ((TextScreen *)text_screen_state_us)->state = 6;
        }
        break;
    case 6:
        if (D_00142BBC & 0x10000000) {
            if (!game_mode_in_cutscene()) {
                func_0039BEC0(3, 1, 7, 0, 0);
                ((TextScreen *)text_screen_state_us)->state = 0;
            }
        }
        break;
    }
    func_0039EE68();
}
/* localdecomp:end func_L01_003FC8C0 */
