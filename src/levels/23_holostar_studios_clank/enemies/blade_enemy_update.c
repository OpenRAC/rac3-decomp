#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "names/variants/levels/23_holostar_studios_clank/enemies/blade_enemy_update.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/holostar_studios_clank_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"
#include "structs/weapons_types.h"
#include "structs/cuboid.h"
#include "structs/globals_camera.h"
typedef struct {
    /* 0x000 */ u8 pad0[0x228];
    /* 0x228 */ f32 blade_length;
    /* 0x22C */ u8 pad22C[0x244 - 0x22C];
    /* 0x244 */ s32 blades_out;
    /* 0x248 */ u8 pad248[0x2BC - 0x248];
    /* 0x2BC */ s32 trail_head;
    /* 0x2C0 */ vu0_v4 first_base[8];
    /* 0x340 */ vu0_v4 first_tip[8];
    /* 0x3C0 */ vu0_v4 second_base[8];
    /* 0x440 */ vu0_v4 second_tip[8];
} BladeEnemyBladeVars;
typedef struct {
    /* 0x000 */ u8 pad0[0x220];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 pad224[0x22C - 0x224];
    /* 0x22C */ void *victim;
    /* 0x230 */ u8 pad230[0x2BC - 0x230];
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ vu0_v4 unk_2C0[8];
    /* 0x340 */ vu0_v4 unk_340[8];
} BladeEnemyAttackVars;
typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 pad1C[0x14];
} BladeEnemyDamage;
typedef struct {
    /* 0x000 */ u8 pad0[0x220];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 pad224[0x238 - 0x224];
    /* 0x238 */ f32 texture_scroll;
    /* 0x23C */ u8 pad23C[0x2BC - 0x23C];
    /* 0x2BC */ s32 trail_head;
    /* 0x2C0 */ vu0_v4 first_base[8];
    /* 0x340 */ vu0_v4 first_tip[8];
    /* 0x3C0 */ vu0_v4 second_base[8];
    /* 0x440 */ vu0_v4 second_tip[8];
} BladeEnemyTrailVars;

/* localdecomp:start func_L23_003AD800 */
#include "vu0.h"
#include "structs/hero.h"

extern f32 blade_enemy_max_speeds[6] __attribute__((section(".sdata"))); __asm__(".extern D_L23_001DE1F0, 4");
extern f32 blade_enemy_accelerations[6] __attribute__((section(".sdata"))); __asm__(".extern D_L23_001DE208, 4");
extern f32 blade_enemy_knockback_distance; __asm__(".extern D_L23_001DE220, 4");
extern f32 blade_enemy_knockback_step; __asm__(".extern D_L23_001DE224, 4");
extern f32 blade_enemy_standoff_distance; __asm__(".extern D_L23_001DE228, 4");
extern f32 D_L23_001DE22C; __asm__(".extern D_L23_001DE22C, 4");
extern f32 blade_enemy_hit_radius; __asm__(".extern D_L23_001DE234, 4");
extern f32 blade_enemy_hit_damage; __asm__(".extern D_L23_001DE238, 4");
extern f32 D_L23_001DE23C; __asm__(".extern D_L23_001DE23C, 4");
extern f32 blade_enemy_hit_damage_bonus; __asm__(".extern D_L23_001DE240, 4");
extern f32 blade_enemy_radius; __asm__(".extern D_L23_001DE248, 4");
extern f32 blade_enemy_leap_start_frame; __asm__(".extern D_L23_001DE254, 4");
extern f32 blade_enemy_leap_peak_frame; __asm__(".extern D_L23_001DE258, 4");
extern f32 blade_enemy_leap_end_frame; __asm__(".extern D_L23_001DE25C, 4");
extern f32 blade_enemy_dodge_distance; __asm__(".extern D_L23_001DE264, 4");
extern f32 blade_enemy_dodge_height; __asm__(".extern D_L23_001DE268, 4");
extern f32 blade_enemy_respawn_min_distance; __asm__(".extern D_L23_001DE26C, 4");
extern f32 blade_enemy_respawn_max_distance; __asm__(".extern D_L23_001DE270, 4");
extern s32 blade_enemy_respawn_skip_node; __asm__(".extern D_L23_001DE278, 4");
extern struct Moby *holostar_boss_moby;
extern s32 hero_health[];
extern s32 hero_moby[];

