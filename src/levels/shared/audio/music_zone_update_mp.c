#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00573DE0.c, which this file was cut from */
extern u8 view_camera_mp[];
extern u8 mp_sound_slot_positions[];
extern u8 mp_sound_state[];
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern void sound_stop_mp(s32);

/* localdecomp:start func_L39_00574A10 */
#include "vu0.h"

extern void vec_rotate_by_matrix(void *, void *, void *);
extern void music_request_track(s32 a0, s32 a1);

/* Update of a music trigger box: when the listener leaves the box, requests one of two tracks
   according to the side it left by. */
void music_zone_update_mp(u8 *zone) {
    s32 *pvars = *(s32 **)(zone + 8);
    vu0_v4 to_listener;
    vu0_v4 local;
    vu0_q qa, qb, qr;

    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)view_camera_mp));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(zone + 0x40)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(qr));
    to_listener.w = 0;
    vec_rotate_by_matrix(&local, &to_listener, zone + 0x50);
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        pvars[2] = 1;
    } else if (pvars[2] != 0) {
        if (local.x < 0.0f) {
            music_request_track(pvars[1], pvars[4]);
        } else {
            music_request_track(pvars[0], pvars[3]);
        }
        pvars[2] = 0;
    }
}
/* localdecomp:end func_L39_00574A10 */

/* localdecomp:start func_L39_00574AF0 */
#include "vu0.h"

typedef struct BoxEmitterSoundDef {
    u8 pad0[0xC];
    s32 volume;
    u8 pad10[8];
    u8 flags;
    u8 pad19[7];
} BoxEmitterSoundDef;

extern s32 mp_level_sound_defs;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
extern s32 timer_tick(void *);
extern s32 sound_volume_at_distance(void *, s32, f32, f32, f32);
extern s32 sound_set_volume_mp(u32, s32);
extern s32 rand_below_mp(s32);

/* Update of a box sound emitter whose volume follows distance: full inside the box, falling off
   outside it, with the sound placed at the nearest point of the box. Beyond the radius stored in
   the emitter the sound stops. */
void sound_emitter_box_falloff_update_mp(u8 *emitter) {
    s32 *pvars = *(s32 **)(emitter + 8);
    vu0_v4 to_listener;
    vu0_v4 radius_vec;
    vu0_v4 local;
    vu0_v4 local_radius;
    f32 max_distance;
    f32 listener_distance;
    f32 edge_distance;
    s32 flags;
    s32 volume;
    u8 *sound_slot;
    vu0_q qa, qb;

    radius_vec.z = radius_vec.y = radius_vec.x = *(f32 *)(emitter + 0xC);
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)view_camera_mp));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(emitter + 0x40)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(qa));
    to_listener.w = 0;
    vec_rotate_by_matrix(&local, &to_listener, emitter + 0x50);
    vec_rotate_by_matrix(&local_radius, &radius_vec, emitter + 0x50);
    max_distance = vec_length(&local_radius);
    listener_distance = vec_length(&local);
    if (listener_distance < max_distance) {
        flags = 0x10;
        if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
            volume = ((BoxEmitterSoundDef *)mp_level_sound_defs)[pvars[0]].volume;
        } else {
            if (local.x > 1.0f) {
                local.x = 1.0f;
            } else if (local.x < -1.0f) {
                local.x = -1.0f;
            }
            if (local.y > 1.0f) {
                local.y = 1.0f;
            } else if (local.y < -1.0f) {
                local.y = -1.0f;
            }
            if (local.z > 1.0f) {
                local.z = 1.0f;
            } else if (local.z < -1.0f) {
                local.z = -1.0f;
            }
            edge_distance = vec_length(&local);
            volume = sound_volume_at_distance(&((BoxEmitterSoundDef *)mp_level_sound_defs)[pvars[0]], 0, listener_distance, edge_distance, max_distance);
        }
        if (((BoxEmitterSoundDef *)mp_level_sound_defs)[pvars[0]].flags) {
            flags = 0x14;
        }
        sound_slot = mp_sound_state + (pvars[4] << 7);
        if (*(u8 **)(sound_slot + 0x100) != emitter || sound_slot[0xD0] == 0) {
            if (timer_tick(pvars + 3)) {
                pvars[4] = sound_play_at_object_mp(pvars[0], flags, emitter, volume);
                if (pvars[2] > 0) {
                    pvars[3] = (s32)((pvars[1] + rand_below_mp(pvars[2] - pvars[1])) * 50.0f);
                }
            } else {
                pvars[4] = -1;
            }
        }
        if (pvars[4] != -1) {
            sound_set_volume_mp(pvars[4], volume);
            vec_rotate_by_matrix(&to_listener, &local, emitter + 0x10);
            {
                vu0_q pa, pb, pr;

                __asm__("lqc2 %0, %1" : "=j"(pb) : "m"(*(vu0_v4 *)(emitter + 0x40)));
                __asm__("lqc2 %0, %1" : "=j"(pa) : "m"(to_listener));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(pr) : "j"(pa), "j"(pb));
                __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(pr));
            }
            *(vu0_q *)(mp_sound_slot_positions + (pvars[4] << 7)) = *(vu0_q *)&to_listener;
        }
    } else {
        s32 index = pvars[4];
        if (index != -1) {
            u8 *stop_slot = mp_sound_state + (index << 7);
            if (*(u8 **)(stop_slot + 0x100) == emitter && stop_slot[0xD0]) {
                sound_stop_mp(index);
            }
        }
        pvars[4] = -1;
    }
}
/* localdecomp:end func_L39_00574AF0 */
