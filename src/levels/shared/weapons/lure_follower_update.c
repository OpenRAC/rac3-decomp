#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/lure_follower_update.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003AEE90;
typedef struct M_003AEE90 {
    u8 pad0[0x10];
    V4_003AEE90 pos;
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
    s32 w98;
    u8 pad9C[0x5C];
    f32 yaw;
} __attribute__((aligned(16))) M_003AEE90;
typedef struct LureFollowerPathLinkVars {
    s32 w0;
    s32 w4;
    u8 pad8[4];
    s32 wC;
    s32 w10;
} LureFollowerPathLinkVars;
typedef struct LureFollowerVars {
    u8 pad0[0x61];
    u8 knocked_back;
    u8 pad62[0xE];
    f32 f70;
    u8 pad74[0x34];
    s32 wA8;
    u8 padAC[0x44];
    s32 wF0;
    u8 padF4[0x1C];
    V4_003AEE90 move_dir;
    u8 pad120[0x50];
    u8 b170;
    u8 pad171[0x37];
    u8 b1A8;
    u8 pad1A9[0x97];
    V4_003AEE90 look_target;
    u8 pad250[0x160];
    s32 idle_timer;
    s32 chase_frames;
    s16 h3B8;
    s16 lured;
    M_003AEE90 *body_moby;
    s32 blocking_groups[4];
    u8 pad3D0[8];
    s32 w3D8;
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
    s32 w500;
    s32 w504;
    s32 stun_timer;
    s32 w50C;
    u8 pad510[4];
    f32 f514;
    f32 f518;
    u8 pad51C[0x24];
    V4_003AEE90 jump_start;
    V4_003AEE90 goal;
} LureFollowerVars;
typedef struct { s32 n; u8 pad4[0xC]; V4_003AEE90 pt[1]; } LureFollowerPath;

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
extern LureFollowerPath *level_splines[];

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
#define P1A50_003AEE90 (*(M_003AEE90 **)(g + 0x1A50))

/* Per-frame update of a walking creature that reacts to the hero and to the object the hero has
   at +0x1A50 (probably bait): it idles, notices the hero, walks to a goal point or along a path,
   jumps on and off that path, takes and consumes the object, and recovers from knockback. Runs
   only while the moby is in the current level chunk. */
