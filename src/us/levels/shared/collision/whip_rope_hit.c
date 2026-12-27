#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_collision_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/collision_types.h"
#include "structs/hero_types.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `whip_rope_hit` in src/levels/shared/collision/whip_line_hit.c: the particle
 * lifetimes are not scaled to 50 Hz (PAL has (n * 5 + 2) / 6 on each), the progress thresholds are
 * 7 and 21 (PAL 6 and 18), two lifetimes are 8 (PAL 7), and the two extra emitters of the eighth
 * segment are elements 7 and 8 of the emitter array. k is declared after the other locals.
 */
/* localdecomp:start func_L01_00357F10 */
#include "vu0.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 pad2[0x6A];
    f32 unk_6C;
    u8 pad70[0x80];
} WhipWeaponRowDamage;
typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ struct Moby *unk_18;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ u8 unk_20[0x10];
} D_00357F10;

extern u8 arcing_shot_weapon_row_us[];
extern u8 item_weapon_rows_us[];
extern WhipWeaponRowDamage D_L01_002C5640_00357F10[];
extern GatlingVec4 whip_link_start_points_us[];
extern GatlingVec4 D_L01_002843A0_00357F10[];
extern struct Hero D_001A4BE0_00357F10;
__asm__(".extern D_001A4BE0_00357F10, 16");
extern u8 *D_L01_001E1AA0_00357F10[2];
extern u8 *D_L01_001E1AA4_00357F10[2];
extern s32 D_L01_001E1AA0_00357F10b;
extern u8 *D_L01_001E1AA4_00357F10b;
__asm__(".extern D_L01_001E1AA4_00357F10b, 16");
extern u8 D_L01_001E1AE0_00357F10[8];
extern GatlingVec4 coll_hit_point_us_l01[];
extern D_00357F10 D_L01_001EAA80_00357F10[];
extern u8 D_L01_002B2B80_00357F10[];
extern u8 *particle_type_textures_us[];
extern u8 zero_vector_us_l01[8];
extern s32 D_L01_001DD698_00357F10;
extern f32 D_L01_001DD690_00357F10;
extern s32 whip_particle_texture_type_us;
extern s32 whip_particle_texture_entry_us;
__asm__(".extern D_L01_001DD698_00357F10, 4");
__asm__(".extern D_L01_001DD690_00357F10, 4");
__asm__(".extern D_L01_001DD6C8, 4");
__asm__(".extern D_L01_001DD6CC, 4");

