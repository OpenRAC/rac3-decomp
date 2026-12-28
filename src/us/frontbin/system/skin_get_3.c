#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"

/*
 * NTSC-U version of `front_end_message_update` in src/frontbin/system/skin_get.c: fade timed for
 * 60 Hz (90/15/30/165/181 for 75/12/25/138/151).
 */
/* localdecomp:start func_U_0037DD30 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x15C];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 unk_160[4];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 unk_168;
} S_142430;
extern struct DisplayIs50hz D_00143950;
extern S_142430 D_00142430;
extern s32 boot_prompt_active_us;
extern s32 boot_prompt_step_us;
extern s32 boot_prompt_frames_us;
extern s32 boot_movie_queue_us[];
extern s32 D_001D4D40;
extern void font_select(s32);
extern void func_13D3C0(s32);
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
extern s32 text_get(s32);
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
__asm__(".extern D_U_001D568C, 4");
__asm__(".extern D_U_001D5690, 4");
__asm__(".extern D_U_001D5694, 4");
extern void front_end_exec_program(void);
extern void text_box_draw_us(s32, long, s32, s32, unsigned long, s32, f32, f32);
/* Updates one frame of a message screen, stepped by `front_end_message_step`. In step 9 it draws
   text 0x1700, fading in and out on a frame counter, and after 150 frames calls
   `front_end_exec_program`, which probably starts another program; steps 7 and 8 queue a message
   and then leave the screen. */
void front_end_message_update_us(void) {
    s16 buf[16];
    s32 x;
    if (boot_prompt_frames_us < 0x5A) x = (boot_prompt_frames_us - 0xF) * 0xE0 / 0x1E;
    else x = (0xA5 - boot_prompt_frames_us) * 0xE0 / 0x1E;
    if (x < 0) x = 0;
    if (x > 0xE0) x = 0xE0;
    boot_prompt_frames_us++;
    x = (x | (((x << 16) | 0x80000000) | (x << 8)));
    font_select(1);
    switch (boot_prompt_step_us) {
    case 7:
        D_001D4D40 = 0;
        if (D_00143950.unk_AD != 0) popup_queue_push(boot_movie_queue_us, 0x1D);
        else popup_queue_push(boot_movie_queue_us, 0x1F);
        boot_movie_queue_us[0] = 4;
        popup_queue_show_next(boot_movie_queue_us);
        boot_prompt_frames_us = 0;
        boot_prompt_step_us = 8;
        break;
    case 8:
        boot_prompt_active_us = 0;
        func_13D3C0(10);
        if (D_00142430.unk_15C == 2 && D_00142430.unk_164 < 0) {
            D_00142430.unk_168 = 0;
            D_00142430.unk_164 = 0x18;
        }
        break;
    case 9:
        boot_prompt_active_us = 1;
        font_set_window_forward(buf, 0, 0x1E0, 0x20, 0x1E0, 0x100, 0xC8, BY_VERSION(0x10, 0x10, 0x15), 3);
        ((void (*)(s16 *, s32, s32, s32, unsigned long, f32, f32))text_box_draw_us)(buf, x, text_get(0x1700), -1, 0x80000000UL, 1.0f, 1.0f);
        if (boot_prompt_frames_us >= 0xB5) front_end_exec_program();
        break;
    }
}
/* localdecomp:end func_U_0037DD30 */
