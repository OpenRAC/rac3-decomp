#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_audio_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L39_005F3B18 */
#include "vu0.h"

typedef struct {
    u8 unk_00;
    s8 voices[3];
    char _p4[4];
    f32 radius;
    char _pC[4];
    s32 sound_index;
    char *moby;
    s32 class_id;
    char _p1C[0x40 - 0x1C];
    vu0_q start;
    vu0_q end;
} LineSoundEmitterMp;

extern u8 mp_sound_state[];
extern u8 mp_game_cameras[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ vu0_q unk_E0;
} SoundLineEmitterUpdateMpMpSoundState;

s32 class_sound_play_mp(s32, s32, char *, s32);
s32 moby_play_sound_mp(s32, s32, char *);
void sound_stop_mp(s32);
s32 sound_set_volume_mp(u32, s32);
f32 segment_closest_point_xy(void *, void *, void *, void *);
f32 vec_distance_squared(void *, void *);

/* Updates a sound emitter shaped like a line segment: keeps three voices playing (at the closest
   point to the listener and at both ends), with volume falling off to zero at its radius, and
   stops them beyond it. */
void sound_line_emitter_update_mp(LineSoundEmitterMp *emitter) {
    vu0_q nearest;
    f32 distance_sq;
    f32 distance_ratio;
    f32 loudness;
    s32 i;
    s32 volume;
    s8 *voice;
    s8 *voices;

    voices = &emitter->voices[0];
    for (i = 0, voice = voices; i < 3; i++, voice++) {
        if (*voice != -1) {
            struct SoundSlot *g = (struct SoundSlot *)(mp_sound_state + (*voice << 7));
            if (g->owner == emitter->moby && g->state != 0) {
                continue;
            }
        }
        if (emitter->class_id != -1) {
            *voice = class_sound_play_mp(emitter->sound_index, 0x1C, emitter->moby, emitter->class_id);
        } else {
            *voice = moby_play_sound_mp(emitter->sound_index, 0x1C, emitter->moby);
        }
    }
    segment_closest_point_xy(&nearest, &emitter->start, &emitter->end, mp_game_cameras);
    distance_sq = vec_distance_squared(&nearest, mp_game_cameras);
    if (emitter->radius * emitter->radius < distance_sq) {
        s8 none = -1;
        for (i = 0, voice = voices; i < 3; i++, voice++) {
            if (*voice != none) {
                struct SoundSlot *g = (struct SoundSlot *)(mp_sound_state + (*voice << 7));
                if (g->owner == emitter->moby && g->state != 0) {
                    sound_stop_mp(*voice);
                }
            }
            *voice = -1;
        }
        return;
    }
#ifdef VERSION_KR
    distance_sq = sqrt_asm(distance_sq);
    distance_ratio = distance_sq * (1.0f / emitter->radius);
    distance_ratio = distance_ratio < 1.0f ? distance_ratio : 1.0f;
    loudness = 1.0f - distance_ratio;
#else
    distance_ratio = sqrt_asm(distance_sq) * (1.0f / emitter->radius);
    loudness = 0.0f;
    if (distance_ratio < 1.0f) {
        loudness = 1.0f - distance_ratio;
    }
#endif
    volume = (s32)(loudness * 1024.0f);
    if (emitter->voices[0] != -1) {
        struct SoundSlot *g = (struct SoundSlot *)(mp_sound_state + (emitter->voices[0] << 7));
        if (g->owner == emitter->moby && g->state != 0) {
            sound_set_volume_mp(emitter->voices[0], volume);
            *(vu0_q *)&((SoundLineEmitterUpdateMpMpSoundState *)(mp_sound_state + (emitter->voices[0] << 7)))->unk_E0 = nearest;
        }
    }
    if (emitter->voices[1] != -1) {
        struct SoundSlot *g = (struct SoundSlot *)(mp_sound_state + (emitter->voices[1] << 7));
        if (g->owner == emitter->moby && g->state != 0) {
            sound_set_volume_mp(emitter->voices[1], volume);
            *(vu0_q *)&((SoundLineEmitterUpdateMpMpSoundState *)(mp_sound_state + (emitter->voices[1] << 7)))->unk_E0 = emitter->start;
        }
    }
    if (emitter->voices[2] != -1) {
        struct SoundSlot *g = (struct SoundSlot *)(mp_sound_state + (emitter->voices[2] << 7));
        if (g->owner == emitter->moby && g->state != 0) {
            sound_set_volume_mp(emitter->voices[2], volume);
            *(vu0_q *)&((SoundLineEmitterUpdateMpMpSoundState *)(mp_sound_state + (emitter->voices[2] << 7)))->unk_E0 = emitter->end;
        }
    }
}
/* localdecomp:end func_L39_005F3B18 */
