#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/audio/sound_emitter_box_update_mp.h"
#include "structs/shared_audio_records.h"
#include "structs/sound.h"
#include "structs/audio_types.h"
#include "structs/camera_types.h"
#include "structs/camera.h"

/* localdecomp:start func_L39_00573DE0 */
#include "vu0.h"


extern s32 mp_level_sound_defs;
extern u8 view_camera_mp[];
extern u8 mp_sound_state[];
extern u8 mp_sound_slot_positions[];
extern f32 vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
extern s32 timer_tick(void *);
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern void sound_stop_mp(s32);
extern s32 sound_set_volume_mp(u32, s32);
extern s32 rand_below_mp(s32);


/* Update of a box-shaped sound emitter with falloff. With the listener inside, it plays the
   sound without a position; outside, it places the sound at the nearest point of the box and
   fades it with distance, crossfading between the two near the edge and stopping beyond the far
   distance. */
void sound_emitter_box_update_mp(struct SoundEmitterBoxRecord *emitter) {
    struct SoundEmitterBoxVars *pvars = emitter->pvars;
    vu0_v4 to_listener;
    vu0_v4 local;
    vu0_v4 offset;
    BoxSoundDef *sound_def;
    s32 inside;
    s32 flags;
    f32 falloff;
    f32 distance;
    s32 ambient_volume;
    s32 point_volume;
    vu0_q qa, qb;

    if (pvars->unk_18 == 0) return;
    if (pvars->unk_00 == -1) return;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(emitter->unk_40));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)view_camera_mp));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(qa));
    to_listener.w = 0;
    inside = 1;
    vec_rotate_by_matrix(&local, &to_listener, &emitter->unk_50);
    if (local.x > 1.0f) {
        local.x = 1.0f;
        inside = 0;
    }
    if (local.x < -1.0f) {
        local.x = -1.0f;
        inside = 0;
    }
    if (local.y > 1.0f) {
        local.y = 1.0f;
        inside = 0;
    } else if (local.y < -1.0f) {
        local.y = -1.0f;
        inside = 0;
    }
    if (local.z > 1.0f) {
        local.z = 1.0f;
        inside = 0;
    } else if (local.z < -1.0f) {
        local.z = -1.0f;
        inside = 0;
    }
    sound_def = (BoxSoundDef *)(pvars->unk_00 * 32 + mp_level_sound_defs);
    flags = 0;
    if (sound_def->flags) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = pvars->unk_10;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state + (idx << 7));
                if (slot->unk_100 == emitter && slot->state) sound_stop_mp(idx);
            }
        }
        pvars->unk_10 = -1;
        {
            s32 idx = pvars->sound;
            struct SoundSlot *slot;

            if (idx == -1 || (slot = (struct SoundSlot *)(mp_sound_state + (idx << 7)), slot->unk_100 != emitter) || slot->state == 0) {
                if (timer_tick(&pvars->timer)) {
                    pvars->sound = sound_play_at_object_mp(pvars->unk_00, flags | 0x110, emitter, 0x400);
                    if (pvars->unk_08 > 0) {
                        pvars->timer = (s32)((pvars->unk_04 + rand_below_mp(pvars->unk_08 - pvars->unk_04)) * 50.0f);
                    }
                }
            } else {
                sound_set_volume_mp(idx, sound_def->volume);
            }
        }
        return;
    }
    falloff = 1.0f;
    vec_rotate_by_matrix(&local, &local, &emitter->unk_10);
    {
        vu0_q pa, pb;

        __asm__("lqc2 %0, %1" : "=j"(pb) : "m"(emitter->unk_40));
        __asm__("lqc2 %0, %1" : "=j"(pa) : "m"(local));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(pa) : "j"(pa), "j"(pb));
        __asm__("sqc2 %1, %0" : "=m"(local) : "j"(pa));
    }
    {
        vu0_q ra, rb;

        __asm__("lqc2 %0, %1" : "=j"(ra) : "m"(*(vu0_v4 *)view_camera_mp));
        __asm__("lqc2 %0, %1" : "=j"(rb) : "m"(local));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(ra) : "j"(ra), "j"(rb));
        __asm__("sqc2 %1, %0" : "=m"(offset) : "j"(ra));
    }
    distance = vec_length(&offset);
    if (sound_def->far_distance < distance) {
        {
            s32 idx = pvars->unk_10;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state + (idx << 7));
                if (slot->unk_100 == emitter && slot->state) sound_stop_mp(idx);
            }
        }
        pvars->unk_10 = -1;
        {
            s32 idx = pvars->sound;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state + (idx << 7));
                if (slot->unk_100 == emitter && slot->state) sound_stop_mp(idx);
            }
        }
        pvars->sound = -1;
    } else {
        falloff = distance * (falloff / (sound_def->far_distance - sound_def->near_distance));
    }
    if (falloff < 0.2f) {
        f32 t = (0.2f - falloff) * 5.0f;
        f32 u = 1.0f - t;
        f32 k = sound_def->volume / sqrt_asm(t * t + u * u);

        point_volume = t * k;
        ambient_volume = u * k;
        {
            s32 idx = pvars->sound;
            struct SoundSlot *slot;

            if (idx == -1 || (slot = (struct SoundSlot *)(mp_sound_state + (idx << 7)), slot->unk_100 != emitter) || slot->state == 0) {
                pvars->sound = sound_play_at_object_mp(pvars->unk_00, flags | 0x110, emitter, 0x400);
            }
        }
        sound_set_volume_mp(pvars->sound, point_volume);
    } else {
        {
            s32 idx = pvars->sound;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state + (idx << 7));
                if (slot->unk_100 == emitter && slot->state) {
                    sound_stop_mp(idx);
                    pvars->sound = -1;
                }
            }
        }
        ambient_volume = sound_def->volume * (1.0f - falloff);
    }
    {
        s32 idx = pvars->unk_10;
        struct SoundSlot *slot;

        if (idx == -1 || (slot = (struct SoundSlot *)(mp_sound_state + (idx << 7)), slot->unk_100 != emitter) || slot->state == 0) {
            if (ambient_volume > 0) pvars->unk_10 = sound_play_at_object_mp(pvars->unk_00, flags | 0x10, emitter, 0x400);
        }
    }
    if (pvars->unk_10 != -1) {
        ((MpSoundSlotPositionEntry *)mp_sound_slot_positions)[pvars->unk_10].unk_00 = *(vu0_q *)&local;
    }
    sound_set_volume_mp(pvars->unk_10, ambient_volume);
}
/* localdecomp:end func_L39_00573DE0 */

