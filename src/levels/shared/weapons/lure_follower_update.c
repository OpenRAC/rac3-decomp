#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/lure_follower_update.h"
#include "structs/shared_weapons_records.h"
#include "structs/weapons_types.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"

typedef struct M_003AEE90 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 pad30[0x12];
    u8 anim_playing;
    u8 anim_id;
    u8 pad44[0x1C];
    u8 anim_flags;
    u8 pad61[7];
    struct LureFollowerVars *pvars;
    u8 pad6C[0x2A];
    u16 state_time;
    s32 collision;
    u8 pad9C[0x5C];
    f32 yaw;
} __attribute__((aligned(16))) M_003AEE90;
typedef struct LureFollowerVars {
    u8 pad0[0x61];
    u8 knocked_back;
    u8 pad62[0xE];
    f32 unk_70;
    u8 pad74[0x34];
    s32 unk_A8;
    u8 padAC[0x44];
    s32 unk_F0;
    u8 padF4[0x1C];
    vu0_v4 move_dir;
    u8 pad120[0x50];
    u8 unk_170;
    u8 pad171[0x37];
    u8 unk_1A8;
    u8 pad1A9[0x97];
    vu0_v4 look_target;
    u8 pad250[0x160];
    s32 idle_timer;
    s32 chase_frames;
    s16 unk_3B8;
    s16 lured;
    M_003AEE90 *body_moby;
    s32 blocking_groups[4];
    u8 pad3D0[8];
    s32 unk_3D8;
    f32 closest_distance;
    u8 pad3E0[0x100];
    f32 notice_radius;
    s32 path_point;
    M_003AEE90 *path_moby;
    s32 on_path;
    s32 path_forward;
    s32 path_group;
    f32 target_yaw;
    M_003AEE90 *held_object;
    s32 unk_500;
    s32 unk_504;
    s32 stun_timer;
    s32 unk_50C;
    u8 pad510[4];
    f32 unk_514;
    f32 unk_518;
    u8 pad51C[0x24];
    vu0_v4 jump_start;
    vu0_v4 goal;
} LureFollowerVars;

/* localdecomp:start func_L10_003AEE90 */
#include "vu0.h"


extern u8 hero[];
extern s32 level_frame_count;
__asm__(".extern D_L10_001DEE40, 16");
extern s32 lure_follower_hero_noticed;
__asm__(".extern D_L10_001DBDD4, 16");
extern s32 lure_follower_notice_count;
__asm__(".extern D_L10_001DE584, 4");
extern s32 moby_group_count_starport;
__asm__(".extern D_L10_001DF2D8, 4");
extern s32 moby_group_count_starport_003AEE90;
__asm__(".extern D_L10_001DF2D8_003AEE90, 16");
extern u8 *moby_array;
__asm__(".extern D_L10_001DF29C, 16");
extern s32 coll_line_hit_moby[];
extern s32 hero_moby[];
extern M_003AEE90 *D_001A6630_003AEE90;
__asm__(".extern D_001A6630_003AEE90, 16");
extern s16 *moby_groups[];
extern struct LevelSplines *level_splines[];

