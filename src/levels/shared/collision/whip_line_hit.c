#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/collision/whip_line_hit.h"

/* localdecomp:start func_L01_003589B0 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

typedef struct {
    Vec4 v;
    u8 *o;
    s32 pad14;
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[20];
} WhipDamageRecord;

extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(f32 *, void *, f32);
extern void damage_info_fill(WhipDamageRecord *s, u8 *o, s32 a, f32 f, Vec4 *v);
extern s32 coll_line(s32 a, s32 b, s32 c, u8 *o, WhipDamageRecord *s);
extern u8 hero[];

/* Tests the line between two points of the whip with a damage record that pushes along the
   whip's facing and upwards, ignoring the hero, and returns the result of the line test. */
s32 whip_line_hit(u8 *moby, s32 from, s32 to, s32 damage_flags, s32 a4, s32 a5, s32 line_mask, f32 f12, f32 f13) {
    Vec4 push;
    WhipDamageRecord damage;
    u8 *ratchet;
    u8 *ratchet_moby;
    s32 result;

    if (*(u16 *)(moby + 52) & 0x100) {
        push.q = *(u128_t *)(moby + 192);
    } else {
        push.f[0] = fast_cos(*(f32 *)(moby + 248));
        push.f[1] = fast_sin(*(f32 *)(moby + 248));
        push.f[2] = 0.0f;
    }
    vec_scale(push.f, push.f, f13);
    push.f[2] = 1.0f;
    push.f[3] = 5627.9248046875f;
    damage_info_fill(&damage, moby, damage_flags, f12, &push);
    ratchet = hero;
    damage.b18 = a4;
    damage.b19 = a5;
    damage.h1A = *(u16 *)(moby + 170);
    damage.o = moby;
    /* The hero's collision is removed during the test so the line does not hit him. */
    *(s32 *)(*(u8 **)(ratchet + 9664) + 152) = 0;
    result = coll_line(from, to, line_mask, moby, &damage);
    ratchet_moby = *(u8 **)(ratchet + 9664);
    *(s32 *)(ratchet_moby + 152) = *(s32 *)(*(u8 **)(ratchet_moby + 36) + 16);
    return result;
}
/* localdecomp:end func_L01_003589B0 */

/* localdecomp:start func_L01_00358B00 */
#include "vu0.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x6A];
    f32 f6C;
    u8 pad70[0x80];
} WhipWeaponRowDamage;
typedef struct {
    u8 pad[0x24];
    u8 *p24;
} CollHitMobyView;
typedef struct {
    u8 pad[0x18];
    CollHitMobyView *p18;
} CollHitResultView;

extern u8 arcing_shot_weapon_row[];
extern u8 item_weapon_rows[];
extern WhipWeaponRowDamage weapon_table_l01_00358B00[];
extern Vec4 whip_link_start_points[];
extern Vec4 whip_link_end_points_00358B00[];
typedef struct {
    u8 p0[0x80];
    Vec4 v80;
    u8 p90[0x128];
    s32 f1B8;
    u8 p1BC[0x2408];
    s32 f25C4;
    u8 p25C8[0x25];
    u8 b25ED;
} WhipHeroStateView;
extern WhipHeroStateView hero_00358B00;
__asm__(".extern D_001A4BE0_00358B00, 16");
extern u8 *whip_piece_mobys_00358B00[2];
extern u8 *whip_link_mobys_00358B00[2];
extern s32 whip_piece_mobys;
extern u8 *whip_link_mobys;
__asm__(".extern D_L01_001E1A24, 16");
extern u8 *D_L01_001E1A3C_00358B00[1];
extern u8 *D_L01_001E1A40_00358B00[1];
extern u8 D_L01_001E1A60_00358B00[8];
extern Vec4 coll_hit_point_l01[];
extern CollHitResultView coll_result[];
extern u8 whip_hit_rumble_pattern[];
extern u8 *particle_type_textures[];
extern u8 zero_vector[8];
extern s32 D_L01_001DD658;
extern f32 whip_link_place_threshold;
extern s32 whip_particle_texture_type;
extern s32 whip_particle_texture_entry;
__asm__(".extern D_L01_001DD658, 4");
__asm__(".extern D_L01_001DD650, 4");
__asm__(".extern D_L01_001DD688, 4");
__asm__(".extern D_L01_001DD68C, 4");

