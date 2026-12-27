#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/hero/wrench_update.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_hero.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/hero_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003386E0 */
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

extern struct Hero hero;
extern vu0_q hero_carried[];
extern Snd80 sound_slots_base[];
extern u8 item_weapon_rows[];
extern u8 wrench_attachment_enabled;
extern s32 game_mode_current;
extern s32 frame_counter;
extern struct Moby *coll_result[];
extern struct Moby *ball_touched_mobys[];
extern u8 *particle_type_textures[];
extern struct WeaponRow weapon_table_l01[];
extern struct HeroMeleeAttackTable hero_melee_attack_table[];
extern void wrench_trail_draw(void);

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern struct Moby *moby_damage_record(struct Moby *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void set_vector_length_xy(void *, void *, f32);
extern f32 vec_length(void *);
extern s32 timer_tick(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern struct Moby *moby_spawn(s32, s32);
extern void moby_remove(struct Moby *);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_cut(struct Moby *, s32, s32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern f32 approach_float(void *, f32, f32);
extern s32 moby_is_class_500_to_540(struct Moby *);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern s32 collision_hit_material(void);
extern void wrench_update_animation(struct Moby *);
extern s32 wrench_hit_sound(void);
extern s32 wrench_hit_blocked(void);
extern void wrench_spark_burst(void *, s32);
extern void wrench_sparks(struct Moby *);
extern void wrench_pickup_sweep(struct Moby *);
extern void wrench_line_shorten(void *);
extern void reticle_marker_add(s32, struct Moby *, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void draw_callback_add(void *, struct Moby *);
extern void damage_info_fill(void *, struct Moby *, s32, f32, void *);
extern void damage_queue_add(struct Moby *, struct Moby *, s32, void *, void *, f32);
extern s32 wrench_sweep_test(void *, void *, void *, void *, void *, void *, s32);
extern s32 moby_is_class_1f6(struct Moby *);
extern void moby_rotate_angles(struct Moby *, f32, f32, f32);
extern void clear_moby_transform_history(void *);
extern void moby_attach_to_joint(void *, struct Moby *, s32, s32);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern void moby_follow_parent(struct Moby *, struct Moby *);
extern struct WrenchRecord *particle_spawn_smoke(void *, s32, void *, u32, s32, f32, f32, f32, f32);
extern struct WrenchRecord *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void gravity_up(void *, void *);
extern s32 anim_frame_crossed(f32);
extern s32 hero_play_sound(s32, s32);
extern void hero_anim_jump_next_step(s32);
extern void hero_raise_along_up(void *, void *, f32);

/*
 * Update of the wrench: it follows the hand, hits what a swing reaches, and flies and comes back
 * when thrown. The wrench object's update (wrench_update, config/names.tsv): the swing's sweep
 * points and hits, the sparks of the jump attack, and the thrown wrench's flight and return.
 */
void wrench_update(struct Moby *wrench) {
    vu0_v4 s0, s1, s2, s3, s4, s5, s6, s7;
    struct Moby *pv;
    s32 i1, i2, i3, i4, i5, i6;

    pv = (struct Moby *)*(u8 **)&wrench->pvar;
    hero.item_slots[0].unk_3C = 0;
    if (hero.item_slots[0].state == 3) {
        return;
    }
    if (wrench_attachment_enabled != 0 && hero.pending == 0 && hero.no_firing == 0) {
        if (game_mode_current != 2 && hero.item_slots[0].item != 0x7F) {
            struct Moby *o = moby_spawn(0x1B82, 0x630);
            hero.pending = (u8 *)o;
            if (o != 0) {
                moby_follow_parent(o, wrench);
            }
        }
    }
    if (hero.giant_clank != 0) {
        if (hero.unk_28CC == 0 && frame_counter != 0) {
            struct Moby *o = moby_spawn(0x47, 0x80);
            hero.unk_28CC = (u8 *)o;
            if (o != 0) {
                moby_follow_parent(o, wrench);
                ((struct Moby *)hero.unk_28CC)->mode_flags |= 0x8000;
                moby_anim_cut((struct Moby *)hero.unk_28CC, 1, 0);
                ((struct Moby *)hero.unk_28CC)->mode_flags |= 2;
                moby_attach_to_joint(hero.body_moby, (struct Moby *)hero.unk_28CC, 0xE, 0);
            }
        } else {
            moby_attach_to_joint(hero.body_moby, (struct Moby *)hero.unk_28CC, 0xE, 0);
        }
    } else if (hero.unk_28CC != 0) {
        moby_remove((struct Moby *)hero.unk_28CC);
        hero.unk_28CC = 0;
    }

    switch (wrench->state) {
    /* State 0: the wrench is in the hero's hand. */
    case 0: {
        s32 can_hit;
        s32 hit;
        f32 yaw;
        f32 d;
        struct HeroMeleeAttackTable *row;
        s32 st;

        *(u8 **)&wrench->parent = hero.body_moby;
        st = hero.state;
        if (st == 1 || st == 0x1D) {
            if (((struct Moby *)hero.body_moby)->mode_flags & 1) {
                reticle_marker_add(0, wrench, 0xFF917267, 0, 0x25, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
        if (hero.giant_clank != 0) {
            s32 st2 = hero.state;

            if (st2 == 0x13 || st2 == 0x20 || st2 == 0x2A || st2 == 0x72 || st2 == 0x14) {
                {
                    struct WrenchRecord *r;
                    s32 n;
                    f32 s;
                    for (i1 = 0; i1 < 6; i1++) {
                        u32 c;
                        struct WrenchRecord *r;
                        moby_point_position(wrench, rand_int(2, 9), &s0);
                        s0.x += rand_range(-0.02f, 0.02f);
                        s0.y += rand_range(-0.02f, 0.02f);
                        s0.z += rand_range(-0.02f, 0.02f);
                        gravity_up(&*(vu0_q *)&wrench->position, &s1);
                        vec_scale(&s1, &s1, rand_range(0.5f, 1.0f) * 0.020000001f);
                        c = rand_int(0x40, 0x64) | 0x5F404000;
                        particle_spawn_sprite(&s0, &s1, (rand_int(2, 5) * 5 + 2) / 6, c, 1, 0x5F, 0, 84000.0f, 42000.0f, 0.0f, 0);
                    }
                    gravity_up(&*(vu0_q *)&wrench->position, &s1);
                    vec_scale(&s1, &s1, rand_range(0.4f, 1.0f) * 0.020000001f);
                    s0.x += rand_range(-0.02f, 0.02f);
                    s0.y += rand_range(-0.02f, 0.02f);
                    s0.z += rand_range(-0.02f, 0.02f);
                    n = rand_below(5) + 1;
                    s = rand_range(0.25f, 0.4f) * 210000.0f;
                    r = particle_spawn_smoke(&s0, n, &s1, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                    if (r != 0) {
                        r->unk_03 = 0x48;
                        r->unk_0A = 2;
                    }
                }
                if (hero.unk_28CC != 0) {
                    {
                        struct WrenchRecord *r;
                        s32 n;
                        f32 s;
                        for (i2 = 0; i2 < 6; i2++) {
                            u32 c;
                            struct WrenchRecord *r;
                            moby_point_position(hero.unk_28CC, rand_int(2, 9), &s2);
                            s2.x += rand_range(-0.02f, 0.02f);
                            s2.y += rand_range(-0.02f, 0.02f);
                            s2.z += rand_range(-0.02f, 0.02f);
                            gravity_up(&*(vu0_q *)&wrench->position, &s3);
                            vec_scale(&s3, &s3, rand_range(0.5f, 1.0f) * 0.020000001f);
                            c = rand_int(0x40, 0x64) | 0x5F404000;
                            particle_spawn_sprite(&s2, &s3, (rand_int(2, 5) * 5 + 2) / 6, c, 1, 0x5F, 0, 84000.0f, 42000.0f, 0.0f, 0);
                        }
                        gravity_up(&*(vu0_q *)&wrench->position, &s3);
                        vec_scale(&s3, &s3, rand_range(0.4f, 1.0f) * 0.020000001f);
                        s2.x += rand_range(-0.02f, 0.02f);
                        s2.y += rand_range(-0.02f, 0.02f);
                        s2.z += rand_range(-0.02f, 0.02f);
                        n = rand_below(5) + 1;
                        s = rand_range(0.25f, 0.4f) * 210000.0f;
                        r = particle_spawn_smoke(&s2, n, &s3, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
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
                        moby_point_position(wrench, rand_int(2, 9), &s0);
                        s0.x += rand_range(-0.02f, 0.02f);
                        s0.y += rand_range(-0.02f, 0.02f);
                        s0.z += rand_range(-0.02f, 0.02f);
                        gravity_up(&*(vu0_q *)&wrench->position, &s1);
                        vec_scale(&s1, &s1, rand_range(0.4f, 1.0f) * 0.020000001f);
                        if (rand_below(4) != 0) {
                            c = rand_int(0x40, 0x64) | 0x5F404000;
                        } else {
                            /* BUG: the limits are the wrong way round, so this gives 150 to 198;
                               4 times in this function. */
                            c = (rand_int(0x96, 0x64) << 16) | 0x5F002C2C;
                        }
                        r = particle_spawn_sprite(&s0, &s1, (rand_int(0xA, 0xF) * 5 + 2) / 6, c, 1, 0x4F, 0, 58800.0f, 27299.998f, 0.0f, 0);
                        if (r != 0) {
                            r->unk_02 = *particle_type_textures[0x16C / 4];
                        }
                    }
                    gravity_up(&*(vu0_q *)&wrench->position, &s1);
                    vec_scale(&s1, &s1, rand_range(0.4f, 1.0f) * 0.020000001f);
                    s0.x += rand_range(-0.02f, 0.02f);
                    s0.y += rand_range(-0.02f, 0.02f);
                    s0.z += rand_range(-0.02f, 0.02f);
                    n = rand_below(5) + 1;
                    s = rand_range(0.25f, 0.4f) * 210000.0f;
                    r = particle_spawn_smoke(&s0, n, &s1, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                    if (r != 0) {
                        r->unk_03 = rand_below(2) != 0 ? 0x44 : 0x48;
                        r->unk_0A = 2;
                    }
                }
                if (hero.unk_28CC != 0) {
                    {
                        struct WrenchRecord *r;
                        s32 n;
                        f32 s;
                        for (i4 = 0; i4 < 8; i4++) {
                            u32 c;
                            struct WrenchRecord *r;
                            moby_point_position(hero.unk_28CC, rand_int(2, 9), &s2);
                            s2.x += rand_range(-0.02f, 0.02f);
                            s2.y += rand_range(-0.02f, 0.02f);
                            s2.z += rand_range(-0.02f, 0.02f);
                            gravity_up(&*(vu0_q *)&wrench->position, &s3);
                            vec_scale(&s3, &s3, rand_range(0.4f, 1.0f) * 0.020000001f);
                            if (rand_below(4) != 0) {
                                c = rand_int(0x40, 0x64) | 0x5F404000;
                            } else {
                                c = (rand_int(0x96, 0x64) << 16) | 0x5F002C2C;
                            }
                            r = particle_spawn_sprite(&s2, &s3, (rand_int(0xA, 0xF) * 5 + 2) / 6, c, 1, 0x4F, 0, 58800.0f, 27299.998f, 0.0f, 0);
                            if (r != 0) {
                                r->unk_02 = *particle_type_textures[0x16C / 4];
                            }
                        }
                        gravity_up(&*(vu0_q *)&wrench->position, &s3);
                        vec_scale(&s3, &s3, rand_range(0.4f, 1.0f) * 0.020000001f);
                        s2.x += rand_range(-0.02f, 0.02f);
                        s2.y += rand_range(-0.02f, 0.02f);
                        s2.z += rand_range(-0.02f, 0.02f);
                        n = rand_below(5) + 1;
                        s = rand_range(0.25f, 0.4f) * 210000.0f;
                        r = particle_spawn_smoke(&s2, n, &s3, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                        if (r != 0) {
                            r->unk_03 = rand_below(2) != 0 ? 0x44 : 0x48;
                            r->unk_0A = 2;
                        }
                    }
                }
            }
        }
        if (pv != 0 && pv->height_min != 0.0f) {
            draw_callback_add(wrench_trail_draw, wrench);
        }
        *(u32 *)&wrench->glow_color = 0x80909090;
        wrench->mode_flags |= 0x10;
        st = wrench->cur_seq;
        switch ((u8)st) {
        case 0:
            break;
        case 0xE:
            if (wrench->anim_flags & 2) {
                moby_anim_blend(wrench, 1, 0, 4);
            }
            return;
        default:
            if (hero.unk_25EF != 0) {
                if ((u8)(st - 0xF) >= 2) {
                    moby_anim_blend(wrench, 0xF, 0, 3);
                } else if ((wrench->anim_flags & 2) && (u8)st == 0xF) {
                    moby_anim_blend(wrench, 0x10, 0, 4);
                }
                return;
            }
            if ((u8)(st - 0xF) < 2) {
                moby_anim_blend(wrench, 0xE, 0, 2);
                return;
            }
            break;
        }
        if (((wrench->anim_flags & 2) || wrench->cur_seq == 6) && hero.state != 0x37
            && hero.state_type != 0x22 && wrench->cur_seq != 1) {
            moby_anim_blend(wrench, 1, 0, 4);
        }
        wrench_update_animation(wrench);
        {
            s32 hs = hero.state;
            if (hs != 0x13 && hs != 0x20 && hs != 0x2A && hs != 0x72 && hs != 0x14) {
                if (wrench->cur_seq >= 3) {
                    if (wrench->cur_seq < 6) {
                        moby_anim_blend(wrench, 1, 0, 3);
                    }
                }
            }
        }
        {
            struct Moby *o = (struct Moby *)hero.body_moby;
            if (o->cur_seq != o->prev_seq || o->cur_key - o->prev_key >= 3) {
                ((u16 *)pv)[0x3A]++;
            }
        }
        wrench->anim_speed = hero.anim_rate;
        row = &hero_melee_attack_table[hero.attack_record];
        if (hero.state_type != 6 && hero.state != 0x2A) {
            return;
        }
        can_hit = 1;
        if (hero.anim_changing != 0 || hero.anim_frame < (f32)row->unk_1C
            || (f32)row->unk_20 < hero.anim_frame) {
            can_hit = 0;
        }
        hit = 0;
        if (*(s16 *)&pv->bangles != *(s16 *)&pv->height_max) {
            u8 a = ((struct Moby *)hero.body_moby)->prev_seq;
            if (a == ((struct Moby *)hero.body_moby)->cur_seq) {
                if (a == 0x17) {
                    s32 x = 0.0f <= hero.anim_frame;
                    hit = x;
                } else if (a == 0x18) {
                    s32 x = 0.0f <= hero.anim_frame;
                    hit = x;
                } else if (a == 0x19) {
                    s32 x = 12.0f <= hero.anim_frame;
                    hit = x;
                } else if (a == 0x28) {
                    s32 x = 23.0f <= hero.anim_frame;
                    hit = x;
                }
            }
        }
        if (hit) {
            pv->height_min = 1.0f;
            *(s16 *)&pv->bangles = *(s16 *)&pv->height_max;
        }
        d = 0.0f;
        ((HeroChangeStateHolostarClankHero *)&(*(struct Hero *)&hero))->q[0xB70 / 16] = *(vu0_q *)&hero.wrench_line_tip;
        *(vu0_q *)&hero.wrench_line_hand_old = *(vu0_q *)&hero.wrench_line_hand;
        yaw = hero.rot.z;
        moby_point_position(wrench, 1, &hero.wrench_line_tip);
        moby_point_position(hero.body_moby, 0, &hero.wrench_line_hand);
        if (hero.state == 0x13 || hero.state == 0x72 || hero.state == 0x2A) {
            yaw = fast_atan2(hero.wrench_line_tip.x - hero.pos.x, hero.wrench_line_tip.y - hero.pos.y);
            {
                if (hero_melee_attack_table[hero.attack_record].state == 1) {
                    yaw = angle_add(yaw, -1.5707964f);
                } else {
                    yaw = angle_add(yaw, 1.5707964f);
                }
            }
        }
        {
            s32 hs;

            vec_sub_ab(&s0, &hero.wrench_line_tip, &hero.wrench_line_hand);
            vec_set_length(&s0, &s0, vec_length(&s0) + 0.17f);
            if (hero.state_type != 0xF && (hs = hero.state) != 0x72 && hs != 0x14) {
                d = angle_between(hero.rot.z, fast_atan2(hero.wrench_line_tip.x - hero.pos.x, hero.wrench_line_tip.y - hero.pos.y));
                if (d > 1.5707964f) {
                    can_hit = 0;
                }
                wrench_line_shorten(&s0);
            }
            vec_add_ba(&hero.wrench_line_tip, &hero.wrench_line_hand, &s0);
        }
        if (hero.state != 0x2A && hero.state != 0x72 && d < 1.2217305f
            && hero.state_timer >= 9) {
            f32 ang;

            *(vu0_q *)&s0 = *(vu0_q *)&hero.pos;
            s0.z += 0.5f;
            ang = fast_atan2(hero.wrench_line_tip.x - hero.pos.x, hero.wrench_line_tip.y - hero.pos.y);
            *(vu0_q *)&s1 = *(vu0_q *)&hero.pos;
            s1.z += 0.5f;
            s2.x = fast_cos(ang) * 1.4f;
            s2.y = fast_sin(ang) * 1.4f;
            s2.z = 0.0f;
            wrench_line_shorten(&s2);
            vec_add_ab(&s1, &s1, &s2);
            if (hero.wrench_hit_latch == 0 && coll_line(&s0, &s1, 2, 0, 0) != 0 && collision_hit_material() != 0
                && (coll_result[0x18 / 4] == 0 || moby_is_class_1f6(coll_result[0x18 / 4]) != 0)) {
                hero.wrench_hit_latch = 1;
                if (hero.item_slots[0].item != 0x7F) {
                    moby_play_sound(2, 0, wrench);
                }
                wrench_sparks(wrench);
                if (coll_result[0x18 / 4] != 0) {
                    if (hero.gravity_mode == 0) {
                        s3.x = fast_cos(yaw);
                        s3.y = fast_sin(yaw);
                        s3.z = 0.0f;
                    } else {
                        *(vu0_q *)&s3 = *(vu0_q *)&hero.facing_dir;
                    }
                    damage_queue_add(coll_result[0x18 / 4], wrench, 0x10000, &coll_result[0x20 / 4], &s3, 1.0f);
                }
            }
        }
        if (hero.state == 0x14 && anim_frame_crossed(27.0f) != 0) {

            if (hero.item_slots[0].item != 0x7F) {
                moby_play_sound(2, 0, wrench);
            }
            *(vu0_q *)&s0 = *(vu0_q *)&hero.wrench_line_tip;
            *(vu0_q *)&s1 = *(vu0_q *)&hero.wrench_line_tip;
            hero_raise_along_up(&s0, &s0, 0.7f);
            hero_raise_along_up(&s1, &s1, -0.9f);
            if (coll_line(&s0, &s1, 2, 0, 0) != 0) {
                wrench_sparks(wrench);
            }
        }
        if (!can_hit) {
            return;
        }
        {
            f32 radius;
            f32 k;
            struct WeaponRow *weapon_row = &weapon_table_l01[item_weapon_rows[9]];
            f32 damage;

            k = 1.0f;
            damage = *(f32 *)&*(u8 *)&weapon_row->damage;
            if (hero.state == 0x14) {
                damage = *(f32 *)&*(u8 *)&weapon_row->damage_more;
                k = 1.55f;
            }
            if (hero.giant_clank != 0) {
                damage *= 50.0f;
            }
            s3.x = fast_cos(yaw);
            s3.y = fast_sin(yaw);
            s3.z = 0.0f;
            if (hero.giant_clank != 0) {
                damage_info_fill(&s0, wrench, 0x110000, damage, &s3);
            } else {
                damage_info_fill(&s0, wrench, 0x10000, damage, &s3);
            }
            set_vector_length_xy(&s0, &s0, k);
            s0.w = 5627.925f;
            ((u8 *)&s0)[0x19] = 1;
            ((u16 *)&s0)[0x1A / 2] = *(u16 *)&wrench->oclass;
            s0.z = 1.0f;
            ((u8 *)&s0)[0x18] = 0;
            if (hero.gravity_mode != 0) {
                qzero(&s3);
                moby_add_local_offset(hero.body_moby, &s3, 1.0f, 0.0f, 1.0f);
            }
            if (wrench_sweep_test(&hero.wrench_line_hand, &hero.wrench_line_tip, &hero.wrench_line_hand_old, &hero.wrench_line_tip_old, hero.body_moby, &s0, 5) != 0
                && coll_result[0x18 / 4] != 0 && wrench_hit_blocked() == 0 && hero.wrench_hit_latch == 0) {
                if (coll_result[0x18 / 4] == 0 || (struct Moby *)*(u8 **)&coll_result[0x18 / 4]->pclass == 0
                    || ((u8 *)((struct Moby *)*(u8 **)&coll_result[0x18 / 4]->pclass))[0x46] != 0x14) {
                    hero.wrench_hit_latch = 1;
                    if (hero.item_slots[0].item != 0x7F) {
                        moby_play_sound(wrench_hit_sound(), 0, wrench);
                    }
                    wrench_sparks(wrench);
                }
            }
            vec_sub_ab(&s5, &hero.wrench_line_tip, &hero.wrench_line_hand);
            vec_set_length(&s5, &s5, vec_length(&s5) - 0.085f);
            vec_add_ab(&s4, &s5, &hero.wrench_line_hand);
            radius = 0.35f;
            if (hero.state_type == 0xF) {
                radius = 0.7f;
            }
            if (hero.state == 0x14) {
                radius = 0.47f;
            }
            if (ball_damage(&s4, 0, radius, hero.body_moby, &s0) != 0) {
                if ((ball_touched_mobys[0] == 0 || *(u8 **)&ball_touched_mobys[0]->pclass == 0
                     || ((u8 *)((struct Moby *)*(u8 **)&ball_touched_mobys[0]->pclass))[0x46] != 0x12)
                    && wrench_hit_blocked() == 0 && hero.wrench_hit_latch == 0) {
                    hero.wrench_hit_latch = 1;
                    moby_play_sound(wrench_hit_sound(), 0, wrench);
                    wrench_sparks(wrench);
                }
            }
        }
        break;
    }
    /* States 10 and 11: thrown, flying out and returning. */
    case 10:
    case 11: {
        s32 reached;
        s32 close;
        s32 hit;
        f32 dist;
        f32 k;
        struct WeaponRow *weapon_row;

        if (hero.giant_clank != 0) {
            {
                struct WrenchRecord *r;
                s32 n;
                f32 s;
                for (i5 = 0; i5 < 8; i5++) {
                    u32 c;
                    struct WrenchRecord *r;
                    moby_point_position(wrench, rand_int(2, 9), &s0);
                    s0.x += rand_range(-0.02f, 0.02f);
                    s0.y += rand_range(-0.02f, 0.02f);
                    s0.z += rand_range(-0.02f, 0.02f);
                    gravity_up(&*(vu0_q *)&wrench->position, &s1);
                    vec_scale(&s1, &s1, rand_range(0.4f, 1.0f) * 0.020000001f);
                    if (rand_below(4) != 0) {
                        c = rand_int(0x40, 0x64) | 0x5F404000;
                    } else {
                        c = (rand_int(0x96, 0x64) << 16) | 0x5F002C2C;
                    }
                    r = particle_spawn_sprite(&s0, &s1, (rand_int(0xA, 0xF) * 5 + 2) / 6, c, 1, 0x4F, 0, 58800.0f, 27299.998f, 0.0f, 0);
                    if (r != 0) {
                        r->unk_02 = *particle_type_textures[0x16C / 4];
                    }
                }
                gravity_up(&*(vu0_q *)&wrench->position, &s1);
                vec_scale(&s1, &s1, rand_range(0.4f, 1.0f) * 0.020000001f);
                s0.x += rand_range(-0.02f, 0.02f);
                s0.y += rand_range(-0.02f, 0.02f);
                s0.z += rand_range(-0.02f, 0.02f);
                n = rand_below(5) + 1;
                s = rand_range(0.25f, 0.4f) * 210000.0f;
                r = particle_spawn_smoke(&s0, n, &s1, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                if (r != 0) {
                    r->unk_03 = rand_below(2) != 0 ? 0x44 : 0x48;
                    r->unk_0A = 2;
                }
            }
            if (hero.unk_28CC != 0) {
                {
                    struct WrenchRecord *r;
                    s32 n;
                    f32 s;
                    for (i6 = 0; i6 < 8; i6++) {
                        u32 c;
                        struct WrenchRecord *r;
                        moby_point_position(hero.unk_28CC, rand_int(2, 9), &s2);
                        s2.x += rand_range(-0.02f, 0.02f);
                        s2.y += rand_range(-0.02f, 0.02f);
                        s2.z += rand_range(-0.02f, 0.02f);
                        gravity_up(&*(vu0_q *)&wrench->position, &s3);
                        vec_scale(&s3, &s3, rand_range(0.4f, 1.0f) * 0.020000001f);
                        if (rand_below(4) != 0) {
                            c = rand_int(0x40, 0x64) | 0x5F404000;
                        } else {
                            c = (rand_int(0x96, 0x64) << 16) | 0x5F002C2C;
                        }
                        r = particle_spawn_sprite(&s2, &s3, (rand_int(0xA, 0xF) * 5 + 2) / 6, c, 1, 0x4F, 0, 58800.0f, 27299.998f, 0.0f, 0);
                        if (r != 0) {
                            r->unk_02 = *particle_type_textures[0x16C / 4];
                        }
                    }
                    gravity_up(&*(vu0_q *)&wrench->position, &s3);
                    vec_scale(&s3, &s3, rand_range(0.4f, 1.0f) * 0.020000001f);
                    s2.x += rand_range(-0.02f, 0.02f);
                    s2.y += rand_range(-0.02f, 0.02f);
                    s2.z += rand_range(-0.02f, 0.02f);
                    n = rand_below(5) + 1;
                    s = rand_range(0.25f, 0.4f) * 210000.0f;
                    r = particle_spawn_smoke(&s2, n, &s3, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                    if (r != 0) {
                        r->unk_03 = rand_below(2) != 0 ? 0x44 : 0x48;
                        r->unk_0A = 2;
                    }
                }
            }
        }
        *(u8 **)&wrench->parent = hero.body_moby;
        hero.item_slots[0].unk_3C = 2;
        if (wrench->state == 10) {
            s32 id = hero.thrown_wrench_sound;
            Snd80 *e;
            if (id == -1 || (e = &sound_slots_base[id], *(u8 **)&e->b[0xDC] != hero.body_moby) || e->b[0xD0] == 0) {
                hero.thrown_wrench_sound = moby_play_sound(0xB, 4, hero.body_moby);
            }
        }
        moby_rotate_angles(wrench, 0.0f, 0.0f, 0.48869219f);
        if (hero.wrench_hit_latch != 0 && timer_tick(&pv->loop_sound) != 0) {
            hero.wrench_hit_latch = 0;
        }
        if (hero.gravity_mode == 0) {
            f32 g = raycast_down_height_front(&*(vu0_q *)&wrench->position, 0, 0, 0.5f);
            f32 y = wrench->position.z;
            if (y - g < 0.8f) {
                g += 0.55f;
                if (y < g) {
                    approach_float(&wrench->position.z, g, 0.080000006f);
                } else {
                    approach_float(&wrench->position.z, g, 0.020000001f);
                }
            }
        }
        *(vu0_q *)&s0 = *(vu0_q *)&wrench->position;
        if (wrench->state == 10) {
            *(vu0_q *)&s1 = hero_carried[0];
            vec_scale(&s1, &s1, 0.98f);
            vec_add_ba(&*(vu0_q *)&wrench->position, &*(vu0_q *)&wrench->position, &s1);
            vec_set_length(&s1, &*(vu0_q *)&pv->prev_key, *(f32 *)&pv->anim_flags);
            vec_add_ab(&*(vu0_q *)&wrench->position, &*(vu0_q *)&wrench->position, &s1);
            *(f32 *)&pv->update += 0.00136f;
            approach_float(&*(f32 *)&pv->anim_flags, 0.0f, *(f32 *)&pv->update);
            if (*(f32 *)&pv->anim_flags == 0.0f) {
                wrench->state = 11;
            }
        } else {
            reached = 0;
            *(vu0_q *)&s1 = hero_carried[0];
            vec_scale(&s1, &s1, 0.98f);
            vec_add_ba(&*(vu0_q *)&wrench->position, &*(vu0_q *)&wrench->position, &s1);
            wrench_pickup_sweep(wrench);
            vec_sub_ab(&s1, (u8 *)hero_carried + 0x1090, &*(vu0_q *)&wrench->position);
            *(f32 *)&pv->update += 0.00036f;
            *(f32 *)&pv->anim_flags += *(f32 *)&pv->update;
            dist = vec_length(&s1);
            if (dist / *(f32 *)&pv->anim_flags < 4.0f && wrench->cur_seq != 1) {
                moby_anim_blend(wrench, 1, 0, 4);
            }
            if (dist <= *(f32 *)&pv->anim_flags) {
                *(f32 *)&pv->anim_flags = dist;
                reached = 1;
            }
            vec_set_length(&s1, &s1, *(f32 *)&pv->anim_flags);
            vec_add_ab(&*(vu0_q *)&wrench->position, &*(vu0_q *)&wrench->position, &s1);
            if (dist / *(f32 *)&pv->anim_flags < 3.0f && hero.anim_loop_frame != -1) {
                s32 id;
                Snd80 *e;
                hero_anim_jump_next_step(2);
                hero.queued_anim_frame = 0x1A;
                id = hero.thrown_wrench_sound;
                if (id != -1 && (e = &sound_slots_base[id], *(u8 **)&e->b[0xDC] == hero.body_moby) && e->b[0xD0] != 0) {
                    sound_stop(id);
                }
                hero.thrown_wrench_sound = -1;
            }
            close = 0;
            if (hero.state == 0x31 || hero.state == 0x65 || dist > 32.0f) {
                close = 1;
            }
            if (reached || close) {
                s32 id;
                Snd80 *e;
                if (!close) {
                    hero_play_sound(5, 0);
                }
                id = hero.thrown_wrench_sound;
                if (id != -1 && (e = &sound_slots_base[id], *(u8 **)&e->b[0xDC] == hero.body_moby) && e->b[0xD0] != 0) {
                    sound_stop(id);
                }
                hero.thrown_wrench_sound = -1;
                clear_moby_transform_history(&hero.unk_1B74[364]);
                hero.item_slots[0].thrown = 0;
                wrench->state = 0;
            }
        }
        hit = 0;
        if (coll_line(&s0, &*(vu0_q *)&wrench->position, 2, 0, 0) != 0 && collision_hit_material() != 0) {
            if (coll_result[0x18 / 4] == 0 || moby_is_class_500_to_540(coll_result[0x18 / 4]) == 0) {
                hit = ((s32 *)coll_result)[0x1C / 4] != 0;
            }
        }
        if (hit || ((s16 *)pv)[0x3B] != 0) {
            ((s16 *)pv)[0x3B] = 0;
            if (hero.wrench_hit_latch == 0) {
                *(s32 *)&pv->loop_sound = 0x19;
                hero.wrench_hit_latch = 1;
                moby_play_sound(2, 0, wrench);
            }
            if (wrench->state == 10) {
                wrench_sparks(wrench);
                *(f32 *)&pv->anim_flags *= 0.5f;
                wrench->state = 11;
            }
        }
        k = 1.2f;
        if (wrench->state == 11) {
            k = -0.37f;
        }
        vec_set_length(&s4, &*(vu0_q *)&pv->prev_key, k);
        weapon_row = &weapon_table_l01[item_weapon_rows[9]];
        {
            f32 damage = *(f32 *)&*(u8 *)&weapon_row->damage;
            if (hero.giant_clank != 0) {
                damage_info_fill(&s1, wrench, 0x110000, damage * 50.0f, &s4);
            } else {
                damage_info_fill(&s1, wrench, 0x10000, damage, &s4);
            }
        }
        s1.z = 1.0f;
        if (hero.gravity_mode != 0) {
            qzero(&s1);
            moby_add_local_offset(hero.body_moby, &s1, k, 0.0f, 1.0f);
        }
        ((u8 *)&s1)[0x19] = 1;
        s1.w = 5627.925f;
        ((u16 *)&s1)[0x1A / 2] = (u16)hero.wrench_throw_flip + 1;
        ((u8 *)&s1)[0x18] = 0;
        moby_point_position(wrench, 1, &s5);
        if (ball_damage(&s5, 0, 0.4f, hero.body_moby, &s1) != 0
            || (moby_point_position(wrench, 0, &s5), ball_damage(&s5, 0, 0.4f, hero.body_moby, &s1) != 0)) {
            if (hero.wrench_hit_latch == 0 && coll_result[0x18 / 4] != 0
                && (*(u8 **)&coll_result[0x18 / 4]->pclass == 0 || ((u8 *)((struct Moby *)*(u8 **)&coll_result[0x18 / 4]->pclass))[0x46] != 0x14)) {
                struct Moby *q = moby_damage_record(coll_result[0x18 / 4]);
                if (q == 0 || *(s16 *)&q->position.w == 0 || (struct Moby *)*(u8 **)&q->position.z != wrench) {
                    *(vu0_q *)&s7 = *(vu0_q *)&coll_result[0x18 / 4]->position.x;
                    math_lerp_vec4(&s6, &s5, &s7, 0.5f);
                    wrench_spark_burst(&s6, 5);
                    *(s32 *)&pv->loop_sound = 0x19;
                    hero.wrench_hit_latch = 1;
                    moby_play_sound(wrench_hit_sound(), 0, wrench);
                }
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L01_003386E0 */