extern struct Hero hero;
extern struct AreaTable *area_table; __asm__(".extern D_L23_001DED4C, 16");
extern Cuboid *cuboid_array_holostar; __asm__(".extern D_L23_001DF240, 16");
extern u16 *moby_groups[];
extern u8 *moby_array;
extern s32 moby_group_count_holostar;
extern struct CameraTransform camera_transform_holostar[];
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 level_chunk_is_current_at(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 dist2_xy(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick(void *);
extern s32 anim_frame_reached(void *, f32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 moby_anim_frame_number(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove(void *);
extern void moby_point_position(void *, s32, void *);
extern void walker_move_by(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void particle_spawn_three_phase(void *, void *, void *, u32, u32, s32, s32, s32, s32);
extern int point_in_cuboid(void *, int, int);
extern void ninjabot_throw(f32, void *, void *, void *, void *, s32, s32);
extern void blade_enemy_sense();
extern void blade_enemy_die(struct Moby *);
extern void blade_enemy_blade_hit();
extern void blade_enemy_trail_update();
extern void blade_enemy_tick(void *);
extern s32 blade_enemy_walk(struct Moby *, vu0_v4 *, f32, s32);


/* Update of an armed enemy that approaches the hero, draws and sheathes its blades and picks
   among melee, leaping, throwing and dodging attacks. A hit knocks it back; after dying it
   respawns at a node of its area away from the hero while it has respawns left. */
void blade_enemy_update(struct Moby *moby)
{
    Vars_AD *pvars;
    Cls_AD *cls;
    vu0_v4 t;
    vu0_v4 u;
    f32 charge_frame;
    f32 leap_frame;
    f32 leap_fraction;
    f32 r;
    f32 node_distance_sq;
    f32 goal_distance_sq;
    f32 camera_angle;
    f32 remaining_sq;
    f32 attack_distance_sq;
    f32 hero_angle;
    f32 spark_direction;
    f32 spark_speed;
    f32 knock_step;
    s32 i;
    s32 j;
    s32 node_free;
    s32 node;
    u16 *member;
    u8 *other;
    CuboidArea *area;
    Cuboid *cuboid;

    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    pvars = moby->pvar;
    if (moby->state == 1) {
        return;
    }
    blade_enemy_sense(moby);
    /* The sub-state +0x95 says which state to return to after an animation. */
    switch (moby->behavior) {
    case 2:
        if (moby_substate_entered(moby) != 0) {
            if (pvars->unk_244 != 0) {
                moby_set_state(moby, 10, -1);
            }
        }
        if (pvars->target_info.valid == 1) {
            moby_set_state(moby, 5, 3);
        }
        break;
    case 3:
        if (moby_substate_entered(moby) != 0) {
            if (pvars->unk_244 != 0) {
                moby_set_state(moby, 10, -1);
            }
        }
        if (pvars->target_info.valid == 1) {
            moby_set_state(moby, 11, 4);
        }
        break;
    case 4:
        if (moby_substate_entered(moby) != 0) {
            pvars->unk_240 = 0;
            pvars->unk_21C = 0;
        }
        if (pvars->target_info.valid == 1) {
            t.x = fast_cos(fast_atan2(moby->position.x - pvars->target_info.position.x, moby->position.y - pvars->target_info.position.y)) * blade_enemy_standoff_distance;
            t.y = fast_sin(fast_atan2(moby->position.x - pvars->target_info.position.x, moby->position.y - pvars->target_info.position.y)) * blade_enemy_standoff_distance;
            t.z = 0.0f;
            vec_add_ab(&pvars->goal, &pvars->target_info.position.x, &t);
            pvars->yaw = fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y);
        } else if (pvars->target_info.valid == 0) {
            if (moby_substate_entered(moby) == 0) {
                if (hero_health[0] <= 0) {
                    moby_set_state(moby, 0x13, 2);
                } else {
                    moby_set_state(moby, 5, 3);
                }
            }
        }
        if (holostar_boss_moby != 0) {
            if (((Vars_AD *)holostar_boss_moby->pvar)->damage.health <= 0.0f) {
                blade_enemy_die(moby);
                moby_remove(moby);
                return;
            }
        }
        break;
    case 0:
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        break;
    }
    switch (moby->state) {
    case 1:
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, rand_below(((Cls_AD *)moby->pclass)->unk_48->unk_10), 8);
            }
            pvars->unk_214 = rand_int(0xFA, 0x1F4);
        }
        if (pvars->unk_214 > 0) {
        } else if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 8);
        }
        if (moby->prev_seq == moby->cur_seq && moby->prev_seq == 1 && (moby->anim_flags & 2) != 0) {
            moby_anim_blend(moby, 0, rand_below(((Cls_AD *)moby->pclass)->unk_48->unk_10), 8);
            pvars->unk_214 = rand_int(0xFA, 0x1F4);
        }
        break;
    case 2:
        if ((*(unsigned long *)&moby->update_dist & 0x104100000000UL) == 0x4100000000UL && moby->collision == 0 &&
            dist2_xy(&moby->position, &hero.pos) < 100.0f) {
            break;
        }
        if (moby_state_entered(moby) != 0) {
            moby->state_time = 0;
            moby->mode_flags &= 0xFFBE;
            cls = moby->pclass;
            moby->mode_flags |= cls->unk_44 & 0x1000;
            moby->collision = cls->collision;
            if (moby->cur_seq != 0x20) {
                moby_anim_blend(moby, 0x20, 0, 0);
            }
        }
        if ((moby->anim_flags & 2) != 0 && moby->prev_seq == moby->cur_seq) {
            moby_set_state(moby, 4, 2);
        }
        if (moby->in_view != 0) {
            for (i = 0; i < 5; i++) {
                spark_direction = rand_angle();
                spark_speed = rand_range(0.0f, 0.120000005f);
                t.x = spark_speed * fast_cos(spark_direction);
                t.y = spark_speed * fast_sin(spark_direction);
                t.z = rand_range(0.120000005f, 0.32000002f) - spark_speed;
                t.w = 1.5f;
                vec_scale(&u, &t, 0.3f);
                u.w = 2.0f;
                particle_spawn_three_phase(&moby->position, &t, &u, 0x80808080, 0x60808080, 12, 25, 12, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (pvars->unk_2B0 == 0) {
                moby_remove(moby);
                return;
            }
            pvars->unk_2B0 = pvars->unk_2B0 - 1;
        }
        /* Dead: wait for the respawn timer, then reappear at a free node away from the hero. */
        timer_tick(&pvars->timer);
        if (pvars->timer != 0) {
            break;
        }
        t = pvars->unk_290;
        area = &((CuboidArea *)&area_table->paths)[pvars->path_index];
        for (j = 0; j < area->count; j++) {
            node = area->ids[j];
            cuboid = &cuboid_array_holostar[node];
            if (j == blade_enemy_respawn_skip_node) {
                continue;
            }
            node_distance_sq = dist2_xy(&cuboid->position, &hero.pos);
            if (node_distance_sq < blade_enemy_respawn_min_distance * blade_enemy_respawn_min_distance) {
                continue;
            }
            if (blade_enemy_respawn_max_distance * blade_enemy_respawn_max_distance < node_distance_sq) {
                continue;
            }
            if (fabs_asm(angle_sub(hero.rot.z, fast_atan2(cuboid->position.x - hero.pos.x, cuboid->position.y - hero.pos.y))) > 1.5707964f) {
                continue;
            }
            node_free = 1;
            member = moby_groups[moby->group];
            while (moby->group != 0xFF && moby->group <= moby_group_count_holostar && member != 0 &&
                   ((s16)member[-1] >= 0 || member == moby_groups[moby->group])) {
                other = moby_array + ((*member & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if ((struct Moby *)other != moby) {
                    if (point_in_cuboid(other + 0x10, node, 0) != 0) {
                        node_free = 0;
                        break;
                    }
                }
                member++;
            }
            if (node_free != 0) {
                t = *(vu0_v4 *)&cuboid->position;
                t.z = raycast_down_height_front(&t, 0, 0, 0.5f);
                break;
            }
        }
        qzero(&moby->rotation);
        moby->position = t;
        pvars->goal = t;
        pvars->damage.health = (f32)pvars->damage.max_health;
        pvars->yaw = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
        pvars->unk_218 = 0;
        pvars->unk_244 = 0;
        pvars->unk_21C = 0;
        pvars->unk_240 = 0;
        pvars->unk_228 = 0;
        pvars->unk_2BC = 0;
        moby_set_state(moby, 2, 1);
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, rand_below(((Cls_AD *)moby->pclass)->unk_4C->unk_10), 8);
            }
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            if (pvars->unk_218 == 0) {
                goal_distance_sq = dist2_xy(&moby->position, &pvars->goal);
                camera_angle = fast_atan2(moby->position.x - camera_transform_holostar->pos, moby->position.y - camera_transform_holostar->y);
                camera_angle = fabs_asm(angle_between(camera_transform_holostar->yaw, camera_angle));
                if (pvars->unk_220 != 0) {
                    if (goal_distance_sq > 200.0f) {
                        pvars->unk_218 = rand_below(2) ? 5 : 4;
                    } else if (camera_angle > 0.5235988f) {
                        pvars->unk_218 = 1;
                    } else {
                        pvars->unk_218 = rand_below(2) ? (pvars->unk_244 ? 5 : 2) : 4;
                    }
                } else if (goal_distance_sq > 100.0f) {
                    pvars->unk_218 = 4;
                } else {
                    pvars->unk_218 = 3;
                }
                pvars->unk_224 = goal_distance_sq;
            }
            walker_set_params(moby, blade_enemy_accelerations[pvars->unk_218], blade_enemy_max_speeds[pvars->unk_218], 0.0050265486f, 0.12566371f);
            switch (pvars->unk_218) {
            case 1:
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 5);
                }
                break;
            case 2:
                if (moby->cur_seq != 0x1D) {
                    moby_anim_blend(moby, 0x1D, 0, 5);
                }
                break;
            case 3:
            case 4:
                moby_set_state(moby, 7, -1);
                break;
            case 5:
                if (moby->cur_seq != 0xB) {
                    moby_anim_blend(moby, 0xB, 0, 5);
                }
                break;
            }
        } else if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2) != 0) {
            moby_set_state(moby, 7, -1);
        }
        blade_enemy_walk(moby, &pvars->goal, pvars->yaw, pvars->unk_218);
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            if (moby->prev_state != 6) {
                moby_set_state(moby, 6, -1);
                break;
            }
            switch (pvars->unk_218) {
            case 1:
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 0);
                }
                break;
            case 2:
                if (moby->cur_seq != 0x1E) {
                    moby_anim_blend(moby, 0x1E, 0, 0);
                }
                break;
            case 3:
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, rand_below(((Cls_AD *)moby->pclass)->unk_60->unk_10), 5);
                }
                break;
            case 4:
                if (moby->cur_seq != 7) {
                    moby_anim_blend(moby, 7, rand_below(((Cls_AD *)moby->pclass)->unk_64->unk_10), 5);
                }
                break;
            case 5:
                if (moby->cur_seq != 0xC) {
                    moby_anim_blend(moby, 0xC, 0, 0);
                }
                break;
            }
        }
        if (blade_enemy_walk(moby, &pvars->goal, pvars->yaw, pvars->unk_218) == 0) {
            moby_set_state(moby, 0xF, 4);
        }
        remaining_sq = dist2_xy(&moby->position, &pvars->goal);
        if (pvars->walker.contact_moby == hero_moby[0] || remaining_sq < pvars->walker.stop_distance * pvars->walker.stop_distance) {
            moby_set_state(moby, 8, -1);
        } else if (remaining_sq - pvars->unk_224 > 16.0f) {
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        if ((pvars->unk_218 == 2 || pvars->unk_218 == 5) && (moby->anim_flags & 2) == 0) {
            break;
        }
        if (moby_state_entered(moby) != 0) {
            switch (pvars->unk_218) {
            case 1:
                if (moby->cur_seq != 0xA) {
                    moby_anim_blend(moby, 0xA, 0, 5);
                }
                break;
            case 2:
                if (moby->cur_seq != 0x1F) {
                    moby_anim_blend(moby, 0x1F, 0, 0);
                }
                break;
            case 5:
                if (moby->cur_seq != 0xD) {
                    moby_anim_blend(moby, 0xD, 0, 0);
                }
                break;
            case 3:
            case 4:
                break;
            }
            pvars->unk_218 = 0;
        } else if (moby->prev_seq == moby->cur_seq) {
            if ((moby->anim_flags & 2) != 0) {
                switch (moby->behavior) {
                case 2:
                    moby_set_state(moby, 4, -1);
                    break;
                case 3:
                    moby_set_state(moby, 5, -1);
                    break;
                case 4:
                    moby_set_state(moby, 0xB, -1);
                    break;
                default:
                    moby_set_state(moby, 4, 2);
                    break;
                }
            }
        }
        blade_enemy_walk(moby, &moby->position, pvars->yaw, pvars->unk_218);
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0xE) {
                moby_anim_blend(moby, 0xE, 0, 8);
            }
            pvars->unk_240 = 0;
        }
        blade_enemy_walk(moby, &moby->position, pvars->yaw, pvars->unk_218);
        if (moby->prev_seq != moby->cur_seq) {
            break;
        }
        if (anim_frame_reached(moby, 12.0f) != 0) {
            pvars->unk_244 = 1;
        }
        if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2) != 0) {
            switch (moby->behavior) {
            case 2:
                moby_set_state(moby, 4, -1);
                break;
            case 3:
                moby_set_state(moby, 5, -1);
                break;
            case 4:
                moby_set_state(moby, 0xB, -1);
                break;
            default:
                moby_set_state(moby, 4, 2);
                break;
            }
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0x12) {
                moby_anim_blend(moby, 0x12, 0, 8);
            }
            pvars->unk_240 = 0;
        }
        if (moby->prev_seq != moby->cur_seq) {
            break;
        }
        if (anim_frame_reached(moby, 27.0f) != 0) {
            pvars->unk_244 = 0;
        }
        if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2) != 0) {
            switch (moby->behavior) {
            case 2:
                moby_set_state(moby, 4, -1);
                break;
            case 3:
                moby_set_state(moby, 5, -1);
                break;
            case 4:
                moby_set_state(moby, 0xB, -1);
                break;
            default:
                moby_set_state(moby, 4, 2);
                break;
            }
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_240 = pvars->unk_21C;
            pvars->unk_22C = 0;
            attack_distance_sq = dist2_xy(&moby->position, &pvars->goal);
            hero_angle = angle_between(hero.rot.z, fast_atan2(moby->position.x - hero.pos.x, moby->position.y - hero.pos.y));
            if (attack_distance_sq > 40.0f && pvars->unk_244 == 0 && rand_below(3) != 0) {
                moby_set_state(moby, 0x10, -1);
            } else if (D_L23_001DE22C * D_L23_001DE22C < attack_distance_sq) {
                if (pvars->unk_244 != 0 || rand_below(2) != 0) {
                    moby_set_state(moby, 6, -1);
                } else {
                    moby_set_state(moby, 9, -1);
                }
            } else if (pvars->unk_244 != 0) {
                if (pvars->unk_220 != 0 && hero_angle < 0.5235988f && rand_below(2) != 0 && pvars->unk_240 != 2) {
                    moby_set_state(moby, 0x11, -1);
                } else if (pvars->unk_240 == 0 && rand_below(2) != 0) {
                    moby_set_state(moby, 0x12, -1);
                } else if (rand_below(3) != 0) {
                    moby_set_state(moby, 0xE, -1);
                } else if (pvars->unk_240 != 6) {
                    moby_set_state(moby, 0xF, -1);
                } else {
                    moby_set_state(moby, 0xA, -1);
                }
            } else {
                if (pvars->unk_220 != 0 && hero_angle < 0.5235988f && rand_below(2) != 0 && pvars->unk_240 != 2) {
                    moby_set_state(moby, 0x11, -1);
                } else if (pvars->unk_240 == 0 && rand_below(2) != 0) {
                    moby_set_state(moby, 0x12, -1);
                } else if (rand_below(3) != 0) {
                    moby_set_state(moby, 0xC, -1);
                } else if (pvars->unk_240 != 4) {
                    moby_set_state(moby, 0xD, -1);
                } else {
                    moby_set_state(moby, 9, -1);
                }
            }
        }
        blade_enemy_walk(moby, &pvars->goal, pvars->yaw, pvars->unk_218);
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_21C = 3;
            if (moby->cur_seq != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 5);
            }
        }
        blade_enemy_walk(moby, &pvars->goal, pvars->yaw, pvars->unk_218);
        if (moby_anim_frame_number(moby) < 20.0f && moby->prev_seq == moby->cur_seq) {
            ball_damage_pushed_at_joint(moby, 4, blade_enemy_hit_radius, 3, blade_enemy_hit_damage + (pvars->unk_220 != 0 ? blade_enemy_hit_damage_bonus : 0.0f), 1.0f, 0, 1, 0);
        }
        if (anim_frame_reached(moby, 21.0f) != 0 && moby->prev_seq == moby->cur_seq) {
            moby_set_state(moby, 0xB, -1);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_21C = 4;
            if (moby->cur_seq != 0x1C) {
                moby_anim_blend(moby, 0x1C, 0, 5);
            }
        }
        blade_enemy_walk(moby, &pvars->goal, pvars->yaw, pvars->unk_218);
        if (moby_anim_frame_number(moby) > 12.0f && moby->prev_seq == moby->cur_seq) {
            ball_damage_pushed_at_joint(moby, 9, blade_enemy_hit_radius, 7, blade_enemy_hit_damage + (pvars->unk_220 != 0 ? blade_enemy_hit_damage_bonus : 0.0f), 1.0f, 0, 1, 0);
            ball_damage_pushed_at_joint(moby, 10, blade_enemy_hit_radius, 7, blade_enemy_hit_damage + (pvars->unk_220 != 0 ? blade_enemy_hit_damage_bonus : 0.0f), 1.0f, 0, 1, 0);
            ball_damage_pushed_at_joint(moby, 8, blade_enemy_hit_radius, 7, blade_enemy_hit_damage + (pvars->unk_220 != 0 ? blade_enemy_hit_damage_bonus : 0.0f), 1.0f, 0, 1, 0);
        }
        if (anim_frame_reached(moby, 30.0f) != 0 && moby->prev_seq == moby->cur_seq) {
            moby_set_state(moby, 0xB, -1);
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_21C = 5;
            if (moby->cur_seq != 0xF) {
                moby_anim_blend(moby, 0xF, 0, 5);
            }
        }
        blade_enemy_walk(moby, &pvars->goal, pvars->yaw, pvars->unk_218);
        if (moby->prev_seq == moby->cur_seq) {
            blade_enemy_blade_hit(moby);
        }
        if (anim_frame_reached(moby, 20.0f) != 0 && moby->prev_seq == moby->cur_seq) {
            moby_set_state(moby, 0xB, -1);
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            pvars->vel_x = 0.0f;
            pvars->unk_21C = 5;
            pvars->pos_x = 0.0f;
            if (moby->cur_seq != 0x1B) {
                moby_anim_blend(moby, 0x1B, 0, 5);
            }
        }
        blade_enemy_walk(moby, &pvars->goal, pvars->yaw, pvars->unk_218);
        if (moby->prev_seq != moby->cur_seq) {
            break;
        }
        charge_frame = moby_anim_frame_number(moby);
        if (charge_frame > 16.0f) {
            blade_enemy_blade_hit(moby);
        }
        if (anim_frame_reached(moby, 16.0f) != 0) {
            pvars->vel_x = 0.0f;
        }
        if (anim_frame_reached(moby, 33.0f) != 0) {
            moby_set_state(moby, 0xB, -1);
        }
        if (charge_frame > 8.0f && charge_frame < 16.0f) {
            approach_eased(&pvars->pos_x, &pvars->vel_x, 5.0f, 1.5625f, 0.25f, 1.0625f);
        }
        if (charge_frame > 16.0f && charge_frame < 24.0f) {
            approach_eased(&pvars->pos_x, &pvars->vel_x, 0.0f, 0.052083332f, 0.3125f, 0.9375f);
        }
        if (charge_frame > 8.0f && charge_frame < 24.0f) {
            t = moby->position;
            t.z = raycast_down_height_front(&t, 0, 0, 0.5f) + pvars->pos_x;
            vec_sub_ab(&u, &t, &moby->position);
            walker_move_by(moby, &u);
        }
        break;
    case 16:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0x14) {
                moby_anim_blend(moby, 0x14, 0, 5);
            }
        }
        blade_enemy_walk(moby, &moby->position, fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y), 0);
        if (anim_frame_reached(moby, 15.5f) != 0 && moby->prev_seq == moby->cur_seq) {
            moby_point_position(moby, 4, &u);
            vec_sub_ab(&t, &pvars->goal, &u);
            vec_set_length(&t, &t, 0.50000006f);
            ninjabot_throw(D_L23_001DE23C, moby, &t, &u, &moby->rotation, 1, 0);
        }
        if (anim_frame_reached(moby, 21.0f) != 0 && moby->prev_seq == moby->cur_seq) {
            moby_set_state(moby, 0xB, -1);
        }
        break;
    case 18:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_21C = 1;
            if (pvars->unk_244 != 0) {
                if (moby->cur_seq != 0x10) {
                    moby_anim_blend(moby, 0x10, 0, 5);
                }
            } else if (moby->cur_seq != 0x15) {
                moby_anim_blend(moby, 0x15, 0, 5);
            }
        }
        blade_enemy_walk(moby, &moby->position, moby->rotation.z, 0);
        if ((moby->anim_flags & 2) != 0 && moby->prev_seq == moby->cur_seq) {
            moby_set_state(moby, 0xB, -1);
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        if ((moby->anim_flags & 2) != 0 && moby->prev_seq == moby->cur_seq) {
            moby_set_state(moby, 4, 2);
        }
        blade_enemy_walk(moby, &moby->position, fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y), 0);
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            switch (rand_below(4)) {
            case 0:
            case 1:
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 5);
                }
                pvars->pos.x = fast_cos(angle_add(1.5707964f, moby->rotation.z)) * blade_enemy_dodge_distance;
                pvars->pos.y = fast_sin(angle_add(1.5707964f, moby->rotation.z)) * blade_enemy_dodge_distance;
                pvars->pos.z = 0.0f;
                vec_add_ab(&pvars->pos, &pvars->pos, &moby->position);
                pvars->pos.z = raycast_down_height_front(&pvars->pos, 0, 0, 0.5f);
                break;
            case 2:
            case 3:
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 5);
                }
                pvars->pos.x = fast_cos(angle_sub(1.5707964f, moby->rotation.z)) * blade_enemy_dodge_distance;
                pvars->pos.y = fast_sin(angle_sub(1.5707964f, moby->rotation.z)) * blade_enemy_dodge_distance;
                pvars->pos.z = 0.0f;
                vec_add_ab(&pvars->pos, &pvars->pos, &moby->position);
                pvars->pos.z = raycast_down_height_front(&pvars->pos, 0, 0, 0.5f);
                break;
            case 4:
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 5);
                }
                pvars->pos.x = fast_cos(angle_add(3.1415927f, moby->rotation.z)) * blade_enemy_dodge_distance;
                pvars->pos.y = fast_sin(angle_add(3.1415927f, moby->rotation.z)) * blade_enemy_dodge_distance;
                pvars->pos.z = 0.0f;
                vec_add_ab(&pvars->pos, &pvars->pos, &moby->position);
                pvars->pos.z = raycast_down_height_front(&pvars->pos, 0, 0, 0.5f);
                break;
            }
            if (__builtin_fabsf(pvars->pos.z - moby->position.z) > 2.0f) {
                moby_set_state(moby, 0xB, -1);
                break;
            }
            pvars->vel_x = 0.0f;
            pvars->unk_21C = 2;
            pvars->pos_x = 0.0f;
            pvars->position = moby->position;
        }
        if (moby->prev_seq != moby->cur_seq) {
            break;
        }
        leap_frame = moby_anim_frame_number(moby);
        leap_fraction = (leap_frame - blade_enemy_leap_start_frame) / (blade_enemy_leap_end_frame - blade_enemy_leap_start_frame);
        if (leap_fraction > 1.0f) {
            leap_fraction = 1.0f;
        } else if (leap_fraction < 0.0f) {
            leap_fraction = 0.0f;
        }
        if (blade_enemy_leap_start_frame < leap_frame && leap_frame <= blade_enemy_leap_peak_frame) {
            pvars->pos_x = blade_enemy_dodge_height * sqrt_asm((leap_frame - blade_enemy_leap_start_frame) / (blade_enemy_leap_peak_frame - blade_enemy_leap_start_frame));
        } else if (blade_enemy_leap_peak_frame < leap_frame && leap_frame <= blade_enemy_leap_end_frame) {
            r = (leap_frame - blade_enemy_leap_peak_frame) / (blade_enemy_leap_end_frame - blade_enemy_leap_peak_frame);
            pvars->pos_x = blade_enemy_dodge_height * (1.0f - r * r);
        }
        if (pvars->pos_x > 0.0f) {
            vec_sub_ab(&t, &pvars->pos, &pvars->position);
            vec_scale(&t, &t, leap_fraction);
            vec_add_ba(&t, &t, &pvars->position);
            t.z = pvars->pos.z + pvars->pos_x;
            vec_sub_ab(&u, &t, &moby->position);
            walker_move_by(moby, &u);
        } else {
            blade_enemy_walk(moby, &pvars->goal, pvars->yaw, 0);
        }
        if (anim_frame_reached(moby, 34.0f) != 0) {
            moby_set_state(moby, 0xB, -1);
        }
        break;
    case 20:
        if (moby_state_entered(moby) != 0) {
            if (pvars->damage.health <= 0.0f) {
                blade_enemy_die(moby);
                moby_set_state(moby, 3, 0);
                return;
            }
            if (pvars->unk_2B8 >= blade_enemy_knockback_distance) {
                if (moby->cur_seq != 0x18) {
                    moby_anim_blend(moby, 0x18, 0, 3);
                }
            } else if (moby->cur_seq != 0x18) {
                moby_anim_blend(moby, 0x18, 0, 3);
            }
            if (pvars->unk_220 != 0) {
                moby->anim_speed = 1.5f;
            }
        }
        if (pvars->unk_2B8 < blade_enemy_knockback_step) {
            knock_step = pvars->unk_2B8;
        } else {
            knock_step = blade_enemy_knockback_step;
        }
        pvars->unk_2B8 = pvars->unk_2B8 - knock_step;
        t.x = fast_cos(pvars->angle) * knock_step;
        t.y = fast_sin(pvars->angle) * knock_step;
        t.z = 0.0f;
        walker_move_by(moby, &t);
        u.x = fast_cos(pvars->angle) * blade_enemy_radius;
        u.y = fast_sin(pvars->angle) * blade_enemy_radius;
        u.z = 0.0f;
        vec_add_ba(&u, &u, &moby->position);
        u.z += blade_enemy_radius;
        ball_damage_pushed(moby, &u, 3, 0, 1, 0, blade_enemy_radius, 20.0f, 1.0f);
        if (moby->prev_seq == moby->cur_seq) {
            if ((moby->anim_flags & 2) != 0) {
                moby_set_state(moby, 5, 3);
            }
        }
        blade_enemy_walk(moby, &moby->position, angle_wrap_front(pvars->angle + 3.1415927f), 0);
        break;
    }
    blade_enemy_trail_update(moby);
    blade_enemy_tick(moby);
}
/* localdecomp:end func_L23_003AD800 */

