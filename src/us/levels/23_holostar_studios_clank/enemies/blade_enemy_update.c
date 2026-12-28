#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/holostar_studios_clank_records.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"
#include "structs/weapons_types.h"
#include "structs/cuboid.h"
#include "structs/globals_camera.h"

/* NTSC-U version of `blade_enemy_update`: with regional timing. */


/* localdecomp:start func_L23_003ABF00 */

extern f32 blade_enemy_max_speeds_us[6] __attribute__((section(".sdata"))); __asm__(".extern D_L23_001DE230, 4");
extern f32 D_L23_001DE248_003ABF00[6] __attribute__((section(".sdata"))); __asm__(".extern D_L23_001DE248_003ABF00, 4");
extern f32 blade_enemy_knockback_distance_us; __asm__(".extern D_L23_001DE260, 4");
extern f32 blade_enemy_knockback_step_us; __asm__(".extern D_L23_001DE264, 4");
extern f32 blade_enemy_dodge_height; __asm__(".extern D_L23_001DE268, 4");
extern f32 blade_enemy_respawn_min_distance; __asm__(".extern D_L23_001DE26C, 4");
extern f32 D_L23_001DE274_003ABF00; __asm__(".extern D_L23_001DE274_003ABF00, 4");
extern f32 blade_enemy_hit_damage_us; __asm__(".extern D_L23_001DE278, 4");
extern f32 D_L23_001DE27C; __asm__(".extern D_L23_001DE27C, 4");
extern f32 blade_enemy_hit_damage_bonus_us; __asm__(".extern D_L23_001DE280, 4");
extern f32 D_L23_001DE288_003ABF00; __asm__(".extern D_L23_001DE288_003ABF00, 4");
extern f32 D_L23_001DE294_003ABF00; __asm__(".extern D_L23_001DE294_003ABF00, 4");
extern f32 blade_enemy_leap_peak_frame_us; __asm__(".extern D_L23_001DE298, 4");
extern f32 blade_enemy_leap_end_frame_us; __asm__(".extern D_L23_001DE29C, 4");
extern f32 blade_enemy_dodge_distance_us; __asm__(".extern D_L23_001DE2A4, 4");
extern f32 D_L23_001DE2A8_003ABF00; __asm__(".extern D_L23_001DE2A8_003ABF00, 4");
extern f32 blade_enemy_respawn_min_distance_us; __asm__(".extern D_L23_001DE2AC, 4");
extern f32 D_L23_001DE2B0_003ABF00; __asm__(".extern D_L23_001DE2B0_003ABF00, 4");
extern s32 blade_enemy_respawn_skip_node_us; __asm__(".extern D_L23_001DE2B8, 4");
extern struct Moby *holostar_boss_moby;
extern s32 hero_health_us[];
extern s32 hero_moby[];

