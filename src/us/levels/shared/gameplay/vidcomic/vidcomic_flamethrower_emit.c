#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

extern s32 D_L30_001DF2C0_003512E0;
#include "vu0.h"
#include "structs/gameplay_types.h"
extern u8 D_L30_001E2120_003512E0[];
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);

/* localdecomp:start func_L30_003512E0 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ f32 angle;
    /* 0x1C */ s32 unk_1C;
} VidcomicFlameEmitVars;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 pad20[0x68 - 0x20];
    /* 0x68 */ VidcomicFlameEmitVars *unk_68;
} O_00352208;

extern struct Hero hero_us;
__asm__(".extern D_L30_001DD8A8_003512E0, 4");
__asm__(".extern D_L30_001DD8A4_003512E0, 4");
__asm__(".extern D_L30_001DD8A0_003512E0, 4");
__asm__(".extern D_L30_001DD8E0_003512E0, 4");
__asm__(".extern D_L30_001DD8E4_003512E0, 4");
__asm__(".extern D_L30_001DDA74, 4");
__asm__(".extern D_L30_001DDA70, 4");
__asm__(".extern D_L30_001DDA20_003512E0, 4");
__asm__(".extern D_L30_001DDA24_003512E0, 4");
__asm__(".extern D_L30_001DDA60, 4");
__asm__(".extern D_L30_001DD9B4_003512E0, 1");
__asm__(".extern D_L30_001DD9B5, 1");
__asm__(".extern D_L30_001DD9B6, 1");
__asm__(".extern D_L30_001DD9B7, 1");
__asm__(".extern D_L30_001DD9B9, 1");
__asm__(".extern D_L30_001DD9C4_003512E0, 4");
__asm__(".extern D_L30_001DD9D8_003512E0, 4");
__asm__(".extern D_L30_001DD9DC_003512E0, 4");
__asm__(".extern D_L30_001DDA30_003512E0, 4");
__asm__(".extern D_L30_001DD9D4_003512E0, 4");
__asm__(".extern D_L30_001DD9BC_003512E0, 4");
__asm__(".extern D_L30_001DD9C0_003512E0, 4");
__asm__(".extern D_L30_001DD9CC_003512E0, 4");
__asm__(".extern D_L30_001DD9D0_003512E0, 4");
__asm__(".extern D_L30_001DD9C8_003512E0, 4");
__asm__(".extern D_L30_001DDA34_003512E0, 4");
__asm__(".extern D_L30_001DDA10_003512E0, 4");
__asm__(".extern D_L30_001DDA04_003512E0, 4");
__asm__(".extern D_L30_001DDA0C_003512E0, 4");
__asm__(".extern D_L30_001DDA14_003512E0, 4");
__asm__(".extern D_L30_001DDA18_003512E0, 4");
__asm__(".extern D_L30_001DDA08_003512E0, 4");
__asm__(".extern D_L30_001DDA38, 4");
__asm__(".extern D_L30_001DDA28_003512E0, 4");
__asm__(".extern D_L30_001DD9E8_003512E0, 4");
__asm__(".extern D_L30_001DD9E0_003512E0, 4");
__asm__(".extern D_L30_001DD9E4_003512E0, 4");
__asm__(".extern D_L30_001DDA2C_003512E0, 4");
__asm__(".extern D_L30_001DD9F8_003512E0, 4");
__asm__(".extern D_L30_001DD9F4_003512E0, 4");
__asm__(".extern D_L30_001DDA3C, 4");
__asm__(".extern D_L30_001DD9FC_003512E0, 4");
__asm__(".extern D_L30_001DD9EC_003512E0, 4");
__asm__(".extern D_L30_001DD9F0_003512E0, 4");
__asm__(".extern D_L30_001DDA6C, 4");
__asm__(".extern D_L30_001DDA00_003512E0, 4");
__asm__(".extern D_L30_001DDA64_003512E0, 4");
__asm__(".extern D_L30_001DDA68, 4");
extern s32 D_L30_001DD8A8_003512E0;
extern f32 D_L30_001DD8A4_003512E0;
extern f32 D_L30_001DD8A0_003512E0;
extern f32 D_L30_001DD8E0_003512E0;
extern f32 D_L30_001DD8E4_003512E0;
extern f32 D_L30_001DDA74;
extern f32 vidcomic_flame_damage_drop_us;
extern f32 D_L30_001DDA20_003512E0;
extern f32 D_L30_001DDA24_003512E0;
extern s32 vidcomic_flame_damage_interval_us;
extern u8 D_L30_001DD9B4_003512E0;
extern u8 vidcomic_flame_stream2_enabled_us;
extern u8 vidcomic_flame_stream3_enabled_us;
extern u8 vidcomic_flame_stream4_enabled_us;
extern u8 vidcomic_flame_hit_glow_enabled_us;
extern f32 D_L30_001DD9C4_003512E0;
extern f32 D_L30_001DD9D8_003512E0;
extern f32 D_L30_001DD9DC_003512E0;
extern s32 D_L30_001DDA30_003512E0;
extern s32 D_L30_001DD9D4_003512E0;
extern f32 D_L30_001DD9BC_003512E0;
extern f32 D_L30_001DD9C0_003512E0;
extern s32 D_L30_001DD9CC_003512E0;
extern s32 D_L30_001DD9D0_003512E0;
extern f32 D_L30_001DD9C8_003512E0;
extern s32 D_L30_001DDA34_003512E0;
extern s32 D_L30_001DDA10_003512E0;
extern f32 D_L30_001DDA04_003512E0;
extern f32 D_L30_001DDA0C_003512E0;
extern s32 D_L30_001DDA14_003512E0;
extern s32 D_L30_001DDA18_003512E0;
extern f32 D_L30_001DDA08_003512E0;
extern s32 vidcomic_flame_stream3_count_us;
extern f32 D_L30_001DDA28_003512E0;
extern s32 D_L30_001DD9E8_003512E0;
extern f32 D_L30_001DD9E0_003512E0;
extern f32 D_L30_001DD9E4_003512E0;
extern f32 D_L30_001DDA2C_003512E0;
extern f32 D_L30_001DD9F8_003512E0;
extern f32 D_L30_001DD9F4_003512E0;
extern s32 vidcomic_flame_stream4_count_us;
extern s32 D_L30_001DD9FC_003512E0;
extern f32 D_L30_001DD9EC_003512E0;
extern f32 D_L30_001DD9F0_003512E0;
extern s32 vidcomic_flame_stream4_colour_us;
extern s32 D_L30_001DDA00_003512E0;
extern s32 D_L30_001DDA64_003512E0;
extern s32 vidcomic_flame_stream4_texture_frame_us;
extern f32 D_L30_001E2240_003512E0[];
extern vu0_v4 D_L30_001E2110_003512E0;
extern vu0_v4 D_L30_001E9020_003512E0[];
extern u8 D_L30_001D66B0_003512E0[] __attribute__((section(".sdata")));
extern u8 *D_L30_0021F098_003512E0[];

