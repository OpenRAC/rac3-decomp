#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/shared_audio_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_004132C8 */
extern void guber_event_read(u8 *, void *, s32);
extern void player_start_vehicle_board(u8 *g, void *pos, s32 a2, s32 a3, f32 f);
extern u8 *mp_player_table[8] __attribute__((section(".sdata")));
extern u8 *moby_array;
__asm__(".extern D_L40_0024845C, 16");

/*
 * Reads the pad's board event (kinds 0..7; vehicle_pad_event_send_board): when that player slot
 * exists, player_start_vehicle_board starts it boarding the vehicle moby named by the pad's first
 * var, and stores has_vehicle at player +0x1A15.
 * @param pad the pad moby
 * @param event the event to read.
 */
void vehicle_pad_net_event(struct Moby *pad, u8 *event) {
    s32 *pad_vars = pad->pvar;
    s32 position[4];
    s32 player_index;
    f32 facing;
    s32 has_vehicle;

    if ((*(u32 *)event & 0xF) < 8) {
        guber_event_read(event, &player_index, 4);
        guber_event_read(event, position, 16);
        guber_event_read(event, &facing, 4);
        guber_event_read(event, &has_vehicle, 4);
        if (mp_player_table[player_index] != 0) {
            player_start_vehicle_board(mp_player_table[player_index], position, (s32)(moby_array + (pad_vars[0] << 8)), 0x32, facing);
            mp_player_table[player_index][0x1A15] = has_vehicle;
        }
    }
}
/* localdecomp:end func_L40_004132C8 */

/* localdecomp:start func_L40_004133A8 */


typedef struct VehiclePadVehicleVars {
    u8 pad0[0x1C];
    s32 team;
    u8 pad20[0x20];
    s32 any_team;
} VehiclePadVehicleVars;


typedef struct VehiclePadVars {
    s32 unk_00;
    u8 pad4[0x18];
    s32 vehicle_index;
    u8 pad20[0x20];
    s16 prompt_timer[4];
    s32 unk_48[2];
    s32 standing_player[4];
    s32 prompt_text[4];
} VehiclePadVars;

extern struct MpMatchSettings *mp_match_settings_l40;
extern s32 *mp_local_player_count;
extern struct TeamCodeTable *team_code_table[];
extern VehiclePadNetEventView D_L40_003AA6E0[];
extern u8 scramble_table[];
__asm__(".extern D_L40_00241640, 16");
__asm__(".extern D_L40_00241120, 16");
__asm__(".extern D_L40_0024845C, 16");

/* Unscrambles the byte-keyed value stored at q: gathers 8 bytes from a table picked by the key
   byte and the address, XORs them with the address and returns the second word; 0 when the key
   byte is 0. */
