#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00535028 (src/levels/shared/L39_00535028.c) */
/* localdecomp:start func_L39_00534988 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos;
    u8 pad10[0x450];
} ExplosionMpCamera;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[2];
    u8 bA;
    u8 bB;
    u8 padC[0x1C - 0xC];
    f32 f1C;
} ExplosionMpSmokeState;
typedef struct {
    u8 pad0[9];
    u8 b9;
    s16 hA;
    u8 padC[0x20 - 0xC];
    ExplosionMpSmokeState sub;
} ExplosionMpSmokeParticle;

extern s32 D_L39_00241298_00534988;
extern ExplosionMpCamera mp_game_cameras_us[];
extern u8 coll_hit_point_mp_us[];
extern f32 explosion_jitter_offsets_mp_us[];
extern u8 particle_texture_table_mp_us[];
extern s32 explosion_jitter_index_mp_us;
__asm__(".extern D_L39_0024AE68, 4");

extern s32 moby_carry_pose(u8 *, s32, u8 *, u8 *, u8 *, u8 *);
extern s32 func_003883C8(void *);
extern f32 func_00388A28(f32, f32);
extern void moby_carry_delta(u8 *, s32, u8 *, void *);
extern void func_0037E2F0(void *, f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void *particle_spawn_glare_us(void *, void *, s32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern ExplosionMpSmokeParticle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, s32, s32);
extern f32 func_L39_005B25C8_00534988(void);
extern void *debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
extern void func_00388758(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_00389158(void *, void *, void *, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 coll_sphere_push(void *, f32, s32, u8 *);
extern void draw_callback_add(void *, void *);
extern void explosion_flash_draw(void);
extern void func_003BD360(void *);

void explosion_effect_update_mp(u8 *a0) {
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    vu0_v4 v4;
    vu0_v4 v5;
    u8 *s = *(u8 **)(a0 + 0x68);
    f32 ang;
    f32 a;
    f32 b;

    if (*(s32 *)(s + 0x38) != 0) {
        moby_carry_pose(a0, *(s32 *)(s + 0x38), a0 + 0x10, a0 + 0xF0, a0 + 0x10, a0 + 0xF0);
    }
    if (func_003883C8(s + 0x10) == 0) {
        ang = func_00388A28(mp_game_cameras_us[D_L39_00241298_00534988].pos.x - ((vu0_v4 *)(a0 + 0x10))->x,
                            mp_game_cameras_us[D_L39_00241298_00534988].pos.y - ((vu0_v4 *)(a0 + 0x10))->y);
        qzero(&v0);
        if (*(s32 *)(s + 0x38) != 0) {
            moby_carry_delta(a0, *(s32 *)(s + 0x38), a0 + 0x10, &v0);
        }
        if (*(s16 *)(s + 0x10) == 0x3A) {
            s32 i;
            for (i = 0; i < *(s16 *)(s + 0x32); i++) {
                func_0037E2F0(&v1, *(f32 *)(s + 0xC) * 0.25f, *(f32 *)(s + 0xC) * 0.3333333433f);
                vec_add_ab(&v1, &v1, &v0);
                particle_spawn_glare_us(a0 + 0x10, &v1, rand_int_mp_us(0x19, 0x28), 0.00405555591f);
            }
        }
        if (*(s16 *)(s + 0x10) == 0x39) {
            s32 i;
            s32 k;
            s32 sign = 1;
            for (i = 0; i < *(s32 *)(s + 0x2C); i++) {
                ExplosionMpSmokeParticle *q;
                sign = -sign;
                k = (explosion_jitter_index_mp_us + 1) % 44;
                v1.x = ((vu0_v4 *)(a0 + 0x10))->x + explosion_jitter_offsets_mp_us[k] * *(f32 *)(s + 0xC);
                explosion_jitter_index_mp_us = k;
                k = (explosion_jitter_index_mp_us + 1) % 44;
                v1.y = ((vu0_v4 *)(a0 + 0x10))->y + explosion_jitter_offsets_mp_us[k] * *(f32 *)(s + 0xC);
                explosion_jitter_index_mp_us = k;
                k = (explosion_jitter_index_mp_us + 1) % 44;
                v1.z = ((vu0_v4 *)(a0 + 0x10))->z + explosion_jitter_offsets_mp_us[k] * *(f32 *)(s + 0xC);
                explosion_jitter_index_mp_us = k;
                a = rand_range_mp_us(0.0166666675f, 0.0333333351f) * *(f32 *)(s + 0xC);
                b = rand_range_signed_mp_us(0.0f, 1.3962634f);
                func_0037E4B8(&v2, a, func_00389380(ang, rand_range_signed_mp_us(0.0f, 1.5707964f)), b);
                vec_add_ab(&v2, &v2, &v0);
                q = particle_spawn_smoke_us(&v1, 0.0f, 1.0f, 1.01f, *(f32 *)(s + 0xC) * 1.5f * 210000.0f, sign, &v2,
                                      *(s32 *)(s + 0x58), 0);
                if (q != 0) {
                    ExplosionMpSmokeState *p;
                    q->hA = rand_int_mp_us(0x28, 0x46);
                    q->b9 = 0x44;
                    p = &q->sub;
                    p->w4 = 3;
                    p->f1C = rand_int_mp_us(1, 10);
                    p->bA = 0x40;
                    p->bB = q->hA;
                }
            }
        }
        if (*(s16 *)(s + 0x10) == 0x38) {
            s32 i;
            for (i = 0; i < *(s16 *)(s + 0x30); i++) {
                a = rand_range_mp_us(0.43633232f, 0.7853982f);
                b = func_L39_005B25C8_00534988();
                func_0037E4B8(&v1, rand_range_mp_us(10.0f, 20.0f) * 0.0166666675f * *(f32 *)(s + 0xC), b, a);
                vec_add_ab(&v1, &v1, &v0);
                debris_piece_spawn_us(a0 + 0x10, &v1, rand_int_mp_us(120, 150), 2, 0, 1);
            }
        }
        if (*(s16 *)(s + 0x10) == 0x37 && *(s16 *)(s + 0x3C) != 0) {
            u8 *g;
            s32 i;
            a = func_L39_005B25C8_00534988();
            func_0037E2F0(&v1, 1.0f, 1.0f);
            vec_sub_ba(&v2, &mp_game_cameras_us[D_L39_00241298_00534988].pos, a0 + 0x10);
            func_00388758(&v3, &v2, &v1);
            func_00388830(&v3, &v3, 1.0f);
            g = particle_texture_table_mp_us;
            for (i = 0; i < 100; i++) {
                s32 n;
                u8 *e;
                n = rand_range_signed_mp_us(2.0f, 5.0f);
                func_00389158(&v4, &v3, &v1, a);
                func_00388830(&v4, &v4, *(f32 *)(s + 0xC) * 0.25f);
                e = particle_spawn_sprite(a0 + 0x10, &v4, rand_int_mp_us(0x14, 0x1B),
                                      *(s32 *)(s + 0x60), n, 0x4F, 0, *(f32 *)(s + 0xC) * 231000.0f,
                                              *(f32 *)(s + 0xC) * 252000.02f, 0.0f, 1);
                if (e != 0) {
                    e[2] = **(u8 **)(g + 0x170);
                }
                a = func_00389380(a, 0.06346652f);
            }
        }
        if (*(s16 *)(s + 0x10) == 0x36 && *(s16 *)(s + 0x16) != 0) {
            a = func_L39_005B25C8_00534988();
            if (coll_sphere_push(a0 + 0x10, 1.0f, 0x14, 0) != 0) {
                v1 = *(vu0_v4 *)(coll_hit_point_mp_us + 0x20);
                v2 = *(vu0_v4 *)coll_hit_point_mp_us;
            } else {
                func_0037E2F0(&v1, 1.0f, 1.0f);
                v2 = *(vu0_v4 *)(a0 + 0x10);
            }
            func_00388830(&v1, &v1, 0.05f);
            vec_add_ba(&v2, &v2, &v1);
            func_00388830(&v1, &v1, 1.0f);
            vec_sub_ba(&v3, &mp_game_cameras_us[D_L39_00241298_00534988].pos, a0 + 0x10);
            func_00388758(&v4, &v3, &v1);
            func_00388830(&v4, &v4, 1.0f);
            if (*(s16 *)(s + 0x36) != 0) {
                u8 *g = particle_texture_table_mp_us;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    u8 *e;
                    n = rand_range_signed_mp_us(2.0f, 5.0f);
                    func_00389158(&v5, &v4, &v1, a);
                    func_00388830(&v5, &v5, rand_range_mp_us(5.0f, 9.0f) * 0.0166666675f * *(f32 *)(s + 0xC));
                    if (i % 3 == 0) {
                        e = particle_spawn_sprite(&v2, &v5, rand_int_mp_us(0x14, 0x1B),
                                              *(s32 *)(s + 0x60), n, 0x4F, 0, *(f32 *)(s + 0xC) * 231000.0f,
                                              *(f32 *)(s + 0xC) * 252000.02f, 0.0f, 1);
                        if (e != 0) {
                            e[2] = **(u8 **)(g + 0x170);
                        }
                    }
                    a = func_00389380(a, 0.06346652f);
                }
            } else {
                u8 *g = particle_texture_table_mp_us;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    u8 *e;
                    n = rand_range_signed_mp_us(2.0f, 5.0f);
                    func_00389158(&v5, &v4, &v1, a);
                    func_00388830(&v5, &v5, *(f32 *)(s + 0xC) * 0.25f);
                    e = particle_spawn_sprite(&v2, &v5, rand_int_mp_us(0x14, 0x1B),
                                          *(s32 *)(s + 0x60), n, 0x4F, 0, *(f32 *)(s + 0xC) * 231000.0f,
                                              *(f32 *)(s + 0xC) * 252000.02f, 0.0f, 1);
                    if (e != 0) {
                        e[2] = **(u8 **)(g + 0x170);
                    }
                    a = func_00389380(a, 0.06346652f);
                }
            }
        }
        func_003883C8(s + 0x14);
        draw_callback_add(explosion_flash_draw, a0);
    } else {
        func_003BD360(a0);
    }
}
/* localdecomp:end func_L39_00534988 */
