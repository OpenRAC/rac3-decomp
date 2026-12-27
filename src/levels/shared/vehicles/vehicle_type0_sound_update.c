#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L39_00531668 */

typedef struct {
    u8 pad0[0xD0];
    u8 unk_D0;
    u8 padD1[0xB];
    void *unk_DC;
} VehicleSoundSlot;

typedef struct {
    u8 pad0[0x270];
    f32 unk_270[4];
    u8 pad280[0x80];
    u8 airborne;
} VehicleType0Body;

typedef struct {
    u8 pad0[0x6B0];
    f32 unk_6B0[4];
    u8 pad6C0[0x10];
    VehicleType0Body *unk_6D0;
    u8 pad6D4[0x78];
    f32 unk_74C;
    u8 pad750[0x28];
    s32 sound_slot;
    s32 sound_slot2;
    s32 sound_slot3;
    s32 sound_slot4;
    s32 sound_state;
    s16 unk_78C;
    u8 pad78E[2];
    f32 unk_790[4];
    s16 unk_7A0;
    s16 timer;
} VehicleType0Vars;


extern u8 mp_sound_state[];
extern s32 vehicle_has_local_driver(s32 a0);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern void sound_set_pitch_mp(s32, s32);
extern void sound_set_volume_mp(s32, s32);
extern s32 timer_tick_short(s16 *);
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);

/* Runs the vehicle's sounds as a three-state machine (unoccupied, driven, wrecked): engine,
   boost, skid and suspension-bump sounds, with pitch and volume following speed and the start
   and stop fades. */
