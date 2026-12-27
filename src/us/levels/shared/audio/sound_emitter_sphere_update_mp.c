#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_audio_records.h"
#include "structs/sound.h"
#include "structs/globals_audio.h"


/* localdecomp:start func_L39_00572F30 */
extern u8 view_camera_mp_us[];
extern struct MpLevelSoundDefs *mp_level_sound_defs_us;
extern u8 mp_sound_state_us[];
extern f32 vec_distance_us(void *, void *);
extern s32 timer_tick_us(void *);
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern s32 rand_below_mp_us(s32);
extern void sound_stop_mp(s32);

/* Ambient sound emitter update: when the hero is within the emitter's radius and the timer ticks,
 * starts a sound via `sound_play_at_object_mp` and schedules the next play; beyond radius plus 1, stops it. */
void sound_emitter_sphere_update_mp_us(struct SoundEmitterSphereRecord *self) {
    struct SoundEmitterSphereVars *sub = self->pvars;
    f32 distance;
    s32 flags;
    struct SoundSlot *slot;
    s32 four = 4;
    if (sub->unk_14 == 0) return;
    if (sub->unk_00 < 0) return;
    distance = vec_distance_us(view_camera_mp_us, &self->unk_40);
    if (distance < self->unk_0C) {
        flags = 0;
        if (mp_level_sound_defs_us[sub->unk_00].flags) flags |= 4;
        slot = mp_sound_state_us + (sub->slot_index << 7);
        if (slot->unk_100 == self && slot->state) return;
        if (timer_tick_us(&sub->timer)) {
            sub->slot_index = sound_play_at_object_mp(sub->unk_00, flags, self, 0x400);
            if (sub->unk_08 > 0) {
                sub->timer = (s32)((sub->unk_04 + rand_below_mp_us(sub->unk_08 - sub->unk_04)) * 60.0f);
            }
        }
    } else if (self->unk_0C + 1.0f < distance) {
        s32 index = sub->slot_index;
        if (index != -1) {
            struct SoundSlot *slot2 = mp_sound_state_us + (index << 7);
            if (slot2->unk_100 == self && slot2->state) sound_stop_mp(index);
        }
        sub->slot_index = -1;
    }
}
/* localdecomp:end func_L39_00572F30 */
