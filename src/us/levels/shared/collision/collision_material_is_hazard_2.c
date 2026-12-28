#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_collision.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern s32 timer_tick_us(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 angle_add_us(f32, f32);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern u8 sound_slots_base_us[];
extern void sound_stop_us(s32);
extern s32 sound_slot_active_for_moby(s32, s32);
#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/shared_collision_records.h"
#include "structs/sound.h"
#include "structs/collision_types.h"
extern void moby_play_sound_us(s32, s32, u8 *);


/* localdecomp:start func_L01_003C24A0 */
extern void transport_init();
extern void transport_boarding_check(struct Moby *, struct TransportVars *);
extern void transport_hero_walk_end(struct Moby *, TransportWalkVars *);
extern s32 transport_called_stop(s32, struct TransportVars *);
extern void transport_set_stop(struct Moby *, s32, s32);
extern void transport_teleport_to_cuboid(void *, void *, int);
extern void transport_show(struct Moby *, struct TransportVars *);
extern void transport_ramp_snap_open(void *, s32);
extern s32 point_in_cuboid_us(u8 *, s32, s32);
extern s32 ship_flight_step_us(struct Moby *, struct TransportVars *);
extern void mat3_from_euler_vu0_us(u8 *, u8 *);
extern void func_L01_003C55F8_003C24A0(struct Moby *, struct TransportVars *);
extern s32 transport_hero_aboard(struct Moby *);
extern void transport_barrier_off(void *, struct TransportVars *);
extern void transport_barrier_on(s32, struct TransportVars *);
extern void transport_ramp_close(struct Moby *, struct TransportVars *);
extern void ship_flight_start(struct Moby *, struct TransportVars *, s32, s32, s32);
extern void transport_hide(void *, TransportParticleVars *);
extern void transport_camera_update(struct Moby *, struct TransportVars *);
extern void transport_ride_end(s32, s32);
extern f32 ship_path_distance_left(struct Moby *, struct TransportVars *, f32);
void transport_seat_hero(s32, s32, s32);
extern void class_sounds_stop(s32, s32);
extern s32 transport_scenery_shown(void *, struct TransportVars *);
extern void transport_store_base_pose(struct TransportVars *, vu0_q *, vu0_q *);
extern s32 game_mode_in_cutscene(void);
extern void transport_bob_us(struct Moby *, struct TransportVars *, f32 *, f32 *, f32 *);
extern f32 angle_between_us(f32, f32);
extern void transport_update_parts(struct Moby *, struct TransportVars *);
extern s32 ship_ramp_open_us(struct Moby *, struct TransportVars *);
extern s32 ship_ramp_close_us(struct Moby *, struct TransportVars *);
extern void transport_squad_show(void *, TransportSquadOwnerVars *);
extern void transport_squad_hide(void *, TransportSquadOwnerVars *);
extern s32 transport_in_alt_chunk(struct Moby *);
extern void draw_callback_add(void *, void *);
extern void ship_effects_draw(u8 *);

extern u8 hero_position_us[];
extern u8 progress_flags_us[][16];
extern s16 D_001A4DC0[];
extern struct Pad *hero_pad_us;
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
    vu0_q base_position;
    vu0_q base_angles;
    u8 pad20[0x4C - 0x20];
    s32 owner;
    u8 pad50[0xA0 - 0x50];
    s32 slot;
    s32 unk_A4;
    s32 slot2;
    s32 unk_AC;
    s32 state;
    u8 padB4[0xC8 - 0xB4];
    s32 unk_C8;
    u8 padCC[0xD8 - 0xCC];
    s32 owner2;
    u8 padDC[4];
    s32 unk_E0;
    u8 padE4[0xF0 - 0xE4];
    s32 timer;
    f32 bob_weight;
    f32 unk_F8;
    f32 unk_FC;
    u8 unk_100;
    u8 unk_101;
    u8 pad102[2];
    s32 unk_104;
    s32 unk_108;
    s32 unk_10C;
    vu0_q unk_110;
    f32 angle;
    f32 angle2;
    f32 angle3;
    u8 pad12C[0x674 - 0x12C];
    f32 ramp_angle;
    u8 pad678[0x6A8 - 0x678];
    f32 ramp_extension;
    u8 pad6AC[0x6BC - 0x6AC];
    s32 stop;
    s32 unk_6C0[4];
    s32 unk_6D0[4];
    s32 unk_6E0[4];
    u8 pad6F0[0x10];
    s32 unk_700[4];
    s32 unk_710[4];
    u8 pad720[0x750 - 0x720];
    s32 unk_750[4];
} TransportFlightVars;