extern s32 point_in_cuboid(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 timer_tick(s32 *);
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_remove(void *);
extern void moby_anim_blend(M_003AEE90 *, s32, s32, s32);
extern f32 raycast_down_height_front(f32, void *, s32, s32);
extern f32 lerp(f32, f32, f32);
extern s32 coll_line(void *, void *, s32, M_003AEE90 *, s32);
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


#define HERO_003AEE90 (D_001A4BE0 + 0x80)
#define P1A50_003AEE90 (*(M_003AEE90 **)&((struct Hero *)g)->charge_shot_moby)

/*
 * Per-frame update of a walking creature that reacts to the hero and to the object the hero has
 * (probably bait): it idles, notices the hero, walks to a goal point or along a path, jumps on and
 * off that path, takes and consumes the object, and recovers from knockback. Runs only while the
 * moby is in the current level chunk.
 */
void lure_follower_update(M_003AEE90 *moby) {
    LureFollowerVars *pvars;
    vu0_v4 point;
    vu0_v4 point2;
    vu0_v4 delta;
    vu0_v4 move;


    if (level_chunk_is_current_at(&moby->pos) == 0) {
        return;
    }
    pvars = moby->pvars;
    lure_follower_upkeep(moby);
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, pvars->on_path ? 7 : 8, 0, 8);
            pvars->idle_timer = rand_range(5.0f, 15.0f) * 50.0f;
        }
        if (timer_tick(&pvars->idle_timer) != 0) {
            s32 x;
            if (rand_int(0, 8) == 0) {
                x = pvars->on_path ? 10 : 6;
            } else {
                x = pvars->on_path ? 9 : 4;
            }
            if (moby->anim_id != x) {
                moby_anim_blend(moby, x, 0, 8);
            }
            pvars->idle_timer = rand_range(5.0f, 15.0f) * 50.0f;
        }
        if (moby->anim_flags & 2) {
            moby_anim_blend(moby, pvars->on_path ? 7 : 8, 0, 8);
        }
        walker_step_in_place(moby);
        if (level_frame_count % 30 == 0) {
            if (dist2_xy(HERO_003AEE90, &moby->pos) < pvars->notice_radius * pvars->notice_radius) {
                struct LureFollowerRecord *h = HERO_003AEE90 - 0x80;
                pvars->body_moby = h->body_moby;
                pvars->target_yaw = fast_atan2(h->unk_80 - moby->pos.x, h->unk_84 - moby->pos.y);
                lure_follower_hero_noticed = 1;
                lure_follower_notice_count++;
                moby_set_state(moby, 2, -1);
            }
        }
        if (pvars->knocked_back != 0) {
            moby_set_state(moby, 9, 3);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, pvars->on_path ? 7 : 8, 0, 8);
            pvars->idle_timer = rand_range(5.0f, 15.0f) * 50.0f;
        }
        if (timer_tick(&pvars->idle_timer) != 0) {
            s32 x;
            if (rand_int(0, 8) == 0) {
                x = pvars->on_path ? 10 : 6;
            } else {
                x = pvars->on_path ? 9 : 4;
            }
            if (moby->anim_id != x) {
                moby_anim_blend(moby, x, 0, 8);
            }
            pvars->idle_timer = rand_range(5.0f, 15.0f) * 50.0f;
        }
        if (moby->anim_flags & 2) {
            moby_anim_blend(moby, pvars->on_path ? 7 : 8, 0, 8);
        }
        if (angle_between(moby->yaw, pvars->target_yaw) > 0.34906584f) {
            point.x = fast_cos(pvars->target_yaw) * 4.0f;
            point.y = fast_sin(pvars->target_yaw) * 4.0f;
            point.z = 0.0f;
            vec_add_ba(&point, &point, &moby->pos);
            pvars->look_target = point;
            if (moby->anim_id != 0x10) {
                moby_anim_blend(moby, 0x10, 0, 8);
            }
        } else if (moby->anim_id != 8) {
            moby_anim_blend(moby, 8, 0, 8);
        }
        walker_step_in_place_yaw(pvars->target_yaw, moby);
        bait_creature_goal_update(moby);
        if ((pvars->unk_3B8 != 0 && dist2_xy(&moby->pos, &pvars->goal) > 0.040000003f) || pvars->lured != 0) {
            moby_set_state(moby, 4, 2);
        }
        if (pvars->knocked_back != 0) {
            moby_set_state(moby, 9, 3);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (pvars->on_path != 0) {
                moby_set_state(moby, 2, 1);
                return;
            }
            {
            u8 *g = hero;
            if (P1A50_003AEE90 != 0) {
                moby_reenter_state(P1A50_003AEE90);
                P1A50_003AEE90 = 0;
                pvars->unk_3D8 = 0;
                pvars->lured = 0;
            }
            }
            pvars->idle_timer = 0;
        }
        if (timer_tick(&pvars->idle_timer) != 0) {
            if (moby->anim_id != 0xB) {
                moby_anim_blend(moby, 0xB, 0, 8);
            }
            pvars->idle_timer = rand_range(5.0f, 15.0f) * 50.0f;
        }
        if ((moby->anim_flags & 2) && moby->anim_id != 8) {
            moby_anim_blend(moby, 8, 0, 8);
        }
        walker_step_in_place_yaw(pvars->target_yaw, moby);
        bait_creature_goal_update(moby);
        if (pvars->lured != 0) {
            moby_set_state(moby, 4, 2);
        } else if (moby->anim_id == 8 && level_frame_count % 30 == 0) {
            pvars->target_yaw = fast_atan2(pvars->goal.x - moby->pos.x, pvars->goal.y - moby->pos.y);
            if (dist2_xy(&moby->pos, &pvars->goal) < 64.0f) {
                point = moby->pos;
                point.z += 0.5f;
                point2 = pvars->goal;
                point2.z += 0.5f;
                if (coll_line(&point, &point2, 0, moby, 0) == 0 || coll_line_hit_moby[0] == hero_moby[0]) {
                    moby_set_state(moby, 4, 2);
                }
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (moby->anim_id != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
            {
            u8 *g = hero;
            pvars->target_yaw = fast_atan2(P1A50_003AEE90->pos.x - moby->pos.x, P1A50_003AEE90->pos.y - moby->pos.y);
            pvars->held_object = P1A50_003AEE90;
            P1A50_003AEE90 = 0;
            pvars->unk_3D8 = 0;
            }
            pvars->held_object->collision = 0;
        }
        if (pvars->held_object != 0 && dist2_xy(&moby->pos, &pvars->held_object->pos) > 3.0f) {
            moby_reenter_state(pvars->held_object);
            pvars->held_object = 0;
            pvars->lured = 0;
            moby_set_state(moby, 3, 1);
        }
        if (pvars->knocked_back != 0) {
            if (pvars->held_object != 0) {
                moby_reenter_state(pvars->held_object);
                pvars->held_object = 0;
                pvars->lured = 0;
            }
            moby_set_state(moby, 9, 3);
        } else {
            f32 t;
            walker_step_in_place_yaw(pvars->target_yaw, moby);
            t = moby_anim_frame_number(moby);
            if (pvars->held_object != 0) {
                if (t > 25.0f) {
                    moby_attach_to_joint(moby, pvars->held_object, 0, 0);
                }
                if (pvars->held_object != 0) {
                    if (t >= 53.0f && t <= 60.0f) {
                        pvars->held_object->scale *= 0.9f;
                    }
                    if (pvars->held_object != 0 && t > 60.0f) {
                        moby_remove(pvars->held_object);
                        pvars->held_object = 0;
                        pvars->lured = 0;
                    }
                }
            }
            if (moby->anim_flags & 2) {
                pvars->goal = pvars->body_moby->pos;
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 4:
        bait_creature_goal_update(moby);
        if (pvars->on_path != 0) {
            struct LevelSplines *pth;
            f32 rem;
            if (moby_state_entered(moby) != 0 && moby->anim_id != 0xC) {
                moby_anim_blend(moby, 0xC, 0, 5);
            }
            pth = level_splines[((LureFollowerPathLinkVars *)pvars->path_moby->pvars)->level_spline_index];
            bait_creature_step_measure(moby, pvars->path_moby->pvars);
            rem = pvars->unk_514;
            qzero(&move);
            do {
                s32 n = pvars->path_point;
                s32 nx;
                f32 len;
                {
                    s32 pv = n - 1;
                    s32 nv = n + 1;
                    nx = pvars->path_forward == 0 ? pv : nv;
                }
                point = (&pth->x)[n];
                point2 = (&pth->x)[nx];
                vec_sub_ab(&delta, &point2, &moby->pos);
                delta.z = 0.0f;
                len = vec_length(&delta);
                if (len < rem) {
                    vec_add_ab(&move, &move, &delta);
                    rem -= len;
                    pvars->path_point = nx;
                    if ((pvars->path_forward == 0 && nx <= 0) || (pvars->path_forward == 1 && nx >= pth->count - 1)) {
                        rem = 0.0f;
                        moby_set_state(moby, 7, -1);
                    }
                } else {
                    vec_set_length(&delta, &delta, rem);
                    rem = 0.0f;
                    vec_add_ab(&move, &move, &delta);
                }
            } while (rem > 0.0f);
            walker_move_by(moby, &move);
            if (pvars->unk_514 > 0.0f) {
                walker_turn_towards(fast_atan2(move.x, move.y), moby);
            }
            {
                f32 f = vec_distance_xy(&moby->pos, &point);
                moby->pos.z = lerp(point.z, point2.z, f / vec_distance_xy(&point2, &point)) - pvars->unk_518;
            }
        } else {
            f32 dist;
            s32 ok;
            point = pvars->goal;
            if (nav_next_point(moby, pvars->unk_50C, &point, (u8 *)pvars + 0x530, (u8 *)pvars + 0x510, 0) == 0) {
                if (fabs_asm(pvars->goal.z - moby->pos.z) > 2.5f) {
                    moby_set_state(moby, 3, 1);
                }
            }
            pvars->target_yaw = fast_atan2(point.x - moby->pos.x, point.y - moby->pos.y);
            if (angle_between(moby->yaw, pvars->target_yaw) > 0.17453292f) {
                point2.x = fast_cos(pvars->target_yaw) * 4.0f;
                point2.y = fast_sin(pvars->target_yaw) * 4.0f;
                point2.z = 0.0f;
                vec_add_ba(&point2, &point2, &moby->pos);
                pvars->look_target = point2;
            }
            dist = dist2_xy(&moby->pos, &pvars->goal);
            if (dist > 0.040000003f) {
                f32 s;
                vu0_v4 *bp;
                vec_sub_ab(&point2, &point, &moby->pos);
                point2.z = 0.0f;
                bp = &point2;
                s = vec_length(bp) < 1.5f ? vec_length(bp) : 1.5f;
                vec_set_length(bp, bp, s);
                vec_add_ba(&delta, &moby->pos, &point2);
                delta.z += 0.5f;
                move = delta;
                move.z -= 1.5f;
                ok = coll_line(&delta, &move, 0, moby, 0);
                {
                    s32 i;
                    for (i = 0; i < 4 && ok; i++) {
                        s16 *q;
                        if (pvars->blocking_groups[i] == 0xFF) {
                            continue;
                        }
                        q = moby_groups[pvars->blocking_groups[i]];
                        while ((pvars->blocking_groups[i] & 0xFF) != 0xFF && pvars->blocking_groups[i] <= moby_group_count_starport_003AEE90 && q != 0
                               && (q[-1] >= 0 || q == moby_groups[pvars->blocking_groups[i]])) {
                            M_003AEE90 *o = (M_003AEE90 *)(moby_array + ((*q & 0x7FFF) << 8));
                            if (o == 0) {
                                break;
                            }
                            if (o->state != 0xFE) {
                                if (o->state != 0xFD && dist2_xy(&delta, &o->pos) < 9.0f) {
                                    qzero(&pvars->move_dir);
                                    ok = 0;
                                }
                            }
                            q++;
                        }
                    }
                }
                if (ok) {
                    if (pvars->lured != 0) {
                        walker_set_params(0.0064000003f, 0.120000005f, 0.0075398227f, 0.16755162f, moby);
                        if (moby->anim_id != 0) {
                            moby_anim_blend(moby, 0, 0, 7);
                        }
                        pvars->unk_70 = 0.6f;
                    } else if (dist > 12.25f) {
                        walker_set_params(0.0064000003f, 0.10000001f, 0.0075398227f, 0.16755162f, moby);
                        if (moby->anim_id != 0x11) {
                            moby_anim_blend(moby, 0x11, 0, 8);
                        }
                    } else if (moby->anim_id != 0x11) {
                        walker_set_params(0.0064000003f, 0.020000001f, 0.0075398227f, 0.16755162f, moby);
                        if (moby->anim_id != 0x10) {
                            moby_anim_blend(moby, 0x10, 0, 8);
                        }
                    }
                    walker_step_facing_point(moby, &point);
                    if (pvars->unk_F0 >= 0x33) {
                        moby_set_state(moby, 3, 1);
                    }
                    if (pvars->lured != 0) {
                        f32 f = vec_distance_xy(&(((M_003AEE90 *)*(void **)&((struct Hero *)hero)->charge_shot_moby))->pos, &moby->pos);
                        if (f < pvars->closest_distance) {
                            pvars->closest_distance = f;
                        } else if (++pvars->chase_frames >= 0xFB) {
                            moby_set_state(moby, 3, 1);
                        }
                    }
                } else {
                    s16 *q;
                    if (moby->anim_id != 8) {
                        moby_anim_blend(moby, 8, 0, 5);
                    }
                    q = moby_groups[pvars->path_group];
                    while ((pvars->path_group & 0xFF) != 0xFF && pvars->path_group <= moby_group_count_starport && q != 0
                           && (q[-1] >= 0 || q == moby_groups[pvars->path_group])) {
                        M_003AEE90 *o = (M_003AEE90 *)(moby_array + ((*q & 0x7FFF) << 8));
                        LureFollowerPathLinkVars *r;
                        if (o == 0) {
                            break;
                        }
                        r = (LureFollowerPathLinkVars *)o->pvars;
                        if (point_in_cuboid(&moby->pos, r->cuboid_index, 0) != 0 && point_in_cuboid(&pvars->goal, r->cuboid_index2, 0) != 0) {
                            pvars->path_moby = o;
                            pvars->path_forward = 1;
                            moby_set_state(moby, 6, -1);
                            break;
                        }
                        if (r->unk_10 == 0 && point_in_cuboid(&moby->pos, r->cuboid_index2, 0) != 0 && point_in_cuboid(&pvars->goal, r->cuboid_index, 0) != 0) {
                            pvars->path_moby = o;
                            pvars->path_forward = 0;
                            moby_set_state(moby, 6, -1);
                            break;
                        }
                        q++;
                    }
                    walker_step_in_place_yaw(pvars->target_yaw, moby);
                    if (pvars->path_moby == 0) {
                        moby_set_state(moby, 3, 1);
                    }
                }
            } else {
                walker_step_in_place_yaw(pvars->target_yaw, moby);
                if (pvars->lured != 0) {
                    moby_set_state(moby, 5, 1);
                } else {
                    moby_set_state(moby, 2, 1);
                }
            }
        }
        break;
    /* Moves to one end of the path and jumps onto it. */
    case 6:
        {
            struct LevelSplines *pth;
            M_003AEE90 *o;
            if (moby_state_entered(moby) != 0) {
                walker_set_params(0.0064000003f, 0.10000001f, 0.0075398227f, 0.16755162f, moby);
                if (moby->anim_id != 0x11) {
                    moby_anim_blend(moby, 0x11, 0, 8);
                }
            }
            pth = level_splines[((LureFollowerPathLinkVars *)pvars->path_moby->pvars)->level_spline_index];
            {
                vu0_v4 *pt = (u8 *)&pth->x;
                s32 k;
                s32 k2;
                point = *(pvars->path_forward != 0 ? pt : &pt[k = pth->count - 1]);
                point.z -= 1.35f;
                point2 = *(pvars->path_forward == 0 ? &pt[k2 = pth->count - 2] : &pth->unk_20);
                point2.z -= 1.35f;
            }
            bait_creature_step_measure(moby);
            pvars->look_target = point;
            if (moby->anim_playing == 3) {
                f32 t = moby_anim_frame_number(moby);
                f32 dz = point.z - pvars->jump_start.z;
                delta = moby->pos;
                if (t > 6.0f && t < 20.0f) {
                    f32 k = (t - 6.0f) / 13.0f;
                    k = 1.0f - k;
                    k = 1.0f - k * k;
                    delta.x = pvars->jump_start.x + (point.x - pvars->jump_start.x) * k;
                    delta.y = pvars->jump_start.y + (point.y - pvars->jump_start.y) * k;
                    delta.z = pvars->jump_start.z + dz * k;
                    vec_sub_ab(&move, &delta, &moby->pos);
                    walker_move_by(moby, &move);
                }
                walker_turn_towards(fast_atan2(point2.x - point.x, point2.y - point.y), moby);
                if (t > 20.0f) {
                    moby->pos = point;
                    pvars->on_path = 1;
                    pvars->path_point = pvars->path_forward != 0 ? 0 : pth->count - 1;
                    if (moby->anim_id != 0xC) {
                        moby_anim_blend(moby, 0xC, 0, 5);
                    }
                    moby_set_state(moby, 4, -1);
                }
            } else {
                walker_step_facing_point(moby, &point);
                if (dist2_xy(&moby->pos, &point) <= 0.040000003f) {
                    pvars->jump_start = moby->pos;
                    if (moby->anim_id != 3) {
                        moby_anim_blend(moby, 3, 0, 5);
                    }
                }
            }
        }
        break;
    /* Drops from the path back to the ground. */
    case 7:
        if (moby_state_entered(moby) != 0) {
            if (moby->anim_id != 1) {
                moby_anim_blend(moby, 1, 0, 5);
            }
            pvars->jump_start = moby->pos;
        } else if (moby->anim_playing == 1) {
            f32 t = moby_anim_frame_number(moby);
            vu0_v4 *pos = &moby->pos;
            point = moby->pos;
            if (t >= 0.0f && t <= 5.0f) {
                f32 z = raycast_down_height_front(0.5f, pos, 0, 0);
                f32 k = (t - 0.0f) / 5.0f;
                point.z = pvars->jump_start.z - (pvars->jump_start.z - z) * (k * k);
                vec_sub_ab(&point2, &point, &moby->pos);
                walker_move_by(moby, &point2);
            }
            if (t > 10.0f) {
                pvars->on_path = 0;
                pvars->path_moby = 0;
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            pvars->stun_timer = 800;
            pvars->unk_170 = 0xFF;
            pvars->unk_1A8 = 0xFF;
            if (moby->anim_id != 0xB) {
                moby_anim_blend(moby, 0xB, 0, 5);
            }
        } else if (moby->anim_flags & 2) {
            moby_set_state(moby, 9, -1);
        }
        walker_step_in_place_yaw(pvars->target_yaw, moby);
        timer_tick(&pvars->stun_timer);
        break;
    case 9:
        {
            if (moby_state_entered(moby) != 0) {
                M_003AEE90 *o = 0;
                s16 *q = moby_groups[pvars->unk_500];
                while ((pvars->unk_500 & 0xFF) != 0xFF && pvars->unk_500 <= moby_group_count_starport && q != 0
                       && (q[-1] >= 0 || q == moby_groups[pvars->unk_500])) {
                    o = (M_003AEE90 *)(moby_array + ((*q & 0x7FFF) << 8));
                    if (o == 0) {
                        break;
                    }
                    if (point_in_cuboid(&moby->pos, ((LureFollowerPathLinkVars *)o->pvars)->cuboid_index, 0) != 0) {
                        break;
                    }
                    q++;
                }
                if (o != 0) {
                    pvars->unk_504 = ((LureFollowerPathLinkVars *)o->pvars)->level_spline_index;
                    pvars->path_point = 0;
                } else {
                    moby_set_state(moby, 4, 2);
                }
                if (moby->anim_id != 0) {
                    moby_anim_blend(moby, 0, 0, 0);
                }
                {
                u8 *g = hero;
                if (P1A50_003AEE90 != 0) {
                    moby_reenter_state(P1A50_003AEE90);
                    P1A50_003AEE90 = 0;
                    pvars->unk_3D8 = 0;
                    pvars->lured = 0;
                }
                }
            }
            bait_creature_goal_update(moby);
            walker_set_params(0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f, moby);
            if (pvars->unk_F0 < 3) {
                pvars->unk_A8 |= 0x10;
            }
            walker_step_facing_point(moby, &pvars->goal);
            walker_turn_towards(fast_atan2(pvars->move_dir.x, pvars->move_dir.y), moby);
            pvars->unk_A8 &= ~0x10;
            if (moby->state_time >= 0x191 || pvars->knocked_back == 0) {
                if (pvars->body_moby != 0) {
                    moby_set_state(moby, 4, 2);
                } else if (pvars->knocked_back != 0) {
                    moby_set_state(moby, 1, 1);
                } else if (dist2_xy(HERO_003AEE90, &moby->pos) < pvars->notice_radius * pvars->notice_radius * 9.0f) {
                    struct LureFollowerRecord *h = HERO_003AEE90 - 0x80;
                    pvars->body_moby = h->body_moby;
                    pvars->target_yaw = fast_atan2(h->unk_80 - moby->pos.x, h->unk_84 - moby->pos.y);
                    lure_follower_hero_noticed = 1;
                    moby_set_state(moby, 4, 2);
                } else {
                    moby_set_state(moby, 1, 1);
                }
            }
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            if (pvars->on_path != 0) {
                if (moby->anim_id != 0xD) {
                    moby_anim_blend(moby, 0xD, 0, 5);
                }
            } else if (moby->anim_id != 0x12) {
                moby_anim_blend(moby, 0x12, 0, 5);
            }
            if (pvars->held_object != 0) {
                moby_reenter_state(pvars->held_object);
                pvars->held_object = 0;
                pvars->lured = 0;
            }
        }
        walker_step_in_place(moby);
        if (enemy_knockback_update(moby, (u8 *)pvars + 0x160) & 2) {
            if (pvars->body_moby == 0) {
                moby_set_state(moby, 1, 1);
            } else {
                moby_set_state(moby, 2, 1);
            }
        }
        break;
    }
    pvars->knocked_back = 0;
}
/* localdecomp:end func_L10_003AEE90 */

/* localdecomp:start func_L10_003B0788 */
extern u8 camera_transform_starport[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 cutscene_joint_scale_enabled;
__asm__(".extern D_001D5471, 16");
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void lure_follower_init(void *);
extern void enemy_roster_add(void *, s32);
extern s32 enemy_take_hit_from_pvars(void *, s32, s32, s32);
extern void moby_look_at_update(void *, void *, s32, s32, s32);
extern M_003AEE90 *D_001A6630_003B0788 __attribute__((section(".data")));

/* Common per-frame work run before the creature's state code: probes the ground when drawn and
   near, initializes it in state 0, advances its timers, registers it as an enemy and updates
   what it looks at. */
void lure_follower_upkeep(M_003AEE90 *moby) {
    LureFollowerVars *pvars = moby->pvars;
    struct LureFollowerUpkeepPvarBytes *pvar_bytes;
    M_003AEE90 *held;
    s32 level;

    if (((u8 *)moby)[0x31] != 0) {
        if (vec_distance_squared(camera_transform_starport, &moby->pos) < 1024.0f) {
            moby_ground_probe(moby);
            ((u8 *)moby)[0x6F] = 30;
        }
    }
    if (moby->state == 0) {
        lure_follower_init(moby);
    }
    if (moby->state_time < 0xFFFF) {
        moby->state_time++;
    }
    pvar_bytes = (struct LureFollowerUpkeepPvarBytes *)pvars;
    timer_tick((s32 *)((u8 *)pvar_bytes + 0x3D4));
    pvars->unk_70 = 0.3f;
    if (level_current != 10) {
        enemy_roster_add(moby, 1);
    }
    if (timer_tick(&pvars->stun_timer) != 0) {
        pvars->unk_170 = 10;
        pvars->unk_1A8 = 4;
    }
    level = level_current;
    pvar_bytes->unk_30 = pvar_bytes->unk_34;
    if (level != 10) {
        enemy_take_hit_from_pvars(moby, 0, 0, 0);
    }
    if (pvars->lured != 0 && (held = D_001A6630_003B0788) != 0) {
        pvars->look_target = held->pos;
        moby_look_at_update(moby, &pvars->look_target, 6, 7, 1);
        return;
    }
    if (cutscene_joint_scale_enabled != 0) {
        pvar_bytes->unk_2C0 = 2.75f;
    }
    moby_look_at_update(moby, &pvars->look_target, 6, 7, ((u8 *)moby)[0x95] == 1 || moby->state == 4);
}
/* localdecomp:end func_L10_003B0788 */

/* localdecomp:start func_L10_003B0940 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x30];
    f32 unk_30;
    s16 unk_34;
    u8 pad36[0x3];
    u8 unk_39;
    u8 pad3A[0x6];
    f32 unk_40;
    u8 pad44[0x14];
    u8 unk_58;
    u8 pad59[0x1];
    u8 unk_5A;
    u8 pad5B[0x15];
    f32 unk_70;
    f32 unk_74;
    f32 unk_78;
    f32 unk_7C;
    f32 unk_80;
    u8 pad84[0x18];
    f32 unk_9C;
    f32 unk_A0;
    f32 unk_A4;
    s32 unk_A8;
    u8 padAC[0xC4];
    u8 unk_170;
    u8 pad171[0x1F];
    f32 unk_190;
    f32 unk_194;
    s16 unk_198;
    u8 pad19A[0x2];
    f32 unk_19C;
    u8 pad1A0[0x8];
    u8 unk_1A8;
    u8 pad1A9[0xF];
    f32 unk_1B8;
    f32 unk_1BC;
    u8 pad1C0[0x17];
    u8 unk_1D7;
    u8 pad1D8[0x17C];
    f32 unk_354;
    u8 pad358[0x10];
    f32 unk_368;
    u8 pad36C[0x24];
    s32 unk_390;
    s32 unk_394;
    u8 pad398[0x18];
    s32 unk_3B0;
    s32 unk_3B4;
    s16 unk_3B8;
    s16 unk_3BA;
    s32 unk_3BC;
    u8 pad3C0[0x14];
    s32 unk_3D4;
    s32 unk_3D8;
    s32 unk_3DC;
    u8 pad3E0[0x108];
    s32 unk_4E8;
    s32 unk_4EC;
    s32 unk_4F0;
    u8 pad4F4[0x8];
    s32 unk_4FC;
    u8 pad500[0x10];
    s32 unk_510;
    s32 unk_514;
    s32 unk_518;
    s32 unk_51C;
    vu0_v4 unk_520;
    u8 pad530[0x20];
    vu0_v4 unk_550;
} LureFollowerInitVars;

/* Initializes the creature: sets its movement and reaction tunables, clears its state variables,
   takes its current position as the goal and enters state 1. */
void lure_follower_init(void *moby_ptr) {
    M_003AEE90 *moby = moby_ptr;
    LureFollowerInitVars *pvars;

    pvars = (LureFollowerInitVars *)moby->pvars;
    pvars->unk_40 = 0.45f;
    pvars->unk_39 = 1;
    pvars->unk_70 = 0.3f;
    pvars->unk_74 = 0.3f;
    pvars->unk_58 = 0x14;
    pvars->unk_5A = 0xE;
    pvars->unk_30 = 100.0f;
    pvars->unk_34 = 100;
    pvars->unk_368 = 1.0f;
    pvars->unk_390 = 0x21;
    pvars->unk_394 = 0x43;
    pvars->unk_354 = 0.87266463f;
    pvars->unk_A4 = 0.2f;
    pvars->unk_78 = 0.5f;
    pvars->unk_7C = 0.5f;
    pvars->unk_80 = 1.4835298f;
    pvars->unk_A0 = 0.34906584f;
    pvars->unk_9C = 0.00392f;
    pvars->unk_A8 |= 0x80;
    walker_set_params(0.0064000003f, 0.020000001f, 0.0075398227f, 0.16755162f, moby);
    pvars->unk_170 = 0xA;
    pvars->unk_1A8 = 4;
    pvars->unk_190 = 0.3f;
    pvars->unk_194 = 0.45f;
    pvars->unk_19C = 0.15f;
    pvars->unk_1D7 = 1;
    pvars->unk_1B8 = 0.01f;
    pvars->unk_1BC = 0.02f;
    pvars->unk_510 = -1;
    pvars->unk_198 = 0;
    pvars->unk_3B0 = 0;
    pvars->unk_4EC = 0;
    pvars->unk_4E8 = 0;
    pvars->unk_4F0 = 0;
    pvars->unk_3BC = 0;
    pvars->unk_3B8 = 0;
    pvars->unk_3BA = 0;
    pvars->unk_4FC = 0;
    pvars->unk_518 = 0;
    pvars->unk_514 = 0;
    pvars->unk_51C = 0;
    pvars->unk_3D4 = 0;
    pvars->unk_3B4 = 0;
    pvars->unk_3D8 = 0;
    pvars->unk_3DC = 0;
    pvars->unk_550 = moby->pos;
    qzero(&pvars->unk_520);
    moby_set_state(moby, 1, 1);
}
/* localdecomp:end func_L10_003B0940 */