/* localdecomp:start func_L23_003AF6E8 */
#include "vu0.h"
extern f32 blade_enemy_radius;
__asm__(".extern D_L23_001DE248, 4");
extern f32 blade_enemy_knockback_distance;
__asm__(".extern D_L23_001DE220, 4");
extern vu0_v4 coll_hit_point_holostar;
#include "structs/hero.h"
extern void blade_enemy_init(struct Moby *self);
extern void joint_layer_target_scale_by_flag(u8 *, void *, s32, s32, f32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern f32 vec_length(void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void moby_colour_pulse_update(void *, void *);
extern void enemy_roster_add(void *, s32);


/* Per-frame sensing of the blade enemy: initializes it in state 0, takes hits (flash, health,
   knockback velocity and the hit state), treats a fall of more than 10 below its home as death,
   and records the hero as its target. */
void blade_enemy_sense(struct Moby *moby)
{
    struct BladeEnemySenseVars *pvars = moby->pvar;
    struct MobyHit *hit;
    vu0_v4 knockback;
    vu0_v4 from;
    vu0_v4 to;
    f32 length;

    if (moby->state == 0) {
        blade_enemy_init(moby);
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer, 11, 1, 2.5f);
    hit = damage_queue_get(moby, 0x1170000, 0);
    if (hit != 0) {
        if (moby->state != 20) {
            pvars->damage.health -= hit->damage;
            pvars->unk_167 = 0xFF;
            moby_hit_flash_start_front(moby, pvars->pulse);
            if ((pvars->damage.health <= 0.0f || 10.0f <= hit->damage) && moby->behavior != 1 && moby->behavior != 0) {
                if (40.0f <= hit->damage && hit->attacker != 0) {
                    vec_sub_ba(&knockback, &moby->position, ((u8 *)hit->attacker) + 0x10);
                    knockback.z = 0.0f;
                    vec_set_length(&knockback, &knockback, blade_enemy_knockback_distance + blade_enemy_radius);
                    from = moby->position;
                    from.z += 1.0f;
                    vec_add_ab(&to, &from, &knockback);
                    if (coll_line(&from, &to, 0, moby, 0) != 0) {
                        vec_sub_ba(&knockback, &coll_hit_point_holostar, &moby->position);
                        knockback.z = 0.0f;
                        length = vec_length(&knockback);
                        if (blade_enemy_radius < length) {
                            vec_scale(&knockback, &knockback, (length - blade_enemy_radius) / length);
                        } else {
                            qzero(&knockback);
                        }
                    } else {
                        vec_scale(&knockback, &knockback, blade_enemy_knockback_distance / (blade_enemy_knockback_distance + blade_enemy_radius));
                    }
                    pvars->length = vec_length(&knockback);
                    pvars->angle = fast_atan2(knockback.x, knockback.y);
                }
                moby_set_state(moby, 20, -1);
            }
        }
        moby->hit = 0xFF;
    }
    if (moby->behavior == 0 && moby->position.z < pvars->unk_298 - 10.0f) {
        *(s32 *)&pvars->damage.health = 0;
        moby_set_state(moby, 20, -1);
    }
    moby_colour_pulse_update(moby, pvars->pulse);
    enemy_roster_add(moby, 3);
    pvars->target_info.target = hero.body_moby;
    pvars->target_info.valid = 1;
    pvars->target_info.position = hero.pos;
}
/* localdecomp:end func_L23_003AF6E8 */

/* localdecomp:start func_L23_003AF9B8 */
__asm__(".extern D_L23_001DE244, 4");
__asm__(".extern D_L23_001DE248, 4");
extern f32 blade_enemy_strong_health_scale;

/* Sets up the blade enemy's pvars: health (75 unless preset, scaled for the stronger variant),
   walker settings, home position and counters. Then moves to state 1 if it has a moby group,
   else to state 4. */
void blade_enemy_init(struct Moby *moby)
{
    struct BladeEnemyVars *pvars = moby->pvar;

    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    pvars->damage.aim_height = 1.0f;
    pvars->damage.hit_sound = 0;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 0x4B;
        pvars->damage.health = 75.0f;
    }
    if (pvars->unk_220 != 0) {
        pvars->damage.health *= blade_enemy_strong_health_scale;
        pvars->damage.max_health = pvars->damage.health;
    }
    pvars->walker.radius = blade_enemy_radius;
    pvars->walker.stop_distance = 0.5f;
    pvars->walker.clearance = pvars->walker.radius;
    pvars->walker.step_up = 1.0f;
    pvars->walker.step_down = 1.5f;
    pvars->walker.max_slope = 1.4835298f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.00392f;
    *(vu0_v4 *)&pvars->start_position = *(vu0_v4 *)&moby->position;
    *(vu0_v4 *)&pvars->unk_290 = *(vu0_v4 *)&moby->position;
    pvars->rotation_z = moby->rotation.z;
    pvars->unk_218 = 0;
    pvars->unk_244 = 0;
    pvars->unk_21C = 0;
    pvars->unk_240 = 0;
    pvars->unk_228 = 0;
    pvars->unk_2BC = 0;
    pvars->unk_210 = 0;
    if (moby->group != 0xFF)
        moby_set_state(moby, 1, 0);
    else
        moby_set_state(moby, 4, 2);
}
/* localdecomp:end func_L23_003AF9B8 */

/* localdecomp:start func_L23_003AFAF0 */
#include "vu0.h"
__asm__(".extern D_L23_001DE250, 4");
__asm__(".extern D_L23_001DE274, 4");
extern f32 blade_enemy_blade_length;
extern s32 blade_enemy_trail_points;
extern f32 approach_float(f32 *, f32, f32);
extern void moby_joint_matrix(void *, s32, void *);
extern void draw_callback2_add(void *, void *);
void blade_enemy_blades_draw(void *);

/* Advances the blade trails: grows the blade length while the blades are out and shrinks it
   otherwise, records the base and tip of the blades at joints 1 and 3 in a ring buffer, and
   queues the draw callback while the length is above 0. */
void blade_enemy_trail_update(struct Moby *moby)
{
    BladeEnemyBladeVars *pvars = *(BladeEnemyBladeVars **)&moby->pvar;
    u8 joint_matrix[0x40];
    vu0_v4 blade;

    if (pvars->blades_out != 0) {
        approach_float(&pvars->blade_length, blade_enemy_blade_length, blade_enemy_blade_length / 60.0f);
    } else {
        approach_float(&pvars->blade_length, 0.0f, blade_enemy_blade_length / 30.0f);
    }
    if (++pvars->trail_head >= blade_enemy_trail_points) {
        pvars->trail_head = 0;
    }
    moby_joint_matrix(moby, 0, joint_matrix);
    vec_set_length(&blade, joint_matrix, pvars->blade_length);
    moby_point_position(moby, 1, &pvars->first_base[pvars->trail_head]);
    moby_point_position(moby, 3, &pvars->second_base[pvars->trail_head]);
    vec_add_ba(&pvars->first_tip[pvars->trail_head], &pvars->first_base[pvars->trail_head], &blade);
    vec_sub_ba(&pvars->second_tip[pvars->trail_head], &pvars->second_base[pvars->trail_head], &blade);
    if (0.0f < pvars->blade_length) {
        draw_callback2_add(blade_enemy_blades_draw, moby);
    }
}
/* localdecomp:end func_L23_003AFAF0 */

/* localdecomp:start func_L23_003AFC40 */
#include "vu0.h"
__asm__(".extern D_L23_001DE238, 4");
extern f32 blade_enemy_hit_damage;
extern struct CollResult coll_hit_result;
__asm__(".extern D_L23_001E8780, 16");
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Checks the line of a blade for a hit during an attack, passing a damage record; when it meets
   something new it spawns a small burst at the contact point. */
void blade_enemy_blade_hit(struct Moby *moby)
{
    BladeEnemyAttackVars *pvars;
    vu0_v4 push;
    vu0_v4 forward;
    BladeEnemyDamage damage;
    void *victim;
    s32 color;

    pvars = *(BladeEnemyAttackVars **)&moby->pvar;
    vec_scale(&forward, moby->matrix, 3.0f);
    vec_sub_ab(&push, &forward, &pvars->unk_2C0[pvars->unk_2BC]);
    vec_set_length(&push, &push, 2.5f);
    push.z = 1.0f;
    push.w = 5627.9248f;
    damage_info_fill(&damage, moby, moby->state == 0xF ? 7 : 3, blade_enemy_hit_damage + blade_enemy_hit_damage, &push);
    damage.unk_18 = 0;
    damage.unk_19 = 1;
    damage.unk_1A = *(u16 *)&moby->oclass;
    if (coll_line(&pvars->unk_2C0[pvars->unk_2BC], &pvars->unk_340[pvars->unk_2BC], 9, moby, &damage) != 0) {
        victim = coll_hit_result.moby;
        if (victim != pvars->victim && victim != 0) {
            pvars->victim = victim;
            color = pvars->unk_220 ? 0x60000080 : 0x60008080;
            explosion_spawn((&coll_hit_result.pos), 0.4f, 0, 0, 0xF, 0, 1, 0xF, 0, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0, 0, color, color, color, color, color, color, color, color, 0, 0);
        }
    }
}
/* localdecomp:end func_L23_003AFC40 */

/* localdecomp:start func_L23_003AFE10 */
extern f32 blade_enemy_knockback_step;
__asm__(".extern D_L23_001DE224, 4");
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_debris_throw(void *, s32, u8 *, s32, s32, f32, f32, f32, f32, u8, f32, f32, s32, s32, f32);
extern void moby_killed(void *, s32, s32);

/* The blade enemy's death: plays sound 0, throws its pieces along the knockback, starts the
   respawn timer, sheathes the blades, awards the kill when no respawns are left and spawns an
   explosion. */
void blade_enemy_die(struct Moby *moby)
{
    struct BladeEnemyVars *pvars = moby->pvar;
    f32 velocity[4];

    velocity[0] = fast_cos(pvars->angle) *
           (blade_enemy_knockback_step < pvars->unk_2B8 ? blade_enemy_knockback_step * 0.5f : pvars->unk_2B8 * 0.5f);
    velocity[1] = fast_sin(pvars->angle) *
           (blade_enemy_knockback_step < pvars->unk_2B8 ? blade_enemy_knockback_step * 0.5f : pvars->unk_2B8 * 0.5f);
    velocity[2] = 0.0f;
    moby_play_sound(0, 0, moby);
    moby_debris_throw(moby, 0x3FF, (u8 *)velocity, 3, 3, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 1.0f);
    pvars->unk_210 = 200;
    pvars->unk_228 = 0;
    pvars->unk_244 = 0;
    if (pvars->unk_2B0 == 0)
        moby_killed(moby, 0, 3);
    explosion_spawn(&moby->position, 2.0f, 1, 10, 20, 0, 4, 20, 2, 0.0f, 0.0f, 0.0f,
                      1, 1, 1, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
}
/* localdecomp:end func_L23_003AFE10 */

/* localdecomp:start func_L23_003B0010 */

/* Moves every member of moby group idx that is in state 1 to state 2, waking the group. */
void moby_group_wake(s32 moby_group) {
    u16 *member;
    struct Moby *moby;

    if (moby_group < 0) {
        return;
    }
    member = moby_groups[moby_group];
    while ((moby_group & 0xFF) != 0xFF && moby_group <= moby_group_count_holostar && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby_group])) {
        moby = moby_array + ((*member & 0x7FFF) << 8);
        if (moby == 0) {
            return;
        }
        if (moby->state == 1) {
            moby_set_state(moby, 2, 1);
        }
        member++;
    }
}
/* localdecomp:end func_L23_003B0010 */

