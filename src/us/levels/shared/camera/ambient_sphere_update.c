#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/sound.h"
#include "vu0.h"
#include "structs/camera_types.h"
#include "structs/gameplay_types.h"

extern vu0_q D_L01_001E2A40_003EC940[];
extern struct SoundSlot sound_slots_base_us[];


/* localdecomp:start func_L01_003EC940 */
extern u8 *D_L01_001DFBEC;
extern f32 vec_distance_us(void *, void *);
extern s32 timer_tick_us(void *);
extern s32 rand_below_us(s32);
extern s32 level_sound_play_at_object(s32, s32, void *, s32);
extern void sound_stop_us(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 pad_19[0x7];
} AmbientSphereUpdateDataEntry;


/* Ambient sound emitter update: when the hero is within the emitter's radius and the timer ticks,
 * starts a sound and schedules the next one; beyond radius plus 1, stops it with sound_stop. */
void ambient_sphere_update_us(struct AmbientSphereRecord *self) {
    struct AmbientSphereVars *sub = self->pvars;
    unsigned int flags;
    float distance;
    if (sub->unk_14 == 0) return;
    if (sub->sound_index < 0) return;
    distance = vec_distance_us(D_L01_001E2A40_003EC940, &self->unk_40);
    if (distance < self->unk_0C) {
        struct SoundSlot *slot;
        flags = 0;
        if (((AmbientSphereUpdateDataEntry *)D_L01_001DFBEC)[sub->sound_index].unk_18) flags |= 4;
        slot = (struct SoundSlot *)((char *)sound_slots_base_us + sub->sound * 0x80);
        if (slot->unk_100 == self && slot->state) return;
        if (timer_tick_us(&sub->timer)) {
            sub->sound = level_sound_play_at_object(sub->sound_index, flags, self, 0x400);
            if (sub->unk_08 > 0) sub->timer = (int)((sub->unk_04 + rand_below_us(sub->unk_08 - sub->unk_04)) * 60.0f);
        }
    } else if (self->unk_0C + 1.0f < distance) {
        struct SoundSlot *slot;
        int index = sub->sound;
        if (index != -1) {
            slot = (struct SoundSlot *)((char *)sound_slots_base_us + index * 0x80);
            if (slot->unk_100 == self && slot->state) sound_stop_us(index);
        }
        sub->sound = -1;
    }
}
/* localdecomp:end func_L01_003EC940 */