/* localdecomp:start func_L39_00574308 */
#include "vu0.h"

typedef struct {
    s32 sound_index;
    s32 min_delay;
    s32 max_delay;
    s32 delay_timer;
    s32 slot;
} RandomBoxSoundVars;

extern f32 rand_range_mp(f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ vu0_q unk_E0;
} SoundEmitterBoxUpdateMpMpSoundState;


/* Update of a box sound emitter that plays one-shot sounds at random points inside the box:
   while the listener is within the box plus a margin, a finished sound is restarted somewhere
   else after a random delay. */
void sound_emitter_random_box_update_mp(struct SoundEmitterRandomRecord *emitter) {
    SoundEmitterBoxUpdateMpView to_listener;
    SoundEmitterBoxUpdateMpView range;
    SoundEmitterBoxUpdateMpView local_listener;
    SoundEmitterBoxUpdateMpView local_range;
    SoundEmitterBoxUpdateMpView point;
    vu0_q qa, qs, qv, qp;
    RandomBoxSoundVars *pvars;
    f32 radius;
    struct SoundSlot *slot;
    s32 new_slot;

    __asm__("lqc2 %0, %1" : "=j"(qs) : "m"(*(vu0_v4 *)view_camera_mp));
    pvars = emitter->pvars;
    radius = emitter->radius;
    range.x = radius;
    range.y = radius;
    range.z = radius;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(emitter->unk_40));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qs) : "j"(qs), "j"(qa));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(qs));
    to_listener.w = 0;
    vec_rotate_by_matrix(&local_listener, &to_listener, &emitter->unk_50);
    vec_rotate_by_matrix(&local_range, &range, &emitter->unk_50);
    if (fabs_asm(local_range.x) + 1.0f >= fabs_asm(local_listener.x)
        && fabs_asm(local_range.y) + 1.0f >= fabs_asm(local_listener.y)
        && fabs_asm(local_range.z) + 1.0f >= fabs_asm(local_listener.z)) {
        slot = (struct SoundSlot *)(mp_sound_state + (pvars->slot << 7));
        if (slot->unk_100 == emitter && *(&slot->state) != 0) {
            return;
        }
        if (timer_tick(&pvars->delay_timer) != 0) {
            new_slot = sound_play_at_object_mp(pvars->sound_index, 0, emitter, 0x400);
            pvars->slot = new_slot;
            if (new_slot != -1) {
                point.x = rand_range_mp(-1.0f, 1.0f);
                point.y = rand_range_mp(-1.0f, 1.0f);
                point.z = rand_range_mp(-1.0f, 1.0f);
                vec_rotate_by_matrix(&point, &point, &emitter->unk_10);
                __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(emitter->unk_40));
                __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(point));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp));
                __asm__("sqc2 %1, %0" : "=m"(point) : "j"(qv));
                *(vu0_q *)&((SoundEmitterBoxUpdateMpMpSoundState *)(mp_sound_state + (pvars->slot << 7)))->unk_E0 = *(vu0_q *)&point;
            }
            if (pvars->max_delay > 0) {
                pvars->delay_timer = (s32)((f32)(pvars->min_delay + rand_below_mp(pvars->max_delay - pvars->min_delay)) * 50.0f);
            }
        } else {
            pvars->slot = -1;
        }
    }
}
/* localdecomp:end func_L39_00574308 */

