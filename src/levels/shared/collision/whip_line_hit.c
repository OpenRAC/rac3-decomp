#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/collision/whip_line_hit.h"
#include "pvars/shared_collision.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/vector.h"
#include "structs/weapon.h"
#include "structs/collision_types.h"
#include "structs/gameplay_types.h"
#include "structs/hero_types.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_003589B0 */


extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(f32 *, void *, f32);
extern void damage_info_fill(WhipDamageRecord *s, struct Moby *o, s32 a, f32 f, GatlingVec4 *v);
extern s32 coll_line(s32 a, s32 b, s32 c, struct Moby *o, WhipDamageRecord *s);
extern struct Hero hero;

/* Tests the line between two points of the whip with a damage record that pushes along the
   whip's facing and upwards, ignoring the hero, and returns the result of the line test. */
s32 whip_line_hit(struct Moby *moby, s32 from, s32 to, s32 damage_flags, s32 a4, s32 a5, s32 line_mask, f32 f12, f32 f13) {
    GatlingVec4 push;
    WhipDamageRecord damage;
    struct Hero *ratchet;
    struct Moby *ratchet_moby;
    s32 result;

    if (moby->mode_flags & 0x100) {
        push.q = *(vu0_q *)&moby->matrix[0];
    } else {
        push.f[0] = fast_cos(moby->rotation.z);
        push.f[1] = fast_sin(moby->rotation.z);
        push.f[2] = 0.0f;
    }
    vec_scale(push.f, push.f, f13);
    push.f[2] = 1.0f;
    push.f[3] = 5627.9248046875f;
    damage_info_fill(&damage, moby, damage_flags, f12, &push);
    ratchet = &hero;
    damage.unk_18 = a4;
    damage.unk_19 = a5;
    damage.oclass = (u16)moby->oclass;
    damage.moby = moby;
    /* The hero's collision is removed during the test so the line does not hit him. */
    ratchet->body_moby->collision = 0;
    result = coll_line(from, to, line_mask, moby, &damage);
    ratchet_moby = (u8 *)ratchet->body_moby;
    ratchet_moby->collision = ratchet_moby->pclass->collision;
    return result;
}
/* localdecomp:end func_L01_003589B0 */

/* localdecomp:start func_L01_00358B00 */
#include "vu0.h"

extern u8 arcing_shot_weapon_row[];
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01_00358B00[];
extern GatlingVec4 whip_link_start_points[];
extern GatlingVec4 whip_link_end_points_00358B00[];
extern struct Hero hero_00358B00;
__asm__(".extern D_001A4BE0_00358B00, 16");
extern u8 *whip_piece_mobys_00358B00[2];
extern u8 *whip_link_mobys_00358B00[2];
extern s32 whip_piece_mobys;
extern u8 *whip_link_mobys;
__asm__(".extern D_L01_001E1A24, 16");
extern u8 *D_L01_001E1A3C_00358B00[1];
extern u8 *D_L01_001E1A40_00358B00[1];
extern u8 D_L01_001E1A60_00358B00[8];
extern GatlingVec4 coll_hit_point_l01[];
extern struct CollResult coll_result[];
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

