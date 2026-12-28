#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/cpu_sync_pipeline.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void screen_change_apply(void);
extern s32 screen_is_pending(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_003A0C00);

ASM_FUNC("asm/handwritten", func_003A0C18);

ASM_FUNC("asm/handwritten", func_003A0C40);

ASM_FUNC("asm/handwritten", func_003A0C70);

ASM_FUNC("asm/handwritten", func_003A0C80);

/* localdecomp:start func_003A0C90 */
#include "cpu.h"
/* Executes the CPU pipeline synchronization instruction. */
void cpu_sync_pipeline(void) {
    CpuSyncP();
}
/* localdecomp:end func_003A0C90 */

ASM_FUNC("asm/handwritten", func_003A0CA0);

ASM_FUNC("asm/handwritten", func_003A0CC8);

ASM_FUNC("asm/handwritten", func_003A0D08);

/* localdecomp:start func_003A0D40 */
/* Empty function: it sets no return value. */
s32 func_003A0D40(void) {
}
/* localdecomp:end func_003A0D40 */

extern s32 game_mode;
extern s32 game_mode_pending_003A0D48;
extern s32 front_game_mode_previous;
extern s32 front_screen_change_delay;
extern s32 game_mode_arg;
extern s32 game_mode_arg_second;
extern u8 *game_mode_done_flag;
extern f32 render_view_fov_tangent[];
extern void finish_movie_playback(void);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void view_projection_setup();
extern void queue_movie();
extern void card_screen_open();
/* localdecomp:start func_003A0D48 */
extern s32 front_vram_next_free;
extern s32 front_vram_free_start;
extern u8 screen_change_empty_text[];
extern void font_textures_invalidate(void);
extern void font_draw_string(f32, f32, unsigned long, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
extern void packet_buffer_kick(void);
extern void packet_wait_flags(s32);
/* Carries out a pending screen change once its delay has run out: runs the leave and enter work,
   sets the caller's completion byte and makes the pending screen current. */
void screen_change_apply(void) {
    s32 current = game_mode;
    s32 delay;
#ifndef VERSION_ASIA
    u8 *done_flag;
#endif
    s32 next;
    front_game_mode_previous = current;
    if (game_mode_pending_003A0D48 == -2) return;
    delay = front_screen_change_delay;
    if (delay > 0) {
        front_screen_change_delay = delay - 1;
        return;
    }
    switch (current) {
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
    switch (game_mode_pending_003A0D48) {
    case 1:
#ifdef VERSION_ASIA
        /* Uploads the font again before the movie: drops its textures, then draws an empty text. */
        front_vram_next_free = front_vram_free_start;
        font_textures_invalidate();
        font_draw_string(0.0f, 0.0f, 0x80808080UL, screen_change_empty_text, -1, 1.0f, 1.0f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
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
    next = game_mode_pending_003A0D48;
    game_mode_pending_003A0D48 = -2;
    game_mode = next;
    game_mode_done_flag = 0;
}
/* localdecomp:end func_003A0D48 */

LINKER_REMNANT("asm/remnants", func_003A0E90);

/* localdecomp:start func_003A0EA0 */
/* Sets the number of frames to wait before a pending screen change is carried out. */
void screen_change_set_delay(s32 frames) {
    front_screen_change_delay = frames;
}
/* localdecomp:end func_003A0EA0 */

/*
 * Retail bytes (frontbin 0x003A0EA8): lui $v0, %hi(`game_mode_pending`) lw $v0,
 * %lo(`game_mode_pending`)($v0) <- hi half and loaded value share $v0 xor $v0, $v0, $a0 jr $ra
 * sltiu $v0, $v0, 1
 *
 * The file's own flags are split-address (no -mno-split-addresses), and with a symbol reference
 * gcc 2.95.3 always splits the address into a separate base register (lui $v1 / lw $v0, lo($v1));
 * the no-split form retail used is what the assembler expands for `lw $v0, sym`. So the word is
 * read through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-
 * Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand
 * with lui, as SN's single-pass Ps2EeAs did), giving retail's lui/lw pair.
 */

/* localdecomp:start func_003A0EA8 */
extern s32 game_mode_pending_003A0EA8;
__asm__(".extern D_001D5B90_003A0EA8, 16");

/* Returns 1 if screen is the screen waiting to be switched to (-2 means none). */
s32 screen_is_pending(s32 screen) {
    return game_mode_pending_003A0EA8 == screen;
}
/* localdecomp:end func_003A0EA8 */