/* localdecomp:start func_L23_003B0110 */
extern void walker_step_in_place_yaw(void *, f32);
extern s32 walker_turn_towards(void *, f32);
extern void walker_step_facing_point(void *, void *);
extern s32 area_waypoint_find(struct Moby *, s32, f32 *, void *, void *, s32);

/* Walks the blade enemy toward goal by way of its area's nodes. With mode 0 it only turns in
   place to the given yaw. Returns 0 if it is more than 1 from the goal (squared) and barely got
   closer or farther, that is, stuck; else 1. */
s32 blade_enemy_walk(struct Moby *moby, vu0_v4 *goal, f32 yaw, s32 move_mode) {
    struct BladeEnemyWalkVars *pvars = moby->pvar;
    vu0_v4 waypoint;
    f32 distance_before;
    f32 distance_after;
    if (move_mode == 0) {
        walker_step_in_place_yaw(moby, yaw);
        walker_turn_towards(moby, yaw);
        return 1;
    }
    waypoint = *goal;
    area_waypoint_find(moby, pvars->area_index, (f32 *)&waypoint, pvars->waypoint_out, pvars->current_node_out, 0);
    distance_before = dist2_xy(&waypoint, &moby->position);
    walker_step_facing_point(moby, &waypoint);
    distance_after = dist2_xy(&waypoint, &moby->position);
    return !(distance_before > 1.0f && __builtin_fabsf(distance_after - distance_before) < 0.01f);
}
/* localdecomp:end func_L23_003B0110 */

