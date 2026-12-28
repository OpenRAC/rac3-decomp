#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "names/variants/levels/19_thran_asteroid_belt/enemies/enemy_awaits_launch.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"
#include "structs/cuboid.h"
#include "structs/enemy.h"

typedef struct {
    /* 0x00 */ char p[0x10];
    /* 0x10 */ vu0_q v;
    /* 0x20 */ char q[0x68-0x20];
    /* 0x68 */ EnemyAwaitsLaunchView *b;
} A;

/* localdecomp:start func_L19_003C0938 */
extern void launched_enemy_move(void *, void *, int, float);

/* Moves the walker in mode 3: ballistic, using the velocity in its pvars and gravity. */
void launched_enemy_fly(struct Moby *moby) {
    launched_enemy_move(moby, &moby->position, 3, moby->rotation.z);
}
/* localdecomp:end func_L19_003C0938 */

/* localdecomp:start func_L19_003C0960 */
__asm__(".extern D_L19_001DE83C, 4");
__asm__(".extern D_L19_001DE844, 4");
__asm__(".extern D_L19_001DE848, 4");
__asm__(".extern D_L19_001DE84C, 4");
__asm__(".extern D_L19_001DE850, 4");
__asm__(".extern D_L19_001DE854, 4");
__asm__(".extern D_L19_001DE858, 4");
__asm__(".extern D_L19_001DE85C, 4");
__asm__(".extern D_L19_001DE860, 4");
__asm__(".extern D_L19_001DE870, 4");
__asm__(".extern D_L19_001DE878, 4");
extern f32 launched_enemy_arrive_distance;
extern s32 launched_enemy_launch_particle_count;
extern f32 launched_enemy_hop_back_lift;
extern f32 launched_enemy_hop_back_speed;
extern f32 launched_enemy_side_hop_lift;
extern f32 launched_enemy_side_hop_speed;
extern f32 launched_enemy_side_hop_probe_distance;
extern f32 launched_enemy_launch_lift;
extern f32 launched_enemy_strike_range_squared;
extern f32 launched_enemy_standoff_distance;
extern s32 launched_enemy_attack_delay_frames;
extern u8 *map_path_table[];
extern u8 hero_position[];
extern u8 *D_001A73E8[];
extern s32 level_chunk_is_current_at(void *);
extern f32 vec_distance_xy(void *, void *);
extern void moby_remove(void *);
extern void launched_enemy_hits_and_target(void *);
extern void moby_set_state(void *, s32, s32);
extern void launched_enemy_wake_group(struct Moby *);
extern s32 moby_substate_entered(void *);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 moby_state_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 moby_anim_frame_number(struct Moby *);
extern void walker_move_by(void *, void *);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern f32 angle_add(f32, f32);
extern void launched_enemy_fly(struct Moby *);
extern void vec_jitter(void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 rand_below(s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 fast_atan2(f32, f32);
typedef void (*Move_3C0960)(void *, void *, f32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 angle_wrap_front(f32);
extern void launched_enemy_melee_hit(struct Moby *);
extern void launched_enemy_stand(char *);
extern s32 enemy_knockback_update(void *, void *);
extern void launched_enemy_die(struct Moby *);
extern void launched_enemy_end_frame(struct Moby *);
extern void launched_enemy_remove(struct Moby *);

/* Main update of the class 0x1C13 enemy: waits dormant, is launched and lands, idles or patrols,
   approaches the target, strikes and leaps, and dies or returns home when its health is gone. */
void launched_enemy_update(struct Moby *obj) {
    struct LaunchedEnemyVars *pvars;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;

    if (level_chunk_is_current_at(&obj->position) == 0)
        return;
    pvars = obj->pvar;
    if (obj->state == 0 && vec_distance_xy(&obj->position, hero_position) < 9.0f) {
        moby_remove(obj);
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
            if (pvars->target_info.valid == 1) {
                moby_set_state(obj, 9, 6);
                launched_enemy_wake_group(obj);
            }
            break;
        case 5:
            if (moby_substate_entered(obj) != 0)
                pvars->unk_416 = 500;
            if (pvars->target_info.valid == 1) {
                moby_set_state(obj, 9, 6);
                launched_enemy_wake_group(obj);
            }
            if (pvars->unk_416 <= 0)
                moby_set_state(obj, 6, 4);
            break;
        case 6:
            if (pvars->target_info.valid == 0)
                moby_set_state(obj, 8, 5);
            if (&pvars->target_info.target->bsphere != 0) {
                struct DamageRecord *q = moby_damage_record(&pvars->target_info.target->bsphere);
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
            pvars->damage.life_state = 3;
            if (obj->cur_seq != 2)
                moby_anim_blend(obj, 2, 0, 0);
        }
        if (pvars->target_info.valid == 1) {
            launched_enemy_wake_group(obj);
            moby_set_state(obj, 3, -1);
        }
        launched_enemy_stand((char *)obj);
        break;
    case 3:
        if (moby_state_entered(obj) != 0)
            pvars->timer = (rand_int(0x1E, 0x5A) * 5 + 2) / 6;
        if (pvars->timer <= 0)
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
                moby_anim_blend(obj, 3, 0, 0);
        }
        if (obj->cur_seq == 3 && obj->prev_seq == obj->cur_seq) {
            d = moby_anim_frame_number(obj);
            qzero(&v10);
            t = 1.0f - (d - 0.0f) / 10.0f;
            v10.z = launched_enemy_launch_lift * t * t;
            ((s32 (*)(void *, void *))walker_move_by)(obj, &v10);
            for (i = 0; i < launched_enemy_launch_particle_count; i++) {
                a = rand_angle();
                v20.x = fast_cos(a) * pvars->walker.radius;
                v20.y = fast_sin(a) * pvars->walker.radius;
                v20.z = 0.0f;
                vec_add_ba(&v20, &v20, &obj->position);
                v20.z = v20.z + pvars->walker.radius;
                r = rand_range(0.5f, 2.0f) * 0.020000001f;
                v30.x = fast_cos(a) * r;
                v30.y = fast_sin(a) * r;
                v30.z = 0.0f;
                h = rand_range(0.01f, 0.25f);
                qzero(&v40);
                v30.z = v10.z * h;
                v30.w = 0.05f;
                v40.z = -0.020000001f;
                v40.w = 0.05f;
                n = (rand_int(4, 0xC) * 5 + 2) / 6;
                k = (rand_int(0x14, 0x46) * 5 + 2) / 6;
                particle_spawn_three_phase(&v20, &v30, &v40, -1, -1, n, k, (rand_int(0x1E, 0x2D) * 5 + 2) / 6, 0x10060);
            }
            if (10.0f <= d) {
                pvars->vertical_velocity = 0.0f;
                pvars->damage.life_state = 1;
                if (obj->cur_seq != 4)
                    moby_anim_blend(obj, 4, 0, 0);
            }
        } else if (obj->cur_seq == 4 && obj->prev_seq == obj->cur_seq) {
            qzero(&v10);
            pvars->vertical_velocity = pvars->vertical_velocity - 0.002f;
            v10.z = pvars->vertical_velocity;
            ((s32 (*)(void *, void *))walker_move_by)(obj, &v10);
            if (obj->position.z <= pvars->start_position.z + 0.05f) {
                obj->position.z = pvars->start_position.z;
                if (obj->cur_seq != 5)
                    moby_anim_blend(obj, 5, 0, 0);
            }
        }
        if (obj->cur_seq == 5 && anim_frame_reached(obj, 28.0f) != 0) {
            moby_set_state(obj, 9, 6);
            launched_enemy_stand(obj);
        }
        break;
    }
    case 5: {
        s32 i;
        s32 col;
        s32 n;
        if (moby_state_entered(obj) != 0) {
            if (obj->cur_seq != 6)
                moby_anim_blend(obj, 6, 0, 0);
            pvars->walker.ground_surface = 0;
        }
        v10 = obj->position;
        obj->rotation.y = angle_add(obj->rotation.y, 0.25132743f);
        launched_enemy_fly(obj);
        for (i = 0; i < 2; i++) {
            qzero(&v20);
            vec_jitter(&v20, 0.010000001f);
            qzero(&v30);
            v20.w = 0.5f;
            vec_jitter(&v30, 0.002f);
            qzero(&v40);
            v30.w = 0.75f;
            vec_jitter(&v40, 0.25f);
            vec_add_ab(&v40, &v40, &obj->position);
            col = colour_lerp(0x60202020, 0x60707070, rand_range(0.0f, 1.0f));
            n = ((rand_below(0xF) + 0x1E) * 5 + 2) / 6;
            particle_spawn_three_phase(&v40, &v20, &v30, col, 0x30707070, 8, n, ((rand_below(0xF) + 5) * 5 + 2) / 6, -1);
        }
        if (pvars->vertical_velocity < 0.0f && pvars->walker.ground_surface != 0) {
            obj->position.z = raycast_down_height_front(&obj->position, 0, 0, 0.5f);
            obj->rotation.y = 0.0f;
            pvars->damage.life_state = 1;
            moby_set_state(obj, 6, 4);
        }
        break;
    }
    case 6:
        if (moby_state_entered(obj) != 0 || (obj->cur_seq == 1 && (obj->anim_flags & 2) && obj->prev_seq == obj->cur_seq)) {
            if (obj->cur_seq != 0)
                moby_anim_blend(obj, 0, rand_below((*(u8 **)&obj->pclass->sequences[0])[0x10]), 8);
            pvars->timer = (rand_int(0xB4, 0x168) * 5 + 2) / 6;
        }
        if (pvars->timer == 0) {
            pvars->timer = -1;
            if (obj->cur_seq != 1)
                moby_anim_blend(obj, 1, 0, 8);
        }
        if (pvars->unk_434 != 0)
            moby_set_state(obj, 7, 4);
        launched_enemy_stand((char *)obj);
        break;
    case 7: {
        f32 a;
        u8 *path;
        s32 n;
        if (moby_state_entered(obj) != 0) {
            if (obj->cur_seq != 9)
                moby_anim_blend(obj, 9, rand_below((*(u8 **)&obj->pclass->sequences[9])[0x10]), 8);
            pvars->timer = (rand_int(0x168, 0x1E0) * 5 + 2) / 6;
            *(vu0_v4 *)&pvars->goal = obj->position;
        }
        if (pvars->timer == 0) {
            pvars->timer = -1;
            if (obj->cur_seq != 1)
                moby_anim_blend(obj, 1, 0, 8);
        }
        if (obj->cur_seq == 1) {
            if ((obj->anim_flags & 2) && obj->prev_seq == obj->cur_seq) {
                if (obj->prev_seq != 9)
                    moby_anim_blend(obj, 9, rand_below((*(u8 **)&obj->pclass->sequences[9])[0x10]), 8);
                pvars->timer = (rand_int(0x168, 0x1E0) * 5 + 2) / 6;
            }
            launched_enemy_stand((char *)obj);
            break;
        }
        ((Move_3C0960)launched_enemy_move)(obj, &pvars->goal,
                                         fast_atan2(pvars->goal.x - obj->position.x, pvars->goal.y - obj->position.y), 1);
        if (dist2_xy(&obj->position, &pvars->goal) < launched_enemy_arrive_distance * launched_enemy_arrive_distance) {
            if (pvars->patrol_path >= 0) {
                path = map_path_table[pvars->patrol_path];
                n = pvars->patrol_point;
                *(vu0_v4 *)&pvars->goal = ((vu0_v4 *)path)[n + 1];
                pvars->patrol_point = n + 1;
                if (n + 1 >= *(s32 *)path)
                    pvars->patrol_point = 0;
            } else {
                a = rand_angle();
                pvars->goal.x = fast_cos(a) * pvars->wander_radius;
                pvars->goal.y = fast_sin(a) * pvars->wander_radius;
                pvars->goal.z = 0.0f;
                vec_add_ab(&pvars->goal, &pvars->goal, &pvars->start_position);
            }
        }
        break;
    }
    case 8:
        if (moby_state_entered(obj) != 0 || pvars->timer <= 0) {
            if (obj->cur_seq != 1)
                moby_anim_blend(obj, 1, 0, 5);
        }
        if (obj->cur_seq == 1 && (obj->anim_flags & 2) && obj->prev_seq == obj->cur_seq) {
            if (obj->prev_seq != 0)
                moby_anim_blend(obj, 0, rand_below((*(u8 **)&obj->pclass->sequences[0])[0x10]), 5);
            pvars->timer = (rand_int(0x3C, 0xB4) * 5 + 2) / 6;
        }
        launched_enemy_stand((char *)obj);
        break;
    case 9: {
        f32 a;
        struct LaunchedEnemyRecord2 *q;
        if (moby_state_entered(obj) != 0) {
            if (obj->cur_seq != 10)
                moby_anim_blend(obj, 10, rand_below((*(u8 **)&obj->pclass->sequences[10])[0x10]), 5);
        }
        a = fast_atan2(obj->position.x - pvars->target_info.position.x, obj->position.y - pvars->target_info.position.y);
        pvars->goal.x = fast_cos(a) * launched_enemy_standoff_distance;
        pvars->goal.y = fast_sin(a) * launched_enemy_standoff_distance;
        pvars->goal.z = 0.0f;
        vec_add_ab(&pvars->goal, &pvars->goal, &pvars->target_info.position);
        ((Move_3C0960)launched_enemy_move)(obj, &pvars->goal, 0.0f, 2);
        q = pvars->walker.contact_moby;
        if (q != 0 && q->oclass == 0x1C13) {
            switch (rand_below(3)) {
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
        if (dist2_xy(&obj->position, &pvars->goal) < launched_enemy_arrive_distance * launched_enemy_arrive_distance)
            moby_set_state(obj, 10, -1);
        break;
    }
    case 10:
        if (moby_state_entered(obj) != 0) {
            pvars->attack_stage = 4;
            pvars->attack_delay = launched_enemy_attack_delay_frames;
            pvars->unk_45C = 0;
            if (obj->cur_seq != 0)
                moby_anim_blend(obj, 0, rand_below((*(u8 **)&obj->pclass->sequences[0])[0x10]), pvars->attack_delay >> 1);
        }
        if (pvars->attack_delay <= 0 && pvars->attack_stage == 4) {
            pvars->attack_stage = 1;
            if (obj->cur_seq != 0xC)
                moby_anim_blend(obj, 0xC, 0, 5);
        }
        if (pvars->unk_45C == 0 && obj->cur_seq == 0xC && (obj->anim_flags & 2) && obj->prev_seq == obj->cur_seq) {
            pvars->attack_stage = 2;
            if (obj->cur_seq != 0xD)
                moby_anim_blend(obj, 0xD, 0, 0);
        }
        if ((obj->cur_seq == 0xD && anim_frame_reached(obj, 40.0f) != 0) ||
            (pvars->unk_45C != 0 && obj->cur_seq == 0xC && (obj->anim_flags & 2) && obj->prev_seq == obj->cur_seq)) {
            if (dist2_xy(&obj->position, &pvars->target_info.position) < launched_enemy_strike_range_squared) {
                pvars->attack_stage = 3;
                if (obj->cur_seq != 0xE)
                    moby_anim_blend(obj, 0xE, 0, 7);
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
                moby_anim_blend(obj, 0xE, 0, 5);
            *(vu0_v4 *)&pvars->goal = obj->position;
            obj->class_byte = 0;
        }
        if (anim_frame_reached(obj, 6.0f) != 0) {
            pvars->vertical_velocity = launched_enemy_hop_back_lift;
            pvars->walker.velocity.x = fast_cos(obj->rotation.z) * -launched_enemy_hop_back_speed;
            pvars->walker.velocity.y = fast_sin(obj->rotation.z) * -launched_enemy_hop_back_speed;
            pvars->walker.velocity.z = 0.0f;
            obj->class_byte = 3;
        }
        if (anim_frame_reached(obj, 20.0f) != 0) {
            obj->position.z = raycast_down_height_front(&obj->position, 0, 0, 0.5f);
            pvars->vertical_velocity = 0.0f;
            *(vu0_v4 *)&pvars->goal = obj->position;
            obj->class_byte = 0;
        }
        if (anim_frame_reached(obj, 28.0f) != 0) {
            a = fast_atan2(obj->position.x - pvars->target_info.position.x, obj->position.y - pvars->target_info.position.y);
            r = pvars->target_info.target->rotation.z;
            if (launched_enemy_strike_range_squared < dist2_xy(&obj->position, hero_position))
                moby_set_state(obj, 9, -1);
            else if (angle_wrap_front(r - a) < 0.0f)
                moby_set_state(obj, 0xC, -1);
            else
                moby_set_state(obj, 0xD, -1);
        }
        ((Move_3C0960)launched_enemy_move)(obj, &pvars->goal, obj->rotation.z, obj->class_byte);
        break;
    }
    case 12:
    case 13: {
        f32 a;
        vu0_v4 *pv;
        if (moby_state_entered(obj) != 0) {
            a = angle_wrap_front(obj->rotation.z + (obj->state == 0xD ? -1.5707964f : 1.5707964f));
            pv = &v10;
            v10 = obj->position;
            v10.z = v10.z + 0.1f;
            v20.x = fast_cos(a) * launched_enemy_side_hop_probe_distance;
            v20.y = fast_sin(a) * launched_enemy_side_hop_probe_distance;
            v20.z = v10.z;
            if (coll_line(pv, &v20, 0, obj, 0) != 0) {
                moby_set_state(obj, 9, -1);
            } else {
                if (obj->cur_seq != (obj->state == 0xD ? 7 : 8))
                    moby_anim_blend(obj, obj->state == 0xD ? 7 : 8, 0, 5);
                *(vu0_v4 *)&pvars->goal = obj->position;
                obj->class_byte = 0;
            }
        }
        if (anim_frame_reached(obj, 6.0f) != 0) {
            pvars->vertical_velocity = launched_enemy_side_hop_lift;
            a = angle_wrap_front(obj->rotation.z + (obj->state == 0xD ? -1.5707964f : 1.5707964f));
            pvars->walker.velocity.x = fast_cos(a) * launched_enemy_side_hop_speed;
            pvars->walker.velocity.y = fast_sin(a) * launched_enemy_side_hop_speed;
            pvars->walker.velocity.z = 0.0f;
            obj->class_byte = 3;
        }
        if (anim_frame_reached(obj, 23.0f) != 0) {
            obj->position.z = raycast_down_height_front(&obj->position, 0, 0, 0.5f);
            pvars->vertical_velocity = 0.0f;
            *(vu0_v4 *)&pvars->goal = obj->position;
            obj->class_byte = 0;
        }
        if (anim_frame_reached(obj, 42.0f) != 0)
            moby_set_state(obj, 9, -1);
        ((Move_3C0960)launched_enemy_move)(obj, &pvars->goal, obj->rotation.z, obj->class_byte);
        break;
    }
    case 14:
        if (moby_state_entered(obj) != 0 && obj->cur_seq != 0xB)
            moby_anim_blend(obj, 0xB, 0, 5);
        if (anim_frame_reached(obj, 36.0f) != 0)
            moby_set_state(obj, 9, -1);
        ((Move_3C0960)launched_enemy_move)(obj, &obj->position,
                                         fast_atan2(pvars->target_info.position.x - obj->position.x, pvars->target_info.position.y - obj->position.y), 0);
        break;
    case 15:
        if (moby_state_entered(obj) != 0) {
            if (D_001A73E8[0] == obj) {
                if (obj->cur_seq != 0xF)
                    moby_anim_blend(obj, 0xF, 0, 5);
            } else {
                pvars->timer = rand_int(0xC, 0x32);
                if (obj->cur_seq != 0)
                    moby_anim_blend(obj, 0, rand_below((*(u8 **)&obj->pclass->sequences[0])[0x10]), 5);
            }
            obj->anim_speed = 1.0f;
        }
        if (pvars->timer <= 0 && obj->cur_seq == 0)
            moby_anim_blend(obj, 0xF, 0, 5);
        if (anim_frame_reached(obj, 70.0f) != 0)
            moby_set_state(obj, 6, 4);
        ((Move_3C0960)launched_enemy_move)(obj, &obj->position,
                                         fast_atan2(pvars->target_info.position.x - obj->position.x, pvars->target_info.position.y - obj->position.y), 0);
        break;
    case 16: {
        s32 n;
        if (pvars->damage.health <= 0.0f) {
            pvars->probe_range = pvars->walker.radius * 3.0f;
            pvars->probe_offset = pvars->walker.clearance * 3.0f;
        }
        n = enemy_knockback_update(obj, pvars->hit_block);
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
    if (pvars->damage.health <= 0.0f && obj->state != 0x10 && obj->state != 1 && obj->state != 0x11) {
        launched_enemy_die(obj);
        launched_enemy_remove((A *)obj);
    }
}
/* localdecomp:end func_L19_003C0960 */

/* localdecomp:start func_L19_003C1F18 */
extern struct Hero hero;
extern u8 hero_body_kind[];
extern u8 *moby_array;
__asm__(".extern D_L19_001DF71C, 16");
extern u8 *coll_hit_moby[];
extern void launched_enemy_init(struct Moby *);
extern void joint_layer_target_scale_by_flag(void *, float *, float, int, int);
extern s32 enemy_take_hit_from_pvars(struct Moby *, s32, s32, s32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void moby_killed(s32, s32, s32);
extern void enemy_roster_add(void *, s32);
extern s32 point_in_shape_group(void *, s32);
extern int enemy_target_in_range(u8 *, u8 *, f32, f32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame hits, death and targeting for the class 0x1C13 enemy: handles damage, drops a target
   that is gone, and takes its assigned target or searches for one, losing it again if the first
   sight line to it is blocked. */
void launched_enemy_hits_and_target(void *arg) {
    struct Moby *obj = arg;
    struct LaunchedEnemyVars *p = obj->pvar;
    struct Moby *assigned;
    s32 assigned_index;
    s32 found;
    s32 had_target;
    s32 state; s32 anim_state; s16 s2;
    unsigned long st; /* 64-bit: its lbu differs as RTL from the state test's, so reorg keeps retail's beql */
    vu0_v4 from;
    vu0_v4 to;

    if (obj->state == 0)
        launched_enemy_init(obj);
    obj->lod_dist = 0;
    joint_layer_target_scale_by_flag(obj, (float *)p->layer, 2.5f, 0, 1);
    if ((*(unsigned long *)&obj->update_dist & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || obj->collision != 0) {
        if (obj->state != 2) {
            if (hero_body_kind[0] == 1) {
                p->damage.health = 1.0f;
                p->damage.max_health = 1;
            }
            if (enemy_take_hit_from_pvars(obj, 0, 0, 0) != 0)
                launched_enemy_wake_group(obj);
        }
    }
    obj->hit = 0xFF;
    enemy_infection_update(obj, &p->damage, 0);
    if (p->ground_material == 0xD) {
        moby_set_state(obj, 0x11, 7);
        return;
    }
    switch ((u8)(s2 = obj->behavior)) {
    case 1:
        goto done95;
    case 7:
        break;
    default:
        if (p->damage.life_state == 2 || p->damage.swallowed != 0 || p->damage.sucked_in != 0) {
            if (ASIA_OR(obj->bolts > 0 && obj->xp != 0, 1)) {
                moby_killed((s32)obj, 0, 3);
            }
            if (p->unk_444 != 0) {
                obj->unk_7F = 0;
                obj->xp = (u16)((u16)(obj->xp) >> 1);
                obj->bolts = (u16)((s32)(((u16)obj->bolts) << 0x10) >> 0x11);
            }
            launched_enemy_remove((A *)obj);
            return;
        }
    }
    switch ((u8)s2) {
    case 1:
    case 7:
        break;
    default:
        enemy_roster_add(obj, p->damage.infected ? 5 : 3);
    }
done95:
    {
    struct Moby *target = &p->target_info.target->bsphere;
    if (target != 0) {
        s32 hero_like = 0;
        if (target == hero.body_moby || target == hero.body_set || target->oclass == 0x173B)
            hero_like = 1;
        if (!hero_like ? (target != hero.body_moby && (target == 0 || target->state == 0xFE || target->state == 0xFD)) : hero.health <= 0) {
            state = obj->state;
            if ((u32)(state - 1) >= 4) {
                if ((u8)state != 0x10)
                    if ((u8)state != 0x11) {
                        if ((u8)state == 0xF)
                            return;
                        moby_set_state(obj, 0xF, -1);
                    }
            }
        }
    }
    }
    st = obj->state;
    if (st == 0xF)
        return;
    found = 0;
    had_target = p->target_info.valid == 1;
    assigned_index = p->assigned_index;
    if (assigned_index >= 0) {
        assigned = (moby_array + (assigned_index << 8));
        if (assigned != 0) {
            if ((p->zone_428 >= 0 && point_in_shape_group(&assigned->position, p->zone_428) != 0) ||
                (p->zone_428 < 0 && enemy_target_in_range(assigned, &obj->position, p->range, 3.0f) != 0)) {
                p->target_info.target = assigned;
                p->target_info.valid = 1;
                found = 1;
                p->target_info.position = assigned->position;
            }
        }
    }
    if (!found) {
        anim_state = obj->behavior;
        if (anim_state == 4 || anim_state == 2)
            enemy_find_target(obj, p->zone_420, 0, 0, 0, 0, p->damage.infected ? 3 : 1, 0, 0, 0, p->scale, 3.0f, 1.0f);
        else
            enemy_find_target(obj, p->zone_428, 0, 0, 0, 0, p->damage.infected ? 3 : 1, 0, 0, 0, p->range, 3.0f, 1.0f);
    }
    if (had_target)
        return;
    if (p->target_info.valid != 1)
        return;
    from = *(vu0_v4 *)&obj->position;
    from.z = from.z + 0.5f;
    to = *(vu0_v4 *)&p->target_info.position;
    to.z = to.z + 0.5f;
    if (coll_line(&from, &to, 0, obj, 0) != 0 && coll_hit_moby[0] != &p->target_info.target->bsphere)
        p->target_info.valid = 0;
}
/* localdecomp:end func_L19_003C1F18 */

/* localdecomp:start func_L19_003C2388 */
extern s32 func_00437E78(s32);
extern void func_00439570(void *, s32, s32);
extern f32 D_001DE838_sda;
__asm__(".extern D_001DE838_sda, 4");
extern f32 launched_enemy_arrive_distance_sda;
__asm__(".extern D_001DE83C_sda, 4");

/* Initializes a class 0x1C13 enemy: movement and reaction values, default health of 1, saved
   start and home positions, and a starting state chosen from the flags in its pvars. */
void launched_enemy_init(struct Moby *moby) {
    struct LaunchedEnemyVars *pvars = moby->pvar;
    f32 a, b;

    pvars->damage.look_distance = 10;
    pvars->damage.look_height = 2;
    pvars->damage.aim_height = 0.3f;
    pvars->damage.hit_sound = 1;
    pvars->damage.life_state = 1;
    pvars->damage.suckable = 1;
    pvars->damage.sucked_in = 0;
    if (pvars->damage.max_health == 0) {
        pvars->damage.health = 1.0f;
        pvars->damage.max_health = 1;
    }
    b = launched_enemy_arrive_distance_sda;
    a = D_001DE838_sda;
    pvars->state = 16;
    pvars->walker.radius = a;
    pvars->walker.clearance = a;
    pvars->walker.stop_distance = b;
    pvars->walker.step_up = 0.5f;
    pvars->walker.step_down = 1.0f;
    pvars->walker.max_slope = 1.553343f;
    pvars->walker.turn_limit = 0.17453292f;
    pvars->walker.gravity = 0.00392f;
    pvars->probe_range = a;
    pvars->probe_offset = a;
    pvars->repel = 0.15f;
    pvars->no_flinch = 1;
    if (func_00437E78(3)) {
        pvars->death_sequence = 17;
        pvars->death_end_frame = 14;
        pvars->death_stop_frame = 7;
    } else {
        pvars->death_sequence = 18;
        pvars->death_end_frame = 16;
        pvars->death_stop_frame = 7;
    }
    pvars->light_hit_sequence = 16;
    pvars->unk_1CC = 8;
    pvars->unk_1CD = 17;
    pvars->finish_frame = 22;
    pvars->light_hit_share = 0.1f;
    pvars->heavy_hit_share = 1.0f;
    pvars->hit_speed = 0.3f;
    pvars->hit_up_speed = 0.025000002f;
    pvars->hit_acceleration = 0.006f;
    pvars->hit_fall_acceleration = 0.010000001f;
    pvars->damping = 0.00080000004f;
    pvars->checks_ground = 1;
    pvars->death_key = 0;
    pvars->light_hit_key = 0;
    pvars->minimum_height = moby->position.z - 10.0f;
    pvars->timer = 0;
    pvars->unk_416 = 0;
    pvars->unk_418 = 0;
    pvars->attack_stage = 0;
    *(s32 *)&pvars->vertical_velocity = 0;
    pvars->unk_44C = 0;
    pvars->patrol_point = 0;
    pvars->goal = moby->position;
    pvars->start_position = moby->position;
    if (!func_00437E78(3)) {
        moby->mode_flags |= 0x8000;
    }
    if (pvars->unk_440) {
        func_00439570(moby, 2, 2);
    } else if (pvars->unk_444) {
        func_00439570(moby, 1, 1);
    } else if (pvars->unk_434) {
        func_00439570(moby, 7, 4);
    } else {
        func_00439570(moby, 6, 4);
    }
}
/* localdecomp:end func_L19_003C2388 */

/* localdecomp:start func_L19_003C2628 */
__asm__(".extern D_L19_001DE800, 4");
__asm__(".extern D_L19_001DE840, 4");
__asm__(".extern D_L19_001DE808, 8");
__asm__(".extern D_L19_001DE820, 8");
extern s32 launched_enemy_force_slow;
extern f32 launched_enemy_run_speed_scale;
extern f32 launched_enemy_walk_speeds[2];
extern f32 launched_enemy_walk_accels[2];
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_step_in_place_yaw(void *, f32);
extern s32 walker_turn_towards(void *, f32);
extern void walker_step_facing_point(void *, void *);

/* Moves the enemy in a walker mode: 0 turns in place to heading, 1 and 2 step toward goal, 3
   flies with gravity. Changing mode reloads the walker's speed values. */
void launched_enemy_move(void *walker_moby, void *goal, int mode, float heading) {
    struct Moby *obj = walker_moby;
    struct LaunchedEnemyL19Vars *pvars = obj->pvar;
    vu0_v4 move;
    f32 speed_scale;

    if (mode != pvars->unk_418) {
        if (mode == 2)
            obj->anim_speed = launched_enemy_run_speed_scale;
        if (launched_enemy_force_slow != 0)
            obj->anim_speed = 0.1f;
        speed_scale = obj->anim_speed;
        walker_set_params(obj, launched_enemy_walk_accels[mode] * speed_scale, launched_enemy_walk_speeds[mode] * speed_scale, speed_scale * 0.0050265486f, speed_scale * 0.12566371f);
        if (mode == 3)
            pvars->walker.flags = 0x514;
        else
            pvars->walker.flags = 0;
    }
    pvars->unk_418 = mode;
    switch (mode) {
    case 0:
        walker_step_in_place_yaw(obj, heading);
        walker_turn_towards(obj, heading);
        break;
    case 1:
    case 2:
        walker_step_facing_point(obj, goal);
        break;
    case 3:
        move = *(vu0_v4 *)&pvars->walker.velocity;
        move.z = pvars->unk_448;
        pvars->unk_448 = pvars->unk_448 - (pvars->walker.gravity + pvars->walker.gravity);
        walker_move_by(obj, &move);
        break;
    }
}
/* localdecomp:end func_L19_003C2628 */

/* localdecomp:start func_L19_003C27A8 */
extern void moby_point_position(struct Moby *a0, s32 a1, u8 *a2);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void ball_damage_pushed(struct Moby *, void *, f32, s32, s32, s32, s32, f32, f32);

/* Applies the melee hit: once the animation has reached the strike frame, damages what lies
   around the midpoint of a pair of joints chosen by pvar +0x41C. */
void launched_enemy_melee_hit(struct Moby *obj) {
    struct LaunchedEnemyVars *pvars = obj->pvar;
    vu0_v4 joint_a;
    vu0_v4 joint_b;
    vu0_v4 middle;
    f32 f;
    f32 damage;
    u8 striking = 0;

    if (pvars->attack_stage == 2) {
        moby_point_position(obj, 1, (u8 *)&joint_a);
        moby_point_position(obj, 2, (u8 *)&joint_b);
        f = moby_anim_frame_number(obj);
        striking = 20.0f <= f;
    } else if (pvars->attack_stage == 1) {
        moby_point_position(obj, 3, (u8 *)&joint_a);
        moby_point_position(obj, 4, (u8 *)&joint_b);
        f = moby_anim_frame_number(obj);
        striking = 9.0f <= f;
    }
    if (pvars->unk_45C == 0 && D_001A73E8[0] == obj)
        pvars->unk_45C = 1;
    if (striking != 0) {
        vec_sub_ab(&middle, &joint_b, &joint_a);
        vec_scale(&middle, &middle, 0.5f);
        f = vec_length(&middle);
        vec_add_ab(&middle, &middle, &joint_a);
        damage = (f32)pvars->damage.damage;
        if (hero_body_kind[0] == 1)
            damage = 1.0f;
        ball_damage_pushed(obj, &middle, f, 1, 0, 1, 0, damage, 1.0f);
    }
}
/* localdecomp:end func_L19_003C27A8 */

/* localdecomp:start func_L19_003C2930 */
s32 timer_tick(s32);
void timer_tick_short(s32);
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);
extern u8 game_cameras[];

/* End-of-frame bookkeeping: probes the ground when near the point `game_cameras` (probably the
   camera), counts the state's age and ticks three timers. */
void launched_enemy_end_frame(struct Moby *moby) {
    s32 pvars;
    u16 age;

    pvars = moby->pvar;
    if (((moby->in_view) != 0) && (vec_distance_squared(game_cameras, &moby->position) < 1024.0f)) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x1E;
    }
    age = moby->state_time;
    if (age <= 0xFFFEU) {
        moby->state_time = (u16) (age + 1);
    }
    timer_tick_short(pvars + 0x414);
    timer_tick_short(pvars + 0x416);
    timer_tick(pvars + 0x458);
}
/* localdecomp:end func_L19_003C2930 */

/* localdecomp:start func_L19_003C29D0 */
extern void moby_set_state(void *, int, int);
/* Ends a dead enemy: one flagged to respawn goes back to its home position in state 1, any other
   is removed. */
void launched_enemy_remove(struct Moby *moby) {
    EnemyAwaitsLaunchView *pvars = moby->pvar;
    if (pvars->unk_444 != 0) {
        *(vu0_q *)&moby->position = pvars->v;
        moby_set_state(moby, 1, 1);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L19_003C29D0 */

/* localdecomp:start func_L19_003C2A20 */
void moby_killed(s32, s32, s32);
void death_list_add(void *, s32, void *);
extern u8 launched_enemy_remove_callback[];

/*
 * Kills the enemy and adds it to the death list. A respawning one first has the halfwords
 * (probably its reward) halved.
 */
void launched_enemy_die(struct Moby *moby) {
    struct LaunchedEnemyVars *pvars;

    pvars = moby->pvar;
#ifdef VERSION_ASIA
    if (moby->bolts > 0 && moby->xp != 0)
#endif
        moby_killed((s32) moby, 0, 3);
    if ((pvars->unk_444) != 0) {
        moby->unk_7F = 0;
        moby->xp = (u16) ((u16) (moby->xp) >> 1);
        moby->bolts = (u16) ((s32) (((u16)moby->bolts) << 0x10) >> 0x11);
    }
    death_list_add(moby, 0, launched_enemy_remove_callback);
}
/* localdecomp:end func_L19_003C2A20 */

/* localdecomp:start func_L19_003C2A98 */
extern u16 *moby_groups[];
__asm__(".extern D_L19_001DF71C, 16");
extern s32 moby_group_total;
extern void moby_set_state(void *a0, s32 a1, s32 a2);

/* Wakes the other class 0x1C13 enemies in the moby's group. */
void launched_enemy_wake_group(struct Moby *moby) {
    u16 *member;
    struct Moby *other;
    if (moby->group == 0xFF) return;
    member = moby_groups[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby->group])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && other->oclass == 0x1C13) {
            if (other->state == 2) {
                moby_set_state(other, 3, other->behavior);
            } else if (other->behavior == 4) {
                if (other->state != 0x10 && other->state != 1 && other->state != 0x11) {
                    moby_set_state(other, 8, 5);
                }
            }
        }
        member++;
    }
}
/* localdecomp:end func_L19_003C2A98 */

/* localdecomp:start func_L19_003C2BC0 */
/* Returns 1 for a class 0x1C13 enemy in animation state 1, that is, one still waiting to be
   launched. */
s32 enemy_awaits_launch(struct Moby *moby) {
    s32 waiting;

    waiting = 0;
    if ((moby != 0) && ((moby->oclass) == 0x1C13)) {
        waiting = (moby->behavior) == 1;
    }
    return waiting;
}
/* localdecomp:end func_L19_003C2BC0 */

/* localdecomp:start func_L19_003C2BF0 */

/* Launches a waiting enemy from a position with a velocity: resets its health and hit flags,
   restores its scale and collision, and sets state 5. */
void enemy_launch(struct Moby *moby, vu0_q *position, f32 *velocity) {
    struct EnemyLaunchVars *pvars;
    struct MobyClass *pclass;
    u16 flags;
    f32 scale;

    qzero(&moby->rotation);
    pvars = moby->pvar;
    *(vu0_q *)&moby->position = *position;
    *(vu0_q *)&pvars->unk_110 = *(vu0_q *)velocity;
    moby->rotation.z = fast_atan2(velocity[0], velocity[1]);
    *(s32 *)&pvars->unk_110.z = 0;
    pvars->unk_448 = velocity[2];
    pvars->damage.sucked_in = 0;
    pvars->damage.health = (f32)pvars->damage.max_health;
    pvars->unk_198 = 0;
    pvars->damage.swallowed = 0;
    pvars->damage.infected = 0;
    pvars->damage.infection_timer = 0;
    pvars->damage.life_state = 3;
    pclass = moby->pclass;
    scale = pclass->scale;
    flags = moby->mode_flags & 0xFFBE;
    moby->mode_flags = flags;
    moby->scale = scale;
    moby->mode_flags = flags | (pclass->mode_flags & 0x1000);
    moby->collision = pclass->collision;
    moby_set_state(moby, 5, 3);
}
/* localdecomp:end func_L19_003C2BF0 */

/* localdecomp:start func_L19_003C2CC8 */

__asm__(".extern D_L19_001DE880, 4");
__asm__(".extern D_L19_001DE884, 4");
__asm__(".extern D_L19_001DE888, 4");
__asm__(".extern D_L19_001DE88C, 4");
__asm__(".extern D_L19_001DE890, 4");
__asm__(".extern D_L19_001DE894, 4");
__asm__(".extern D_L19_001DE898, 4");
__asm__(".extern D_L19_001DE89C, 4");
__asm__(".extern D_L19_001DE8A0, 4");
__asm__(".extern D_L19_001DE8A4, 4");
__asm__(".extern D_L19_001DF240_003C2CC8, 4");
extern s32 launcher_show_aim_debug;
extern s32 launcher_hit_cooldown_frames;
extern f32 launcher_fire_speed;
extern s32 launcher_smoke_count;
extern f32 launcher_smoke_size_min;
extern f32 launcher_smoke_size_max;
extern f32 launcher_smoke_growth;
extern f32 launcher_smoke_spread;
extern f32 launcher_smoke_speed_min;
extern f32 launcher_smoke_speed_max;
extern s32 frame_counter_003C2CC8;
extern s32 frame_counter;
extern u8 sound_slots_base[];

extern void draw_callback2_add(void (*)(u8 *), u8 *);
extern void launcher_aim_debug_draw(struct Moby *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_colour_pulse_update(void *, void *);
extern void launcher_init(struct Moby *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 launcher_count_waiting(struct Moby *);
extern void launcher_next_aim(void *);
extern void sound_stop(s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *launcher_find_waiting(struct Moby *);
extern void enemy_launch(struct Moby *, vu0_q *, f32 *);
extern void get_moby_color(void *, s32 *, s32 *, s32 *);
extern void int_approach(void *, s32, s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 explosion_spawn(u8 *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);

/* Update of the launcher that fires enemies: waits to be activated, turns to its next aim point,
   fires a waiting group member with smoke, and when its health is gone smokes, changes color and
   explodes. */
void launcher_update(struct Moby *obj) {
    struct LauncherVars *pvars;
    struct MobyHit *hit;
    u8 *enemy;
    s32 z, y, x;
    vu0_v4 velocity;
    vu0_v4 va0;
    vu0_v4 vb0;
    vu0_v4 vc0;
    s32 i;
    s32 color;
    f32 angle;
    f32 size;
    f32 q;
    f32 q2;

    if (level_chunk_is_current_at(&obj->position) != 0) {
        if (obj->state == 0 && vec_distance_xy(&obj->position, hero_position) < 9.0f) {
            moby_remove(obj);
            return;
        }
        pvars = obj->pvar;
        if (launcher_show_aim_debug != 0)
            draw_callback2_add(launcher_aim_debug_draw, obj);
        hit = damage_queue_get(obj, 0x1170000, 0);
        if (hit != 0) {
            if (frame_counter_003C2CC8 >= pvars->unk_A4) {
                moby_play_sound(2, 0, obj);
                pvars->damage.health = pvars->damage.health - hit->damage;
                if (pvars->damage.health <= 0.0f)
                    moby_set_state(obj, 5, -1);
                pvars->pulse.to[0] = 0xFF;
                moby_hit_flash_start_front(obj, &pvars->pulse);
                pvars->unk_A4 = frame_counter + launcher_hit_cooldown_frames;
            }
            obj->hit = 0xFF;
        }
        if (obj->state != 5)
            moby_colour_pulse_update(obj, &pvars->pulse);
        if (obj->state == 0)
            launcher_init(obj);
        switch (obj->state) {
        case 1:
            if ((frame_counter & 0x1F) == (((s32)obj >> 8) & 0x1F)) {
                if ((pvars->cuboid_index == -1 || point_in_cuboid(hero_position, pvars->cuboid_index, 0)) &&
                    (pvars->group == -1 || moby_group_count(pvars->group, -1, 0) == 0))
                    moby_set_state(obj, 2, -1);
            }
            break;
        case 2:
            if (moby_state_entered(obj) != 0) {
                if (pvars->unk_90 < 10)
                    pvars->unk_94 = (s32)((f32)pvars->unk_90 * 50.0f);
                else
                    pvars->unk_94 = (pvars->unk_90 * 5 + 2) / 6;
            }
            timer_tick((s32)&pvars->unk_94);
            if (pvars->unk_98 != 0 && pvars->unk_94 <= 0 &&
                (frame_counter & 0xF) == (((s32)obj >> 8) & 0xF) && launcher_count_waiting(obj) > 0)
                moby_set_state(obj, 3, -1);
            break;
        case 3:
            if (moby_state_entered(obj) != 0) {
                if (pvars->slot == -1 ||
                    ((struct SoundSlot *)(sound_slots_base + (pvars->slot << 7)))->owner != obj ||
                    ((struct SoundSlot *)(sound_slots_base + (pvars->slot << 7)))->state == 0)
                    pvars->slot = moby_play_sound(1, 4, obj);
                launcher_next_aim(obj);
            }
            angle_approach(&pvars->unk_B0, pvars->rate_AC, &pvars->goal_A8, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
            quat_from_axis_rotation(pvars->unk_D0, 2, pvars->unk_B0);
            angle_approach(&pvars->angle_x, pvars->rate_B8, &pvars->goal_B4, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
            quat_from_axis_rotation(pvars->unk_110, 1, 1.5707964f - pvars->angle_x);
            if (obj->state_time >= 0x3D && __builtin_fabsf(pvars->goal_B4) < 0.00034906587f &&
                __builtin_fabsf(pvars->goal_A8) < 0.00034906587f) {
                if (pvars->slot != -1 &&
                    ((struct SoundSlot *)(sound_slots_base + (pvars->slot << 7)))->owner == obj &&
                    ((struct SoundSlot *)(sound_slots_base + (pvars->slot << 7)))->state != 0)
                    sound_stop(pvars->slot);
                pvars->slot = -1;
                moby_set_state(obj, 4, -1);
            }
            break;
        case 4:
            if (moby_state_entered(obj) != 0) {
                if (obj->cur_seq != 1)
                    moby_anim_blend(obj, 1, 0, 0);
                pvars->unk_98 = pvars->unk_98 - 1;
            }
            if (anim_frame_reached(obj, 8.0f) != 0) {
                dir_from_angles(&velocity, launcher_fire_speed, angle_add(obj->rotation.z, pvars->unk_B0), pvars->angle_x);
                moby_point_position(obj, 2, (u8 *)&va0);
                enemy = launcher_find_waiting(obj);
                if (enemy != 0) {
                    enemy_launch(enemy, (vu0_q *)&va0, (f32 *)&velocity);
                    moby_play_sound(0, 0, obj);
                    for (i = 0; i < launcher_smoke_count; i++) {
                        vec_scale(&vb0, &velocity, rand_range(launcher_smoke_speed_min, launcher_smoke_speed_max));
                        angle = rand_angle();
                        dir_from_angles(&vc0, launcher_smoke_spread, angle, rand_angle());
                        vec_add_ab(&vb0, &vb0, &vc0);
                        size = rand_range(launcher_smoke_size_min, launcher_smoke_size_max);
                        qzero(&vc0);
                        vb0.w = size;
                        vc0.w = size + launcher_smoke_growth;
                        color = colour_lerp(0x60202020, 0x60707070, rand_range(0.0f, 1.0f));
                        particle_spawn_three_phase(&va0, &vb0, &vc0, color, 0x30707070, 4, ((rand_below(0x1E) + 0x1E) * 5 + 2) / 6, 4, -1);
                    }
                }
            }
            if ((obj->anim_flags & 2) && obj->prev_seq == obj->cur_seq) {
                if (obj->prev_seq != 0)
                    moby_anim_blend(obj, 0, 0, 0);
                moby_set_state(obj, 2, -1);
            }
            break;
        case 5:
            if (pvars->slot != -1 &&
                ((struct SoundSlot *)(sound_slots_base + (pvars->slot << 7)))->owner == obj &&
                ((struct SoundSlot *)(sound_slots_base + (pvars->slot << 7)))->state != 0)
                sound_stop(pvars->slot);
            pvars->slot = -1;
            if (-0.2617994f < pvars->angle_x) {
                angle_approach(&pvars->angle_x, -1.5707964f, &pvars->goal_B4, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
                quat_from_axis_rotation(pvars->unk_110, 1, 1.5707964f - pvars->angle_x);
            }
            if (obj->state_time < 0x320) {
                vu0_v4 *pv = &velocity;
                qzero(&velocity);
                velocity.z = rand_range(0.020000001f, 0.030000001f);
                qzero(&va0);
                velocity.w = 0.1f;
                va0.w = 0.2f;
                q = rand_angle();
                q2 = rand_range(-0.15f, 0.15f);
                vb0.x = fast_cos(q) * q2;
                vb0.y = fast_sin(q) * q2;
                vb0.z = 0.5f;
                vec_add_ba(&vb0, &vb0, &obj->position);
                particle_spawn_three_phase(&vb0, pv, &va0, 0x75000000, 0x60404040,
                                  (rand_int(5, 10) * 5 + 2) / 6, (rand_int(0x3C, 0x64) * 5 + 2) / 6,
                                  (rand_int(0x14, 0x28) * 5 + 2) / 6, -1);
            }
            get_moby_color(obj, &x, &y, &z);
            int_approach(&x, 0, 2);
            int_approach(&z, 0, 2);
            int_approach(&y, 0, 2);
            moby_set_colour(obj, x, y, z);
            if (pvars->damage.health < -1.0f)
                moby_set_state(obj, 6, -1);
            break;
        case 6:
            qzero(&velocity);
            if (pvars->slot != -1 &&
                ((struct SoundSlot *)(sound_slots_base + (pvars->slot << 7)))->owner == obj &&
                ((struct SoundSlot *)(sound_slots_base + (pvars->slot << 7)))->state != 0)
                sound_stop(pvars->slot);
            pvars->slot = -1;
            moby_play_sound(3, 0, obj);
            explosion_spawn(&obj->position, 1.0f, 0, 8, 8, 8, 8, 10, 2, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            crate_debris_spawn(obj, 0xFFFD, &velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                              -1.0f, -1.0f, 1.0f, 1.0f);
            moby_killed((s32)obj, 0, 3);
            moby_remove(obj);
            return;
        }
        if (obj->state_time < 0xFFFF)
            obj->state_time = obj->state_time + 1;
    }
}
/* localdecomp:end func_L19_003C2CC8 */

/* localdecomp:start func_L19_003C3788 */
extern void joint_layer_hook(void *, s32, void *);

/* Initializes the launcher: default health of 10, picks the first aim point, hooks its two
   turning joints and sets state 1. */
void launcher_init(struct Moby *obj) {
    struct LauncherL19Vars *pvars = obj->pvar;
    f32 yaw;
    f32 pitch;

    pvars->damage.look_distance = 10;
    pvars->damage.look_height = 4;
    pvars->damage.aim_height = 0.5f;
    pvars->damage.life_state = 3;
    pvars->damage.hit_sound = 0;
    pvars->damage.unk_31[2] = 0;
    pvars->damage.suckable = 0;
    pvars->damage.riftable = 0;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 10;
        pvars->damage.health = 10.0f;
    }
    pvars->unk_9C = 0;
    pvars->unk_A8 = 0;
    pvars->unk_B4 = 0;
    pvars->yaw_AC = 0;
    pvars->unk_A0 = -1;
    launcher_next_aim(obj);
    joint_layer_hook(obj, 0, &pvars->layer);
    joint_layer_hook(obj, 1, &pvars->layer.rotation);
    yaw = *(f32 *)&pvars->yaw_AC;
    pitch = pvars->pitch_B8;
    pvars->yaw_B0 = yaw;
    pvars->pitch_BC = pitch;
    quat_from_axis_rotation(&pvars->layer.layer.transform, 2, yaw);
    quat_from_axis_rotation(&pvars->layer.speed, 1, 1.5707964f - pvars->pitch_BC);
    moby_set_state(obj, 1, -1);
}
/* localdecomp:end func_L19_003C3788 */

/* localdecomp:start func_L19_003C3898 */
typedef struct {
    /* 0x00 */ u8 pad[0x12];
    /* 0x12 */ s16 point_count;
    /* 0x14 */ u8 pad2[0xC];
    /* 0x20 */ s32 *unk_20;
    /* 0x24 */ u8 pad3[0xC];
} LauncherAimPath;
extern struct AreaTable *area_table;
extern Cuboid *cuboids;

/* Takes the next point of the launcher's path as its aim: sets the yaw toward it relative to the
   moby and a random pitch between 30 and 60 degrees. */
void launcher_next_aim(void *launcher) {
    struct Moby *obj = launcher;
    struct LauncherNextAimVars *pvars = obj->pvar;
    LauncherAimPath *path = &((LauncherAimPath *)&area_table->paths)[pvars->path_index];
    vu0_v4 point;
    f32 yaw;

    if (path->point_count == 1) {
        pvars->next = 0;
        point = cuboids[path->unk_20[0]].position;
    } else {
        Cuboid *points = cuboids;
        s32 next = (pvars->next + 1) % path->point_count;

        pvars->next = next;
        point = points[path->unk_20[next]].position;
    }
    yaw = fast_atan2(point.x - obj->position.x, point.y - obj->position.y);
    pvars->angle = angle_wrap_front(yaw - obj->rotation.z);
    pvars->unk_B8 = rand_range(DEG_TO_RAD(30.0f), DEG_TO_RAD(60.0f));
}
/* localdecomp:end func_L19_003C3898 */

/* localdecomp:start func_L19_003C3998 */
__asm__(".extern D_L19_001DF71C, 16");
extern s32 enemy_awaits_launch(struct Moby *a);

/* Counts the enemies in the launcher's group (pvar +0x80) that are still waiting to be launched. */
s32 launcher_count_waiting(struct Moby *launcher) {
    struct LauncherVars *pvars = launcher->pvar;
    s32 count;
    u16 *member;
    u8 *enemy;
    if (pvars->moby_group_index < 0)
        return 0;
    count = 0;
    member = moby_groups[pvars->moby_group_index];
    while ((pvars->moby_group_index & 0xFF) != 0xFF && moby_group_total >= pvars->moby_group_index && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[pvars->moby_group_index])) {
        enemy = moby_array + ((*member & 0x7FFF) << 8);
        if (enemy == 0)
            break;
        member++;
        if (enemy_awaits_launch(enemy))
            count++;
    }
    return count;
}
/* localdecomp:end func_L19_003C3998 */

/* localdecomp:start func_L19_003C3A78 */
__asm__(".extern D_L19_001DF71C, 16");
extern s32 enemy_awaits_launch(struct Moby *e);

/* Returns the first enemy in the launcher's group that is still waiting to be launched, or 0. */
u8 *launcher_find_waiting(struct Moby *launcher) {
    u16 *member;
    u8 *enemy;
    struct LauncherVars *pvars = launcher->pvar;
    if (pvars->moby_group_index < 0)
        return 0;
    member = moby_groups[pvars->moby_group_index];
    while ((pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[pvars->moby_group_index])) {
        enemy = moby_array + ((*member & 0x7FFF) << 8);
        if (enemy == 0)
            return 0;
        if (enemy_awaits_launch(enemy) != 0)
            return enemy;
        member++;
    }
    return 0;
}
/* localdecomp:end func_L19_003C3A78 */

/* localdecomp:start func_L19_003C3B60 */
extern void fx_beam(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);

/* Debug-style draw callback for the launcher: colored beams for the wanted and current yaw and
   pitch, and one to the aim point. */
void launcher_aim_debug_draw(struct Moby *moby) {
    vu0_v4 origin;
    vu0_v4 end;
    struct LauncherAimDebugVars *pvars = moby->pvar;
    LauncherAimPath *path;

    moby_point_position(moby, 0, (u8 *)&origin);
    end.x = fast_cos(angle_add(moby->rotation.z, pvars->angle)) * 10.0f;
    end.y = fast_sin(angle_add(moby->rotation.z, pvars->angle)) * 10.0f;
    end.z = 0.0f;
    vec_add_ba(&end, &end, &origin);
    fx_beam(&origin, &end, 0x16, 1, 0.025f, 1.0f, 0.0f, 0x60000080, 0x60000080, 0x60000080, 0x60000080);
    end.x = fast_cos(angle_add(moby->rotation.z, pvars->angle2)) * 5.0f;
    end.y = fast_sin(angle_add(moby->rotation.z, pvars->angle2)) * 5.0f;
    end.z = 0.0f;
    vec_add_ba(&end, &end, &origin);
    fx_beam(&origin, &end, 0x16, 1, 0.1f, 1.0f, 0.0f, 0x40000040, 0x40000040, 0x40000040, 0x40000040);
    dir_from_angles(&end, 10.0f, angle_add(moby->rotation.z, pvars->angle), pvars->pitch);
    vec_add_ab(&end, &end, &origin);
    fx_beam(&origin, &end, 0x16, 1, 0.025f, 1.0f, 0.0f, 0x60008000, 0x60008000, 0x60008000, 0x60008000);
    dir_from_angles(&end, 5.0f, angle_add(moby->rotation.z, pvars->angle), pvars->pitch2);
    vec_add_ab(&end, &end, &origin);
    fx_beam(&origin, &end, 0x16, 1, 0.1f, 1.0f, 0.0f, 0x40004000, 0x40004000, 0x40004000, 0x40004000);
    path = (LauncherAimPath *)((u8 *)((LauncherAimPath *)&area_table->paths) + pvars->unk_84 * 0x30);
    end = cuboids[path->unk_20[pvars->unk_9C]].position;
    fx_beam(&origin, &end, 0x16, 1, 0.05f, 1.0f, 0.0f, 0x60808080, 0x60808080, 0x60808080, 0x60808080);
}
/* localdecomp:end func_L19_003C3B60 */
