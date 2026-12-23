#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_titanium_bolt_follow_hero.h"

/* localdecomp:start func_L31_003BD168 */
#include "vu0.h"
extern s32 level_current;
extern u8 D_001BBB18[];
extern u8 story_flags[];
extern u8 hero[];
__asm__(".extern D_L31_001DEE28, 4");
extern s32 vidcomic_bolt_leave_frames;
__asm__(".extern D_L31_001DEE30, 4");
extern f32 vidcomic_bolt_exit_angle;
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(u8 *);
extern void message_show(s32, s32, s32);
extern s32 titanium_bolts_found_in_level(s32);
extern s32 titanium_bolts_in_level(s32);
extern void objectives_refresh_all(void);
extern void vidcomic_titanium_bolt_follow_hero(u8 *);
extern s32 timer_tick(void *);
extern f32 angle_sub(f32, f32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Update of a reward object that starts hidden if already taken: once triggered it shows a
   message, marks itself taken and, when every titanium bolt has been found, unlocks the related
   flag with a second message. It stays beside the hero until the hero does something (+0x360),
   then swings round and disappears. */
void vidcomic_titanium_bolt_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 found;
    s32 total;
    u8 *ratchet;

    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        if (*(s32 *)(vars + 4) < 0 || D_001BBB18[level_current - 5] != 0) {
            moby_set_state(moby, 4, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_is_triggered(moby)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            *(s32 *)vars = 0;
            message_show(0xC93, -1, 0);
            D_001BBB18[level_current - 5] = 1;
            if (story_flags[0xB9] == 0) {
                found = 0;
                total = 0;
                for (i = 0; i < 0x24; i++) {
                    found += titanium_bolts_found_in_level(i);
                    total += titanium_bolts_in_level(i);
                }
                if (found >= total) {
                    story_flags[0xB9] = 1;
                    objectives_refresh_all();
                    message_show(0x12B0, -1, 0);
                }
            }
        }
        vidcomic_titanium_bolt_follow_hero(moby);
        ratchet = hero;
        if (*(s32 *)(ratchet + 0x360) != 0 && *(s32 *)(ratchet + 0x35C) == 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            *(s32 *)(vars + 8) = vidcomic_bolt_leave_frames;
        }
        vidcomic_titanium_bolt_follow_hero(moby);
        if (timer_tick(vars + 8)) {
            f32 error = angle_sub(*(f32 *)vars, vidcomic_bolt_exit_angle);
            if (fabs_asm(error) < 0.031415927f) {
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            *(u16 *)(moby + 0x34) |= 2;
        }
        break;
    }
}
/* localdecomp:end func_L31_003BD168 */

/* localdecomp:start func_L31_003BD3B0 */
#include "vu0.h"
extern f32 vidcomic_bolt_orbit_distance;
__asm__(".extern D_L31_001DEE1C, 4");
extern f32 vidcomic_bolt_leave_distance;
__asm__(".extern D_L31_001DEE20, 4");
extern f32 vidcomic_bolt_orbit_scale;
__asm__(".extern D_L31_001DEE24, 4");
extern s32 vidcomic_bolt_leave_frames;
__asm__(".extern D_L31_001DEE28, 4");
extern f32 vidcomic_bolt_orbit_speed;
__asm__(".extern D_L31_001DEE2C, 4");
extern f32 vidcomic_bolt_exit_angle;
__asm__(".extern D_L31_001DEE30, 4");
extern f32 vidcomic_bolt_spin_speed;
__asm__(".extern D_L31_001DEE34, 4");
extern f32 vidcomic_bolt_orbit_axis_angle;
__asm__(".extern D_L31_001DEE38, 4");
extern s32 D_L31_001DEE3C;
__asm__(".extern D_L31_001DEE3C, 4");
extern s32 D_L31_001DEE40;
__asm__(".extern D_L31_001DEE40, 4");
extern f32 vidcomic_bolt_sparkle_size;
__asm__(".extern D_L31_001DEE44, 4");
extern f32 D_L31_001DEE48;
__asm__(".extern D_L31_001DEE48, 4");
extern f32 D_L31_001DEE4C;
__asm__(".extern D_L31_001DEE4C, 4");
extern s32 D_L31_001DEE50;
__asm__(".extern D_L31_001DEE50, 4");
extern f32 vidcomic_bolt_jitter_sparkle_size;
__asm__(".extern D_L31_001DEE54, 4");
extern f32 D_L31_001DEE58;
__asm__(".extern D_L31_001DEE58, 4");
extern f32 D_L31_001DEE5C;
__asm__(".extern D_L31_001DEE5C, 4");
extern u8 hero_position[];
typedef struct {
    u8 pad0[0x24];
    f32 scale;
} VidcomicBoltClass;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    VidcomicBoltClass *pclass;
    u8 pad28[4];
    f32 scale;
    u8 pad30[0x68 - 0x30];
    f32 *pvar;
    u8 pad6C[0xF0 - 0x6C];
    f32 rx;
    f32 ry;
    f32 rz;
} VidcomicBoltMoby;
extern f32 lerp(f32, f32, f32);
extern f32 angle_sub(f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern f32 angle_add(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 moby_target_size(u8 *);
extern void vec_scale(void *, void *, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern s32 rand_below(s32);
extern void particle_spawn_drift(void *, void *, s32, s32, s32, s32, s32, s32, f32);

/* Holds the object at an orbiting position next to the hero, easing its angle, distance and
   size, and emits sparkle particles around it. */
void vidcomic_titanium_bolt_follow_hero(u8 *moby_ptr) {
    VidcomicBoltMoby *moby = (VidcomicBoltMoby *)moby_ptr;
    vu0_v4 offset;
    vu0_v4 up_axis;
    vu0_v4 back_axis;
    vu0_v4 spark_pos;
    vu0_v4 spark_velocity;
    vu0_v4 jitter;
    f32 *vars = moby->pvar;
    f32 distance;
    f32 turn;
    f32 size;
    s32 i;

    if (moby->state == 2) {
        distance = vidcomic_bolt_orbit_distance;
        vars[0] = angle_add(vars[0], vidcomic_bolt_orbit_speed);
    } else {
        distance = lerp(vidcomic_bolt_leave_distance, vidcomic_bolt_orbit_distance,
                          (f32)((s32 *)vars)[2] / (f32)(vidcomic_bolt_leave_frames + 1));
        if (((s32 *)vars)[2] == 0) {
            turn = fabs_asm(angle_sub(vars[0], vidcomic_bolt_exit_angle));
            if (1.5707964f < turn) {
                turn = 1.5707964f;
            } else if (turn < -1.5707964f) {
                turn = -1.5707964f;
            }
            turn /= 1.5707964f;
            StepAngleTowardTarget(vars, 1, vidcomic_bolt_exit_angle, vidcomic_bolt_orbit_speed * turn);
        } else {
            vars[0] = angle_add(vars[0], vidcomic_bolt_orbit_speed);
        }
    }
    moby->scale = lerp(1.0f, vidcomic_bolt_orbit_scale, distance / vidcomic_bolt_orbit_distance) *
                         moby->pclass->scale;
    qzero(&back_axis);
    qzero(&up_axis);
    up_axis.z = 1.0f;
    back_axis.y = -1.0f;
    vec_rotate_axis(&offset, &back_axis, &up_axis, vidcomic_bolt_orbit_axis_angle);
    vec_rotate_axis(&offset, &offset, &back_axis, vars[0]);
    vec_set_length(&offset, &offset, distance);
    vec_add_ba(&moby->pos, hero_position, &offset);
    moby->pos.z += moby_target_size(*(u8 **)(hero_position + 0x2540)) * 2;
    moby->rx = angle_add(moby->rx, vidcomic_bolt_spin_speed);
    moby->ry = -vars[0];
    vec_scale(&spark_pos, moby, 0.0009765625f);
    vec_random_direction_length(&spark_velocity, D_L31_001DEE4C, D_L31_001DEE48);
    size = vidcomic_bolt_sparkle_size;
        size *= moby->scale;
        size /= moby->pclass->scale;
    particle_spawn_drift(&spark_pos, &spark_velocity, D_L31_001DEE40, D_L31_001DEE3C, rand_below(0xFF) & 0xFF, 0, 0x40, 0, size);
    for (i = 0; i < 3; i++) {
        vec_random_direction_length(&jitter, D_L31_001DEE5C, D_L31_001DEE58);
        vec_add_ab(&spark_velocity, &spark_velocity, &jitter);
        size = vidcomic_bolt_jitter_sparkle_size;
        size *= moby->scale;
        size /= moby->pclass->scale;
        particle_spawn_drift(&spark_pos, &spark_velocity, D_L31_001DEE50, D_L31_001DEE3C, rand_below(0xFF) & 0xFF, 0, 0x40, 0, size);
    }
}
/* localdecomp:end func_L31_003BD3B0 */
