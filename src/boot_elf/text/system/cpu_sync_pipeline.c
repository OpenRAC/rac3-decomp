#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/cpu_sync_pipeline.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 vram_alloc_ptr;
extern void screen_change_apply(void);
extern void packet_buffer_kick(void);
extern void packet_wait_flags(s32);
extern s32 vram_alloc_base;
extern void font_textures_invalidate(void);
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003A1000);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1018);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1040);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1070);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1080);

/* localdecomp:start func_003A1090 */
#include "cpu.h"
/* Waits for the CPU pipeline to drain (the sync.p instruction). */
void cpu_sync_pipeline(void) {
    CpuSyncP();
}
/* localdecomp:end func_003A1090 */

ASM_FUNC("asm/boot_elf/handwritten", func_003A10A0);

ASM_FUNC("asm/boot_elf/handwritten", func_003A10C8);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1108);

/* localdecomp:start func_003A1140 */
/* Does nothing. */
s32 func_003A1140(void) {
}
/* localdecomp:end func_003A1140 */

extern s32 game_mode;
extern s32 game_mode_pending;
extern s32 game_mode_previous;
extern s32 game_mode_change_delay;
extern s32 game_mode_arg;
extern s32 game_mode_arg_second;
extern u8 *game_mode_done_flag;
extern f32 render_view_fov_tangent[];
extern void finish_movie_playback(void);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void view_projection_setup();
extern void queue_movie();
extern void card_screen_open();
/* localdecomp:start func_003A1148 */
/* from frontbin's `screen_change_apply` */
/* Applies a pending game mode change, once the delay in `game_mode_change_delay` has counted down. It runs the
   leaving steps for mode 1 and the entry steps for modes 1 and 18, sets the requester's done
   flag and makes the pending mode current. */
#ifdef VERSION_ASIA
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern u8 screen_change_empty_text[];
extern void font_textures_invalidate(void);
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern void packet_buffer_kick(void);
extern void packet_wait_flags(s32);
#endif
void screen_change_apply(void) {
    s32 current_mode = game_mode;
    s32 delay;
#ifndef VERSION_ASIA
    u8 *done_flag;
#endif
    s32 new_mode;
    game_mode_previous = current_mode;
    if (game_mode_pending == -2) return;
    delay = game_mode_change_delay;
    if (delay > 0) {
        game_mode_change_delay = delay - 1;
        return;
    }
    switch (current_mode) {
    case 1:
        finish_movie_playback();
        render_view_fov_tangent[0] = 0.62f;
        camera_fov_set(0, 0, 3, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
        view_projection_setup();
        break;
    case 0:
    case 2:
    case 4:
    case 18:
        break;
    }
    switch (game_mode_pending) {
    case 1:
#ifdef VERSION_ASIA
        /* Uploads the font again before the movie: drops its textures, then draws an empty text. */
        vram_alloc_ptr = vram_alloc_base;
        font_textures_invalidate();
        ((void (*)(f32, f32, unsigned long, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32))font_draw_string)(
            0.0f, 0.0f, 0x80808080UL, screen_change_empty_text, -1, 1.0f, 1.0f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
        packet_buffer_kick();
        packet_wait_flags(1);
#endif
        queue_movie(game_mode_arg_second);
#ifndef VERSION_ASIA
        done_flag = game_mode_done_flag;
#endif
        break;
    case 18:
        card_screen_open(game_mode_arg);
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    default:
#ifndef VERSION_ASIA
        done_flag = game_mode_done_flag;
#endif
        break;
    }
#ifdef VERSION_ASIA
    if (game_mode_done_flag) *game_mode_done_flag = 1;
#else
    if (done_flag) *done_flag = 1;
#endif
    new_mode = game_mode_pending;
    game_mode_pending = -2;
    game_mode = new_mode;
    game_mode_done_flag = 0;
}
/* localdecomp:end func_003A1148 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A1290);

/* localdecomp:start func_003A12A0 */
/* Sets how many updates to wait before the pending game mode change is applied. */
void screen_change_set_delay(s32 frames) {
    game_mode_change_delay = frames;
}
/* localdecomp:end func_003A12A0 */
