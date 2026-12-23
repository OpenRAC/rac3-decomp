#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/queue_unseen_transition_cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void queue_level_change_cutscene();
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u8 p0[0x44]; s16 n; u8 p1[0x15A]; void *slot[1]; } SceneMobyList;
extern SceneMobyList moby_display_holder;
extern void transition_fixed_packets_append(void);


extern u32 movie_seen_flags[];
extern s32 pending_cutscene_id;
/* localdecomp:start func_003BE010 */
/* `pending_cutscene_id` is reached through the absolute (lui %hi / %lo) form in the retail, not through $gp.
   That is the form the assembler picks for a global it may not reach through $gp, so the global is
   declared with a size above the -G8 small-data limit through an .extern hint (as the file's other
   block for `pending_cutscene_id` does), so the assembler expands the store into "lui $at, %hi(sym)" /
   "sw .., %lo(sym)($at)" like the retail. */


extern u32 movie_seen_flags[];
__asm__(".extern D_001D6E90, 16");
extern s32 pending_cutscene_id;
extern s32 transition_source_level();
extern s32 transition_destination_level();
/* Queues a cutscene (probably) for a level change if the change matches and its seen bit is
   still clear. A level of -1 matches any. Returns 1 when it was queued. */
s32 queue_unseen_transition_cutscene(s32 from_level, s32 to_level, s32 cutscene) {
    u32 word;
    if (from_level == -1 || transition_source_level() == from_level) {
        if (to_level == -1 || transition_destination_level() == to_level) {
            word = (u32)cutscene >> 2;
            if (!(movie_seen_flags[word] & (1 << (cutscene & 0x1F)))) {
                pending_cutscene_id = cutscene;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003BE010 */

/* `queue_level_change_cutscene` (frontbin, PAL).

   The retail bytes read the flag byte with the destination register reused as
   the address base:

       lui   $v0, 0x1d
       lbu   $v0, 0x558c($v0)

   That is the assembler's expansion of a load from a global.  With an unsized
   symbol, split addresses (this file's flags) give gcc's own shape, with a
   second register for the loaded byte:

       lui   $v0, 0x1d
       lbu   $v1, 0x558c($v0)

   so the flag is declared sized (gcc leaves the load to the
   assembler as one macro), with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md), so the assembler expands the macro
   with `lui` (as SN's single-pass Ps2EeAs did for a global whose size it had
   not seen yet). */

/* localdecomp:start func_003BE0C0 */
extern s32 queue_unseen_transition_cutscene(s32, s32, s32);
extern u8 D_001D558C;
__asm__(".extern D_001D558C, 16");
/* Looks for a one-off cutscene for the current level change. A few changes involving level 8 or
   0x1C are queued with id 0, which only stops the search; otherwise arriving at level 8 queues
   cutscene 0x11, and leaving it queues 0x12 when D_001D558C is set. */
void queue_level_change_cutscene(void) {
    if (queue_unseen_transition_cutscene(0x1C, 8, 0)) return;
    if (queue_unseen_transition_cutscene(8, 8, 0)) return;
    if (queue_unseen_transition_cutscene(8, 0x1B, 0)) return;
    if (queue_unseen_transition_cutscene(8, 0x1C, 0)) return;
    if (queue_unseen_transition_cutscene(-1, 8, 0x11)) return;
    if (D_001D558C != 0) queue_unseen_transition_cutscene(8, -1, 0x12);
}
/* localdecomp:end func_003BE0C0 */

void play_cutscene(s32);
void play_movie(s32);
extern s32 game_mode;
extern s32 pending_cutscene_id;
typedef struct { u8 pad0[0x7]; s8 f7; } S_001CCFD0_003B8C70_003B8C70;
extern S_001CCFD0_003B8C70_003B8C70 stream_state[];
/* localdecomp:start func_003BE168 */
void play_cutscene(s32);
void play_movie(s32);
__asm__(".extern D_001D6E90, 16");
__asm__(".extern D_001D5B94, 16");

/* Runs the pending cutscene, if any (ids 17 and 18 are handled), then returns to game mode 6 and
   clears the request. */
void play_queued_cutscene(void) {
    s32 v = pending_cutscene_id;
    if (v != 0) {
        stream_state->f7 = 0;
        switch (v) {
        case 17:
            play_cutscene(0x11);
            break;
        case 18:
            play_movie(0x12);
            break;
        }
        stream_state->f7 = 1;
        game_mode = 6;
        pending_cutscene_id = 0;
    }
}
/* localdecomp:end func_003BE168 */

/* localdecomp:start func_003BE1F8 */
extern u8 transition_alt_copy;
/* Sets whether the transition screen's renderer also sends the fixed packets of `transition_fixed_packets_append`. */
void transition_fixed_packets_set_enabled(s32 enabled) {
    transition_alt_copy = enabled;
}
/* localdecomp:end func_003BE1F8 */

/* localdecomp:start func_003BE200 */
__asm__(".extern D_001D8D00, 4");
extern u32 *front_dma_cursor;
extern u8 gfx_display_copy_packet[];
extern u8 gif_packet_test_alpha[];
extern s32 transition_copy_preamble;
/* Appends three DMA reference tags to the display list, each sending a prebuilt block straight
   to the GS path: 2 quadwords from `transition_copy_preamble`, 0x29 from `gfx_display_copy_packet` and 3 from `gif_packet_test_alpha`. */
void transition_fixed_packets_append(void) {
    front_dma_cursor[0] = 0x30000002;
    front_dma_cursor[1] = (u32)&transition_copy_preamble;
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = 0x50000002;
    front_dma_cursor += 4;
    front_dma_cursor[0] = 0x30000029;
    front_dma_cursor[1] = (u32)gfx_display_copy_packet;
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = 0x50000029;
    front_dma_cursor += 4;
    front_dma_cursor[0] = 0x30000003;
    front_dma_cursor[1] = (u32)gif_packet_test_alpha;
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = 0x50000003;
    front_dma_cursor += 4;
}
/* localdecomp:end func_003BE200 */

/* localdecomp:start func_003BE300 */
extern u8 screen_load_done;
/* Returns the flag that is set once the background level load has completed. */
u8 level_load_is_done(void) {
    return screen_load_done;
}
/* localdecomp:end func_003BE300 */

/* PAL candidate for `scene_for_each_moby` (frontbin).
 *
 * Retail reaches `moby_array_begin` and `moby_array_end` through lui/lw, not through $gp:
 *     lui $2, %hi(`moby_array_end`) ; lw $2, %lo(`moby_array_end`)($2)
 *     lui $16, %hi(`moby_array_begin`) ; lw $16, %lo(`moby_array_begin`)($16)
 * With the file's assembler a sized scalar extern is small data, so the
 * default assembler reaches it through $gp. The project's way to get retail's
 * lui/lw form with the default assembler is the size hint .extern SYM, 16,
 * which keeps the symbol out of the small data area. Both globals are used by
 * this function only, so the hint changes nothing else in the file.
 */

/* localdecomp:start func_003BE308 */
extern u32 moby_array_begin;
extern u32 moby_array_end;
__asm__(".extern D_001DA49C, 16");
__asm__(".extern D_001DA4A0, 16");
/* Calls a function on every moby in the main moby array, then on every moby of the current
   scene. */
void scene_for_each_moby(void (*callback)(u32)) {
    u32 moby;
    s32 i;
    for (moby = moby_array_begin; moby != moby_array_end; moby += 0x100) {
        callback(moby);
    }
    for (i = 0; i < moby_display_holder.n; i++) {
        if (moby_display_holder.slot[i] != 0) {
            ((void (*)(void *))callback)(moby_display_holder.slot[i]);
        }
    }
}
/* localdecomp:end func_003BE308 */

/* `timed_screen_init` (frontbin, PAL).
   Based on the US draft (rac3-uya-decomp func_003B8EC0, commit 13cf5c5), names moved to PAL
   addresses where known. PAL differs in the two constants: 5 instead of 6, 250 instead of 300.

   Retail reaches the global in the "no-split" shape (`lui $at, %hi(sym)` +
   `sw $v1, %lo(sym)($at)`), the one the US matched with `-mno-split-addresses`. With this
   file's own flags (split addresses) an unsized global gets a general register as the
   base (`lui $v1, %hi(sym)` + `sw $v0, %lo(sym)($v1)`). So it is declared sized
   (gcc leaves the store to the assembler as one macro), with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md), so the assembler expands the macro with
   `lui $at` (as SN's single-pass Ps2EeAs did for a global whose size it had not seen yet). */


/* localdecomp:start func_003BE3B8 */
extern void screen_chunk_load(s32, s32);
extern void fade_to_black(s32);
extern s32 timed_screen_frames_left;
__asm__(".extern D_001DA2C0, 16");
/* Init callback of a timed screen: resets the level state and starts a 250-frame timer. Returns
   1. */
s32 timed_screen_init(void) {
    screen_chunk_load(0, 0);
    fade_to_black(5);
    timed_screen_frames_left = 250;
    return 1;
}
/* localdecomp:end func_003BE3B8 */

extern s16 D_0016C5A2[];
extern s32 timer_tick(s32 *);
extern u8 timed_screen_frames_left_003BE3F0;
/* localdecomp:start func_003BE3F0 */
/* US draft of `timed_screen_update` (rac3-uya-decomp func_003BE6B8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


extern s16 D_0016C5A2_003BE3F0[];
extern s32 timer_tick_003BE3F0(s32 *);
void screen_fade_update(s16, s32, s32, s32);
extern u8 timed_screen_frames_left_003BE3F0_003BE3F0;

/* Step callback of the timed screen: counts the timer down and fades in and out over 12 frames.
   Returns 1 when the timer has run out. */
s32 timed_screen_update(void) {
    s32 done;

    done = timer_tick_003BE3F0(&timed_screen_frames_left_003BE3F0_003BE3F0) != 0;
    screen_fade_update(D_0016C5A2_003BE3F0[0], 0xFA, 0xC, 0xC);
    return done;
}
/* localdecomp:end func_003BE3F0 */

/* localdecomp:start func_003BE440 */
/* Does nothing. */
s32 func_003BE440(void) {
}
/* localdecomp:end func_003BE440 */
