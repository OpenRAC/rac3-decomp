#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/audio/sound_emitter_switchable_box_update_mp.h"
#include "structs/shared_audio_records.h"
#include "structs/sound.h"
#include "structs/globals_audio.h"
#include "structs/audio_types.h"

/* localdecomp:start func_L39_00574F20 */
#include "vu0.h"

typedef struct {
    u32 x : 10;
    u32 y : 10;
    u32 z : 10;
} SoundVolumeGridSize;

typedef struct {
    SoundVolumeGridSize size;
    u8 *data;
    u8 pad8[8];
} SoundVolumeGrid;


extern u8 view_camera_mp[];
extern struct MpLevelSoundDefs *mp_level_sound_defs_00574F20;
extern SoundVolumeGrid *sound_volume_grids_mp;
extern u8 mp_sound_state[];
extern vu0_v4 sound_volume_grid_offset_mp __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B7B0, 4");
extern f32 sound_volume_grid_scale_mp;
__asm__(".extern D_L39_0024B7A0, 4");
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern s32 sound_set_volume_mp(u32, s32);
extern f32 lerp_float(f32, f32, f32);
extern f32 bilerp_corners(f32 *, f32, f32);

/* Update of a box sound emitter whose volume comes from a 3D grid of bytes: while the listener
   is inside, samples the grid at its position with trilinear interpolation and sets the sound to
   that volume. */
