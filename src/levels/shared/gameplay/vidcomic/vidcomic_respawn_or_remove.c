#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_00347868 */

extern void moby_remove(struct Moby *a0);
extern void moby_sounds_stop(struct Moby *a0, s32 a1);

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 flags;
} VidcomicRespawnOrRemoveMotion;


/* Handles a defeated vid-comic actor: removes it if bit 1 of its motion flags is set or bit 0 is
   clear (returns 1); otherwise puts it back at its saved position, hidden and silent, and
   returns 0. */
s32 vidcomic_respawn_or_remove(struct Moby *moby, u8 *motion) {
    s32 flags = ((VidcomicRespawnOrRemoveMotion *)motion)->flags;
    ((VidcomicRespawnOrRemoveMotion *)motion)->flags = flags & ~4;
    if ((flags & 2) || (motion[32] ^ 1) & 1) {
        moby_remove(moby);
        return 1;
    }
    *(vu0_q *)&moby->position = *(vu0_q *)motion;
    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
    moby->collision = 0;
    moby_sounds_stop(moby, 1);
    return 0;
}
/* localdecomp:end func_L31_00347868 */

/* localdecomp:start func_L31_003478E8 */
#include "vu0.h"

extern void vidcomic_body_move(void *, void *, s32, vu0_v4 *, f32, f32, f32, f32, f32, f32, f32, s32);

/* Moves a vid-comic body under gravity z: builds the vertical axis and runs the general mover
   with the radius b as both cast length and center height. */
void vidcomic_move_with_gravity(struct Moby *moby, void *pos, s32 velocity, s32 unused, f32 gravity, f32 radius, f32 ground_speed_max, f32 air_speed_max, f32 fall_speed_max, f32 damping, f32 braking) {
    vu0_v4 axis;

    qzero(&axis);
    axis.z = gravity;
    vidcomic_body_move(moby, pos, velocity, &axis, radius, ground_speed_max, air_speed_max, fall_speed_max, damping, braking, radius, 0);
}
/* localdecomp:end func_L31_003478E8 */
