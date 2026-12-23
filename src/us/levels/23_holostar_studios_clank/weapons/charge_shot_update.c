#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L23_003099D0 (src/levels/23_holostar_studios_clank/L23_003099D0.c), rescaled
 * for 60 Hz: rates x5/6 (1/25.33 -> 1/30, 0.015 -> 0.0125, 1.0 -> 0.833333, 0.12 -> 0.1, 0.3 -> 0.25,
 * 0.02 -> 1/60), second-order rates x25/36 (0.0008 -> 0.000555556, 0.0024 -> 0.00166667), frame counts
 * x6/5 (17 -> 20, 42 -> 50, 43 -> 51, 4 -> 5, 8..17 -> 10..20) and no (n * 5 + 2) / 6 lifetime; the glow
 * fade keeps 40% a frame instead of 28%. */
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L23_00309748 */
/* vec_add_ab/vec_add_ba that also return the sum in its VU0 register, as in the PAL file (see its note). */
static __inline__ vu0_q vec_add_ab_q(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
    return qr;
}
static __inline__ vu0_q vec_add_ba_q(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
    return qr;
}
typedef int u128_t __attribute__((mode(TI)));
extern s32 charge_shot_hero_moby_slot;
extern s32 charge_shot_other_moby_slot;
extern void fe_func_003C2880(s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_99D0;
typedef struct {
    V4_99D0 vel;
    s32 x10;
    s32 x14;
    u8 pad18[0x2C - 0x18];
    s16 x2C;
    s16 x2E;
    u8 pad30[0x40 - 0x30];
    s16 x40;
} ChargeShotVars;
typedef struct {
    f32 x0;
    f32 x4;
    u8 pad8[8];
    V4_99D0 pos;
} ChargeShotLight;
extern struct Hero hero_us;
extern s32 charge_shot_sound_slot;
extern f32 charge_shot_damage;
extern u8 D_L23_001D6160;
typedef struct { u8 on; u8 pad1[3]; s32 color; long x8; } ChargeShotScreenTint;
extern ChargeShotScreenTint charge_shot_screen_tint __attribute__((section(".sdata")));
extern s32 frame_counter_holostar;
extern ChargeShotLight light_slots_holostar[];
extern u8 ball_touched_mobys_holostar[];
extern u8 *particle_type_textures_holostar[];
extern struct { u8 pad[0x140]; f32 x140; f32 x144; } camera_state_holostar_us;
__asm__(".extern D_L23_001DC630, 4");
__asm__(".extern D_L23_001DC62C, 4");
__asm__(".extern D_L23_001DC634, 4");
__asm__(".extern D_L23_001DC638, 4");
__asm__(".extern D_L23_001D6160, 16");
__asm__(".extern D_L23_001D6170, 16");
__asm__(".extern D_L23_001DECC0, 16");
extern f32 fe_func_003824E0(f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern void fe_func_0038CF68(void *, void *, f32);
extern void particle_spawn_moby_link_holostar(s32, void *, void *);
extern f32 fe_func_0038D160(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern u8 *particle_spawn_sprite(u128_t *, f32 *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 light_add(void *, s32, f32, f32);
extern void light_remove(s32);
extern void fe_func_003A4F28(s32);
extern s32 fe_func_003D4D00(void *, s32, void *, s32, f32);
extern void blast_damage_apply(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_L01_0032FE90(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void particle_spawn_on_joint_holostar(void *, int, int, int, float);
extern void fe_func_00382580(void *, f32, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern void fe_func_003C4C18(void *, f32);
extern s32 fe_func_00382468(s32);
extern u8 *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void particle_spawn_growing_holostar(void *, s32, s32, s32, s32, f32, f32);

void charge_shot_update(u8 *self) {
    ChargeShotVars *v = *(ChargeShotVars **)(self + 0x68);
    s32 *slot = (*(u8 **)(self + 0xB8) == (u8 *)hero_us.body_moby) ? &charge_shot_hero_moby_slot : &charge_shot_other_moby_slot;
    V4_99D0 v90;
    union {
        f32 lane[4];
        u128_t bits;
        vu0_q q;
    } vA0 __attribute__((aligned(16)));
    f32 vB0[4] __attribute__((aligned(16)));
    f32 sc, ang;
    s32 i, j, k;

    switch (self[0x20]) {
    case 0:
        if (v->x2E != 0) {
            if (hero_us.body_kind != 2 && v->x40 != 0) {
                goto off;
            }
            if (v->x10 == 0 && slot == &charge_shot_other_moby_slot) {
                charge_shot_screen_tint.on = 1;
                charge_shot_screen_tint.color = 0xFFFF00;
            }
            {
            s32 n = v->x10 + 1;
            sc = n * 0.033333335f;
            v->x10 = n;
            }
            if (1.0f < sc) {
                sc = 1.0f;
            }
            sc = sc * (sc * (v->x40 ? 15.0f : 10.0f));
            for (i = 0; i < (s32)sc; i++) {
                s32 lo, g, r;
                vA0.bits = 0;
                vA0.lane[0] = fe_func_003824E0(-1.0f, 1.0f);
                vA0.lane[1] = fe_func_003824E0(-1.0f, 1.0f);
                vA0.lane[2] = fe_func_003824E0(-1.0f, 1.0f);
                *(u128_t *)&v90 = vA0.bits;
                if (v->x40) {
                    lo = 0x4F;
                    g = 0xAF;
                    r = 0xFF;
                } else {
                    lo = 0x6F;
                    g = 0x1F;
                    r = 0xF;
                }
                g = fe_func_00382498(lo, g);
                r = fe_func_00382498(lo, r);
                if (r >= 0x100) {
                    r = 0xFF;
                }
                if (g >= 0x100) {
                    g = 0xFF;
                }
                fe_func_0038CF68(&v90, &v90, fe_func_003824E0(15.0f, 30.0f));
                vA0.q = vec_add_ab_q(&v90, &v90, (V4_99D0 *)(self + 0x10));
                { u32 c = 0x7F000000 | (g << 8); particle_spawn_moby_link_holostar((r << 16) | c | lo, &v90, self); }
            }
            *(u128_t *)&v90 = *(u128_t *)(self + 0x10);
            for (j = 3; j >= 0; j--) {
                s32 g;
                ChargeShotLight *e;
                ang = fe_func_0038D160(hero_us.pos.x - camera_state_holostar_us.x140, hero_us.pos.y - camera_state_holostar_us.x144);
                rand_range_signed(1.0f, 2.0f);
                vA0.lane[0] = v90.x + fe_func_003824E0(-0.45f, 0.45f);
                vA0.lane[1] = v90.y + fe_func_003824E0(-0.45f, 0.45f);
                vA0.lane[2] = v90.z + fe_func_003824E0(-0.45f, 0.45f);
                ang = fe_func_0038DAB8(ang, rand_range_signed(0.0f, -6.2831855f));
                vB0[0] = fe_func_0038D098(ang) * 0.012500001f;
                vB0[1] = fe_func_0038D0B0(ang) * 0.012500001f;
                vB0[2] = 0.0f;
                g = fe_func_00382498(10, 30);
                e = (ChargeShotLight *)particle_spawn_sprite(&vA0.bits, vB0, g, 0x804020, fe_func_00382498(-2, -4), 0x7F, 0, 168000.0f, 105000.0f, 0.00055555557f, 0);
                if (e) {
                    ((u8 *)e)[2] = *particle_type_textures_holostar[23];
                }
            }
            if (v->x10 < 50) {
                s32 n, r;
                n = charge_shot_screen_tint.color;
                r = (u32)n >> 24;
                if (charge_shot_screen_tint.x8 == 0 && r == 0xFF) {
                    r = 0x25;
                }
                if (r++ >= 0x24) {
                    r = 0x25;
                }
                charge_shot_screen_tint.x8 = 0x1F00000042L;
                charge_shot_screen_tint.color = (n & 0xFFFF00) | (r << 24);
            } else {
                charge_shot_screen_tint.color = charge_shot_screen_tint.color | 0xFF000000;
            }
            if (v->x2C != -1) {
                s32 n, r, g;
                f32 f20, f21, f22;
                ChargeShotLight *e;
                light_slots_holostar[v->x2C].pos.x = ((V4_99D0 *)(self + 0x10))->x;
                light_slots_holostar[v->x2C].pos.y = ((V4_99D0 *)(self + 0x10))->y;
                light_slots_holostar[v->x2C].pos.z = ((V4_99D0 *)(self + 0x10))->z;
                n = v->x10;
                if (!(n < 51)) {
                    n = 50;
                }
                if (!(-1 < n)) {
                    n = 0;
                }
                light_slots_holostar[v->x2C].pos.w = n * 7.0f / 50.0f;
                f21 = v->x10 / 30.0f;
                if (1.0f < f21) {
                    f21 = 1.0f;
                }
                {
                V4_99D0 *pp = &light_slots_holostar[v->x2C].pos;
                r = fe_func_00382498(15, 47) & 0xFF;
                g = fe_func_00382498(47, 63) & 0xFF;
                particle_spawn_growing_holostar(pp, r, g, fe_func_00382498(63, 127) & 0xFF, 20, f21 * 4.0f * 210000.0f, 0.0f);
                }
                light_slots_holostar[v->x2C].x0 = fe_func_003824E0(light_slots_holostar[v->x2C].x0 * 0.8f,
                                                         light_slots_holostar[v->x2C].pos.w * 2 / 7.0f);
                f22 = light_slots_holostar[v->x2C].x4 * 0.8f;
                f20 = light_slots_holostar[v->x2C].x0;
                light_slots_holostar[v->x2C].x4 = fe_func_003824E0(f20 < f22 ? f20 : f22, f20);
            } else if ((frame_counter_holostar & 3) == 0) {
                v->x2C = light_add((V4_99D0 *)(self + 0x10), 0, 0.0f, 0.0f);
            }
            goto clear;
        }
    off:
        D_L23_001D6160 = 0;
        charge_shot_screen_tint.on = 0;
        v->x10 = 0;
        v->vel.x = fe_func_0038D098(hero_us.rot.z) * 0.8333334f;
        /* SN weights the store through self at the deeper loop level and keeps
           it in the original saved register. RAC2's trigger handler uses the same
           one-pass group to weight missing above fail in
           src/levels/00_aranos_tutorial/L00_003D54A8-f7-g8.c. */
        do {
            v->vel.y = fe_func_0038D0B0(hero_us.rot.z) * 0.8333334f;
            v->vel.z = 0;
            self[0x20] = 1;
            v->x14 = 0;
        } while (0);
        goto clear;
    case 1:
    {
        f32 f21, f22, sz;
        s32 n;
        ChargeShotLight *e;
        f21 = v->x14 * 0.8333334f * 0.5f + 1.3f;
        v->x14 = v->x14 + 1;
        f22 = f21 + 3.5f;
        f21 = f21 * 0.5f;
        if (v->x2C != -1) {
            light_slots_holostar[v->x2C].pos.w *= 0.4f;
            if (light_slots_holostar[v->x2C].pos.w < 0.0001f) {
                light_remove(v->x2C);
                v->x2C = -1;
            }
        }
        if (v->x14 < 51 && hero_us.body_kind == 2) {
            vA0.q = vec_add_ba_q(((V4_99D0 *)(self + 0x10)), ((V4_99D0 *)(self + 0x10)), &v->vel);
            if (!(((V4_99D0 *)(self + 0x10))->x < 2.0f) && !(1021.0f < ((V4_99D0 *)(self + 0x10))->x) && !(((V4_99D0 *)(self + 0x10))->y < 2.0f) && !(1021.0f < ((V4_99D0 *)(self + 0x10))->y) &&
                !(((V4_99D0 *)(self + 0x10))->z < 2.0f) && !(1021.0f < ((V4_99D0 *)(self + 0x10))->z)) {
                goto ok;
            }
        }
        if (*(u8 **)(self + 0xB8) == (u8 *)hero_us.body_moby && charge_shot_sound_slot != -1) {
            fe_func_003A4F28(charge_shot_sound_slot);
            charge_shot_sound_slot = -1;
        }
        fe_func_003C2880(*slot);
        *slot = 0;
        goto end;
    ok:
                if (v->x40) {
                    s32 hit, cr, cg, cb;
                    hit = fe_func_003D4D00(((V4_99D0 *)(self + 0x10)), 0x10, hero_us.body_moby, 0, f21);
                    vA0.bits = *(u128_t *)(self + 0x10);
                    blast_damage_apply(self, &vA0, ball_touched_mobys_holostar, hit, 0, 0x10B0000, 2, 1, -1, charge_shot_damage, 1.0f, 1.0f);
                    if (hit != 0 && (frame_counter_holostar & 1)) {
                        func_L01_0032FE90(self + 0x10, 0, 2, 2, 2, 5, 5, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    n = 50 - v->x14;
                    if (!(n < 6)) {
                        n = 5;
                    }
                    sz = f22 * 0.3f * 210000.0f;
                    cr = fe_func_00382498(63, 127);
                    cg = fe_func_00382498(47, 63);
                    cb = fe_func_00382498(15, 47);
                    particle_spawn_on_joint_holostar(self, 0x4F000000 | (cr << 16) | (cg << 8) | cb, n, -1, sz);
                    fe_func_00382580(&v90, f22 * 0.016666668f, f22 * 2 * 0.016666668f);
                    for (k = 0; k < 8; k++) {
                        s32 c;
                        fe_func_0038CE20(&vA0, v, -0.10000001f);
                        fe_func_003C4C18(&vA0, 0.25f);
                        vA0.lane[2] += 0.10000001f;
                        c = fe_func_00382468(2) ? 0x7FFF7F40 : 0x7FFFDF80;
                        e = (ChargeShotLight *)particle_spawn_fire_puff_us(((V4_99D0 *)(self + 0x10)), &vA0, c, 0xFF0000, fe_func_00382498(10, 20), 0, -1, -1, 0, 315000.0f);
                        if (e) {
                            *(f32 *)((u8 *)e + 0x2C) = 0.0016666667f;
                            ((u8 *)e)[2] = *particle_type_textures_holostar[53];
                        }
                    }
                    goto clear;
                }
                {
                s32 hit;
                hit = fe_func_003D4D00(((V4_99D0 *)(self + 0x10)), 0x10, *(void **)(self + 0xB8), 0, f21);
                vA0.bits = *(u128_t *)(self + 0x10);
                blast_damage_apply(self, &vA0, ball_touched_mobys_holostar, hit, 0, 0x10B0007, 2, 1, -1, charge_shot_damage, 1.0f, 1.0f);
                if (hit != 0 && (frame_counter_holostar & 1)) {
                    func_L01_0032FE90(self + 0x10, 0, 2, 2, 2, 5, 5, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                                      0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
                fe_func_00382580(&v90, f22 * 0.016666668f, f22 * 2 * 0.016666668f);
                }
                goto clear;
    }
    default:
        goto clear;
    }
clear:
    v->x2E = 0;
end:;
}
/* localdecomp:end func_L23_00309748 */
