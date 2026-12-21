#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_select_transition_movie(void);
extern void mp_queue_transition_copy(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_queue_transition_movie */
extern u32 mp_seen_movies[];
extern s32 mp_transition_movie_id;
extern s32 mp_transition_source();
extern s32 mp_transition_destination();
/* mp_queue_transition_movie: Match source and destination levels, allowing -1 as a wildcard.
   Return 1 and store the movie ID if the movie is unseen, otherwise return 0. */
s32 mp_queue_transition_movie(s32 source, s32 destination, u32 movieId) {
    u32 wordIndex;
    if (source == -1 || mp_transition_source() == source) {
        if (destination == -1 || mp_transition_destination() == destination) {
            wordIndex = movieId >> 2;
            if (!(mp_seen_movies[wordIndex] & (1 << (movieId & 0x1F)))) {
                mp_transition_movie_id = movieId;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end mp_queue_transition_movie */

/* localdecomp:start mp_select_transition_movie */
extern s32 mp_queue_transition_movie_00295D68(s32, s32, s32);
extern u8 mp_enable_departure_movie;
/* mp_select_transition_movie: Test the special routes through level 8 first. Otherwise try
   movie 17 on entry or, when enabled, movie 18 on departure. */
void mp_select_transition_movie(void) {
    if (mp_queue_transition_movie_00295D68(0x1C, 8, 0)) return;
    if (mp_queue_transition_movie_00295D68(8, 8, 0)) return;
    if (mp_queue_transition_movie_00295D68(8, 0x1B, 0)) return;
    if (mp_queue_transition_movie_00295D68(8, 0x1C, 0)) return;
    if (mp_queue_transition_movie_00295D68(-1, 8, 0x11)) return;
    if (mp_enable_departure_movie != 0) mp_queue_transition_movie_00295D68(8, -1, 0x12);
}
/* localdecomp:end mp_select_transition_movie */

LINKER_REMNANT("asm/mp_core/remnants", func_00295E10);

/* localdecomp:start mp_queue_transition_copy */
__asm__(".extern mp_transition_copy_preamble, 4");
extern u32 *mp_packet_cursor;
extern u8 mp_display_copy_packet[];
extern u8 mp_display_copy_trailer[];
extern s32 mp_transition_copy_preamble;
/* mp_queue_transition_copy: Append three DMA references for the alternate transition copy. Each
   DIRECT command sends its referenced packet to the GS. */
void mp_queue_transition_copy(void) {
    mp_packet_cursor[0] = 0x30000002;
    mp_packet_cursor[1] = (u32)&mp_transition_copy_preamble;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000002;
    mp_packet_cursor += 4;
    mp_packet_cursor[0] = 0x30000029;
    mp_packet_cursor[1] = (u32)mp_display_copy_packet;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000029;
    mp_packet_cursor += 4;
    mp_packet_cursor[0] = 0x30000003;
    mp_packet_cursor[1] = (u32)mp_display_copy_trailer;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000003;
    mp_packet_cursor += 4;
}
/* localdecomp:end mp_queue_transition_copy */

LINKER_REMNANT("asm/mp_core/remnants", func_00295F18);

/* localdecomp:start mp_start_timed_transition */
extern void mp_load_transition_scene(s32, s32);
extern void mp_fade_out(s32);
extern s32 mp_timed_transition_frames;
/* mp_start_timed_transition: Load the scene and start a 250-frame countdown after fading out.
   Return 1. */
s32 mp_start_timed_transition(void) {
    mp_load_transition_scene(0, 0);
    mp_fade_out(5);
    mp_timed_transition_frames = 250;
    return 1;
}
/* localdecomp:end mp_start_timed_transition */

/* localdecomp:start mp_update_timed_transition */
extern s16 mp_transition_frame[];
extern s32 func_00280088(s32 *);
void mp_update_transition_fade(s16, s32, s32, s32);
extern u8 mp_timed_transition_frames_00295F58;

/* mp_update_timed_transition: Tick the countdown and apply 12-frame fades at each end of the
   250-frame scene. Return whether the timer has expired. */
s32 mp_update_timed_transition(void) {
    s32 expired;

    expired = func_00280088((s32 *)&mp_timed_transition_frames_00295F58) != 0;
    mp_update_transition_fade(mp_transition_frame[0], 0xFA, 0xC, 0xC);
    return expired;
}
/* localdecomp:end mp_update_timed_transition */

/* localdecomp:start func_00295FA8 */
/* mp_timed_transition_finish_stub: Empty routine following the timed scene update. It does no
   cleanup. */
void func_00295FA8(void) {
}
/* localdecomp:end func_00295FA8 */

/* The table at 0027ADC4 points to 00296050. */
LINKER_REMNANT("asm/mp_core/remnants", func_00295FB0);
