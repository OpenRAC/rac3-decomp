#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapons_types.h"


/* localdecomp:start func_L01_00303C00 */
extern struct Moby *moby_spawn(s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern s32 particle_spawn_moby_strip(void *, s32, s32, s32, f32, f32);
extern void moby_update_bounds(struct Moby *);


/* Spawns a shot (class 0x3A6) at pos with velocity dir, aimed along it, fired by parent and
   carrying damage; it lives 200 frames. Returns the moby, or 0. */
struct Moby *projectile_spawn_trail_impact(struct Moby *parent, f32 *dir, vu0_q *pos, f32 damage) {
    struct Moby *moby;
    struct ProjectileSpawnTrailImpactVars *pvars;
    f32 pitch;

    moby = moby_spawn(0x3A6, 0x80);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 0;
        pvars = moby->pvar;
        moby->light = *(u64 *)&parent->light;
        *(vu0_q *)&moby->position = *pos;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)dir;
        pvars->unk_38 = 0xC8;
        pvars->parent = parent;
        pvars->damage = damage;
        moby->rotation.z = fast_atan2(dir[0], dir[1]);
        pitch = fast_atan2(vec_length_xy(dir), dir[2]);
        moby->rotation.y = -pitch;
        pvars->child = particle_spawn_moby_strip(moby, -1, 0xF0208080, 0x60, 0.1f, 0.01f);
        moby_update_bounds(moby);
        moby->mode_flags |= 1;
        moby->in_view = 0;
    }
    return moby;
}
/* localdecomp:end func_L01_00303C00 */

/* localdecomp:start func_L01_00303D30 */
/*
 * Spawns a moby of class 0x3EF at the point p, or at (10, 10, 10) when p is outside 2 to 1021 on
 * any axis, and stores record_index. Returns the moby, or 0.
 */
struct Moby *display_moby_spawn(f32 *position, s32 record_index) {
    struct Moby *moby;
    moby = moby_spawn(1007, 128);
    if (moby != 0) {
        moby->update_dist = 255;
        moby->mode_flags |= 65;
        if (position[0] < 2.0f || position[0] > 1021.0f || position[1] < 2.0f || position[1] > 1021.0f || position[2] < 2.0f || position[2] > 1021.0f) {
            *(s32 *)&moby->position.w = 0;
            moby->position.x = 10.0f;
            moby->position.y = 10.0f;
            moby->position.z = 10.0f;
        } else {
            *(vu0_q *)&moby->position = *(vu0_q *)position;
        }
        moby->class_byte = record_index;
    }
    return moby;
}
/* localdecomp:end func_L01_00303D30 */