extern s32 random_next(void);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_point_position(s32, s32, void *);
extern f32 rand_range_signed(f32, f32);
extern void whip_link_place(void *, void *, s32, void *, s32, s32);
extern s32 whip_line_hit(struct Moby *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, f32 f12, f32 f13);
extern void whip_link_hit_sparks(f32 *);
extern void whip_scorch_add(s32, f32 *, GatlingVec4 *, GatlingVec4 *);
extern s32 rumble_start(void *, void *);
extern void rumble_stop(s32, void *);
extern void draw_callback2_add(void *, void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void gravity_up(void *, void *);
extern struct Particle *particle_spawn_smoke(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern void particle_spawn_spark(void *, void *, s32, f32, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_cold_splash(void *, void *, s32, f32, s32, s16, s32);
extern void whip_rope_draw(struct Moby *);

/* The Plasma Whip's rope step for a frame: places the nine links, hits along them while the hero
   is attacking (sparks, scorch mark, sound and rumble), spawns particles along the links
   according to weapon level, and queues the rope drawing. */
void whip_rope_hit(struct Moby *moby) {
    GatlingVec4 v0, v10, v20, v30, v40;
    s32 i = 1, t, ta, tb, col, n;
    struct WhipRopeVars *pvars = moby->pvar;
    s32 level = weapon_table_l01_00358B00[arcing_shot_weapon_row[0]].level;
    struct Particle *particle;
    s32 particle_col;
    u8 **p;
    s32 nin = 19;
    s32 one = 1;
    s32 lim = -1;
    s32 zero = 0;
    s32 below_top_level;
    GatlingVec4 *hit_point;
    f32 *spark_position;
    f32 *e2;
    struct CollResult *hit_info;
    GatlingVec4 *scorch_position;

    for (; i < 10; i++) {
        s32 skip = 0;
        if (D_L01_001DD658 != 0 && hero_00358B00.state == nin) {
            skip = zero; if (i <= lim) skip = one;
        }
        if (pvars->unk_14 >= whip_link_place_threshold && skip == 0) {
            v0.q = whip_link_end_points_00358B00[i].q;
            whip_link_place(whip_link_mobys_00358B00[i - 2], whip_link_mobys_00358B00[i - 1], 0, &v0, i, whip_piece_mobys);
        } else {
            moby_attach_to_joint(whip_link_mobys_00358B00[i - 2], whip_link_mobys_00358B00[i - 1], 0, 0);
        }
    }
    {
    s32 j2, j3;
    if ((hero_00358B00.state == 19 && hero_00358B00.state_timer >= 6) ||
        (hero_00358B00.state == 20 && hero_00358B00.state_timer >= 18) ||
        pvars->unk_20 != 0) {
        hit_point = coll_hit_point_l01;
        hit_info = (struct CollResult *)((u8 *)hit_point - 0x20);
        scorch_position = (GatlingVec4 *)D_L01_001E1A60_00358B00;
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
                    whip_line_hit(moby, (s32)&v20, (s32)&v30, col, 1, 3, 0, (weapon_table_l01_00358B00 + item_weapon_rows[0x7F])->damage, 0.75f);
                }
                if (whip_line_hit(moby, (s32)&v0, (s32)&v10, col, 1, 3, 0, (weapon_table_l01_00358B00 + item_weapon_rows[0x7F])->damage, 0.75f)) {
                    scorch_position->q = hit_point[0].q;
                    v20.q = hit_point[2].q;
                    spark_position = v30.f;
                    for (n = 0; n < 10; n++) {
                        vec3_lerp(v30.f, ((GatlingVec4 *)((u8 *)whip_link_mobys_00358B00 + 0x3c)), (GatlingVec4 *)&coll_result->pos, rand_range(0.0f, 1.0f));
                        whip_link_hit_sparks(v30.f);
                    }
                    vec3_lerp(spark_position, scorch_position, hit_point, rand_range(0.0f, 1.0f));
                    if (!(hit_info->moby != 0 && *(u8 **)&hit_info->moby->pclass != 0 && (*(u8 **)&hit_info->moby->pclass)[0x46] == 5)) {
                        whip_scorch_add((s32)moby, spark_position, &v20, (GatlingVec4 *)zero_vector);
                    }
                    moby_play_sound(6, 0, moby);
                    if (pvars->unk_20 == 0) {
                        pvars->unk_2C = rumble_start(whip_hit_rumble_pattern, 0);
                    }
                }
            }
        }
    }
    if (hero_00358B00.no_firing == 0 && whip_link_mobys != 0 && (whip_link_mobys[0x34] ^ 1) & 1) {
        s32 sprite_variant;
        sprite_variant = 0;
        gravity_up(&hero_00358B00.pos, &v0);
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
            if (hero_00358B00.state == 19 || hero_00358B00.state == 20 || pvars->unk_20 != 0) {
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
                        particle->texture = particle_type_textures[91][sprite_variant];
                        if (level >= 2) {
                            particle->blend = rand_below(4) ? 0x48 : 0x44;
                        }
                    }
                    if (!below_top_level) {
                        vec3_lerp(&v10, &whip_link_start_points[j3], &whip_link_end_points_00358B00[j3], rand_range(0.0f, 1.0f));
                        particle = particle_spawn_sprite(&v10, zero_vector, (rand_int(2, 3) * 5 + 2) / 6, 0, (s32)rand_range_signed(2.0f, 3.0f), 0x7F, 0x7F, rand_range(0.4f, 0.7f) * 210000.0f, 6300.0f, 0.0f, 6);
                        if (particle != 0) {
                            particle->blend = 0x44;
                            particle->texture = *particle_type_textures[53];
                        }
                        particle = particle_spawn_sprite(&v10, zero_vector, (rand_int(2, 3) * 5 + 2) / 6, 0x7C0030, (s32)rand_range_signed(2.0f, 3.0f), 0x30, 0x30, rand_range(0.4f, 0.7f) * 210000.0f * 1.3f, 12600.0f, 0.0f, 0);
                        if (particle != 0) {
                            particle->blend = 0x44;
                            particle->texture = *particle_type_textures[53];
                        }
                    }
                }
                for (ta = 0; ta < 2; ++ta) {
                    vec3_lerp(&v10, &whip_link_start_points[j3], &whip_link_end_points_00358B00[j3], rand_range(0.0f, 1.0f));
                    vec_set_length(&v0, &v0, rand_range(0.0025f, 0.01f));
                    if ((level == 0 || level == 1)) {
                        if (random_next() % 100 == 0) {
                            particle_spawn_spark(&v10, &v0, 0, -1.0f, 0.0f);
                        }
                    } else if (level == 2 || level == 3) {
                        if (random_next() % 200 == 0) {
                            particle_spawn_cold_splash(&v10, &v0, (rand_int(0x40, 0x64) << 16) | 0x64004040, rand_range(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (s16)((rand_int(0x78, 0xF0) * 5 + 2) / 6), 0);
                        }
                    } else if (!below_top_level) {
                        if (random_next() % 200 == 0) {
                            particle_spawn_cold_splash(&v10, &v0, (rand_int(0x40, 0x64) << 16) | 0x64004040, rand_range(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (s16)((rand_int(0x78, 0xF0) * 5 + 2) / 6), 0);
                        }
                    }
                }
            } else {
                if (pvars->unk_2C >= 0) {
                    rumble_stop(pvars->unk_2C, 0);
                    pvars->unk_2C = -1;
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
                            particle->texture = particle_type_textures[104][rand_int(0, 3)];
                        }
                    } else {
                        vec3_lerp(&v10, &whip_link_start_points[j3], &whip_link_end_points_00358B00[j3], rand_range(0.0f, 1.0f));
                        particle = particle_spawn_sprite(&v10, zero_vector, (rand_int(6, 12) * 5 + 2) / 6, particle_col, 1, 0x3F, 0, fa * 210000.0f, fb * 210000.0f, 0.0f, 1);
                        if (particle != 0) {
                            particle->texture = particle_type_textures[91][sprite_variant];
                        }
                    }
                    if (!below_top_level) {
                        vec3_lerp(&v10, &whip_link_start_points[j3], &whip_link_end_points_00358B00[j3], rand_range(0.0f, 1.0f));
                        particle = particle_spawn_sprite(&v10, zero_vector, 7, 0, (s32)rand_range_signed(2.0f, 3.0f), 0x7F, 0x7F, rand_range(0.25f, 0.35f) * 210000.0f, 2100.0f, 0.0f, 6);
                        if (particle != 0) {
                            particle->blend = 0x44;
                            particle->texture = particle_type_textures[whip_particle_texture_type][whip_particle_texture_entry];
                        }
                        particle = particle_spawn_sprite(&v10, zero_vector, 7, 0x7C0030, (s32)rand_range_signed(2.0f, 3.0f), 0x30, 0, rand_range(0.25f, 0.35f) * 210000.0f * 1.1f, 4200.0f, 0.0f, 0);
                        if (particle != 0) {
                            particle->blend = 0x44;
                            particle->texture = particle_type_textures[whip_particle_texture_type][whip_particle_texture_entry];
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
                                particle->texture = particle_type_textures[91][sprite_variant];
                            }
                        } else if (!below_top_level) {
                            n = rand_below(5) + 1;
                            particle = particle_spawn_smoke(0.0f, 0.99f, 0.995f, rand_range(0.1f, 0.2f) * 210000.0f, &v10, n, &v0, 0x606060, 2);
                            if (particle != 0) {
                                particle->texture = particle_type_textures[91][sprite_variant];
                            }
                        }
                        if (particle != 0) {
                            particle->blend = rand_below(3) ? 0x48 : 0x44;
                        }
                    }
                    vec_set_length(&v0, &v0, rand_range(0.0025f, 0.01f));
                    if ((level == 0 || level == 1)) {
                        if (random_next() % 100 == 0) {
                            particle_spawn_spark(&v10, &v0, 0, -1.0f, 0.0f);
                        }
                    } else if (level == 2 || level == 3) {
                        if (random_next() % 200 == 0) {
                            particle_spawn_cold_splash(&v10, &v0, (rand_int(0x40, 0x64) << 16) | 0x64004040, rand_range(0.1f, 0.2f) * 210000.0f, 0xFF4646, (s16)((rand_int(0x78, 0xF0) * 5 + 2) / 6), 1);
                        }
                    } else if (!below_top_level) {
                        if (random_next() % 200 == 0) {
                            particle_spawn_cold_splash(&v10, &v0, (rand_int(0x40, 0x64) << 16) | 0x64004040, rand_range(0.1f, 0.2f) * 210000.0f, 0xFF4646, (s16)((rand_int(0x78, 0xF0) * 5 + 2) / 6), 1);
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
extern struct WeaponRow weapon_table_l01[];
extern s32 *whip_piece_mobys_00359E10[2];
extern struct Hero hero_00359E10;
extern Vec4f whip_strand_points[];
extern u8 whip_link_end_points[];
extern void whip_scorch_draw(struct Moby *);
extern void whip_rope_quads_draw(struct Moby *, void *, void *);
extern void whip_strand_draw(u8 *, s32, s32, s32, s32, s32, f32, f32);

/* Draw callback of the whip: draws the scorch marks, scrolls the rope texture, draws a quad for
   each link and a glowing strand through the link ends, plus a jittered second strand from level
   3. */
void whip_rope_draw(struct Moby *moby) {
    f32 start[4] __attribute__((aligned(16)));
    f32 end[4] __attribute__((aligned(16)));
    struct WhipRopeVars *pvars;
    s32 level;
    s32 i, j, k;
    s32 core_color;
    s32 glow_color;
    s32 arc_color;
    f32 half_width, glow_scale;
    f32 jitter, lo;
    f32 scroll;
    s32 **links;

    RETURN_IF_REMOVED(moby);

    whip_scorch_draw(moby);
    pvars = moby->pvar;
    scroll = pvars->scroll + 0.1f;
    level = ((struct WeaponRow *)(arcing_shot_weapon_row[0] * sizeof(struct WeaponRow) + (s32)weapon_table_l01))->level;
    pvars->scroll = scroll;
    if (scroll >= 4.0f) {
        pvars->scroll = scroll - 4.0f;
    }
    links = (s32 **)whip_piece_mobys_00359E10;
    for (i = 1; i < 10; i++) {
        moby_point_position((s32)links[i - 1], 0, start);
        moby_point_position((s32)links[i], 1, end);
        whip_rope_quads_draw(moby, start, end);
    }
    for (j = 0; j < 10; j++) {
        ((vu0_q *)whip_strand_points)[j] = ((vu0_q *)whip_link_end_points)[j];
    }
    half_width = rand_range(0.03f, 0.05f);
    glow_scale = rand_range(3.0f, 5.0f);
    if ((u32)(hero_00359E10.state - 0x13) < 2 || pvars->unk_20 != 0) {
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
        if ((u32)(hero_00359E10.state - 0x13) < 2 || pvars->unk_20 != 0) {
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
void fx_l01_quad_init_unit(struct FxQuadInitRecord *quad)
{
    quad->unk_80 = 0xFF9000000260;
    quad->unk_70 = 0;
    quad->unk_50 = 0.0f;
    quad->unk_54 = 0.0f;
    quad->unk_58 = 1.0f;
    quad->unk_5C = 0.0f;
    quad->unk_60 = 0.0f;
    quad->unk_64 = 1.0f;
    quad->unk_68 = 1.0f;
    quad->unk_6C = 1.0f;
    quad->unk_08 = -1.0f;
    quad->unk_18 = 1.0f;
    quad->unk_28 = -1.0f;
    quad->unk_38 = 1.0f;
    quad->unk_04 = -1.0f;
    quad->unk_24 = 1.0f;
    quad->unk_34 = 1.0f;
    quad->unk_00 = 0.0f;
    quad->unk_10 = 0.0f;
    quad->unk_20 = 0.0f;
    quad->unk_30 = 0.0f;
    quad->unk_0C = 1.0f;
    quad->unk_1C = 1.0f;
    quad->unk_14 = -1.0f;
    quad->unk_2C = 1.0f;
    quad->unk_3C = 1.0f;
}
/* localdecomp:end func_L01_0035A190 */

/* localdecomp:start func_L01_0035A218 */
#include "vu0.h"
typedef struct {
    GatlingVec4 v[4];
    s32 col[4];
    f32 uv[4][2];
    long unk_70, tex0, unk_80, unk_88;
} WhipStrandQuad;

extern u8 camera_position_0035A218[];
extern s32 whip_strand_texture;
extern s32 whip_strand_core_texture;
__asm__(".extern D_L01_001DD690, 4");
__asm__(".extern D_L01_001DD694, 4");
extern long fx_tex0(s32);
extern void fx_l01_quad_init_unit_0035A218(void *);
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw();

/* Draws a strand through a list of points as camera-facing quads: a narrow textured core and a
   glow glow_scale times as wide with a scrolling texture, both fading out over the last segment. */
void whip_strand_draw(u8 *points, s32 point_count, s32 alpha_fix, s32 core_color, s32 glow_color, s32 a5, f32 half_width, f32 glow_scale) {
    GatlingVec4 along, to_camera, side, v3;
    WhipStrandQuad core;
    WhipStrandQuad glow;
    GatlingVec4 core_edge, glow_edge;
    s32 i;
    f32 u0, u1;

    core.tex0 = fx_tex0(whip_strand_texture);
    core.unk_80 = 0xFF9000000260;
    core.unk_88 = ((long)alpha_fix << 32) | 0x68;
    core.col[3] = core_color;
    core.col[2] = core_color;
    core.col[1] = core_color;
    core.col[0] = core_color;
    core.unk_70 = 0;
    fx_l01_quad_init_unit_0035A218(&core);
    core.uv[0][0] = 0.0f;
    core.uv[0][1] = 0.0f;
    core.uv[1][0] = 0.0f;
    core.uv[1][1] = 1.0f;
    core.uv[2][0] = 1.0f;
    core.uv[2][1] = 0.0f;
    core.uv[3][0] = 1.0f;
    core.uv[3][1] = 1.0f;
    glow.tex0 = fx_tex0(whip_strand_texture);
    glow.unk_80 = 0xFF9000000260;
    glow.col[3] = glow_color;
    glow.col[2] = glow_color;
    glow.col[1] = glow_color;
    glow.col[0] = glow_color;
    glow.unk_70 = 0;
    glow.unk_88 = ((long)(alpha_fix / 3) << 32) | 0x68;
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
    v3.q = *(vu0_q *)points;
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
        v3.q = ((vu0_q *)points)[i];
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
        core.tex0 = fx_tex0(whip_strand_core_texture);
        core.unk_88 = ((long)alpha_fix << 32) | 0x68;
        core.tex0 = fx_tex0(0x2B);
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
typedef struct {
    /* 0x00 */ f32 u, v;
} WhipQuadUv;
typedef struct {
    /* 0x00 */ vu0_v4 p[4];
    /* 0x40 */ s32 c[4];
    /* 0x50 */ WhipQuadUv uv[4];
    /* 0x70 */ u8 unk_70[0x20];
} WhipRopeQuad;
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

/* Draws one link of the whip rope from start to end as two camera-facing quads, a wide one and a
   half-width one over it, with colors and width by weapon level and attack state. */
void whip_rope_quads_draw(struct Moby *moby, void *start_point, void *end_point) {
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
    struct WhipRopeVars *pvars;
    struct WeaponRow *weapon_row;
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
    pvars = moby->pvar;
    level = weapon_row->level;
    if ((u32)(hero_00359E10.state - 0x13) >= 2) {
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
        quad.uv[i].u -= pvars->scroll;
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
        quad.uv[i].u -= pvars->scroll;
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
void fx_l01_quad_init_plain(struct FxQuadInitRecord4 *quad)
{
    quad->unk_70 = 0;
    quad->unk_08 = -1.0f;
    quad->unk_18 = 1.0f;
    quad->unk_28 = -1.0f;
    quad->unk_38 = 1.0f;
    quad->unk_04 = -1.0f;
    quad->unk_24 = 1.0f;
    quad->unk_34 = 1.0f;
    quad->unk_00 = 0;
    quad->unk_10 = 0;
    quad->unk_20 = 0;
    quad->unk_30 = 0;
    quad->unk_0C = 1.0f;
    quad->unk_1C = 1.0f;
    quad->unk_2C = 1.0f;
    quad->unk_80 = 0x0000FF9000000260L;
    quad->unk_14 = -1.0f;
    quad->unk_3C = 1.0f;
}
/* localdecomp:end func_L01_0035AB50 */

/* localdecomp:start func_L01_0035ABB8 */
/* Fills a quad packet with a square standing on its local origin, from z 0 to 2 and y -1 to 1,
   with no wrap and the default filter. */
void fx_l01_quad_init_upright(struct FxQuadInitRecord5 *quad)
{
    quad->unk_70 = 0L;
    quad->unk_08 = 0;
    quad->unk_18 = 2.0f;
    quad->unk_28 = 0;
    quad->unk_04 = -1.0f;
    quad->unk_24 = 1.0f;
    quad->unk_34 = 1.0f;
    quad->unk_00 = 0;
    quad->unk_10 = 0;
    quad->unk_20 = 0;
    quad->unk_30 = 0;
    quad->unk_0C = 1.0f;
    quad->unk_1C = 1.0f;
    quad->unk_2C = 1.0f;
    quad->unk_80 = 0x0000FF9000000260L;
    quad->unk_38 = 2.0f;
    quad->unk_14 = -1.0f;
    quad->unk_3C = 1.0f;
}
/* localdecomp:end func_L01_0035ABB8 */

/* localdecomp:start func_L01_0035AC28 */
typedef struct {
    f32 f[36];
} ScorchQuadWords;

typedef struct {
    GatlingVec4 a;
    GatlingVec4 b;
    GatlingVec4 pos[2];
    u8 pad40[0x20];
    ScorchQuadWords pk[8];
    s32 r[4];
    f32 vel[4];
    f32 off[4];
    s32 unk_510, unk_514, unk_518, unk_51C;
    u8 pad520[0x10];
} WhipScorchRecord;

extern WhipScorchRecord whip_scorch_marks_0035AC28[];
extern void fx_l01_quad_init_upright_0035AC28(char *packet);

/* Leaves a scorch mark at position in the first free of 25 slots: two randomly sized upright
   flames around the point, with their scroll speeds, plus the vectors for the mark under them. */
void whip_scorch_add(s32 unused, f32 *pos, GatlingVec4 *normal, GatlingVec4 *b) {
    int slot, flame;
    WhipScorchRecord *mark;
    WhipScorchRecord *marks = whip_scorch_marks_0035AC28;
    f32 f, g;
    struct WhipScorchAddRecord *p;

    for (slot = 0; slot < 25; slot++) {
        mark = &marks[slot];
        if (mark->unk_514 != 0)
            continue;
        for (flame = 0; flame < 2; flame++) {
            p = (char *)mark + flame * 0x90;
            fx_l01_quad_init_upright_0035AC28((char *)mark + (flame * 0x90 + 0x2A0));
            fx_l01_quad_init_upright_0035AC28((char *)mark + (flame * 0x90 + 0x60));
            f = rand_range(0.3f, 0.5f);
            p->unk_64 *= f;
            p->unk_74 *= f;
            p->unk_84 *= f;
            p->unk_94 *= f;
            g = rand_range(0.2f, 1.3f);
            p->unk_78 *= g;
            p->unk_98 *= g;
            p->unk_74 *= 0.4f;
            p->unk_94 *= 0.4f;
            mark->pos[flame].f[0] = pos[0] + rand_range(-0.1f, 0.1f);
            mark->pos[flame].f[1] = pos[1] + rand_range(-0.1f, 0.1f);
            mark->pos[flame].f[2] = pos[2];
            mark->pos[flame].f[3] = 1.0f;
            mark->vel[flame] = rand_range(-0.03f, -0.01f);
            mark->off[flame] = rand_range(-7.99f, 0.0f);
            mark->r[flame] = random_next() % 2;
        }
        mark->unk_510 = 0;
        mark->unk_514 = 1;
        mark->unk_518 = 0;
        mark->unk_51C = 0;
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
    struct WhipScorchMark *mark;
    float *scroll, *scroll_speed, value, cur;

    char *base = (char *)whip_scorch_marks;

    for (slot = 0; slot < 25; slot++) {
        mark = (char *)(slot * 0x530 + (int)base);
        if (mark->unk_514 != 1)
            continue;
        scroll_speed = (float *)&mark->unk_00[1264];
        scroll = (float *)&mark->unk_00[1280];
        for (flame = 0; flame < 2; flame++) {
            vec_copy_unless_flag((s8 *)&mark->unk_00[32] + flame * 16, (s8 *)&mark->unk_00[32] + flame * 16);
            cur = scroll[flame];
            value = cur + scroll_speed[flame];
            scroll[flame] = value;
            if (value <= -8.0f)
                scroll[flame] = value + 8.0f;
        }
        if (mark->unk_518 == 0) {
            game_spring(&mark->unk_510, 0.5f, (float *)mark->unk_51C, 0.0024f, 0.00024000001f, 0.024f);
            cur = mark->unk_510;
            if (cur == 0.5f) {
                mark->unk_518 = 2;
                mark->timer = 50;
            }
        } else if (mark->unk_518 == 1) {
            game_spring(&mark->unk_510, 0.0f, (float *)mark->unk_51C, 0.0024f, 0.00024000001f, 0.024f);
            cur = mark->unk_510;
            if (cur == 0.0f)
                mark->unk_514 = 0;
        } else if (timer_tick(&mark->timer)) {
            mark->unk_518 = 1;
        }
    }
}
/* localdecomp:end func_L01_0035AEB8 */

/* localdecomp:start func_L01_0035B0A0 */
#include "vu0.h"
typedef struct {
    vu0_v4 vertex[4];
    s32 color[4];
    f32 uv[8];
    long wrap, texture, filter, blend;
} WhipFlameQuad;
typedef struct {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 position[2];
    u8 pad40[0x20];
    WhipFlameQuad model[4];
    WhipFlameQuad draw[4];
    s32 flip[4];
    f32 scroll_speed[4];
    f32 scroll[4];
    f32 strength;
    s32 active;
    s32 phase;
    f32 rate;
    s32 hold;
    u8 pad524[0xC];
} WhipFlame;

extern struct WeaponRow weapon_table_l01_0035B0A0[];
extern WhipFlame whip_scorch_marks_0035B0A0[];
extern vu0_v4 camera_position_0035B0A0;
extern void whip_scorch_decal_draw(s32, f32 *, f32 *, s32, f32);
extern void gravity_direction(void *, f32 *, s32);
extern void fx_quad_draw_0035B0A0(WhipFlameQuad *, void *, s32);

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
void whip_scorch_draw(struct Moby *moby)
{
    struct { vu0_v4 forward, right, up, translation; } facing;
    vu0_v4 to_camera;
    vu0_v4 surface;
    WhipFlame *mark;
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

extern void fx_l01_quad_init_plain_0035B5A0(FxQuadPacket *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(f32 *);
extern void matrix_from_angles(f32 *, f32 *);
extern void fx_quad_draw(FxQuadPacket *, f32 *, s32);

/* Draws a flat textured quad of the given color and size at position, turned to lie along the
   direction given as the surface normal. */
void whip_scorch_decal_draw(s32 unused, f32 *position, f32 *normal, s32 color, f32 scale) {
    FxQuadPacket quad;

    fx_l01_quad_init_plain_0035B5A0(&quad);
    quad.unk_50 = 0;
    quad.unk_5C = 1.0f;
    quad.unk_60 = 1.0f;
    quad.unk_68 = 1.0f;
    quad.unk_6C = 1.0f;
    quad.unk_54 = 0;
    quad.unk_58 = 0;
    quad.unk_64 = 0;
    quad.tex0 = fx_tex0(11);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_88 = 0x8000000048L;
    quad.unk_70 = 0;
    quad.unk_4C = color;
    quad.unk_48 = color;
    quad.unk_44 = color;
    quad.unk_40 = color;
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
