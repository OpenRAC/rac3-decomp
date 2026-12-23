#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/tie_follow_moby_mp.h"

/* localdecomp:start func_L40_00489BC0 */
/* from `tie_follow_moby` (the story levels' copy), with the multiplayer loops */
typedef int u128_t_00489BC0 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; f32 x, y, z; u8 p1c[0x18]; u16 fl34; u8 p36[0x42]; s32 w78; u8 p7c[0x78]; f32 f4, f8; } TieCarrierMoby;
typedef struct { u8 p0[0x14]; f32 f14, f18; u8 p1c[4]; s32 s20, s24, s28; s16 h2c, h2e; } TieFollowState;
typedef struct { u8 p0[0x30]; f32 x, y, z; u8 p3c[4]; } TieMatrixRow;
extern s32 tie_nearest(void *, s32);
extern s32 rand_int_mp(s32, s32);
extern f32 vec_distance(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void instance_update_bounds(s32, s32);
extern void tie_set_colour(void *, s32, s32, s32);
extern TieMatrixRow *tie_instances;
extern s32 frame_counter;
__asm__(".extern D_L40_0024112C, 4");
extern u8 *tie_bounds;
__asm__(".extern D_L40_00248EF4, 4");
extern u8 *tie_bounds_00489BC0;
extern s32 *local_player_count_ptr;
extern u8 *tie_bounds_views[];
extern s32 tie_colour_data_views_l40[];
extern s32 tie_colour_data_l40;

/* tie_follow_moby_mp: moves a tie along with a moby (the story levels' copy, with the multiplayer split screens' loops): on the first call it finds the nearest tie (`tie_nearest`), then each frame, when the moby moved or its colour
 * (+0x78..+0x7A) changed, it moves the tie's matrix (`tie_instances`), updates the tie of every split-screen view and sets its colour in the colour tables (`tie_set_colour`). The state keeps the moby's last position, rotation and colour.
 * @param moby the moby
 * @param follow_state what the tie last followed
 * @param point the model point to attach to */
void tie_follow_moby_mp(TieCarrierMoby *moby, TieFollowState *follow_state, s32 point) {
    s32 moved, colour_changed, tie, visible, i, j;
    s32 *view_count;
    u8 r, g, b;
    TieMatrixRow *tie_matrix;

    if (follow_state->s20 == 0) {
        tie = tie_nearest(moby, point);
        if (tie != -1) {
            follow_state->s24 = tie;
            follow_state->s20 = 1;
        }
        if (follow_state->s20 != 0) {
            moby->fl34 |= 0x41;
            follow_state->h2c = 8;
            follow_state->h2e = rand_int_mp(0, 7);
            *(u128_t_00489BC0 *)follow_state = *(u128_t_00489BC0 *)((u8 *)moby + 0x10);
            *(u128_t_00489BC0 *)((u8 *)follow_state + 0x10) = *(u128_t_00489BC0 *)((u8 *)moby + 0xF0);
            follow_state->s28 = moby->w78;
        } else {
            follow_state->s20 = -1;
        }
    } else if (follow_state->s20 != -1) {
        moved = vec_distance((u8 *)moby + 0x10, follow_state) > 0.0001f;
        moved |= (moby->f8 != follow_state->f18 || moby->f4 != follow_state->f14);
        colour_changed = moby->w78 != follow_state->s28;
        if (moved || colour_changed) {
            if (moved) {
                tie_matrix = tie_instances + follow_state->s24;
                tie_matrix->x = moby->x;
                tie_matrix->y = moby->y;
                tie_matrix->z = moby->z;
                mat3_from_euler_vu0(tie_matrix, (u8 *)moby + 0xF0);
                if (follow_state->h2c == 0) visible = 1; else visible = (frame_counter % follow_state->h2c) == follow_state->h2e;
                instance_update_bounds(follow_state->s24, visible);
            }
            if (colour_changed) {
                b = ((u8 *)moby)[0x7A];
                g = ((u8 *)moby)[0x79];
                r = ((u8 *)moby)[0x78];
                tie_set_colour(tie_bounds + follow_state->s24 * 32, r, g, b);
                if (*local_player_count_ptr >= 2) {
                    for (i = 1; i < *local_player_count_ptr; i++) {
                        tie_colour_data_l40 = tie_colour_data_views_l40[i];
                        tie_set_colour(tie_bounds_views[i] + follow_state->s24 * 32, r, g, b);
                    }
                    tie_colour_data_l40 = tie_colour_data_views_l40[0];
                }
            }
            *(u128_t_00489BC0 *)follow_state = *(u128_t_00489BC0 *)((u8 *)moby + 0x10);
            *(u128_t_00489BC0 *)((u8 *)follow_state + 0x10) = *(u128_t_00489BC0 *)((u8 *)moby + 0xF0);
            follow_state->s28 = moby->w78;
        }
    }
    view_count = local_player_count_ptr;
    *(s16 *)(tie_bounds_00489BC0 + follow_state->s24 * 32 + 0x10) = 0x7F80;
    if (*view_count >= 2) {
        for (j = 1; j < *view_count; j++) {
            *(s16 *)(tie_bounds_views[j] + follow_state->s24 * 32 + 0x10) = 0x7F80;
        }
    }
}
/* localdecomp:end func_L40_00489BC0 */

LINKER_REMNANT("asm/levels", func_L40_00489ED8);
