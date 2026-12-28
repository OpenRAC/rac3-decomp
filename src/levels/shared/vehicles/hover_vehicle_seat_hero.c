#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/hover_vehicle_seat_hero.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xD0];
    u8 unk_D0;
    u8 padD1[0xB];
    void *unk_DC;
} HoverSoundSlot;
typedef struct {
    u8 pad0[0xC0];
    f32 v270[4];
    u8 padD0[0x58];
    s16 unk_128;
} HoverVehicleSoundMotion;
typedef struct {
    u8 pad0[0x6B0];
    f32 unk_6B0[4];
    u8 pad6C0[0x10];
    HoverVehicleSoundMotion *unk_6D0;
    u8 pad6D4[0x78];
    f32 unk_74C;
    u8 pad750[0x28];
    s32 drive_sound;
    s32 engine_sound;
    s32 idle_sound;
    s32 skid_sound;
    s32 sound_state;
    s16 unk_78C;
    u8 pad78E[2];
    f32 prev_probe_depth[4];
    s16 engine_pitch;
    s16 spin_down_timer;
} HoverVehicleSoundPvars;

/* localdecomp:start func_L09_003CAC70 */
extern struct Hero hero;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");

/* Seats the hero in the vehicle: records it as the ridden vehicle, requests camera mode 0x1D and
   removes his moby's collision. */
void hover_vehicle_seat_hero(u8 *vehicle) {
    struct Hero *hero_data = &hero;

    hero_data->camera_request = 0x1D;
    hero_data->no_firing = 1;
    if (level_current == 0x18) {
        hero_data->look_cam_ready = 1;
    }
    hero_data->body_moby->collision = 0;
    hero_data->vehicle_moby = vehicle;
    hero_data->pickup_instant = 1;
}
/* localdecomp:end func_L09_003CAC70 */

/* localdecomp:start func_L09_003CACB0 */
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

typedef struct {
    /* 0x000 */ u8 pad_00[0x710];
    /* 0x710 */ u16 unk_710;
} HoverVehicleTryMountVars;

typedef struct {
    /* 0x000 */ u8 pad_00[0x1A4];
    /* 0x1A4 */ u32 unk_1A4;
} HoverVehicleSeatHeroX1D52FC;


/* While the hero stands near a usable vehicle, shows the prompt, and on the button press resets
   the vehicle, seats the hero and switches the vehicle to its driven state. */
