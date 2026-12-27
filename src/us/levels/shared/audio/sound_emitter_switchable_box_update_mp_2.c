#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_audio_records.h"
#include "structs/sound.h"
#include "common.h"
#include "vu0.h"
extern u8 mp_sound_state_us[];
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern s32 sound_set_volume_mp(u32, s32);
#include "vu0.h"
#include "structs/camera_types.h"
#include "structs/audio_types.h"
extern s32 rand_below_mp_us(s32);
extern void sound_stop_mp(s32);

/* localdecomp:start func_L39_00574998 */


extern s32 mp_level_sound_defs_us;
extern vu0_v4 view_camera_mp_us[];
extern u8 mp_sound_slot_positions_us[];
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 vec_length_us(void *);
extern s32 timer_tick_us(void *);


/* Like the falloff box emitter `sound_emitter_box_update_mp`, but it can switch between four
   sounds: when a new one is requested, both slots are stopped before playing on with it. */
void sound_emitter_switchable_box_update_mp_us(struct SoundEmitterSwitchableRecord *self)
{
    AmbientBoxSwitchVars *sub = self->pvars;
    vu0_v4 d;
    vu0_v4 v;
    vu0_v4 w;
    SwitchBoxSoundDef *ent;
    s32 inside;
    s32 flags;
    f32 scale;
    f32 len;
    s32 a;
    s32 b;

    if (sub->id_index2 != -1) {
        {
            s32 idx = sub->sound;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop_mp(idx);
            }
        }
        sub->sound = -1;
        {
            s32 idx = sub->sound2;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop_mp(idx);
            }
        }
        sub->id_index = sub->id_index2;
        sub->sound2 = -1;
        sub->id_index2 = -1;
    }
    vec_sub_ba(&d, view_camera_mp_us, &self->unk_40);
    d.w = 0;
    inside = 1;
    vec_rotate_by_matrix_us(&v, &d, &self->unk_50);
    if (v.x > 1.0f) {
        v.x = 1.0f;
        inside = 0;
    }
    if (v.x < -1.0f) {
        v.x = -1.0f;
        inside = 0;
    }
    if (v.y > 1.0f) {
        v.y = 1.0f;
        inside = 0;
    } else if (v.y < -1.0f) {
        v.y = -1.0f;
        inside = 0;
    }
    if (v.z > 1.0f) {
        v.z = 1.0f;
        inside = 0;
    } else if (v.z < -1.0f) {
        v.z = -1.0f;
        inside = 0;
    }
    ent = (SwitchBoxSoundDef *)(sub->ids[sub->id_index] * 32 + mp_level_sound_defs_us);
    flags = 0;
    if (ent->flags) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = sub->sound;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop_mp(idx);
            }
        }
        sub->sound = -1;
        {
            s32 idx = sub->sound2;
            struct SoundSlot *slot;

            if (idx == -1 || (slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7)), slot->unk_100 != self) || slot->state == 0) {
                if (timer_tick_us(&sub->delay_timer)) {
                    sub->sound2 = sound_play_at_object_mp(sub->ids[sub->id_index], flags | 0x110, self, 0x400);
                    if (sub->max_delay > 0) {
                        sub->delay_timer = (s32)((sub->min_delay + rand_below_mp_us(sub->max_delay - sub->min_delay)) * 60.0f);
                    }
                }
            }
        }
        return;
    }
    scale = 1.0f;
    vec_rotate_by_matrix_us(&v, &v, &self->unk_10);
    vec_add_ba(&v, &v, &self->unk_40);
    vec_sub_ab(&w, view_camera_mp_us, &v);
    len = vec_length_us(&w);
    if (ent->far_distance < len) {
        {
            s32 idx = sub->sound;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop_mp(idx);
            }
        }
        sub->sound = -1;
        {
            s32 idx = sub->sound2;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop_mp(idx);
            }
        }
        sub->sound2 = -1;
    } else {
        scale = len * (scale / (ent->far_distance - ent->near_distance));
    }
    if (scale < 0.2f) {
        f32 t = (0.2f - scale) * 5.0f;
        f32 u = 1.0f - t;
        f32 k = ent->volume / sqrt_asm(t * t + u * u);

        b = t * k;
        a = u * k;
        {
            s32 idx = sub->sound2;
            struct SoundSlot *slot;

            if (idx == -1 || (slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7)), slot->unk_100 != self) || slot->state == 0) {
                sub->sound2 = sound_play_at_object_mp(sub->ids[sub->id_index], flags | 0x110, self, 0x400);
            }
        }
        sound_set_volume_mp(sub->sound2, b);
    } else {
        {
            s32 idx = sub->sound2;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7));
                if (slot->unk_100 == self && slot->state) {
                    sound_stop_mp(idx);
                    sub->sound2 = -1;
                }
            }
        }
        a = ent->volume * (1.0f - scale);
    }
    {
        s32 idx = sub->sound;
        struct SoundSlot *slot;

        if (idx == -1 || (slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7)), slot->unk_100 != self) || slot->state == 0) {
            if (a > 0) sub->sound = sound_play_at_object_mp(sub->ids[sub->id_index], flags | 0x10, self, 0x400);
        }
    }
    if (sub->sound != -1) {
        ((MpSoundSlotPositionEntry *)mp_sound_slot_positions_us)[sub->sound].unk_00 = *(vu0_q *)&v;
    }
    sound_set_volume_mp(sub->sound, a);
}
/* localdecomp:end func_L39_00574998 */
