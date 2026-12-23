#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/hover_vehicle_shake_occupants.h"

/* localdecomp:start func_L39_00546278 */
typedef struct HoverShakeCamera {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
    f32 f30;
    u8 pad34[4];
    s32 w38;
    u8 pad3C[4];
    f32 f40;
    u8 pad44[4];
    s32 w48;
    u8 pad4C[0x460 - 0x4C];
} HoverShakeCamera;

typedef struct HoverShakePlayer {
    u8 pad0[0x1A14];
    u8 b1A14;
    u8 pad1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 pad24CA[0x2534 - 0x24CA];
    void *p2534;
} HoverShakePlayer;

typedef struct HoverShakeSeats {
    u8 pad0[0x2D8];
    HoverShakePlayer *p2D8;
    HoverShakePlayer *p2DC;
} HoverShakeSeats;

typedef struct HoverShakePvars {
    u8 pad0[0x384];
    HoverShakeSeats *p384;
} HoverShakePvars;

typedef struct HoverShakeMoby {
    u8 pad0[0x68];
    HoverShakePvars *p68;
} HoverShakeMoby;

extern HoverShakeCamera mp_game_cameras[];
extern s32 rumble_start_id(s32, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);

/* Rumbles the pads and shakes the cameras of a vehicle's local occupants and plays the vehicle's
   sound 6. */
void hover_vehicle_shake_occupants(HoverShakeMoby *moby) {
    HoverShakePvars *pvars = moby->p68;
    HoverShakePlayer *player = pvars->p384->p2D8;
    s32 camera_index;

    if (player != 0) {
        if (player->b1A14 != 0) {
            rumble_start_id(0x12, player->p2534);
            ((HoverShakeCamera *)(player->b24C9 * 0x460 + (s32)mp_game_cameras))->f20 = 0.5f;
            ((HoverShakeCamera *)(player->b24C9 * 0x460 + (s32)mp_game_cameras))->w28 = 0x19;
            ((HoverShakeCamera *)(player->b24C9 * 0x460 + (s32)mp_game_cameras))->w2C = 0;
            ((HoverShakeCamera *)(player->b24C9 * 0x460 + (s32)mp_game_cameras))->f30 = 0.2f;
            ((HoverShakeCamera *)(player->b24C9 * 0x460 + (s32)mp_game_cameras))->w38 = 0x19;
            ((HoverShakeCamera *)(player->b24C9 * 0x460 + (s32)mp_game_cameras))->w2C = 0;
            ((HoverShakeCamera *)(player->b24C9 * 0x460 + (s32)mp_game_cameras))->f40 = 0.02f;
            ((HoverShakeCamera *)(player->b24C9 * 0x460 + (s32)mp_game_cameras))->w48 = 0x19;
            ((HoverShakeCamera *)(player->b24C9 * 0x460 + (s32)mp_game_cameras))->w2C = 0;
        }
    }
    player = pvars->p384->p2DC;
    camera_index = -1;
    if (player != 0) {
        if (player->b1A14 != 0) {
            rumble_start_id(0x12, player->p2534);
            camera_index = player->b24C9;
        }
    }
    if (camera_index >= 0) {
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->w28 = 0x19;
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->w38 = 0x19;
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->f20 = 0.5f;
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->f30 = 0.2f;
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->f40 = 0.02f;
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->w48 = 0x19;
        ((HoverShakeCamera *)(camera_index * 0x460 + (s32)mp_game_cameras))->w2C = 0;
    }
    moby_play_sound_mp(6, 0, moby);
}
/* localdecomp:end func_L39_00546278 */

/* localdecomp:start func_L39_00546428 */
#include "vu0.h"

