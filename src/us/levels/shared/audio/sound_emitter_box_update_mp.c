#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_audio_records.h"
#include "structs/sound.h"
#include "structs/audio_types.h"

/* localdecomp:start func_L39_005730B8 */
#include "vu0.h"

typedef struct SoundEmitterBoxUpdateBoxSoundDef {
    f32 near_distance;
    f32 far_distance;
    u8 pad8[4];
    s32 volume;
    u8 pad10[8];
    u8 flags;
    u8 pad19[7];
} SoundEmitterBoxUpdateBoxSoundDef;

extern s32 mp_level_sound_defs_us;
extern u8 view_camera_mp_us[];
extern u8 mp_sound_state_us[];
extern u8 mp_sound_slot_positions_us[];
extern f32 vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 vec_length_us(void *);
extern s32 timer_tick_us(void *);
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern void sound_stop_mp(s32);
extern s32 sound_set_volume_mp(u32, s32);
extern s32 rand_below_mp_us(s32);


/* Update of a box-shaped sound emitter with falloff. With the listener inside, it plays the sound
   without a position; outside, it places the sound at the nearest point of the box and fades it
   with distance, crossfading between the two near the edge and stopping beyond the far distance.
   */
void sound_emitter_box_update_mp_us(struct SoundEmitterBoxRecord *self) {
    struct SoundEmitterBoxVars *sub = self->pvars;
    vu0_v4 d;
    vu0_v4 v;
    vu0_v4 w;
    SoundEmitterBoxUpdateBoxSoundDef *ent;
    s32 inside;
    s32 flags;
    f32 scale;
    f32 len;
    s32 a;
    s32 b;

    if (sub->unk_18 == 0) return;
    if (sub->unk_00 == -1) return;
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
    ent = (SoundEmitterBoxUpdateBoxSoundDef *)(sub->unk_00 * 32 + mp_level_sound_defs_us);
    flags = 0;
    if (ent->flags) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = sub->unk_10;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop_mp(idx);
            }
        }
        sub->unk_10 = -1;
        {
            s32 idx = sub->sound;
            struct SoundSlot *slot;

            if (idx == -1 || (slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7)), slot->unk_100 != self) || slot->state == 0) {
                if (timer_tick_us(&sub->timer)) {
                    sub->sound = sound_play_at_object_mp(sub->unk_00, flags | 0x110, self, 0x400);
                    if (sub->unk_08 > 0) {
                        sub->timer = (s32)((sub->unk_04 + rand_below_mp_us(sub->unk_08 - sub->unk_04)) * 60.0f);
                    }
                }
            } else {
                sound_set_volume_mp(idx, ent->volume);
            }
        }
        return;
    }
    scale = 1.0f;
    vec_rotate_by_matrix_us(&v, &v, &self->unk_10);
    vec_add_ba(&v, &v, &self->unk_40);
    vec_sub_ba(&w, view_camera_mp_us, &v);
    len = vec_length_us(&w);
    if (ent->far_distance < len) {
        {
            s32 idx = sub->unk_10;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop_mp(idx);
            }
        }
        sub->unk_10 = -1;
        {
            s32 idx = sub->sound;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop_mp(idx);
            }
        }
        sub->sound = -1;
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
            s32 idx = sub->sound;
            struct SoundSlot *slot;

            if (idx == -1 || (slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7)), slot->unk_100 != self) || slot->state == 0) {
                sub->sound = sound_play_at_object_mp(sub->unk_00, flags | 0x110, self, 0x400);
            }
        }
        sound_set_volume_mp(sub->sound, b);
    } else {
        {
            s32 idx = sub->sound;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7));
                if (slot->unk_100 == self && slot->state) {
                    sound_stop_mp(idx);
                    sub->sound = -1;
                }
            }
        }
        a = ent->volume * (1.0f - scale);
    }
    {
        s32 idx = sub->unk_10;
        struct SoundSlot *slot;

        if (idx == -1 || (slot = (struct SoundSlot *)(mp_sound_state_us + (idx << 7)), slot->unk_100 != self) || slot->state == 0) {
            if (a > 0) sub->unk_10 = sound_play_at_object_mp(sub->unk_00, flags | 0x10, self, 0x400);
        }
    }
    if (sub->unk_10 != -1) {
        ((MpSoundSlotPositionEntry *)mp_sound_slot_positions_us)[sub->unk_10].unk_00 = *(vu0_q *)&v;
    }
    sound_set_volume_mp(sub->unk_10, a);
}
/* localdecomp:end func_L39_005730B8 */