/* localdecomp:start func_L23_003B0200 */
#include "common.h"
#include "vu0.h"
extern struct AreaTable *area_table;
__asm__(".extern D_L23_001DED4C, 16");
extern Cuboid *cuboid_array_holostar;
__asm__(".extern D_L23_001DF240, 16");
extern f32 blade_enemy_waypoint_radius;
__asm__(".extern D_L23_001DE24C, 4");

/* Picks where to walk next toward a goal within an area: the goal itself if the line to it is
   clear (unless flag is set), else the visible area node nearest the goal, written back to out.
   Returns 0 only when no node qualifies and out is already close to the last waypoint. */
s32 area_waypoint_find(struct Moby *moby, s32 area_index, f32 *goal, void *waypoint_out, void *current_node_out, s32 skip_direct)
{
    vu0_v4 *waypoint = waypoint_out;
    s32 *current_node = current_node_out;
    CuboidArea *area;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 dir;
    f32 distance_sq;
    f32 node_distance_sq;
    f32 best_distance_sq;
    s32 best;
    s32 i;
    s32 node;
    Cuboid *cuboid;

    if (area_index >= 0 && area_index < area_table->count) {
    area = &((CuboidArea *)&area_table->paths)[area_index];
    from = *(vu0_v4 *)&moby->position;
    to = *(vu0_v4 *)goal;
    from.z += 1.0f;
    to.z += 1.0f;
    distance_sq = dist2_xy(&from, &to);
    vec_sub_ab(&dir, &to, &from);
    vec_scale(&dir, &dir, sqrt_asm(distance_sq));
    if (skip_direct == 0 && coll_line(&from, &to, 0, moby, 0) == 0) {
        *current_node = -1;
        *waypoint = *(vu0_v4 *)goal;
        return 1;
    }
    best_distance_sq = distance_sq * 4.0f;
    best = -1;
    for (i = 0; i < area->count; i++) {
        node = area->ids[i];
        cuboid = &cuboid_array_holostar[node];
        if (node == *current_node)
            continue;
        if (point_in_cuboid(&from, node, 0) != 0) {
            *current_node = area->ids[i];
            continue;
        }
        node_distance_sq = dist2_xy(&to, &cuboid->position);
        if (best_distance_sq < node_distance_sq)
            continue;
        if (coll_line(&from, &cuboid->position, 0, moby, 0) != 0)
            continue;
        best_distance_sq = node_distance_sq;
        best = i;
    }
    if (best < 0) {
        if (dist2_xy(goal, waypoint) > blade_enemy_waypoint_radius * blade_enemy_waypoint_radius)
            *(vu0_v4 *)goal = *waypoint;
        else
            return 0;
    } else {
        *(vu0_v4 *)goal = cuboid_array_holostar[area->ids[best]].position;
    }
    }
    return 1;
}
/* localdecomp:end func_L23_003B0200 */