void lure_follower_update(M_003AEE90 *moby) {
    LureFollowerVars *pvars;
    V4_003AEE90 point;
    V4_003AEE90 point2;
    V4_003AEE90 delta;
    V4_003AEE90 move;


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
                u8 *h = HERO_003AEE90 - 0x80;
                pvars->body_moby = *(M_003AEE90 **)(h + 0x25C0);
                pvars->target_yaw = fast_atan2(*(f32 *)(h + 0x80) - moby->pos.x, *(f32 *)(h + 0x84) - moby->pos.y);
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
        if ((pvars->h3B8 != 0 && dist2_xy(&moby->pos, &pvars->goal) > 0.040000003f) || pvars->lured != 0) {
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
                pvars->w3D8 = 0;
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
            pvars->w3D8 = 0;
            }
            pvars->held_object->w98 = 0;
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
            LureFollowerPath *pth;
            f32 rem;
            if (moby_state_entered(moby) != 0 && moby->anim_id != 0xC) {
                moby_anim_blend(moby, 0xC, 0, 5);
            }
            pth = level_splines[((LureFollowerPathLinkVars *)pvars->path_moby->pvars)->wC];
            bait_creature_step_measure(moby, pvars->path_moby->pvars);
            rem = pvars->f514;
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
                point = (&pth->pt[0])[n];
                point2 = (&pth->pt[0])[nx];
                vec_sub_ab(&delta, &point2, &moby->pos);
                delta.z = 0.0f;
                len = vec_length(&delta);
                if (len < rem) {
                    vec_add_ab(&move, &move, &delta);
                    rem -= len;
                    pvars->path_point = nx;
                    if ((pvars->path_forward == 0 && nx <= 0) || (pvars->path_forward == 1 && nx >= pth->n - 1)) {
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
            if (pvars->f514 > 0.0f) {
                walker_turn_towards(fast_atan2(move.x, move.y), moby);
            }
            {
                f32 f = vec_distance_xy(&moby->pos, &point);
                moby->pos.z = lerp(point.z, point2.z, f / vec_distance_xy(&point2, &point)) - pvars->f518;
            }
        } else {
            f32 dist;
            s32 ok;
            point = pvars->goal;
            if (nav_next_point(moby, pvars->w50C, &point, (u8 *)pvars + 0x530, (u8 *)pvars + 0x510, 0) == 0) {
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
                V4_003AEE90 *bp;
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
                        pvars->f70 = 0.6f;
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
                    if (pvars->wF0 >= 0x33) {
                        moby_set_state(moby, 3, 1);
                    }
                    if (pvars->lured != 0) {
                        f32 f = vec_distance_xy(&(*(M_003AEE90 **)(hero + 0x1A50))->pos, &moby->pos);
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
                        if (point_in_cuboid(&moby->pos, r->w0, 0) != 0 && point_in_cuboid(&pvars->goal, r->w4, 0) != 0) {
                            pvars->path_moby = o;
                            pvars->path_forward = 1;
                            moby_set_state(moby, 6, -1);
                            break;
                        }
                        if (r->w10 == 0 && point_in_cuboid(&moby->pos, r->w4, 0) != 0 && point_in_cuboid(&pvars->goal, r->w0, 0) != 0) {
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
            LureFollowerPath *pth;
            M_003AEE90 *o;
            if (moby_state_entered(moby) != 0) {
                walker_set_params(0.0064000003f, 0.10000001f, 0.0075398227f, 0.16755162f, moby);
                if (moby->anim_id != 0x11) {
                    moby_anim_blend(moby, 0x11, 0, 8);
                }
            }
            pth = level_splines[((LureFollowerPathLinkVars *)pvars->path_moby->pvars)->wC];
            {
                V4_003AEE90 *pt = pth->pt;
                s32 k;
                s32 k2;
                point = *(pvars->path_forward != 0 ? pt : &pt[k = pth->n - 1]);
                point.z -= 1.35f;
                point2 = *(pvars->path_forward == 0 ? &pt[k2 = pth->n - 2] : &pth->pt[1]);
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
                    pvars->path_point = pvars->path_forward != 0 ? 0 : pth->n - 1;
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
            V4_003AEE90 *pos = &moby->pos;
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
            pvars->b170 = 0xFF;
            pvars->b1A8 = 0xFF;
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
                s16 *q = moby_groups[pvars->w500];
                while ((pvars->w500 & 0xFF) != 0xFF && pvars->w500 <= moby_group_count_starport && q != 0
                       && (q[-1] >= 0 || q == moby_groups[pvars->w500])) {
                    o = (M_003AEE90 *)(moby_array + ((*q & 0x7FFF) << 8));
                    if (o == 0) {
                        break;
                    }
                    if (point_in_cuboid(&moby->pos, ((LureFollowerPathLinkVars *)o->pvars)->w0, 0) != 0) {
                        break;
                    }
                    q++;
                }
                if (o != 0) {
                    pvars->w504 = ((LureFollowerPathLinkVars *)o->pvars)->wC;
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
                    pvars->w3D8 = 0;
                    pvars->lured = 0;
                }
                }
            }
            bait_creature_goal_update(moby);
            walker_set_params(0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f, moby);
            if (pvars->wF0 < 3) {
                pvars->wA8 |= 0x10;
            }
            walker_step_facing_point(moby, &pvars->goal);
            walker_turn_towards(fast_atan2(pvars->move_dir.x, pvars->move_dir.y), moby);
            pvars->wA8 &= ~0x10;
            if (moby->state_time >= 0x191 || pvars->knocked_back == 0) {
                if (pvars->body_moby != 0) {
                    moby_set_state(moby, 4, 2);
                } else if (pvars->knocked_back != 0) {
                    moby_set_state(moby, 1, 1);
                } else if (dist2_xy(HERO_003AEE90, &moby->pos) < pvars->notice_radius * pvars->notice_radius * 9.0f) {
                    u8 *h = HERO_003AEE90 - 0x80;
                    pvars->body_moby = *(M_003AEE90 **)(h + 0x25C0);
                    pvars->target_yaw = fast_atan2(*(f32 *)(h + 0x80) - moby->pos.x, *(f32 *)(h + 0x84) - moby->pos.y);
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
    u8 *pvar_bytes;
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
    pvar_bytes = (u8 *)pvars;
    timer_tick((s32 *)(pvar_bytes + 0x3D4));
    pvars->f70 = 0.3f;
    if (level_current != 10) {
        enemy_roster_add(moby, 1);
    }
    if (timer_tick(&pvars->stun_timer) != 0) {
        pvars->b170 = 10;
        pvars->b1A8 = 4;
    }
    level = level_current;
    *(f32 *)(pvar_bytes + 0x30) = *(s16 *)(pvar_bytes + 0x34);
    if (level != 10) {
        enemy_take_hit_from_pvars(moby, 0, 0, 0);
    }
    if (pvars->lured != 0 && (held = D_001A6630_003B0788) != 0) {
        pvars->look_target = held->pos;
        moby_look_at_update(moby, &pvars->look_target, 6, 7, 1);
        return;
    }
    if (cutscene_joint_scale_enabled != 0) {
        *(f32 *)(pvar_bytes + 0x2C0) = 2.75f;
    }
    moby_look_at_update(moby, &pvars->look_target, 6, 7, ((u8 *)moby)[0x95] == 1 || moby->state == 4);
}
/* localdecomp:end func_L10_003B0788 */

/* localdecomp:start func_L10_003B0940 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x3];
    u8 b39;
    u8 pad3A[0x6];
    f32 f40;
    u8 pad44[0x14];
    u8 b58;
    u8 pad59[0x1];
    u8 b5A;
    u8 pad5B[0x15];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    u8 pad84[0x18];
    f32 f9C;
    f32 fA0;
    f32 fA4;
    s32 wA8;
    u8 padAC[0xC4];
    u8 b170;
    u8 pad171[0x1F];
    f32 f190;
    f32 f194;
    s16 h198;
    u8 pad19A[0x2];
    f32 f19C;
    u8 pad1A0[0x8];
    u8 b1A8;
    u8 pad1A9[0xF];
    f32 f1B8;
    f32 f1BC;
    u8 pad1C0[0x17];
    u8 b1D7;
    u8 pad1D8[0x17C];
    f32 f354;
    u8 pad358[0x10];
    f32 f368;
    u8 pad36C[0x24];
    s32 w390;
    s32 w394;
    u8 pad398[0x18];
    s32 w3B0;
    s32 w3B4;
    s16 h3B8;
    s16 h3BA;
    s32 w3BC;
    u8 pad3C0[0x14];
    s32 w3D4;
    s32 w3D8;
    s32 w3DC;
    u8 pad3E0[0x108];
    s32 w4E8;
    s32 w4EC;
    s32 w4F0;
    u8 pad4F4[0x8];
    s32 w4FC;
    u8 pad500[0x10];
    s32 w510;
    s32 w514;
    s32 w518;
    s32 w51C;
    V4_003AEE90 v520;
    u8 pad530[0x20];
    V4_003AEE90 v550;
} LureFollowerInitVars;

/* Initializes the creature: sets its movement and reaction tunables, clears its state variables,
   takes its current position as the goal and enters state 1. */
void lure_follower_init(void *moby_ptr) {
    M_003AEE90 *moby = moby_ptr;
    LureFollowerInitVars *pvars;

    pvars = (LureFollowerInitVars *)moby->pvars;
    pvars->f40 = 0.45f;
    pvars->b39 = 1;
    pvars->f70 = 0.3f;
    pvars->f74 = 0.3f;
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    pvars->f30 = 100.0f;
    pvars->h34 = 100;
    pvars->f368 = 1.0f;
    pvars->w390 = 0x21;
    pvars->w394 = 0x43;
    pvars->f354 = 0.87266463f;
    pvars->fA4 = 0.2f;
    pvars->f78 = 0.5f;
    pvars->f7C = 0.5f;
    pvars->f80 = 1.4835298f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392f;
    pvars->wA8 |= 0x80;
    walker_set_params(0.0064000003f, 0.020000001f, 0.0075398227f, 0.16755162f, moby);
    pvars->b170 = 0xA;
    pvars->b1A8 = 4;
    pvars->f190 = 0.3f;
    pvars->f194 = 0.45f;
    pvars->f19C = 0.15f;
    pvars->b1D7 = 1;
    pvars->f1B8 = 0.01f;
    pvars->f1BC = 0.02f;
    pvars->w510 = -1;
    pvars->h198 = 0;
    pvars->w3B0 = 0;
    pvars->w4EC = 0;
    pvars->w4E8 = 0;
    pvars->w4F0 = 0;
    pvars->w3BC = 0;
    pvars->h3B8 = 0;
    pvars->h3BA = 0;
    pvars->w4FC = 0;
    pvars->w518 = 0;
    pvars->w514 = 0;
    pvars->w51C = 0;
    pvars->w3D4 = 0;
    pvars->w3B4 = 0;
    pvars->w3D8 = 0;
    pvars->w3DC = 0;
    pvars->v550 = moby->pos;
    qzero(&pvars->v520);
    moby_set_state(moby, 1, 1);
}
/* localdecomp:end func_L10_003B0940 */
