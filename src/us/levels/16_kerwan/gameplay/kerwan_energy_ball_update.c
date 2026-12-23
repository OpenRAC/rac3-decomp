#include "common.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L16_003E6D40 (src/levels/16_kerwan/L16_003E6D40.c) */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern void kerwan_energy_ball_arcs_update(u8 *, void *, s32);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L16_003E4E20 */
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern s32 moby_state_entered(void *);
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern u8 *func_003BF7E8(u8 *);
extern f32 func_00388800(void *, void *);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern void agent_end(u8 *);
extern void func_003BD360(void *);
extern void draw_callback2_add(void *, void *);
extern void kerwan_energy_ball_draw(void *);

extern u8 *hero_moby[];
extern u8 hero_position_us[];
extern u8 *D_L16_001E98D8_003E4E20 __attribute__((section(".data")));
extern u8 *D_L16_001ED940_003E4E20[];
extern s32 D_L16_001DFC40_003E4E20;
__asm__(".extern D_L16_001DFC40_003E4E20, 16");
extern s32 energy_ball_shockwave_damage_flags_us;
__asm__(".extern D_L16_001DF51C, 4");
extern f32 energy_ball_shockwave_width_us;
__asm__(".extern D_L16_001DF520, 4");
extern f32 energy_ball_floor_height_offset_us;
__asm__(".extern D_L16_001DF524, 4");
extern f32 energy_ball_shockwave_radius_scale_us;
__asm__(".extern D_L16_001DF528, 4");
extern f32 energy_ball_shockwave_grow_step_us;
__asm__(".extern D_L16_001DF52C, 4");
extern s32 D_L16_001DF620_003E4E20;
__asm__(".extern D_L16_001DF620_003E4E20, 4");
extern f32 D_L16_001DF624_003E4E20;
__asm__(".extern D_L16_001DF624_003E4E20, 4");
extern f32 D_L16_001DF628_003E4E20;
__asm__(".extern D_L16_001DF628_003E4E20, 4");
extern s32 D_L16_001DF62C_003E4E20;
__asm__(".extern D_L16_001DF62C_003E4E20, 4");
extern s32 D_L16_001DF630_003E4E20;
__asm__(".extern D_L16_001DF630_003E4E20, 4");

typedef struct {
    f32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[4];
    u8 *unk10;
    f32 unk14;
    f32 unk18;
    s32 unk1C;
    u128_t unk20;
    u128_t unk30;
} KerwanEnergyBallVars;

/* a random offset vector: length random in [0, size), random yaw and pitch (func_0037E4B8) */
static __inline__ void dir_003E6D40(vu0_v4 *p, KerwanEnergyBallVars *v) {
    f32 r1 = func_0037E2A8();
    f32 r2 = func_0037E2A8();
    func_0037E4B8(p, func_0037E250(0.0f, v->unk18 * v->unk0 * D_L16_001DF624_003E4E20), r1, r2);
}

void kerwan_energy_ball_update(u8 *m) {
    KerwanEnergyBallVars *v;
    u8 *p;
    u8 *h;
    vu0_v4 old;
    vu0_v4 pos;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 *pp;
    f32 r1;
    f32 r2;
    f32 lim;
    f32 d;
    f32 t;
    s32 i;
    s32 n;
    s32 j;
    f32 f;

    p = m + 0x10;
    old = *(vu0_v4 *)(m + 0x10);
    v = *(KerwanEnergyBallVars **)(m + 0x68);
    switch (m[0x20]) {
    case 0:
        vec_add_ba(m + 0x10, m + 0x10, &v->unk20);
        break;
    case 1:
        vec_add_ab(m + 0x10, m + 0x10, &v->unk20);
        if (coll_sphere_push(p, 0, m, v->unk18) != 0 && D_L16_001E98D8_003E4E20 == hero_moby[0]) {
            *(f32 *)(m + 0x18) = *(f32 *)(v->unk10 + 0x18) + 1.618f + energy_ball_floor_height_offset_us;
            moby_set_state(m, 2, -1);
        }
        lim = *(f32 *)(v->unk10 + 0x18) + 1.618f + energy_ball_floor_height_offset_us;
        if (*(f32 *)(m + 0x18) <= lim) {
            *(f32 *)(m + 0x18) = lim;
            moby_set_state(m, 2, -1);
        }
        for (i = 0; i < D_L16_001DF620_003E4E20; i++) {
            dir_003E6D40(&pos, v);
            vec_add_ba(&pos, m + 0x10, &pos);
            pp = &pos;
            qzero(&a);
            a.w = D_L16_001DF628_003E4E20;
            vec_add_ab(&a, &a, &v->unk30);
            qzero(&b);
            vec_add_ab(&b, &b, &v->unk30);
            particle_spawn_three_phase(pp, &a, &b, D_L16_001DF630_003E4E20, D_L16_001DF630_003E4E20, 1, 0x1E,
                              func_0037E208(10, 20), D_L16_001DF62C_003E4E20);
        }
        if (D_L16_001DFC40_003E4E20 >= v->unk8) {
            func_003BEBF8((f32 *)v, 0.0f, 0.008333334f);
        }
        if (v->unk0 <= 0.0f) {
            func_003BD360(m);
            return;
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            qzero(&v->unk20);
            v->unk0 = v->unk18;
            *(f32 *)(m + 0x18) = *(f32 *)(v->unk10 + 0x18) + 1.618f + energy_ball_floor_height_offset_us;
            m[0x23] = 0x80;
            class_sound_play(0xB, 0, m, 0x1A0A);
            kerwan_energy_ball_arcs_update(m, &v->unk30, 1);
        }
        t = v->unk0 * energy_ball_shockwave_radius_scale_us;
        func_003BEBF8(&v->unk18, t, energy_ball_shockwave_grow_step_us);
        if (v->unk10 != 0) {
            v->unk30 = *(u128_t *)(func_003BF7E8(v->unk10) + 0x10);
        }
        vec_add_ab(m + 0x10, m + 0x10, &v->unk30);
        if (0.0f < v->unk14) {
            d = func_00388800(p, hero_position_us);
            if (d < v->unk18 && v->unk18 - energy_ball_shockwave_width_us < d) {
                h = hero_position_us - 0x80;
                if (*(f32 *)(h + 0x88) < *(f32 *)(m + 0x18)) {
                    qzero(&pos);
                    qzero(&a);
                    damage_queue_add(*(s32 *)(h + 0x25C0), v->unk4, energy_ball_shockwave_damage_flags_us, &pos, &a, v->unk14);
                    v->unk14 = 0.0f;
                }
            }
        }
        n = func_003CF790(m + 0x10, 1, hero_moby[0], 0, v->unk18 + 1.5f);
        for (j = 0; j < n; j++) {
            u8 *e = D_L16_001ED940_003E4E20[j];
            if (e != 0 && *(s16 *)(e + 0xAA) == 0x1ADA) {
                agent_end(e);
            }
        }
        if (t * 0.9f < v->unk18) {
            f = (t - v->unk18) / (t * 0.1f);
            if (1.0f < f) {
                f = 1.0f;
            } else if (f < 0.0f) {
                f = 0.0f;
            }
            m[0x23] = f * 128.0f;
        }
        if (m[0x23] == 0) {
            func_003BD360(m);
            return;
        }
        break;
    }
    vec_sub_ba(&pos, m + 0x10, &old);
    kerwan_energy_ball_arcs_update(m, &pos, 0);
    draw_callback2_add(kerwan_energy_ball_draw, m);
}
/* localdecomp:end func_L16_003E4E20 */
