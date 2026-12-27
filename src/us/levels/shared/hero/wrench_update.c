#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_hero.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/hero_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_00338088 */
/*
 * No rac2 or rac4 twin; written from the retail assembly. Build needs: "-mvu0-use-vf0-vf2 ...
 * @ps2as" on this file (the VU0 helpers of include/vu0.h, the inline float constants, and the
 * scalar globals Ps2EeAs reaches with lui because their .extern size comes after the first use)
 * and its config/levels/divs_nops.txt row (0 1). What made the last differences go away: a fresh
 * local per loop counter and per spark result, function-scope vectors s0..s7 (retail's 0x80 bytes
 * of locals, the hit ball at s0 or s1 spills into the next one), the hero state read into the
 * switch variable st (so the switch and both range tests keep their andi), and &s4/&s5/pv+0x40
 * written in place in the thrown state (GCSE makes the three spilled pointers in retail's order).
 */
#include "vu0.h"

extern struct Hero hero_us;
extern vu0_q hero_carried_us[];
extern Snd80 sound_slots_base_us[];
extern u8 item_weapon_rows_us[];
extern u8 wrench_attachment_enabled_us;
extern s32 D_L01_001D6694_00338088;
extern s32 D_L01_001DFBC0_00338088;
extern struct Moby *coll_result_us[];
extern struct Moby *ball_touched_mobys_us[];
extern u8 *particle_type_textures_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern struct HeroMeleeAttackTable hero_melee_attack_table_us[];
extern void wrench_trail_draw(void);

extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Moby *moby_damage_record_us(struct Moby *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void set_vector_length_xy_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern s32 timer_tick_us(void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_remove_us(struct Moby *);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_anim_cut_us(struct Moby *, s32, s32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern f32 approach_float_us(void *, f32, f32);
extern s32 moby_is_class_500_to_540_us(struct Moby *);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern s32 ball_damage_us(void *, s32, f32, void *, void *);
extern s32 collision_hit_material_us(void);
extern void wrench_update_animation_us(struct Moby *);
extern s32 wrench_hit_sound(void);
extern s32 wrench_hit_blocked(void);
extern void wrench_spark_burst_us(void *, s32);
extern void wrench_sparks_us(struct Moby *);
extern void wrench_pickup_sweep(struct Moby *);
extern void wrench_line_shorten(void *);
extern void reticle_marker_add(s32, struct Moby *, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_004026A0_00338088(void *, struct Moby *);
extern void damage_info_fill(void *, struct Moby *, s32, f32, void *);
extern void damage_queue_add(struct Moby *, struct Moby *, s32, void *, void *, f32);
extern s32 wrench_sweep_test(void *, void *, void *, void *, void *, void *, s32);
extern s32 moby_is_class_1f6(struct Moby *);
extern void moby_rotate_angles(struct Moby *, f32, f32, f32);
extern void clear_moby_transform_history(void *);
extern void moby_attach_to_joint(void *, struct Moby *, s32, s32);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern void moby_follow_parent(struct Moby *, struct Moby *);
extern struct WrenchRecord *particle_spawn_smoke_us(void *, s32, void *, u32, s32, f32, f32, f32, f32);
extern struct WrenchRecord *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void gravity_up(void *, void *);
extern s32 anim_frame_crossed(f32);
extern s32 hero_play_sound(s32, s32);
extern void hero_anim_jump_next_step_us(s32);
extern void hero_raise_along_up(void *, void *, f32);

/*
 * Per-frame update of the wrench object: spawns its helper mobys, tracks the swing's sweep points
 * and hits, makes the sparks of the jump attack, and handles the thrown wrench's flight, hits and
 * return to the hero.
 */
void wrench_update_us(struct Moby *m) {
    vu0_v4 s0, s1, s2, s3, s4, s5, s6, s7;
    struct Moby *pv;
    s32 i1, i2, i3, i4, i5, i6;

    pv = (struct Moby *)*(u8 **)&m->pvar;
    hero_us.item_slots[0].unk_3C = 0;
    if (hero_us.item_slots[0].state == 3) {
        return;
    }
    if (wrench_attachment_enabled_us != 0 && hero_us.pending == 0 && hero_us.no_firing == 0) {
        if (D_L01_001D6694_00338088 != 2 && hero_us.item_slots[0].item != 0x7F) {
            struct Moby *o = moby_spawn_us(0x1B82, 0x630);
            hero_us.pending = (u8 *)o;
            if (o != 0) {
                moby_follow_parent(o, m);
            }
        }
    }
    if (hero_us.giant_clank != 0) {
        if (hero_us.unk_28CC == 0 && D_L01_001DFBC0_00338088 != 0) {
            struct Moby *o = moby_spawn_us(0x47, 0x80);
            hero_us.unk_28CC = (u8 *)o;
            if (o != 0) {
                moby_follow_parent(o, m);
                ((struct Moby *)hero_us.unk_28CC)->mode_flags |= 0x8000;
                moby_anim_cut_us((struct Moby *)hero_us.unk_28CC, 1, 0);
                ((struct Moby *)hero_us.unk_28CC)->mode_flags |= 2;
                moby_attach_to_joint(hero_us.body_moby, (struct Moby *)hero_us.unk_28CC, 0xE, 0);
            }
        } else {
            moby_attach_to_joint(hero_us.body_moby, (struct Moby *)hero_us.unk_28CC, 0xE, 0);
        }
    } else if (hero_us.unk_28CC != 0) {
        moby_remove_us((struct Moby *)hero_us.unk_28CC);
        hero_us.unk_28CC = 0;
    }

    switch (m->state) {
    case 0: {
        s32 ok;
        s32 hit;
        f32 yaw;
        f32 d;
        struct HeroMeleeAttackTable *row;
        s32 st;

        *(u8 **)&m->parent = hero_us.body_moby;
        st = hero_us.state;
        if (st == 1 || st == 0x1D) {
            if (((struct Moby *)hero_us.body_moby)->mode_flags & 1) {
                reticle_marker_add(0, m, 0xFF917267, 0, 0x25, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
        if (hero_us.giant_clank != 0) {
            s32 st2 = hero_us.state;

            if (st2 == 0x13 || st2 == 0x20 || st2 == 0x2A || st2 == 0x72 || st2 == 0x14) {
                {
                    struct WrenchRecord *r;
                    s32 n;
                    f32 s;
                    for (i1 = 0; i1 < 6; i1++) {
                        u32 c;
                        struct WrenchRecord *r;
                        moby_point_position_us(m, rand_int_us(2, 9), &s0);
                        s0.x += rand_range_us(-0.02f, 0.02f);
                        s0.y += rand_range_us(-0.02f, 0.02f);
                        s0.z += rand_range_us(-0.02f, 0.02f);
                        gravity_up(&*(vu0_q *)&m->position, &s1);
                        vec_scale_us(&s1, &s1, rand_range_us(0.5f, 1.0f) * 0.016666668f);
                        c = rand_int_us(0x40, 0x64) | 0x5F404000;
                        particle_spawn_sprite_us(&s0, &s1, rand_int_us(2, 5), c, 1, 0x5F, 0, 84000.0f, 42000.0f, 0.0f, 0);
                    }
                    gravity_up(&*(vu0_q *)&m->position, &s1);
                    vec_scale_us(&s1, &s1, rand_range_us(0.4f, 1.0f) * 0.016666668f);
                    s0.x += rand_range_us(-0.02f, 0.02f);
                    s0.y += rand_range_us(-0.02f, 0.02f);
                    s0.z += rand_range_us(-0.02f, 0.02f);
                    n = rand_below_us(5) + 1;
                    s = rand_range_us(0.25f, 0.4f) * 210000.0f;
                    r = particle_spawn_smoke_us(&s0, n, &s1, rand_int_us(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                    if (r != 0) {
                        r->unk_03 = 0x48;
                        r->unk_0A = 3;
                    }
                }
                if (hero_us.unk_28CC != 0) {
                    {
                        struct WrenchRecord *r;
                        s32 n;
                        f32 s;
                        for (i2 = 0; i2 < 6; i2++) {
                            u32 c;
                            struct WrenchRecord *r;
                            moby_point_position_us(hero_us.unk_28CC, rand_int_us(2, 9), &s2);
                            s2.x += rand_range_us(-0.02f, 0.02f);
                            s2.y += rand_range_us(-0.02f, 0.02f);
                            s2.z += rand_range_us(-0.02f, 0.02f);
                            gravity_up(&*(vu0_q *)&m->position, &s3);
                            vec_scale_us(&s3, &s3, rand_range_us(0.5f, 1.0f) * 0.016666668f);
                            c = rand_int_us(0x40, 0x64) | 0x5F404000;
                            particle_spawn_sprite_us(&s2, &s3, rand_int_us(2, 5), c, 1, 0x5F, 0, 84000.0f, 42000.0f, 0.0f, 0);
                        }
                        gravity_up(&*(vu0_q *)&m->position, &s3);
                        vec_scale_us(&s3, &s3, rand_range_us(0.4f, 1.0f) * 0.016666668f);
                        s2.x += rand_range_us(-0.02f, 0.02f);
                        s2.y += rand_range_us(-0.02f, 0.02f);
                        s2.z += rand_range_us(-0.02f, 0.02f);
                        n = rand_below_us(5) + 1;
                        s = rand_range_us(0.25f, 0.4f) * 210000.0f;
                        r = particle_spawn_smoke_us(&s2, n, &s3, rand_int_us(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                        if (r != 0) {
                            r->unk_03 = 0x48;
                        }
                    }
                }
            } else {
                {
                    struct WrenchRecord *r;
                    s32 n;
                    f32 s;
                    for (i3 = 0; i3 < 8; i3++) {
                        u32 c;
                        struct WrenchRecord *r;
                        moby_point_position_us(m, rand_int_us(2, 9), &s0);
                        s0.x += rand_range_us(-0.02f, 0.02f);
                        s0.y += rand_range_us(-0.02f, 0.02f);
                        s0.z += rand_range_us(-0.02f, 0.02f);
                        gravity_up(&*(vu0_q *)&m->position, &s1);
                        vec_scale_us(&s1, &s1, rand_range_us(0.4f, 1.0f) * 0.016666668f);
                        if (rand_below_us(4) != 0) {
                            c = rand_int_us(0x40, 0x64) | 0x5F404000;
                        } else {
                            /* BUG: the limits are the wrong way round, so this gives 150 to 198;
                               4 times in this function. */
                            c = (rand_int_us(0x96, 0x64) << 16) | 0x5F002C2C;
                        }
                        r = particle_spawn_sprite_us(&s0, &s1, rand_int_us(0xA, 0xF), c, 1, 0x4F, 0, 58800.0f, 27299.998f, 0.0f, 0);
                        if (r != 0) {
                            r->unk_02 = *particle_type_textures_us[0x16C / 4];
                        }
                    }
                    gravity_up(&*(vu0_q *)&m->position, &s1);
                    vec_scale_us(&s1, &s1, rand_range_us(0.4f, 1.0f) * 0.016666668f);
                    s0.x += rand_range_us(-0.02f, 0.02f);
                    s0.y += rand_range_us(-0.02f, 0.02f);
                    s0.z += rand_range_us(-0.02f, 0.02f);
                    n = rand_below_us(5) + 1;
                    s = rand_range_us(0.25f, 0.4f) * 210000.0f;
                    r = particle_spawn_smoke_us(&s0, n, &s1, rand_int_us(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                    if (r != 0) {
                        r->unk_03 = rand_below_us(2) != 0 ? 0x44 : 0x48;
                        r->unk_0A = 3;
                    }
                }
                if (hero_us.unk_28CC != 0) {
                    {
                        struct WrenchRecord *r;
                        s32 n;
                        f32 s;
                        for (i4 = 0; i4 < 8; i4++) {
                            u32 c;
                            struct WrenchRecord *r;
                            moby_point_position_us(hero_us.unk_28CC, rand_int_us(2, 9), &s2);
                            s2.x += rand_range_us(-0.02f, 0.02f);
                            s2.y += rand_range_us(-0.02f, 0.02f);
                            s2.z += rand_range_us(-0.02f, 0.02f);
                            gravity_up(&*(vu0_q *)&m->position, &s3);
                            vec_scale_us(&s3, &s3, rand_range_us(0.4f, 1.0f) * 0.016666668f);
                            if (rand_below_us(4) != 0) {
                                c = rand_int_us(0x40, 0x64) | 0x5F404000;
                            } else {
                                c = (rand_int_us(0x96, 0x64) << 16) | 0x5F002C2C;
                            }
                            r = particle_spawn_sprite_us(&s2, &s3, rand_int_us(0xA, 0xF), c, 1, 0x4F, 0, 58800.0f, 27299.998f, 0.0f, 0);
                            if (r != 0) {
                                r->unk_02 = *particle_type_textures_us[0x16C / 4];
                            }
                        }
                        gravity_up(&*(vu0_q *)&m->position, &s3);
                        vec_scale_us(&s3, &s3, rand_range_us(0.4f, 1.0f) * 0.016666668f);
                        s2.x += rand_range_us(-0.02f, 0.02f);
                        s2.y += rand_range_us(-0.02f, 0.02f);
                        s2.z += rand_range_us(-0.02f, 0.02f);
                        n = rand_below_us(5) + 1;
                        s = rand_range_us(0.25f, 0.4f) * 210000.0f;
                        r = particle_spawn_smoke_us(&s2, n, &s3, rand_int_us(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                        if (r != 0) {
                            r->unk_03 = rand_below_us(2) != 0 ? 0x44 : 0x48;
                            r->unk_0A = 3;
                        }
                    }
                }
            }
        }
        if (pv != 0 && pv->height_min != 0.0f) {
            func_L01_004026A0_00338088(wrench_trail_draw, m);
        }
        *(u32 *)&m->glow_color = 0x80909090;
        m->mode_flags |= 0x10;
        st = m->cur_seq;
        switch ((u8)st) {
        case 0:
            break;
        case 0xE:
            if (m->anim_flags & 2) {
                moby_anim_blend_us(m, 1, 0, 5);
            }
            return;
        default:
            if (hero_us.unk_25EF != 0) {
                if ((u8)(st - 0xF) >= 2) {
                    moby_anim_blend_us(m, 0xF, 0, 4);
                } else if ((m->anim_flags & 2) && (u8)st == 0xF) {
                    moby_anim_blend_us(m, 0x10, 0, 5);
                }
                return;
            }
            if ((u8)(st - 0xF) < 2) {
                moby_anim_blend_us(m, 0xE, 0, 2);
                return;
            }
            break;
        }
        if (((m->anim_flags & 2) || m->cur_seq == 6) && hero_us.state != 0x37
            && hero_us.state_type != 0x22 && m->cur_seq != 1) {
            moby_anim_blend_us(m, 1, 0, 5);
        }
        wrench_update_animation_us(m);
        {
            s32 hs = hero_us.state;
            if (hs != 0x13 && hs != 0x20 && hs != 0x2A && hs != 0x72 && hs != 0x14) {
                if (m->cur_seq >= 3) {
                    if (m->cur_seq < 6) {
                        moby_anim_blend_us(m, 1, 0, 4);
                    }
                }
            }
        }
        {
            struct Moby *o = (struct Moby *)hero_us.body_moby;
            if (o->cur_seq != o->prev_seq || o->cur_key - o->prev_key >= 3) {
                ((u16 *)pv)[0x3A]++;
            }
        }
        m->anim_speed = hero_us.anim_rate;
        row = &hero_melee_attack_table_us[hero_us.attack_record];
        if (hero_us.state_type != 6 && hero_us.state != 0x2A) {
            return;
        }
        ok = 1;
        if (hero_us.anim_changing != 0 || hero_us.anim_frame < (f32)row->unk_1C
            || (f32)row->unk_20 < hero_us.anim_frame) {
            ok = 0;
        }
        hit = 0;
        if (*(s16 *)&pv->bangles != *(s16 *)&pv->height_max) {
            u8 a = ((struct Moby *)hero_us.body_moby)->prev_seq;
            if (a == ((struct Moby *)hero_us.body_moby)->cur_seq) {
                if (a == 0x17) {
                    s32 x = 0.0f <= hero_us.anim_frame;
                    hit = x;
                } else if (a == 0x18) {
                    s32 x = 0.0f <= hero_us.anim_frame;
                    hit = x;
                } else if (a == 0x19) {
                    s32 x = 12.0f <= hero_us.anim_frame;
                    hit = x;
                } else if (a == 0x28) {
                    s32 x = 23.0f <= hero_us.anim_frame;
                    hit = x;
                }
            }
        }
        if (hit) {
            pv->height_min = 1.0f;
            *(s16 *)&pv->bangles = *(s16 *)&pv->height_max;
        }
        d = 0.0f;
        ((HeroChangeStateHolostarClankHero *)&(*(struct Hero *)&hero_us))->q[0xB70 / 16] = *(vu0_q *)&hero_us.wrench_line_tip;
        *(vu0_q *)&hero_us.wrench_line_hand_old = *(vu0_q *)&hero_us.wrench_line_hand;
        yaw = hero_us.rot.z;
        moby_point_position_us(m, 1, &hero_us.wrench_line_tip);
        moby_point_position_us(hero_us.body_moby, 0, &hero_us.wrench_line_hand);
        if (hero_us.state == 0x13 || hero_us.state == 0x72 || hero_us.state == 0x2A) {
            yaw = fast_atan2_us(hero_us.wrench_line_tip.x - hero_us.pos.x, hero_us.wrench_line_tip.y - hero_us.pos.y);
            {
                if (hero_melee_attack_table_us[hero_us.attack_record].state == 1) {
                    yaw = angle_add_us(yaw, -1.5707964f);
                } else {
                    yaw = angle_add_us(yaw, 1.5707964f);
                }
            }
        }
        {
            s32 hs;

            vec_sub_ab(&s0, &hero_us.wrench_line_tip, &hero_us.wrench_line_hand);
            vec_set_length_us(&s0, &s0, vec_length_us(&s0) + 0.17f);
            if (hero_us.state_type != 0xF && (hs = hero_us.state) != 0x72 && hs != 0x14) {
                d = angle_between_us(hero_us.rot.z, fast_atan2_us(hero_us.wrench_line_tip.x - hero_us.pos.x, hero_us.wrench_line_tip.y - hero_us.pos.y));
                if (d > 1.5707964f) {
                    ok = 0;
                }
                wrench_line_shorten(&s0);
            }
            vec_add_ba(&hero_us.wrench_line_tip, &hero_us.wrench_line_hand, &s0);
        }
        if (hero_us.state != 0x2A && hero_us.state != 0x72 && d < 1.2217305f
            && hero_us.state_timer >= 11) {
            f32 ang;

            *(vu0_q *)&s0 = *(vu0_q *)&hero_us.pos;
            s0.z += 0.5f;
            ang = fast_atan2_us(hero_us.wrench_line_tip.x - hero_us.pos.x, hero_us.wrench_line_tip.y - hero_us.pos.y);
            *(vu0_q *)&s1 = *(vu0_q *)&hero_us.pos;
            s1.z += 0.5f;
            s2.x = fast_cos_us(ang) * 1.4f;
            s2.y = fast_sin_us(ang) * 1.4f;
            s2.z = 0.0f;
            wrench_line_shorten(&s2);
            vec_add_ab(&s1, &s1, &s2);
            if (hero_us.wrench_hit_latch == 0 && coll_line_us(&s0, &s1, 2, 0, 0) != 0 && collision_hit_material_us() != 0
                && (coll_result_us[0x18 / 4] == 0 || moby_is_class_1f6(coll_result_us[0x18 / 4]) != 0)) {
                hero_us.wrench_hit_latch = 1;
                if (hero_us.item_slots[0].item != 0x7F) {
                    moby_play_sound_us(2, 0, m);
                }
                wrench_sparks_us(m);
                if (coll_result_us[0x18 / 4] != 0) {
                    if (hero_us.gravity_mode == 0) {
                        s3.x = fast_cos_us(yaw);
                        s3.y = fast_sin_us(yaw);
                        s3.z = 0.0f;
                    } else {
                        *(vu0_q *)&s3 = *(vu0_q *)&hero_us.facing_dir;
                    }
                    damage_queue_add(coll_result_us[0x18 / 4], m, 0x10000, &coll_result_us[0x20 / 4], &s3, 1.0f);
                }
            }
        }
        if (hero_us.state == 0x14 && anim_frame_crossed(27.0f) != 0) {

            if (hero_us.item_slots[0].item != 0x7F) {
                moby_play_sound_us(2, 0, m);
            }
            *(vu0_q *)&s0 = *(vu0_q *)&hero_us.wrench_line_tip;
            *(vu0_q *)&s1 = *(vu0_q *)&hero_us.wrench_line_tip;
            hero_raise_along_up(&s0, &s0, 0.7f);
            hero_raise_along_up(&s1, &s1, -0.9f);
            if (coll_line_us(&s0, &s1, 2, 0, 0) != 0) {
                wrench_sparks_us(m);
            }
        }
        if (!ok) {
            return;
        }
        {
            f32 rad;
            f32 k;
            struct WeaponRow *tb = &weapon_table_l01_us[item_weapon_rows_us[9]];
            f32 dmg;

            k = 1.0f;
            dmg = *(f32 *)&*(u8 *)&tb->damage;
            if (hero_us.state == 0x14) {
                dmg = *(f32 *)&*(u8 *)&tb->damage_more;
                k = 1.55f;
            }
            if (hero_us.giant_clank != 0) {
                dmg *= 50.0f;
            }
            s3.x = fast_cos_us(yaw);
            s3.y = fast_sin_us(yaw);
            s3.z = 0.0f;
            if (hero_us.giant_clank != 0) {
                damage_info_fill(&s0, m, 0x110000, dmg, &s3);
            } else {
                damage_info_fill(&s0, m, 0x10000, dmg, &s3);
            }
            set_vector_length_xy_us(&s0, &s0, k);
            s0.w = 5627.925f;
            ((u8 *)&s0)[0x19] = 1;
            ((u16 *)&s0)[0x1A / 2] = *(u16 *)&m->oclass;
            s0.z = 1.0f;
            ((u8 *)&s0)[0x18] = 0;
            if (hero_us.gravity_mode != 0) {
                qzero(&s3);
                moby_add_local_offset(hero_us.body_moby, &s3, 1.0f, 0.0f, 1.0f);
            }
            if (wrench_sweep_test(&hero_us.wrench_line_hand, &hero_us.wrench_line_tip, &hero_us.wrench_line_hand_old, &hero_us.wrench_line_tip_old, hero_us.body_moby, &s0, 5) != 0
                && coll_result_us[0x18 / 4] != 0 && wrench_hit_blocked() == 0 && hero_us.wrench_hit_latch == 0) {
                if (coll_result_us[0x18 / 4] == 0 || (struct Moby *)*(u8 **)&coll_result_us[0x18 / 4]->pclass == 0
                    || ((u8 *)((struct Moby *)*(u8 **)&coll_result_us[0x18 / 4]->pclass))[0x46] != 0x14) {
                    hero_us.wrench_hit_latch = 1;
                    if (hero_us.item_slots[0].item != 0x7F) {
                        moby_play_sound_us(wrench_hit_sound(), 0, m);
                    }
                    wrench_sparks_us(m);
                }
            }
            vec_sub_ab(&s5, &hero_us.wrench_line_tip, &hero_us.wrench_line_hand);
            vec_set_length_us(&s5, &s5, vec_length_us(&s5) - 0.085f);
            vec_add_ab(&s4, &s5, &hero_us.wrench_line_hand);
            rad = 0.35f;
            if (hero_us.state_type == 0xF) {
                rad = 0.7f;
            }
            if (hero_us.state == 0x14) {
                rad = 0.47f;
            }
            if (ball_damage_us(&s4, 0, rad, hero_us.body_moby, &s0) != 0) {
                if ((ball_touched_mobys_us[0] == 0 || *(u8 **)&ball_touched_mobys_us[0]->pclass == 0
                     || ((u8 *)((struct Moby *)*(u8 **)&ball_touched_mobys_us[0]->pclass))[0x46] != 0x12)
                    && wrench_hit_blocked() == 0 && hero_us.wrench_hit_latch == 0) {
                    hero_us.wrench_hit_latch = 1;
                    moby_play_sound_us(wrench_hit_sound(), 0, m);
                    wrench_sparks_us(m);
                }
            }
        }
        break;
    }
    case 10:
    case 11: {
        s32 reached;
        s32 close;
        s32 hit;
        f32 dist;
        f32 k;
        struct WeaponRow *tb;

        if (hero_us.giant_clank != 0) {
            {
                struct WrenchRecord *r;
                s32 n;
                f32 s;
                for (i5 = 0; i5 < 8; i5++) {
                    u32 c;
                    struct WrenchRecord *r;
                    moby_point_position_us(m, rand_int_us(2, 9), &s0);
                    s0.x += rand_range_us(-0.02f, 0.02f);
                    s0.y += rand_range_us(-0.02f, 0.02f);
                    s0.z += rand_range_us(-0.02f, 0.02f);
                    gravity_up(&*(vu0_q *)&m->position, &s1);
                    vec_scale_us(&s1, &s1, rand_range_us(0.4f, 1.0f) * 0.016666668f);
                    if (rand_below_us(4) != 0) {
                        c = rand_int_us(0x40, 0x64) | 0x5F404000;
                    } else {
                        c = (rand_int_us(0x96, 0x64) << 16) | 0x5F002C2C;
                    }
                    r = particle_spawn_sprite_us(&s0, &s1, rand_int_us(0xA, 0xF), c, 1, 0x4F, 0, 58800.0f, 27299.998f, 0.0f, 0);
                    if (r != 0) {
                        r->unk_02 = *particle_type_textures_us[0x16C / 4];
                    }
                }
                gravity_up(&*(vu0_q *)&m->position, &s1);
                vec_scale_us(&s1, &s1, rand_range_us(0.4f, 1.0f) * 0.016666668f);
                s0.x += rand_range_us(-0.02f, 0.02f);
                s0.y += rand_range_us(-0.02f, 0.02f);
                s0.z += rand_range_us(-0.02f, 0.02f);
                n = rand_below_us(5) + 1;
                s = rand_range_us(0.25f, 0.4f) * 210000.0f;
                r = particle_spawn_smoke_us(&s0, n, &s1, rand_int_us(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                if (r != 0) {
                    r->unk_03 = rand_below_us(2) != 0 ? 0x44 : 0x48;
                    r->unk_0A = 3;
                }
            }
            if (hero_us.unk_28CC != 0) {
                {
                    struct WrenchRecord *r;
                    s32 n;
                    f32 s;
                    for (i6 = 0; i6 < 8; i6++) {
                        u32 c;
                        struct WrenchRecord *r;
                        moby_point_position_us(hero_us.unk_28CC, rand_int_us(2, 9), &s2);
                        s2.x += rand_range_us(-0.02f, 0.02f);
                        s2.y += rand_range_us(-0.02f, 0.02f);
                        s2.z += rand_range_us(-0.02f, 0.02f);
                        gravity_up(&*(vu0_q *)&m->position, &s3);
                        vec_scale_us(&s3, &s3, rand_range_us(0.4f, 1.0f) * 0.016666668f);
                        if (rand_below_us(4) != 0) {
                            c = rand_int_us(0x40, 0x64) | 0x5F404000;
                        } else {
                            c = (rand_int_us(0x96, 0x64) << 16) | 0x5F002C2C;
                        }
                        r = particle_spawn_sprite_us(&s2, &s3, rand_int_us(0xA, 0xF), c, 1, 0x4F, 0, 58800.0f, 27299.998f, 0.0f, 0);
                        if (r != 0) {
                            r->unk_02 = *particle_type_textures_us[0x16C / 4];
                        }
                    }
                    gravity_up(&*(vu0_q *)&m->position, &s3);
                    vec_scale_us(&s3, &s3, rand_range_us(0.4f, 1.0f) * 0.016666668f);
                    s2.x += rand_range_us(-0.02f, 0.02f);
                    s2.y += rand_range_us(-0.02f, 0.02f);
                    s2.z += rand_range_us(-0.02f, 0.02f);
                    n = rand_below_us(5) + 1;
                    s = rand_range_us(0.25f, 0.4f) * 210000.0f;
                    r = particle_spawn_smoke_us(&s2, n, &s3, rand_int_us(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                    if (r != 0) {
                        r->unk_03 = rand_below_us(2) != 0 ? 0x44 : 0x48;
                        r->unk_0A = 3;
                    }
                }
            }
        }
        *(u8 **)&m->parent = hero_us.body_moby;
        hero_us.item_slots[0].unk_3C = 2;
        if (m->state == 10) {
            s32 id = hero_us.thrown_wrench_sound;
            Snd80 *e;
            if (id == -1 || (e = &sound_slots_base_us[id], *(u8 **)&e->b[0xDC] != hero_us.body_moby) || e->b[0xD0] == 0) {
                hero_us.thrown_wrench_sound = moby_play_sound_us(0xB, 4, hero_us.body_moby);
            }
        }
        moby_rotate_angles(m, 0.0f, 0.0f, 0.4072435f);
        if (hero_us.wrench_hit_latch != 0 && timer_tick_us(&pv->loop_sound) != 0) {
            hero_us.wrench_hit_latch = 0;
        }
        if (hero_us.gravity_mode == 0) {
            f32 g = raycast_down_height_us(&*(vu0_q *)&m->position, 0, 0, 0.5f);
            f32 y = m->position.z;
            if (y - g < 0.8f) {
                g += 0.55f;
                if (y < g) {
                    approach_float_us(&m->position.z, g, 0.06666667f);
                } else {
                    approach_float_us(&m->position.z, g, 0.016666668f);
                }
            }
        }
        *(vu0_q *)&s0 = *(vu0_q *)&m->position;
        if (m->state == 10) {
            *(vu0_q *)&s1 = hero_carried_us[0];
            vec_scale_us(&s1, &s1, 0.98f);
            vec_add_ba(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &s1);
            vec_set_length_us(&s1, &*(vu0_q *)&pv->prev_key, *(f32 *)&pv->anim_flags);
            vec_add_ab(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &s1);
            *(f32 *)&pv->update += 0.000787037f;
            approach_float_us(&*(f32 *)&pv->anim_flags, 0.0f, *(f32 *)&pv->update);
            if (*(f32 *)&pv->anim_flags == 0.0f) {
                m->state = 11;
            }
        } else {
            reached = 0;
            *(vu0_q *)&s1 = hero_carried_us[0];
            vec_scale_us(&s1, &s1, 0.98f);
            vec_add_ba(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &s1);
            wrench_pickup_sweep(m);
            vec_sub_ab(&s1, (u8 *)hero_carried_us + 0x1090, &*(vu0_q *)&m->position);
            *(f32 *)&pv->update += 0.00025f;
            *(f32 *)&pv->anim_flags += *(f32 *)&pv->update;
            dist = vec_length_us(&s1);
            if (dist / *(f32 *)&pv->anim_flags < 5.0f && m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 5);
            }
            if (dist <= *(f32 *)&pv->anim_flags) {
                *(f32 *)&pv->anim_flags = dist;
                reached = 1;
            }
            vec_set_length_us(&s1, &s1, *(f32 *)&pv->anim_flags);
            vec_add_ab(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &s1);
            if (dist / *(f32 *)&pv->anim_flags < 4.0f && hero_us.anim_loop_frame != -1) {
                s32 id;
                Snd80 *e;
                hero_anim_jump_next_step_us(2);
                hero_us.queued_anim_frame = 0x1A;
                id = hero_us.thrown_wrench_sound;
                if (id != -1 && (e = &sound_slots_base_us[id], *(u8 **)&e->b[0xDC] == hero_us.body_moby) && e->b[0xD0] != 0) {
                    sound_stop_us(id);
                }
                hero_us.thrown_wrench_sound = -1;
            }
            close = 0;
            if (hero_us.state == 0x31 || hero_us.state == 0x65 || dist > 32.0f) {
                close = 1;
            }
            if (reached || close) {
                s32 id;
                Snd80 *e;
                if (!close) {
                    hero_play_sound(5, 0);
                }
                id = hero_us.thrown_wrench_sound;
                if (id != -1 && (e = &sound_slots_base_us[id], *(u8 **)&e->b[0xDC] == hero_us.body_moby) && e->b[0xD0] != 0) {
                    sound_stop_us(id);
                }
                hero_us.thrown_wrench_sound = -1;
                clear_moby_transform_history(&hero_us.unk_1B74[364]);
                hero_us.item_slots[0].thrown = 0;
                m->state = 0;
            }
        }
        hit = 0;
        if (coll_line_us(&s0, &*(vu0_q *)&m->position, 2, 0, 0) != 0 && collision_hit_material_us() != 0) {
            if (coll_result_us[0x18 / 4] == 0 || moby_is_class_500_to_540_us(coll_result_us[0x18 / 4]) == 0) {
                hit = ((s32 *)coll_result_us)[0x1C / 4] != 0;
            }
        }
        if (hit || ((s16 *)pv)[0x3B] != 0) {
            ((s16 *)pv)[0x3B] = 0;
            if (hero_us.wrench_hit_latch == 0) {
                *(s32 *)&pv->loop_sound = 0x1E;
                hero_us.wrench_hit_latch = 1;
                moby_play_sound_us(2, 0, m);
            }
            if (m->state == 10) {
                wrench_sparks_us(m);
                *(f32 *)&pv->anim_flags *= 0.5f;
                m->state = 11;
            }
        }
        k = 1.2f;
        if (m->state == 11) {
            k = -0.37f;
        }
        vec_set_length_us(&s4, &*(vu0_q *)&pv->prev_key, k);
        tb = &weapon_table_l01_us[item_weapon_rows_us[9]];
        {
            f32 dmg = *(f32 *)&*(u8 *)&tb->damage;
            if (hero_us.giant_clank != 0) {
                damage_info_fill(&s1, m, 0x110000, dmg * 50.0f, &s4);
            } else {
                damage_info_fill(&s1, m, 0x10000, dmg, &s4);
            }
        }
        s1.z = 1.0f;
        if (hero_us.gravity_mode != 0) {
            qzero(&s1);
            moby_add_local_offset(hero_us.body_moby, &s1, k, 0.0f, 1.0f);
        }
        ((u8 *)&s1)[0x19] = 1;
        s1.w = 5627.925f;
        ((u16 *)&s1)[0x1A / 2] = (u16)hero_us.wrench_throw_flip + 1;
        ((u8 *)&s1)[0x18] = 0;
        moby_point_position_us(m, 1, &s5);
        if (ball_damage_us(&s5, 0, 0.4f, hero_us.body_moby, &s1) != 0
            || (moby_point_position_us(m, 0, &s5), ball_damage_us(&s5, 0, 0.4f, hero_us.body_moby, &s1) != 0)) {
            if (hero_us.wrench_hit_latch == 0 && coll_result_us[0x18 / 4] != 0
                && (*(u8 **)&coll_result_us[0x18 / 4]->pclass == 0 || ((u8 *)((struct Moby *)*(u8 **)&coll_result_us[0x18 / 4]->pclass))[0x46] != 0x14)) {
                struct Moby *q = moby_damage_record_us(coll_result_us[0x18 / 4]);
                if (q == 0 || *(s16 *)&q->position.w == 0 || (struct Moby *)*(u8 **)&q->position.z != m) {
                    *(vu0_q *)&s7 = *(vu0_q *)&coll_result_us[0x18 / 4]->position.x;
                    math_lerp_vec4_us(&s6, &s5, &s7, 0.5f);
                    wrench_spark_burst_us(&s6, 5);
                    *(s32 *)&pv->loop_sound = 0x1E;
                    hero_us.wrench_hit_latch = 1;
                    moby_play_sound_us(wrench_hit_sound(), 0, m);
                }
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L01_00338088 */