/* localdecomp:start func_L23_003B0480 */
__asm__(".extern D_L23_001DE288, 4");
__asm__(".extern D_L23_001DE288, 4");
__asm__(".extern D_L23_001DE28C, 4");
__asm__(".extern D_L23_001DE290, 4");
__asm__(".extern D_L23_001DE294, 4");
__asm__(".extern D_L23_001DE274, 4");
extern s32 blade_enemy_beam_texture;
extern f32 blade_enemy_beam_inner_width;
extern f32 blade_enemy_beam_outer_width;
extern s32 blade_enemy_trail_texture;
extern void fx_beam(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, f32);
extern void ribbon_trail_draw(void *, void *, s32, s32, s32, s32, s32, s32, s32);

/* Draw callback of the blade enemy: draws each blade as two layered beams with a scrolling
   texture, then the ribbon trail behind each. The colors differ for the stronger variant. */
void blade_enemy_blades_draw(void *moby)
{
    BladeEnemyTrailVars *pvars = *(BladeEnemyTrailVars **)&((struct Moby *)moby)->pvar;
    vu0_v4 from;
    vu0_v4 to;
    s32 trail_color;
    u32 outer_color;
    u32 inner_color;

    outer_color = pvars->unk_220 ? 0x60000080 : 0x60008080;
    inner_color = pvars->unk_220 ? 0x70707080 : 0x70608080;
    trail_color = pvars->unk_220 ? 0x101080 : 0x6666;
    pvars->texture_scroll -= 0.1f;
    if (pvars->texture_scroll <= -8.0f) {
        pvars->texture_scroll += 8.0f;
    }
    from = *(pvars->first_base + pvars->trail_head);
    to = *(pvars->first_tip + pvars->trail_head);
    fx_beam(&from, &to, blade_enemy_beam_texture, 1, blade_enemy_beam_outer_width, 0.75f, outer_color, outer_color, outer_color, outer_color, pvars->texture_scroll);
    from = *(pvars->second_base + pvars->trail_head);
    to = *(pvars->second_tip + pvars->trail_head);
    fx_beam(&from, &to, blade_enemy_beam_texture, 1, blade_enemy_beam_outer_width, 0.75f, outer_color, outer_color, outer_color, outer_color, pvars->texture_scroll);
    from = *(pvars->first_base + pvars->trail_head);
    to = *(pvars->first_tip + pvars->trail_head);
    fx_beam(&from, &to, blade_enemy_beam_texture, 1, blade_enemy_beam_inner_width, 0.75f, inner_color, inner_color, inner_color, inner_color, pvars->texture_scroll);
    from = *(pvars->second_base + pvars->trail_head);
    to = *(pvars->second_tip + pvars->trail_head);
    fx_beam(&from, &to, blade_enemy_beam_texture, 1, blade_enemy_beam_inner_width, 0.75f, inner_color, inner_color, inner_color, inner_color, pvars->texture_scroll);
    ribbon_trail_draw(pvars->first_tip, pvars->first_base, blade_enemy_trail_points, pvars->trail_head, 2, trail_color, 0x4C, 0x26, blade_enemy_trail_texture);
    ribbon_trail_draw(pvars->second_tip, pvars->second_base, blade_enemy_trail_points, pvars->trail_head, 2, trail_color, 0x4C, 0x26, blade_enemy_trail_texture);
}
/* localdecomp:end func_L23_003B0480 */

