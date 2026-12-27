#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef struct {
    /* 0x00 */ vu0_v4 r[4];
} M4_360940;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0xF8 - 0x18];
    /* 0xF8 */ f32 angle;
} O_360940;
typedef struct {
    u8 unk_00[0x44];
    u8 damage;
    u8 unk_45[0x5F - 0x45];
    u8 unk_5F;
    u8 unk_60[0x220 - 0x60];
    vu0_v4 unk_220;
    u8 unk_230[0x2FC - 0x230];
    void *unk_2FC;
    u8 unk_300[0x4E4 - 0x300];
    s32 unk_4E4;
} C_360940;

extern s32 moby_joint_matrix_us(void *, s32, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 muzzle_flash_spawn(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern s32 moby_point_position_us(void *, s32, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void bolt_projectile_spawn(void *, void *, void *, s32, f32);

static __inline__ void qcopy_360940(void *dst, void *src) {
    *(vu0_q *)dst = *(vu0_q *)src;
}

/* localdecomp:start func_L04_00360940 */
extern f32 D_001DD724_sda;
__asm__(".extern D_001DD724_sda, 4");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");

/* Aims a moby part at the hero: reads a joint matrix, turns toward the target with an angle limit,
 * and if coll_line finds a clear line calls `bolt_projectile_spawn` to fire with the computed direction. */
void tyhrranoid_three_eyed_volley_fire_us(O_360940 *o, C_360940 *c, s32 n, s32 d) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c2;
    M4_360940 m;
    vu0_v4 v70;
    vu0_v4 v80;
    f32 diff;

    moby_joint_matrix_us(c->unk_2FC, 0, &m);
    moby_play_sound_us(0, 0, o);
    qcopy_360940(&v70, &m.r[3]);
    qcopy_360940(&v80, &m.r[0]);
    muzzle_flash_spawn(o, &v70, &v80, 0.65f);
    vec_sub_ba(&a, &c->unk_220, &m.r[3]);
    vec_set_length_us(&a, &a, D_001DD724_sda * 0.016666668f);
    if (c->unk_4E4 == 0) {
        diff = angle_between_us(o->angle, fast_atan2_us(c->unk_220.x - o->unk_10, c->unk_220.y - o->unk_14));
        if (1.0471976f < diff) {
            vec_set_length_us(&a, &m, D_001DD724_sda * 0.016666668f);
        }
    }
    vec_set_length_us(&b, &m, D_001DD724_sda * 0.016666668f);
    vec3_lerp_us(&c2, &a, &b, (f32)n / (f32)d);
    if (level_current_us == 13) {
        if (c2.z < -0.17453292f) {
            c2.z = -0.17453292f;
        }
    }
    moby_point_position_us(c->unk_2FC, 0, &v80);
    moby_point_position_us(o, 0, &v70);
    if (coll_line_us(&v70, &v80, 0x10, o, 0) == 0) {
        if (c->unk_5F != 0) {
            bolt_projectile_spawn(o, &c2, &m.r[3], 0x10001, (f32)c->damage);
        } else {
            bolt_projectile_spawn(o, &c2, &m.r[3], 1, (f32)c->damage);
        }
    }
}
/* localdecomp:end func_L04_00360940 */
