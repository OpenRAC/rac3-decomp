#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003C3D08 (src/levels/shared/L01_003BE598.c). */
#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[88];
    s32 a[6];
    s32 b[4];
    s32 c[4];
    u8 pad1[224];
    u8 d[16];
} TransportParticleVars;
typedef struct { u8 pad[0x25C4]; s32 w25C4; u8 pad25C8[0x283C - 0x25C8]; f32 f283C; } HeroStateView;
typedef struct { u8 pad[0x98]; s32 w98; } TransportBarrierMoby;
typedef struct { u8 pad[0x54]; TransportBarrierMoby *p54; u8 pad58[0x100 - 0x58]; u8 b100; } TransportWalkVars;
typedef struct { u8 pad[0x20]; u8 b20; } TransportWalkMoby;
typedef struct {
    u8 pad0[258];
    u8 active;
    u8 pad103[264 - 259];
    s32 group;
} TransportSquadOwnerVars;
#include "vu0.h"
extern s32 func_00388398(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 func_00389380(f32, f32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern u8 sound_slots_base_us[];
extern void func_0039FB08(s32);
extern s32 func_00388398(void *);
extern f32 func_00389380(f32, f32);
extern s32 sound_slot_active_for_moby(s32, s32);
#include "vu0.h"
extern u8 hero_us[];
#include "vu0.h"
extern u8 hero_us[];
extern f32 vec_distance_squared(void *, void *);
#include "vu0.h"
#include "vu0.h"
extern void func_0039FE80(s32, s32, u8 *);


/* localdecomp:start func_L01_003C24A0 */
extern void transport_init();
extern void transport_boarding_check(u8 *, u8 *);
extern void transport_hero_walk_end(TransportWalkMoby *, TransportWalkVars *);
extern s32 transport_called_stop(s32, u8 *);
extern void transport_set_stop(u8 *, s32, s32);
extern void transport_teleport_to_cuboid(void *, void *, int);
extern void transport_show(u8 *, u8 *);
extern void transport_ramp_snap_open(void *, s32);
extern s32 func_0037E0F0(u8 *, s32, s32);
extern s32 ship_flight_step(u8 *, u8 *);
extern void func_00388BD0(u8 *, u8 *);
extern void func_L01_003C55F8_003C24A0(u8 *, u8 *);
extern s32 transport_hero_aboard(TransportWalkMoby *);
extern void transport_barrier_off(void *, u8 *);
extern void transport_barrier_on(s32, u8 *);
extern void transport_ramp_close(u8 *, u8 *);
extern void ship_flight_start(u8 *, u8 *, s32, s32, s32);
extern void transport_hide(void *, TransportParticleVars *);
extern void transport_camera_update(u8 *, u8 *);
extern void transport_ride_end(s32, s32);
extern f32 ship_path_distance_left(u8 *, u8 *, f32);
void transport_seat_hero(s32, s32, s32);
extern void class_sounds_stop(s32, s32);
extern s32 transport_scenery_shown(void *, u8 *);
extern s32 sound_slot_active_for_moby(s32, s32);
extern void func_0039FE80(s32, s32, u8 *);
extern void func_0039FB08(s32);
extern void transport_store_base_pose(u8 *, u128_t *, u128_t *);
extern s32 game_mode_in_cutscene(void);
extern void transport_bob(u8 *, u8 *, f32 *, f32 *, f32 *);
extern f32 func_00389380(f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 func_00389468(f32, f32);
extern void transport_update_parts(u8 *, u8 *);
extern s32 ship_ramp_open(u8 *, u8 *);
extern s32 ship_ramp_close(u8 *, u8 *);
extern void transport_squad_show(void *, TransportSquadOwnerVars *);
extern void transport_squad_hide(void *, TransportSquadOwnerVars *);
extern s32 transport_in_alt_chunk(u8 *);
extern void draw_callback_add(void *, void *);
extern void ship_effects_draw(u8 *);
extern s32 func_00388398(void *);
extern s32 moby_state_entered(u8 *);
extern void moby_set_state(u8 *, s32, s32);

extern u8 hero_position_us[];
extern u8 hero_us[];
extern u8 sound_slots_base_us[];
extern u8 progress_flags_us[][16];
extern s16 D_001A4DC0[];
extern u8 *hero_pad_us;
extern s32 level_current_us;
extern s32 level_chunk_current_us[];
extern f32 screen_fade_level_us;
extern s32 D_L01_001DED18_003C24A0;
extern f32 D_L01_001DED1C_003C24A0;
extern f32 D_L01_001DED20_003C24A0;
extern f32 transport_arrive_fade_distance_us;
extern f32 transport_arrive_black_distance_us;
extern s32 transport_skip_fade_frames_us;
__asm__(".extern D_L01_001DED18_003C24A0, 4");
__asm__(".extern D_L01_001DED1C_003C24A0, 4");
__asm__(".extern D_L01_001DED20_003C24A0, 4");
__asm__(".extern D_L01_001DED24, 4");
__asm__(".extern D_L01_001DED28, 4");
__asm__(".extern D_L01_001DED38, 4");

typedef struct {
    u128_t q0;
    u128_t q10;
    u8 pad20[0x4C - 0x20];
    s32 w4C;
    u8 pad50[0xA0 - 0x50];
    s32 wA0;
    s32 wA4;
    s32 wA8;
    s32 wAC;
    s32 wB0;
    u8 padB4[0xC8 - 0xB4];
    s32 wC8;
    u8 padCC[0xD8 - 0xCC];
    s32 wD8;
    u8 padDC[4];
    s32 wE0;
    u8 padE4[0xF0 - 0xE4];
    s32 wF0;
    f32 fF4;
    f32 fF8;
    f32 fFC;
    u8 b100;
    u8 b101;
    u8 pad102[2];
    s32 w104;
    s32 w108;
    s32 w10C;
    u128_t q110;
    f32 f120;
    f32 f124;
    f32 f128;
    u8 pad12C[0x674 - 0x12C];
    f32 f674;
    u8 pad678[0x6A8 - 0x678];
    f32 f6A8;
    u8 pad6AC[0x6BC - 0x6AC];
    s32 w6BC;
    s32 a6C0[4];
    s32 a6D0[4];
    s32 a6E0[4];
    u8 pad6F0[0x10];
    s32 a700[4];
    s32 a710[4];
    u8 pad720[0x750 - 0x720];
    s32 a750[4];
} TransportFlightVars;

typedef struct { u8 pad[0x96]; u16 h96; } TransportTimerMoby;

static __inline__ s32 stop_003C3D08(s32 id, s32 owner)
{
    if (id != -1) {
        u8 *e = sound_slots_base_us + id * 128;
        if (*(s32 *)(e + 0xDC) == owner && e[0xD0] != 0) {
            func_0039FB08(id);
        }
    }
    return -1;
}

void transport_flight_update_us(u8 *m)
{
    u8 *obj = *(u8 **)(m + 0x68);
    TransportFlightVars *v = (TransportFlightVars *)obj;
    vu0_v4 oldpos;
    vu0_v4 oldvel;
    s32 i;
    s32 r;
    s32 owner;
    s32 cur;
    s32 t;
    s32 moved;
    f32 f;
    f32 a, b, c;

    if (m[0x20] == 0) {
        transport_init(m, obj);
    }
    oldpos = *(vu0_v4 *)(m + 0x10);
    oldvel = *(vu0_v4 *)(m + 0xF0);
    *(u128_t *)(m + 0x10) = v->q0;
    *(u128_t *)(m + 0xF0) = v->q10;
    transport_boarding_check(m, obj);
    transport_hero_walk_end((TransportWalkMoby *)m, (TransportWalkVars *)obj);
    switch (m[0x20]) {
    case 1:
        i = transport_called_stop((s32)m, obj);
        if (i >= 0) {
            if (i != v->w6BC) {
                transport_set_stop(m, i, 0);
            }
            transport_teleport_to_cuboid(m, obj, v->a6D0[i]);
            transport_show(m, obj);
            transport_ramp_snap_open(m, (s32)obj);
            moby_set_state(m, 4, -1);
        } else {
            s32 t = v->a710[v->w6BC];
            if (t != -1 && func_0037E0F0(hero_position_us, t, 0)) {
                moby_set_state(m, 3, -1);
            }
        }
        break;
    case 2:
        i = transport_called_stop((s32)m, obj);
        if (i >= 0) {
            if (i != v->w6BC) {
                transport_set_stop(m, i, 0);
            }
            transport_teleport_to_cuboid(m, obj, v->a6D0[i]);
            transport_show(m, obj);
            transport_ramp_snap_open(m, (s32)obj);
            moby_set_state(m, 4, -1);
        }
        break;
    case 3:
        if (moby_state_entered(m)) {
            transport_show(m, obj);
        }
        r = ship_flight_step(m, obj);
        func_00388BD0(m + 0xC0, m + 0xF0);
        if (r == 2) {
            v->wC8 = 0;
            func_L01_003C55F8_003C24A0(m, obj);
            moby_set_state(m, 4, -1);
        }
        break;
    case 4:
        i = transport_called_stop((s32)m, obj);
        if (i >= 0 && i != v->w6BC) {
            transport_set_stop(m, i, 0);
            transport_teleport_to_cuboid(m, obj, v->a6D0[i]);
            transport_show(m, obj);
            transport_ramp_snap_open(m, (s32)obj);
            moby_set_state(m, 4, -1);
        }
        break;
    case 5:
        if (transport_hero_aboard((TransportWalkMoby *)m)) {
            transport_barrier_off(m, obj);
            func_L01_003C55F8_003C24A0(m, obj);
        } else {
            transport_barrier_on((s32)m, obj);
            transport_ramp_close(m, obj);
        }
        if (v->wB0 == 0) {
            moby_set_state(m, 6, -1);
        }
        break;
    case 6:
        if (moby_state_entered(m)) {
            transport_ramp_close(m, obj);
            ship_flight_start(m, obj, v->a700[v->w6BC], -1, 0);
        }
        r = ship_flight_step(m, obj);
        func_00388BD0(m + 0xC0, m + 0xF0);
        if (r != 0) {
            moby_set_state(m, 7, -1);
        }
        break;
    case 7:
        if (moby_state_entered(m)) {
            transport_hide(m, (TransportParticleVars *)obj);
        }
        break;
    case 8:
        if (moby_state_entered(m)) {
            v->wF0 = 0;
        }
        D_001A4DC0[0] = 2;
        transport_camera_update(m, obj);
        if (v->wF0 != 0) {
            if (func_00388398(&v->wF0)) {
                screen_fade_level_us = 2.0f;
                transport_ride_end((s32)m, (s32)obj);
                moby_set_state(m, 10, -1);
            } else {
                screen_fade_level_us = (1.0f - (f32)v->wF0 / (f32)transport_skip_fade_frames_us) * 1.1f;
            }
        } else if (*(s32 *)(hero_pad_us + 0x1C4) & 0x40) {
            v->wF0 = transport_skip_fade_frames_us;
        }
        ((TransportTimerMoby *)m)->h96++;
        if (((TransportTimerMoby *)m)->h96 > (D_L01_001DED18_003C24A0)) {
            transport_ramp_close(m, obj);
            moby_set_state(m, 9, -1);
        } else {
            transport_seat_hero((s32)m, (s32)obj, 1);
        }
        break;
    case 9:
        D_001A4DC0[0] = 2;
        if (v->wF0 != 0) {
            if (func_00388398(&v->wF0)) {
                screen_fade_level_us = 2.0f;
                transport_ride_end((s32)m, (s32)obj);
                moby_set_state(m, 10, -1);
            } else {
                screen_fade_level_us = (1.0f - (f32)v->wF0 / (f32)transport_skip_fade_frames_us) * 1.1f;
            }
        } else if (*(s32 *)(hero_pad_us + 0x1C4) & 0x40) {
            v->wF0 = transport_skip_fade_frames_us;
        }
        r = ship_flight_step(m, obj);
        func_00388BD0(m + 0xC0, m + 0xF0);
        transport_camera_update(m, obj);
        f = ship_path_distance_left(m, obj, D_L01_001DED1C_003C24A0 + D_L01_001DED20_003C24A0 + 1.0f);
        if (f < D_L01_001DED1C_003C24A0 + D_L01_001DED20_003C24A0) {
            if (f < D_L01_001DED20_003C24A0) {
                screen_fade_level_us = 2.0f;
                f = 0.0f;
            } else {
                screen_fade_level_us = 1.0f - (f - D_L01_001DED20_003C24A0) / D_L01_001DED1C_003C24A0;
            }
        }
        if (f == 0.0f || r != 0) {
            screen_fade_level_us = 2.0f;
            transport_ride_end((s32)m, (s32)obj);
            moby_set_state(m, 10, -1);
        } else {
            transport_seat_hero((s32)m, (s32)obj, 1);
        }
        break;
    case 11:
        if (moby_state_entered(m)) {
            v->wF0 = 0;
        }
        D_001A4DC0[0] = 2;
        if (v->wF0 != 0) {
            if (func_00388398(&v->wF0)) {
                screen_fade_level_us = 2.0f;
                transport_ride_end((s32)m, (s32)obj);
                moby_set_state(m, 12, -1);
            } else {
                screen_fade_level_us = (1.0f - (f32)v->wF0 / (f32)transport_skip_fade_frames_us) * 1.1f;
            }
        } else if (*(s32 *)(hero_pad_us + 0x1C4) & 0x40) {
            v->wF0 = transport_skip_fade_frames_us;
        }
        r = ship_flight_step(m, obj);
        func_00388BD0(m + 0xC0, m + 0xF0);
        transport_camera_update(m, obj);
        f = ship_path_distance_left(m, obj, transport_arrive_fade_distance_us + transport_arrive_black_distance_us + 1.0f);
        if (f < transport_arrive_fade_distance_us + transport_arrive_black_distance_us) {
            if (f < transport_arrive_black_distance_us) {
                screen_fade_level_us = 2.0f;
                f = 0.0f;
            } else {
                screen_fade_level_us = 1.0f - (f - transport_arrive_black_distance_us) / transport_arrive_fade_distance_us;
            }
        }
        if (f == 0.0f || r != 0) {
            screen_fade_level_us = 2.0f;
            transport_ride_end((s32)m, (s32)obj);
            moby_set_state(m, 12, -1);
        } else {
            transport_seat_hero((s32)m, (s32)obj, 1);
        }
        break;
    case 12:
        if (moby_state_entered(m)) {
            v->wC8 = 0;
        }
    case 10:
        screen_fade_level_us = 2.0f;
        D_001A4DC0[0] = 2;
        break;
    }

    if (v->wAC != level_chunk_current_us[0]) {
        class_sounds_stop(0, v->w4C);
        if (v->wD8 != 0) {
            class_sounds_stop(0, v->wD8);
        }
        v->wA0 = -1;
        class_sounds_stop(1, v->w4C);
        if (v->wD8 != 0) {
            class_sounds_stop(1, v->wD8);
        }
        v->wA8 = -1;
        v->wAC = level_chunk_current_us[0];
    }
    if (level_chunk_current_us[0] == v->wE0) {
        owner = v->wD8;
    } else {
        owner = v->w4C;
    }
    if (transport_scenery_shown(m, obj)) {
        moved = 0;
        if (!sound_slot_active_for_moby(owner, v->wA8)) {
            if ((*(HeroStateView *)&hero_us).w25C4 != 0x74) {
                if (v->a6E0[v->w6BC] != 0 ||
                    m[0x20] == 8 || m[0x20] == 9 || m[0x20] == 10 || m[0x20] == 11 || m[0x20] == 12) {
                    v->wA8 = ((s32 (*)(s32, s32, s32))func_0039FE80)(1, 4, owner);
                } else {
                    v->wA8 = stop_003C3D08(v->wA8, owner);
                }
            } else {
                v->wA8 = stop_003C3D08(v->wA8, owner);
            }
        } else if ((*(HeroStateView *)&hero_us).w25C4 == 0x74) {
            v->wA8 = stop_003C3D08(v->wA8, owner);
        }
        transport_store_base_pose(obj, (u128_t *)(m + 0x10), (u128_t *)(m + 0xF0));
        if (game_mode_in_cutscene() && v->fF4 > 0.0f) {
            v->fF4 = v->fF4 - 0.0166666675f;
            if (v->fF4 < 0.0f) {
                v->fF4 = 0.0f;
            }
        } else if (v->fF4 < 1.0f) {
            v->fF4 = v->fF4 + 0.0166666675f;
            if (1.0f < v->fF4) {
                v->fF4 = 1.0f;
            }
        }
        if (0.0f < v->fF4) {
            transport_bob(m, obj, &a, &b, &c);
            *(f32 *)(m + 0x18) = *(f32 *)(m + 0x18) + a * v->fF4;
            *(f32 *)(m + 0xF0) = func_00389380(*(f32 *)(m + 0xF0), b * v->fF4);
            *(f32 *)(m + 0xF4) = func_00389380(*(f32 *)(m + 0xF4), c * v->fF4);
        }
        if (vec_distance_squared(m + 0x10, &v->q110) > 9.9999994e-11f ||
            func_00389468(*(f32 *)(m + 0xF0), v->f120) > 1.7453292e-06f ||
            func_00389468(*(f32 *)(m + 0xF4), v->f124) > 1.7453292e-06f ||
            func_00389468(*(f32 *)(m + 0xF8), v->f128) > 1.7453292e-06f) {
            transport_update_parts(m, obj);
            moved = 1;
        }
        switch (v->wB0) {
        case 0:
            v->wA0 = stop_003C3D08(v->wA0, owner);
            break;
        case 1:
            if (ship_ramp_open(m, obj)) {
                v->wA0 = stop_003C3D08(v->wA0, owner);
                v->wB0 = 2;
            } else if (!sound_slot_active_for_moby(owner, v->wA0) &&
                       (*(HeroStateView *)&hero_us).w25C4 != 0x74) {
                v->wA0 = ((s32 (*)(s32, s32, s32))func_0039FE80)(0, 4, owner);
            }
            break;
        case 2:
            v->wA0 = stop_003C3D08(v->wA0, owner);
            ship_ramp_open(m, obj);
            break;
        case 3:
            if (ship_ramp_close(m, obj)) {
                v->wA0 = stop_003C3D08(v->wA0, owner);
                v->wB0 = 0;
            } else if (!sound_slot_active_for_moby(owner, v->wA0) &&
                       (*(HeroStateView *)&hero_us).w25C4 != 0x74) {
                v->wA0 = ((s32 (*)(s32, s32, s32))func_0039FE80)(0, 4, owner);
            }
            break;
        }
        if (!moved) {
            if (fabs_asm(v->f674 - v->fF8) > 1.7453292e-06f ||
                fabs_asm(v->f6A8 - v->fFC) > 9.9999997e-06f) {
                transport_update_parts(m, obj);
            }
        }
    } else {
        v->wA0 = stop_003C3D08(v->wA0, owner);
        v->wA8 = stop_003C3D08(v->wA8, owner);
    }
    if (transport_scenery_shown(m, obj)) {
        switch (m[0x20]) {
        case 8:
        case 9:
        case 10:
            t = v->a750[v->w6BC];
            if (t < 0) {
                cur = v->a6C0[v->w6BC];
            } else {
                cur = t;
            }
            break;
        case 11:
        case 12:
            t = v->a750[v->w104];
            if (t < 0) {
                cur = v->a6C0[v->w104];
            } else {
                cur = t;
            }
            break;
        default:
            cur = v->a6C0[v->w6BC];
            break;
        }
    } else {
        cur = -1;
    }
    if (v->w108 != -1) {
        if (level_current_us == 9 && level_chunk_current_us[0] == v->wE0) {
            transport_squad_show(m, (TransportSquadOwnerVars *)obj);
        } else if (v->b101 != 0 || cur != level_chunk_current_us[0] ||
                   (v->w10C != -1 && !(progress_flags_us[level_current_us][v->w10C] & 0x80))) {
            transport_squad_hide(m, (TransportSquadOwnerVars *)obj);
        } else {
            transport_squad_show(m, (TransportSquadOwnerVars *)obj);
        }
    }
    if (transport_scenery_shown(m, obj) && cur == level_chunk_current_us[0] && !transport_in_alt_chunk(m)) {
        draw_callback_add(ship_effects_draw, m);
    }
}
/* localdecomp:end func_L01_003C24A0 */