static __inline__ s32 stop_003C3D08(s32 id, s32 owner)
{
    if (id != -1) {
        struct SoundSlot *e = sound_slots_base_us + id * 128;
        if (e->owner == owner && e->state != 0) {
            sound_stop_us(id);
        }
    }
    return -1;
}

/* Update of a transport that flies between up to four stops in a level (probably a troop
   dropship). It comes when the hero enters a stop's call area, lands, lowers its ramp while
   boarded, leaves, or carries the hero through a flight with a scripted camera and screen fade.
   It also bobs, keeps its sounds, parts and passengers in step with the loaded level chunk. */
void transport_flight_update_us(struct Moby *m)
{
    struct TransportVars *obj = m->pvar;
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

    if (m->state == 0) {
        transport_init(m, obj);
    }
    oldpos = m->position;
    oldvel = m->rotation;
    *(vu0_q *)&m->position = v->base_position;
    *(vu0_q *)&m->rotation = v->base_angles;
    transport_boarding_check(m, obj);
    transport_hero_walk_end(m, (TransportWalkVars *)obj);
    switch (m->state) {
    case 1:
        i = transport_called_stop((s32)m, obj);
        if (i >= 0) {
            if (i != v->stop) {
                transport_set_stop(m, i, 0);
            }
            transport_teleport_to_cuboid(m, obj, v->unk_6D0[i]);
            transport_show(m, obj);
            transport_ramp_snap_open(m, (s32)obj);
            moby_set_state(m, 4, -1);
        } else {
            s32 t = v->unk_710[v->stop];
            if (t != -1 && point_in_cuboid_us(hero_position_us, t, 0)) {
                moby_set_state(m, 3, -1);
            }
        }
        break;
    case 2:
        i = transport_called_stop((s32)m, obj);
        if (i >= 0) {
            if (i != v->stop) {
                transport_set_stop(m, i, 0);
            }
            transport_teleport_to_cuboid(m, obj, v->unk_6D0[i]);
            transport_show(m, obj);
            transport_ramp_snap_open(m, (s32)obj);
            moby_set_state(m, 4, -1);
        }
        break;
    case 3:
        if (moby_state_entered(m)) {
            transport_show(m, obj);
        }
        r = ship_flight_step_us(m, obj);
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
        if (r == 2) {
            v->unk_C8 = 0;
            func_L01_003C55F8_003C24A0(m, obj);
            moby_set_state(m, 4, -1);
        }
        break;
    case 4:
        i = transport_called_stop((s32)m, obj);
        if (i >= 0 && i != v->stop) {
            transport_set_stop(m, i, 0);
            transport_teleport_to_cuboid(m, obj, v->unk_6D0[i]);
            transport_show(m, obj);
            transport_ramp_snap_open(m, (s32)obj);
            moby_set_state(m, 4, -1);
        }
        break;
    case 5:
        if (transport_hero_aboard((struct Moby *)m)) {
            transport_barrier_off(m, obj);
            func_L01_003C55F8_003C24A0(m, obj);
        } else {
            transport_barrier_on((s32)m, obj);
            transport_ramp_close(m, obj);
        }
        if (v->state == 0) {
            moby_set_state(m, 6, -1);
        }
        break;
    case 6:
        if (moby_state_entered(m)) {
            transport_ramp_close(m, obj);
            ship_flight_start(m, obj, v->unk_700[v->stop], -1, 0);
        }
        r = ship_flight_step_us(m, obj);
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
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
            v->timer = 0;
        }
        D_001A4DC0[0] = 2;
        transport_camera_update(m, obj);
        if (v->timer != 0) {
            if (timer_tick_us(&v->timer)) {
                screen_fade_level_us = 2.0f;
                transport_ride_end((s32)m, (s32)obj);
                moby_set_state(m, 10, -1);
            } else {
                screen_fade_level_us = (1.0f - (f32)v->timer / (f32)transport_skip_fade_frames_us) * 1.1f;
            }
        } else if (hero_pad_us->menu_pressed & 0x40) {
            v->timer = transport_skip_fade_frames_us;
        }
        m->state_time++;
        if (m->state_time > (D_L01_001DED18_003C24A0)) {
            transport_ramp_close(m, obj);
            moby_set_state(m, 9, -1);
        } else {
            transport_seat_hero((s32)m, (s32)obj, 1);
        }
        break;
    case 9:
        D_001A4DC0[0] = 2;
        if (v->timer != 0) {
            if (timer_tick_us(&v->timer)) {
                screen_fade_level_us = 2.0f;
                transport_ride_end((s32)m, (s32)obj);
                moby_set_state(m, 10, -1);
            } else {
                screen_fade_level_us = (1.0f - (f32)v->timer / (f32)transport_skip_fade_frames_us) * 1.1f;
            }
        } else if (hero_pad_us->menu_pressed & 0x40) {
            v->timer = transport_skip_fade_frames_us;
        }
        r = ship_flight_step_us(m, obj);
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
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
            v->timer = 0;
        }
        D_001A4DC0[0] = 2;
        if (v->timer != 0) {
            if (timer_tick_us(&v->timer)) {
                screen_fade_level_us = 2.0f;
                transport_ride_end((s32)m, (s32)obj);
                moby_set_state(m, 12, -1);
            } else {
                screen_fade_level_us = (1.0f - (f32)v->timer / (f32)transport_skip_fade_frames_us) * 1.1f;
            }
        } else if (hero_pad_us->menu_pressed & 0x40) {
            v->timer = transport_skip_fade_frames_us;
        }
        r = ship_flight_step_us(m, obj);
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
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
            v->unk_C8 = 0;
        }
    case 10:
        screen_fade_level_us = 2.0f;
        D_001A4DC0[0] = 2;
        break;
    }

    if (v->unk_AC != level_chunk_current_us[0]) {
        class_sounds_stop(0, v->owner);
        if (v->owner2 != 0) {
            class_sounds_stop(0, v->owner2);
        }
        v->slot = -1;
        class_sounds_stop(1, v->owner);
        if (v->owner2 != 0) {
            class_sounds_stop(1, v->owner2);
        }
        v->slot2 = -1;
        v->unk_AC = level_chunk_current_us[0];
    }
    if (level_chunk_current_us[0] == v->unk_E0) {
        owner = v->owner2;
    } else {
        owner = v->owner;
    }
    if (transport_scenery_shown(m, obj)) {
        moved = 0;
        if (!sound_slot_active_for_moby(owner, v->slot2)) {
            if (hero_us.state != 0x74) {
                if (v->unk_6E0[v->stop] != 0 ||
                    m->state == 8 || m->state == 9 || m->state == 10 || m->state == 11 || m->state == 12) {
                    v->slot2 = ((s32 (*)(s32, s32, s32))moby_play_sound_us)(1, 4, owner);
                } else {
                    v->slot2 = stop_003C3D08(v->slot2, owner);
                }
            } else {
                v->slot2 = stop_003C3D08(v->slot2, owner);
            }
        } else if (hero_us.state == 0x74) {
            v->slot2 = stop_003C3D08(v->slot2, owner);
        }
        transport_store_base_pose(obj, &m->position, &m->rotation);
        if (game_mode_in_cutscene() && v->bob_weight > 0.0f) {
            v->bob_weight = v->bob_weight - NTSC_FRAME_TIME;
            if (v->bob_weight < 0.0f) {
                v->bob_weight = 0.0f;
            }
        } else if (v->bob_weight < 1.0f) {
            v->bob_weight = v->bob_weight + NTSC_FRAME_TIME;
            if (1.0f < v->bob_weight) {
                v->bob_weight = 1.0f;
            }
        }
        if (0.0f < v->bob_weight) {
            transport_bob_us(m, obj, &a, &b, &c);
            m->position.z = m->position.z + a * v->bob_weight;
            m->rotation.x = angle_add_us(m->rotation.x, b * v->bob_weight);
            m->rotation.y = angle_add_us(m->rotation.y, c * v->bob_weight);
        }
        if (vec_distance_squared(&m->position, &v->unk_110) > 9.9999994e-11f ||
            angle_between_us(m->rotation.x, v->angle) > DEG_TO_RAD(0.0001f) ||
            angle_between_us(m->rotation.y, v->angle2) > DEG_TO_RAD(0.0001f) ||
            angle_between_us(m->rotation.z, v->angle3) > DEG_TO_RAD(0.0001f)) {
            transport_update_parts(m, obj);
            moved = 1;
        }
        switch (v->state) {
        case 0:
            v->slot = stop_003C3D08(v->slot, owner);
            break;
        case 1:
            if (ship_ramp_open_us(m, obj)) {
                v->slot = stop_003C3D08(v->slot, owner);
                v->state = 2;
            } else if (!sound_slot_active_for_moby(owner, v->slot) &&
                       hero_us.state != 0x74) {
                v->slot = ((s32 (*)(s32, s32, s32))moby_play_sound_us)(0, 4, owner);
            }
            break;
        case 2:
            v->slot = stop_003C3D08(v->slot, owner);
            ship_ramp_open_us(m, obj);
            break;
        case 3:
            if (ship_ramp_close_us(m, obj)) {
                v->slot = stop_003C3D08(v->slot, owner);
                v->state = 0;
            } else if (!sound_slot_active_for_moby(owner, v->slot) &&
                       hero_us.state != 0x74) {
                v->slot = ((s32 (*)(s32, s32, s32))moby_play_sound_us)(0, 4, owner);
            }
            break;
        }
        if (!moved) {
            if (fabs_asm(v->ramp_angle - v->unk_F8) > DEG_TO_RAD(0.0001f) ||
                fabs_asm(v->ramp_extension - v->unk_FC) > 9.9999997e-06f) {
                transport_update_parts(m, obj);
            }
        }
    } else {
        v->slot = stop_003C3D08(v->slot, owner);
        v->slot2 = stop_003C3D08(v->slot2, owner);
    }
    if (transport_scenery_shown(m, obj)) {
        switch (m->state) {
        case 8:
        case 9:
        case 10:
            t = v->unk_750[v->stop];
            if (t < 0) {
                cur = v->unk_6C0[v->stop];
            } else {
                cur = t;
            }
            break;
        case 11:
        case 12:
            t = v->unk_750[v->unk_104];
            if (t < 0) {
                cur = v->unk_6C0[v->unk_104];
            } else {
                cur = t;
            }
            break;
        default:
            cur = v->unk_6C0[v->stop];
            break;
        }
    } else {
        cur = -1;
    }
    if (v->unk_108 != -1) {
        if (level_current_us == 9 && level_chunk_current_us[0] == v->unk_E0) {
            transport_squad_show(m, (TransportSquadOwnerVars *)obj);
        } else if (v->unk_101 != 0 || cur != level_chunk_current_us[0] ||
                   (v->unk_10C != -1 && !(progress_flags_us[level_current_us][v->unk_10C] & 0x80))) {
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
