#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/hover_vehicle_shake_occupants.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/sound.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/mp_match.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_00546278 */


extern HoverShakeCamera mp_game_cameras[];
extern s32 rumble_start_id(s32, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);

/* Rumbles the pads and shakes the cameras of a vehicle's local occupants and plays the vehicle's
   sound 6. */
void hover_vehicle_shake_occupants(struct Moby *moby) {
    HoverShakePvars *pvars = *(HoverShakePvars **)&moby->pvar;
    HoverShakePlayer *player = pvars->unk_384->player;
    s32 camera_index;

    if (player != 0) {
        if (player->unk_1A14 != 0) {
            rumble_start_id(0x12, player->unk_2534);
            ((HoverShakeCamera *)(player->unk_24C9 * 0x460 + (s32)mp_game_cameras))->unk_20 = 0.5f;
            ((HoverShakeCamera *)(player->unk_24C9 * 0x460 + (s32)mp_game_cameras))->unk_28 = 0x19;
            ((HoverShakeCamera *)(player->unk_24C9 * 0x460 + (s32)mp_game_cameras))->unk_2C = 0;
            ((HoverShakeCamera *)(player->unk_24C9 * 0x460 + (s32)mp_game_cameras))->unk_30 = 0.2f;
            ((HoverShakeCamera *)(player->unk_24C9 * 0x460 + (s32)mp_game_cameras))->unk_38 = 0x19;
            ((HoverShakeCamera *)(player->unk_24C9 * 0x460 + (s32)mp_game_cameras))->unk_2C = 0;
            ((HoverShakeCamera *)(player->unk_24C9 * 0x460 + (s32)mp_game_cameras))->unk_40 = 0.02f;
            ((HoverShakeCamera *)(player->unk_24C9 * 0x460 + (s32)mp_game_cameras))->unk_48 = 0x19;
            ((HoverShakeCamera *)(player->unk_24C9 * 0x460 + (s32)mp_game_cameras))->unk_2C = 0;
        }
    }
    player = pvars->unk_384->player2;
    camera_index = -1;
    if (player != 0) {
        if (player->unk_1A14 != 0) {
            rumble_start_id(0x12, player->unk_2534);
            camera_index = player->unk_24C9;
        }
    }
    if (camera_index >= 0) {
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->unk_28 = 0x19;
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->unk_38 = 0x19;
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->unk_20 = 0.5f;
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->unk_30 = 0.2f;
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->unk_40 = 0.02f;
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->unk_48 = 0x19;
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->unk_2C = 0;
    }
    moby_play_sound_mp(6, 0, moby);
}
/* localdecomp:end func_L39_00546278 */

/* localdecomp:start func_L39_00546428 */
#include "vu0.h"

typedef struct HoverSoundPlayer {
    /* 0x000 */ u8 pad0[0x114];
    /* 0x114 */ f32 thrust;
    /* 0x118 */ u8 pad1[0x320 - 0x118];
    /* 0x320 */ s16 unk_320;
} HoverSoundPlayer;
typedef struct HoverSoundSeats {
    /* 0x000 */ u8 pad0[0x2D8];
    /* 0x2D8 */ HoverSoundPlayer *unk_2D8;
} HoverSoundSeats;
typedef struct {
    u8 pad0[0x290];
    f32 unk_290[4];
    u8 pad1[0x2B0 - 0x2A0];
    f32 unk_2B0;
    u8 pad2[0x384 - 0x2B4];
    HoverSoundSeats *unk_384;
    u8 pad3[0x430 - 0x388];
    s8 h0, h1, h2, h3;
    s32 state;
    f32 unk_438;
} HoverSoundPvars;

extern u8 mp_sound_state[];
extern s32 hover_vehicle_driver_is_local(void *);
extern s32 sound_stop_mp(s32);
extern s32 sound_set_volume_mp(s32, s32);
extern s32 sound_set_pitch_mp(s32, s32);
extern s32 lerp_int(s32, s32, f32);
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);

/* Sound update of a vehicle: keeps a distant loop while someone else flies it, and for the local
   driver an engine loop whose pitch follows the speed, plus loops for rolling and thrust; in
   states 7, 8 and 10 (probably destroyed) it stops them all and plays sound 0. */