/* localdecomp:start func_L39_00574518 */
#include "vu0.h"

extern s32 mp_current_level;
__asm__(".extern D_002412DC, 16");
extern s32 *local_player_count_ptr;
extern u8 *hero_local_get(s32);
extern void sound_reverb_request_mp(s32, s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xA0];
    /* 0xA0 */ vu0_q unk_A0;
} SoundEmitterBoxUpdateMpHeroLocalGet;


/* Sets the sound effect settings (probably reverb) of a box zone. In levels 0x30 and 0x15 they
   apply everywhere; otherwise, with one player, the depth rises across the box along its x axis,
   and on leaving it stays full or drops to nothing according to the side left. */
void reverb_zone_update_mp(struct ReverbZoneRecord *zone)
{
    struct ReverbZoneVars *pvars = zone->pvars;
    vu0_v4 to_hero;
    vu0_v4 local;
    vu0_v4 hero_pos;
    s32 depth;

    if (mp_current_level == 0x30 || mp_current_level == 0x15) {
        sound_reverb_request_mp(0, pvars->reverb_type, pvars->depth, pvars->delay, pvars->feedback);
        return;
    }
    if (*local_player_count_ptr < 2) {
        *(vu0_q *)&hero_pos = ((SoundEmitterBoxUpdateMpHeroLocalGet *)hero_local_get(0))->unk_A0;
        vec_sub_ba(&to_hero, &hero_pos, &zone->unk_40);
        to_hero.w = 0.0f;
        vec_rotate_by_matrix(&local, &to_hero, &zone->unk_50);
        if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
            depth = (f32)(pvars)->depth * ((local.x + 1.0f) * 0.5f);
            if (pvars->depth < depth) {
                depth = pvars->depth;
            }
            sound_reverb_request_mp((s32)zone, pvars->reverb_type, depth, pvars->delay, pvars->feedback);
            pvars->unk_03 = 1;
        } else if (pvars->unk_03 != 0) {
            if (local.x > 0.0f) {
                sound_reverb_request_mp(0, pvars->reverb_type, pvars->depth, pvars->delay, pvars->feedback);
            } else {
                sound_reverb_request_mp((s32)zone, 0, 0, 0, 0);
            }
            pvars->unk_03 = 0;
        }
    }
}
/* localdecomp:end func_L39_00574518 */