typedef struct HoverSoundPlayer { u8 pad0[0x114]; f32 f114; u8 pad1[0x320 - 0x118]; s16 s320; } HoverSoundPlayer;
typedef struct HoverSoundSeats { u8 pad0[0x2D8]; HoverSoundPlayer *p2D8; } HoverSoundSeats;
typedef struct {
    u8 pad0[0x290];
    f32 v290[4];
    u8 pad1[0x2B0 - 0x2A0];
    f32 f2B0;
    u8 pad2[0x384 - 0x2B4];
    HoverSoundSeats *p384;
    u8 pad3[0x430 - 0x388];
    s8 h0, h1, h2, h3;
    s32 state;
    f32 f438;
} HoverSoundPvars;
typedef struct { u8 pad0[0x68]; HoverSoundPvars *st; u8 pad1[0xBC - 0x6C]; u8 type; } HoverSoundMoby;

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
void hover_vehicle_sound_update(void *vehicle_moby) {
    HoverSoundMoby *moby = (HoverSoundMoby *)vehicle_moby;
    HoverSoundPvars *pvars = moby->st;
    u8 *e;

    switch (pvars->state) {
    case 2:
        if (moby->type != 0xA && moby->type != 7 && moby->type != 8) pvars->state = 1;
        break;
    case 1:
        if (hover_vehicle_driver_is_local(vehicle_moby) == 1) {
            if (pvars->h1 != -1) {
                u8 *e = mp_sound_state + (pvars->h1 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) sound_stop_mp(pvars->h1);
            }
            pvars->h1 = -1;
            pvars->state = 0;
        } else if (moby->type == 0xA) {
            if (pvars->h1 != -1) {
                u8 *e = mp_sound_state + (pvars->h1 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) sound_stop_mp(pvars->h1);
            }
            pvars->h1 = -1;
            if (pvars->h2 != -1) {
                u8 *e = mp_sound_state + (pvars->h2 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) sound_stop_mp(pvars->h2);
            }
            pvars->h2 = -1;
            if (pvars->h0 != -1) {
                u8 *e = mp_sound_state + (pvars->h0 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) sound_stop_mp(pvars->h0);
            }
            pvars->h0 = -1;
            if (pvars->h3 != -1) {
                u8 *e = mp_sound_state + (pvars->h3 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) sound_stop_mp(pvars->h3);
            }
            pvars->h3 = -1;
            moby_play_sound_mp(0, 0, vehicle_moby);
            pvars->state = 2;
        } else {
            if (pvars->h1 == -1 || (e = mp_sound_state + (pvars->h1 << 7), *(void **)(e + 0xDC) != vehicle_moby) || e[0xD0] == 0) {
                pvars->h1 = moby_play_sound_mp(3, 4, vehicle_moby);
            }
            if (pvars->h1 != -1) {
                u8 *g = mp_sound_state + (pvars->h1 << 7);
                if (*(void **)(g + 0xDC) == vehicle_moby && g[0xD0] != 0) sound_set_volume_mp(pvars->h1, 0x300);
            }
        }
        break;
    case 0:
        if (hover_vehicle_driver_is_local(vehicle_moby) == 0) {
            if (pvars->h2 != -1) {
                u8 *e = mp_sound_state + (pvars->h2 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) sound_stop_mp(pvars->h2);
            }
            pvars->h2 = -1;
            if (pvars->h0 != -1) {
                u8 *e = mp_sound_state + (pvars->h0 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) sound_stop_mp(pvars->h0);
            }
            pvars->h0 = -1;
            if (pvars->h3 != -1) {
                u8 *e = mp_sound_state + (pvars->h3 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) sound_stop_mp(pvars->h3);
            }
            pvars->h3 = -1;
            pvars->state = 1;
        } else if (moby->type == 0xA) {
            if (pvars->h2 != -1) {
                u8 *e = mp_sound_state + (pvars->h2 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) sound_stop_mp(pvars->h2);
            }
            pvars->h2 = -1;
            if (pvars->h0 != -1) {
                u8 *e = mp_sound_state + (pvars->h0 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) sound_stop_mp(pvars->h0);
            }
            pvars->h0 = -1;
            if (pvars->h3 != -1) {
                u8 *e = mp_sound_state + (pvars->h3 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) sound_stop_mp(pvars->h3);
            }
            pvars->h3 = -1;
            moby_play_sound_mp(0, 0, vehicle_moby);
            pvars->state = 2;
        } else {
            if (pvars->h0 == -1 || (e = mp_sound_state + (pvars->h0 << 7), *(void **)(e + 0xDC) != vehicle_moby) || e[0xD0] == 0) {
                pvars->h0 = moby_play_sound_mp(2, 4, vehicle_moby);
            }
            if (pvars->h3 != -1) {
                u8 *g = mp_sound_state + (pvars->h3 << 7);
                if (*(void **)(g + 0xDC) == vehicle_moby && g[0xD0] != 0) {
                    f32 speed = vec_length(pvars->v290);
                    f32 wobble;
                    s32 base_pitch;
                    pvars->f438 = angle_add(pvars->f438, 0.07853982f);
                    wobble = fast_sin(pvars->f438);
                    base_pitch = lerp_int(-381, 1143, speed);
                    sound_set_pitch_mp(pvars->h0, base_pitch + (s32)(wobble * 40.0f));
                    sound_set_volume_mp(pvars->h0, 0x300);
                }
            }
            {
                f32 roll = fabs_asm(pvars->f2B0);
                if (roll > 0.00001f) {
                    s32 vol;
                    if (pvars->h3 == -1 || (e = mp_sound_state + (pvars->h3 << 7), *(void **)(e + 0xDC) != vehicle_moby) || e[0xD0] == 0) {
                        pvars->h3 = moby_play_sound_mp(5, 4, vehicle_moby);
                    }
                    roll = roll * 3.3333333f;
                    vol = lerp_int(0x28A, 0x348, roll);
                    if (pvars->h3 != -1) {
                        u8 *g = mp_sound_state + (pvars->h3 << 7);
                        if (*(void **)(g + 0xDC) == vehicle_moby && g[0xD0] != 0) {
                            s32 pitch;
                            sound_set_volume_mp(pvars->h3, vol);
                            pitch = lerp_int(0, 0x2FA, roll);
                            sound_set_pitch_mp(pvars->h3, pitch);
                        }
                    }
                } else {
                    if (pvars->h3 != -1) {
                        u8 *g = mp_sound_state + (pvars->h3 << 7);
                        if (*(void **)(g + 0xDC) == vehicle_moby && g[0xD0] != 0) sound_stop_mp(pvars->h3);
                    }
                    pvars->h3 = -1;
                }
            }
            {
                f32 thrust = 0.0f;
                HoverSoundPlayer *q = pvars->p384->p2D8;
                s32 valid = q != 0;
                if (valid) thrust = q->f114;
                if (q != 0 && q->s320 > 0) thrust = 0.0f;
                if (thrust > 0.0001f) {
                    if (pvars->h2 == -1 || (e = mp_sound_state + (pvars->h2 << 7), *(void **)(e + 0xDC) != vehicle_moby) || e[0xD0] == 0) {
                        pvars->h2 = moby_play_sound_mp(4, 4, vehicle_moby);
                    }
                    if (pvars->h2 != -1) {
                        u8 *g = mp_sound_state + (pvars->h2 << 7);
                        if (*(void **)(g + 0xDC) == vehicle_moby && g[0xD0] != 0) {
                            s32 v1 = lerp_int(0, 0x200, thrust);
                            s32 v2 = lerp_int(-0xFE, 0xFE, thrust);
                            sound_set_volume_mp(pvars->h2, v1);
                            sound_set_pitch_mp(pvars->h2, v2);
                        }
                    }
                } else {
                    if (pvars->h2 != -1) {
                        u8 *g = mp_sound_state + (pvars->h2 << 7);
                        if (*(void **)(g + 0xDC) == vehicle_moby && g[0xD0] != 0) sound_stop_mp(pvars->h2);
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
typedef struct HoverPlayer {
    u8 pad0[0x2D0];
    s32 f2D0;
    u8 pad1[0x19E6 - 0x2D4];
    u8 f19E6;
    u8 pad2[0x1A14 - 0x19E7];
    u8 f1A14;
} HoverPlayer;
typedef struct HoverVehicleRecord {
    u8 pad0[0x2D8];
    HoverPlayer *f2D8;
    HoverPlayer *f2DC;
    u8 pad1[0x328 - 0x2E0];
    s32 f328;
} HoverVehicleRecord;
typedef struct HoverVehiclePvars {
    void *f0;
    u8 pad0[0x62 - 0x4];
    u8 f62;
    u8 pad1[0x308 - 0x63];
    s32 f308[18];
    u8 pad2[0x382 - 0x350];
    u8 f382;
    u8 pad3;
    HoverVehicleRecord *f384;
    u8 pad4[0x3AC - 0x388];
    s32 f3AC;
    u8 pad5[0x3D0 - 0x3B0];
    s32 f3D0;
    u8 pad6[0x430 - 0x3D4];
    s8 f430;
    s8 f431;
    s8 f432;
    s8 f433;
    s32 f434;
    s32 f438;
} HoverVehiclePvars;
typedef struct HoverMobyClass {
    u8 pad0[0x46];
    u8 f46;
} HoverMobyClass;
typedef struct HoverVehicleMoby {
    u8 pad0[0x10];
    u8 pos[8];
    f32 f18;
    u8 pad1[0x23 - 0x1C];
    u8 f23;
    HoverMobyClass *pclass;
    u8 pad2[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 flags;
    u8 pad3[0x68 - 0x36];
    HoverVehiclePvars *pv;
    u8 pad4[0x6F - 0x6C];
    u8 f6F;
    u8 pad5[0x90 - 0x70];
    HoverVehicleRecord *f90;
    u8 pad6[0x95 - 0x94];
    u8 state;
    u8 pad7[0x98 - 0x96];
    s32 f98;
    u8 pad8[0xBC - 0x9C];
    u8 fBC;
    u8 pad9;
    u8 fBE;
} HoverVehicleMoby;

extern u8 *mp_moby_instances;
extern HoverVehicleMoby *mp_hover_vehicle_mobys[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AEC0, 4");
extern HoverVehicleMoby *mp_hover_vehicle_mobys_00546B38[] __attribute__((section(".sdata")));
extern s32 local_hero_vehicle_view_mode;
extern u8 hero_value_decode_table[];
__asm__(".extern D_001D5F30_sda, 4");
extern s8 *mp_staging_match_roster;

extern void moby_remove(void *);
extern void position_snap_to_ground(void *, void *, f32);
extern void vehicle_class_register(s32, void *, void *, void *, void *, void *, void *, void *);
extern HoverVehicleRecord *vehicle_create(s32, void *, u32, s32, s32, f32);
extern void func_L39_0061C1E0(void *, s32);
extern void hover_vehicle_init_pvars(void *);
extern void camera_end_current(s32, s32);
extern void hover_vehicle_sound_update(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern HoverPlayer *hero_local_get(s32);
extern void mp_hover_vehicle_reset();
extern void hover_vehicle_move();
extern void hover_vehicle_sync();
extern void func_L01_00423020_00546B38();
extern void hover_vehicle_animate();
extern void hover_vehicle_gunner_update();
extern void hover_vehicle_shake_occupants();

/* Main update of a vehicle moby: on the first frame creates its vehicle record, registers the
   class callbacks and initializes the pvars; afterwards releases the gunner camera when the seat
   empties, updates the sounds and tracks its occupants. */
void hover_l39_vehicle_update(HoverVehicleMoby *moby)
{
    HoverVehiclePvars *pvars = moby->pv;
    HoverVehicleRecord *vehicle;
    s32 v;

    if (pvars->f62 == 1) {
        moby_remove(moby);
        return;
    }
    vehicle = pvars->f384;
    switch (moby->state) {
    case 0: {
        u8 *mobys = mp_moby_instances;
        s32 i;
        for (i = 0; i < 18; i++) {
            v = pvars->f308[i];
            if (v != -1) {
                HoverVehicleMoby *m = (HoverVehicleMoby *)(mobys + (v << 8));
                m->f98 = 0;
                m->flags |= 0x41;
            }
        }
        moby->f32 = 0x1FF;
        moby->f30 = 0xFF;
        if (mp_hover_vehicle_mobys[0] == 0)
            mp_hover_vehicle_mobys[0] = moby;
        else if (mp_hover_vehicle_mobys_00546B38[1] == 0)
            mp_hover_vehicle_mobys_00546B38[1] = moby;
        position_snap_to_ground(moby, moby->pos, 2.5f);
        moby->f18 += 1.0f;
        pvars->f0 = (u8 *)pvars + 0x30;
        moby->flags |= 0x5820;
        moby->pclass->f46 = 5;
        vehicle_class_register(1, mp_hover_vehicle_reset, hover_vehicle_move, hover_vehicle_sync, func_L01_00423020_00546B38, hover_vehicle_animate, hover_vehicle_gunner_update, hover_vehicle_shake_occupants);
        moby->f90 = pvars->f384 = vehicle_create(1, moby, 0xFFFFFFFF, 3000, 0x8000000, 2.5f);
        moby->fBE &= 0xE7;
        func_L39_0061C1E0(moby, -1);
        hover_vehicle_init_pvars(moby);
        if (pvars->f3D0 != 0) {
            if (mp_staging_match_roster[0x189] == 0)
                pvars->f3D0 = 0;
        }
        if (pvars->f3D0 == 0)
            moby->fBC = 8;
        pvars->f431 = pvars->f430 = pvars->f432 = -1;
        pvars->f433 = -1;
        pvars->f434 = 2;
        pvars->f438 = 0;
        pvars->f382 = 0;
        break;
    }
    case 2:
        if (vehicle->f2DC == 0 && pvars->f3AC >= 0) {
            local_hero_vehicle_view_mode = 0;
            camera_end_current(pvars->f3AC, 0);
            moby->f23 = 0x80;
            moby->flags &= 0xF7FF;
            pvars->f3AC = -1;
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
    if (moby->fBC != 10 && moby->f31 != 0) {
        if (vec_distance_squared(mp_game_cameras, moby->pos) < 484.0f) {
            moby_ground_probe(moby);
            moby->f6F = 20;
        }
    }
    if (vehicle != 0) {
        if (vehicle->f328 != 0) {
            pvars->f382 = vehicle->f328;
            vehicle->f328 = 0;
        }
        if (vehicle->f2D8 != 0) {
            if (vehicle->f2D8->f1A14 != 0)
                local_hero_vehicle_view_mode = 2;
        }
        if (vehicle->f2DC != 0) {
            if (vehicle->f2DC->f1A14 != 0)
                local_hero_vehicle_view_mode = 2;
        }
    }
    if (pvars->f382 != 0) {
        HoverPlayer *pl = hero_local_get(pvars->f382 - 1);
        if (pl != 0 && pl->f2D0 != 0) {
            u32 w[2];
            u32 c;
            u8 *pp = &pl->f19E6;
            if (pl->f19E6 == 0) {
                c = 0;
            } else {
                s32 n = pl->f19E6;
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
                pvars->f382 = 0;
                local_hero_vehicle_view_mode = 0;
                return;
            }
        }
        local_hero_vehicle_view_mode = 2;
    }
}
/* localdecomp:end func_L39_00546B38 */
