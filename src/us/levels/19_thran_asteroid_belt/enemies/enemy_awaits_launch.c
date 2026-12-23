#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { char p[0x444]; int f444; char q[0x470-0x448]; u128_t v; } B;
typedef struct { char p[0x10]; u128_t v; char q[0x68-0x20]; B *b; } A;

/* localdecomp:start func_L19_003BEBB0 */
typedef struct { f32 x, y, z, w; } V_3C0960 __attribute__((aligned(16)));

/* The movement helpers also use the velocity, rotation and ground snap fields. */
typedef struct {
    u8 pad0[0x30];
    f32 probeRange;
    f32 probeOffset;
    u8 pad38[0x48];
    V_3C0960 velocity;
    V_3C0960 rotation;
    u8 padA0[0x10];
    f32 groundSnap;
} MoveState_3C0960;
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
extern f32 func_00388800(void *, void *);
extern void func_003BD360(void *);
extern void launched_enemy_hits_and_target(void *);
extern void moby_set_state(void *, s32, s32);
extern void launched_enemy_wake_group(u8 *);
extern s32 moby_substate_entered(void *);
extern u8 *func_0037E0B8(void *);
extern s32 moby_state_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 moby_anim_frame_number(u8 *);
extern s32 walker_move_by(void *, void *);
extern f32 func_0037E2A8(void);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_0037E250(f32, f32);
extern u8 *particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 func_00389380(f32, f32);
extern void launched_enemy_fly(char *);
extern void func_003BF6A8(void *, f32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 func_0037E1D8(s32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern f32 func_00388A28(f32, f32);
/* The PAL actor passes heading in f12 and mode in a2 through separate argument banks. */
extern void launched_enemy_move_us(void *, void *, f32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern f32 func_00389410(f32);
extern void launched_enemy_melee_hit(u8 *);
extern void launched_enemy_stand(char *);
extern s32 enemy_knockback_update(void *, MoveState_3C0960 *);
extern void launched_enemy_die(void *);
extern void launched_enemy_end_frame(void *);
extern void launched_enemy_remove(A *);

typedef struct {
    u8 pad0[0x30];
    f32 f30;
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
    MoveState_3C0960 movement;
    V_3C0960 f220;
    u8 *f230;
    s16 f234;
    u8 pad236[0x1DE];
    s16 f414;
    s16 f416;
    u8 pad418[0x4];
    s32 f41C;
    u8 pad420[0x10];
    s32 f430;
    s32 f434;
    s32 f438;
    f32 f43C;
    u8 pad440[0x8];
    f32 f448;
    u8 pad44C[0xC];
    s32 f458;
    s32 f45C;
    V_3C0960 f460;
    V_3C0960 f470;
} LaunchedEnemyPvars;
void launched_enemy_update_us(u8 *obj) {
    LaunchedEnemyPvars *p;
    V_3C0960 v10;
    V_3C0960 v20;
    V_3C0960 v30;
    V_3C0960 v40;

    if (level_chunk_is_current_at(obj + 0x10) == 0)
        return;
    p = *(LaunchedEnemyPvars **)(obj + 0x68);
    if (obj[0x20] == 0 && func_00388800(obj + 0x10, hero_position_us) < 9.0f) {
        func_003BD360(obj);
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
            if (p->f234 == 1) {
                moby_set_state(obj, 9, 6);
                launched_enemy_wake_group(obj);
            }
            break;
        case 5:
            if (moby_substate_entered(obj) != 0)
                p->f416 = 600;
            if (p->f234 == 1) {
                moby_set_state(obj, 9, 6);
                launched_enemy_wake_group(obj);
            }
            if (p->f416 <= 0)
                moby_set_state(obj, 6, 4);
            break;
        case 6:
            if (p->f234 == 0)
                moby_set_state(obj, 8, 5);
            if (p->f230 != 0) {
                u8 *q = func_0037E0B8(p->f230);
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
            p->f3E = 3;
            if (obj[0x43] != 2)
                func_003BE4F0(obj, 2, 0, 0);
        }
        if (p->f234 == 1) {
            launched_enemy_wake_group(obj);
            moby_set_state(obj, 3, -1);
        }
        launched_enemy_stand((char *)obj);
        break;
    case 3:
        if (moby_state_entered(obj) != 0)
            p->f414 = func_0037E208(0x1E, 0x5A);
        if (p->f414 <= 0)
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
                func_003BE4F0(obj, 3, 0, 0);
        }
        if (obj[0x43] == 3 && obj[0x42] == obj[0x43]) {
            d = moby_anim_frame_number(obj);
            qzero(&v10);
            t = 1.0f - (d - 0.0f) / 10.0f;
            v10.z = launched_enemy_launch_lift_us * t * t;
            walker_move_by(obj, &v10);
            for (i = 0; i < launched_enemy_launch_particle_count_us; i++) {
                a = func_0037E2A8();
                v20.x = func_00388960(a) * p->f70;
                v20.y = func_00388978(a) * p->f70;
                v20.z = 0.0f;
                vec_add_ba(&v20, &v20, obj + 0x10);
                v20.z = v20.z + p->f70;
                r = func_0037E250(0.5f, 2.0f) * 0.0166666675f;
                v30.x = func_00388960(a) * r;
                v30.y = func_00388978(a) * r;
                v30.z = 0.0f;
                h = func_0037E250(0.01f, 0.25f);
                qzero(&v40);
                v30.z = v10.z * h;
                v30.w = 0.05f;
                v40.z = -0.0166666675f;
                v40.w = 0.05f;
                n = func_0037E208(4, 0xC);
                k = func_0037E208(0x14, 0x46);
                particle_spawn_three_phase(&v20, &v30, &v40, -1, -1, n, k, func_0037E208(0x1E, 0x2D), 0x10060);
            }
            if (10.0f <= d) {
                p->f448 = 0.0f;
                p->f3E = 1;
                if (obj[0x43] != 4)
                    func_003BE4F0(obj, 4, 0, 0);
            }
        } else if (obj[0x43] == 4 && obj[0x42] == obj[0x43]) {
            qzero(&v10);
            p->f448 = p->f448 - 0.001388888923f;
            v10.z = p->f448;
            walker_move_by(obj, &v10);
            if (*(f32 *)(obj + 0x18) <= p->f470.z + 0.05f) {
                *(f32 *)(obj + 0x18) = p->f470.z;
                if (obj[0x43] != 5)
                    func_003BE4F0(obj, 5, 0, 0);
            }
        }
        if (obj[0x43] == 5 && anim_frame_reached_us(obj, 28.0f) != 0) {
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
                func_003BE4F0(obj, 6, 0, 0);
            p->fFC = 0;
        }
        v10 = *(V_3C0960 *)(obj + 0x10);
        *(f32 *)(obj + 0xF4) = func_00389380(*(f32 *)(obj + 0xF4), 0.209439531f);
        launched_enemy_fly((char *)obj);
        for (i = 0; i < 2; i++) {
            qzero(&v20);
            func_003BF6A8(&v20, 0.008333333768f);
            qzero(&v30);
            v20.w = 0.5f;
            func_003BF6A8(&v30, 0.001666666823f);
            qzero(&v40);
            v30.w = 0.75f;
            func_003BF6A8(&v40, 0.25f);
            vec_add_ab(&v40, &v40, obj + 0x10);
            col = func_003894A0(0x60202020, 0x60707070, func_0037E250(0.0f, 1.0f));
            n = func_0037E1D8(0xF) + 0x1E;
            particle_spawn_three_phase(&v40, &v20, &v30, col, 0x30707070, 10, n, func_0037E1D8(0xF) + 5, -1);
        }
        if (p->f448 < 0.0f && p->fFC != 0) {
            *(f32 *)(obj + 0x18) = func_003BE7F0(obj + 0x10, 0, 0, 0.5f);
            *(f32 *)(obj + 0xF4) = 0.0f;
            p->f3E = 1;
            moby_set_state(obj, 6, 4);
        }
        break;
    }
    case 6:
        if (moby_state_entered(obj) != 0 || (obj[0x43] == 1 && (obj[0x60] & 2) && obj[0x42] == obj[0x43])) {
            if (obj[0x43] != 0)
                func_003BE4F0(obj, 0, func_0037E1D8((*(u8 **)(*(u8 **)(obj + 0x24) + 0x48))[0x10]), 10);
            p->f414 = func_0037E208(0xB4, 0x168);
        }
        if (p->f414 == 0) {
            p->f414 = -1;
            if (obj[0x43] != 1)
                func_003BE4F0(obj, 1, 0, 10);
        }
        if (p->f434 != 0)
            moby_set_state(obj, 7, 4);
        launched_enemy_stand((char *)obj);
        break;
    case 7: {
        f32 a;
        u8 *path;
        s32 n;
        if (moby_state_entered(obj) != 0) {
            if (obj[0x43] != 9)
                func_003BE4F0(obj, 9, func_0037E1D8((*(u8 **)(*(u8 **)(obj + 0x24) + 0x6C))[0x10]), 10);
            p->f414 = func_0037E208(0x168, 0x1E0);
            p->f460 = *(V_3C0960 *)(obj + 0x10);
        }
        if (p->f414 == 0) {
            p->f414 = -1;
            if (obj[0x43] != 1)
                func_003BE4F0(obj, 1, 0, 10);
        }
        if (obj[0x43] == 1) {
            if ((obj[0x60] & 2) && obj[0x42] == obj[0x43]) {
                if (obj[0x42] != 9)
                    func_003BE4F0(obj, 9, func_0037E1D8((*(u8 **)(*(u8 **)(obj + 0x24) + 0x6C))[0x10]), 10);
                p->f414 = func_0037E208(0x168, 0x1E0);
            }
            launched_enemy_stand((char *)obj);
            break;
        }
        launched_enemy_move_us(obj, &p->f460,
                          func_00388A28(p->f460.x - *(f32 *)(obj + 0x10), p->f460.y - *(f32 *)(obj + 0x14)), 1);
        if (dist2_xy(obj + 0x10, &p->f460) < launched_enemy_arrive_distance_us * launched_enemy_arrive_distance_us) {
            if (p->f430 >= 0) {
                path = map_path_table_thran_us[p->f430];
                n = p->f438;
                p->f460 = *(V_3C0960 *)(path + n * 16 + 0x10);
                p->f438 = n + 1;
                if (n + 1 >= *(s32 *)path)
                    p->f438 = 0;
            } else {
                a = func_0037E2A8();
                p->f460.x = func_00388960(a) * p->f43C;
                p->f460.y = func_00388978(a) * p->f43C;
                p->f460.z = 0.0f;
                vec_add_ab(&p->f460, &p->f460, &p->f470);
            }
        }
        break;
    }
    case 8:
        if (moby_state_entered(obj) != 0 || p->f414 <= 0) {
            if (obj[0x43] != 1)
                func_003BE4F0(obj, 1, 0, 6);
        }
        if (obj[0x43] == 1 && (obj[0x60] & 2) && obj[0x42] == obj[0x43]) {
            if (obj[0x42] != 0)
                func_003BE4F0(obj, 0, func_0037E1D8((*(u8 **)(*(u8 **)(obj + 0x24) + 0x48))[0x10]), 6);
            p->f414 = func_0037E208(0x3C, 0xB4);
        }
        launched_enemy_stand((char *)obj);
        break;
    case 9: {
        f32 a;
        u8 *q;
        if (moby_state_entered(obj) != 0) {
            if (obj[0x43] != 10)
                func_003BE4F0(obj, 10, func_0037E1D8((*(u8 **)(*(u8 **)(obj + 0x24) + 0x70))[0x10]), 6);
        }
        a = func_00388A28(*(f32 *)(obj + 0x10) - p->f220.x, *(f32 *)(obj + 0x14) - p->f220.y);
        p->f460.x = func_00388960(a) * launched_enemy_standoff_distance_us;
        p->f460.y = func_00388978(a) * launched_enemy_standoff_distance_us;
        p->f460.z = 0.0f;
        vec_add_ab(&p->f460, &p->f460, &p->f220);
        launched_enemy_move_us(obj, &p->f460, 0.0f, 2);
        q = p->fF4;
        if (q != 0 && *(s16 *)(q + 0xAA) == 0x1C13) {
            switch (func_0037E1D8(3)) {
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
        if (dist2_xy(obj + 0x10, &p->f460) < launched_enemy_arrive_distance_us * launched_enemy_arrive_distance_us)
            moby_set_state(obj, 10, -1);
        break;
    }
    case 10:
        if (moby_state_entered(obj) != 0) {
            p->f41C = 4;
            p->f458 = launched_enemy_attack_delay_frames_us;
            p->f45C = 0;
            if (obj[0x43] != 0)
                func_003BE4F0(obj, 0, func_0037E1D8((*(u8 **)(*(u8 **)(obj + 0x24) + 0x48))[0x10]), p->f458 >> 1);
        }
        if (p->f458 <= 0 && p->f41C == 4) {
            p->f41C = 1;
            if (obj[0x43] != 0xC)
                func_003BE4F0(obj, 0xC, 0, 6);
        }
        if (p->f45C == 0 && obj[0x43] == 0xC && (obj[0x60] & 2) && obj[0x42] == obj[0x43]) {
            p->f41C = 2;
            if (obj[0x43] != 0xD)
                func_003BE4F0(obj, 0xD, 0, 0);
        }
        if ((obj[0x43] == 0xD && anim_frame_reached_us(obj, 40.0f) != 0) ||
            (p->f45C != 0 && obj[0x43] == 0xC && (obj[0x60] & 2) && obj[0x42] == obj[0x43])) {
            if (dist2_xy(obj + 0x10, &p->f220) < launched_enemy_strike_range_squared_us) {
                p->f41C = 3;
                if (obj[0x43] != 0xE)
                    func_003BE4F0(obj, 0xE, 0, 8);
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
                func_003BE4F0(obj, 0xE, 0, 6);
            p->f460 = *(V_3C0960 *)(obj + 0x10);
            obj[0xBC] = 0;
        }
        if (anim_frame_reached_us(obj, 6.0f) != 0) {
            p->f448 = launched_enemy_hop_back_lift_us;
            p->f110 = func_00388960(*(f32 *)(obj + 0xF8)) * -launched_enemy_hop_back_speed_us;
            p->f114 = func_00388978(*(f32 *)(obj + 0xF8)) * -launched_enemy_hop_back_speed_us;
            p->f118 = 0.0f;
            obj[0xBC] = 3;
        }
        if (anim_frame_reached_us(obj, 20.0f) != 0) {
            *(f32 *)(obj + 0x18) = func_003BE7F0(obj + 0x10, 0, 0, 0.5f);
            p->f448 = 0.0f;
            p->f460 = *(V_3C0960 *)(obj + 0x10);
            obj[0xBC] = 0;
        }
        if (anim_frame_reached_us(obj, 28.0f) != 0) {
            a = func_00388A28(*(f32 *)(obj + 0x10) - p->f220.x, *(f32 *)(obj + 0x14) - p->f220.y);
            r = *(f32 *)(p->f230 + 0xF8);
            if (launched_enemy_strike_range_squared_us < dist2_xy(obj + 0x10, hero_position_us))
                moby_set_state(obj, 9, -1);
            else if (func_00389410(r - a) < 0.0f)
                moby_set_state(obj, 0xC, -1);
            else
                moby_set_state(obj, 0xD, -1);
        }
        launched_enemy_move_us(obj, &p->f460, *(f32 *)(obj + 0xF8), obj[0xBC]);
        break;
    }
    case 12:
    case 13: {
        f32 a;
        V_3C0960 *pv;
        if (moby_state_entered(obj) != 0) {
            a = func_00389410(*(f32 *)(obj + 0xF8) + (obj[0x20] == 0xD ? -1.5707964f : 1.5707964f));
            pv = &v10;
            v10 = *(V_3C0960 *)(obj + 0x10);
            v10.z = v10.z + 0.1f;
            v20.x = func_00388960(a) * launched_enemy_side_hop_probe_distance_us;
            v20.y = func_00388978(a) * launched_enemy_side_hop_probe_distance_us;
            v20.z = v10.z;
            if (func_003CE740(pv, &v20, 0, obj, 0) != 0) {
                moby_set_state(obj, 9, -1);
            } else {
                if (obj[0x43] != (obj[0x20] == 0xD ? 7 : 8))
                    func_003BE4F0(obj, obj[0x20] == 0xD ? 7 : 8, 0, 6);
                p->f460 = *(V_3C0960 *)(obj + 0x10);
                obj[0xBC] = 0;
            }
        }
        if (anim_frame_reached_us(obj, 6.0f) != 0) {
            p->f448 = launched_enemy_side_hop_lift_us;
            a = func_00389410(*(f32 *)(obj + 0xF8) + (obj[0x20] == 0xD ? -1.5707964f : 1.5707964f));
            p->f110 = func_00388960(a) * launched_enemy_side_hop_speed_us;
            p->f114 = func_00388978(a) * launched_enemy_side_hop_speed_us;
            p->f118 = 0.0f;
            obj[0xBC] = 3;
        }
        if (anim_frame_reached_us(obj, 23.0f) != 0) {
            *(f32 *)(obj + 0x18) = func_003BE7F0(obj + 0x10, 0, 0, 0.5f);
            p->f448 = 0.0f;
            p->f460 = *(V_3C0960 *)(obj + 0x10);
            obj[0xBC] = 0;
        }
        if (anim_frame_reached_us(obj, 42.0f) != 0)
            moby_set_state(obj, 9, -1);
        launched_enemy_move_us(obj, &p->f460, *(f32 *)(obj + 0xF8), obj[0xBC]);
        break;
    }
    case 14:
        if (moby_state_entered(obj) != 0 && obj[0x43] != 0xB)
            func_003BE4F0(obj, 0xB, 0, 6);
        if (anim_frame_reached_us(obj, 36.0f) != 0)
            moby_set_state(obj, 9, -1);
        launched_enemy_move_us(obj, obj + 0x10,
                          func_00388A28(p->f220.x - *(f32 *)(obj + 0x10), p->f220.y - *(f32 *)(obj + 0x14)), 0);
        break;
    case 15:
        if (moby_state_entered(obj) != 0) {
            if (D_001A73E8[0] == obj) {
                if (obj[0x43] != 0xF)
                    func_003BE4F0(obj, 0xF, 0, 6);
            } else {
                p->f414 = func_0037E208(0xF, 0x3C);
                if (obj[0x43] != 0)
                    func_003BE4F0(obj, 0, func_0037E1D8((*(u8 **)(*(u8 **)(obj + 0x24) + 0x48))[0x10]), 6);
            }
            *(f32 *)(obj + 0x48) = 1.0f;
        }
        if (p->f414 <= 0 && obj[0x43] == 0)
            func_003BE4F0(obj, 0xF, 0, 6);
        if (anim_frame_reached_us(obj, 70.0f) != 0)
            moby_set_state(obj, 6, 4);
        launched_enemy_move_us(obj, obj + 0x10,
                          func_00388A28(p->f220.x - *(f32 *)(obj + 0x10), p->f220.y - *(f32 *)(obj + 0x14)), 0);
        break;
    case 16: {
        s32 n;
        if (p->f30 <= 0.0f) {
            p->movement.probeRange = p->f70 * 3.0f;
            p->movement.probeOffset = p->f74 * 3.0f;
        }
        n = enemy_knockback_update(obj, &p->movement);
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
    if (p->f30 <= 0.0f && obj[0x20] != 0x10 && obj[0x20] != 1 && obj[0x20] != 0x11) {
        launched_enemy_die(obj);
        launched_enemy_remove((A *)obj);
    }
}
/* localdecomp:end func_L19_003BEBB0 */
