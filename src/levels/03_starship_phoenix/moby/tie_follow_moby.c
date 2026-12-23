#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/moby/tie_follow_moby.h"

/* localdecomp:start func_L03_0043C610 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; f32 x, y, z; u8 p1c[0x18]; u16 fl34; u8 p36[0x42]; s32 w78; u8 p7c[0x78]; f32 f4, f8; } StoryTieCarrierMoby;
typedef struct { u8 p0[0x14]; f32 f14, f18; u8 p1c[4]; s32 s20, s24, s28; s16 h2c, h2e; } StoryTieFollowState;
typedef struct { u8 p0[0x30]; f32 x, y, z; u8 p3c[4]; } StoryTieMatrixRow;
extern s32 tie_nearest(void *, s32);
extern s32 rand_int(s32, s32);
extern f32 vec_distance(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void tie_instance_update_bounds(s32, s32);
extern void tie_set_colour(void *, s32, s32, s32);
extern StoryTieMatrixRow *tie_instances; __asm__(".extern D_L03_001E085C, 16");
extern s32 level_frame_count; __asm__(".extern D_001DF4C0_sda, 4");
extern u8 *D_001E0854_sda; __asm__(".extern D_001E0854_sda, 4");

/* Moves a tie along with a moby: on the first call finds the nearest tie (giving up for good if
   there is none), then moves the tie when the moby moves or turns and recolors it when the
   moby's color (+0x78) changes. The moby's last position, rotation and color are kept in follow. */
void tie_follow_moby(StoryTieCarrierMoby *moby, StoryTieFollowState *follow, s32 group) {
    s32 has_moved, color_changed, slot, visible;
    StoryTieMatrixRow *tie_matrix;
    if (follow->s20 == 0) {
        slot = tie_nearest(moby, group);
        if (slot != -1) {
            follow->s24 = slot;
            follow->s20 = 1;
        }
        if (follow->s20 != 0) {
            moby->fl34 |= 0x41;
            follow->h2c = 8;
            follow->h2e = rand_int(0, 7);
        } else {
            follow->s20 = -1;
            return;
        }
    } else {
        if (follow->s20 == -1) return;
        has_moved = vec_distance((u8 *)moby + 0x10, follow) > 0.0001f;
        has_moved |= (moby->f8 != follow->f18 || moby->f4 != follow->f14);
        color_changed = moby->w78 != follow->s28;
        if (has_moved == 0) {
            if (color_changed == 0) return;
        } else {
            tie_matrix = tie_instances + follow->s24;
            tie_matrix->x = moby->x;
            tie_matrix->y = moby->y;
            tie_matrix->z = moby->z;
            mat3_from_euler_vu0(tie_matrix, (u8 *)moby + 0xF0);
            if (follow->h2c == 0) visible = 1; else visible = (level_frame_count % follow->h2c) == follow->h2e;
            tie_instance_update_bounds(follow->s24, visible);
        }
        if (color_changed) {
            tie_set_colour(D_001E0854_sda + follow->s24 * 32, ((u8 *)moby)[0x78], ((u8 *)moby)[0x79], ((u8 *)moby)[0x7A]);
        }
    }
    *(u128_t *)follow = *(u128_t *)((u8 *)moby + 0x10);
    *(u128_t *)((u8 *)follow + 0x10) = *(u128_t *)((u8 *)moby + 0xF0);
    follow->s28 = moby->w78;
}
/* localdecomp:end func_L03_0043C610 */