extern struct Hero hero_us;
extern struct AreaTable *area_table_holostar_us; __asm__(".extern D_L23_001DEDCC, 16");
extern Cuboid *cuboid_array_holostar_us; __asm__(".extern D_L23_001DF2C0, 16");
extern u16 *moby_groups_holostar_us[];
extern u8 *moby_array_holostar_us;
extern s32 moby_group_count_holostar_us;
extern struct CameraTransform camera_transform_holostar_us[];
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 level_chunk_is_current_at(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern f32 fast_atan2_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 angle_wrap_us(f32);
extern f32 dist2_xy(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 timer_tick_us(void *);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 moby_anim_frame_number(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove_us(void *);
extern void moby_point_position_us(void *, s32, void *);
extern void walker_move_by(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void particle_spawn_three_phase_us(void *, void *, void *, u32, u32, s32, s32, s32, s32);
extern int point_in_cuboid_us(void *, int, int);
extern void ninjabot_throw(f32, void *, void *, void *, void *, s32, s32);
extern void blade_enemy_sense();
extern void blade_enemy_die_us(u8 *);
extern void blade_enemy_blade_hit();
extern void blade_enemy_trail_update();
extern void blade_enemy_tick(void *);
extern s32 blade_enemy_walk(u8 *, vu0_v4 *, f32, s32);


/* Update of an armed enemy that approaches the hero, draws and sheathes its blades and picks
   among melee, leaping, throwing and dodging attacks. A hit knocks it back; after dying it
   respawns at a node of its area away from the hero while it has respawns left. */
void blade_enemy_update_us(struct Moby *m)
{
    Vars_AD *v;
    Cls_AD *c;
    vu0_v4 t;
    vu0_v4 u;
    f32 d;
    f32 dist;
    f32 ratio;
    f32 r;
    f32 dsq;
    f32 dist5;
    f32 ang5;
    f32 dist6;
    f32 dist10;
    f32 ang10;
    f32 dir2;
    f32 spd2;
    f32 step19;
    s32 i;
    s32 j;
    s32 ok;
    s32 id;
    u16 *p;
    u8 *e;
    CuboidArea *path;
    Cuboid *n;

    if (level_chunk_is_current_at(&m->position) == 0) {
        return;
    }
    v = m->pvar;
    if (m->state == 1) {
        return;
    }
    blade_enemy_sense(m);
    switch (m->behavior) {
    case 2:
        if (moby_substate_entered(m) != 0) {
            if (v->unk_244 != 0) {
                moby_set_state(m, 10, -1);
            }
        }
        if (v->target_info.valid == 1) {
            moby_set_state(m, 5, 3);
        }
        break;
    case 3:
        if (moby_substate_entered(m) != 0) {
            if (v->unk_244 != 0) {
                moby_set_state(m, 10, -1);
            }
        }
        if (v->target_info.valid == 1) {
            moby_set_state(m, 11, 4);
        }
        break;
    case 4:
        if (moby_substate_entered(m) != 0) {
            v->unk_240 = 0;
            v->unk_21C = 0;
        }
        if (v->target_info.valid == 1) {
            t.x = fast_cos_us(fast_atan2_us(m->position.x - v->target_info.position.x, m->position.y - v->target_info.position.y)) * blade_enemy_dodge_height;
            t.y = fast_sin_us(fast_atan2_us(m->position.x - v->target_info.position.x, m->position.y - v->target_info.position.y)) * blade_enemy_dodge_height;
            t.z = 0.0f;
            vec_add_ab(&v->goal, &v->target_info.position.x, &t);
            v->yaw = fast_atan2_us(v->target_info.position.x - m->position.x, v->target_info.position.y - m->position.y);
        } else if (v->target_info.valid == 0) {
            if (moby_substate_entered(m) == 0) {
                if (hero_health_us[0] <= 0) {
                    moby_set_state(m, 0x13, 2);
                } else {
                    moby_set_state(m, 5, 3);
                }
            }
        }
        if (holostar_boss_moby != 0) {
            if (((Vars_AD *)holostar_boss_moby->pvar)->damage.health <= 0.0f) {
                blade_enemy_die_us((u8 *)m);
                moby_remove_us(m);
                return;
            }
        }
        break;
    case 0:
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
        break;
    }
    switch (m->state) {
    case 1:
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, rand_below_us(((Cls_AD *)m->pclass)->unk_48->unk_10), 10);
            }
            v->unk_214 = rand_int_us(0x12C, 0x258);
        }
        if (v->unk_214 > 0) {
        } else if (m->cur_seq != 1) {
            moby_anim_blend_us(m, 1, 0, 10);
        }
        if (m->prev_seq == m->cur_seq && m->prev_seq == 1 && (m->anim_flags & 2) != 0) {
            moby_anim_blend_us(m, 0, rand_below_us(((Cls_AD *)m->pclass)->unk_48->unk_10), 10);
            v->unk_214 = rand_int_us(0x12C, 0x258);
        }
        break;
    case 2:
        if ((*(unsigned long *)&m->update_dist & 0x104100000000UL) == 0x4100000000UL && m->collision == 0 &&
            dist2_xy(&m->position, &hero_us.pos) < 100.0f) {
            break;
        }
        if (moby_state_entered(m) != 0) {
            m->state_time = 0;
            m->mode_flags &= 0xFFBE;
            c = (Cls_AD *)m->pclass;
            m->mode_flags |= c->unk_44 & 0x1000;
            m->collision = c->collision;
            if (m->cur_seq != 0x20) {
                moby_anim_blend_us(m, 0x20, 0, 0);
            }
        }
        if ((m->anim_flags & 2) != 0 && m->prev_seq == m->cur_seq) {
            moby_set_state(m, 4, 2);
        }
        if (m->in_view != 0) {
            for (i = 0; i < 5; i++) {
                dir2 = rand_angle_us();
                spd2 = rand_range_us(0.0f, 0.10000001f);
                t.x = spd2 * fast_cos_us(dir2);
                t.y = spd2 * fast_sin_us(dir2);
                t.z = rand_range_us(0.10000001f, 0.26666668f) - spd2;
                t.w = 1.5f;
                vec_scale_us(&u, &t, 0.3f);
                u.w = 2.0f;
                particle_spawn_three_phase_us(&m->position, &t, &u, 0x80808080, 0x60808080, 15, 30, 15, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            if (v->unk_2B0 == 0) {
                moby_remove_us(m);
                return;
            }
            v->unk_2B0 = v->unk_2B0 - 1;
        }
        timer_tick_us(&v->timer);
        if (v->timer != 0) {
            break;
        }
        t = v->unk_290;
        path = &((CuboidArea *)&area_table_holostar_us->paths)[v->path_index];
        for (j = 0; j < path->count; j++) {
            id = path->ids[j];
            n = &cuboid_array_holostar_us[id];
            if (j == blade_enemy_respawn_skip_node_us) {
                continue;
            }
            dsq = dist2_xy(&n->position, &hero_us.pos);
            if (dsq < blade_enemy_respawn_min_distance_us * blade_enemy_respawn_min_distance_us) {
                continue;
            }
            if (D_L23_001DE2B0_003ABF00 * D_L23_001DE2B0_003ABF00 < dsq) {
                continue;
            }
            if (fabs_asm(angle_sub_us(hero_us.rot.z, fast_atan2_us(n->position.x - hero_us.pos.x, n->position.y - hero_us.pos.y))) > 1.5707964f) {
                continue;
            }
            ok = 1;
            p = moby_groups_holostar_us[m->group];
            while (m->group != 0xFF && m->group <= moby_group_count_holostar_us && p != 0 &&
                   ((s16)p[-1] >= 0 || p == moby_groups_holostar_us[m->group])) {
                e = moby_array_holostar_us + ((*p & 0x7FFF) << 8);
                if (e == 0) {
                    break;
                }
                if ((struct Moby *)e != m) {
                    if (point_in_cuboid_us(e + 0x10, id, 0) != 0) {
                        ok = 0;
                        break;
                    }
                }
                p++;
            }
            if (ok != 0) {
                t = *(vu0_v4 *)&n->position;
                t.z = raycast_down_height_us(&t, 0, 0, 0.5f);
                break;
            }
        }
        qzero(&m->rotation);
        m->position = t;
        v->goal = t;
        v->damage.health = (f32)v->damage.max_health;
        v->yaw = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
        v->unk_218 = 0;
        v->unk_244 = 0;
        v->unk_21C = 0;
        v->unk_240 = 0;
        v->unk_228 = 0;
        v->unk_2BC = 0;
        moby_set_state(m, 2, 1);
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, rand_below_us(((Cls_AD *)m->pclass)->unk_4C->unk_10), 10);
            }
        }
        break;
    case 6:
        if (moby_state_entered(m) != 0) {
            if (v->unk_218 == 0) {
                dist5 = dist2_xy(&m->position, &v->goal);
                ang5 = fast_atan2_us(m->position.x - camera_transform_holostar_us->pos, m->position.y - camera_transform_holostar_us->y);
                ang5 = fabs_asm(angle_between_us(camera_transform_holostar_us->yaw, ang5));
                if (v->unk_220 != 0) {
                    if (dist5 > 200.0f) {
                        v->unk_218 = rand_below_us(2) ? 5 : 4;
                    } else if (ang5 > DEG_TO_RAD(30.0f)) {
                        v->unk_218 = 1;
                    } else {
                        v->unk_218 = rand_below_us(2) ? (v->unk_244 ? 5 : 2) : 4;
                    }
                } else if (dist5 > 100.0f) {
                    v->unk_218 = 4;
                } else {
                    v->unk_218 = 3;
                }
                v->unk_224 = dist5;
            }
            walker_set_params(m, D_L23_001DE248_003ABF00[v->unk_218], blade_enemy_max_speeds_us[v->unk_218], DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
            switch (v->unk_218) {
            case 1:
                if (m->cur_seq != 8) {
                    moby_anim_blend_us(m, 8, 0, 6);
                }
                break;
            case 2:
                if (m->cur_seq != 0x1D) {
                    moby_anim_blend_us(m, 0x1D, 0, 6);
                }
                break;
            case 3:
            case 4:
                moby_set_state(m, 7, -1);
                break;
            case 5:
                if (m->cur_seq != 0xB) {
                    moby_anim_blend_us(m, 0xB, 0, 6);
                }
                break;
            }
        } else if (m->prev_seq == m->cur_seq && (m->anim_flags & 2) != 0) {
            moby_set_state(m, 7, -1);
        }
        blade_enemy_walk((u8 *)m, &v->goal, v->yaw, v->unk_218);
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            if (m->prev_state != 6) {
                moby_set_state(m, 6, -1);
                break;
            }
            switch (v->unk_218) {
            case 1:
                if (m->cur_seq != 9) {
                    moby_anim_blend_us(m, 9, 0, 0);
                }
                break;
            case 2:
                if (m->cur_seq != 0x1E) {
                    moby_anim_blend_us(m, 0x1E, 0, 0);
                }
                break;
            case 3:
                if (m->cur_seq != 6) {
                    moby_anim_blend_us(m, 6, rand_below_us(((Cls_AD *)m->pclass)->unk_60->unk_10), 6);
                }
                break;
            case 4:
                if (m->cur_seq != 7) {
                    moby_anim_blend_us(m, 7, rand_below_us(((Cls_AD *)m->pclass)->unk_64->unk_10), 6);
                }
                break;
            case 5:
                if (m->cur_seq != 0xC) {
                    moby_anim_blend_us(m, 0xC, 0, 0);
                }
                break;
            }
        }
        if (blade_enemy_walk((u8 *)m, &v->goal, v->yaw, v->unk_218) == 0) {
            moby_set_state(m, 0xF, 4);
        }
        dist6 = dist2_xy(&m->position, &v->goal);
        if (v->walker.contact_moby == hero_moby[0] || dist6 < v->walker.stop_distance * v->walker.stop_distance) {
            moby_set_state(m, 8, -1);
        } else if (dist6 - v->unk_224 > 16.0f) {
            moby_set_state(m, 8, -1);
        }
        break;
    case 8:
        if ((v->unk_218 == 2 || v->unk_218 == 5) && (m->anim_flags & 2) == 0) {
            break;
        }
        if (moby_state_entered(m) != 0) {
            switch (v->unk_218) {
            case 1:
                if (m->cur_seq != 0xA) {
                    moby_anim_blend_us(m, 0xA, 0, 6);
                }
                break;
            case 2:
                if (m->cur_seq != 0x1F) {
                    moby_anim_blend_us(m, 0x1F, 0, 0);
                }
                break;
            case 5:
                if (m->cur_seq != 0xD) {
                    moby_anim_blend_us(m, 0xD, 0, 0);
                }
                break;
            case 3:
            case 4:
                break;
            }
            v->unk_218 = 0;
        } else if (m->prev_seq == m->cur_seq) {
            if ((m->anim_flags & 2) != 0) {
                switch (m->behavior) {
                case 2:
                    moby_set_state(m, 4, -1);
                    break;
                case 3:
                    moby_set_state(m, 5, -1);
                    break;
                case 4:
                    moby_set_state(m, 0xB, -1);
                    break;
                default:
                    moby_set_state(m, 4, 2);
                    break;
                }
            }
        }
        blade_enemy_walk((u8 *)m, &m->position, v->yaw, v->unk_218);
        break;
    case 9:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 0xE) {
                moby_anim_blend_us(m, 0xE, 0, 10);
            }
            v->unk_240 = 0;
        }
        blade_enemy_walk((u8 *)m, &m->position, v->yaw, v->unk_218);
        if (m->prev_seq != m->cur_seq) {
            break;
        }
        if (anim_frame_reached_us(m, 12.0f) != 0) {
            v->unk_244 = 1;
        }
        if (m->prev_seq == m->cur_seq && (m->anim_flags & 2) != 0) {
            switch (m->behavior) {
            case 2:
                moby_set_state(m, 4, -1);
                break;
            case 3:
                moby_set_state(m, 5, -1);
                break;
            case 4:
                moby_set_state(m, 0xB, -1);
                break;
            default:
                moby_set_state(m, 4, 2);
                break;
            }
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 0x12) {
                moby_anim_blend_us(m, 0x12, 0, 10);
            }
            v->unk_240 = 0;
        }
        if (m->prev_seq != m->cur_seq) {
            break;
        }
        if (anim_frame_reached_us(m, 27.0f) != 0) {
            v->unk_244 = 0;
        }
        if (m->prev_seq == m->cur_seq && (m->anim_flags & 2) != 0) {
            switch (m->behavior) {
            case 2:
                moby_set_state(m, 4, -1);
                break;
            case 3:
                moby_set_state(m, 5, -1);
                break;
            case 4:
                moby_set_state(m, 0xB, -1);
                break;
            default:
                moby_set_state(m, 4, 2);
                break;
            }
        }
        break;
    case 11:
        if (moby_state_entered(m) != 0) {
            v->unk_240 = v->unk_21C;
            v->unk_22C = 0;
            dist10 = dist2_xy(&m->position, &v->goal);
            ang10 = angle_between_us(hero_us.rot.z, fast_atan2_us(m->position.x - hero_us.pos.x, m->position.y - hero_us.pos.y));
            if (dist10 > 40.0f && v->unk_244 == 0 && rand_below_us(3) != 0) {
                moby_set_state(m, 0x10, -1);
            } else if (blade_enemy_respawn_min_distance * blade_enemy_respawn_min_distance < dist10) {
                if (v->unk_244 != 0 || rand_below_us(2) != 0) {
                    moby_set_state(m, 6, -1);
                } else {
                    moby_set_state(m, 9, -1);
                }
            } else if (v->unk_244 != 0) {
                if (v->unk_220 != 0 && ang10 < DEG_TO_RAD(30.0f) && rand_below_us(2) != 0 && v->unk_240 != 2) {
                    moby_set_state(m, 0x11, -1);
                } else if (v->unk_240 == 0 && rand_below_us(2) != 0) {
                    moby_set_state(m, 0x12, -1);
                } else if (rand_below_us(3) != 0) {
                    moby_set_state(m, 0xE, -1);
                } else if (v->unk_240 != 6) {
                    moby_set_state(m, 0xF, -1);
                } else {
                    moby_set_state(m, 0xA, -1);
                }
            } else {
                if (v->unk_220 != 0 && ang10 < DEG_TO_RAD(30.0f) && rand_below_us(2) != 0 && v->unk_240 != 2) {
                    moby_set_state(m, 0x11, -1);
                } else if (v->unk_240 == 0 && rand_below_us(2) != 0) {
                    moby_set_state(m, 0x12, -1);
                } else if (rand_below_us(3) != 0) {
                    moby_set_state(m, 0xC, -1);
                } else if (v->unk_240 != 4) {
                    moby_set_state(m, 0xD, -1);
                } else {
                    moby_set_state(m, 9, -1);
                }
            }
        }
        blade_enemy_walk((u8 *)m, &v->goal, v->yaw, v->unk_218);
        break;
    case 12:
        if (moby_state_entered(m) != 0) {
            v->unk_21C = 3;
            if (m->cur_seq != 0x13) {
                moby_anim_blend_us(m, 0x13, 0, 6);
            }
        }
        blade_enemy_walk((u8 *)m, &v->goal, v->yaw, v->unk_218);
        if (moby_anim_frame_number(m) < 20.0f && m->prev_seq == m->cur_seq) {
            ball_damage_pushed_at_joint(m, 4, D_L23_001DE274_003ABF00, 3, blade_enemy_hit_damage_us + (v->unk_220 != 0 ? blade_enemy_hit_damage_bonus_us : 0.0f), 1.0f, 0, 1, 0);
        }
        if (anim_frame_reached_us(m, 21.0f) != 0 && m->prev_seq == m->cur_seq) {
            moby_set_state(m, 0xB, -1);
        }
        break;
    case 13:
        if (moby_state_entered(m) != 0) {
            v->unk_21C = 4;
            if (m->cur_seq != 0x1C) {
                moby_anim_blend_us(m, 0x1C, 0, 6);
            }
        }
        blade_enemy_walk((u8 *)m, &v->goal, v->yaw, v->unk_218);
        if (moby_anim_frame_number(m) > 12.0f && m->prev_seq == m->cur_seq) {
            ball_damage_pushed_at_joint(m, 9, D_L23_001DE274_003ABF00, 7, blade_enemy_hit_damage_us + (v->unk_220 != 0 ? blade_enemy_hit_damage_bonus_us : 0.0f), 1.0f, 0, 1, 0);
            ball_damage_pushed_at_joint(m, 10, D_L23_001DE274_003ABF00, 7, blade_enemy_hit_damage_us + (v->unk_220 != 0 ? blade_enemy_hit_damage_bonus_us : 0.0f), 1.0f, 0, 1, 0);
            ball_damage_pushed_at_joint(m, 8, D_L23_001DE274_003ABF00, 7, blade_enemy_hit_damage_us + (v->unk_220 != 0 ? blade_enemy_hit_damage_bonus_us : 0.0f), 1.0f, 0, 1, 0);
        }
        if (anim_frame_reached_us(m, 30.0f) != 0 && m->prev_seq == m->cur_seq) {
            moby_set_state(m, 0xB, -1);
        }
        break;
    case 14:
        if (moby_state_entered(m) != 0) {
            v->unk_21C = 5;
            if (m->cur_seq != 0xF) {
                moby_anim_blend_us(m, 0xF, 0, 6);
            }
        }
        blade_enemy_walk((u8 *)m, &v->goal, v->yaw, v->unk_218);
        if (m->prev_seq == m->cur_seq) {
            blade_enemy_blade_hit(m);
        }
        if (anim_frame_reached_us(m, 20.0f) != 0 && m->prev_seq == m->cur_seq) {
            moby_set_state(m, 0xB, -1);
        }
        break;
    case 15:
        if (moby_state_entered(m) != 0) {
            v->vel_x = 0.0f;
            v->unk_21C = 5;
            v->pos_x = 0.0f;
            if (m->cur_seq != 0x1B) {
                moby_anim_blend_us(m, 0x1B, 0, 6);
            }
        }
        blade_enemy_walk((u8 *)m, &v->goal, v->yaw, v->unk_218);
        if (m->prev_seq != m->cur_seq) {
            break;
        }
        d = moby_anim_frame_number(m);
        if (d > 16.0f) {
            blade_enemy_blade_hit(m);
        }
        if (anim_frame_reached_us(m, 16.0f) != 0) {
            v->vel_x = 0.0f;
        }
        if (anim_frame_reached_us(m, 33.0f) != 0) {
            moby_set_state(m, 0xB, -1);
        }
        if (d > 8.0f && d < 16.0f) {
            approach_eased_us(&v->pos_x, &v->vel_x, 5.0f, 1.5625f, 0.25f, 1.0625f);
        }
        if (d > 16.0f && d < 24.0f) {
            approach_eased_us(&v->pos_x, &v->vel_x, 0.0f, (0.625f / 12.0f), 0.3125f, 0.9375f);
        }
        if (d > 8.0f && d < 24.0f) {
            t = m->position;
            t.z = raycast_down_height_us(&t, 0, 0, 0.5f) + v->pos_x;
            vec_sub_ab(&u, &t, &m->position);
            walker_move_by(m, &u);
        }
        break;
    case 16:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 0x14) {
                moby_anim_blend_us(m, 0x14, 0, 6);
            }
        }
        blade_enemy_walk((u8 *)m, &m->position, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y), 0);
        if (anim_frame_reached_us(m, 15.5f) != 0 && m->prev_seq == m->cur_seq) {
            moby_point_position_us(m, 4, &u);
            vec_sub_ab(&t, &v->goal, &u);
            vec_set_length_us(&t, &t, 0.4166667f);
            ninjabot_throw(D_L23_001DE27C, m, &t, &u, &m->rotation, 1, 0);
        }
        if (anim_frame_reached_us(m, 21.0f) != 0 && m->prev_seq == m->cur_seq) {
            moby_set_state(m, 0xB, -1);
        }
        break;
    case 18:
        if (moby_state_entered(m) != 0) {
            v->unk_21C = 1;
            if (v->unk_244 != 0) {
                if (m->cur_seq != 0x10) {
                    moby_anim_blend_us(m, 0x10, 0, 6);
                }
            } else if (m->cur_seq != 0x15) {
                moby_anim_blend_us(m, 0x15, 0, 6);
            }
        }
        blade_enemy_walk((u8 *)m, &m->position, m->rotation.z, 0);
        if ((m->anim_flags & 2) != 0 && m->prev_seq == m->cur_seq) {
            moby_set_state(m, 0xB, -1);
        }
        break;
    case 19:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 10);
            }
        }
        if ((m->anim_flags & 2) != 0 && m->prev_seq == m->cur_seq) {
            moby_set_state(m, 4, 2);
        }
        blade_enemy_walk((u8 *)m, &m->position, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y), 0);
        break;
    case 17:
        if (moby_state_entered(m) != 0) {
            switch (rand_below_us(4)) {
            case 0:
            case 1:
                if (m->cur_seq != 4) {
                    moby_anim_blend_us(m, 4, 0, 6);
                }
                v->pos.x = fast_cos_us(angle_add_us(1.5707964f, m->rotation.z)) * blade_enemy_dodge_distance_us;
                v->pos.y = fast_sin_us(angle_add_us(1.5707964f, m->rotation.z)) * blade_enemy_dodge_distance_us;
                v->pos.z = 0.0f;
                vec_add_ab(&v->pos, &v->pos, &m->position);
                v->pos.z = raycast_down_height_us(&v->pos, 0, 0, 0.5f);
                break;
            case 2:
            case 3:
                if (m->cur_seq != 3) {
                    moby_anim_blend_us(m, 3, 0, 6);
                }
                v->pos.x = fast_cos_us(angle_sub_us(1.5707964f, m->rotation.z)) * blade_enemy_dodge_distance_us;
                v->pos.y = fast_sin_us(angle_sub_us(1.5707964f, m->rotation.z)) * blade_enemy_dodge_distance_us;
                v->pos.z = 0.0f;
                vec_add_ab(&v->pos, &v->pos, &m->position);
                v->pos.z = raycast_down_height_us(&v->pos, 0, 0, 0.5f);
                break;
            case 4:
                if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 6);
                }
                v->pos.x = fast_cos_us(angle_add_us(3.1415927f, m->rotation.z)) * blade_enemy_dodge_distance_us;
                v->pos.y = fast_sin_us(angle_add_us(3.1415927f, m->rotation.z)) * blade_enemy_dodge_distance_us;
                v->pos.z = 0.0f;
                vec_add_ab(&v->pos, &v->pos, &m->position);
                v->pos.z = raycast_down_height_us(&v->pos, 0, 0, 0.5f);
                break;
            }
            if (__builtin_fabsf(v->pos.z - m->position.z) > 2.0f) {
                moby_set_state(m, 0xB, -1);
                break;
            }
            v->vel_x = 0.0f;
            v->unk_21C = 2;
            v->pos_x = 0.0f;
            v->position = m->position;
        }
        if (m->prev_seq != m->cur_seq) {
            break;
        }
        dist = moby_anim_frame_number(m);
        ratio = (dist - D_L23_001DE294_003ABF00) / (blade_enemy_leap_end_frame_us - D_L23_001DE294_003ABF00);
        if (ratio > 1.0f) {
            ratio = 1.0f;
        } else if (ratio < 0.0f) {
            ratio = 0.0f;
        }
        if (D_L23_001DE294_003ABF00 < dist && dist <= blade_enemy_leap_peak_frame_us) {
            v->pos_x = D_L23_001DE2A8_003ABF00 * sqrt_asm((dist - D_L23_001DE294_003ABF00) / (blade_enemy_leap_peak_frame_us - D_L23_001DE294_003ABF00));
        } else if (blade_enemy_leap_peak_frame_us < dist && dist <= blade_enemy_leap_end_frame_us) {
            r = (dist - blade_enemy_leap_peak_frame_us) / (blade_enemy_leap_end_frame_us - blade_enemy_leap_peak_frame_us);
            v->pos_x = D_L23_001DE2A8_003ABF00 * (1.0f - r * r);
        }
        if (v->pos_x > 0.0f) {
            vec_sub_ab(&t, &v->pos, &v->position);
            vec_scale_us(&t, &t, ratio);
            vec_add_ba(&t, &t, &v->position);
            t.z = v->pos.z + v->pos_x;
            vec_sub_ab(&u, &t, &m->position);
            walker_move_by(m, &u);
        } else {
            blade_enemy_walk((u8 *)m, &v->goal, v->yaw, 0);
        }
        if (anim_frame_reached_us(m, 34.0f) != 0) {
            moby_set_state(m, 0xB, -1);
        }
        break;
    case 20:
        if (moby_state_entered(m) != 0) {
            if (v->damage.health <= 0.0f) {
                blade_enemy_die_us((u8 *)m);
                moby_set_state(m, 3, 0);
                return;
            }
            if (v->unk_2B8 >= blade_enemy_knockback_distance_us) {
                if (m->cur_seq != 0x18) {
                    moby_anim_blend_us(m, 0x18, 0, 4);
                }
            } else if (m->cur_seq != 0x18) {
                moby_anim_blend_us(m, 0x18, 0, 4);
            }
            if (v->unk_220 != 0) {
                m->anim_speed = 1.5f;
            }
        }
        step19 = v->unk_2B8 < blade_enemy_knockback_step_us ? v->unk_2B8 : blade_enemy_knockback_step_us;
        v->unk_2B8 = v->unk_2B8 - step19;
        t.x = fast_cos_us(v->angle) * step19;
        t.y = fast_sin_us(v->angle) * step19;
        t.z = 0.0f;
        walker_move_by(m, &t);
        u.x = fast_cos_us(v->angle) * D_L23_001DE288_003ABF00;
        u.y = fast_sin_us(v->angle) * D_L23_001DE288_003ABF00;
        u.z = 0.0f;
        vec_add_ba(&u, &u, &m->position);
        u.z += D_L23_001DE288_003ABF00;
        ball_damage_pushed((u8 *)m, (u8 *)&u, 3, 0, 1, 0, D_L23_001DE288_003ABF00, 20.0f, 1.0f);
        if (m->prev_seq == m->cur_seq) {
            if ((m->anim_flags & 2) != 0) {
                moby_set_state(m, 5, 3);
            }
        }
        blade_enemy_walk((u8 *)m, &m->position, angle_wrap_us(v->angle + 3.1415927f), 0);
        break;
    }
    blade_enemy_trail_update(m);
    blade_enemy_tick(m);
}
/* localdecomp:end func_L23_003ABF00 */
