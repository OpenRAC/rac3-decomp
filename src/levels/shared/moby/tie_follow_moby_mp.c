#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/tie_follow_moby_mp.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_moby.h"

/* localdecomp:start func_L40_00489BC0 */
/* from `tie_follow_moby` (the story levels' copy), with the multiplayer loops */
typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 p1c[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 tie;
    /* 0x28 */ s32 glow_color;
    /* 0x2C */ s16 h2c;
    /* 0x2E */ s16 h2e;
} TieFollowState;
extern s32 tie_nearest(void *, s32);
extern s32 rand_int_mp(s32, s32);
extern f32 vec_distance(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void instance_update_bounds(s32, s32);
extern void tie_set_colour(void *, s32, s32, s32);
extern struct TieInstances *tie_instances;
extern s32 frame_counter;
__asm__(".extern D_L40_0024112C, 4");
extern u8 *tie_bounds;
__asm__(".extern D_L40_00248EF4, 4");
extern u8 *tie_bounds_00489BC0;
extern s32 *local_player_count_ptr;
extern u8 *tie_bounds_views[];
extern s32 tie_colour_data_views_l40[];
extern s32 tie_colour_data_l40;

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u8 pad_12[0xE];
} TieBoundEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u8 pad_12[0xE];
} TieBoundsViewEntry;



/*
 * Moves a tie along with a moby (the story levels' copy, with the multiplayer split screens'
 * loops): on the first call it finds the nearest tie (`tie_nearest`), then each frame, when the
 * moby moved or its colour (+0x78..+0x7A) changed, it moves the tie's matrix (`tie_instances`),
 * updates the tie of every split-screen view and sets its colour in the colour tables
 * (`tie_set_colour`). The state keeps the moby's last position, rotation and colour.
 * @param moby the moby
 * @param follow_state what the tie last followed
 * @param point the model point to attach to.
 */
void tie_follow_moby_mp(struct Moby *moby, TieFollowState *follow_state, s32 point) {
    s32 moved, colour_changed, tie, visible, i, j;
    s32 *view_count;
    u8 r, g, b;
    struct TieInstances *tie_matrix;

    if (follow_state->unk_20 == 0) {
        tie = tie_nearest(moby, point);
        if (tie != -1) {
            follow_state->tie = tie;
            follow_state->unk_20 = 1;
        }
        if (follow_state->unk_20 != 0) {
            moby->mode_flags |= 0x41;
            follow_state->h2c = 8;
            follow_state->h2e = rand_int_mp(0, 7);
            *(vu0_q *)follow_state = *(vu0_q *)&moby->position;
            *(vu0_q *)&follow_state->unk_00[16] = *(vu0_q *)&moby->rotation;
            follow_state->glow_color = moby->glow_color;
        } else {
            follow_state->unk_20 = -1;
        }
    } else if (follow_state->unk_20 != -1) {
        moved = vec_distance(&moby->position, follow_state) > 0.0001f;
        moved |= (moby->rotation.z != follow_state->unk_18 || moby->rotation.y != follow_state->unk_14);
        colour_changed = moby->glow_color != follow_state->glow_color;
        if (moved || colour_changed) {
            if (moved) {
                tie_matrix = tie_instances + follow_state->tie;
                tie_matrix->x = moby->position.x;
                tie_matrix->y = moby->position.y;
                tie_matrix->z = moby->position.z;
                mat3_from_euler_vu0(tie_matrix, &moby->rotation);
                if (follow_state->h2c == 0) visible = 1; else visible = (frame_counter % follow_state->h2c) == follow_state->h2e;
                instance_update_bounds(follow_state->tie, visible);
            }
            if (colour_changed) {
                b = ((u8 *)moby)[0x7A];
                g = ((u8 *)moby)[0x79];
                r = *(u8 *)&moby->glow_color;
                tie_set_colour(tie_bounds + follow_state->tie * 32, r, g, b);
                if (*local_player_count_ptr >= 2) {
                    for (i = 1; i < *local_player_count_ptr; i++) {
                        tie_colour_data_l40 = tie_colour_data_views_l40[i];
                        tie_set_colour(tie_bounds_views[i] + follow_state->tie * 32, r, g, b);
                    }
                    tie_colour_data_l40 = tie_colour_data_views_l40[0];
                }
            }
            *(vu0_q *)follow_state = *(vu0_q *)&moby->position;
            *(vu0_q *)&follow_state->unk_00[16] = *(vu0_q *)&moby->rotation;
            follow_state->glow_color = moby->glow_color;
        }
    }
    view_count = local_player_count_ptr;
    ((TieBoundEntry *)tie_bounds_00489BC0)[follow_state->tie].unk_10 = 0x7F80;
    if (*view_count >= 2) {
        for (j = 1; j < *view_count; j++) {
            ((TieBoundsViewEntry *)tie_bounds_views[j])[follow_state->tie].unk_10 = 0x7F80;
        }
    }
}
/* localdecomp:end func_L40_00489BC0 */

LINKER_REMNANT("asm/levels", func_L40_00489ED8);