extern s32 random_next_us(void);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void fe_func_0038CDF8(void *, void *, void *, f32);
extern void fe_func_0038CE20(f32 *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_point_position_us(s32, s32, void *);
extern f32 rand_range_signed_us(f32, f32);
extern void whip_link_place_us(void *, void *, s32, void *, s32, s32);
extern s32 whip_line_hit(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, f32 f12, f32 f13);
extern void whip_link_hit_sparks_us(f32 *);
extern void whip_scorch_add(s32, f32 *, GatlingVec4 *, GatlingVec4 *);
extern s32 rumble_start(void *, void *);
extern void rumble_stop(s32, void *);
extern void draw_callback2_add(void *, void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void gravity_up(void *, void *);
extern struct Particle *particle_spawn_smoke_us(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_cold_splash(void *, void *, s32, f32, s32, s16, s32);
extern void whip_rope_draw(u8 *);

/* The Plasma Whip's rope step for a frame: places the nine links, hits along them while the hero
   is attacking (sparks, scorch mark, sound and rumble), spawns particles along the links
   according to weapon level, and queues the rope drawing. */
void whip_rope_hit_us(struct Moby *a0) {
    GatlingVec4 v0, v10, v20, v30, v40;
    s32 i = 1, t, ta, tb, col, n;
    struct WhipRopeHitRecord *q = a0->pvar;
    struct Particle *obj;
    s32 particle_col;
    u8 **p;
    s32 C;
    GatlingVec4 *w;
    f32 *e;
    f32 *e2;
    D_00357F10 *d;
    GatlingVec4 *p60;
    s32 k = D_L01_002C5640_00357F10[arcing_shot_weapon_row_us[0]].unk_01;
    s32 nin = 19;
    s32 one = 1;
    s32 lim = -1;
    s32 zero = 0;

    for (; i < 10; i++) {
        s32 skip = 0;
        if (D_L01_001DD698_00357F10 != 0 && D_001A4BE0_00357F10.state == nin) {
            skip = zero; if (i <= lim) skip = one;
        }
        if (q->unk_14 >= D_L01_001DD690_00357F10 && skip == 0) {
            v0.q = D_L01_002843A0_00357F10[i].q;
            whip_link_place_us(D_L01_001E1AA4_00357F10[i - 2], D_L01_001E1AA4_00357F10[i - 1], 0, &v0, i, D_L01_001E1AA0_00357F10b);
        } else {
            moby_attach_to_joint(D_L01_001E1AA4_00357F10[i - 2], D_L01_001E1AA4_00357F10[i - 1], 0, 0);
        }
    }
    {
    s32 j2, j3;
    if ((D_001A4BE0_00357F10.state == 19 && D_001A4BE0_00357F10.state_timer >= 7) ||
        (D_001A4BE0_00357F10.state == 20 && D_001A4BE0_00357F10.state_timer >= 21) ||
        q->unk_20 != 0) {
        w = coll_hit_point_us_l01;
        d = (D_00357F10 *)((u8 *)w - 0x20);
        p60 = (GatlingVec4 *)D_L01_001E1AE0_00357F10;
        for (j2 = 1; j2 < 10; j2++) {
            col = 0x10000;
            if ((k == 0 || k == 1)) {
                col = 0x110000;
            } else if (k == 2 || k == 3) {
                col = 0x210000;
            } else if (k >= 4) {
                col = 0x210000;
            }
            moby_point_position_us((s32)D_L01_001E1AA0_00357F10[j2 - 1], 0, &v0);
            moby_point_position_us((s32)D_L01_001E1AA0_00357F10[j2], 1, &v10);
            if (D_L01_001E1AA4_00357F10b != 0 && (D_L01_001E1AA4_00357F10b[0x34] ^ 1) & 1) {
                if (j2 == 8) {
                    moby_point_position_us((s32)D_L01_001E1AA0_00357F10[7], 0, &v20);
                    moby_point_position_us((s32)D_L01_001E1AA0_00357F10[8], 1, &v30);
                    vec_sub_ab(&v40, &v30, &v20);
                    fe_func_0038CE20(v40.f, &v40, 1.5f);
                    vec_add_ab(&v30, &v40, &v20);
                    whip_line_hit(a0, (s32)&v20, (s32)&v30, col, 1, 3, 0, (D_L01_002C5640_00357F10 + item_weapon_rows_us[0x7F])->unk_6C, 0.75f);
                }
                if (whip_line_hit(a0, (s32)&v0, (s32)&v10, col, 1, 3, 0, (D_L01_002C5640_00357F10 + item_weapon_rows_us[0x7F])->unk_6C, 0.75f)) {
                    p60->q = w[0].q;
                    v20.q = w[2].q;
                    e = v30.f;
                    for (n = 0; n < 10; n++) {
                        fe_func_0038CDF8(v30.f, ((GatlingVec4 *)((u8 *)D_L01_001E1AA4_00357F10 + 0x3c)), (GatlingVec4 *)(D_L01_001EAA80_00357F10->unk_20), rand_range_us(0.0f, 1.0f));
                        whip_link_hit_sparks_us(v30.f);
                    }
                    fe_func_0038CDF8(e, p60, w, rand_range_us(0.0f, 1.0f));
                    if (!(d->unk_18 != 0 && *(u8 **)&d->unk_18->pclass != 0 && (*(u8 **)&d->unk_18->pclass)[0x46] == 5)) {
                        whip_scorch_add((s32)a0, e, &v20, (GatlingVec4 *)zero_vector_us_l01);
                    }
                    moby_play_sound_us(6, 0, a0);
                    if (q->unk_20 == 0) {
                        q->unk_2C = rumble_start(D_L01_002B2B80_00357F10, 0);
                    }
                }
            }
        }
    }
    if (D_001A4BE0_00357F10.no_firing == 0 && D_L01_001E1AA4_00357F10b != 0 && (D_L01_001E1AA4_00357F10b[0x34] ^ 1) & 1) {
        s32 m;
        m = 0;
        gravity_up(&D_001A4BE0_00357F10.pos, &v0);
        if ((k == 0 || k == 1)) {
            C = k < 4;
        } else if (k == 2 || k == 3) {
            C = k < 4;
            m = 1;
        } else {
            m = (k < 4) ^ 1;
            C = k < 4;
        }
        for (j3 = 2; j3 < 10; j3++) {
            if (D_001A4BE0_00357F10.state == 19 || D_001A4BE0_00357F10.state == 20 || q->unk_20 != 0) {
                for (t = 0; t < 8; t++) {
                    obj = 0;
                    if (C) {
                        fe_func_0038CDF8(&v10, &whip_link_start_points_us[j3], &D_L01_002843A0_00357F10[j3], rand_range_us(0.0f, 1.0f));
                        if ((k == 0 || k == 1)) {
                            obj = particle_spawn_sprite_us(&v10, zero_vector_us_l01, fe_func_00382498(2, 3), fe_func_00382498(0x40, 0x64) | 0x5F404000, 1, 0x4F, 0, 42000.0f, 63000.004f, 0.0f, 1);
                        } else if (k == 2 || k == 3) {
                            obj = particle_spawn_sprite_us(&v10, zero_vector_us_l01, fe_func_00382498(2, 3), 0x5FC8C8C8, 1, 0x4F, 0, 52500.0f, 73500.0f, 0.0f, 1);
                        }
                    }
                    if (obj != 0) {
                        obj->texture = particle_type_textures_us[91][m];
                        if (k >= 2) {
                            obj->blend = fe_func_00382468(4) ? 0x48 : 0x44;
                        }
                    }
                    if (!C) {
                        fe_func_0038CDF8(&v10, &whip_link_start_points_us[j3], &D_L01_002843A0_00357F10[j3], rand_range_us(0.0f, 1.0f));
                        obj = particle_spawn_sprite_us(&v10, zero_vector_us_l01, fe_func_00382498(2, 3), 0, (s32)rand_range_signed_us(2.0f, 3.0f), 0x7F, 0x7F, rand_range_us(0.4f, 0.7f) * 210000.0f, 6300.0f, 0.0f, 6);
                        if (obj != 0) {
                            obj->blend = 0x44;
                            obj->texture = *particle_type_textures_us[53];
                        }
                        obj = particle_spawn_sprite_us(&v10, zero_vector_us_l01, fe_func_00382498(2, 3), 0x7C0030, (s32)rand_range_signed_us(2.0f, 3.0f), 0x30, 0x30, rand_range_us(0.4f, 0.7f) * 210000.0f * 1.3f, 12600.0f, 0.0f, 0);
                        if (obj != 0) {
                            obj->blend = 0x44;
                            obj->texture = *particle_type_textures_us[53];
                        }
                    }
                }
                for (ta = 0; ta < 2; ++ta) {
                    fe_func_0038CDF8(&v10, &whip_link_start_points_us[j3], &D_L01_002843A0_00357F10[j3], rand_range_us(0.0f, 1.0f));
                    vec_set_length_us(&v0, &v0, rand_range_us(0.0025f, 0.01f));
                    if ((k == 0 || k == 1)) {
                        if (random_next_us() % 100 == 0) {
                            particle_spawn_spark_us(&v10, &v0, 0, -1.0f, 0.0f);
                        }
                    } else if (k == 2 || k == 3) {
                        if (random_next_us() % 200 == 0) {
                            particle_spawn_cold_splash(&v10, &v0, (fe_func_00382498(0x40, 0x64) << 16) | 0x64004040, rand_range_us(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (s16)(fe_func_00382498(0x78, 0xF0)), 0);
                        }
                    } else if (!C) {
                        if (random_next_us() % 200 == 0) {
                            particle_spawn_cold_splash(&v10, &v0, (fe_func_00382498(0x40, 0x64) << 16) | 0x64004040, rand_range_us(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (s16)(fe_func_00382498(0x78, 0xF0)), 0);
                        }
                    }
                }
            } else {
                if (q->unk_2C >= 0) {
                    rumble_stop(q->unk_2C, 0);
                    q->unk_2C = -1;
                }
                for (tb = 0; tb < 2; tb++) {
                    f32 fa, fb;
                    particle_col = fe_func_00382498(0x40, 0x64) | 0x5F404000;
                    fa = 0.1f;
                    fb = 0.22f;
                    if (!C) {
                        particle_col = 0x3F804020;
                        fa = 0.11f;
                        fb = 0.2f;
                    }
                    if (tb == 0 && !C) {
                        fe_func_0038CDF8(&v10, &whip_link_start_points_us[j3], &D_L01_002843A0_00357F10[j3], rand_range_us(0.0f, 1.0f));
                        obj = particle_spawn_sprite_us(&v10, zero_vector_us_l01, fe_func_00382498(6, 12), particle_col, 1, 0x3F, 0, fa * 210000.0f, fb * 210000.0f, 0.0f, 1);
                        if (obj != 0) {
                            obj->texture = particle_type_textures_us[104][fe_func_00382498(0, 3)];
                        }
                    } else {
                        fe_func_0038CDF8(&v10, &whip_link_start_points_us[j3], &D_L01_002843A0_00357F10[j3], rand_range_us(0.0f, 1.0f));
                        obj = particle_spawn_sprite_us(&v10, zero_vector_us_l01, fe_func_00382498(6, 12), particle_col, 1, 0x3F, 0, fa * 210000.0f, fb * 210000.0f, 0.0f, 1);
                        if (obj != 0) {
                            obj->texture = particle_type_textures_us[91][m];
                        }
                    }
                    if (!C) {
                        fe_func_0038CDF8(&v10, &whip_link_start_points_us[j3], &D_L01_002843A0_00357F10[j3], rand_range_us(0.0f, 1.0f));
                        obj = particle_spawn_sprite_us(&v10, zero_vector_us_l01, 8, 0, (s32)rand_range_signed_us(2.0f, 3.0f), 0x7F, 0x7F, rand_range_us(0.25f, 0.35f) * 210000.0f, 2100.0f, 0.0f, 6);
                        if (obj != 0) {
                            obj->blend = 0x44;
                            obj->texture = particle_type_textures_us[whip_particle_texture_type_us][whip_particle_texture_entry_us];
                        }
                        obj = particle_spawn_sprite_us(&v10, zero_vector_us_l01, 8, 0x7C0030, (s32)rand_range_signed_us(2.0f, 3.0f), 0x30, 0, rand_range_us(0.25f, 0.35f) * 210000.0f * 1.1f, 4200.0f, 0.0f, 0);
                        if (obj != 0) {
                            obj->blend = 0x44;
                            obj->texture = particle_type_textures_us[whip_particle_texture_type_us][whip_particle_texture_entry_us];
                        }
                    }
                    if (tb == 0 && k != 4) {
                        vec_set_length_us(&v0, &v0, rand_range_us(0.0025f, 0.01f));
                        if ((k == 0 || k == 1)) {
                            n = fe_func_00382468(5) + 1;
                            obj = particle_spawn_smoke_us(0.0f, 0.99f, 0.995f, rand_range_us(0.1f, 0.2f) * 210000.0f, &v10, n, &v0, fe_func_00382498(0x46, 0x96) | 0x404000, 2);
                        } else if (k == 2 || k == 3) {
                            n = fe_func_00382468(5) + 1;
                            obj = particle_spawn_smoke_us(0.0f, 0.99f, 0.995f, rand_range_us(0.1f, 0.2f) * 210000.0f, &v10, n, &v0, 0x606060, 2);
                            if (obj != 0) {
                                obj->texture = particle_type_textures_us[91][m];
                            }
                        } else if (!C) {
                            n = fe_func_00382468(5) + 1;
                            obj = particle_spawn_smoke_us(0.0f, 0.99f, 0.995f, rand_range_us(0.1f, 0.2f) * 210000.0f, &v10, n, &v0, 0x606060, 2);
                            if (obj != 0) {
                                obj->texture = particle_type_textures_us[91][m];
                            }
                        }
                        if (obj != 0) {
                            obj->blend = fe_func_00382468(3) ? 0x48 : 0x44;
                        }
                    }
                    vec_set_length_us(&v0, &v0, rand_range_us(0.0025f, 0.01f));
                    if ((k == 0 || k == 1)) {
                        if (random_next_us() % 100 == 0) {
                            particle_spawn_spark_us(&v10, &v0, 0, -1.0f, 0.0f);
                        }
                    } else if (k == 2 || k == 3) {
                        if (random_next_us() % 200 == 0) {
                            particle_spawn_cold_splash(&v10, &v0, (fe_func_00382498(0x40, 0x64) << 16) | 0x64004040, rand_range_us(0.1f, 0.2f) * 210000.0f, 0xFF4646, (s16)(fe_func_00382498(0x78, 0xF0)), 1);
                        }
                    } else if (!C) {
                        if (random_next_us() % 200 == 0) {
                            particle_spawn_cold_splash(&v10, &v0, (fe_func_00382498(0x40, 0x64) << 16) | 0x64004040, rand_range_us(0.1f, 0.2f) * 210000.0f, 0xFF4646, (s16)(fe_func_00382498(0x78, 0xF0)), 1);
                        }
                    }
                }
            }
        }
        draw_callback2_add(whip_rope_draw, a0);
    }
    }
}
/* localdecomp:end func_L01_00357F10 */
