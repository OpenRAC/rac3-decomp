#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/moby/tie_follow_moby.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_moby.h"

/* localdecomp:start func_L03_0043C610 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 p1c[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 slot;
    /* 0x28 */ s32 glow_color;
    /* 0x2C */ s16 h2c;
    /* 0x2E */ s16 h2e;
} StoryTieFollowState;
extern s32 tie_nearest(void *, s32);
extern s32 rand_int(s32, s32);
extern f32 vec_distance(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void tie_instance_update_bounds(s32, s32);
extern void tie_set_colour(void *, s32, s32, s32);
extern struct TieInstances *tie_instances; __asm__(".extern D_L03_001E085C, 16");
extern s32 level_frame_count; __asm__(".extern D_001DF4C0_sda, 4");
extern u8 *D_001E0854_sda; __asm__(".extern D_001E0854_sda, 4");

/* Moves a tie along with a moby: on the first call finds the nearest tie (giving up for good if
   there is none), then moves the tie when the moby moves or turns and recolors it when the
   moby's color (+0x78) changes. The moby's last position, rotation and color are kept in follow. */
void tie_follow_moby(struct Moby *moby, StoryTieFollowState *follow, s32 group) {
    s32 has_moved, color_changed, slot, visible;
    struct TieInstances *tie_matrix;
    if (follow->unk_20 == 0) {
        slot = tie_nearest(moby, group);
        if (slot != -1) {
            follow->slot = slot;
            follow->unk_20 = 1;
        }
        if (follow->unk_20 != 0) {
            moby->mode_flags |= 0x41;
            follow->h2c = 8;
            follow->h2e = rand_int(0, 7);
        } else {
            follow->unk_20 = -1;
            return;
        }
    } else {
        if (follow->unk_20 == -1) return;
        has_moved = vec_distance(&moby->position, follow) > 0.0001f;
        has_moved |= (moby->rotation.z != follow->unk_18 || moby->rotation.y != follow->unk_14);
        color_changed = moby->glow_color != follow->glow_color;
        if (has_moved == 0) {
            if (color_changed == 0) return;
        } else {
            tie_matrix = tie_instances + follow->slot;
            tie_matrix->x = moby->position.x;
            tie_matrix->y = moby->position.y;
            tie_matrix->z = moby->position.z;
            mat3_from_euler_vu0(tie_matrix, &moby->rotation);
            if (follow->h2c == 0) visible = 1; else visible = (level_frame_count % follow->h2c) == follow->h2e;
            tie_instance_update_bounds(follow->slot, visible);
        }
        if (color_changed) {
            tie_set_colour(D_001E0854_sda + follow->slot * 32, *(u8 *)&moby->glow_color, ((u8 *)moby)[0x79], ((u8 *)moby)[0x7A]);
        }
    }
    *(vu0_q *)follow = *(vu0_q *)&moby->position;
    *(vu0_q *)&follow->unk_00[16] = *(vu0_q *)&moby->rotation;
    follow->glow_color = moby->glow_color;
}
/* localdecomp:end func_L03_0043C610 */