void sound_emitter_grid_update_mp(struct SoundEmitterGridRecord *emitter) {
    vu0_v4 to_listener;
    vu0_v4 local;
    f32 corners[4];
    vu0_v4 t;
    struct SoundEmitterGridVars *pvars;
    SoundVolumeGrid *grid;
    s32 flags;
    struct SoundSlot *slot;
    s32 x, y, z;
    s32 x1, y1, z1;
    f32 fx, fy, fz;
    f32 near_layer, far_layer;
    s32 volume;

    pvars = emitter->pvars;
    vec_sub_ab(&to_listener, view_camera_mp, &emitter->unk_40);
    to_listener.w = 0.0f;
    vec_rotate_by_matrix(&local, &to_listener, &emitter->unk_50);
    flags = 0x19;
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        if (mp_level_sound_defs_00574F20[pvars->unk_04].flags) flags = 0x1D;
        slot = (struct SoundSlot *)(mp_sound_state + (pvars->unk_14 << 7));
        if (slot->unk_100 != emitter || slot->state == 0) {
            pvars->unk_14 = sound_play_at_object_mp(pvars->unk_04, flags, emitter, 0x400);
        }
        grid = &sound_volume_grids_mp[pvars->sound_volume_grid_index];
        vec_scale(&t, &local, 0.5f);
        vec_add_ab(&t, &t, &sound_volume_grid_offset_mp);
        vec_scale(&local, &t, (f32)grid->size.x);
        fz = local.z;
        z = fz;
        fy = local.y;
        y = fy;
        fx = local.x;
        x = fx;
        fx -= (f32)x;
        fy -= (f32)y;
        fz -= (f32)z;
        {
            s32 px = x;
            s32 py = y;
            s32 pz = z;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[0] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        x1 = x + 1;
        {
            s32 px = x1;
            s32 py = y;
            s32 pz = z;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[1] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        y1 = y + 1;
        {
            s32 px = x;
            s32 py = y1;
            s32 pz = z;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[2] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        {
            s32 px = x1;
            s32 py = y1;
            s32 pz = z;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[3] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        near_layer = bilerp_corners(corners, fx, fy);
        z1 = z + 1;
        {
            s32 px = x;
            s32 py = y;
            s32 pz = z1;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[0] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        {
            s32 px = x1;
            s32 py = y;
            s32 pz = z1;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[1] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        {
            s32 px = x;
            s32 py = y1;
            s32 pz = z1;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[2] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        {
            s32 px = x1;
            s32 py = y1;
            s32 pz = z1;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[3] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        far_layer = bilerp_corners(corners, fx, fy);
        volume = (s32)(lerp_float(near_layer, far_layer, fz) * sound_volume_grid_scale_mp);
        sound_set_volume_mp(pvars->unk_14, volume > 0x400 ? 0x400 : volume);
    }
}
/* localdecomp:end func_L39_00574F20 */

/* localdecomp:start func_L39_00575528 */
#include "vu0.h"
extern struct MpLevelSoundDefs *mp_level_sound_defs;
extern s32 timer_tick(void *);
extern s32 rand_below_mp(s32);
extern void sound_stop_mp(s32);

/* Update of a box sound emitter: keeps its sound playing (restarting it after a random delay)
   while the listener is inside the box, and stops it outside. */
void sound_emitter_inside_box_update_mp(struct SoundEmitterInsideRecord *emitter) {
    struct SoundEmitterInsideVars *pvars = emitter->pvars;
    vu0_v4 to_listener;
    vu0_v4 local;
    s32 flags = 0x19;
    struct SoundSlot *sound_slot;

    vec_sub_ab(&to_listener, view_camera_mp, &emitter->unk_40);
    to_listener.w = 0.0f;
    vec_rotate_by_matrix(&local, &to_listener, &emitter->unk_50);
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        if (mp_level_sound_defs[pvars->unk_00].flags) flags |= 4;
        sound_slot = mp_sound_state + (pvars->sound << 7);
        if (sound_slot->unk_100 != emitter || !sound_slot->state) {
            if (timer_tick(&pvars->timer)) {
                pvars->sound = sound_play_at_object_mp(pvars->unk_00, flags, emitter, 0x400);
                if (pvars->unk_08 > 0) {
                    pvars->timer = (s32)((pvars->unk_04 + rand_below_mp(pvars->unk_08 - pvars->unk_04)) * 50.0f);
                }
            } else {
                pvars->sound = -1;
            }
        } else {
            sound_slot->flags = flags;
        }
    } else {
        s32 index = pvars->sound;
        if (index != -1) {
            struct SoundSlot *stop_slot = (struct SoundSlot *)(mp_sound_state + (index << 7));
            if (stop_slot->unk_100 == emitter && stop_slot->state) sound_stop_mp(index);
        }
        pvars->sound = -1;
    }
}
/* localdecomp:end func_L39_00575528 */

/* localdecomp:start func_L39_005756C0 */

typedef struct AmbientBoxSwitchVars {
    s32 sound_ids[4];
    s32 min_delay;
    s32 max_delay;
    s32 delay_timer;
    s32 ambient_slot;
    s32 point_slot;
    s32 current;
    s32 pad28;
    s32 requested;
} AmbientBoxSwitchVars;

extern s32 mp_level_sound_defs_005756C0;
extern vu0_v4 view_camera_mp_005756C0[];
extern u8 mp_sound_slot_positions[];
extern f32 vec_length(void *);


/* Like the falloff box emitter `sound_emitter_box_update_mp`, but it can switch between four sounds: when a
   new one is requested, both slots are stopped before playing on with it. */
void sound_emitter_switchable_box_update_mp(struct SoundEmitterSwitchableRecord *emitter)
{
    AmbientBoxSwitchVars *pvars = emitter->pvars;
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

    if (pvars->requested != -1) {
        {
            s32 idx = pvars->ambient_slot;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state + (idx << 7));
                if (slot->unk_100 == emitter && slot->state) sound_stop_mp(idx);
            }
        }
        pvars->ambient_slot = -1;
        {
            s32 idx = pvars->point_slot;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state + (idx << 7));
                if (slot->unk_100 == emitter && slot->state) sound_stop_mp(idx);
            }
        }
        pvars->current = pvars->requested;
        pvars->point_slot = -1;
        pvars->requested = -1;
    }
    vec_sub_ba(&to_listener, view_camera_mp_005756C0, &emitter->unk_40);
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
    sound_def = (BoxSoundDef *)(pvars->sound_ids[pvars->current] * 32 + mp_level_sound_defs_005756C0);
    flags = 0;
    if (sound_def->flags) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = pvars->ambient_slot;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state + (idx << 7));
                if (slot->unk_100 == emitter && slot->state) sound_stop_mp(idx);
            }
        }
        pvars->ambient_slot = -1;
        {
            s32 idx = pvars->point_slot;
            struct SoundSlot *slot;

            if (idx == -1 || (slot = (struct SoundSlot *)(mp_sound_state + (idx << 7)), slot->unk_100 != emitter) || slot->state == 0) {
                if (timer_tick(&pvars->delay_timer)) {
                    pvars->point_slot = sound_play_at_object_mp(pvars->sound_ids[pvars->current], flags | 0x110, emitter, 0x400);
                    if (pvars->max_delay > 0) {
                        pvars->delay_timer = (s32)((pvars->min_delay + rand_below_mp(pvars->max_delay - pvars->min_delay)) * 50.0f);
                    }
                }
            }
        }
        return;
    }
    falloff = 1.0f;
    vec_rotate_by_matrix(&local, &local, &emitter->unk_10);
    vec_add_ba(&local, &local, &emitter->unk_40);
    vec_sub_ab(&offset, view_camera_mp_005756C0, &local);
    distance = vec_length(&offset);
    if (sound_def->far_distance < distance) {
        {
            s32 idx = pvars->ambient_slot;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state + (idx << 7));
                if (slot->unk_100 == emitter && slot->state) sound_stop_mp(idx);
            }
        }
        pvars->ambient_slot = -1;
        {
            s32 idx = pvars->point_slot;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state + (idx << 7));
                if (slot->unk_100 == emitter && slot->state) sound_stop_mp(idx);
            }
        }
        pvars->point_slot = -1;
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
            s32 idx = pvars->point_slot;
            struct SoundSlot *slot;

            if (idx == -1 || (slot = (struct SoundSlot *)(mp_sound_state + (idx << 7)), slot->unk_100 != emitter) || slot->state == 0) {
                pvars->point_slot = sound_play_at_object_mp(pvars->sound_ids[pvars->current], flags | 0x110, emitter, 0x400);
            }
        }
        sound_set_volume_mp(pvars->point_slot, point_volume);
    } else {
        {
            s32 idx = pvars->point_slot;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(mp_sound_state + (idx << 7));
                if (slot->unk_100 == emitter && slot->state) {
                    sound_stop_mp(idx);
                    pvars->point_slot = -1;
                }
            }
        }
        ambient_volume = sound_def->volume * (1.0f - falloff);
    }
    {
        s32 idx = pvars->ambient_slot;
        struct SoundSlot *slot;

        if (idx == -1 || (slot = (struct SoundSlot *)(mp_sound_state + (idx << 7)), slot->unk_100 != emitter) || slot->state == 0) {
            if (ambient_volume > 0) pvars->ambient_slot = sound_play_at_object_mp(pvars->sound_ids[pvars->current], flags | 0x10, emitter, 0x400);
        }
    }
    if (pvars->ambient_slot != -1) {
        ((MpSoundSlotPositionEntry *)mp_sound_slot_positions)[pvars->ambient_slot].unk_00 = *(vu0_q *)&local;
    }
    sound_set_volume_mp(pvars->ambient_slot, ambient_volume);
}
/* localdecomp:end func_L39_005756C0 */
