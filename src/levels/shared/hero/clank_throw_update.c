#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_003AF1D0 */
typedef struct V4_003AF1D0 {
    f32 x, y, z, w;
} V4_003AF1D0;
typedef struct ClankThrowShot {
    u8 pad0[0x2C];
    f32 f2C;
} ClankThrowShot;
typedef struct HeroClankThrowView {
    u8 pad0[0x98];
    f32 f98;
    u8 pad9C[0x1A30 - 0x9C];
    V4_003AF1D0 v1A30;
    V4_003AF1D0 v1A40;
    ClankThrowShot *eff1A50;
    s32 w1A54;
    u8 pad1A58[4];
    f32 f1A5C;
    s32 w1A60;
    u8 pad1A64[0x25C0 - 0x1A64];
    void *w25C0;
    s32 w25C4;
    u8 pad25C8[4];
    s32 w25CC;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 b25E4;
} HeroClankThrowView;
extern HeroClankThrowView hero;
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
extern u8 *hero_pad;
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
    V4_003AF1D0 origin;
    V4_003AF1D0 velocity;
    V4_003AF1D0 aux;
    f32 elevation;
    f32 heading;
    f32 speed;
    f32 gravity;
    ClankThrowShot *shot;
    s32 state;

    if (hero.b25E4 == 1) {
        gravity = clank_throw_gravity * 0.00040000002f;
        elevation = clank_throw_elevation;
        heading = hero.f98;
        speed = clank_throw_speed;
        if (hero.f1A5C != 0.0f) {
            elevation = hero.f1A5C;
        }
        hero_point_local(&origin, 1, 0.4f, -0.2f, 0.45f);
        if (hero.w25C4 == 1) {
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
        throw_landing_find(gravity, &origin, &velocity, &hero.v1A30, &hero.v1A40, hero.w25C0, 0, (s32)&aux);
        hero.w1A54 = 1;
        state = hero.w25CC;
        if (state == 0 || state == 4 || state == 1) {
            if (timer_tick(&hero.w1A60) != 0 && (*(s32 *)(hero_pad + 0x1A4) & 0x28) != 0) {
                hero_play_sound(0x19, 0);
                if (hero.w25C4 != 1 && hero.w25C4 != 0x1D && hero.w25CC != 4) {
                    hero_change_state_thran(0x4F, 1);
                }
                if (hero.eff1A50 != 0) {
                    moby_reenter_state(hero.eff1A50);
                    hero.eff1A50 = 0;
                }
                hero.w1A60 = 0x21;
                shot = clank_throw_spawn(hero.w25C0, &origin, &velocity);
                hero.eff1A50 = shot;
                shot->f2C = shot->f2C * 1.7f;
            }
        }
    }
}
/* localdecomp:end func_L19_003AF1D0 */

/* localdecomp:start func_L19_003AF428 */
/* from the NTSC-U draft of func_L19_003AD7D8 (nonmatching/levels/`clank_throw_spawn`.c) */
#include "vu0.h"

extern vu0_v4 coll_hit_point_thran;
extern u8 *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_follow_parent(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
struct ClankThrowShot; /* `clank_throw_update` declares this function as Eff_003AF1D0 *(void *, void *, void *) */

/* Spawns the thrown projectile (class 0x1AB7) at origin with the given velocity and a random
   spin, and returns it, or 0 if no moby is free. If something is just behind the start point, it
   starts from a fixed hit point with the velocity reversed. */
struct ClankThrowShot *clank_throw_spawn(void *thrower, void *origin, void *velocity) {
    f32 behind[4] __attribute__((aligned(16)));
    f32 start[4] __attribute__((aligned(16)));
    u8 *shot;
    u8 *pvars;
    vu0_q position;

    shot = moby_spawn(0x1AB7, 0x80);
    if (shot != 0) {
        pvars = *(u8 **)(shot + 0x68);
        *(s32 *)pvars = 0xA7;
        *(f32 *)(pvars + 8) = rand_range(-0.041887905f, 0.041887905f);
        *(vu0_q *)(pvars + 0x20) = *(vu0_q *)velocity;
        moby_follow_parent(shot, thrower);
        position = *(vu0_q *)origin;
        *(vu0_q *)(shot + 0x10) = position;
        *(vu0_q *)start = position;
        vec_set_length(behind, pvars + 0x20, -0.5f);
        vec_add_ab(behind, behind, start);
        if (coll_line(behind, start, 2, 0, 0) != 0) {
            *(vu0_q *)(shot + 0x10) = *(vu0_q *)&coll_hit_point_thran;
            vec_scale(pvars + 0x20, pvars + 0x20, -1.0f);
        }
        moby_set_state(shot, 0, 0);
    }
    return (struct ClankThrowShot *)shot;
}
/* localdecomp:end func_L19_003AF428 */