/* localdecomp:start func_L39_005746B8 */
#include "vu0.h"

typedef struct {
    s32 sound_index;
    f32 base_volume;
    s32 slot;
} OpenAirSoundVars;


__asm__(".extern D_L39_0024B798, 4");
__asm__(".extern D_001D5A8C_sda, 4");
extern f32 sound_open_air_level_mp __attribute__((section(".sdata")));   /* level data: $gp + 0x37D8 in level 39 */
extern f32 frame_time_step_sewers;
extern struct GameCamera game_camera;
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 height_map_at(vu0_v4 *);

/* Update of an ambient sound that follows the listener: samples 20 points on a ring of radius 4
   around it and, the more of them have ground below the listener's height, the louder it gets
   (probably wind). The level is smoothed over time. */
void sound_emitter_open_air_update_mp(struct SoundEmitterBoxRecord *emitter) {
    vu0_v4 ring_point;
    vu0_v4 ring_arm;
    vu0_v4 axis;
    OpenAirSoundVars *pvars;
    SoundSlotView *sound_slot;
    SoundSlotView *current_slot;
    vu0_v4 *pos;
    vu0_q qp, qc;
    f32 open_fraction;
    f32 angle;

    pvars = emitter->pvars;
    open_fraction = 0.0f;
    ring_arm.x = 4.0f;
    ring_arm.y = 0.0f;
    ring_arm.z = 0.0f;
    ring_arm.w = 1.0f;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    angle = 0.0f;
    do {
        pos = (vu0_v4 *)view_camera_mp;
        vec_rotate_axis(&ring_point, &ring_arm, &axis, angle);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(ring_point));
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qc) : "j"(qc), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(ring_point) : "j"(qc));
        if (height_map_at(&ring_point) < game_camera.unk_140_z) {
            open_fraction += 0.05f;
        }
        angle += 0.31415927f;
    } while (angle < 6.2831855f);
    if (sound_open_air_level_mp < open_fraction) {
        sound_open_air_level_mp = sound_open_air_level_mp + frame_time_step_sewers * 0.2f;
    } else {
        sound_open_air_level_mp = sound_open_air_level_mp - frame_time_step_sewers * 0.75f;
    }
    if (1.0f < sound_open_air_level_mp) {
        sound_open_air_level_mp = 1.0f;
    } else if (sound_open_air_level_mp < 0.0f) {
        sound_open_air_level_mp = 0.0f;
    }
    sound_slot = (SoundSlotView *)(mp_sound_state + (pvars->slot << 7));
    if (sound_slot->unk_100 == emitter && sound_slot->unk_D0 != 0) {
        sound_set_volume_mp(pvars->slot, (s32)((pvars->base_volume + sound_open_air_level_mp) / (pvars->base_volume + 1.0f) * 1024.0f));
    }
    pos = &((SoundSlotView *)(mp_sound_state + (pvars->slot << 7)))->posE0;
    *(vu0_q *)pos = *(vu0_q *)view_camera_mp;
    current_slot = (SoundSlotView *)(mp_sound_state + (pvars->slot << 7));
    if (current_slot->unk_100 != emitter || current_slot->unk_D0 == 0) {
        pvars->slot = sound_play_at_object_mp(pvars->sound_index, 0x15, emitter, 0x400);
    }
}
/* localdecomp:end func_L39_005746B8 */
