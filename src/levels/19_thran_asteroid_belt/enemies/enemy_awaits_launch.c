#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "names/levels/single/d_l19_001e2100.h"
#include "names/variants/levels/19_thran_asteroid_belt/enemies/enemy_awaits_launch.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { char p[0x444]; int f444; char q[0x470-0x448]; u128_t v; } B;
typedef struct { char p[0x10]; u128_t v; char q[0x68-0x20]; B *b; } A;

/* localdecomp:start func_L19_003C0938 */
extern void launched_enemy_move(void *, void *, int, float);

/* Moves the walker in mode 3: ballistic, using the velocity in its pvars and gravity. */
void launched_enemy_fly(char *moby) {
    launched_enemy_move(moby, moby + 0x10, 3, *(float *)(moby + 0xF8));
}
/* localdecomp:end func_L19_003C0938 */

/* localdecomp:start func_L19_003C0960 */
typedef struct { f32 x, y, z, w; } V_3C0960 __attribute__((aligned(16)));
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
extern void launched_enemy_wake_group(u8 *);
extern s32 moby_substate_entered(void *);
extern u8 *moby_damage_record(void *);
extern s32 moby_state_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 moby_anim_frame_number(u8 *);
extern void walker_move_by(void *, void *);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern f32 angle_add(f32, f32);
extern void launched_enemy_fly(char *);
extern void vec_jitter(void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 rand_below(s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 fast_atan2(f32, f32);
extern void launched_enemy_move(void *, void *, int, float);
typedef void (*Move_3C0960)(void *, void *, f32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 angle_wrap_front(f32);
extern void launched_enemy_melee_hit(u8 *);
extern void launched_enemy_stand(char *);
extern s32 enemy_knockback_update(void *, void *);
extern void launched_enemy_die(void *);
extern void launched_enemy_end_frame(void *);
extern void launched_enemy_remove(A *);

typedef struct {
    u8 pad0[0x30];
    f32 health;
    u8 pad34[0xA];
    u8 f3E;
    u8 pad3F[0x31];
    f32 f70;
    f32 f74;
    u8 pad78[0x7C];
    u8 *fF4;
    u8 padF8[0x4];
    s32 fFC;
    u8 pad100[0x10];
    f32 f110;
    f32 f114;
    f32 f118;
    u8 pad11C[0x44];
    V_3C0960 f160;
    u8 pad170[0x20];
    f32 f190;
    f32 f194;
    u8 pad198[0x88];
    V_3C0960 target_pos;
    u8 *target;
    s16 has_target;
    u8 pad236[0x1DE];
    s16 timer;
    s16 f416;
    u8 pad418[0x4];
    s32 attack_stage;
    u8 pad420[0x10];
    s32 patrol_path;
    s32 f434;
    s32 patrol_point;
    f32 wander_radius;
    u8 pad440[0x8];
    f32 vertical_velocity;
    u8 pad44C[0xC];
    s32 attack_delay;
    s32 f45C;
    V_3C0960 goal;
    V_3C0960 home;
} LaunchedEnemyPvars;
/* Main update of the class 0x1C13 enemy: waits dormant, is launched and lands, idles or patrols,
   approaches the target, strikes and leaps, and dies or returns home when its health is gone. */
void launched_enemy_update(u8 *obj) {
    LaunchedEnemyPvars *pvars;
    V_3C0960 v10;
    V_3C0960 v20;
    V_3C0960 v30;
    V_3C0960 v40;

    if (level_chunk_is_current_at(obj + 0x10) == 0)
        return;
    pvars = *(LaunchedEnemyPvars **)(obj + 0x68);
    if (obj[0x20] == 0 && vec_distance_xy(obj + 0x10, hero_position) < 9.0f) {
        moby_remove(obj);
        return;
    }
    launched_enemy_hits_and_target(obj);
    if (obj == 0 || obj[0x20] == 0xFE || obj[0x20] == 0xFD)
        return;
    if (obj[0x20] != 0x10) {
        switch (obj[0x95]) {
        case 1:
        case 2:
        case 3:
            break;
        case 4:
            if (pvars->has_target == 1) {
                moby_set_state(obj, 9, 6);
                launched_enemy_wake_group(obj);
            }
            break;
        case 5:
            if (moby_substate_entered(obj) != 0)
                pvars->f416 = 500;
            if (pvars->has_target == 1) {
                moby_set_state(obj, 9, 6);
                launched_enemy_wake_group(obj);
            }
            if (pvars->f416 <= 0)
                moby_set_state(obj, 6, 4);
            break;
        case 6:
            if (pvars->has_target == 0)
                moby_set_state(obj, 8, 5);
            if (pvars->target != 0) {
                u8 *q = moby_damage_record(pvars->target);
                if (q != 0)
                    q[0x31] = 0xFF;
            }
            break;
        case 7:
            if (moby_substate_entered(obj) != 0)
                launched_enemy_wake_group(obj);
            break;
        }
    }
    switch (obj[0x20]) {
    case 1:
        if (moby_state_entered(obj) != 0) {
            *(s32 *)(obj + 0x98) = 0;
            *(u16 *)(obj + 0x34) = (*(u16 *)(obj + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(obj, 1);
        }
        break;
    case 2:
        if (moby_state_entered(obj) != 0) {
            *(s32 *)(obj + 0x98) = 0;
            *(u16 *)(obj + 0x34) &= 0xEFFF;
            pvars->f3E = 3;
            if (obj[0x43] != 2)
                moby_anim_blend(obj, 2, 0, 0);
        }
        if (pvars->has_target == 1) {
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
            *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
            *(u16 *)(obj + 0x34) |= 0x1000;
            if (obj[0x43] != 3)
                moby_anim_blend(obj, 3, 0, 0);
        }
        if (obj[0x43] == 3 && obj[0x42] == obj[0x43]) {
            d = moby_anim_frame_number(obj);
            qzero(&v10);
            t = 1.0f - (d - 0.0f) / 10.0f;
            v10.z = launched_enemy_launch_lift * t * t;
            ((s32 (*)(void *, void *))walker_move_by)(obj, &v10);
            for (i = 0; i < launched_enemy_launch_particle_count; i++) {
                a = rand_angle();
                v20.x = fast_cos(a) * pvars->f70;
                v20.y = fast_sin(a) * pvars->f70;
                v20.z = 0.0f;
                vec_add_ba(&v20, &v20, obj + 0x10);
                v20.z = v20.z + pvars->f70;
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
                pvars->f3E = 1;
                if (obj[0x43] != 4)
                    moby_anim_blend(obj, 4, 0, 0);
            }
        } else if (obj[0x43] == 4 && obj[0x42] == obj[0x43]) {
            qzero(&v10);
            pvars->vertical_velocity = pvars->vertical_velocity - 0.002f;
            v10.z = pvars->vertical_velocity;
            ((s32 (*)(void *, void *))walker_move_by)(obj, &v10);
            if (*(f32 *)(obj + 0x18) <= pvars->home.z + 0.05f) {
                *(f32 *)(obj + 0x18) = pvars->home.z;
                if (obj[0x43] != 5)
                    moby_anim_blend(obj, 5, 0, 0);
            }
        }
        if (obj[0x43] == 5 && anim_frame_reached(obj, 28.0f) != 0) {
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
            if (obj[0x43] != 6)
                moby_anim_blend(obj, 6, 0, 0);
            pvars->fFC = 0;
        }
        v10 = *(V_3C0960 *)(obj + 0x10);
        *(f32 *)(obj + 0xF4) = angle_add(*(f32 *)(obj + 0xF4), 0.25132743f);
        launched_enemy_fly((char *)obj);
        for (i = 0; i < 2; i++) {
            qzero(&v20);
            vec_jitter(&v20, 0.010000001f);
            qzero(&v30);
            v20.w = 0.5f;
            vec_jitter(&v30, 0.002f);
            qzero(&v40);
            v30.w = 0.75f;
            vec_jitter(&v40, 0.25f);
            vec_add_ab(&v40, &v40, obj + 0x10);
            col = colour_lerp(0x60202020, 0x60707070, rand_range(0.0f, 1.0f));
            n = ((rand_below(0xF) + 0x1E) * 5 + 2) / 6;
            particle_spawn_three_phase(&v40, &v20, &v30, col, 0x30707070, 8, n, ((rand_below(0xF) + 5) * 5 + 2) / 6, -1);
        }
        if (pvars->vertical_velocity < 0.0f && pvars->fFC != 0) {
            *(f32 *)(obj + 0x18) = raycast_down_height_front(obj + 0x10, 0, 0, 0.5f);
            *(f32 *)(obj + 0xF4) = 0.0f;
            pvars->f3E = 1;
            moby_set_state(obj, 6, 4);
        }
        break;
    }
    case 6:
        if (moby_state_entered(obj) != 0 || (obj[0x43] == 1 && (obj[0x60] & 2) && obj[0x42] == obj[0x43])) {
            if (obj[0x43] != 0)
                moby_anim_blend(obj, 0, rand_below((*(u8 **)(*(u8 **)(obj + 0x24) + 0x48))[0x10]), 8);
            pvars->timer = (rand_int(0xB4, 0x168) * 5 + 2) / 6;
        }
        if (pvars->timer == 0) {
            pvars->timer = -1;
            if (obj[0x43] != 1)
                moby_anim_blend(obj, 1, 0, 8);
        }
        if (pvars->f434 != 0)
            moby_set_state(obj, 7, 4);
        launched_enemy_stand((char *)obj);
        break;
    case 7: {
        f32 a;
        u8 *path;
        s32 n;
        if (moby_state_entered(obj) != 0) {
            if (obj[0x43] != 9)
                moby_anim_blend(obj, 9, rand_below((*(u8 **)(*(u8 **)(obj + 0x24) + 0x6C))[0x10]), 8);
            pvars->timer = (rand_int(0x168, 0x1E0) * 5 + 2) / 6;
            pvars->goal = *(V_3C0960 *)(obj + 0x10);
        }
        if (pvars->timer == 0) {
            pvars->timer = -1;
            if (obj[0x43] != 1)
                moby_anim_blend(obj, 1, 0, 8);
        }
        if (obj[0x43] == 1) {
            if ((obj[0x60] & 2) && obj[0x42] == obj[0x43]) {
                if (obj[0x42] != 9)
                    moby_anim_blend(obj, 9, rand_below((*(u8 **)(*(u8 **)(obj + 0x24) + 0x6C))[0x10]), 8);
                pvars->timer = (rand_int(0x168, 0x1E0) * 5 + 2) / 6;
            }
            launched_enemy_stand((char *)obj);
            break;
        }
        ((Move_3C0960)launched_enemy_move)(obj, &pvars->goal,
                                         fast_atan2(pvars->goal.x - *(f32 *)(obj + 0x10), pvars->goal.y - *(f32 *)(obj + 0x14)), 1);
        if (dist2_xy(obj + 0x10, &pvars->goal) < launched_enemy_arrive_distance * launched_enemy_arrive_distance) {
            if (pvars->patrol_path >= 0) {
                path = map_path_table[pvars->patrol_path];
                n = pvars->patrol_point;
                pvars->goal = *(V_3C0960 *)(path + n * 16 + 0x10);
                pvars->patrol_point = n + 1;
                if (n + 1 >= *(s32 *)path)
                    pvars->patrol_point = 0;
            } else {
                a = rand_angle();
                pvars->goal.x = fast_cos(a) * pvars->wander_radius;
                pvars->goal.y = fast_sin(a) * pvars->wander_radius;
                pvars->goal.z = 0.0f;
                vec_add_ab(&pvars->goal, &pvars->goal, &pvars->home);
            }
        }
        break;
    }
    case 8:
        if (moby_state_entered(obj) != 0 || pvars->timer <= 0) {
            if (obj[0x43] != 1)
                moby_anim_blend(obj, 1, 0, 5);
        }
        if (obj[0x43] == 1 && (obj[0x60] & 2) && obj[0x42] == obj[0x43]) {
            if (obj[0x42] != 0)
                moby_anim_blend(obj, 0, rand_below((*(u8 **)(*(u8 **)(obj + 0x24) + 0x48))[0x10]), 5);
            pvars->timer = (rand_int(0x3C, 0xB4) * 5 + 2) / 6;
        }
        launched_enemy_stand((char *)obj);
        break;
    case 9: {
        f32 a;
        u8 *q;
        if (moby_state_entered(obj) != 0) {
            if (obj[0x43] != 10)
                moby_anim_blend(obj, 10, rand_below((*(u8 **)(*(u8 **)(obj + 0x24) + 0x70))[0x10]), 5);
        }
        a = fast_atan2(*(f32 *)(obj + 0x10) - pvars->target_pos.x, *(f32 *)(obj + 0x14) - pvars->target_pos.y);
        pvars->goal.x = fast_cos(a) * launched_enemy_standoff_distance;
        pvars->goal.y = fast_sin(a) * launched_enemy_standoff_distance;
        pvars->goal.z = 0.0f;
        vec_add_ab(&pvars->goal, &pvars->goal, &pvars->target_pos);
        ((Move_3C0960)launched_enemy_move)(obj, &pvars->goal, 0.0f, 2);
        q = pvars->fF4;
        if (q != 0 && *(s16 *)(q + 0xAA) == 0x1C13) {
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
        if (dist2_xy(obj + 0x10, &pvars->goal) < launched_enemy_arrive_distance * launched_enemy_arrive_distance)
            moby_set_state(obj, 10, -1);
        break;
    }
    case 10:
        if (moby_state_entered(obj) != 0) {
            pvars->attack_stage = 4;
            pvars->attack_delay = launched_enemy_attack_delay_frames;
            pvars->f45C = 0;
            if (obj[0x43] != 0)
                moby_anim_blend(obj, 0, rand_below((*(u8 **)(*(u8 **)(obj + 0x24) + 0x48))[0x10]), pvars->attack_delay >> 1);
        }
        if (pvars->attack_delay <= 0 && pvars->attack_stage == 4) {
            pvars->attack_stage = 1;
            if (obj[0x43] != 0xC)
                moby_anim_blend(obj, 0xC, 0, 5);
        }
        if (pvars->f45C == 0 && obj[0x43] == 0xC && (obj[0x60] & 2) && obj[0x42] == obj[0x43]) {
            pvars->attack_stage = 2;
            if (obj[0x43] != 0xD)
                moby_anim_blend(obj, 0xD, 0, 0);
        }
        if ((obj[0x43] == 0xD && anim_frame_reached(obj, 40.0f) != 0) ||
            (pvars->f45C != 0 && obj[0x43] == 0xC && (obj[0x60] & 2) && obj[0x42] == obj[0x43])) {
            if (dist2_xy(obj + 0x10, &pvars->target_pos) < launched_enemy_strike_range_squared) {
                pvars->attack_stage = 3;
                if (obj[0x43] != 0xE)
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
            if (obj[0x43] != 0xE)
                moby_anim_blend(obj, 0xE, 0, 5);
            pvars->goal = *(V_3C0960 *)(obj + 0x10);
            obj[0xBC] = 0;
        }
        if (anim_frame_reached(obj, 6.0f) != 0) {
            pvars->vertical_velocity = launched_enemy_hop_back_lift;
            pvars->f110 = fast_cos(*(f32 *)(obj + 0xF8)) * -launched_enemy_hop_back_speed;
            pvars->f114 = fast_sin(*(f32 *)(obj + 0xF8)) * -launched_enemy_hop_back_speed;
            pvars->f118 = 0.0f;
            obj[0xBC] = 3;
        }
        if (anim_frame_reached(obj, 20.0f) != 0) {
            *(f32 *)(obj + 0x18) = raycast_down_height_front(obj + 0x10, 0, 0, 0.5f);
            pvars->vertical_velocity = 0.0f;
            pvars->goal = *(V_3C0960 *)(obj + 0x10);
            obj[0xBC] = 0;
        }
        if (anim_frame_reached(obj, 28.0f) != 0) {
            a = fast_atan2(*(f32 *)(obj + 0x10) - pvars->target_pos.x, *(f32 *)(obj + 0x14) - pvars->target_pos.y);
            r = *(f32 *)(pvars->target + 0xF8);
            if (launched_enemy_strike_range_squared < dist2_xy(obj + 0x10, hero_position))
                moby_set_state(obj, 9, -1);
            else if (angle_wrap_front(r - a) < 0.0f)
                moby_set_state(obj, 0xC, -1);
            else
                moby_set_state(obj, 0xD, -1);
        }
        ((Move_3C0960)launched_enemy_move)(obj, &pvars->goal, *(f32 *)(obj + 0xF8), obj[0xBC]);
        break;
    }
    case 12:
    case 13: {
        f32 a;
        V_3C0960 *pv;
        if (moby_state_entered(obj) != 0) {
            a = angle_wrap_front(*(f32 *)(obj + 0xF8) + (obj[0x20] == 0xD ? -1.5707964f : 1.5707964f));
            pv = &v10;
            v10 = *(V_3C0960 *)(obj + 0x10);
            v10.z = v10.z + 0.1f;
            v20.x = fast_cos(a) * launched_enemy_side_hop_probe_distance;
            v20.y = fast_sin(a) * launched_enemy_side_hop_probe_distance;
            v20.z = v10.z;
            if (coll_line(pv, &v20, 0, obj, 0) != 0) {
                moby_set_state(obj, 9, -1);
            } else {
                if (obj[0x43] != (obj[0x20] == 0xD ? 7 : 8))
                    moby_anim_blend(obj, obj[0x20] == 0xD ? 7 : 8, 0, 5);
                pvars->goal = *(V_3C0960 *)(obj + 0x10);
                obj[0xBC] = 0;
            }
        }
        if (anim_frame_reached(obj, 6.0f) != 0) {
            pvars->vertical_velocity = launched_enemy_side_hop_lift;
            a = angle_wrap_front(*(f32 *)(obj + 0xF8) + (obj[0x20] == 0xD ? -1.5707964f : 1.5707964f));
            pvars->f110 = fast_cos(a) * launched_enemy_side_hop_speed;
            pvars->f114 = fast_sin(a) * launched_enemy_side_hop_speed;
            pvars->f118 = 0.0f;
            obj[0xBC] = 3;
        }
        if (anim_frame_reached(obj, 23.0f) != 0) {
            *(f32 *)(obj + 0x18) = raycast_down_height_front(obj + 0x10, 0, 0, 0.5f);
            pvars->vertical_velocity = 0.0f;
            pvars->goal = *(V_3C0960 *)(obj + 0x10);
            obj[0xBC] = 0;
        }
        if (anim_frame_reached(obj, 42.0f) != 0)
            moby_set_state(obj, 9, -1);
        ((Move_3C0960)launched_enemy_move)(obj, &pvars->goal, *(f32 *)(obj + 0xF8), obj[0xBC]);
        break;
    }
    case 14:
        if (moby_state_entered(obj) != 0 && obj[0x43] != 0xB)
            moby_anim_blend(obj, 0xB, 0, 5);
        if (anim_frame_reached(obj, 36.0f) != 0)
            moby_set_state(obj, 9, -1);
        ((Move_3C0960)launched_enemy_move)(obj, obj + 0x10,
                                         fast_atan2(pvars->target_pos.x - *(f32 *)(obj + 0x10), pvars->target_pos.y - *(f32 *)(obj + 0x14)), 0);
        break;
    case 15:
        if (moby_state_entered(obj) != 0) {
            if (D_001A73E8[0] == obj) {
                if (obj[0x43] != 0xF)
                    moby_anim_blend(obj, 0xF, 0, 5);
            } else {
                pvars->timer = rand_int(0xC, 0x32);
                if (obj[0x43] != 0)
                    moby_anim_blend(obj, 0, rand_below((*(u8 **)(*(u8 **)(obj + 0x24) + 0x48))[0x10]), 5);
            }
            *(f32 *)(obj + 0x48) = 1.0f;
        }
        if (pvars->timer <= 0 && obj[0x43] == 0)
            moby_anim_blend(obj, 0xF, 0, 5);
        if (anim_frame_reached(obj, 70.0f) != 0)
            moby_set_state(obj, 6, 4);
        ((Move_3C0960)launched_enemy_move)(obj, obj + 0x10,
                                         fast_atan2(pvars->target_pos.x - *(f32 *)(obj + 0x10), pvars->target_pos.y - *(f32 *)(obj + 0x14)), 0);
        break;
    case 16: {
        s32 n;
        if (pvars->health <= 0.0f) {
            pvars->f190 = pvars->f70 * 3.0f;
            pvars->f194 = pvars->f74 * 3.0f;
        }
        n = enemy_knockback_update(obj, &pvars->f160);
        if (n & 1) {
            moby_set_state(obj, 0x11, 7);
        } else if (n & 2) {
            if (obj[0x95] == 6)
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
    if (pvars->health <= 0.0f && obj[0x20] != 0x10 && obj[0x20] != 1 && obj[0x20] != 0x11) {
        launched_enemy_die(obj);
        launched_enemy_remove((A *)obj);
    }
}
/* localdecomp:end func_L19_003C0960 */

/* localdecomp:start func_L19_003C1F18 */
typedef struct { f32 x, y, z, w; } V_3C1F18 __attribute__((aligned(16)));
typedef struct { u8 p0[0xBF4]; u8 *xBF4; u8 p1[0x25C0 - 0xBF8]; u8 *x25C0; u8 p2[0x2850 - 0x25C4]; s32 x2850; } LaunchedEnemyHeroView;
extern LaunchedEnemyHeroView hero;
extern u8 hero_body_kind[];
extern u8 *moby_array;
__asm__(".extern D_L19_001DF71C, 16");
extern u8 *coll_hit_moby[];
extern void launched_enemy_init(u8 *);
extern void joint_layer_target_scale_by_flag(void *, float *, float, int, int);
extern s32 enemy_take_hit_from_pvars(u8 *, s32, s32, s32);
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
    u8 *obj = arg;
    u8 *p = *(u8 **)(obj + 0x68);
    u8 *assigned;
    s32 assigned_index;
    s32 found;
    s32 had_target;
    s32 state; s32 anim_state; s16 s2;
    unsigned long st; /* 64-bit: its lbu differs as RTL from the state test's, so reorg keeps retail's beql */
    V_3C1F18 from;
    V_3C1F18 to;

    if (obj[0x20] == 0)
        launched_enemy_init(obj);
    obj[0x62] = 0;
    joint_layer_target_scale_by_flag(obj, (float *)(p + 0x240), 2.5f, 0, 1);
    if ((*(unsigned long *)(obj + 0x30) & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || *(s32 *)(obj + 0x98) != 0) {
        if (obj[0x20] != 2) {
            if (hero_body_kind[0] == 1) {
                *(f32 *)(p + 0x30) = 1.0f;
                *(s16 *)(p + 0x34) = 1;
            }
            if (enemy_take_hit_from_pvars(obj, 0, 0, 0) != 0)
                launched_enemy_wake_group(obj);
        }
    }
    obj[0xA8] = 0xFF;
    enemy_infection_update(obj, p + 0x30, 0);
    if (*(s16 *)(p + 0x19A) == 0xD) {
        moby_set_state(obj, 0x11, 7);
        return;
    }
    switch ((u8)(s2 = obj[0x95])) {
    case 1:
        goto done95;
    case 7:
        break;
    default:
        if (p[0x3E] == 2 || p[0x5E] != 0 || p[0x60] != 0) {
            moby_killed((s32)obj, 0, 3);
            if (*(s32 *)(p + 0x444) != 0) {
                *(s8 *)(obj + 0x7F) = 0;
                *(u16 *)(obj + 0xB6) = (u16)((u16)(*(u16 *)(obj + 0xB6)) >> 1);
                *(u16 *)(obj + 0xB4) = (u16)((s32)((*(u16 *)(obj + 0xB4)) << 0x10) >> 0x11);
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
        enemy_roster_add(obj, p[0x5F] ? 5 : 3);
    }
done95:
    {
    u8 *target = *(u8 **)(p + 0x230);
    if (target != 0) {
        s32 hero_like = 0;
        if (target == hero.x25C0 || target == hero.xBF4 || *(s16 *)(target + 0xAA) == 0x173B)
            hero_like = 1;
        if (!hero_like ? (target != hero.x25C0 && (target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD)) : hero.x2850 <= 0) {
            state = obj[0x20];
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
    st = obj[0x20];
    if (st == 0xF)
        return;
    found = 0;
    had_target = *(s16 *)(p + 0x234) == 1;
    assigned_index = *(s32 *)(p + 0x410);
    if (assigned_index >= 0) {
        assigned = moby_array + (assigned_index << 8);
        if (assigned != 0) {
            if ((*(s32 *)(p + 0x428) >= 0 && point_in_shape_group(assigned + 0x10, *(s32 *)(p + 0x428)) != 0) ||
                (*(s32 *)(p + 0x428) < 0 && enemy_target_in_range(assigned, obj + 0x10, *(f32 *)(p + 0x42C), 3.0f) != 0)) {
                *(u8 **)(p + 0x230) = assigned;
                *(s16 *)(p + 0x234) = 1;
                found = 1;
                *(u128_t *)(p + 0x220) = *(u128_t *)(assigned + 0x10);
            }
        }
    }
    if (!found) {
        anim_state = obj[0x95];
        if (anim_state == 4 || anim_state == 2)
            enemy_find_target(obj, *(s32 *)(p + 0x420), 0, 0, 0, 0, p[0x5F] ? 3 : 1, 0, 0, 0, *(f32 *)(p + 0x424), 3.0f, 1.0f);
        else
            enemy_find_target(obj, *(s32 *)(p + 0x428), 0, 0, 0, 0, p[0x5F] ? 3 : 1, 0, 0, 0, *(f32 *)(p + 0x42C), 3.0f, 1.0f);
    }
    if (had_target)
        return;
    if (*(s16 *)(p + 0x234) != 1)
        return;
    from = *(V_3C1F18 *)(obj + 0x10);
    from.z = from.z + 0.5f;
    to = *(V_3C1F18 *)(p + 0x220);
    to.z = to.z + 0.5f;
    if (coll_line(&from, &to, 0, obj, 0) != 0 && coll_hit_moby[0] != *(u8 **)(p + 0x230))
        *(s16 *)(p + 0x234) = 0;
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
void launched_enemy_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 a, b;

    pvars[0x58] = 10;
    pvars[0x5A] = 2;
    *(f32 *)(pvars + 0x40) = 0.3f;
    pvars[0x39] = 1;
    pvars[0x3E] = 1;
    pvars[0x3F] = 1;
    pvars[0x60] = 0;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(f32 *)(pvars + 0x30) = 1.0f;
        *(u16 *)(pvars + 0x34) = 1;
    }
    b = launched_enemy_arrive_distance_sda;
    a = D_001DE838_sda;
    pvars[0x170] = 16;
    *(f32 *)(pvars + 0x70) = a;
    *(f32 *)(pvars + 0x74) = a;
    *(f32 *)(pvars + 0xA4) = b;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 1.553343f;
    *(f32 *)(pvars + 0xA0) = 0.17453292f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    *(f32 *)(pvars + 0x190) = a;
    *(f32 *)(pvars + 0x194) = a;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    if (func_00437E78(3)) {
        pvars[0x176] = 17;
        pvars[0x1D3] = 14;
        pvars[0x1D2] = 7;
    } else {
        pvars[0x176] = 18;
        pvars[0x1D3] = 16;
        pvars[0x1D2] = 7;
    }
    pvars[0x171] = 16;
    pvars[0x1CC] = 8;
    pvars[0x1CD] = 17;
    pvars[0x1DB] = 22;
    *(f32 *)(pvars + 0x1B8) = 0.1f;
    *(f32 *)(pvars + 0x1BC) = 1.0f;
    *(f32 *)(pvars + 0x17C) = 0.3f;
    *(f32 *)(pvars + 0x180) = 0.025000002f;
    *(f32 *)(pvars + 0x184) = 0.006f;
    *(f32 *)(pvars + 0x188) = 0.010000001f;
    *(f32 *)(pvars + 0x18C) = 0.00080000004f;
    pvars[0x1A9] = 1;
    pvars[0x1DA] = 0;
    pvars[0x1D8] = 0;
    *(f32 *)(pvars + 0x1A0) = *(f32 *)(moby + 0x18) - 10.0f;
    *(s16 *)(pvars + 0x414) = 0;
    *(s16 *)(pvars + 0x416) = 0;
    *(s32 *)(pvars + 0x418) = 0;
    *(s32 *)(pvars + 0x41C) = 0;
    *(s32 *)(pvars + 0x448) = 0;
    *(s32 *)(pvars + 0x44C) = 0;
    *(s32 *)(pvars + 0x438) = 0;
    *(u128_t *)(pvars + 0x460) = *(u128_t *)(moby + 0x10);
    *(u128_t *)(pvars + 0x470) = *(u128_t *)(moby + 0x10);
    if (!func_00437E78(3)) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    if (*(s32 *)(pvars + 0x440)) {
        func_00439570(moby, 2, 2);
    } else if (*(s32 *)(pvars + 0x444)) {
        func_00439570(moby, 1, 1);
    } else if (*(s32 *)(pvars + 0x434)) {
        func_00439570(moby, 7, 4);
    } else {
        func_00439570(moby, 6, 4);
    }
}
/* localdecomp:end func_L19_003C2388 */

/* localdecomp:start func_L19_003C2628 */
typedef struct { f32 x, y, z, w; } V_3C2628 __attribute__((aligned(16)));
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
extern void walker_move_by(void *, void *);

/* Moves the enemy in a walker mode: 0 turns in place to heading, 1 and 2 step toward goal, 3
   flies with gravity. Changing mode reloads the walker's speed values. */
void launched_enemy_move(void *walker_moby, void *goal, int mode, float heading) {
    u8 *obj = walker_moby;
    u8 *pvars = *(u8 **)(obj + 0x68);
    V_3C2628 move;
    f32 speed_scale;

    if (mode != *(s32 *)(pvars + 0x418)) {
        if (mode == 2)
            *(f32 *)(obj + 0x48) = launched_enemy_run_speed_scale;
        if (launched_enemy_force_slow != 0)
            *(f32 *)(obj + 0x48) = 0.1f;
        speed_scale = *(f32 *)(obj + 0x48);
        walker_set_params(obj, launched_enemy_walk_accels[mode] * speed_scale, launched_enemy_walk_speeds[mode] * speed_scale, speed_scale * 0.0050265486f, speed_scale * 0.12566371f);
        if (mode == 3)
            *(s32 *)(pvars + 0xA8) = 0x514;
        else
            *(s32 *)(pvars + 0xA8) = 0;
    }
    *(s32 *)(pvars + 0x418) = mode;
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
        move = *(V_3C2628 *)(pvars + 0x110);
        move.z = *(f32 *)(pvars + 0x448);
        *(f32 *)(pvars + 0x448) = *(f32 *)(pvars + 0x448) - (*(f32 *)(pvars + 0x9C) + *(f32 *)(pvars + 0x9C));
        walker_move_by(obj, &move);
        break;
    }
}
/* localdecomp:end func_L19_003C2628 */

/* localdecomp:start func_L19_003C27A8 */
typedef struct { f32 x, y, z, w; } V_3C27A8 __attribute__((aligned(16)));
extern u8 hero_body_kind[];
extern u8 *D_001A73E8[];
extern void moby_point_position(u8 *a0, s32 a1, u8 *a2);
extern f32 moby_anim_frame_number(u8 *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void ball_damage_pushed(u8 *, void *, f32, s32, s32, s32, s32, f32, f32);

/* Applies the melee hit: once the animation has reached the strike frame, damages what lies
   around the midpoint of a pair of joints chosen by pvar +0x41C. */
void launched_enemy_melee_hit(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    V_3C27A8 joint_a;
    V_3C27A8 joint_b;
    V_3C27A8 middle;
    f32 f;
    f32 damage;
    u8 striking = 0;

    if (*(s32 *)(pvars + 0x41C) == 2) {
        moby_point_position(obj, 1, (u8 *)&joint_a);
        moby_point_position(obj, 2, (u8 *)&joint_b);
        f = moby_anim_frame_number(obj);
        striking = 20.0f <= f;
    } else if (*(s32 *)(pvars + 0x41C) == 1) {
        moby_point_position(obj, 3, (u8 *)&joint_a);
        moby_point_position(obj, 4, (u8 *)&joint_b);
        f = moby_anim_frame_number(obj);
        striking = 9.0f <= f;
    }
    if (*(s32 *)(pvars + 0x45C) == 0 && D_001A73E8[0] == obj)
        *(s32 *)(pvars + 0x45C) = 1;
    if (striking != 0) {
        vec_sub_ab(&middle, &joint_b, &joint_a);
        vec_scale(&middle, &middle, 0.5f);
        f = vec_length(&middle);
        vec_add_ab(&middle, &middle, &joint_a);
        damage = (f32)pvars[0x44];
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
void launched_enemy_end_frame(void *moby) {
    s32 pvars;
    u16 age;

    pvars = *(s32 *)((u8 *)moby + 0x68);
    if (((*(u8 *)((u8 *)moby + 0x31)) != 0) && (vec_distance_squared(game_cameras, moby + 0x10) < 1024.0f)) {
        moby_ground_probe(moby);
        *(s8 *)((u8 *)moby + 0x6F) = 0x1E;
    }
    age = *(u16 *)((u8 *)moby + 0x96);
    if (age <= 0xFFFEU) {
        *(u16 *)((u8 *)moby + 0x96) = (u16) (age + 1);
    }
    timer_tick_short(pvars + 0x414);
    timer_tick_short(pvars + 0x416);
    timer_tick(pvars + 0x458);
}
/* localdecomp:end func_L19_003C2930 */

/* localdecomp:start func_L19_003C29D0 */
extern void moby_set_state(void *, int, int);
extern void moby_remove(void *);
/* Ends a dead enemy: one flagged to respawn goes back to its home position in state 1, any other
   is removed. */
void launched_enemy_remove(A *moby) {
    B *pvars = moby->b;
    if (pvars->f444 != 0) {
        moby->v = pvars->v;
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

/* Kills the enemy and adds it to the death list. A respawning one first has the halfwords at
   +0xB4 and +0xB6 (probably its reward) halved. */
void launched_enemy_die(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    moby_killed((s32) moby, 0, 3);
    if ((*(s32 *)((u8 *)pvars + 0x444)) != 0) {
        *(s8 *)((u8 *)moby + 0x7F) = 0;
        *(u16 *)((u8 *)moby + 0xB6) = (u16) ((u16) (*(u16 *)((u8 *)moby + 0xB6)) >> 1);
        *(u16 *)((u8 *)moby + 0xB4) = (u16) ((s32) ((*(u16 *)((u8 *)moby + 0xB4)) << 0x10) >> 0x11);
    }
    death_list_add(moby, 0, launched_enemy_remove_callback);
}
/* localdecomp:end func_L19_003C2A20 */

/* localdecomp:start func_L19_003C2A98 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L19_001DF71C, 16");
extern s32 moby_group_total;
extern void moby_set_state(void *a0, s32 a1, s32 a2);

/* Wakes the other class 0x1C13 enemies in the moby's group. */
void launched_enemy_wake_group(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF) return;
    member = moby_groups[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby[0x21]])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && *(s16 *)(other + 0xAA) == 0x1C13) {
            if (other[0x20] == 2) {
                moby_set_state(other, 3, other[0x95]);
            } else if (other[0x95] == 4) {
                if (other[0x20] != 0x10 && other[0x20] != 1 && other[0x20] != 0x11) {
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
s32 enemy_awaits_launch(void *moby) {
    s32 waiting;

    waiting = 0;
    if ((moby != 0) && ((*(s16 *)((u8 *)moby + 0xAA)) == 0x1C13)) {
        waiting = (*(u8 *)((u8 *)moby + 0x95)) == 1;
    }
    return waiting;
}
/* localdecomp:end func_L19_003C2BC0 */

/* localdecomp:start func_L19_003C2BF0 */
extern f32 fast_atan2(f32, f32);
extern void moby_set_state(void *, s32, s32);

/* Launches a waiting enemy from a position with a velocity: resets its health and hit flags,
   restores its scale and collision, and sets state 5. */
void enemy_launch(u8 *moby, u128_t *position, f32 *velocity) {
    u8 *pvars;
    u8 *pclass;
    u16 flags;
    f32 scale;

    qzero(moby + 0xF0);
    pvars = *(u8 **)(moby + 0x68);
    *(u128_t *)(moby + 0x10) = *position;
    *(u128_t *)(pvars + 0x110) = *(u128_t *)velocity;
    *(f32 *)(moby + 0xF8) = fast_atan2(velocity[0], velocity[1]);
    *(s32 *)(pvars + 0x118) = 0;
    *(f32 *)(pvars + 0x448) = velocity[2];
    pvars[0x60] = 0;
    *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34);
    *(s16 *)(pvars + 0x198) = 0;
    pvars[0x5E] = 0;
    pvars[0x5F] = 0;
    *(s32 *)(pvars + 0x68) = 0;
    pvars[0x3E] = 3;
    pclass = *(u8 **)(moby + 0x24);
    scale = *(f32 *)(pclass + 0x24);
    flags = *(u16 *)(moby + 0x34) & 0xFFBE;
    *(u16 *)(moby + 0x34) = flags;
    *(f32 *)(moby + 0x2C) = scale;
    *(u16 *)(moby + 0x34) = flags | (*(u16 *)(pclass + 0x44) & 0x1000);
    *(s32 *)(moby + 0x98) = *(s32 *)(pclass + 0x10);
    moby_set_state(moby, 5, 3);
}
/* localdecomp:end func_L19_003C2BF0 */

/* localdecomp:start func_L19_003C2CC8 */
typedef struct { f32 x, y, z, w; } V_3C2CC8 __attribute__((aligned(16)));
typedef struct { u8 pad[0xD0]; u8 fD0; u8 padD1[0xB]; void *fDC; u8 padE0[0x20]; } LauncherSoundSlot;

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
extern u8 hero_position[];
extern u8 sound_slots_base[];

extern s32 level_chunk_is_current_at(void *);
extern f32 vec_distance_xy(void *, void *);
extern void draw_callback2_add(void (*)(u8 *), u8 *);
extern void launcher_aim_debug_draw(u8 *);
extern void *damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_colour_pulse_update(void *, void *);
extern void launcher_init(u8 *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 launcher_count_waiting(u8 *);
extern void launcher_next_aim(void *);
extern void sound_stop(s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *launcher_find_waiting(u8 *);
extern void enemy_launch(u8 *, u128_t *, f32 *);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void get_moby_color(void *, s32 *, s32 *, s32 *);
extern void int_approach(void *, s32, s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 explosion_spawn(u8 *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);

/* Update of the launcher that fires enemies: waits to be activated, turns to its next aim point,
   fires a waiting group member with smoke, and when its health is gone smokes, changes color and
   explodes. */
void launcher_update(u8 *obj) {
    u8 *pvars;
    u8 *hit;
    u8 *enemy;
    s32 z, y, x;
    V_3C2CC8 velocity;
    V_3C2CC8 va0;
    V_3C2CC8 vb0;
    V_3C2CC8 vc0;
    s32 i;
    s32 color;
    f32 angle;
    f32 size;
    f32 q;
    f32 q2;

    if (level_chunk_is_current_at(obj + 0x10) != 0) {
        if (obj[0x20] == 0 && vec_distance_xy(obj + 0x10, hero_position) < 9.0f) {
            moby_remove(obj);
            return;
        }
        pvars = *(u8 **)(obj + 0x68);
        if (launcher_show_aim_debug != 0)
            draw_callback2_add(launcher_aim_debug_draw, obj);
        hit = damage_queue_get(obj, 0x1170000, 0);
        if (hit != 0) {
            if (frame_counter_003C2CC8 >= *(s32 *)(pvars + 0xA4)) {
                moby_play_sound(2, 0, obj);
                *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) - *(f32 *)(hit + 0x2C);
                if (*(f32 *)(pvars + 0x30) <= 0.0f)
                    moby_set_state(obj, 5, -1);
                pvars[0x77] = 0xFF;
                moby_hit_flash_start_front(obj, pvars + 0x70);
                *(s32 *)(pvars + 0xA4) = frame_counter + launcher_hit_cooldown_frames;
            }
            obj[0xA8] = 0xFF;
        }
        if (obj[0x20] != 5)
            moby_colour_pulse_update(obj, pvars + 0x70);
        if (obj[0x20] == 0)
            launcher_init(obj);
        switch (obj[0x20]) {
        case 1:
            if ((frame_counter & 0x1F) == (((s32)obj >> 8) & 0x1F)) {
                if ((*(s32 *)(pvars + 0x88) == -1 || point_in_cuboid(hero_position, *(s32 *)(pvars + 0x88), 0)) &&
                    (*(s32 *)(pvars + 0x8C) == -1 || moby_group_count(*(s32 *)(pvars + 0x8C), -1, 0) == 0))
                    moby_set_state(obj, 2, -1);
            }
            break;
        case 2:
            if (moby_state_entered(obj) != 0) {
                if (*(s32 *)(pvars + 0x90) < 10)
                    *(s32 *)(pvars + 0x94) = (s32)((f32)*(s32 *)(pvars + 0x90) * 50.0f);
                else
                    *(s32 *)(pvars + 0x94) = (*(s32 *)(pvars + 0x90) * 5 + 2) / 6;
            }
            timer_tick((s32)(pvars + 0x94));
            if (*(s32 *)(pvars + 0x98) != 0 && *(s32 *)(pvars + 0x94) <= 0 &&
                (frame_counter & 0xF) == (((s32)obj >> 8) & 0xF) && launcher_count_waiting(obj) > 0)
                moby_set_state(obj, 3, -1);
            break;
        case 3:
            if (moby_state_entered(obj) != 0) {
                if (*(s32 *)(pvars + 0xA0) == -1 ||
                    ((LauncherSoundSlot *)(sound_slots_base + (*(s32 *)(pvars + 0xA0) << 7)))->fDC != obj ||
                    ((LauncherSoundSlot *)(sound_slots_base + (*(s32 *)(pvars + 0xA0) << 7)))->fD0 == 0)
                    *(s32 *)(pvars + 0xA0) = moby_play_sound(1, 4, obj);
                launcher_next_aim(obj);
            }
            angle_approach(pvars + 0xB0, *(f32 *)(pvars + 0xAC), pvars + 0xA8, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
            quat_from_axis_rotation(pvars + 0xD0, 2, *(f32 *)(pvars + 0xB0));
            angle_approach(pvars + 0xBC, *(f32 *)(pvars + 0xB8), pvars + 0xB4, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
            quat_from_axis_rotation(pvars + 0x110, 1, 1.5707964f - *(f32 *)(pvars + 0xBC));
            if (*(u16 *)(obj + 0x96) >= 0x3D && __builtin_fabsf(*(f32 *)(pvars + 0xB4)) < 0.00034906587f &&
                __builtin_fabsf(*(f32 *)(pvars + 0xA8)) < 0.00034906587f) {
                if (*(s32 *)(pvars + 0xA0) != -1 &&
                    ((LauncherSoundSlot *)(sound_slots_base + (*(s32 *)(pvars + 0xA0) << 7)))->fDC == obj &&
                    ((LauncherSoundSlot *)(sound_slots_base + (*(s32 *)(pvars + 0xA0) << 7)))->fD0 != 0)
                    sound_stop(*(s32 *)(pvars + 0xA0));
                *(s32 *)(pvars + 0xA0) = -1;
                moby_set_state(obj, 4, -1);
            }
            break;
        case 4:
            if (moby_state_entered(obj) != 0) {
                if (obj[0x43] != 1)
                    moby_anim_blend(obj, 1, 0, 0);
                *(s32 *)(pvars + 0x98) = *(s32 *)(pvars + 0x98) - 1;
            }
            if (anim_frame_reached(obj, 8.0f) != 0) {
                dir_from_angles(&velocity, launcher_fire_speed, angle_add(*(f32 *)(obj + 0xF8), *(f32 *)(pvars + 0xB0)), *(f32 *)(pvars + 0xBC));
                moby_point_position(obj, 2, (u8 *)&va0);
                enemy = launcher_find_waiting(obj);
                if (enemy != 0) {
                    enemy_launch(enemy, (u128_t *)&va0, (f32 *)&velocity);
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
            if ((obj[0x60] & 2) && obj[0x42] == obj[0x43]) {
                if (obj[0x42] != 0)
                    moby_anim_blend(obj, 0, 0, 0);
                moby_set_state(obj, 2, -1);
            }
            break;
        case 5:
            if (*(s32 *)(pvars + 0xA0) != -1 &&
                ((LauncherSoundSlot *)(sound_slots_base + (*(s32 *)(pvars + 0xA0) << 7)))->fDC == obj &&
                ((LauncherSoundSlot *)(sound_slots_base + (*(s32 *)(pvars + 0xA0) << 7)))->fD0 != 0)
                sound_stop(*(s32 *)(pvars + 0xA0));
            *(s32 *)(pvars + 0xA0) = -1;
            if (-0.2617994f < *(f32 *)(pvars + 0xBC)) {
                angle_approach(pvars + 0xBC, -1.5707964f, pvars + 0xB4, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
                quat_from_axis_rotation(pvars + 0x110, 1, 1.5707964f - *(f32 *)(pvars + 0xBC));
            }
            if (*(u16 *)(obj + 0x96) < 0x320) {
                V_3C2CC8 *pv = &velocity;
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
                vec_add_ba(&vb0, &vb0, obj + 0x10);
                particle_spawn_three_phase(&vb0, pv, &va0, 0x75000000, 0x60404040,
                                  (rand_int(5, 10) * 5 + 2) / 6, (rand_int(0x3C, 0x64) * 5 + 2) / 6,
                                  (rand_int(0x14, 0x28) * 5 + 2) / 6, -1);
            }
            get_moby_color(obj, &x, &y, &z);
            int_approach(&x, 0, 2);
            int_approach(&z, 0, 2);
            int_approach(&y, 0, 2);
            moby_set_colour(obj, x, y, z);
            if (*(f32 *)(pvars + 0x30) < -1.0f)
                moby_set_state(obj, 6, -1);
            break;
        case 6:
            qzero(&velocity);
            if (*(s32 *)(pvars + 0xA0) != -1 &&
                ((LauncherSoundSlot *)(sound_slots_base + (*(s32 *)(pvars + 0xA0) << 7)))->fDC == obj &&
                ((LauncherSoundSlot *)(sound_slots_base + (*(s32 *)(pvars + 0xA0) << 7)))->fD0 != 0)
                sound_stop(*(s32 *)(pvars + 0xA0));
            *(s32 *)(pvars + 0xA0) = -1;
            moby_play_sound(3, 0, obj);
            explosion_spawn(obj + 0x10, 1.0f, 0, 8, 8, 8, 8, 10, 2, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_00451FE0(obj, 0xFFFD, &velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                              -1.0f, -1.0f, 1.0f, 1.0f);
            moby_killed((s32)obj, 0, 3);
            moby_remove(obj);
            return;
        }
        if (*(u16 *)(obj + 0x96) < 0xFFFF)
            *(u16 *)(obj + 0x96) = *(u16 *)(obj + 0x96) + 1;
    }
}
/* localdecomp:end func_L19_003C2CC8 */

/* localdecomp:start func_L19_003C3788 */
extern void moby_set_state(void *, s32, s32);
extern void launcher_next_aim(void *);
extern void joint_layer_hook(void *, s32, void *);
extern void quat_from_axis_rotation(void *, s32, f32);

/* Initializes the launcher: default health of 10, picks the first aim point, hooks its two
   turning joints and sets state 1. */
void launcher_init(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    f32 yaw;
    f32 pitch;

    pvars[0x58] = 10;
    pvars[0x5A] = 4;
    *(f32 *)(pvars + 0x40) = 0.5f;
    pvars[0x3E] = 3;
    pvars[0x39] = 0;
    pvars[0x63] = 0;
    pvars[0x3F] = 0;
    pvars[0x64] = 0;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 10;
        *(f32 *)(pvars + 0x30) = 10.0f;
    }
    *(s32 *)(pvars + 0x9C) = 0;
    *(s32 *)(pvars + 0xA8) = 0;
    *(s32 *)(pvars + 0xB4) = 0;
    *(s32 *)(pvars + 0xAC) = 0;
    *(s32 *)(pvars + 0xA0) = -1;
    launcher_next_aim(obj);
    joint_layer_hook(obj, 0, pvars + 0xC0);
    joint_layer_hook(obj, 1, pvars + 0x100);
    yaw = *(f32 *)(pvars + 0xAC);
    pitch = *(f32 *)(pvars + 0xB8);
    *(f32 *)(pvars + 0xB0) = yaw;
    *(f32 *)(pvars + 0xBC) = pitch;
    quat_from_axis_rotation(pvars + 0xD0, 2, yaw);
    quat_from_axis_rotation(pvars + 0x110, 1, 1.5707964f - *(f32 *)(pvars + 0xBC));
    moby_set_state(obj, 1, -1);
}
/* localdecomp:end func_L19_003C3788 */

/* localdecomp:start func_L19_003C3898 */
typedef struct { f32 x, y, z, w; } V_3C3898 __attribute__((aligned(16)));
typedef struct { u8 pad[0x12]; s16 point_count; u8 pad2[0xC]; s32 *x20; u8 pad3[0xC]; } LauncherAimPath;
typedef struct { u8 pad[0x20]; LauncherAimPath e[1]; } LauncherAimPathTable;
typedef struct { u8 pad[0x30]; V_3C3898 v; u8 pad2[0x40]; } LauncherAimCuboid;
typedef struct { u8 pad[0x84]; s32 x84; u8 pad2[0x14]; s32 x9C; u8 pad3[0xC]; f32 xAC; u8 pad4[8]; f32 xB8; } LauncherPvars;
extern LauncherAimPathTable *area_table;
extern LauncherAimCuboid *cuboids;
extern f32 fast_atan2(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 rand_range(f32, f32);

/* Takes the next point of the launcher's path as its aim: sets the yaw toward it relative to the
   moby and a random pitch between 30 and 60 degrees. */
void launcher_next_aim(void *launcher) {
    u8 *obj = launcher;
    LauncherPvars *pvars = *(LauncherPvars **)(obj + 0x68);
    LauncherAimPath *path = &area_table->e[pvars->x84];
    V_3C3898 point;
    f32 yaw;

    if (path->point_count == 1) {
        pvars->x9C = 0;
        point = cuboids[path->x20[0]].v;
    } else {
        LauncherAimCuboid *points = cuboids;
        s32 next = (pvars->x9C + 1) % path->point_count;

        pvars->x9C = next;
        point = points[path->x20[next]].v;
    }
    yaw = fast_atan2(point.x - *(f32 *)(obj + 0x10), point.y - *(f32 *)(obj + 0x14));
    pvars->xAC = angle_wrap_front(yaw - *(f32 *)(obj + 0xF8));
    pvars->xB8 = rand_range(0.5235988f, 1.0471976f);
}
/* localdecomp:end func_L19_003C3898 */

/* localdecomp:start func_L19_003C3998 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L19_001DF71C, 16");
extern s32 moby_group_total;
extern s32 enemy_awaits_launch(void *a);

/* Counts the enemies in the launcher's group (pvar +0x80) that are still waiting to be launched. */
s32 launcher_count_waiting(u8 *launcher) {
    u8 *pvars = *(u8 **)(launcher + 0x68);
    s32 count;
    u16 *member;
    u8 *enemy;
    if (*(s32 *)(pvars + 0x80) < 0)
        return 0;
    count = 0;
    member = moby_groups[*(s32 *)(pvars + 0x80)];
    while ((*(s32 *)(pvars + 0x80) & 0xFF) != 0xFF && moby_group_total >= *(s32 *)(pvars + 0x80) && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[*(s32 *)(pvars + 0x80)])) {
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
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L19_001DF71C, 16");
extern s32 moby_group_total;
extern s32 enemy_awaits_launch(void *e);

/* Returns the first enemy in the launcher's group that is still waiting to be launched, or 0. */
u8 *launcher_find_waiting(u8 *launcher) {
    u16 *member;
    u8 *enemy;
    u8 *pvars = *(u8 **)(launcher + 0x68);
    if (*(s32 *)(pvars + 0x80) < 0)
        return 0;
    member = moby_groups[*(s32 *)(pvars + 0x80)];
    while ((*(s32 *)(pvars + 0x80) & 0xFF) != 0xFF && *(s32 *)(pvars + 0x80) <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[*(s32 *)(pvars + 0x80)])) {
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
extern void moby_point_position(u8 *a0, s32 a1, u8 *a2);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void fx_beam(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);

/* Debug-style draw callback for the launcher: colored beams for the wanted and current yaw and
   pitch, and one to the aim point. */
void launcher_aim_debug_draw(u8 *moby) {
    V_3C3898 origin;
    V_3C3898 end;
    u8 *pvars = *(u8 **)(moby + 0x68);
    LauncherAimPath *path;

    moby_point_position(moby, 0, (u8 *)&origin);
    end.x = fast_cos(angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xAC))) * 10.0f;
    end.y = fast_sin(angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xAC))) * 10.0f;
    end.z = 0.0f;
    vec_add_ba(&end, &end, &origin);
    fx_beam(&origin, &end, 0x16, 1, 0.025f, 1.0f, 0.0f, 0x60000080, 0x60000080, 0x60000080, 0x60000080);
    end.x = fast_cos(angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xB0))) * 5.0f;
    end.y = fast_sin(angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xB0))) * 5.0f;
    end.z = 0.0f;
    vec_add_ba(&end, &end, &origin);
    fx_beam(&origin, &end, 0x16, 1, 0.1f, 1.0f, 0.0f, 0x40000040, 0x40000040, 0x40000040, 0x40000040);
    dir_from_angles(&end, 10.0f, angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xAC)), *(f32 *)(pvars + 0xB8));
    vec_add_ab(&end, &end, &origin);
    fx_beam(&origin, &end, 0x16, 1, 0.025f, 1.0f, 0.0f, 0x60008000, 0x60008000, 0x60008000, 0x60008000);
    dir_from_angles(&end, 5.0f, angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xAC)), *(f32 *)(pvars + 0xBC));
    vec_add_ab(&end, &end, &origin);
    fx_beam(&origin, &end, 0x16, 1, 0.1f, 1.0f, 0.0f, 0x40004000, 0x40004000, 0x40004000, 0x40004000);
    path = (LauncherAimPath *)((u8 *)area_table->e + *(s32 *)(pvars + 0x84) * 0x30);
    end = cuboids[path->x20[*(s32 *)(pvars + 0x9C)]].v;
    fx_beam(&origin, &end, 0x16, 1, 0.05f, 1.0f, 0.0f, 0x60808080, 0x60808080, 0x60808080, 0x60808080);
}
/* localdecomp:end func_L19_003C3B60 */