void hover_vehicle_try_mount(struct Moby *vehicle) {
    s32 message_state;
    f32 dist_sq;
    struct HoverVehicleVars *pvars;
    struct Hero *hero_data;

    dist_sq = vec_distance_squared(&hero.pos, &vehicle->position);
    pvars = vehicle->pvar;
    if (dist_sq < 12.0f) {
        if (frame_counter < 4 || D_L09_001DFBC8 < 4) {
            return;
        }
        hero_data = &hero;
        if (hero_data->state_type != 0x1F
            && pvars->damage.health > 0.0f && hero_data->body_kind == 0 && chunk_fade_tyhrranosis == 0.0f) {
            s32 state = hero_data->state;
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
            if (hero_data->guise_timer == 0) {
                message_slot_show(0, 4, 0x8C2, 1, 0, 0, 0);
                if (((HoverVehicleSeatHeroX1D52FC *)(*(u8 **)LEVEL_ADDRESS(0x1D52FC)))->unk_1A4 & 0x10) {
                    hover_vehicle_reset(vehicle);
                    hero_change_state_tyhrranosis(0x31, 1);
                    hover_vehicle_seat_hero(vehicle);
                    moby_set_state(vehicle, 2, -1);
                    ((HoverVehicleTryMountVars *)vehicle->pvar)->unk_710 |= 4;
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
void hover_vehicle_sounds(struct Moby *vehicle) {
    HoverVehicleSoundPvars *pvars = vehicle->pvar;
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
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->sound_state = 0;
            pvars->engine_sound = -1;
            return;
        }
        if (vehicle->class_byte == 10) {
            moby_play_sound(9, 0, vehicle);
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->drive_sound = -1;
            {
                s32 h = pvars->engine_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->engine_sound = -1;
            {
                s32 h = pvars->idle_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->idle_sound = -1;
            {
                s32 h = pvars->skid_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->skid_sound = -1;
            pvars->sound_state = 2;
            return;
        }
        {
            s32 h = pvars->idle_sound;
            if (!(h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0)) {
                pvars->idle_sound = moby_play_sound(5, 4, vehicle);
            }
        }
        if (timer_tick_short(&pvars->spin_down_timer) == 0) {
            fade = (f32)pvars->spin_down_timer * 0.016666668f;
            pitch = (s32)(fade * (f32)(pvars->engine_pitch + 0x17D)) - 0x17D;
            volume = (s32)(fade * 1024.0f);
            {
                s32 h = pvars->engine_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_set_pitch(h, pitch);
                    sound_set_volume(pvars->engine_sound, volume);
                }
            }
            {
                s32 h = pvars->idle_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_set_volume(h, 0x400 - volume);
                }
            }
            return;
        }
        {
            s32 h = pvars->engine_sound;
            if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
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
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->drive_sound = -1;
            {
                s32 h = pvars->skid_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->skid_sound = -1;
            pvars->sound_state = 1;
            return;
        }
        if (vehicle->class_byte == 10) {
            moby_play_sound(9, 0, vehicle);
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->drive_sound = -1;
            {
                s32 h = pvars->engine_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->engine_sound = -1;
            {
                s32 h = pvars->idle_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->idle_sound = -1;
            {
                s32 h = pvars->skid_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->skid_sound = -1;
            pvars->sound_state = 2;
            return;
        }
        {
            s32 h = pvars->idle_sound;
            if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                sound_stop(h);
            }
        }
        pvars->idle_sound = -1;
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
                s32 h = pvars->drive_sound;
                if (!(h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0)) {
                    pvars->drive_sound = moby_play_sound(7, 4, vehicle);
                }
            }
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_set_pitch(h, volume);
                    sound_set_volume(pvars->drive_sound, 400);
                }
            }
        } else {
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->drive_sound = -1;
        }
        speed = vec_length(pvars->unk_6D0->v270);
        {
            s32 h = pvars->engine_sound;
            if (!(h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0)) {
                pvars->engine_sound = moby_play_sound(6, 4, vehicle);
            }
        }
        if (pvars->unk_6D0->unk_128 == 0) {
            pvars->engine_pitch = (s32)(speed * 3429.0f) - 0x17D;
        }
        {
            s32 h = pvars->engine_sound;
            if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                sound_set_pitch(h, pvars->engine_pitch);
            }
        }
        dir_from_angles(heading, 1.0f, angle_add(vehicle->rotation.z, pvars->unk_74C), 0.0f);
        vec_set_length(travel_dir, pvars->unk_6D0->v270, 1.0f);
        alignment = __builtin_fabsf(vec3_dot(heading, travel_dir));
        if (speed > 0.1f && pvars->unk_6D0->unk_128 == 0 && alignment < 0.5f) {
            {
                s32 h = pvars->skid_sound;
                if (!(h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0)) {
                    s32 n = moby_play_sound(8, 4, vehicle);
                    pvars->skid_sound = n;
                    if (n != -1 && ((HoverSoundSlot *)(sound_slots_base + (n << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (n << 7)))->unk_D0 != 0) {
                        sound_set_pitch(n, -0x3F8);
                    }
                }
            }
        } else {
            {
                s32 h = pvars->skid_sound;
                if (h != -1 && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_DC == vehicle && ((HoverSoundSlot *)(sound_slots_base + (h << 7)))->unk_D0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->skid_sound = -1;
        }
        for (i = 0; i < 4; i++) {
            if (__builtin_fabsf(pvars->unk_6B0[i] - pvars->prev_probe_depth[i]) > 0.25f) {
                moby_play_sound(1, 0, vehicle);
                break;
            }
        }
        *(vu0_q *)pvars->prev_probe_depth = *(vu0_q *)pvars->unk_6B0;
        return;
    }
    if (pvars->sound_state == 2) {
        if (vehicle->class_byte != 10 && vehicle->class_byte != 7 && vehicle->class_byte != 8) {
            pvars->sound_state = 1;
        }
    }
}
/* localdecomp:end func_L09_003CAE68 */