extern f32 vidcomic_aim_angle(void);
extern void moby_point_position_us(void *, s32, void *);
extern f32 angle_wrap_us(f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vidcomic_projectile_spawn(void *, void *);
extern void vidcomic_ball_damage(u8 *, void *, s32, s32, s32, s32, f32, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern u8 *particle_spawn_glow_us(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 rand_below_us(s32);
extern f32 rand_range_signed_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vidcomic_flamethrower_nozzle_effects_us(void *, void *, void *);

/* Per-frame output of the vid-comic flamethrower while the hero holds its gadget: finds the
   nozzle and aim angle, launches flame particles and damage on a fixed interval, and spawns the
   streams of fire, glow and smoke. */
void vidcomic_flamethrower_emit_us(O_00352208 *self) {
    VidcomicFlameEmitVars *t = self->unk_68;
    f32 frac;
    f32 ang;
    f32 rad;
    f32 r;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    vu0_v4 dir;
    vu0_v4 pos;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 vF0;
    vu0_v4 v100;
    vu0_v4 v110;

    frac = (f32)t->unk_1C / (f32)D_L30_001DD8A8_003512E0;
    if (frac > 1.0f) {
        frac = 1.0f;
    }
    if (hero_us.vidcomic_weapon_moby == 0 || ((VidcomicFlamethrowerEmitView *)hero_us.vidcomic_weapon_moby)->unk_AA != 0x1C7E) {
        return;
    }
    t->angle = vidcomic_aim_angle();
    moby_point_position_us(hero_us.vidcomic_weapon_moby, 1, &self->pos);
    ang = angle_add_us(angle_wrap_us(rand_range_us(-D_L30_001DD8A4_003512E0, D_L30_001DD8A4_003512E0)), t->angle);
    rad = rand_range_us(D_L30_001DD8E4_003512E0, D_L30_001DD8E0_003512E0);
    dir.x = fast_cos_us(ang) * rad;
    dir.z = fast_sin_us(ang) * rad;
    pos = self->pos;
    pos.y = 100.0f;
    dir.y = 0.0f;
    if (hero_us.pos.z < D_L30_001E2240_003512E0[2] - 1.0f) {
        pos.z += D_L30_001DDA74;
    }
    vec_set_length_us(&v30, &dir, frac * 7.0f);
    v40 = pos;
    v40.z -= vidcomic_flame_damage_drop_us;
    vec_set_length_us(&v50, &dir, rand_range_us(D_L30_001DDA20_003512E0, D_L30_001DDA24_003512E0) * 0.0166666675f);
    v60 = *(vu0_v4 *)&hero_us.vel;
    v60.z = 0.0f;
    vec_add_ab(&v50, &v50, &v60);
    if (D_L30_001DF2C0_003512E0 % vidcomic_flame_damage_interval_us == 0 || t->unk_1C == 1) {
        vidcomic_projectile_spawn(&self->pos, &v50);
        vidcomic_ball_damage((u8 *)self, &dir, 0, -1, (s32)&v40, 0, D_L30_001DD8A0_003512E0, 2.0f);
    }
    if (vidcomic_flame_hit_glow_enabled_us && coll_sphere_push(&v30, 0, hero_us.body_moby, 1.25f)) {
        u8 *p;
        vec_scale_us(&v80, &D_L30_001E2110_003512E0, 0.05f);
        vec_set_length_us(&v70, &D_L30_001E9020_003512E0[2], 0.05f);
        vec_add_ba(&v70, &v70, &D_L30_001E9020_003512E0[0]);
        p = particle_spawn_glow_us(&v70, D_L30_001D66B0_003512E0, 0x4F5050FF, 0x102434EE,
                              rand_range_us(0.4f, 0.7f) * 210000.0f, 1.5f, rand_int_us(10, 20), 1, -1, -1, 1);
        if (p) {
            p[2] = D_L30_0021F098_003512E0[91][0];
        }
    }
    v90 = ((VidcomicFlamethrowerFirePuffView *)hero_us.body_moby)->unk_E0;
    vec_scale_us(&v90, &v90, D_L30_001DD9C4_003512E0);
    v70 = pos;
    vec_set_length_us(&v80, &dir, rand_range_us(D_L30_001DD9D8_003512E0, D_L30_001DD9DC_003512E0) * 0.0166666675f);
    vec_sub_ab(&v80, &v80, &v90);
    vec_add_ab(&v80, &v80, &v60);
    for (i = 0; i < D_L30_001DDA30_003512E0; i++) {
        if (D_L30_001DD9B4_003512E0) {
            particle_spawn_flame(&v70, &v80, D_L30_001DD9D4_003512E0, 0x808080, 0x1E,
                              D_L30_001DD9CC_003512E0, D_L30_001DD9D0_003512E0, 0,
                              D_L30_001DD9BC_003512E0 * 210000.0f, D_L30_001DD9C0_003512E0 * 210000.0f, D_L30_001DD9C8_003512E0);
        }
    }
    vA0 = pos;
    vB0 = v80;
    for (j = 0; j < D_L30_001DDA34_003512E0; j++) {
        if (vidcomic_flame_stream2_enabled_us) {
            u8 *p;
            p = particle_spawn_flame(&vA0, &vB0, D_L30_001DDA10_003512E0, 0x800000, 0x1E,
                                  D_L30_001DDA14_003512E0, D_L30_001DDA18_003512E0, 0,
                                  D_L30_001DDA04_003512E0 * 210000.0f, D_L30_001DDA0C_003512E0 * 210000.0f, D_L30_001DDA08_003512E0);
            if (p) {
                p[2] = D_L30_0021F098_003512E0[23][0];
                p[3] = rand_below_us(2) ? 0x44 : 0x48;
            }
        }
    }
    vC0 = dir;
    vD0 = v50;
    for (k = 0; k < vidcomic_flame_stream3_count_us; k++) {
        vC0.x = fast_cos_us(t->angle) * rad;
        vC0.z = fast_sin_us(t->angle) * rad;
        vC0.y = 0.0f;
        vec_set_length_us(&vD0, &vC0, rand_range_us(D_L30_001DDA20_003512E0 * D_L30_001DDA28_003512E0, D_L30_001DDA24_003512E0 * D_L30_001DDA28_003512E0) * 0.0166666675f);
        vec_rotate_axis_us(&vD0, &vD0, D_L30_001E2120_003512E0, rand_range_us(-0.14835298f, 0.04363323f));
        if (vidcomic_flame_stream3_enabled_us) {
            s32 life = rand_below_us(0x1E);
            f32 a = D_L30_001DD9E0_003512E0 * 210000.0f;
            f32 b = D_L30_001DD9E4_003512E0 * 210000.0f;
            u8 *p = particle_spawn_flame(&pos, &vD0, D_L30_001DD9E8_003512E0, 0x808080, life, 0x7F, 0, 0, a, b,
                                  rand_range_signed_us(-0.0013888889f, 0.0f));
            if (p) {
                if (rand_below_us(4)) {
                    p[2] = D_L30_0021F098_003512E0[91][4];
                    p[3] = rand_below_us(4) ? 0x44 : 0x48;
                } else {
                    p[2] = D_L30_0021F098_003512E0[91][0];
                    p[3] = 0x48;
                }
            }
        }
    }
    vF0 = dir;
    v100 = v50;
    vF0.x = fast_cos_us(t->angle) * rad;
    vF0.z = fast_sin_us(t->angle) * rad;
    vF0.y = 0.0f;
    vec_set_length_us(&v100, &vF0, rand_range_us(D_L30_001DDA20_003512E0 * D_L30_001DDA2C_003512E0, D_L30_001DDA24_003512E0 * D_L30_001DDA2C_003512E0) * 0.0166666675f);
    vec_scale_us(&v110, D_L30_001E2120_003512E0, D_L30_001DD9F8_003512E0);
    vec_add_ba(&v100, &v110, &v100);
    vec_scale_us(&v110, D_L30_001E2120_003512E0, D_L30_001DD9F4_003512E0);
    vec_add_ab(&vE0, &v110, &pos);
    for (m = 0; m < vidcomic_flame_stream4_count_us; m++) {
        if (vidcomic_flame_stream4_enabled_us) {
            u8 *p = particle_spawn_flame(&vE0, &v100, D_L30_001DD9FC_003512E0, vidcomic_flame_stream4_colour_us, 0x1E, D_L30_001DDA00_003512E0, D_L30_001DDA18_003512E0, 0,
                                  D_L30_001DD9EC_003512E0 * 210000.0f, D_L30_001DD9F0_003512E0 * 210000.0f, rand_range_signed_us(-0.0013888889f, 0.0f));
            if (p) {
                p[3] = rand_below_us(8) ? 0x48 : 0x44;
                p[2] = D_L30_0021F098_003512E0[D_L30_001DDA64_003512E0][vidcomic_flame_stream4_texture_frame_us];
            }
        }
    }
    vidcomic_flamethrower_nozzle_effects_us(self, &pos, &vD0);
    vidcomic_flamethrower_fire_puff_us(self, &pos, &vD0);
}
/* localdecomp:end func_L30_003512E0 */
