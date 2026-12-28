#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/enemies_types.h"
#include "structs/enemy.h"

typedef struct {
    /* 0x00 */ char p[0x10];
    /* 0x10 */ vu0_q v;
    /* 0x20 */ char q[0x68-0x20];
    /* 0x68 */ EnemyAwaitsLaunchView *b;
} A;

/* localdecomp:start func_L19_003BEBB0 */

typedef struct {
    u8 pad0[0x30];
    f32 probeRange;
    f32 probeOffset;
    u8 pad38[0x48];
    vu0_v4 velocity;
    vu0_v4 rotation;
    u8 padA0[0x10];
    f32 groundSnap;
} MoveState;
__asm__(".extern D_L19_001DE87C, 4");
__asm__(".extern D_L19_001DE884, 4");
__asm__(".extern D_L19_001DE888, 4");
__asm__(".extern D_L19_001DE88C, 4");
__asm__(".extern D_L19_001DE890, 4");
__asm__(".extern D_L19_001DE894, 4");
__asm__(".extern D_L19_001DE898, 4");
__asm__(".extern D_L19_001DE89C, 4");
__asm__(".extern D_L19_001DE8A0, 4");
__asm__(".extern D_L19_001DE8B0, 4");
__asm__(".extern D_L19_001DE8B8, 4");
extern f32 launched_enemy_arrive_distance_us;
extern s32 launched_enemy_launch_particle_count_us;
extern f32 launched_enemy_hop_back_lift_us;
extern f32 launched_enemy_hop_back_speed_us;
extern f32 launched_enemy_side_hop_lift_us;
extern f32 launched_enemy_side_hop_speed_us;
extern f32 launched_enemy_side_hop_probe_distance_us;
extern f32 launched_enemy_launch_lift_us;
extern f32 launched_enemy_strike_range_squared_us;
extern f32 launched_enemy_standoff_distance_us;
extern s32 launched_enemy_attack_delay_frames_us;
extern u8 *map_path_table_thran_us[];
extern u8 hero_position_us[];
extern u8 *D_001A73E8[];
extern s32 level_chunk_is_current_at(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void moby_remove_us(void *);
extern void launched_enemy_hits_and_target(void *);
extern void moby_set_state(void *, s32, s32);
extern void launched_enemy_wake_group(u8 *);
extern s32 moby_substate_entered(void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 moby_state_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_int_us(s32, s32);
extern f32 moby_anim_frame_number(u8 *);
extern s32 walker_move_by(void *, void *);
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 rand_range_us(f32, f32);
extern u8 *particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 angle_add_us(f32, f32);
extern void launched_enemy_fly(char *);
extern void vec_jitter_us(void *, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 rand_below_us(s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 fast_atan2_us(f32, f32);
/* The PAL actor passes heading in f12 and mode in a2 through separate argument banks. */
extern void launched_enemy_move_us(void *, void *, f32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern f32 angle_wrap_us(f32);
extern void launched_enemy_melee_hit(u8 *);
extern void launched_enemy_stand(char *);
extern s32 enemy_knockback_update(void *, MoveState *);
extern void launched_enemy_die(void *);
extern void launched_enemy_end_frame(void *);
extern void launched_enemy_remove(A *);

/*
 * Main update of the class 0x1C13 enemy: waits dormant, is launched and lands, idles or patrols,
 * approaches the target, strikes and leaps, and dies or returns home when its health is gone. The
 * movement helpers also use the velocity, rotation and ground snap fields.
 */
void launched_enemy_update_us(struct Moby *obj) {
    struct LaunchedEnemyVars *p;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;

    if (level_chunk_is_current_at(&obj->position) == 0)
        return;
    p = obj->pvar;
    if (obj->state == 0 && vec_distance_xy_us(&obj->position, hero_position_us) < 9.0f) {
        moby_remove_us(obj);
        return;
    }
    launched_enemy_hits_and_target(obj);
    if (obj == 0 || obj->state == 0xFE || obj->state == 0xFD)
        return;
    if (obj->state != 0x10) {
        switch (obj->behavior) {
        case 1:
        case 2:
        case 3:
            break;
        case 4:
            if (p->target_info.valid == 1) {
                moby_set_state(obj, 9, 6);
                launched_enemy_wake_group(obj);
            }
            break;
        case 5:
            if (moby_substate_entered(obj) != 0)
                p->unk_416 = 600;
            if (p->target_info.valid == 1) {
                moby_set_state(obj, 9, 6);
                launched_enemy_wake_group(obj);
            }
            if (p->unk_416 <= 0)
                moby_set_state(obj, 6, 4);
            break;
        case 6:
            if (p->target_info.valid == 0)
                moby_set_state(obj, 8, 5);
            if (p->target_info.target != 0) {
                struct DamageRecord *q = moby_damage_record_us(p->target_info.target);
                if (q != 0)
                    q->unk_31[0] = 0xFF;
            }
            break;
        case 7:
            if (moby_substate_entered(obj) != 0)
                launched_enemy_wake_group(obj);
            break;
        }
    }
    switch (obj->state) {
    case 1:
        if (moby_state_entered(obj) != 0) {
            obj->collision = 0;
            obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(obj, 1);
        }
        break;
    case 2:
        if (moby_state_entered(obj) != 0) {
            obj->collision = 0;
            obj->mode_flags &= 0xEFFF;
            p->damage.life_state = 3;
            if (obj->cur_seq != 2)
                moby_anim_blend_us(obj, 2, 0, 0);
        }
        if (p->target_info.valid == 1) {
            launched_enemy_wake_group(obj);
            moby_set_state(obj, 3, -1);
        }
        launched_enemy_stand((char *)obj);
        break;
    case 3:
        if (moby_state_entered(obj) != 0)
            p->timer = rand_int_us(0x1E, 0x5A);
        if (p->timer <= 0)
            moby_set_state(obj, 4, -1);
        break;
    case 4: {
        s32 i;
        f32 d;
        f32 t;
        f32 a;
        f32 r;
        f32 h;
        s32 n;
        s32 k;
        if (moby_state_entered(obj) != 0) {
            obj->collision = obj->pclass->collision;
            obj->mode_flags |= 0x1000;
            if (obj->cur_seq != 3)
                moby_anim_blend_us(obj, 3, 0, 0);
        }
        if (obj->cur_seq == 3 && obj->prev_seq == obj->cur_seq) {
            d = moby_anim_frame_number(obj);
            qzero(&v10);
            t = 1.0f - (d - 0.0f) / 10.0f;
            v10.z = launched_enemy_launch_lift_us * t * t;
            walker_move_by(obj, &v10);
            for (i = 0; i < launched_enemy_launch_particle_count_us; i++) {
                a = rand_angle_us();
                v20.x = fast_cos_us(a) * p->walker.radius;
                v20.y = fast_sin_us(a) * p->walker.radius;
                v20.z = 0.0f;
                vec_add_ba(&v20, &v20, &obj->position);
                v20.z = v20.z + p->walker.radius;
                r = rand_range_us(0.5f, 2.0f) * NTSC_FRAME_TIME;
                v30.x = fast_cos_us(a) * r;
                v30.y = fast_sin_us(a) * r;
                v30.z = 0.0f;
                h = rand_range_us(0.01f, 0.25f);
                qzero(&v40);
                v30.z = v10.z * h;
                v30.w = 0.05f;
                v40.z = -NTSC_FRAME_TIME;
                v40.w = 0.05f;
                n = rand_int_us(4, 0xC);
                k = rand_int_us(0x14, 0x46);
                particle_spawn_three_phase_us(&v20, &v30, &v40, -1, -1, n, k, rand_int_us(0x1E, 0x2D), 0x10060);
            }
            if (10.0f <= d) {
                p->vertical_velocity = 0.0f;
                p->damage.life_state = 1;
                if (obj->cur_seq != 4)
                    moby_anim_blend_us(obj, 4, 0, 0);
            }
        } else if (obj->cur_seq == 4 && obj->prev_seq == obj->cur_seq) {
            qzero(&v10);
            p->vertical_velocity = p->vertical_velocity - 0.001388888923f;
            v10.z = p->vertical_velocity;
            walker_move_by(obj, &v10);
            if (obj->position.z <= p->start_position.z + 0.05f) {
                obj->position.z = p->start_position.z;
                if (obj->cur_seq != 5)
                    moby_anim_blend_us(obj, 5, 0, 0);
            }
        }
        if (obj->cur_seq == 5 && anim_frame_reached_us(obj, 28.0f) != 0) {
            moby_set_state(obj, 9, 6);
            launched_enemy_stand((char *)obj);
        }
        break;
    }
    case 5: {
        s32 i;
        s32 col;
        s32 n;
        if (moby_state_entered(obj) != 0) {
            if (obj->cur_seq != 6)
                moby_anim_blend_us(obj, 6, 0, 0);
            p->walker.ground_surface = 0;
        }
        v10 = obj->position;
        obj->rotation.y = angle_add_us(obj->rotation.y, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        launched_enemy_fly((char *)obj);
        for (i = 0; i < 2; i++) {
            qzero(&v20);
            vec_jitter_us(&v20, 0.008333333768f);
            qzero(&v30);
            v20.w = 0.5f;
            vec_jitter_us(&v30, 0.001666666823f);
            qzero(&v40);
            v30.w = 0.75f;
            vec_jitter_us(&v40, 0.25f);
            vec_add_ab(&v40, &v40, &obj->position);
            col = colour_lerp_us(0x60202020, 0x60707070, rand_range_us(0.0f, 1.0f));
            n = rand_below_us(0xF) + 0x1E;
            particle_spawn_three_phase_us(&v40, &v20, &v30, col, 0x30707070, 10, n, rand_below_us(0xF) + 5, -1);
        }
        if (p->vertical_velocity < 0.0f && p->walker.ground_surface != 0) {
            obj->position.z = raycast_down_height_us(&obj->position, 0, 0, 0.5f);
            obj->rotation.y = 0.0f;
            p->damage.life_state = 1;
            moby_set_state(obj, 6, 4);
        }
        break;
    }
    case 6:
        if (moby_state_entered(obj) != 0 || (obj->cur_seq == 1 && (obj->anim_flags & 2) && obj->prev_seq == obj->cur_seq)) {
            if (obj->cur_seq != 0)
                moby_anim_blend_us(obj, 0, rand_below_us((*(u8 **)&obj->pclass->sequences[0])[0x10]), 10);
            p->timer = rand_int_us(0xB4, 0x168);
        }
        if (p->timer == 0) {
            p->timer = -1;
            if (obj->cur_seq != 1)
                moby_anim_blend_us(obj, 1, 0, 10);
        }
        if (p->unk_434 != 0)
            moby_set_state(obj, 7, 4);
        launched_enemy_stand((char *)obj);
        break;
    case 7: {
        f32 a;
        u8 *path;
        s32 n;
        if (moby_state_entered(obj) != 0) {
            if (obj->cur_seq != 9)
                moby_anim_blend_us(obj, 9, rand_below_us((*(u8 **)&obj->pclass->sequences[9])[0x10]), 10);
            p->timer = rand_int_us(0x168, 0x1E0);
            *(vu0_v4 *)&p->goal = obj->position;
        }
        if (p->timer == 0) {
            p->timer = -1;
            if (obj->cur_seq != 1)
                moby_anim_blend_us(obj, 1, 0, 10);
        }
        if (obj->cur_seq == 1) {
            if ((obj->anim_flags & 2) && obj->prev_seq == obj->cur_seq) {
                if (obj->prev_seq != 9)
                    moby_anim_blend_us(obj, 9, rand_below_us((*(u8 **)&obj->pclass->sequences[9])[0x10]), 10);
                p->timer = rand_int_us(0x168, 0x1E0);
            }
            launched_enemy_stand((char *)obj);
            break;
        }
        launched_enemy_move_us(obj, &p->goal,
                          fast_atan2_us(p->goal.x - obj->position.x, p->goal.y - obj->position.y), 1);
        if (dist2_xy(&obj->position, &p->goal) < launched_enemy_arrive_distance_us * launched_enemy_arrive_distance_us) {
            if (p->patrol_path >= 0) {
                path = map_path_table_thran_us[p->patrol_path];
                n = p->patrol_point;
                *(vu0_v4 *)&p->goal = ((vu0_v4 *)path)[n + 1];
                p->patrol_point = n + 1;
                if (n + 1 >= *(s32 *)path)
                    p->patrol_point = 0;
            } else {
                a = rand_angle_us();
                p->goal.x = fast_cos_us(a) * p->wander_radius;
                p->goal.y = fast_sin_us(a) * p->wander_radius;
                p->goal.z = 0.0f;
                vec_add_ab(&p->goal, &p->goal, &p->start_position);
            }
        }
        break;
    }
    case 8:
        if (moby_state_entered(obj) != 0 || p->timer <= 0) {
            if (obj->cur_seq != 1)
                moby_anim_blend_us(obj, 1, 0, 6);
        }
        if (obj->cur_seq == 1 && (obj->anim_flags & 2) && obj->prev_seq == obj->cur_seq) {
            if (obj->prev_seq != 0)
                moby_anim_blend_us(obj, 0, rand_below_us((*(u8 **)&obj->pclass->sequences[0])[0x10]), 6);
            p->timer = rand_int_us(0x3C, 0xB4);
        }
        launched_enemy_stand((char *)obj);
        break;
    case 9: {
        f32 a;
        struct LaunchedEnemyRecord2 *q;
        if (moby_state_entered(obj) != 0) {
            if (obj->cur_seq != 10)
                moby_anim_blend_us(obj, 10, rand_below_us((*(u8 **)&obj->pclass->sequences[10])[0x10]), 6);
        }
        a = fast_atan2_us(obj->position.x - p->target_info.position.x, obj->position.y - p->target_info.position.y);
        p->goal.x = fast_cos_us(a) * launched_enemy_standoff_distance_us;
        p->goal.y = fast_sin_us(a) * launched_enemy_standoff_distance_us;
        p->goal.z = 0.0f;
        vec_add_ab(&p->goal, &p->goal, &p->target_info.position);
        launched_enemy_move_us(obj, &p->goal, 0.0f, 2);
        q = p->walker.contact_moby;
        if (q != 0 && q->oclass == 0x1C13) {
            switch (rand_below_us(3)) {
            case 0:
                moby_set_state(obj, 0xB, -1);
                break;
            case 1:
                moby_set_state(obj, 0xC, -1);
                break;
            case 2:
                moby_set_state(obj, 0xD, -1);
                break;
            }
        }
        if (dist2_xy(&obj->position, &p->goal) < launched_enemy_arrive_distance_us * launched_enemy_arrive_distance_us)
            moby_set_state(obj, 10, -1);
        break;
    }
    case 10:
        if (moby_state_entered(obj) != 0) {
            p->attack_stage = 4;
            p->attack_delay = launched_enemy_attack_delay_frames_us;
            p->unk_45C = 0;
            if (obj->cur_seq != 0)
                moby_anim_blend_us(obj, 0, rand_below_us((*(u8 **)&obj->pclass->sequences[0])[0x10]), p->attack_delay >> 1);
        }
        if (p->attack_delay <= 0 && p->attack_stage == 4) {
            p->attack_stage = 1;
            if (obj->cur_seq != 0xC)
                moby_anim_blend_us(obj, 0xC, 0, 6);
        }
        if (p->unk_45C == 0 && obj->cur_seq == 0xC && (obj->anim_flags & 2) && obj->prev_seq == obj->cur_seq) {
            p->attack_stage = 2;
            if (obj->cur_seq != 0xD)
                moby_anim_blend_us(obj, 0xD, 0, 0);
        }
        if ((obj->cur_seq == 0xD && anim_frame_reached_us(obj, 40.0f) != 0) ||
            (p->unk_45C != 0 && obj->cur_seq == 0xC && (obj->anim_flags & 2) && obj->prev_seq == obj->cur_seq)) {
            if (dist2_xy(&obj->position, &p->target_info.position) < launched_enemy_strike_range_squared_us) {
                p->attack_stage = 3;
                if (obj->cur_seq != 0xE)
                    moby_anim_blend_us(obj, 0xE, 0, 8);
                moby_set_state(obj, 0xB, -1);
            } else {
                moby_set_state(obj, 9, -1);
            }
        }
        launched_enemy_melee_hit(obj);
        launched_enemy_stand((char *)obj);
        break;
    case 11: {
        f32 a;
        f32 r;
        if (moby_state_entered(obj) != 0) {
            if (obj->cur_seq != 0xE)
                moby_anim_blend_us(obj, 0xE, 0, 6);
            *(vu0_v4 *)&p->goal = obj->position;
            obj->class_byte = 0;
        }
        if (anim_frame_reached_us(obj, 6.0f) != 0) {
            p->vertical_velocity = launched_enemy_hop_back_lift_us;
            p->walker.velocity.x = fast_cos_us(obj->rotation.z) * -launched_enemy_hop_back_speed_us;
            p->walker.velocity.y = fast_sin_us(obj->rotation.z) * -launched_enemy_hop_back_speed_us;
            p->walker.velocity.z = 0.0f;
            obj->class_byte = 3;
        }
        if (anim_frame_reached_us(obj, 20.0f) != 0) {
            obj->position.z = raycast_down_height_us(&obj->position, 0, 0, 0.5f);
            p->vertical_velocity = 0.0f;
            *(vu0_v4 *)&p->goal = obj->position;
            obj->class_byte = 0;
        }
        if (anim_frame_reached_us(obj, 28.0f) != 0) {
            a = fast_atan2_us(obj->position.x - p->target_info.position.x, obj->position.y - p->target_info.position.y);
            r = p->target_info.target->rotation.z;
            if (launched_enemy_strike_range_squared_us < dist2_xy(&obj->position, hero_position_us))
                moby_set_state(obj, 9, -1);
            else if (angle_wrap_us(r - a) < 0.0f)
                moby_set_state(obj, 0xC, -1);
            else
                moby_set_state(obj, 0xD, -1);
        }
        launched_enemy_move_us(obj, &p->goal, obj->rotation.z, obj->class_byte);
        break;
    }
    case 12:
    case 13: {
        f32 a;
        vu0_v4 *pv;
        if (moby_state_entered(obj) != 0) {
            a = angle_wrap_us(obj->rotation.z + (obj->state == 0xD ? -1.5707964f : 1.5707964f));
            pv = &v10;
            v10 = obj->position;
            v10.z = v10.z + 0.1f;
            v20.x = fast_cos_us(a) * launched_enemy_side_hop_probe_distance_us;
            v20.y = fast_sin_us(a) * launched_enemy_side_hop_probe_distance_us;
            v20.z = v10.z;
            if (coll_line_us(pv, &v20, 0, obj, 0) != 0) {
                moby_set_state(obj, 9, -1);
            } else {
                if (obj->cur_seq != (obj->state == 0xD ? 7 : 8))
                    moby_anim_blend_us(obj, obj->state == 0xD ? 7 : 8, 0, 6);
                *(vu0_v4 *)&p->goal = obj->position;
                obj->class_byte = 0;
            }
        }
        if (anim_frame_reached_us(obj, 6.0f) != 0) {
            p->vertical_velocity = launched_enemy_side_hop_lift_us;
            a = angle_wrap_us(obj->rotation.z + (obj->state == 0xD ? -1.5707964f : 1.5707964f));
            p->walker.velocity.x = fast_cos_us(a) * launched_enemy_side_hop_speed_us;
            p->walker.velocity.y = fast_sin_us(a) * launched_enemy_side_hop_speed_us;
            p->walker.velocity.z = 0.0f;
            obj->class_byte = 3;
        }
        if (anim_frame_reached_us(obj, 23.0f) != 0) {
            obj->position.z = raycast_down_height_us(&obj->position, 0, 0, 0.5f);
            p->vertical_velocity = 0.0f;
            *(vu0_v4 *)&p->goal = obj->position;
            obj->class_byte = 0;
        }
        if (anim_frame_reached_us(obj, 42.0f) != 0)
            moby_set_state(obj, 9, -1);
        launched_enemy_move_us(obj, &p->goal, obj->rotation.z, obj->class_byte);
        break;
    }
    case 14:
        if (moby_state_entered(obj) != 0 && obj->cur_seq != 0xB)
            moby_anim_blend_us(obj, 0xB, 0, 6);
        if (anim_frame_reached_us(obj, 36.0f) != 0)
            moby_set_state(obj, 9, -1);
        launched_enemy_move_us(obj, &obj->position,
                          fast_atan2_us(p->target_info.position.x - obj->position.x, p->target_info.position.y - obj->position.y), 0);
        break;
    case 15:
        if (moby_state_entered(obj) != 0) {
            if (D_001A73E8[0] == obj) {
                if (obj->cur_seq != 0xF)
                    moby_anim_blend_us(obj, 0xF, 0, 6);
            } else {
                p->timer = rand_int_us(0xF, 0x3C);
                if (obj->cur_seq != 0)
                    moby_anim_blend_us(obj, 0, rand_below_us((*(u8 **)&obj->pclass->sequences[0])[0x10]), 6);
            }
            obj->anim_speed = 1.0f;
        }
        if (p->timer <= 0 && obj->cur_seq == 0)
            moby_anim_blend_us(obj, 0xF, 0, 6);
        if (anim_frame_reached_us(obj, 70.0f) != 0)
            moby_set_state(obj, 6, 4);
        launched_enemy_move_us(obj, &obj->position,
                          fast_atan2_us(p->target_info.position.x - obj->position.x, p->target_info.position.y - obj->position.y), 0);
        break;
    case 16: {
        s32 n;
        if (p->damage.health <= 0.0f) {
            p->probe_range = p->walker.radius * 3.0f;
            p->probe_offset = p->walker.clearance * 3.0f;
        }
        n = enemy_knockback_update(obj, p->hit_block);
        if (n & 1) {
            moby_set_state(obj, 0x11, 7);
        } else if (n & 2) {
            if (obj->behavior == 6)
                moby_set_state(obj, 10, -1);
            else
                moby_set_state(obj, 8, 5);
        }
        break;
    }
    case 17:
        if (moby_state_entered(obj) != 0)
            launched_enemy_die(obj);
        break;
    }
    launched_enemy_end_frame(obj);
    if (p->damage.health <= 0.0f && obj->state != 0x10 && obj->state != 1 && obj->state != 0x11) {
        launched_enemy_die(obj);
        launched_enemy_remove((A *)obj);
    }
}
/* localdecomp:end func_L19_003BEBB0 */
