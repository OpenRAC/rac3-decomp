#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_weapons_records.h"
#include "structs/weapons_types.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/moby.h"

typedef struct M_003AEE90 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 pad30[0x12];
    u8 anim;
    u8 anim2;
    u8 pad44[0x1C];
    u8 anim_flags;
    u8 pad61[7];
    struct LureFollowerVars *pv;
    u8 pad6C[0x2A];
    u16 state_time;
    s32 collision;
    u8 pad9C[0x5C];
    f32 angle;
} __attribute__((aligned(16))) M_003AEE90;
typedef struct LureFollowerVars {
    /* 0x00 */ u8 pad0[0x61];
    /* 0x61 */ u8 knocked_back;
    /* 0x62 */ u8 pad62[0xE];
    /* 0x070 */ struct WalkerRecord walker;
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ struct TargetInfo target_info;
    /* 0x240 */ vu0_v4 look_target;
    /* 0x250 */ u8 pad250[0x160];
    /* 0x3B0 */ s32 idle_timer;
    /* 0x3B4 */ s32 chase_frames;
    /* 0x3B8 */ s16 unk_3B8;
    /* 0x3BA */ s16 lured;
    /* 0x3BC */ M_003AEE90 *body_moby;
    /* 0x3C0 */ s32 blocking_groups[4];
    /* 0x3D0 */ u8 pad3D0[8];
    /* 0x3D8 */ s32 unk_3D8;
    /* 0x3DC */ f32 closest_distance;
    /* 0x3E0 */ u8 pad3E0[0x100];
    /* 0x4E0 */ f32 notice_radius;
    /* 0x4E4 */ s32 path_point;
    /* 0x4E8 */ M_003AEE90 *path_moby;
    /* 0x4EC */ s32 on_path;
    /* 0x4F0 */ s32 path_forward;
    /* 0x4F4 */ s32 path_group;
    /* 0x4F8 */ f32 target_yaw;
    /* 0x4FC */ M_003AEE90 *held_object;
    /* 0x500 */ s32 moby_group;
    /* 0x504 */ s32 unk_504;
    /* 0x508 */ s32 stun_timer;
    /* 0x50C */ s32 unk_50C;
    /* 0x510 */ u8 pad510[4];
    /* 0x514 */ f32 unk_514;
    /* 0x518 */ f32 unk_518;
    /* 0x51C */ u8 unk_51C[0x14];
    /* 0x530 */ u8 unk_530[0x10];
    /* 0x540 */ vu0_v4 jump_start;
    /* 0x550 */ vu0_v4 goal;
} LureFollowerVars;

/* localdecomp:start func_L10_003ACF48 */
#include "vu0.h"


extern u8 hero_us[];
extern s32 level_frame_count_starport_us;
__asm__(".extern D_L10_001DEEC0, 16");
extern s32 lure_follower_hero_noticed_us;
__asm__(".extern D_L10_001DBE14, 16");
extern s32 lure_follower_notice_count_us;
__asm__(".extern D_L10_001DE5B4, 4");
extern s32 moby_group_count_starport_us;
__asm__(".extern D_L10_001DF358, 4");
extern s32 D_L10_001DF358_003ACF48;
__asm__(".extern D_L10_001DF358_003ACF48, 16");
extern u8 *moby_array_base_starport_us;
__asm__(".extern D_L10_001DF31C, 16");
extern s32 coll_line_hit_moby_starport_us[];
extern s32 hero_moby[];
extern s16 *moby_groups_starport_us[];
extern struct LevelSplines *level_splines_us[];

extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 timer_tick_us(s32 *);
extern f32 vec_length_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_remove_us(void *);
extern void moby_anim_blend_us(M_003AEE90 *, s32, s32, s32);
extern f32 raycast_down_height_us(f32, void *, s32, s32);
extern f32 lerp_us(f32, f32, f32);
extern s32 coll_line_us(void *, void *, s32, M_003AEE90 *, s32);
extern f32 dist2_xy(void *, void *);
extern f32 moby_anim_frame_number(M_003AEE90 *);
extern void moby_set_state(M_003AEE90 *, s32, s32);
extern s32 level_chunk_is_current_at(void *);
extern void moby_attach_to_joint(M_003AEE90 *, M_003AEE90 *, s32, s32);
extern s32 enemy_knockback_update(M_003AEE90 *, void *);
extern s32 moby_state_entered(M_003AEE90 *);
extern s32 walker_step_facing_point(M_003AEE90 *, void *);
extern s32 walker_step_in_place(M_003AEE90 *);
extern s32 walker_step_in_place_yaw(f32, M_003AEE90 *);
extern void walker_move_by(M_003AEE90 *, void *);
extern s32 walker_turn_towards(f32, M_003AEE90 *);
extern void walker_set_params(f32, f32, f32, f32, M_003AEE90 *);
extern void moby_reenter_state(void *);
extern void lure_follower_upkeep(M_003AEE90 *);
extern void bait_creature_goal_update(M_003AEE90 *);
extern void bait_creature_step_measure();
extern s32 nav_next_point(M_003AEE90 *, s32, void *, void *, void *, s32);


