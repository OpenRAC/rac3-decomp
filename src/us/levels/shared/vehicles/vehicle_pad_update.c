#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/shared_audio_records.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"
#include "structs/mp_match.h"

/*
 * NTSC-U version of `vehicle_pad_update` in src/levels/shared/vehicles/vehicle_pad_net_event.c.
 * Constants changed from PAL to NTSC-U: 12 -> 14; 350 -> 420; 100 -> 120 (twice).
 */
extern u8 *moby_array_base_us;

/* localdecomp:start func_L40_00412B88 */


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

extern struct MpMatchSettings *D_L40_002417C0;
extern s32 *D_L40_002412A0;
extern struct TeamCodeTable *team_code_table_us[];
extern VehiclePadNetEventView D_L40_003AA820[];
extern u8 scramble_table_us[];
__asm__(".extern D_L40_002417C0, 16");
__asm__(".extern D_L40_002412A0, 16");
__asm__(".extern D_L40_002485DC, 16");

static __inline__ u32 Decode_004133A8(u8 *q) {
    VehiclePadDecodeBuffer buf;
    s32 n, k, m, i;
    u32 r;
    u8 *d;

    if (*q == 0) {
        r = 0;
    } else {
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = scramble_table_us[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
    buf.w[1] ^= buf.w[0];
        r = buf.w[1];
    }
    return r;
}

static __inline__ s32 IsState_004133A8(struct MpHero *o, u32 st) {
    u8 r;

    if (o->own_camera != 0) {
        r = 0;
        if ((((u8 *)o->own_camera))[0x27B] != 0 && (Decode_004133A8(&o->state) ^ st) == 0) {
            r |= 1;
        }
    } else {
        r = 0;
    }
    return r;
}

/*
 * Update of a vehicle pad (the place a player calls for or climbs into a vehicle): state 0 hides
 * itself when the settings byte `mp_match_settings_l40` +0x195 is 0, else makes its guber; state 1
 * each frame looks at the local players that stand on it (player +0x2CC is the pad) and are not in
 * the states 0x31 / dying: a player of the right team (setting +0x180 says whether team matters)
 * gets the prompt text 0xA40 (vehicle present) or 0xA41 (none), other players 0x1701 or 0xA3F, and
 * on the button (+0x1A4 bit 0x10) vehicle_pad_event_send_board runs. The prompt shows for 0x1A4
 * frames.
 * @param pad the pad moby.
 */
void vehicle_pad_update_us(struct Moby *self) {
    extern void moby_remove_us(void *);
    extern void moby_make_guber(void *, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern struct MpHero *hero_local_get_us(s32);
    extern void timer_tick_short_us(void *);
    extern s32 guber_event_exists_mp(void *, s32);
    extern void vehicle_pad_event_send_board(void *, s32, void *, s32, f32);
    extern s32 hud_label_active(s32);
    extern void message_show(s32, s32, s32);
    VehiclePadVars *s3;
    struct MpHero *s0;
    s32 fp;
    s32 s7;
    s32 s5;
    s32 a1;
    struct Moby *ent;
    s32 j;

    s3 = self->pvar;
    if (self->state_time < 0x7FFD) {
        self->state_time = self->state_time + 1;
    }
    switch (self->state) {
    case 0:
        if (D_L40_002417C0->options.vehicle_pads == 0) {
            moby_remove_us(self);
            return;
        }
        moby_make_guber(self, -1, 1);
        for (j = 3; j >= 0; j--) {
            s3->prompt_timer[j] = 0;
        }
        moby_set_state(self, 1, -1);
        return;
    case 1:
        break;
    default:
        return;
    }
    if (s3->unk_00 == -1) {
        return;
    }
    fp = -1;
    ent = 0;
    s7 = 1;
    if (s3->vehicle_index >= 0) {
        VehiclePadVehicleVars *sb;

        ent = moby_array_base_us + s3->vehicle_index * 256;
        sb = *(struct VehiclePadVehicleVars **)&ent->pvar;
        s7 = sb->any_team;
        fp = team_code_table_us[0]->tbl[sb->team];
        if (D_L40_002417C0->mode == 2) {
            s7 = 1;
        } else if (D_L40_002417C0->mode == 1) {
            s7 = 0;
        }
    }
    for (s5 = 0; s5 < *D_L40_002412A0; s5++) {
        s0 = hero_local_get_us(s5);
        timer_tick_short_us((u8 *)s3 + 0x40 + s0->local_player * 2);
        if (s0 != 0) {
            s3->standing_player[s0->local_player] = 0;
            if (s0->unk_2CC == (s32)self) {
                if ((Decode_004133A8(s0->state_type) ^ 0x14) != 0) {
                    if ((u8)IsState_004133A8(s0, 0x31)) {
                        continue;
                    }
                    if (s0->air_frames < 0xE && D_L40_003AA820[s0->player_index].unk_00 != 5) {
                        a1 = s0->unk_251C != 0;
                        s3->standing_player[s0->local_player] = (s32)s0;
                        if ((s7 != 0 || fp == s0->team) && a1 == 0) {
                            D_L40_003AA820[s0->player_index].unk_00 = 4;
                            D_L40_003AA820[s0->player_index].unk_08 = 10;
                            if (ent != 0) {
                                s3->prompt_text[s0->local_player] = 0xA40;
                            } else {
                                s3->prompt_text[s0->local_player] = 0xA41;
                            }
                            if ((((struct MenuReadButtonsRepeatRecord *)s0->pad)->unk_1A4 & 0x10) != 0) {
                                if (guber_event_exists_mp(self, s0->player_index) != 0) {
                                    return;
                                }
                                if ((Decode_004133A8(&s0->state) ^ 0x66) == 0) {
                                    return;
                                }
                                {
                                    VehiclePadDecodeBuffer pos;

                                    pos.q = *(vu0_q *)&self->position;
                                    pos.f[2] = pos.f[2] + 0.2f;
                                    vehicle_pad_event_send_board(self, s0->player_index, &pos, ent != 0, s0->body_moby->rotation.z);
                                }
                                return;
                            }
                        } else {
                            s3->prompt_text[s0->local_player] = -1;
                            if (a1 != 0) {
                                if (s0->team == fp) {
                                    s3->prompt_text[s0->local_player] = 0x1701;
                                } else if (D_L40_002417C0->mode == 0) {
                                    s3->prompt_text[s0->local_player] = 0xA3F;
                                }
                            } else if (D_L40_002417C0->mode == 0) {
                                s3->prompt_text[s0->local_player] = 0xA3F;
                            }
                        }
                        a1 = hud_label_active(s0->local_player);
                        if (a1 == 0) {
                            if (s3->prompt_timer[s0->local_player] == 0 && s3->prompt_text[s0->local_player] != -1) {
                                message_show(s3->prompt_text[s0->local_player], -1, s0->local_player);
                                s3->prompt_timer[s0->local_player] = 0x1A4;
                                continue;
                            }
                        }
                        if (a1 != 0) {
                            if (s3->prompt_timer[s0->local_player] < 120) {
                                s3->prompt_timer[s0->local_player] = 120;
                            }
                        }
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L40_00412B88 */