static __inline__ u32 Decode_004133A8(u8 *field) {
    VehiclePadDecodeBuffer buf;
    s32 key, phase, base, i;
    u32 value;
    u8 *out;

    if (*field == 0) {
        value = 0;
    } else {
    key = *field;
    phase = ((u32)field - key) & 7;
    base = key + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = scramble_table[base + ((phase + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)field;
    buf.w[1] ^= buf.w[0];
        value = buf.w[1];
    }
    return value;
}

/*
 * Returns 1 when the player has an object with byte +0x27B set and the scrambled state equals the
 * given one, else 0.
 */
static __inline__ s32 IsState_004133A8(struct MpHero *player, u32 state) {
    u8 result;

    if (player->own_camera != 0) {
        result = 0;
        if ((((u8 *)player->own_camera))[0x27B] != 0 && (Decode_004133A8(&player->state) ^ state) == 0) {
            result |= 1;
        }
    } else {
        result = 0;
    }
    return result;
}

/*
 * Update of a vehicle pad (the place a player calls for or climbs into a vehicle): state 0 hides
 * itself when the settings byte `mp_match_settings_l40` +0x195 is 0, else makes its guber; state 1
 * each frame looks at the local players that stand on it (player +0x2CC is the pad) and are not in
 * the states 0x31 / dying: a player of the right team (setting +0x180 says whether team matters)
 * gets the prompt text 0xA40 (vehicle present) or 0xA41 (none), other players 0x1701 or 0xA3F, and
 * on the button (+0x1A4 bit 0x10) vehicle_pad_event_send_board runs. The prompt shows for 0x15E
 * frames.
 * @param pad the pad moby.
 */
void vehicle_pad_update(struct Moby *pad) {
    extern void moby_remove(void *);
    extern void moby_make_guber(void *, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern struct MpHero *hero_local_get(s32);
    extern void timer_tick_short(void *);
    extern s32 guber_event_exists_mp(void *, s32);
    extern void vehicle_pad_event_send_board(void *, s32, void *, s32, f32);
    extern s32 hud_label_active(s32);
    extern void message_show(s32, s32, s32);
    VehiclePadVars *pad_vars;
    struct MpHero *player;
    s32 vehicle_team;
    s32 any_team;
    s32 player_index;
    s32 flag;
    struct Moby *vehicle;
    s32 j;

    pad_vars = pad->pvar;
    if (pad->state_time < 0x7FFD) {
        pad->state_time = pad->state_time + 1;
    }
    switch (pad->state) {
    case 0:
        if (mp_match_settings_l40->options.vehicle_pads == 0) {
            moby_remove(pad);
            return;
        }
        moby_make_guber(pad, -1, 1);
        for (j = 3; j >= 0; j--) {
            pad_vars->prompt_timer[j] = 0;
        }
        moby_set_state(pad, 1, -1);
        return;
    case 1:
        break;
    default:
        return;
    }
    if (pad_vars->unk_00 == -1) {
        return;
    }
    vehicle_team = -1;
    vehicle = 0;
    any_team = 1;
    if (pad_vars->vehicle_index >= 0) {
        VehiclePadVehicleVars *vehicle_vars;

        vehicle = moby_array + pad_vars->vehicle_index * 256;
        vehicle_vars = *(struct VehiclePadVehicleVars **)&vehicle->pvar;
        any_team = vehicle_vars->any_team;
        vehicle_team = team_code_table[0]->tbl[vehicle_vars->team];
        if (mp_match_settings_l40->mode == 2) {
            any_team = 1;
        } else if (mp_match_settings_l40->mode == 1) {
            any_team = 0;
        }
    }
    for (player_index = 0; player_index < *mp_local_player_count; player_index++) {
        player = hero_local_get(player_index);
        timer_tick_short((u8 *)pad_vars + 0x40 + player->local_player * 2);
        if (player != 0) {
            pad_vars->standing_player[player->local_player] = 0;
            if (player->unk_2CC == (s32)pad) {
                if ((Decode_004133A8(player->state_type) ^ 0x14) != 0) {
                    if ((u8)IsState_004133A8(player, 0x31)) {
                        continue;
                    }
                    if (player->air_frames < 0xC && D_L40_003AA6E0[player->player_index].unk_00 != 5) {
                        flag = player->unk_251C != 0;
                        pad_vars->standing_player[player->local_player] = (s32)player;
                        if ((any_team != 0 || vehicle_team == player->team) && flag == 0) {
                            D_L40_003AA6E0[player->player_index].unk_00 = 4;
                            D_L40_003AA6E0[player->player_index].unk_08 = 10;
                            if (vehicle != 0) {
                                pad_vars->prompt_text[player->local_player] = 0xA40;
                            } else {
                                pad_vars->prompt_text[player->local_player] = 0xA41;
                            }
                            if ((((struct MenuReadButtonsRepeatRecord *)player->pad)->unk_1A4 & 0x10) != 0) {
                                if (guber_event_exists_mp(pad, player->player_index) != 0) {
                                    return;
                                }
                                if ((Decode_004133A8(&player->state) ^ 0x66) == 0) {
                                    return;
                                }
                                {
                                    VehiclePadDecodeBuffer pos;

                                    pos.q = *(vu0_q *)&pad->position;
                                    pos.f[2] = pos.f[2] + 0.2f;
                                    vehicle_pad_event_send_board(pad, player->player_index, &pos, vehicle != 0, player->body_moby->rotation.z);
                                }
                                return;
                            }
                        } else {
                            pad_vars->prompt_text[player->local_player] = -1;
                            if (flag != 0) {
                                if (player->team == vehicle_team) {
                                    pad_vars->prompt_text[player->local_player] = 0x1701;
                                } else if (mp_match_settings_l40->mode == 0) {
                                    pad_vars->prompt_text[player->local_player] = 0xA3F;
                                }
                            } else if (mp_match_settings_l40->mode == 0) {
                                pad_vars->prompt_text[player->local_player] = 0xA3F;
                            }
                        }
                        flag = hud_label_active(player->local_player);
                        if (flag == 0) {
                            if (pad_vars->prompt_timer[player->local_player] == 0 && pad_vars->prompt_text[player->local_player] != -1) {
                                message_show(pad_vars->prompt_text[player->local_player], -1, player->local_player);
                                pad_vars->prompt_timer[player->local_player] = 0x15E;
                                continue;
                            }
                        }
                        if (flag != 0) {
                            if (pad_vars->prompt_timer[player->local_player] < 100) {
                                pad_vars->prompt_timer[player->local_player] = 100;
                            }
                        }
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L40_004133A8 */

LINKER_REMNANT("asm/levels", func_L40_00413968);
