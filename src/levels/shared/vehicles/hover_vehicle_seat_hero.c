#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/hover_vehicle_seat_hero.h"

typedef int Q_003CAE68 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    void *pDC;
} HoverSoundSlot;
typedef struct {
    u8 pad0[0xC0];
    f32 v270[4];
    u8 padD0[0x58];
    s16 h128;
} HoverVehicleSoundMotion;
typedef struct {
    u8 pad0[0x6B0];
    f32 f6B0[4];
    u8 pad6C0[0x10];
    HoverVehicleSoundMotion *p6D0;
    u8 pad6D4[0x78];
    f32 f74C;
    u8 pad750[0x28];
    s32 drive_sound;
    s32 engine_sound;
    s32 idle_sound;
    s32 skid_sound;
    s32 sound_state;
    s16 h78C;
    u8 pad78E[2];
    f32 prev_probe_depth[4];
    s16 engine_pitch;
    s16 spin_down_timer;
} HoverVehicleSoundPvars;
typedef struct {
    u8 pad0[0x68];
    HoverVehicleSoundPvars *sub;
    u8 pad6C[0x50];
    u8 bBC;
    u8 padBD[0x3B];
    f32 fF8;
} HoverVehicleSoundMoby;

/* localdecomp:start func_L09_003CAC70 */
extern u8 hero[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");

/* Seats the hero in the vehicle: records it as the ridden vehicle, requests camera mode 0x1D and
   removes his moby's collision. */
void hover_vehicle_seat_hero(u8 *vehicle) {
    u8 *hero_data = hero;

    *(s32 *)(hero_data + 0x280C) = 0x1D;
    hero_data[0x25ED] = 1;
    if (level_current == 0x18) {
        hero_data[0x25E5] = 1;
    }
    *(s32 *)(*(u8 **)(hero_data + 0x25C0) + 0x98) = 0;
    *(u8 **)(hero_data + 0x19E0) = vehicle;
    hero_data[0x25F3] = 1;
}
/* localdecomp:end func_L09_003CAC70 */

/* localdecomp:start func_L09_003CACB0 */
extern u8 hero[];
extern s32 frame_counter;
extern s32 D_L09_001DFBC8;
extern f32 chunk_fade_tyhrranosis;
__asm__(".extern D_L09_001DFBC0, 16");
__asm__(".extern D_L09_001DFBC8, 16");
__asm__(".extern D_L09_001DF9D0, 16");
extern s32 message_slot0_owner[];
extern s32 game_mode_current[];
extern s32 game_mode_current_003CACB0;
extern s32 game_mode_requested;
extern f32 vec_distance_squared(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hover_vehicle_reset(u8 *);
extern void hero_change_state_tyhrranosis(s32, s32);
extern void hover_vehicle_seat_hero(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* While the hero stands near a usable vehicle, shows the prompt, and on the button press resets
   the vehicle, seats the hero and switches the vehicle to its driven state. */
void hover_vehicle_try_mount(u8 *vehicle) {
    s32 message_state;
    f32 dist_sq;
    u8 *pvars;
    u8 *hero_data;

    dist_sq = vec_distance_squared(hero + 0x80, vehicle + 0x10);
    pvars = *(u8 **)(vehicle + 0x68);
    if (dist_sq < 12.0f) {
        if (frame_counter < 4 || D_L09_001DFBC8 < 4) {
            return;
        }
        hero_data = hero;
        if (*(s32 *)(hero_data + 0x25CC) != 0x1F
            && *(f32 *)(pvars + 0x30) > 0.0f && hero_data[0x25E4] == 0 && chunk_fade_tyhrranosis == 0.0f) {
            s32 state = *(s32 *)(hero_data + 0x25C4);
            if (state == 0x1D || state == 0x74 || state == 1) {
                return;
            }
            if (message_slot0_owner[0] != 4) {
                if (message_slot0_owner[0] != 0) {
                    return;
                }
                message_state = game_mode_current[0];
            } else {
                message_state = game_mode_current_003CACB0;
            }
            if (message_state == 2 || game_mode_requested == 2) {
                return;
            }
            if (*(s16 *)(hero_data + 0x288C) == 0) {
                message_slot_show(0, 4, 0x8C2, 1, 0, 0, 0);
                if (*(u32 *)(*(u8 **)0x1D52FC + 0x1A4) & 0x10) {
                    hover_vehicle_reset(vehicle);
                    hero_change_state_tyhrranosis(0x31, 1);
                    hover_vehicle_seat_hero(vehicle);
                    moby_set_state(vehicle, 2, -1);
                    *(u16 *)(*(u8 **)(vehicle + 0x68) + 0x710) |= 4;
                }
            }
        }
    }
}
/* localdecomp:end func_L09_003CACB0 */

/* localdecomp:start func_L09_003CAE58 */
/* Returns whether the moby is in state 2, which for the hover vehicle means it is being driven. */
s32 hover_vehicle_is_driven(u8 *vehicle) {
    return vehicle[32] == 2;
}
/* localdecomp:end func_L09_003CAE58 */

/* localdecomp:start func_L09_003CAE68 */
extern u8 sound_slots_base[];

extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void sound_set_pitch(s32, s32);
extern void sound_set_volume(s32, s32);
extern s32 timer_tick_short(s16 *);
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);

/* Runs the hover vehicle's looping sounds: parked hum, engine pitched by speed, a second driving
   loop, a sideways-skid loop and suspension thumps, stopping them when it is wrecked. The sound
   state is 0 driven, 1 parked, 2 wrecked. */
void hover_vehicle_sounds(HoverVehicleSoundMoby *vehicle) {
    HoverVehicleSoundPvars *pvars = vehicle->sub;
    s32 pitch;
    s32 volume;
    f32 fade;
    f32 speed;
    f32 alignment;
    f32 heading[4] __attribute__((aligned(16)));
    f32 travel_dir[4] __attribute__((aligned(16)));
    s32 i;

    if (pvars->sound_state == 1) {
        if (hover_vehicle_is_driven((u8 *)vehicle)) {
            moby_play_sound(4, 0, vehicle);
            {
                s32 h = pvars->engine_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->sound_state = 0;
            pvars->engine_sound = -1;
            return;
        }
        if (vehicle->bBC == 10) {
            moby_play_sound(9, 0, vehicle);
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->drive_sound = -1;
            {
                s32 h = pvars->engine_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->engine_sound = -1;
            {
                s32 h = pvars->idle_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->idle_sound = -1;
            {
                s32 h = pvars->skid_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->skid_sound = -1;
            pvars->sound_state = 2;
            return;
        }
        {
            s32 h = pvars->idle_sound;
            if (!(h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0)) {
                pvars->idle_sound = moby_play_sound(5, 4, vehicle);
            }
        }
        if (timer_tick_short(&pvars->spin_down_timer) == 0) {
            fade = (f32)pvars->spin_down_timer * 0.016666668f;
            pitch = (s32)(fade * (f32)(pvars->engine_pitch + 0x17D)) - 0x17D;
            volume = (s32)(fade * 1024.0f);
            {
                s32 h = pvars->engine_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_set_pitch(h, pitch);
                    sound_set_volume(pvars->engine_sound, volume);
                }
            }
            {
                s32 h = pvars->idle_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_set_volume(h, 0x400 - volume);
                }
            }
            return;
        }
        {
            s32 h = pvars->engine_sound;
            if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                sound_stop(h);
            }
        }
        pvars->engine_sound = -1;
        return;
    }
    if (pvars->sound_state == 0) {
        if (hover_vehicle_is_driven((u8 *)vehicle) == 0) {
            pvars->spin_down_timer = 0x3C;
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->drive_sound = -1;
            {
                s32 h = pvars->skid_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->skid_sound = -1;
            pvars->sound_state = 1;
            return;
        }
        if (vehicle->bBC == 10) {
            moby_play_sound(9, 0, vehicle);
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->drive_sound = -1;
            {
                s32 h = pvars->engine_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->engine_sound = -1;
            {
                s32 h = pvars->idle_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->idle_sound = -1;
            {
                s32 h = pvars->skid_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->skid_sound = -1;
            pvars->sound_state = 2;
            return;
        }
        {
            s32 h = pvars->idle_sound;
            if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                sound_stop(h);
            }
        }
        pvars->idle_sound = -1;
        if (pvars->h78C > 20) {
            pvars->h78C = 20;
        }
        if (pvars->h78C < 0) {
            pvars->h78C = 0;
        }
        fade = (f32)pvars->h78C * 0.05f;
        fade = fade * fade;
        if (pvars->h78C != 0) {
            volume = (s32)(fade * 1016.0f) - 0xFE;
            {
                s32 h = pvars->drive_sound;
                if (!(h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0)) {
                    pvars->drive_sound = moby_play_sound(7, 4, vehicle);
                }
            }
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_set_pitch(h, volume);
                    sound_set_volume(pvars->drive_sound, 400);
                }
            }
        } else {
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->drive_sound = -1;
        }
        speed = vec_length(pvars->p6D0->v270);
        {
            s32 h = pvars->engine_sound;
            if (!(h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0)) {
                pvars->engine_sound = moby_play_sound(6, 4, vehicle);
            }
        }
        if (pvars->p6D0->h128 == 0) {
            pvars->engine_pitch = (s32)(speed * 3429.0f) - 0x17D;
        }
        {
            s32 h = pvars->engine_sound;
            if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                sound_set_pitch(h, pvars->engine_pitch);
            }
        }
        dir_from_angles(heading, 1.0f, angle_add(vehicle->fF8, pvars->f74C), 0.0f);
        vec_set_length(travel_dir, pvars->p6D0->v270, 1.0f);
        alignment = __builtin_fabsf(vec3_dot(heading, travel_dir));
        if (speed > 0.1f && pvars->p6D0->h128 == 0 && alignment < 0.5f) {
            {
                s32 h = pvars->skid_sound;
                if (!(h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0)) {
                    s32 n = moby_play_sound(8, 4, vehicle);
                    pvars->skid_sound = n;
                    if (n != -1 && ((HoverSoundSlot *)(sound_slots_base + (n << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (n << 7)))->bD0 != 0) {
                        sound_set_pitch(n, -0x3F8);
                    }
                }
            }
        } else {
            {
                s32 h = pvars->skid_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->pDC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->skid_sound = -1;
        }
        for (i = 0; i < 4; i++) {
            if (__builtin_fabsf(pvars->f6B0[i] - pvars->prev_probe_depth[i]) > 0.25f) {
                moby_play_sound(1, 0, vehicle);
                break;
            }
        }
        *(Q_003CAE68 *)pvars->prev_probe_depth = *(Q_003CAE68 *)pvars->f6B0;
        return;
    }
    if (pvars->sound_state == 2) {
        if (vehicle->bBC != 10 && vehicle->bBC != 7 && vehicle->bBC != 8) {
            pvars->sound_state = 1;
        }
    }
}
/* localdecomp:end func_L09_003CAE68 */
