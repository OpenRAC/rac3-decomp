#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_audio_records.h"
#include "structs/sound.h"
#include "structs/globals_audio.h"

/* localdecomp:start func_L39_00574800 */
#include "vu0.h"
extern u8 view_camera_mp_us[];
extern struct MpLevelSoundDefs *mp_level_sound_defs_us;
extern u8 mp_sound_state_us[];
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 timer_tick_us(void *);
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern s32 rand_below_mp_us(s32);
extern void sound_stop_mp(s32);

/* Manages a looping sound for a moby: when the player position is within the moby's local unit box
 * it starts or refreshes the sound slot with randomized timing, otherwise it stops the sound and
 * clears the slot. */
void sound_emitter_inside_box_update_mp_us(struct SoundEmitterInsideRecord *self) {
    struct SoundEmitterInsideVars *sub = self->pvars;
    vu0_v4 d;
    vu0_v4 l;
    s32 flags = 0x19;
    struct SoundSlot *slot;

    vec_sub_ab(&d, view_camera_mp_us, &self->unk_40);
    d.w = 0.0f;
    vec_rotate_by_matrix_us(&l, &d, &self->unk_50);
    if (fabs_asm(l.x) <= 1.0f && fabs_asm(l.y) <= 1.0f && fabs_asm(l.z) <= 1.0f) {
        if (mp_level_sound_defs_us[sub->unk_00].flags) flags |= 4;
        slot = mp_sound_state_us + (sub->sound << 7);
        if (slot->unk_100 != self || !slot->state) {
            if (timer_tick_us(&sub->timer)) {
                sub->sound = sound_play_at_object_mp(sub->unk_00, flags, self, 0x400);
                if (sub->unk_08 > 0) {
                    sub->timer = (s32)((sub->unk_04 + rand_below_mp_us(sub->unk_08 - sub->unk_04)) * 60.0f);
                }
            } else {
                sub->sound = -1;
            }
        } else {
            slot->flags = flags;
        }
    } else {
        s32 index = sub->sound;
        if (index != -1) {
            struct SoundSlot *slot2 = mp_sound_state_us + (index << 7);
            if (slot2->unk_100 == self && slot2->state) sound_stop_mp(index);
        }
        sub->sound = -1;
    }
}
/* localdecomp:end func_L39_00574800 */