void vehicle_type0_sound_update(struct Moby *moby) {
    VehicleType0Vars *pvars = moby->pvar;
    s32 pitch;
    s32 volume;
    f32 fade;
    f32 speed;
    f32 forward_dot;
    f32 heading[4] __attribute__((aligned(16)));
    f32 move_dir[4] __attribute__((aligned(16)));
    s32 i;

    if (pvars->sound_state == 1) {
        if (vehicle_has_local_driver((s32)moby)) {
            moby_play_sound_mp(4, 0, moby);
            {
                s32 sound_slot = pvars->sound_slot2;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_state = 0;
            pvars->sound_slot2 = -1;
            return;
        }
        if (moby->class_byte == 10) {
            moby_play_sound_mp(9, 0, moby);
            {
                s32 sound_slot = pvars->sound_slot;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot = -1;
            {
                s32 sound_slot = pvars->sound_slot2;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot2 = -1;
            {
                s32 sound_slot = pvars->sound_slot3;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot3 = -1;
            {
                s32 sound_slot = pvars->sound_slot4;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot4 = -1;
            pvars->sound_state = 2;
            return;
        }
        {
            s32 sound_slot = pvars->sound_slot3;
            if (!(sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0)) {
                pvars->sound_slot3 = moby_play_sound_mp(5, 4, moby);
            }
        }
        if (timer_tick_short(&pvars->timer) == 0) {
            fade = (f32)pvars->timer * 0.016666668f;
            pitch = (s32)(fade * (f32)(pvars->unk_7A0 + 0x17D)) - 0x17D;
            volume = (s32)(fade * 1024.0f);
            {
                s32 sound_slot = pvars->sound_slot2;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_set_pitch_mp(sound_slot, pitch);
                    sound_set_volume_mp(pvars->sound_slot2, volume);
                }
            }
            {
                s32 sound_slot = pvars->sound_slot3;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_set_volume_mp(sound_slot, 0x400 - volume);
                }
            }
            return;
        }
        {
            s32 sound_slot = pvars->sound_slot2;
            if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                sound_stop_mp(sound_slot);
            }
        }
        pvars->sound_slot2 = -1;
        return;
    }
    if (pvars->sound_state == 0) {
        if (vehicle_has_local_driver((s32)moby) == 0) {
            pvars->timer = 0x3C;
            {
                s32 sound_slot = pvars->sound_slot;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot = -1;
            {
                s32 sound_slot = pvars->sound_slot4;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot4 = -1;
            pvars->sound_state = 1;
            return;
        }
        if (moby->class_byte == 10) {
            moby_play_sound_mp(9, 0, moby);
            {
                s32 sound_slot = pvars->sound_slot;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot = -1;
            {
                s32 sound_slot = pvars->sound_slot2;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot2 = -1;
            {
                s32 sound_slot = pvars->sound_slot3;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot3 = -1;
            {
                s32 sound_slot = pvars->sound_slot4;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot4 = -1;
            pvars->sound_state = 2;
            return;
        }
        {
            s32 sound_slot = pvars->sound_slot3;
            if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                sound_stop_mp(sound_slot);
            }
        }
        pvars->sound_slot3 = -1;
        if (pvars->unk_78C > 20) {
            pvars->unk_78C = 20;
        }
        if (pvars->unk_78C < 0) {
            pvars->unk_78C = 0;
        }
        fade = (f32)pvars->unk_78C * 0.05f;
        fade = fade * fade;
        if (pvars->unk_78C != 0) {
            volume = (s32)(fade * 1016.0f) - 0xFE;
            {
                s32 sound_slot = pvars->sound_slot;
                if (!(sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0)) {
                    pvars->sound_slot = moby_play_sound_mp(7, 4, moby);
                }
            }
            {
                s32 sound_slot = pvars->sound_slot;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_set_pitch_mp(sound_slot, volume);
                    sound_set_volume_mp(pvars->sound_slot, 400);
                }
            }
        } else {
            {
                s32 sound_slot = pvars->sound_slot;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        speed = vec_length(pvars->unk_6D0->unk_270);
        {
            s32 sound_slot = pvars->sound_slot2;
            if (!(sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0)) {
                pvars->sound_slot2 = moby_play_sound_mp(6, 4, moby);
            }
        }
        if (pvars->unk_6D0->airborne == 0) {
            pvars->unk_7A0 = (s32)(speed * 3429.0f) - 0x17D;
        }
        {
            s32 sound_slot = pvars->sound_slot2;
            if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                sound_set_pitch_mp(sound_slot, pvars->unk_7A0);
            }
        }
        dir_from_angles(heading, 1.0f, angle_add(moby->rotation.z, pvars->unk_74C), 0.0f);
        vec_set_length(move_dir, pvars->unk_6D0->unk_270, 1.0f);
        forward_dot = __builtin_fabsf(vec3_dot(heading, move_dir));
        if (speed > 0.1f && pvars->unk_6D0->airborne == 0 && forward_dot < 0.5f) {
            {
                s32 sound_slot = pvars->sound_slot4;
                if (!(sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0)) {
                    s32 new_slot = moby_play_sound_mp(8, 4, moby);
                    pvars->sound_slot4 = new_slot;
                    if (new_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (new_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (new_slot << 7)))->unk_D0 != 0) {
                        sound_set_pitch_mp(new_slot, -0x3F8);
                    }
                }
            }
        } else {
            {
                s32 sound_slot = pvars->sound_slot4;
                if (sound_slot != -1 && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_DC == moby && ((VehicleSoundSlot *)(mp_sound_state + (sound_slot << 7)))->unk_D0 != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot4 = -1;
        }
        for (i = 0; i < 4; i++) {
            if (__builtin_fabsf(pvars->unk_6B0[i] - pvars->unk_790[i]) > 0.25f) {
                moby_play_sound_mp(1, 0, moby);
                break;
            }
        }
        *(vu0_q *)pvars->unk_790 = *(vu0_q *)pvars->unk_6B0;
        return;
    }
    if (pvars->sound_state == 2) {
        if (moby->class_byte != 10 && moby->class_byte != 7 && moby->class_byte != 8) {
            pvars->sound_state = 1;
        }
    }
}
/* localdecomp:end func_L39_00531668 */