#define HERO_003AEE90 (hero_us + 0x80)
#define P1A50_003AEE90 (*(M_003AEE90 **)&((struct Hero *)g)->charge_shot_moby)

/*
 * Per-frame update of a walking creature that reacts to the hero and to the object the hero has
 * (probably bait): it idles, notices the hero, walks to a goal point or along a path, jumps on and
 * off that path, takes and consumes the object, and recovers from knockback. Runs only while the
 * moby is in the current level chunk.
 */
void lure_follower_update_us(struct Moby *m) {
    LureFollowerVars *p;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;


    if (level_chunk_is_current_at(&m->position) == 0) {
        return;
    }
    p = m->pvar;
    lure_follower_upkeep(m);
    switch (m->state) {
    case 1:
        if (moby_state_entered(m) != 0) {
            moby_anim_blend_us(m, p->on_path ? 7 : 8, 0, 10);
            p->idle_timer = rand_range_us(5.0f, 15.0f) * 60.0f;
        }
        if (timer_tick_us(&p->idle_timer) != 0) {
            s32 x;
            if (rand_int_us(0, 8) == 0) {
                x = p->on_path ? 10 : 6;
            } else {
                x = p->on_path ? 9 : 4;
            }
            if (m->cur_seq != x) {
                moby_anim_blend_us(m, x, 0, 10);
            }
            p->idle_timer = rand_range_us(5.0f, 15.0f) * 60.0f;
        }
        if (m->anim_flags & 2) {
            moby_anim_blend_us(m, p->on_path ? 7 : 8, 0, 10);
        }
        walker_step_in_place(m);
        if (level_frame_count_starport_us % 30 == 0) {
            if (dist2_xy(HERO_003AEE90, &m->position) < p->notice_radius * p->notice_radius) {
                struct LureFollowerRecord *h = HERO_003AEE90 - 0x80;
                p->body_moby = h->body_moby;
                p->target_yaw = fast_atan2_us(h->unk_80 - m->position.x, h->unk_84 - m->position.y);
                lure_follower_hero_noticed_us = 1;
                lure_follower_notice_count_us++;
                moby_set_state(m, 2, -1);
            }
        }
        if (p->knocked_back != 0) {
            moby_set_state(m, 9, 3);
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            moby_anim_blend_us(m, p->on_path ? 7 : 8, 0, 10);
            p->idle_timer = rand_range_us(5.0f, 15.0f) * 60.0f;
        }
        if (timer_tick_us(&p->idle_timer) != 0) {
            s32 x;
            if (rand_int_us(0, 8) == 0) {
                x = p->on_path ? 10 : 6;
            } else {
                x = p->on_path ? 9 : 4;
            }
            if (m->cur_seq != x) {
                moby_anim_blend_us(m, x, 0, 10);
            }
            p->idle_timer = rand_range_us(5.0f, 15.0f) * 60.0f;
        }
        if (m->anim_flags & 2) {
            moby_anim_blend_us(m, p->on_path ? 7 : 8, 0, 10);
        }
        if (angle_between_us(m->rotation.z, p->target_yaw) > DEG_TO_RAD(20.0f)) {
            a.x = fast_cos_us(p->target_yaw) * 4.0f;
            a.y = fast_sin_us(p->target_yaw) * 4.0f;
            a.z = 0.0f;
            vec_add_ba(&a, &a, &m->position);
            p->look_target = a;
            if (m->cur_seq != 0x10) {
                moby_anim_blend_us(m, 0x10, 0, 10);
            }
        } else if (m->cur_seq != 8) {
            moby_anim_blend_us(m, 8, 0, 10);
        }
        walker_step_in_place_yaw(p->target_yaw, m);
        bait_creature_goal_update(m);
        if ((p->unk_3B8 != 0 && dist2_xy(&m->position, &p->goal) > 0.040000003f) || p->lured != 0) {
            moby_set_state(m, 4, 2);
        }
        if (p->knocked_back != 0) {
            moby_set_state(m, 9, 3);
        }
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            if (p->on_path != 0) {
                moby_set_state(m, 2, 1);
                return;
            }
            {
            u8 *g = hero_us;
            if (P1A50_003AEE90 != 0) {
                moby_reenter_state(P1A50_003AEE90);
                P1A50_003AEE90 = 0;
                p->unk_3D8 = 0;
                p->lured = 0;
            }
            }
            p->idle_timer = 0;
        }
        if (timer_tick_us(&p->idle_timer) != 0) {
            if (m->cur_seq != 0xB) {
                moby_anim_blend_us(m, 0xB, 0, 10);
            }
            p->idle_timer = rand_range_us(5.0f, 15.0f) * 60.0f;
        }
        if ((m->anim_flags & 2) && m->cur_seq != 8) {
            moby_anim_blend_us(m, 8, 0, 10);
        }
        walker_step_in_place_yaw(p->target_yaw, m);
        bait_creature_goal_update(m);
        if (p->lured != 0) {
            moby_set_state(m, 4, 2);
        } else if (m->cur_seq == 8 && level_frame_count_starport_us % 30 == 0) {
            p->target_yaw = fast_atan2_us(p->goal.x - m->position.x, p->goal.y - m->position.y);
            if (dist2_xy(&m->position, &p->goal) < 64.0f) {
                a = m->position;
                a.z += 0.5f;
                b = p->goal;
                b.z += 0.5f;
                if (coll_line_us(&a, &b, 0, m, 0) == 0 || coll_line_hit_moby_starport_us[0] == hero_moby[0]) {
                    moby_set_state(m, 4, 2);
                }
            }
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 5) {
                moby_anim_blend_us(m, 5, 0, 10);
            }
            {
            u8 *g = hero_us;
            p->target_yaw = fast_atan2_us(P1A50_003AEE90->pos.x - m->position.x, P1A50_003AEE90->pos.y - m->position.y);
            p->held_object = P1A50_003AEE90;
            P1A50_003AEE90 = 0;
            p->unk_3D8 = 0;
            }
            p->held_object->collision = 0;
        }
        if (p->held_object != 0 && dist2_xy(&m->position, &p->held_object->pos) > 3.0f) {
            moby_reenter_state(p->held_object);
            p->held_object = 0;
            p->lured = 0;
            moby_set_state(m, 3, 1);
        }
        if (p->knocked_back != 0) {
            if (p->held_object != 0) {
                moby_reenter_state(p->held_object);
                p->held_object = 0;
                p->lured = 0;
            }
            moby_set_state(m, 9, 3);
        } else {
            f32 t;
            walker_step_in_place_yaw(p->target_yaw, m);
            t = moby_anim_frame_number(m);
            if (p->held_object != 0) {
                if (t > 25.0f) {
                    moby_attach_to_joint(m, p->held_object, 0, 0);
                }
                if (p->held_object != 0) {
                    if (t >= 53.0f && t <= 60.0f) {
                        p->held_object->scale *= 0.9f;
                    }
                    if (p->held_object != 0 && t > 60.0f) {
                        moby_remove_us(p->held_object);
                        p->held_object = 0;
                        p->lured = 0;
                    }
                }
            }
            if (m->anim_flags & 2) {
                p->goal = p->body_moby->pos;
                moby_set_state(m, 2, -1);
            }
        }
        break;
    case 4:
        bait_creature_goal_update(m);
        if (p->on_path != 0) {
            struct LevelSplines *pth;
            f32 rem;
            if (moby_state_entered(m) != 0 && m->cur_seq != 0xC) {
                moby_anim_blend_us(m, 0xC, 0, 6);
            }
            pth = level_splines_us[((LureFollowerPathLinkVars *)p->path_moby->pv)->level_spline_index];
            bait_creature_step_measure(m, p->path_moby->pv);
            rem = p->unk_514;
            qzero(&d);
            do {
                s32 n = p->path_point;
                s32 nx;
                f32 len;
                {
                    s32 pv = n - 1;
                    s32 nv = n + 1;
                    nx = p->path_forward == 0 ? pv : nv;
                }
                a = (&pth->x)[n];
                b = (&pth->x)[nx];
                vec_sub_ab(&c, &b, &m->position);
                c.z = 0.0f;
                len = vec_length_us(&c);
                if (len < rem) {
                    vec_add_ab(&d, &d, &c);
                    rem -= len;
                    p->path_point = nx;
                    if ((p->path_forward == 0 && nx <= 0) || (p->path_forward == 1 && nx >= pth->count - 1)) {
                        rem = 0.0f;
                        moby_set_state(m, 7, -1);
                    }
                } else {
                    vec_set_length_us(&c, &c, rem);
                    rem = 0.0f;
                    vec_add_ab(&d, &d, &c);
                }
            } while (rem > 0.0f);
            walker_move_by(m, &d);
            if (p->unk_514 > 0.0f) {
                walker_turn_towards(fast_atan2_us(d.x, d.y), m);
            }
            {
                f32 f = vec_distance_xy_us(&m->position, &a);
                m->position.z = lerp_us(a.z, b.z, f / vec_distance_xy_us(&b, &a)) - p->unk_518;
            }
        } else {
            f32 dist;
            s32 ok;
            a = p->goal;
            if (nav_next_point(m, p->unk_50C, &a, p->unk_530, p->pad510, 0) == 0) {
                if (fabs_asm(p->goal.z - m->position.z) > 2.5f) {
                    moby_set_state(m, 3, 1);
                }
            }
            p->target_yaw = fast_atan2_us(a.x - m->position.x, a.y - m->position.y);
            if (angle_between_us(m->rotation.z, p->target_yaw) > DEG_TO_RAD(10.0f)) {
                b.x = fast_cos_us(p->target_yaw) * 4.0f;
                b.y = fast_sin_us(p->target_yaw) * 4.0f;
                b.z = 0.0f;
                vec_add_ba(&b, &b, &m->position);
                p->look_target = b;
            }
            dist = dist2_xy(&m->position, &p->goal);
            if (dist > 0.040000003f) {
                f32 s;
                vu0_v4 *bp;
                vec_sub_ab(&b, &a, &m->position);
                b.z = 0.0f;
                bp = &b;
                s = vec_length_us(bp) < 1.5f ? vec_length_us(bp) : 1.5f;
                vec_set_length_us(bp, bp, s);
                vec_add_ba(&c, &m->position, &b);
                c.z += 0.5f;
                d = c;
                d.z -= 1.5f;
                ok = coll_line_us(&c, &d, 0, m, 0);
                {
                    s32 i;
                    for (i = 0; i < 4 && ok; i++) {
                        s16 *q;
                        if (p->blocking_groups[i] == 0xFF) {
                            continue;
                        }
                        q = moby_groups_starport_us[p->blocking_groups[i]];
                        while ((p->blocking_groups[i] & 0xFF) != 0xFF && p->blocking_groups[i] <= D_L10_001DF358_003ACF48 && q != 0
                               && (q[-1] >= 0 || q == moby_groups_starport_us[p->blocking_groups[i]])) {
                            M_003AEE90 *o = (M_003AEE90 *)(moby_array_base_starport_us + ((*q & 0x7FFF) << 8));
                            if (o == 0) {
                                break;
                            }
                            if (o->state != 0xFE) {
                                if (o->state != 0xFD && dist2_xy(&c, &o->pos) < 9.0f) {
                                    qzero(&p->walker.velocity);
                                    ok = 0;
                                }
                            }
                            q++;
                        }
                    }
                }
                if (ok) {
                    if (p->lured != 0) {
                        walker_set_params(0.0044444446f, 0.10000001f, DEG_TO_RAD(0.3f), DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME, m);
                        if (m->cur_seq != 0) {
                            moby_anim_blend_us(m, 0, 0, 8);
                        }
                        p->walker.radius = 0.6f;
                    } else if (dist > 12.25f) {
                        walker_set_params(0.0044444446f, 0.083333336f, DEG_TO_RAD(0.3f), DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME, m);
                        if (m->cur_seq != 0x11) {
                            moby_anim_blend_us(m, 0x11, 0, 10);
                        }
                    } else if (m->cur_seq != 0x11) {
                        walker_set_params(0.0044444446f, NTSC_FRAME_TIME, DEG_TO_RAD(0.3f), DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME, m);
                        if (m->cur_seq != 0x10) {
                            moby_anim_blend_us(m, 0x10, 0, 10);
                        }
                    }
                    walker_step_facing_point(m, &a);
                    if (p->walker.blocked_frames >= 0x3D) {
                        moby_set_state(m, 3, 1);
                    }
                    if (p->lured != 0) {
                        f32 f = vec_distance_xy_us(&(((M_003AEE90 *)*(void **)&((struct Hero *)hero_us)->charge_shot_moby))->pos, &m->position);
                        if (f < p->closest_distance) {
                            p->closest_distance = f;
                        } else if (++p->chase_frames >= 0x12D) {
                            moby_set_state(m, 3, 1);
                        }
                    }
                } else {
                    s16 *q;
                    if (m->cur_seq != 8) {
                        moby_anim_blend_us(m, 8, 0, 6);
                    }
                    q = moby_groups_starport_us[p->path_group];
                    while ((p->path_group & 0xFF) != 0xFF && p->path_group <= moby_group_count_starport_us && q != 0
                           && (q[-1] >= 0 || q == moby_groups_starport_us[p->path_group])) {
                        M_003AEE90 *o = (M_003AEE90 *)(moby_array_base_starport_us + ((*q & 0x7FFF) << 8));
                        LureFollowerPathLinkVars *r;
                        if (o == 0) {
                            break;
                        }
                        r = (LureFollowerPathLinkVars *)o->pv;
                        if (point_in_cuboid_us(&m->position, r->cuboid_index, 0) != 0 && point_in_cuboid_us(&p->goal, r->cuboid_index2, 0) != 0) {
                            p->path_moby = o;
                            p->path_forward = 1;
                            moby_set_state(m, 6, -1);
                            break;
                        }
                        if (r->unk_10 == 0 && point_in_cuboid_us(&m->position, r->cuboid_index2, 0) != 0 && point_in_cuboid_us(&p->goal, r->cuboid_index, 0) != 0) {
                            p->path_moby = o;
                            p->path_forward = 0;
                            moby_set_state(m, 6, -1);
                            break;
                        }
                        q++;
                    }
                    walker_step_in_place_yaw(p->target_yaw, m);
                    if (p->path_moby == 0) {
                        moby_set_state(m, 3, 1);
                    }
                }
            } else {
                walker_step_in_place_yaw(p->target_yaw, m);
                if (p->lured != 0) {
                    moby_set_state(m, 5, 1);
                } else {
                    moby_set_state(m, 2, 1);
                }
            }
        }
        break;
    case 6:
        {
            struct LevelSplines *pth;
            M_003AEE90 *o;
            if (moby_state_entered(m) != 0) {
                walker_set_params(0.0044444446f, 0.083333336f, DEG_TO_RAD(0.3f), DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME, m);
                if (m->cur_seq != 0x11) {
                    moby_anim_blend_us(m, 0x11, 0, 10);
                }
            }
            pth = level_splines_us[((LureFollowerPathLinkVars *)p->path_moby->pv)->level_spline_index];
            {
                vu0_v4 *pt = (u8 *)&pth->x;
                s32 k;
                s32 k2;
                a = *(p->path_forward != 0 ? pt : &pt[k = pth->count - 1]);
                a.z -= 1.35f;
                b = *(p->path_forward == 0 ? &pt[k2 = pth->count - 2] : &pth->unk_20);
                b.z -= 1.35f;
            }
            bait_creature_step_measure(m);
            p->look_target = a;
            if (m->prev_seq == 3) {
                f32 t = moby_anim_frame_number(m);
                f32 dz = a.z - p->jump_start.z;
                c = m->position;
                if (t > 6.0f && t < 20.0f) {
                    f32 frames = 13.0f;
                    f32 k = (t - 6.0f) / frames;
                    k = 1.0f - k;
                    k = 1.0f - k * k;
                    c.x = p->jump_start.x + (a.x - p->jump_start.x) * k;
                    c.y = p->jump_start.y + (a.y - p->jump_start.y) * k;
                    c.z = p->jump_start.z + dz * k;
                    vec_sub_ab(&d, &c, &m->position);
                    walker_move_by(m, &d);
                }
                walker_turn_towards(fast_atan2_us(b.x - a.x, b.y - a.y), m);
                if (t > 20.0f) {
                    m->position = a;
                    p->on_path = 1;
                    p->path_point = p->path_forward != 0 ? 0 : pth->count - 1;
                    if (m->cur_seq != 0xC) {
                        moby_anim_blend_us(m, 0xC, 0, 6);
                    }
                    moby_set_state(m, 4, -1);
                }
            } else {
                walker_step_facing_point(m, &a);
                if (dist2_xy(&m->position, &a) <= 0.040000003f) {
                    p->jump_start = m->position;
                    if (m->cur_seq != 3) {
                        moby_anim_blend_us(m, 3, 0, 6);
                    }
                }
            }
        }
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 6);
            }
            p->jump_start = m->position;
        } else if (m->prev_seq == 1) {
            f32 t = moby_anim_frame_number(m);
            vu0_v4 *pos = &m->position;
            a = m->position;
            if (t >= 0.0f && t <= 5.0f) {
                f32 z = raycast_down_height_us(0.5f, pos, 0, 0);
                f32 k = (t - 0.0f) / 5.0f;
                a.z = p->jump_start.z - (p->jump_start.z - z) * (k * k);
                vec_sub_ab(&b, &a, &m->position);
                walker_move_by(m, &b);
            }
            if (t > 10.0f) {
                p->on_path = 0;
                p->path_moby = 0;
                moby_set_state(m, 4, -1);
            }
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            p->stun_timer = 960;
            p->reaction.state = 0xFF;
            p->reaction.behavior = 0xFF;
            if (m->cur_seq != 0xB) {
                moby_anim_blend_us(m, 0xB, 0, 6);
            }
        } else if (m->anim_flags & 2) {
            moby_set_state(m, 9, -1);
        }
        walker_step_in_place_yaw(p->target_yaw, m);
        timer_tick_us(&p->stun_timer);
        break;
    case 9:
        {
            if (moby_state_entered(m) != 0) {
                M_003AEE90 *o = 0;
                s16 *q = moby_groups_starport_us[p->moby_group];
                while ((p->moby_group & 0xFF) != 0xFF && p->moby_group <= moby_group_count_starport_us && q != 0
                       && (q[-1] >= 0 || q == moby_groups_starport_us[p->moby_group])) {
                    o = (M_003AEE90 *)(moby_array_base_starport_us + ((*q & 0x7FFF) << 8));
                    if (o == 0) {
                        break;
                    }
                    if (point_in_cuboid_us(&m->position, ((LureFollowerPathLinkVars *)o->pv)->cuboid_index, 0) != 0) {
                        break;
                    }
                    q++;
                }
                if (o != 0) {
                    p->unk_504 = ((LureFollowerPathLinkVars *)o->pv)->level_spline_index;
                    p->path_point = 0;
                } else {
                    moby_set_state(m, 4, 2);
                }
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, 0, 0);
                }
                {
                u8 *g = hero_us;
                if (P1A50_003AEE90 != 0) {
                    moby_reenter_state(P1A50_003AEE90);
                    P1A50_003AEE90 = 0;
                    p->unk_3D8 = 0;
                    p->lured = 0;
                }
                }
            }
            bait_creature_goal_update(m);
            walker_set_params(0.0044444446f, 0.10000001f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, m);
            if (p->walker.blocked_frames < 4) {
                p->walker.flags |= 0x10;
            }
            walker_step_facing_point(m, &p->goal);
            walker_turn_towards(fast_atan2_us(p->walker.velocity.x, p->walker.velocity.y), m);
            p->walker.flags &= ~0x10;
            if (m->state_time >= 0x1E1 || p->knocked_back == 0) {
                if (p->body_moby != 0) {
                    moby_set_state(m, 4, 2);
                } else if (p->knocked_back != 0) {
                    moby_set_state(m, 1, 1);
                } else if (dist2_xy(HERO_003AEE90, &m->position) < p->notice_radius * p->notice_radius * 9.0f) {
                    struct LureFollowerRecord *h = HERO_003AEE90 - 0x80;
                    p->body_moby = h->body_moby;
                    p->target_yaw = fast_atan2_us(h->unk_80 - m->position.x, h->unk_84 - m->position.y);
                    lure_follower_hero_noticed_us = 1;
                    moby_set_state(m, 4, 2);
                } else {
                    moby_set_state(m, 1, 1);
                }
            }
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            if (p->on_path != 0) {
                if (m->cur_seq != 0xD) {
                    moby_anim_blend_us(m, 0xD, 0, 6);
                }
            } else if (m->cur_seq != 0x12) {
                moby_anim_blend_us(m, 0x12, 0, 6);
            }
            if (p->held_object != 0) {
                moby_reenter_state(p->held_object);
                p->held_object = 0;
                p->lured = 0;
            }
        }
        walker_step_in_place(m);
        if (enemy_knockback_update(m, &p->reaction.pulse.timer) & 2) {
            if (p->body_moby == 0) {
                moby_set_state(m, 1, 1);
            } else {
                moby_set_state(m, 2, 1);
            }
        }
        break;
    }
    p->knocked_back = 0;
}
/* localdecomp:end func_L10_003ACF48 */