extern s32 func_0013D3E0(void);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void vec_scale(f32 *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_point_position(s32, s32, void *);
extern f32 rand_range_signed(f32, f32);
extern void whip_link_place(void *, void *, s32, void *, s32, s32);
extern s32 whip_line_hit(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, f32 f12, f32 f13);
extern void whip_link_hit_sparks(f32 *);
extern void whip_scorch_add(s32, f32 *, Vec4 *, Vec4 *);
extern s32 rumble_start(void *, void *);
extern void rumble_stop(s32, void *);
extern void draw_callback2_add(void *, void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void gravity_up(void *, void *);
extern u8 *particle_spawn_smoke(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern void particle_spawn_spark(void *, void *, s32, f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_004739D8(void *, void *, s32, f32, s32, s16, s32);
extern void whip_rope_draw(u8 *);

/* The Plasma Whip's rope step for a frame: places the nine links, hits along them while the hero
   is attacking (sparks, scorch mark, sound and rumble), spawns particles along the links
   according to weapon level, and queues the rope drawing. */
void whip_rope_hit(u8 *moby) {
    Vec4 v0, v10, v20, v30, v40;
    s32 i = 1, t, ta, tb, col, n;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 level = weapon_table_l01_00358B00[arcing_shot_weapon_row[0]].b1;
    u8 *particle;
    s32 particle_col;
    u8 **p;
    s32 nin = 19;
    s32 one = 1;
    s32 lim = -1;
    s32 zero = 0;
    s32 below_top_level;
    Vec4 *hit_point;
    f32 *spark_position;
    f32 *e2;
    CollHitResultView *hit_info;
    Vec4 *scorch_position;

    for (; i < 10; i++) {
        s32 skip = 0;
        if (D_L01_001DD658 != 0 && hero_00358B00.f25C4 == nin) {
            skip = zero; if (i <= lim) skip = one;
        }
        if (*(f32 *)(pvars + 0x14) >= whip_link_place_threshold && skip == 0) {
            v0.q = whip_link_end_points_00358B00[i].q;
            whip_link_place(whip_link_mobys_00358B00[i - 2], whip_link_mobys_00358B00[i - 1], 0, &v0, i, whip_piece_mobys);
        } else {
            moby_attach_to_joint(whip_link_mobys_00358B00[i - 2], whip_link_mobys_00358B00[i - 1], 0, 0);
        }
    }
    {
    s32 j2, j3;
    if ((hero_00358B00.f25C4 == 19 && hero_00358B00.f1B8 >= 6) ||
        (hero_00358B00.f25C4 == 20 && hero_00358B00.f1B8 >= 18) ||
        *(s32 *)(pvars + 0x20) != 0) {
        hit_point = coll_hit_point_l01;
        hit_info = (CollHitResultView *)((u8 *)hit_point - 0x20);
        scorch_position = (Vec4 *)D_L01_001E1A60_00358B00;
        for (j2 = 1; j2 < 10; j2++) {
            col = 0x10000;
            if ((level == 0 || level == 1)) {
                col = 0x110000;
            } else if (level == 2 || level == 3) {
                col = 0x210000;
            } else if (level >= 4) {
                col = 0x210000;
            }
            moby_point_position((s32)whip_piece_mobys_00358B00[j2 - 1], 0, &v0);
            moby_point_position((s32)whip_piece_mobys_00358B00[j2], 1, &v10);
            if (whip_link_mobys != 0 && (whip_link_mobys[0x34] ^ 1) & 1) {
                if (j2 == 8) {
                    moby_point_position((s32)D_L01_001E1A3C_00358B00[0], 0, &v20);
                    moby_point_position((s32)D_L01_001E1A40_00358B00[0], 1, &v30);
                    vec_sub_ab(&v40, &v30, &v20);
                    vec_scale(v40.f, &v40, 1.5f);
                    vec_add_ab(&v30, &v40, &v20);
                    whip_line_hit(moby, (s32)&v20, (s32)&v30, col, 1, 3, 0, (weapon_table_l01_00358B00 + item_weapon_rows[0x7F])->f6C, 0.75f);
                }
                if (whip_line_hit(moby, (s32)&v0, (s32)&v10, col, 1, 3, 0, (weapon_table_l01_00358B00 + item_weapon_rows[0x7F])->f6C, 0.75f)) {
                    scorch_position->q = hit_point[0].q;
                    v20.q = hit_point[2].q;
                    spark_position = v30.f;
                    for (n = 0; n < 10; n++) {
                        vec3_lerp(v30.f, ((Vec4 *)((u8 *)whip_link_mobys_00358B00 + 0x3c)), (Vec4 *)((u8 *)coll_result + 0x20), rand_range(0.0f, 1.0f));
                        whip_link_hit_sparks(v30.f);
                    }
                    vec3_lerp(spark_position, scorch_position, hit_point, rand_range(0.0f, 1.0f));
                    if (!(hit_info->p18 != 0 && hit_info->p18->p24 != 0 && hit_info->p18->p24[0x46] == 5)) {
                        whip_scorch_add((s32)moby, spark_position, &v20, (Vec4 *)zero_vector);
                    }
                    moby_play_sound(6, 0, moby);
                    if (*(s32 *)(pvars + 0x20) == 0) {
                        *(s32 *)(pvars + 0x2C) = rumble_start(whip_hit_rumble_pattern, 0);
                    }
                }
            }
        }
    }
    if (hero_00358B00.b25ED == 0 && whip_link_mobys != 0 && (whip_link_mobys[0x34] ^ 1) & 1) {
        s32 sprite_variant;
        sprite_variant = 0;
        gravity_up(&hero_00358B00.v80, &v0);
        if ((level == 0 || level == 1)) {
            below_top_level = level < 4;
        } else if (level == 2 || level == 3) {
            below_top_level = level < 4;
            sprite_variant = 1;
        } else {
            sprite_variant = (level < 4) ^ 1;
            below_top_level = level < 4;
        }
        for (j3 = 2; j3 < 10; j3++) {
            if (hero_00358B00.f25C4 == 19 || hero_00358B00.f25C4 == 20 || *(s32 *)(pvars + 0x20) != 0) {
                for (t = 0; t < 8; t++) {
                    s32 six = 6;
                    particle = 0;
                    if (below_top_level) {
                        vec3_lerp(&v10, &whip_link_start_points[j3], &whip_link_end_points_00358B00[j3], rand_range(0.0f, 1.0f));
                        if ((level == 0 || level == 1)) {
                            particle = particle_spawn_sprite(&v10, zero_vector, (rand_int(2, 3) * 5 + 2) / six, rand_int(0x40, 0x64) | 0x5F404000, 1, 0x4F, 0, 42000.0f, 63000.004f, 0.0f, 1);
                        } else if (level == 2 || level == 3) {
                            particle = particle_spawn_sprite(&v10, zero_vector, (rand_int(2, 3) * 5 + 2) / six, 0x5FC8C8C8, 1, 0x4F, 0, 52500.0f, 73500.0f, 0.0f, 1);
                        }
                    }
                    if (particle != 0) {
                        particle[2] = particle_type_textures[91][sprite_variant];
                        if (level >= 2) {
                            particle[3] = rand_below(4) ? 0x48 : 0x44;
                        }
                    }
                    if (!below_top_level) {
                        vec3_lerp(&v10, &whip_link_start_points[j3], &whip_link_end_points_00358B00[j3], rand_range(0.0f, 1.0f));
                        particle = particle_spawn_sprite(&v10, zero_vector, (rand_int(2, 3) * 5 + 2) / 6, 0, (s32)rand_range_signed(2.0f, 3.0f), 0x7F, 0x7F, rand_range(0.4f, 0.7f) * 210000.0f, 6300.0f, 0.0f, 6);
                        if (particle != 0) {
                            particle[3] = 0x44;
                            particle[2] = *particle_type_textures[53];
                        }
                        particle = particle_spawn_sprite(&v10, zero_vector, (rand_int(2, 3) * 5 + 2) / 6, 0x7C0030, (s32)rand_range_signed(2.0f, 3.0f), 0x30, 0x30, rand_range(0.4f, 0.7f) * 210000.0f * 1.3f, 12600.0f, 0.0f, 0);
                        if (particle != 0) {
                            particle[3] = 0x44;
                            particle[2] = *particle_type_textures[53];
                        }
                    }
                }
                for (ta = 0; ta < 2; ++ta) {
                    vec3_lerp(&v10, &whip_link_start_points[j3], &whip_link_end_points_00358B00[j3], rand_range(0.0f, 1.0f));
                    vec_set_length(&v0, &v0, rand_range(0.0025f, 0.01f));
                    if ((level == 0 || level == 1)) {
                        if (func_0013D3E0() % 100 == 0) {
                            particle_spawn_spark(&v10, &v0, 0, -1.0f, 0.0f);
                        }
                    } else if (level == 2 || level == 3) {
                        if (func_0013D3E0() % 200 == 0) {
                            func_L01_004739D8(&v10, &v0, (rand_int(0x40, 0x64) << 16) | 0x64004040, rand_range(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (s16)((rand_int(0x78, 0xF0) * 5 + 2) / 6), 0);
                        }
                    } else if (!below_top_level) {
                        if (func_0013D3E0() % 200 == 0) {
                            func_L01_004739D8(&v10, &v0, (rand_int(0x40, 0x64) << 16) | 0x64004040, rand_range(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (s16)((rand_int(0x78, 0xF0) * 5 + 2) / 6), 0);
                        }
                    }
                }
            } else {
                if (*(s32 *)(pvars + 0x2C) >= 0) {
                    rumble_stop(*(s32 *)(pvars + 0x2C), 0);
                    *(s32 *)(pvars + 0x2C) = -1;
                }
                for (tb = 0; tb < 2; tb++) {
                    f32 fa, fb;
                    particle_col = rand_int(0x40, 0x64) | 0x5F404000;
                    fa = 0.1f;
                    fb = 0.22f;
                    if (!below_top_level) {
                        particle_col = 0x3F804020;
                        fa = 0.11f;
                        fb = 0.2f;
                    }
                    if (tb == 0 && !below_top_level) {
                        vec3_lerp(&v10, &whip_link_start_points[j3], &whip_link_end_points_00358B00[j3], rand_range(0.0f, 1.0f));
                        particle = particle_spawn_sprite(&v10, zero_vector, (rand_int(6, 12) * 5 + 2) / 6, particle_col, 1, 0x3F, 0, fa * 210000.0f, fb * 210000.0f, 0.0f, 1);
                        if (particle != 0) {
                            particle[2] = particle_type_textures[104][rand_int(0, 3)];
                        }
                    } else {
                        vec3_lerp(&v10, &whip_link_start_points[j3], &whip_link_end_points_00358B00[j3], rand_range(0.0f, 1.0f));
                        particle = particle_spawn_sprite(&v10, zero_vector, (rand_int(6, 12) * 5 + 2) / 6, particle_col, 1, 0x3F, 0, fa * 210000.0f, fb * 210000.0f, 0.0f, 1);
                        if (particle != 0) {
                            particle[2] = particle_type_textures[91][sprite_variant];
                        }
                    }
                    if (!below_top_level) {
                        vec3_lerp(&v10, &whip_link_start_points[j3], &whip_link_end_points_00358B00[j3], rand_range(0.0f, 1.0f));
                        particle = particle_spawn_sprite(&v10, zero_vector, 7, 0, (s32)rand_range_signed(2.0f, 3.0f), 0x7F, 0x7F, rand_range(0.25f, 0.35f) * 210000.0f, 2100.0f, 0.0f, 6);
                        if (particle != 0) {
                            particle[3] = 0x44;
                            particle[2] = particle_type_textures[whip_particle_texture_type][whip_particle_texture_entry];
                        }
                        particle = particle_spawn_sprite(&v10, zero_vector, 7, 0x7C0030, (s32)rand_range_signed(2.0f, 3.0f), 0x30, 0, rand_range(0.25f, 0.35f) * 210000.0f * 1.1f, 4200.0f, 0.0f, 0);
                        if (particle != 0) {
                            particle[3] = 0x44;
                            particle[2] = particle_type_textures[whip_particle_texture_type][whip_particle_texture_entry];
                        }
                    }
                    if (tb == 0 && level != 4) {
                        vec_set_length(&v0, &v0, rand_range(0.0025f, 0.01f));
                        if ((level == 0 || level == 1)) {
                            n = rand_below(5) + 1;
                            particle = particle_spawn_smoke(0.0f, 0.99f, 0.995f, rand_range(0.1f, 0.2f) * 210000.0f, &v10, n, &v0, rand_int(0x46, 0x96) | 0x404000, 2);
                        } else if (level == 2 || level == 3) {
                            n = rand_below(5) + 1;
                            particle = particle_spawn_smoke(0.0f, 0.99f, 0.995f, rand_range(0.1f, 0.2f) * 210000.0f, &v10, n, &v0, 0x606060, 2);
                            if (particle != 0) {
                                particle[2] = particle_type_textures[91][sprite_variant];
                            }
                        } else if (!below_top_level) {
                            n = rand_below(5) + 1;
                            particle = particle_spawn_smoke(0.0f, 0.99f, 0.995f, rand_range(0.1f, 0.2f) * 210000.0f, &v10, n, &v0, 0x606060, 2);
                            if (particle != 0) {
                                particle[2] = particle_type_textures[91][sprite_variant];
                            }
                        }
                        if (particle != 0) {
                            particle[3] = rand_below(3) ? 0x48 : 0x44;
                        }
                    }
                    vec_set_length(&v0, &v0, rand_range(0.0025f, 0.01f));
                    if ((level == 0 || level == 1)) {
                        if (func_0013D3E0() % 100 == 0) {
                            particle_spawn_spark(&v10, &v0, 0, -1.0f, 0.0f);
                        }
                    } else if (level == 2 || level == 3) {
                        if (func_0013D3E0() % 200 == 0) {
                            func_L01_004739D8(&v10, &v0, (rand_int(0x40, 0x64) << 16) | 0x64004040, rand_range(0.1f, 0.2f) * 210000.0f, 0xFF4646, (s16)((rand_int(0x78, 0xF0) * 5 + 2) / 6), 1);
                        }
                    } else if (!below_top_level) {
                        if (func_0013D3E0() % 200 == 0) {
                            func_L01_004739D8(&v10, &v0, (rand_int(0x40, 0x64) << 16) | 0x64004040, rand_range(0.1f, 0.2f) * 210000.0f, 0xFF4646, (s16)((rand_int(0x78, 0xF0) * 5 + 2) / 6), 1);
                        }
                    }
                }
            }
        }
        draw_callback2_add(whip_rope_draw, moby);
    }
    }
}
/* localdecomp:end func_L01_00358B00 */

LINKER_REMNANT("asm/levels", func_L01_00359E08);

/* localdecomp:start func_L01_00359E10 */
extern u8 arcing_shot_weapon_row[];
typedef struct { u8 b0, b1; u8 pad[0xEE]; } WeaponRowLevelView;
extern WeaponRowLevelView weapon_table_l01[];
extern s32 whip_piece_mobys;
extern s32 *whip_piece_mobys_00359E10[2];
typedef struct { f32 x, y, z, w; } WhipStrandPoint;
typedef union { u8 b[0x2600]; s32 i[0x980]; } WhipDrawHeroView;
extern WhipDrawHeroView hero_00359E10;
extern WhipStrandPoint whip_strand_points[];
extern u8 whip_link_end_points[];
extern f32 rand_range(f32, f32);
extern void moby_point_position(s32, s32, void *);
extern void whip_scorch_draw(u8 *);
extern void func_L01_0035A6B0(u8 *, void *, void *);
extern void whip_strand_draw(u8 *, s32, s32, s32, s32, s32, f32, f32);

/* Draw callback of the whip: draws the scorch marks, scrolls the rope texture, draws a quad for
   each link and a glowing strand through the link ends, plus a jittered second strand from level
   3. */
void whip_rope_draw(u8 *moby) {
    f32 start[4] __attribute__((aligned(16)));
    f32 end[4] __attribute__((aligned(16)));
    u8 *pvars;
    s32 level;
    s32 i, j, k;
    s32 core_color;
    s32 glow_color;
    s32 arc_color;
    f32 half_width, glow_scale;
    f32 jitter, lo;
    f32 scroll;
    s32 **links;

    whip_scorch_draw(moby);
    pvars = *(u8 **)(moby + 104);
    scroll = *(f32 *)(pvars + 16) + 0.1f;
    level = ((WeaponRowLevelView *)(arcing_shot_weapon_row[0] * sizeof(WeaponRowLevelView) + (s32)weapon_table_l01))->b1;
    *(f32 *)(pvars + 16) = scroll;
    if (scroll >= 4.0f) {
        *(f32 *)(pvars + 16) = scroll - 4.0f;
    }
    links = (s32 **)whip_piece_mobys_00359E10;
    for (i = 1; i < 10; i++) {
        moby_point_position((s32)links[i - 1], 0, start);
        moby_point_position((s32)links[i], 1, end);
        func_L01_0035A6B0(moby, start, end);
    }
    for (j = 0; j < 10; j++) {
        ((u128_t *)whip_strand_points)[j] = ((u128_t *)whip_link_end_points)[j];
    }
    half_width = rand_range(0.03f, 0.05f);
    glow_scale = rand_range(3.0f, 5.0f);
    if ((u32)(hero_00359E10.i[0x25C4 / 4] - 0x13) < 2 || *(s32 *)(pvars + 32) != 0) {
        half_width = rand_range(0.01f, 0.03f);
        glow_scale = rand_range(3.0f, 5.0f);
    }
    moby_point_position(whip_piece_mobys, 0, (void *)whip_strand_points);
    core_color = 0;
    glow_color = 0;
    if (level < 2) {
        core_color = 0x7F7F7F;
        glow_color = 0x2020FF;
    } else if ((u32)(level - 2) < 2) {
        core_color = 0x7F7F7F;
        glow_color = 0xFF8040;
    } else if (level >= 4) {
        core_color = 0xFF0000;
        glow_color = 0xFF1010;
    }
    whip_strand_draw((u8 *)whip_strand_points, 9, 0x4F, core_color, glow_color, 0, half_width, glow_scale);
    if (level >= 3) {
        arc_color = 0x2020FF;
        if (level >= 4) {
            arc_color = 0xFF2020;
        }
        jitter = 0.12f;
        if ((u32)(hero_00359E10.i[0x25C4 / 4] - 0x13) < 2 || *(s32 *)(pvars + 32) != 0) {
            jitter = 0.15f;
        }
        lo = -jitter;
        for (k = 0; k < 10; k++) {
            whip_strand_points[k].x += rand_range(lo, jitter);
            whip_strand_points[k].y += rand_range(lo, jitter);
            whip_strand_points[k].z += rand_range(lo, jitter);
        }
        whip_strand_draw((u8 *)whip_strand_points, 9, 0x4F, 0x7F7F7F, arc_color, 0, 0.032f, 1.2f);
    }
}
/* localdecomp:end func_L01_00359E10 */

/* localdecomp:start func_L01_0035A190 */
/* Fills a quad packet with a unit square in the y-z plane, its corner texture coordinates from 0
   to 1, no wrap and the default filter. */
void fx_l01_quad_init_unit(u8 *quad)
{
    *(unsigned long *)(quad + 128) = 0xFF9000000260;
    *(unsigned long *)(quad + 112) = 0;
    *(f32 *)(quad + 80) = 0.0f;
    *(f32 *)(quad + 84) = 0.0f;
    *(f32 *)(quad + 88) = 1.0f;
    *(f32 *)(quad + 92) = 0.0f;
    *(f32 *)(quad + 96) = 0.0f;
    *(f32 *)(quad + 100) = 1.0f;
    *(f32 *)(quad + 104) = 1.0f;
    *(f32 *)(quad + 108) = 1.0f;
    *(f32 *)(quad + 8) = -1.0f;
    *(f32 *)(quad + 24) = 1.0f;
    *(f32 *)(quad + 40) = -1.0f;
    *(f32 *)(quad + 56) = 1.0f;
    *(f32 *)(quad + 4) = -1.0f;
    *(f32 *)(quad + 36) = 1.0f;
    *(f32 *)(quad + 52) = 1.0f;
    *(f32 *)(quad + 0) = 0.0f;
    *(f32 *)(quad + 16) = 0.0f;
    *(f32 *)(quad + 32) = 0.0f;
    *(f32 *)(quad + 48) = 0.0f;
    *(f32 *)(quad + 12) = 1.0f;
    *(f32 *)(quad + 28) = 1.0f;
    *(f32 *)(quad + 20) = -1.0f;
    *(f32 *)(quad + 44) = 1.0f;
    *(f32 *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_0035A190 */

/* localdecomp:start func_L01_0035A218 */
#include "vu0.h"
typedef struct {
    Vec4 v[4];
    s32 col[4];
    f32 uv[4][2];
    long f70, f78, f80, f88;
} WhipStrandQuad;

extern u8 camera_position_0035A218[];
extern s32 whip_strand_texture;
extern s32 whip_strand_core_texture;
__asm__(".extern D_L01_001DD690, 4");
__asm__(".extern D_L01_001DD694, 4");
extern long fx_tex0(s32);
extern void fx_l01_quad_init_unit_0035A218(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw();

/* Draws a strand through a list of points as camera-facing quads: a narrow textured core and a
   glow glow_scale times as wide with a scrolling texture, both fading out over the last segment. */
void whip_strand_draw(u8 *points, s32 point_count, s32 alpha_fix, s32 core_color, s32 glow_color, s32 a5, f32 half_width, f32 glow_scale) {
    Vec4 along, to_camera, side, v3;
    WhipStrandQuad core;
    WhipStrandQuad glow;
    Vec4 core_edge, glow_edge;
    s32 i;
    f32 u0, u1;

    core.f78 = fx_tex0(whip_strand_texture);
    core.f80 = 0xFF9000000260;
    core.f88 = ((long)alpha_fix << 32) | 0x68;
    core.col[3] = core_color;
    core.col[2] = core_color;
    core.col[1] = core_color;
    core.col[0] = core_color;
    core.f70 = 0;
    fx_l01_quad_init_unit_0035A218(&core);
    core.uv[0][0] = 0.0f;
    core.uv[0][1] = 0.0f;
    core.uv[1][0] = 0.0f;
    core.uv[1][1] = 1.0f;
    core.uv[2][0] = 1.0f;
    core.uv[2][1] = 0.0f;
    core.uv[3][0] = 1.0f;
    core.uv[3][1] = 1.0f;
    glow.f78 = fx_tex0(whip_strand_texture);
    glow.f80 = 0xFF9000000260;
    glow.col[3] = glow_color;
    glow.col[2] = glow_color;
    glow.col[1] = glow_color;
    glow.col[0] = glow_color;
    glow.f70 = 0;
    glow.f88 = ((long)(alpha_fix / 3) << 32) | 0x68;
    fx_l01_quad_init_unit_0035A218(&glow);
    core_edge.q = 0;
    glow_edge.q = 0;
    glow.uv[0][0] = 0.0f;
    glow.uv[0][1] = 0.0f;
    glow.uv[1][0] = 0.0f;
    glow.uv[1][1] = 1.0f;
    glow.uv[2][0] = 0.33f;
    glow.uv[2][1] = 0.0f;
    glow.uv[3][0] = 0.33f;
    glow.uv[3][1] = 1.0f;
    core_edge.f[3] = 1.0f;
    glow_edge.f[3] = 1.0f;
    core_edge.f[2] = half_width;
    glow_edge.f[2] = half_width * glow_scale;
    vec_sub_ba(&along, points + 16, points);
    vec_set_length(&along, &along, 1.0f);
    vec_sub_ba(&to_camera, camera_position_0035A218, points);
    vec3_cross(&side, &to_camera, &along);
    vec_set_length(&side, &side, 1.0f);
    vec3_cross(&to_camera, &along, &side);
    core.v[0].q = core_edge.q;
    v3.q = *(u128_t *)points;
    vec_scale(core.v[1].f, &core.v[0], -1.0f);
    vec4_transform(&core.v[0], &core.v[0], &along);
    vec4_transform(&core.v[1], &core.v[1], &along);
    glow.v[0].q = glow_edge.q;
    vec_scale(glow.v[1].f, &glow.v[0], -1.0f);
    vec4_transform(&glow.v[0], &glow.v[0], &along);
    vec4_transform(&glow.v[1], &glow.v[1], &along);
    for (i = 1; i < point_count; i++) {
        core.v[2].q = core_edge.q;
        vec_scale(core.v[3].f, &core.v[2], -1.0f);
        glow.v[2].q = glow_edge.q;
        vec_scale(glow.v[3].f, &glow.v[2], -1.0f);
        vec_sub_ab(&along, points + i * 16 + 16, points + i * 16);
        vec_set_length(&along, &along, 1.0f);
        vec_sub_ab(&to_camera, camera_position_0035A218, points + i * 16);
        vec3_cross(&side, &to_camera, &along);
        vec_set_length(&side, &side, 1.0f);
        vec3_cross(&to_camera, &along, &side);
        v3.q = *(u128_t *)(points + i * 16);
        vec4_transform(&core.v[2], &core.v[2], &along);
        vec4_transform(&core.v[3], &core.v[3], &along);
        vec4_transform(&glow.v[2], &glow.v[2], &along);
        vec4_transform(&glow.v[3], &glow.v[3], &along);
        if (i == point_count - 1) {
            core.col[2] = 0;
            core.col[3] = 0;
            glow.col[2] = 0;
            glow.col[3] = 0;
        }
        core.f78 = fx_tex0(whip_strand_core_texture);
        core.f88 = ((long)alpha_fix << 32) | 0x68;
        core.f78 = fx_tex0(0x2B);
        fx_quad_draw(&core, 0, 0);
        fx_quad_draw(&glow, 0, 0);
        u0 = i * 0.33f;
        u1 = u0 + 0.33f;
        if (u0 >= 1.0f) {
            u0 -= 1.0f;
            u1 -= 1.0f;
        }
        glow.uv[0][0] = u0;
        glow.uv[2][0] = u1;
        glow.uv[1][0] = u0;
        glow.uv[3][0] = u1;
        core.v[0].q = core.v[2].q;
        core.v[1].q = core.v[3].q;
        glow.v[0].q = glow.v[2].q;
        glow.v[1].q = glow.v[3].q;
    }
}
/* localdecomp:end func_L01_0035A218 */

/* localdecomp:start func_L01_0035A6B0 */
typedef struct { f32 u, v; } WhipQuadUv;
typedef struct { vu0_v4 p[4]; s32 c[4]; WhipQuadUv uv[4]; u8 p70[0x20]; } WhipRopeQuad;
typedef struct { u8 p0[0x10]; f32 f10; } WhipRopeScrollVars;
extern u8 arcing_shot_weapon_row[];
extern WeaponRowLevelView weapon_table_l01[];
extern WhipDrawHeroView hero_00359E10;
extern u8 camera_position_0035A6B0[];
extern s32 whip_rope_quad_color;
extern s32 whip_rope_inner_quad_color;
extern f32 whip_rope_start_half_width;
extern f32 whip_rope_end_half_width;
extern s32 whip_rope_quad_texture;
__asm__(".extern D_L01_001DD698, 4");
__asm__(".extern D_L01_001DD69C, 4");
__asm__(".extern D_L01_001DD6A0, 4");
__asm__(".extern D_L01_001DD6A4, 4");
__asm__(".extern D_L01_001DD6A8, 4");
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_draw();

/* Draws one link of the whip rope from start to end as two camera-facing quads, a wide one and a
   half-width one over it, with colors and width by weapon level and attack state. */
void func_L01_0035A6B0(u8 *moby, void *start_point, void *end_point) {
    extern void fx_quad_setup(void *, s32, s32, s32);
    vu0_v4 ca;
    vu0_v4 cb;
    vu0_v4 *start;
    vu0_v4 *end;
    WhipRopeQuad quad;
    vu0_v4 start_side;
    vu0_v4 end_side;
    vu0_v4 direction;
    vu0_v4 t;
    vu0_v4 u;
    WhipRopeScrollVars *pvars;
    WeaponRowLevelView *weapon_row;
    s32 level;
    s32 small;
    s16 flag;
    s32 i;
    f32 half_width;

    weapon_row = &weapon_table_l01[arcing_shot_weapon_row[0]];
    ca = *(vu0_v4 *)start_point;
    start = &ca;
    cb = *(vu0_v4 *)end_point;
    end = &cb;
    pvars = *(WhipRopeScrollVars **)(moby + 0x68);
    level = weapon_row->b1;
    if ((u32)(hero_00359E10.i[0x25C4 / 4] - 0x13) >= 2) {
        if (!(small = (level < 4))) {
            half_width = 0.06f;
            goto wdone;
        }
    } else {
        if (!(small = (level < 4))) {
            half_width = 0.09f;
            goto wdone;
        }
    }
    half_width = 0.12f;
wdone:
    whip_rope_end_half_width = whip_rope_start_half_width = half_width;
    if (level == 0 || level == 1) {
        whip_rope_quad_color = 0x5F204080;
        whip_rope_inner_quad_color = 0x5F202080;
    } else if (level == 2 || level == 3) {
        whip_rope_inner_quad_color = whip_rope_quad_color = 0x5F804020;
    } else if (!small) {
        whip_rope_inner_quad_color = whip_rope_quad_color = 0x7F000000;
    }
    flag = small;
    fx_quad_setup(&quad, whip_rope_quad_texture, small, 0x80);
    quad.c[3] = whip_rope_quad_color;
    quad.c[2] = whip_rope_quad_color;
    quad.c[1] = whip_rope_quad_color;
    quad.c[0] = whip_rope_quad_color;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= pvars->f10;
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    vec_sub_ba(&direction, start, end);
    vec_set_length(&direction, &direction, 1.0f);
    vec_sub_ba(&start_side, start, camera_position_0035A6B0);
    vec_sub_ba(&end_side, end, camera_position_0035A6B0);
    vec3_cross(&start_side, &start_side, &direction);
    vec_set_length(&start_side, &start_side, whip_rope_start_half_width);
    vec3_cross(&end_side, &end_side, &direction);
    vec_set_length(&end_side, &end_side, whip_rope_end_half_width);
    vec_sub_ba(&u, start, &start_side);
    t = u;
    quad.p[0] = t;
    vec_add_ba(&u, start, &start_side);
    t = u;
    quad.p[1] = t;
    vec_sub_ba(&u, end, &end_side);
    t = u;
    quad.p[2] = t;
    vec_add_ba(&u, end, &end_side);
    t = u;
    quad.p[3] = t;
    fx_quad_draw(&quad, 0, 0);

    fx_quad_setup(&quad, 0xE, flag, 0x80);
    quad.c[3] = whip_rope_inner_quad_color;
    quad.c[2] = whip_rope_inner_quad_color;
    quad.c[1] = whip_rope_inner_quad_color;
    quad.c[0] = whip_rope_inner_quad_color;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= pvars->f10;
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    vec_sub_ba(&direction, start, end);
    vec_set_length(&direction, &direction, 1.0f);
    vec_sub_ba(&start_side, start, camera_position_0035A6B0);
    vec_sub_ba(&end_side, end, camera_position_0035A6B0);
    vec3_cross(&start_side, &start_side, &direction);
    vec_set_length(&start_side, &start_side, whip_rope_start_half_width * 0.5f);
    vec3_cross(&end_side, &end_side, &direction);
    vec_set_length(&end_side, &end_side, whip_rope_end_half_width * 0.5f);
    vec_sub_ba(&u, start, &start_side);
    t = u;
    quad.p[0] = t;
    vec_add_ba(&u, start, &start_side);
    t = u;
    quad.p[1] = t;
    vec_sub_ba(&u, end, &end_side);
    t = u;
    quad.p[2] = t;
    vec_add_ba(&u, end, &end_side);
    t = u;
    quad.p[3] = t;
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L01_0035A6B0 */

/* localdecomp:start func_L01_0035AB50 */
/* Ported from rac2-decomp rac2-decomp/src/levels/shared/L00_003EA0E0.c:145-165. */

/* Fills a quad packet with a unit square in the y-z plane (no texture coordinates), no wrap and
   the default filter. */
void fx_l01_quad_init_plain(char *quad)
{
    *(long *)(quad + 112) = 0;
    *(float *)(quad + 8) = -1.0f;
    *(float *)(quad + 24) = 1.0f;
    *(float *)(quad + 40) = -1.0f;
    *(float *)(quad + 56) = 1.0f;
    *(float *)(quad + 4) = -1.0f;
    *(float *)(quad + 36) = 1.0f;
    *(float *)(quad + 52) = 1.0f;
    *(int *)(quad + 0) = 0;
    *(int *)(quad + 16) = 0;
    *(int *)(quad + 32) = 0;
    *(int *)(quad + 48) = 0;
    *(float *)(quad + 12) = 1.0f;
    *(float *)(quad + 28) = 1.0f;
    *(float *)(quad + 44) = 1.0f;
    *(long *)(quad + 128) = 0x0000FF9000000260L;
    *(float *)(quad + 20) = -1.0f;
    *(float *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_0035AB50 */

/* localdecomp:start func_L01_0035ABB8 */
/* Fills a quad packet with a square standing on its local origin, from z 0 to 2 and y -1 to 1,
   with no wrap and the default filter. */
void fx_l01_quad_init_upright(char *quad)
{
    *(long *)(quad + 112) = 0L;
    *(int *)(quad + 8) = 0;
    *(float *)(quad + 24) = 2.0f;
    *(int *)(quad + 40) = 0;
    *(float *)(quad + 4) = -1.0f;
    *(float *)(quad + 36) = 1.0f;
    *(float *)(quad + 52) = 1.0f;
    *(int *)(quad + 0) = 0;
    *(int *)(quad + 16) = 0;
    *(int *)(quad + 32) = 0;
    *(int *)(quad + 48) = 0;
    *(float *)(quad + 12) = 1.0f;
    *(float *)(quad + 28) = 1.0f;
    *(float *)(quad + 44) = 1.0f;
    *(long *)(quad + 128) = 0x0000FF9000000260L;
    *(float *)(quad + 56) = 2.0f;
    *(float *)(quad + 20) = -1.0f;
    *(float *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_0035ABB8 */

/* localdecomp:start func_L01_0035AC28 */
typedef struct {
    f32 f[36];
} ScorchQuadWords;

typedef struct {
    Vec4 a;
    Vec4 b;
    Vec4 pos[2];
    u8 pad40[0x20];
    ScorchQuadWords pk[8];
    s32 r[4];
    f32 vel[4];
    f32 off[4];
    s32 x510, x514, x518, x51C;
    u8 pad520[0x10];
} WhipScorchRecord;

extern WhipScorchRecord whip_scorch_marks_0035AC28[];
extern void fx_l01_quad_init_upright_0035AC28(char *packet);
extern f32 rand_range(f32, f32);
extern s32 func_0013D3E0(void);

/* Leaves a scorch mark at position in the first free of 25 slots: two randomly sized upright
   flames around the point, with their scroll speeds, plus the vectors for the mark under them. */
void whip_scorch_add(s32 unused, f32 *pos, Vec4 *normal, Vec4 *b) {
    int slot, flame;
    WhipScorchRecord *mark;
    WhipScorchRecord *marks = whip_scorch_marks_0035AC28;
    f32 f, g;
    char *p;

    for (slot = 0; slot < 25; slot++) {
        mark = &marks[slot];
        if (mark->x514 != 0)
            continue;
        for (flame = 0; flame < 2; flame++) {
            p = (char *)mark + flame * 0x90;
            fx_l01_quad_init_upright_0035AC28((char *)mark + (flame * 0x90 + 0x2A0));
            fx_l01_quad_init_upright_0035AC28((char *)mark + (flame * 0x90 + 0x60));
            f = rand_range(0.3f, 0.5f);
            ((f32 *)(p + 0x60))[1] *= f;
            ((f32 *)(p + 0x60))[5] *= f;
            ((f32 *)(p + 0x60))[9] *= f;
            ((f32 *)(p + 0x60))[13] *= f;
            g = rand_range(0.2f, 1.3f);
            ((f32 *)(p + 0x60))[6] *= g;
            ((f32 *)(p + 0x60))[14] *= g;
            ((f32 *)(p + 0x60))[5] *= 0.4f;
            ((f32 *)(p + 0x60))[13] *= 0.4f;
            mark->pos[flame].f[0] = pos[0] + rand_range(-0.1f, 0.1f);
            mark->pos[flame].f[1] = pos[1] + rand_range(-0.1f, 0.1f);
            mark->pos[flame].f[2] = pos[2];
            mark->pos[flame].f[3] = 1.0f;
            mark->vel[flame] = rand_range(-0.03f, -0.01f);
            mark->off[flame] = rand_range(-7.99f, 0.0f);
            mark->r[flame] = func_0013D3E0() % 2;
        }
        mark->x510 = 0;
        mark->x514 = 1;
        mark->x518 = 0;
        mark->x51C = 0;
        mark->b.q = b->q;
        mark->a.q = normal->q;
        return;
    }
}
/* localdecomp:end func_L01_0035AC28 */

/* localdecomp:start func_L01_0035AEB8 */
extern u8 whip_scorch_marks[];
extern void vec_copy_unless_flag(void *, void *);
extern void game_spring(f32 *, f32, f32 *, f32, f32, f32);
extern s32 timer_tick(s32 *);

/* Updates the 25 scorch marks: scrolls the flames' textures, grows each mark's strength to 0.5,
   holds it for 50 frames, then fades it to 0 and frees the slot. */
void whip_scorch_update(void)
{
    int slot, flame;
    char *mark;
    float *scroll, *scroll_speed, value, cur;

    char *base = (char *)whip_scorch_marks;

    for (slot = 0; slot < 25; slot++) {
        mark = (char *)(slot * 0x530 + (int)base);
        if (*(int *)(mark + 0x514) != 1)
            continue;
        scroll_speed = (float *)(mark + 0x4f0);
        scroll = (float *)(mark + 0x500);
        for (flame = 0; flame < 2; flame++) {
            vec_copy_unless_flag(mark + 0x20 + flame * 16, mark + 0x20 + flame * 16);
            cur = scroll[flame];
            value = cur + scroll_speed[flame];
            scroll[flame] = value;
            if (value <= -8.0f)
                scroll[flame] = value + 8.0f;
        }
        if (*(int *)(mark + 0x518) == 0) {
            game_spring((float *)(mark + 0x510), 0.5f, (float *)(mark + 0x51c), 0.0024f, 0.00024000001f, 0.024f);
            cur = *(float *)(mark + 0x510);
            if (cur == 0.5f) {
                *(int *)(mark + 0x518) = 2;
                *(int *)(mark + 0x520) = 50;
            }
        } else if (*(int *)(mark + 0x518) == 1) {
            game_spring((float *)(mark + 0x510), 0.0f, (float *)(mark + 0x51c), 0.0024f, 0.00024000001f, 0.024f);
            cur = *(float *)(mark + 0x510);
            if (cur == 0.0f)
                *(int *)(mark + 0x514) = 0;
        } else if (timer_tick((int *)(mark + 0x520))) {
            *(int *)(mark + 0x518) = 1;
        }
    }
}
/* localdecomp:end func_L01_0035AEB8 */

/* localdecomp:start func_L01_0035B0A0 */
#include "vu0.h"
typedef struct {
    u8 pad00;
    u8 level;
    u8 pad02[0xEE];
} WhipWeaponRow_0035B0A0;
typedef struct {
    vu0_v4 vertex[4];
    s32 color[4];
    f32 uv[8];
    long wrap, texture, filter, blend;
} WhipFlameQuad_0035B0A0;
typedef struct {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 position[2];
    u8 pad40[0x20];
    WhipFlameQuad_0035B0A0 model[4];
    WhipFlameQuad_0035B0A0 draw[4];
    s32 flip[4];
    f32 scroll_speed[4];
    f32 scroll[4];
    f32 strength;
    s32 active;
    s32 phase;
    f32 rate;
    s32 hold;
    u8 pad524[0xC];
} WhipFlame_0035B0A0;

extern u8 item_weapon_rows[];
extern WhipWeaponRow_0035B0A0 weapon_table_l01_0035B0A0[];
extern WhipFlame_0035B0A0 whip_scorch_marks_0035B0A0[];
extern vu0_v4 camera_position_0035B0A0;
extern void whip_scorch_decal_draw(s32, f32 *, f32 *, s32, f32);
extern long fx_tex0(s32);
extern void gravity_direction(void *, f32 *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern void fx_quad_draw_0035B0A0(WhipFlameQuad_0035B0A0 *, void *, s32);

/* The Plasma Whip uses three upgrade bands. Its two upper bands share this glow. */
static __inline__ s32 whip_flame_color(s32 level, s32 base, s32 middle, s32 final)
{
    s32 color = base;
    if (level == 2 || level == 3) {
        color = middle;
    } else if (level >= 4) {
        color = final;
    }
    return color;
}

/* Draws the active scorch marks: two decals on the surface and two camera-facing flame quads per
   mark, colored by the whip's level and faded with the mark's strength. */
void whip_scorch_draw(u8 *moby)
{
    struct { vu0_v4 forward, right, up, translation; } facing;
    vu0_v4 to_camera;
    vu0_v4 surface;
    WhipFlame_0035B0A0 *mark;
    s32 alpha;
    s32 i;
    s32 layer;
    s32 level;
    s32 rgb;

    level = (item_weapon_rows[0x7F] + weapon_table_l01_0035B0A0)->level;
    rgb = whip_flame_color(level, 0x103080, 0x803010, 0x803010);
    for (i = 0; i < 25; i++) {
        mark = &whip_scorch_marks_0035B0A0[i];
        if (mark->active != 1) {
            continue;
        }
        if (mark->phase == 1) {
            alpha = (s32)(mark->strength * 64.0f * 2.0f);
        } else {
            alpha = 0x40;
        }
        whip_scorch_decal_draw((s32)moby, (f32 *)mark->position, (f32 *)mark,
                          rgb + (s32)((u32)alpha << 24), 0.35f);
        whip_scorch_decal_draw((s32)moby, (f32 *)mark->position, (f32 *)mark,
                          (s32)((u32)alpha << 24) | 0xFFFFFF, 0.075f);
        for (layer = 0; layer < 2; ++layer) {
            mark->draw[layer].texture = fx_tex0(0x17);
            /* Alternate the GS blend source between the two quads. */
            mark->draw[layer].blend = ((long)(layer % 2 + 1) << 2) | 0x8000000040L;
            mark->draw[layer].filter = 0xFF9000000260L;
            mark->draw[layer].wrap = 0;
            mark->draw[layer].color[2] = rgb + (s32)((u32)alpha << 24);
            mark->draw[layer].color[0] = rgb + (s32)((u32)alpha << 24);
            mark->draw[layer].color[3] = rgb;
            mark->draw[layer].color[1] = rgb;
            if (mark->flip[layer] != 0) {
                mark->draw[layer].uv[0] = mark->scroll[layer] + 0.0f;
                mark->draw[layer].uv[1] = 0.0f;
                mark->draw[layer].uv[2] = mark->scroll[layer] + 1.0f;
                mark->draw[layer].uv[3] = 0.0f;
                mark->draw[layer].uv[4] = mark->scroll[layer] + 0.0f;
                mark->draw[layer].uv[5] = 1.0f;
                mark->draw[layer].uv[6] = mark->scroll[layer] + 1.0f;
                mark->draw[layer].uv[7] = 1.0f;
            } else {
                mark->draw[layer].uv[0] = mark->scroll[layer] + 0.0f;
                mark->draw[layer].uv[1] = 1.0f;
                mark->draw[layer].uv[2] = mark->scroll[layer] + 1.0f;
                mark->draw[layer].uv[3] = 1.0f;
                mark->draw[layer].uv[4] = mark->scroll[layer] + 0.0f;
                mark->draw[layer].uv[5] = 0.0f;
                mark->draw[layer].uv[6] = mark->scroll[layer] + 1.0f;
                mark->draw[layer].uv[7] = 0.0f;
            }
            vec_sub_ab(&to_camera, &camera_position_0035B0A0, &mark->position[layer]);
            gravity_direction(&mark->position[layer], &surface.x, 1);
            vec_set_length(&facing.forward, &to_camera, 1.0f);
            vec3_cross(&facing.right, &facing.forward, &surface);
            vec_set_length(&facing.right, &facing.right, 1.0f);
            vec3_cross(&facing.up, &facing.right, &facing.forward);
            facing.translation.x = mark->position[layer].x;
            facing.translation.y = mark->position[layer].y;
            facing.translation.z = mark->position[layer].z;
            facing.translation.w = 1.0f;
            if (mark->phase == 1) {
                vec_scale((f32 *)&mark->draw[layer].vertex[0], &mark->model[layer].vertex[0], 0.5f);
                vec_scale((f32 *)&mark->draw[layer].vertex[1], &mark->model[layer].vertex[1], 0.5f);
                vec_scale((f32 *)&mark->draw[layer].vertex[2], &mark->model[layer].vertex[2], 0.5f);
                vec_scale((f32 *)&mark->draw[layer].vertex[3], &mark->model[layer].vertex[3], 0.5f);
            } else {
                vec_scale((f32 *)&mark->draw[layer].vertex[0], &mark->model[layer].vertex[0], mark->strength);
                vec_scale((f32 *)&mark->draw[layer].vertex[1], &mark->model[layer].vertex[1], mark->strength);
                vec_scale((f32 *)&mark->draw[layer].vertex[2], &mark->model[layer].vertex[2], mark->strength);
                vec_scale((f32 *)&mark->draw[layer].vertex[3], &mark->model[layer].vertex[3], mark->strength);
            }
            fx_quad_draw_0035B0A0(&mark->draw[layer], &facing, 0);
        }
    }
}
/* localdecomp:end func_L01_0035B0A0 */

/* localdecomp:start func_L01_0035B5A0 */
typedef struct {
    f32 m[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    f32 r[4][4];
    f32 rot[4];
} FxQuadPacket;

extern void fx_l01_quad_init_plain_0035B5A0(FxQuadPacket *);
extern long fx_tex0(s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(f32 *);
extern void matrix_from_angles(f32 *, f32 *);
extern void fx_quad_draw(FxQuadPacket *, f32 *, s32);

/* Draws a flat textured quad of the given color and size at position, turned to lie along the
   direction given as the surface normal. */
void whip_scorch_decal_draw(s32 unused, f32 *position, f32 *normal, s32 color, f32 scale) {
    FxQuadPacket quad;

    fx_l01_quad_init_plain_0035B5A0(&quad);
    quad.x50 = 0;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.x54 = 0;
    quad.x58 = 0;
    quad.x64 = 0;
    quad.x78 = fx_tex0(11);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0x8000000048L;
    quad.x70 = 0;
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    quad.rot[3] = 0.0f;
    quad.rot[2] = fast_atan2(normal[0], normal[1]);
    quad.rot[1] = -fast_atan2(vec_length_xy(normal), normal[2]);
    quad.rot[0] = 0.0f;
    matrix_from_angles(quad.r[0], quad.rot);
    quad.r[3][3] = 1.0f;
    quad.r[3][0] = position[0];
    quad.r[3][1] = position[1];
    quad.r[3][2] = position[2];
    vec_scale(quad.m[0], quad.m[0], scale);
    vec_scale(quad.m[1], quad.m[1], scale);
    vec_scale(quad.m[2], quad.m[2], scale);
    vec_scale(quad.m[3], quad.m[3], scale);
    fx_quad_draw(&quad, quad.r[0], 0);
}
/* localdecomp:end func_L01_0035B5A0 */
