#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* NTSC-U version of `memcard_icon_draw_mp`. Constants changed from PAL to NTSC-U: 25 -> 30. */
/* localdecomp:start func_L39_00575B88 */
extern void pause_menu_request_close_none(void);
extern s32 game_mode_stacked_mp(void);
extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_001D5A18_sda_00575B88;
extern s32 D_L39_00240578;
__asm__(".extern D_L39_00240578, 16");
extern s32 card_dialog_flags_mp_us;
__asm__(".extern D_L39_0024057C, 16");
extern s32 memcard_icon_frames_mp_us __attribute__((section(".sdata")));
extern s32 mp_menu_frame_count_us;
__asm__(".extern D_L39_0024BAC8, 16");
extern u16 help_message_records_mp_us[];
extern u16 D_L39_00200748[];
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void texture_paging_begin_mp(s32);
extern void func_003A9440_00575B88(s32, unsigned long);
extern s32 func_00396968_00575B88(s32, s32);
extern void func_00396C60_00575B88(s32, s32, s32, s32, s32, s32);
extern unsigned long get_frame_texture(int);
extern void func_00397638_00575B88(f32, f32, f32, f32, f32, s32, s32, long);
extern void func_00389370_00575B88(void);

/* Runs a timed prompt screen with a rotating icon: counts a timer down, pushes screens, and resets
 * to 0 once the result flag shows completion. */
void memcard_icon_draw_mp_us(void) {
    s32 v;
    s32 n;
    f32 big;
    f32 ang;

    if ((u32)(mp_memcard_block_us.state - 0xF) >= 2 && mp_memcard_block_us.request != 0xF && memcard_icon_frames_mp_us == 0) {
        return;
    }
    if (mp_memcard_block_us.error != 0 || mp_memcard_block_us.result != 0) {
        mp_memcard_block_us.pending = 0;
        D_L39_00240578 = 0x18;
        card_dialog_flags_mp_us = 0x40 ASIA_ONLY(| 0x400);
        memcard_icon_frames_mp_us = 0;
#ifdef VERSION_ASIA
        if (D_001D5A18_sda_00575B88 == 3) {
            pause_menu_request_close_none();
        } else if (D_001D5A18_sda_00575B88 != 6 && game_mode_stacked_mp() != 3) {
            if (D_001D5A18_sda_00575B88 == 0) {
                game_mode_push_mp(4, 1, 1, 0, 0);
            } else if (D_001D5A18_sda_00575B88 != 5) {
                game_mode_push_mp(4, 2, 1, 0, 0);
            }
        }
#else
        if (D_001D5A18_sda_00575B88 == 0) {
            game_mode_push_mp(4, 1, 1, 0, 0);
        } else {
            game_mode_push_mp(4, 2, 1, 0, 0);
        }
#endif
        return;
    }
    v = memcard_icon_frames_mp_us;
    if (v == -1) {
        if (D_001D5A18_sda_00575B88 != 0) {
            return;
        }
        if (help_message_records_mp_us[0x90] != 0) {
            memcard_icon_frames_mp_us = 0;
            return;
        }
        help_message_records_mp_us[0x90] = 1;
    } else {
        if (D_001D5A18_sda_00575B88 == 0 && D_L39_00200748[0] == 0) {
            game_mode_push_mp(4, 1, 2, 0, 0);
            memcard_icon_frames_mp_us = -1;
            return;
        }
        if ((u32)(mp_memcard_block_us.state - 0xF) < 2 || mp_memcard_block_us.request == 0xF) {
            memcard_icon_frames_mp_us = 0x1E;
        } else {
            memcard_icon_frames_mp_us = v - 1;
        }
        texture_paging_begin_mp(0);
        n = 0x37;
        func_003A9440_00575B88(0x47, 0x2004B);
#ifdef VERSION_ASIA
        if (mp_memcard_block_us.type == 2)
#endif
        {
            big = 272.0f;
            func_00396C60_00575B88(func_00396968_00575B88(0x755D, 0), 0x1A9, 0xFA, 0x40, 0x40, 0x80);
            ang = (f32)(mp_menu_frame_count_us % n) * -6.2831855f / (f32)n;
            func_00397638_00575B88(7312.0f, 4512.0f, big, big, ang, 0x40, 0x40, get_frame_texture(func_00396968_00575B88(0x755D, 1)));
        }
        func_00389370_00575B88();
        if (D_L39_00240578 != 3) {
            return;
        }
    }
    memcard_icon_frames_mp_us = 0;
}
/* localdecomp:end func_L39_00575B88 */
