#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_collision_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L01_004AB3E8 */
#include "vu0.h"

typedef struct {
    u8 unk_00;
    s8 s[3];
    char _p4[4];
    f32 radius;
    char _pC[4];
    s32 sound_index;
    char *owner;
    s32 class_id;
    char _p1C[0x40 - 0x1C];
    vu0_q start;
    vu0_q end;
} LineSoundEmitterMp;

extern u8 sound_slots_base[];
extern u8 camera_transform[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ vu0_q unk_E0;
} LineSoundEmitterUpdateSoundSlotsBase;

s32 class_sound_play(s32, s32, char *, s32);
s32 moby_play_sound(s32, s32, char *);
void sound_stop(s32);
s32 sound_set_volume(u32, s32);
void segment_closest_point_xy(void *, void *, void *, void *);
f32 vec_distance_squared(void *, void *);

/* Updates a sound that runs along a line segment: keeps three looping voices alive, puts one at
   the point of the segment nearest the camera and one at each end, and fades them with distance.
   Beyond the radius all three are stopped. */
void line_sound_emitter_update(LineSoundEmitterMp *emitter) {
    vu0_q nearest;
    f32 distance_sq;
    f32 distance_ratio;
    f32 fade;
    s32 i;
    s32 volume;
    s8 *p;
    s8 *q;

    q = &emitter->s[0];
    for (i = 0, p = q; i < 3; i++, p++) {
        if (*p != -1) {
            struct SoundSlot *g = (struct SoundSlot *)(sound_slots_base + (*p << 7));
            if (g->owner == emitter->owner && g->state != 0) {
                continue;
            }
        }
        if (emitter->class_id != -1) {
            *p = class_sound_play(emitter->sound_index, 0x1C, emitter->owner, emitter->class_id);
        } else {
            *p = moby_play_sound(emitter->sound_index, 0x1C, emitter->owner);
        }
    }
    segment_closest_point_xy(&nearest, &emitter->start, &emitter->end, camera_transform);
    distance_sq = vec_distance_squared(&nearest, camera_transform);
    if (emitter->radius * emitter->radius < distance_sq) {
        s8 none = -1;
        for (i = 0, p = q; i < 3; i++, p++) {
            if (*p != none) {
                struct SoundSlot *g = (struct SoundSlot *)(sound_slots_base + (*p << 7));
                if (g->owner == emitter->owner && g->state != 0) {
                    sound_stop(*p);
                }
            }
            *p = -1;
        }
        return;
    }
#ifdef VERSION_KR
    distance_sq = sqrt_asm(distance_sq);
    distance_ratio = distance_sq * (1.0f / emitter->radius);
    distance_ratio = distance_ratio < 1.0f ? distance_ratio : 1.0f;
    fade = 1.0f - distance_ratio;
#else
    distance_ratio = sqrt_asm(distance_sq) * (1.0f / emitter->radius);
    fade = 0.0f;
    if (distance_ratio < 1.0f) {
        fade = 1.0f - distance_ratio;
    }
#endif
    volume = (s32)(fade * 1024.0f);
    if (emitter->s[0] != -1) {
        struct SoundSlot *g = (struct SoundSlot *)(sound_slots_base + (emitter->s[0] << 7));
        if (g->owner == emitter->owner && g->state != 0) {
            sound_set_volume(emitter->s[0], volume);
            *(vu0_q *)&((LineSoundEmitterUpdateSoundSlotsBase *)(sound_slots_base + (emitter->s[0] << 7)))->unk_E0 = nearest;
        }
    }
    if (emitter->s[1] != -1) {
        struct SoundSlot *g = (struct SoundSlot *)(sound_slots_base + (emitter->s[1] << 7));
        if (g->owner == emitter->owner && g->state != 0) {
            sound_set_volume(emitter->s[1], volume);
            *(vu0_q *)&((LineSoundEmitterUpdateSoundSlotsBase *)(sound_slots_base + (emitter->s[1] << 7)))->unk_E0 = emitter->start;
        }
    }
    if (emitter->s[2] != -1) {
        struct SoundSlot *g = (struct SoundSlot *)(sound_slots_base + (emitter->s[2] << 7));
        if (g->owner == emitter->owner && g->state != 0) {
            sound_set_volume(emitter->s[2], volume);
            *(vu0_q *)&((LineSoundEmitterUpdateSoundSlotsBase *)(sound_slots_base + (emitter->s[2] << 7)))->unk_E0 = emitter->end;
        }
    }
}
/* localdecomp:end func_L01_004AB3E8 */
