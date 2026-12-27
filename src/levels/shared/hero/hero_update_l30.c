#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/pad.h"

/* localdecomp:start func_L30_004BC770 */
typedef struct {
    /* 0x0000 */ u8 pad0[64];
    /* 0x0040 */ u8 v64[64];
    /* 0x0080 */ vu0_q v128;
    /* 0x0090 */ u8 v144[8];
    /* 0x0098 */ f32 f152;
    /* 0x009C */ u8 pad9c[656 - 156];
    /* 0x0290 */ s32 w656;
    /* 0x0294 */ u8 pad294[5172 - 660];
    /* 0x1434 */ s16 h5172;
    /* 0x1436 */ u8 pad1436[8256 - 5174];
    /* 0x2040 */ vu0_q hist[32];
    /* 0x2240 */ u8 pad2240[8800 - 8768];
    /* 0x2260 */ f32 f8800;
    /* 0x2264 */ f32 f8804;
    /* 0x2268 */ u8 pad2268[9668 - 8808];
    /* 0x25C4 */ s32 w9668;
    /* 0x25C8 */ u8 pad25c8[9700 - 9672];
    /* 0x25E4 */ u8 b9700;
    /* 0x25E5 */ u8 pad25e5[9716 - 9701];
    /* 0x25F4 */ u8 b9716;
    /* 0x25F5 */ u8 pad25f5[9836 - 9717];
    /* 0x266C */ f32 fhist[32];
    /* 0x26EC */ s32 w9964;
    /* 0x26F0 */ s32 w9968;
    /* 0x26F4 */ s32 w9972;
    /* 0x26F8 */ s32 w9976;
    /* 0x26FC */ u8 pad26fc[10296 - 9980];
    /* 0x2838 */ f32 f10296;
    /* 0x283C */ f32 f10300;
    /* 0x2840 */ f32 f10304;
} HeroUpdateL30;
extern struct Hero hero;
extern u8 hero_previous_position[];
extern u8 strafing[];
extern struct Pad *hero_pad;
extern s32 hero_camera_allowed(void);
extern s32 timer_tick_short(void *a0);
extern u8 hero_pick_gravity_mode(void);
extern f32 stick_magnitude(void);
extern f32 vec_length_xy(void *a0);
extern f32 fast_atan2(f32 a, f32 b);
extern void **class_vtable_get(s32 a0, s32 a1, s32 a2);
extern void vidcomic_platforms_set_solid(f32);
extern void hero_update_state_vidcomic(void);
extern void matrix_from_angles(void *a0, void *a1);
extern void mat4_identity(void *a0);
extern void matrix_transpose_rotation(void *a0, void *a1);
extern void hero_l30_collision_size_update(s32 a0);
extern void hero_probe_wall_and_drop(void);
extern void hero_timers_update_vidcomic(void);
/* from `hero_update` (src/levels/shared/hero/hero_joint_and_point_effects.c) */
void hero_update_l30(void) {
    void **prof;
    struct Pad *pl;
    HeroUpdateL30 *q;
    s32 t;

    *(vu0_q *)hero_previous_position = *(vu0_q *)(hero_previous_position - 8800);
    if ((hero_pad->held & 3) && hero_camera_allowed() == 0) {
        q = (HeroUpdateL30 *)(hero_previous_position - 8928);
        if (q->h5172 <= 0) {
            q->h5172 = 1;
        }
    } else {
        timer_tick_short(strafing);
    }
    if (hero.state == 16) {
        hero.lockon_strafing = 0;
    }
    hero.gravity_mode = hero_pick_gravity_mode();
    hero.moby_stood_on = 0;
    hero.stick_x = hero_pad->lx;
    hero.stick_y = -hero_pad->ly;
    hero.stick_length = stick_magnitude();
    if (vec_length_xy(&hero.stick_x) < 0.25f) {
        pl = hero_pad;
        t = ((pl->raw_held >> 13) & 1) - ((pl->raw_held >> 15) & 1);
        hero.stick_x = (f32)t;
        t = (pl->raw_held >> 14) & 1;
        hero.stick_y = (f32)((pl->raw_held & 0x1000) ? 1 - t : -t);
    }
    hero.stick_mag = stick_magnitude();
    hero.stick_angle = fast_atan2(hero.stick_x, hero.stick_y);
    if (hero.body_kind == 5) {
        vidcomic_platforms_set_solid(0.0f);
    }
    prof = class_vtable_get(7791, 0, 12);
    if (prof != 0) {
        ((void (*)(void))prof[1])();
    }
    hero_update_state_vidcomic();
    (*(HeroUpdateL30 *)&hero).fhist[(*(HeroUpdateL30 *)&hero).w9964] = hero.rot.z;
    hero.yaw_history_next = (hero.yaw_history_next + 1) % 32;
    if (++hero.yaw_history_count > 32) {
        hero.yaw_history_count = 32;
    }
    (*(HeroUpdateL30 *)&hero).hist[(*(HeroUpdateL30 *)&hero).w9972] = *(vu0_q *)&hero.pos;
    hero.pos_history_next = (hero.pos_history_next + 1) % 32;
    if (++hero.pos_history_count > 32) {
        hero.pos_history_count = 32;
    }
    matrix_from_angles(&(*(HeroUpdateL30 *)&hero), (*(HeroUpdateL30 *)&hero).v144);
    mat4_identity((*(HeroUpdateL30 *)&hero).v64);
    matrix_transpose_rotation((*(HeroUpdateL30 *)&hero).v64, &(*(HeroUpdateL30 *)&hero));
    hero_l30_collision_size_update(0);
    hero_probe_wall_and_drop();
    hero_timers_update_vidcomic();
    if (hero.body_kind == 5) {
        vidcomic_platforms_set_solid(1.0f);
    }
    if (prof != 0) {
        ((void (*)(void))prof[2])();
    }
}
/* localdecomp:end func_L30_004BC770 */