void hover_vehicle_sound_update(struct Moby *vehicle_moby) {
    struct Moby *moby = vehicle_moby;
    HoverSoundPvars *pvars = moby->pvar;
    struct SoundSlot *e;

    switch (pvars->state) {
    case 2:
        if (moby->class_byte != 0xA && moby->class_byte != 7 && moby->class_byte != 8) pvars->state = 1;
        break;
    case 1:
        if (hover_vehicle_driver_is_local(vehicle_moby) == 1) {
            if (pvars->h1 != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state + (pvars->h1 << 7));
                if (e->owner == vehicle_moby && e->state != 0) sound_stop_mp(pvars->h1);
            }
            pvars->h1 = -1;
            pvars->state = 0;
        } else if (moby->class_byte == 0xA) {
            if (pvars->h1 != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state + (pvars->h1 << 7));
                if (e->owner == vehicle_moby && e->state != 0) sound_stop_mp(pvars->h1);
            }
            pvars->h1 = -1;
            if (pvars->h2 != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state + (pvars->h2 << 7));
                if (e->owner == vehicle_moby && e->state != 0) sound_stop_mp(pvars->h2);
            }
            pvars->h2 = -1;
            if (pvars->h0 != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state + (pvars->h0 << 7));
                if (e->owner == vehicle_moby && e->state != 0) sound_stop_mp(pvars->h0);
            }
            pvars->h0 = -1;
            if (pvars->h3 != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state + (pvars->h3 << 7));
                if (e->owner == vehicle_moby && e->state != 0) sound_stop_mp(pvars->h3);
            }
            pvars->h3 = -1;
            moby_play_sound_mp(0, 0, vehicle_moby);
            pvars->state = 2;
        } else {
            if (pvars->h1 == -1 || (e = (struct SoundSlot *)(mp_sound_state + (pvars->h1 << 7)), e->owner != vehicle_moby) || e->state == 0) {
                pvars->h1 = moby_play_sound_mp(3, 4, vehicle_moby);
            }
            if (pvars->h1 != -1) {
                struct SoundSlot *g = (struct SoundSlot *)(mp_sound_state + (pvars->h1 << 7));
                if (g->owner == vehicle_moby && g->state != 0) sound_set_volume_mp(pvars->h1, 0x300);
            }
        }
        break;
    case 0:
        if (hover_vehicle_driver_is_local(vehicle_moby) == 0) {
            if (pvars->h2 != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state + (pvars->h2 << 7));
                if (e->owner == vehicle_moby && e->state != 0) sound_stop_mp(pvars->h2);
            }
            pvars->h2 = -1;
            if (pvars->h0 != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state + (pvars->h0 << 7));
                if (e->owner == vehicle_moby && e->state != 0) sound_stop_mp(pvars->h0);
            }
            pvars->h0 = -1;
            if (pvars->h3 != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state + (pvars->h3 << 7));
                if (e->owner == vehicle_moby && e->state != 0) sound_stop_mp(pvars->h3);
            }
            pvars->h3 = -1;
            pvars->state = 1;
        } else if (moby->class_byte == 0xA) {
            if (pvars->h2 != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state + (pvars->h2 << 7));
                if (e->owner == vehicle_moby && e->state != 0) sound_stop_mp(pvars->h2);
            }
            pvars->h2 = -1;
            if (pvars->h0 != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state + (pvars->h0 << 7));
                if (e->owner == vehicle_moby && e->state != 0) sound_stop_mp(pvars->h0);
            }
            pvars->h0 = -1;
            if (pvars->h3 != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state + (pvars->h3 << 7));
                if (e->owner == vehicle_moby && e->state != 0) sound_stop_mp(pvars->h3);
            }
            pvars->h3 = -1;
            moby_play_sound_mp(0, 0, vehicle_moby);
            pvars->state = 2;
        } else {
            if (pvars->h0 == -1 || (e = (struct SoundSlot *)(mp_sound_state + (pvars->h0 << 7)), e->owner != vehicle_moby) || e->state == 0) {
                pvars->h0 = moby_play_sound_mp(2, 4, vehicle_moby);
            }
            if (pvars->h3 != -1) {
                struct SoundSlot *g = (struct SoundSlot *)(mp_sound_state + (pvars->h3 << 7));
                if (g->owner == vehicle_moby && g->state != 0) {
                    f32 speed = vec_length(pvars->unk_290);
                    f32 wobble;
                    s32 base_pitch;
                    pvars->unk_438 = angle_add(pvars->unk_438, 0.07853982f);
                    wobble = fast_sin(pvars->unk_438);
                    base_pitch = lerp_int(-381, 1143, speed);
                    sound_set_pitch_mp(pvars->h0, base_pitch + (s32)(wobble * 40.0f));
                    sound_set_volume_mp(pvars->h0, 0x300);
                }
            }
            {
                f32 roll = fabs_asm(pvars->unk_2B0);
                if (roll > 0.00001f) {
                    s32 vol;
                    if (pvars->h3 == -1 || (e = (struct SoundSlot *)(mp_sound_state + (pvars->h3 << 7)), e->owner != vehicle_moby) || e->state == 0) {
                        pvars->h3 = moby_play_sound_mp(5, 4, vehicle_moby);
                    }
                    roll = roll * 3.3333333f;
                    vol = lerp_int(0x28A, 0x348, roll);
                    if (pvars->h3 != -1) {
                        struct SoundSlot *g = (struct SoundSlot *)(mp_sound_state + (pvars->h3 << 7));
                        if (g->owner == vehicle_moby && g->state != 0) {
                            s32 pitch;
                            sound_set_volume_mp(pvars->h3, vol);
                            pitch = lerp_int(0, 0x2FA, roll);
                            sound_set_pitch_mp(pvars->h3, pitch);
                        }
                    }
                } else {
                    if (pvars->h3 != -1) {
                        struct SoundSlot *g = (struct SoundSlot *)(mp_sound_state + (pvars->h3 << 7));
                        if (g->owner == vehicle_moby && g->state != 0) sound_stop_mp(pvars->h3);
                    }
                    pvars->h3 = -1;
                }
            }
            {
                f32 thrust = 0.0f;
                HoverSoundPlayer *q = pvars->unk_384->unk_2D8;
                s32 valid = q != 0;
                if (valid) thrust = q->thrust;
                if (q != 0 && q->unk_320 > 0) thrust = 0.0f;
                if (thrust > 0.0001f) {
                    if (pvars->h2 == -1 || (e = (struct SoundSlot *)(mp_sound_state + (pvars->h2 << 7)), e->owner != vehicle_moby) || e->state == 0) {
                        pvars->h2 = moby_play_sound_mp(4, 4, vehicle_moby);
                    }
                    if (pvars->h2 != -1) {
                        struct SoundSlot *g = (struct SoundSlot *)(mp_sound_state + (pvars->h2 << 7));
                        if (g->owner == vehicle_moby && g->state != 0) {
                            s32 v1 = lerp_int(0, 0x200, thrust);
                            s32 v2 = lerp_int(-0xFE, 0xFE, thrust);
                            sound_set_volume_mp(pvars->h2, v1);
                            sound_set_pitch_mp(pvars->h2, v2);
                        }
                    }
                } else {
                    if (pvars->h2 != -1) {
                        struct SoundSlot *g = (struct SoundSlot *)(mp_sound_state + (pvars->h2 << 7));
                        if (g->owner == vehicle_moby && g->state != 0) sound_stop_mp(pvars->h2);
                    }
                    pvars->h2 = -1;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L39_00546428 */

/* localdecomp:start func_L39_00546B38 */
typedef struct HoverVehiclePvars {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ u8 unk_04[0x2C];
    /* 0x30 */ u8 health[0x32];
    /* 0x62 */ u8 unk_62;
    /* 0x63 */ u8 pad1[0x308 - 0x63];
    /* 0x308 */ s32 unk_308[18];
    /* 0x350 */ u8 pad2[0x382 - 0x350];
    /* 0x382 */ u8 unk_382;
    /* 0x383 */ u8 pad3;
    /* 0x384 */ HoverVehicleRecord *vehicle;
    /* 0x388 */ u8 pad4[0x3AC - 0x388];
    /* 0x3AC */ s32 player;
    /* 0x3B0 */ u8 pad5[0x3D0 - 0x3B0];
    /* 0x3D0 */ s32 unk_3D0;
    /* 0x3D4 */ u8 pad6[0x430 - 0x3D4];
    /* 0x430 */ s8 unk_430;
    /* 0x431 */ s8 unk_431;
    /* 0x432 */ s8 unk_432;
    /* 0x433 */ s8 unk_433;
    /* 0x434 */ s32 unk_434;
    /* 0x438 */ s32 unk_438;
} HoverVehiclePvars;

extern u8 *mp_moby_instances;
extern struct MpHoverVehicleMobys *mp_hover_vehicle_mobys[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AEC0, 4");
extern struct MpHoverVehicleMobys *mp_hover_vehicle_mobys_00546B38[] __attribute__((section(".sdata")));
extern s32 local_hero_vehicle_view_mode;
extern u8 hero_value_decode_table[];
__asm__(".extern D_001D5F30_sda, 4");
extern struct MpMatchSettings *mp_staging_match_settings;

extern void moby_remove(void *);
extern void position_snap_to_ground(void *, void *, f32);
extern void vehicle_class_register(s32, void *, void *, void *, void *, void *, void *, void *);
extern HoverVehicleRecord *vehicle_create(s32, void *, u32, s32, s32, f32);
extern void autoaim_table_add(void *, s32);
extern void hover_vehicle_init_pvars(void *);
extern void camera_end_current(s32, s32);
extern void hover_vehicle_sound_update(struct Moby *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern struct MpHero *hero_local_get(s32);
extern void mp_hover_vehicle_reset();
extern void hover_vehicle_move();
extern void hover_vehicle_sync();
extern void text_screen_update_callback();
extern void hover_vehicle_animate();
extern void hover_vehicle_gunner_update();
extern void hover_vehicle_shake_occupants();

/* Main update of a vehicle moby: on the first frame creates its vehicle record, registers the
   class callbacks and initializes the pvars; afterwards releases the gunner camera when the seat
   empties, updates the sounds and tracks its occupants. */
void hover_l39_vehicle_update(struct Moby *moby)
{
    HoverVehiclePvars *pvars = (struct HoverVehiclePvars *)moby->pvar;
    HoverVehicleRecord *vehicle;
    s32 v;

    if (pvars->unk_62 == 1) {
        moby_remove(moby);
        return;
    }
    vehicle = pvars->vehicle;
    switch (moby->behavior) {
    case 0: {
        u8 *mobys = mp_moby_instances;
        s32 i;
        for (i = 0; i < 18; i++) {
            v = pvars->unk_308[i];
            if (v != -1) {
                struct Moby *m = (struct Moby *)(mobys + (v << 8));
                m->collision = 0;
                m->mode_flags |= 0x41;
            }
        }
        moby->draw_dist = 0x1FF;
        moby->update_dist = 0xFF;
        if (mp_hover_vehicle_mobys[0] == 0)
            mp_hover_vehicle_mobys[0] = moby;
        else if (mp_hover_vehicle_mobys_00546B38[1] == 0)
            mp_hover_vehicle_mobys_00546B38[1] = moby;
        position_snap_to_ground(moby, &moby->position, 2.5f);
        moby->position.z += 1.0f;
        pvars->unk_00 = pvars->health;
        moby->mode_flags |= 0x5820;
        moby->pclass->kind = 5;
        vehicle_class_register(1, mp_hover_vehicle_reset, hover_vehicle_move, hover_vehicle_sync, text_screen_update_callback, hover_vehicle_animate, hover_vehicle_gunner_update, hover_vehicle_shake_occupants);
        *(HoverVehicleRecord **)&moby->guber = pvars->vehicle = vehicle_create(1, moby, 0xFFFFFFFF, 3000, 0x8000000, 2.5f);
        moby->pending_flags &= 0xE7;
        autoaim_table_add(moby, -1);
        hover_vehicle_init_pvars(moby);
        if (pvars->unk_3D0 != 0) {
            if (mp_staging_match_settings->options.vehicles[1] == 0)
                pvars->unk_3D0 = 0;
        }
        if (pvars->unk_3D0 == 0)
            moby->class_byte = 8;
        pvars->unk_431 = pvars->unk_430 = pvars->unk_432 = -1;
        pvars->unk_433 = -1;
        pvars->unk_434 = 2;
        pvars->unk_438 = 0;
        pvars->unk_382 = 0;
        break;
    }
    case 2:
        if (vehicle->unk_2DC == 0 && pvars->player >= 0) {
            local_hero_vehicle_view_mode = 0;
            camera_end_current(pvars->player, 0);
            moby->opacity = 0x80;
            moby->mode_flags &= 0xF7FF;
            pvars->player = -1;
        }
        break;
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    }
    hover_vehicle_sound_update(moby);
    if (moby->class_byte != 10 && moby->in_view != 0) {
        if (vec_distance_squared(mp_game_cameras, &moby->position) < 484.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 20;
        }
    }
    if (vehicle != 0) {
        if (vehicle->unk_328 != 0) {
            pvars->unk_382 = vehicle->unk_328;
            vehicle->unk_328 = 0;
        }
        if (vehicle->unk_2D8 != 0) {
            if (vehicle->unk_2D8->unk_1A14 != 0)
                local_hero_vehicle_view_mode = 2;
        }
        if (vehicle->unk_2DC != 0) {
            if (vehicle->unk_2DC->unk_1A14 != 0)
                local_hero_vehicle_view_mode = 2;
        }
    }
    if (pvars->unk_382 != 0) {
        struct MpHero *pl = hero_local_get(pvars->unk_382 - 1);
        if (pl != 0 && pl->ground_frames != 0) {
            u32 w[2];
            u32 c;
            u8 *pp = &pl->state_type[0];
            if (pl->state_type[0] == 0) {
                c = 0;
            } else {
                s32 n = pl->state_type[0];
                s32 k = ((u32)pp - n) & 7;
                s32 i;
                u8 *b = (u8 *)w;
                s32 m = n + 1;
                for (i = 0; i < 40; i += 5) {
                    *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                w[0] ^= (u32)pp;
                w[1] ^= w[0];
                c = w[1];
            }
            if ((c ^ 0x14) != 0) {
                pvars->unk_382 = 0;
                local_hero_vehicle_view_mode = 0;
                return;
            }
        }
        local_hero_vehicle_view_mode = 2;
    }
}
/* localdecomp:end func_L39_00546B38 */
