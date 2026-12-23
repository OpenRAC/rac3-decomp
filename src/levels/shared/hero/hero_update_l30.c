#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_004BC770 */
typedef int s128_004BC770 __attribute__((mode(TI)));
typedef struct {
    /* 0x0000 */ u8 pad0[64];
    /* 0x0040 */ u8 v64[64];
    /* 0x0080 */ s128_004BC770 v128;
    /* 0x0090 */ u8 v144[8];
    /* 0x0098 */ f32 f152;
    /* 0x009C */ u8 pad9c[656 - 156];
    /* 0x0290 */ s32 w656;
    /* 0x0294 */ u8 pad294[5172 - 660];
    /* 0x1434 */ s16 h5172;
    /* 0x1436 */ u8 pad1436[8256 - 5174];
    /* 0x2040 */ s128_004BC770 hist[32];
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
extern u8 hero[];
extern u8 hero_previous_position[];
extern u8 strafing[];
extern u8 *hero_pad;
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
/* from `hero_update` (src/levels/shared/L01_004E7338.c) */
void hero_update_l30(void) {
    void **prof;
    u8 *pl;
    HeroUpdateL30 *q;
    s32 t;

    *(s128_004BC770 *)hero_previous_position = *(s128_004BC770 *)(hero_previous_position - 8800);
    if ((*(u32 *)(hero_pad + 416) & 3) && hero_camera_allowed() == 0) {
        q = (HeroUpdateL30 *)(hero_previous_position - 8928);
        if (q->h5172 <= 0) {
            q->h5172 = 1;
        }
    } else {
        timer_tick_short(strafing);
    }
    if ((*(HeroUpdateL30 *)&hero).w9668 == 16) {
        (*(HeroUpdateL30 *)&hero).h5172 = 0;
    }
    (*(HeroUpdateL30 *)&hero).b9716 = hero_pick_gravity_mode();
    (*(HeroUpdateL30 *)&hero).w656 = 0;
    (*(HeroUpdateL30 *)&hero).f8800 = *(f32 *)(hero_pad + 264);
    (*(HeroUpdateL30 *)&hero).f8804 = -*(f32 *)(hero_pad + 268);
    (*(HeroUpdateL30 *)&hero).f10300 = stick_magnitude();
    if (vec_length_xy(&(*(HeroUpdateL30 *)&hero).f8800) < 0.25f) {
        pl = hero_pad;
        t = ((*(s32 *)(pl + 432) >> 13) & 1) - ((*(s32 *)(pl + 432) >> 15) & 1);
        (*(HeroUpdateL30 *)&hero).f8800 = (f32)t;
        t = (*(s32 *)(pl + 432) >> 14) & 1;
        (*(HeroUpdateL30 *)&hero).f8804 = (f32)((*(s32 *)(pl + 432) & 0x1000) ? 1 - t : -t);
    }
    (*(HeroUpdateL30 *)&hero).f10296 = stick_magnitude();
    (*(HeroUpdateL30 *)&hero).f10304 = fast_atan2((*(HeroUpdateL30 *)&hero).f8800, (*(HeroUpdateL30 *)&hero).f8804);
    if ((*(HeroUpdateL30 *)&hero).b9700 == 5) {
        vidcomic_platforms_set_solid(0.0f);
    }
    prof = class_vtable_get(7791, 0, 12);
    if (prof != 0) {
        ((void (*)(void))prof[1])();
    }
    hero_update_state_vidcomic();
    (*(HeroUpdateL30 *)&hero).fhist[(*(HeroUpdateL30 *)&hero).w9964] = (*(HeroUpdateL30 *)&hero).f152;
    (*(HeroUpdateL30 *)&hero).w9964 = ((*(HeroUpdateL30 *)&hero).w9964 + 1) % 32;
    if (++(*(HeroUpdateL30 *)&hero).w9968 > 32) {
        (*(HeroUpdateL30 *)&hero).w9968 = 32;
    }
    (*(HeroUpdateL30 *)&hero).hist[(*(HeroUpdateL30 *)&hero).w9972] = (*(HeroUpdateL30 *)&hero).v128;
    (*(HeroUpdateL30 *)&hero).w9972 = ((*(HeroUpdateL30 *)&hero).w9972 + 1) % 32;
    if (++(*(HeroUpdateL30 *)&hero).w9976 > 32) {
        (*(HeroUpdateL30 *)&hero).w9976 = 32;
    }
    matrix_from_angles(&(*(HeroUpdateL30 *)&hero), (*(HeroUpdateL30 *)&hero).v144);
    mat4_identity((*(HeroUpdateL30 *)&hero).v64);
    matrix_transpose_rotation((*(HeroUpdateL30 *)&hero).v64, &(*(HeroUpdateL30 *)&hero));
    hero_l30_collision_size_update(0);
    hero_probe_wall_and_drop();
    hero_timers_update_vidcomic();
    if ((*(HeroUpdateL30 *)&hero).b9700 == 5) {
        vidcomic_platforms_set_solid(1.0f);
    }
    if (prof != 0) {
        ((void (*)(void))prof[2])();
    }
}
/* localdecomp:end func_L30_004BC770 */
