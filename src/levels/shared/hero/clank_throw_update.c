#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L19_003AF1D0 */
extern struct Hero hero;
extern f32 clank_throw_max_elevation;
__asm__(".extern D_L19_001DE5C8, 4");
extern f32 clank_throw_elevation;
__asm__(".extern D_L19_001DE5CC, 4");
extern f32 clank_throw_speed;
__asm__(".extern D_L19_001DE5D0, 4");
extern f32 clank_throw_gravity;
__asm__(".extern D_L19_001DE5D4, 16");
extern f32 camera_yaw_thran[];
__asm__(".extern D_L19_001E2098, 16");
extern f32 camera_pitch_thran[];
__asm__(".extern D_L19_001E2114, 16");
extern struct Pad *hero_pad;
extern void hero_point_local(void *, s32, f32, f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 throw_landing_find(f32, void *, void *, void *, void *, void *, s32, s32);
extern s32 timer_tick(void *);
extern s32 hero_play_sound(s32, s32);
extern void hero_change_state_thran(s32, s32);
extern void moby_reenter_state(void *);
extern ClankThrowShot *clank_throw_spawn(void *, void *, void *);

/* When the hero's body kind is 1, previews a throw: aims from the hero's facing (or the camera
   in action 1) and traces where it would land. On a fire button press with the cooldown over,
   replaces the previous projectile with a new one. */
void clank_throw_update(void) {
    Vec4f origin;
    Vec4f velocity;
    Vec4f aux;
    f32 elevation;
    f32 heading;
    f32 speed;
    f32 gravity;
    ClankThrowShot *shot;
    s32 state;

    if (hero.body_kind == 1) {
        gravity = clank_throw_gravity * 0.00040000002f;
        elevation = clank_throw_elevation;
        heading = hero.rot.z;
        speed = clank_throw_speed;
        if (hero.throw_elevation != 0.0f) {
            elevation = hero.throw_elevation;
        }
        hero_point_local(&origin, 1, 0.4f, -0.2f, 0.45f);
        if (hero.state == 1) {
            f32 max_elevation;

            heading = camera_yaw_thran[0];
            elevation = angle_add(-camera_pitch_thran[0], elevation);
            elevation = angle_add(elevation, 0.32f);
            max_elevation = clank_throw_max_elevation;
            if (max_elevation < elevation) {
                elevation = max_elevation;
            }
            if (elevation < -max_elevation) {
                elevation = -max_elevation;
            }
        }
        dir_from_angles(&velocity, speed, heading, elevation);
        throw_landing_find(gravity, &origin, &velocity, &hero.throw_landing, &hero.throw_landing_normal, hero.body_moby, 0, (s32)&aux);
        hero.unk_1A54 = 1;
        state = hero.state_type;
        if (state == 0 || state == 4 || state == 1) {
            if (timer_tick(&hero.unk_1A60) != 0 && (hero_pad->pressed & 0x28) != 0) {
                hero_play_sound(0x19, 0);
                if (hero.state != 1 && hero.state != 0x1D && hero.state_type != 4) {
                    hero_change_state_thran(0x4F, 1);
                }
                if (hero.charge_shot_moby != 0) {
                    moby_reenter_state(hero.charge_shot_moby);
                    hero.charge_shot_moby = 0;
                }
                hero.unk_1A60 = 0x21;
                shot = clank_throw_spawn(hero.body_moby, &origin, &velocity);
                hero.charge_shot_moby = shot;
                shot->unk_2C = shot->unk_2C * 1.7f;
            }
        }
    }
}
/* localdecomp:end func_L19_003AF1D0 */

/* localdecomp:start func_L19_003AF428 */
#include "vu0.h"

extern vu0_v4 coll_hit_point_thran;
extern struct Moby *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_follow_parent(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
ClankThrowShot; /* `clank_throw_update` declares this function as Eff_003AF1D0 *(void *, void *, void *) */

/* Spawns the thrown projectile (class 0x1AB7) at origin with the given velocity and a random
   spin, and returns it, or 0 if no moby is free. If something is just behind the start point, it
   starts from a fixed hit point with the velocity reversed. */
ClankThrowShot *clank_throw_spawn(void *thrower, void *origin, void *velocity) {
    f32 behind[4] __attribute__((aligned(16)));
    f32 start[4] __attribute__((aligned(16)));
    struct Moby *shot;
    struct ClankThrowVars *pvars;
    vu0_q position;

    shot = moby_spawn(0x1AB7, 0x80);
    if (shot != 0) {
        pvars = shot->pvar;
        pvars->unk_00 = 0xA7;
        pvars->unk_08 = rand_range(-0.041887905f, 0.041887905f);
        *(vu0_q *)&pvars->unk_20 = *(vu0_q *)velocity;
        moby_follow_parent(shot, thrower);
        position = *(vu0_q *)origin;
        *(vu0_q *)&shot->position = position;
        *(vu0_q *)start = position;
        vec_set_length(behind, &pvars->unk_20, -0.5f);
        vec_add_ab(behind, behind, start);
        if (coll_line(behind, start, 2, 0, 0) != 0) {
            shot->position = coll_hit_point_thran;
            vec_scale(&pvars->unk_20, &pvars->unk_20, -1.0f);
        }
        moby_set_state(shot, 0, 0);
    }
    return (ClankThrowShot *)shot;
}
/* localdecomp:end func_L19_003AF428 */
