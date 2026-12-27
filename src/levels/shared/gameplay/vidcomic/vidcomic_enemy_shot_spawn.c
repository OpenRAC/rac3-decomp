#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L30_00342D98 */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(f32 *);
extern void vec_scale(void *, f32 *, f32);
extern void moby_update_bounds(void *);
extern f32 vidcomic_enemy_shot_speed;
__asm__(".extern D_L30_001DCE48, 4");
__asm__(".extern D_L30_001DCE4C, 4");
extern f32 vidcomic_enemy_shot_scale;
/* Spawns a moby of class 0x15AD (a projectile) at the given position, flying along the given
   direction and facing it, on behalf of owner, with a lifetime of 333 frames. Returns it, or 0
   if it could not be spawned. */
struct Moby *vidcomic_enemy_shot_spawn(struct Moby *owner, vu0_q *position, f32 *direction) {
    struct Moby *shot = moby_spawn(0x15AD, 0x80);
    struct VidcomicEnemyShotVars *pvars;
    f32 pitch, speed;
    if (shot != 0) {
        pvars = shot->pvar;
        moby_follow_parent(shot, owner);
        pvars->unk_18 = -1;
        shot->rotation.z = angle_add(fast_atan2(direction[0], direction[1]), 1.5707964f);
        pitch = fast_atan2(vec_length_xy(direction), direction[2]);
        speed = vidcomic_enemy_shot_speed * 0.020000001f;
        shot->rotation.x = -pitch;
        vec_scale(pvars, direction, speed);
        *(vu0_q *)&shot->position = *position;
        pvars->owner = owner;
        *(vu0_q *)&shot->rotation = *(vu0_q *)&owner->rotation;
        shot->scale = shot->scale * vidcomic_enemy_shot_scale;
        pvars->unk_14 = 0x14D;
        shot->class_byte = 0;
        shot->mode_flags |= 0x41;
        moby_update_bounds(shot);
    }
    return shot;
}
/* localdecomp:end func_L30_00342D98 */
