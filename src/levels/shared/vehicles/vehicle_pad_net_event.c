#include "common.h"

/* localdecomp:start func_L40_004132C8 */
extern void func_L39_00662B18(u8 *, void *, s32);
extern void func_L40_005164F0(u8 *g, void *pos, s32 a2, s32 a3, f32 f);
extern u8 *D_L40_00249330[8] __attribute__((section(".sdata")));
extern u8 *D_L40_0024845C;
__asm__(".extern D_L40_0024845C, 16");

/* vehicle_pad_net_event: reads the pad's board event (kinds 0..7; vehicle_pad_event_send_board): when that player slot exists, player_start_vehicle_board starts it boarding the vehicle moby named by the pad's first var, and stores has_vehicle at player +0x1A15.
 * @param pad the pad moby
 * @param event the event to read */
void func_L40_004132C8(u8 *pad, u8 *event) {
    s32 *pad_vars = *(s32 **)(pad + 0x68);
    s32 position[4];
    s32 player_index;
    f32 facing;
    s32 has_vehicle;

    if ((*(u32 *)event & 0xF) < 8) {
        func_L39_00662B18(event, &player_index, 4);
        func_L39_00662B18(event, position, 16);
        func_L39_00662B18(event, &facing, 4);
        func_L39_00662B18(event, &has_vehicle, 4);
        if (D_L40_00249330[player_index] != 0) {
            func_L40_005164F0(D_L40_00249330[player_index], position, (s32)(D_L40_0024845C + (pad_vars[0] << 8)), 0x32, facing);
            D_L40_00249330[player_index][0x1A15] = has_vehicle;
        }
    }
}
/* localdecomp:end func_L40_004132C8 */

/* localdecomp:start func_L40_004133A8 */
typedef int Q_004133A8 __attribute__((mode(TI)));

typedef union Buf_004133A8 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[4];
    Q_004133A8 q;
} Buf_004133A8;

typedef struct Rec_004133A8 {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padC[0x10];
} Rec_004133A8;

typedef struct Sub_004133A8 {
    u8 pad0[0x1C];
    s32 team;
    u8 pad20[0x20];
    s32 any_team;
} Sub_004133A8;

typedef struct Ent_004133A8 {
    u8 pad0[0x68];
    Sub_004133A8 *p68;
} Ent_004133A8;

typedef struct Own_004133A8 {
    s32 w0;
    u8 pad4[0x18];
    s32 vehicle_index;
    u8 pad20[0x20];
    s16 prompt_timer[4];
    s32 w48[2];
    s32 standing_player[4];
    s32 prompt_text[4];
} Own_004133A8;

extern u8 *D_L40_00241640;
extern s32 *D_L40_00241120;
typedef struct Tab_004133A8 { u8 pad0[0x88]; s32 w88[1]; } Tab_004133A8;
extern Tab_004133A8 *D_L40_0035746C[];
extern Rec_004133A8 D_L40_003AA6E0[];
extern u8 D_L40_003BFE20[];
__asm__(".extern D_L40_00241640, 16");
__asm__(".extern D_L40_00241120, 16");
__asm__(".extern D_L40_0024845C, 16");

/* Unscrambles the byte-keyed value stored at q: gathers 8 bytes from a table picked by the key
   byte and the address, XORs them with the address and returns the second word; 0 when the key
   byte is 0. */
static __inline__ u32 Decode_004133A8(u8 *field) {
    Buf_004133A8 buf;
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
        *out++ = D_L40_003BFE20[base + ((phase + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)field;
    buf.w[1] ^= buf.w[0];
        value = buf.w[1];
    }
    return value;
}

/* Returns 1 when the player has an object at +0x2530 with byte +0x27B set and the scrambled
   state at +0x19E4 equals the given one, else 0. */
static __inline__ s32 IsState_004133A8(u8 *player, u32 state) {
    u8 result;

    if (*(u8 **)(player + 0x2530) != 0) {
        result = 0;
        if ((*(u8 **)(player + 0x2530))[0x27B] != 0 && (Decode_004133A8(player + 0x19E4) ^ state) == 0) {
            result |= 1;
        }
    } else {
        result = 0;
    }
    return result;
}

/* vehicle_pad_update: update of a vehicle pad (the place a player calls for or climbs into a vehicle): state 0 hides itself when the settings byte D_L40_00241640 +0x195 is 0, else makes its guber; state 1 each frame
 * looks at the local players that stand on it (player +0x2CC is the pad) and are not in the states 0x31 / dying: a player of the right team (setting +0x180 says whether team matters) gets the prompt text 0xA40 (vehicle present)
 * or 0xA41 (none), other players 0x1701 or 0xA3F, and on the button (+0x1A4 bit 0x10) vehicle_pad_event_send_board runs. The prompt shows for 0x15E frames.
 * @param pad the pad moby */
void func_L40_004133A8(u8 *pad) {
    extern void func_003C2880(void *);
    extern void func_L39_0066C828(void *, s32, s32);
    extern void func_L01_004450F0(void *, s32, s32);
    extern u8 *func_L39_0061BF38(s32);
    extern void func_0038CB00(void *);
    extern s32 func_L39_006626C8(void *, s32);
    extern void func_L40_00413200(void *, s32, void *, s32, f32);
    extern s32 func_L01_00436620(s32);
    extern void func_L01_00451F60(s32, s32, s32);
    Own_004133A8 *pad_vars;
    u8 *player;
    s32 vehicle_team;
    s32 any_team;
    s32 player_index;
    s32 flag;
    u8 *vehicle;
    s32 j;

    pad_vars = *(Own_004133A8 **)(pad + 0x68);
    if (*(u16 *)(pad + 0x96) < 0x7FFD) {
        *(u16 *)(pad + 0x96) = *(u16 *)(pad + 0x96) + 1;
    }
    switch (pad[0x20]) {
    case 0:
        if (*(s8 *)(D_L40_00241640 + 0x195) == 0) {
            func_003C2880(pad);
            return;
        }
        func_L39_0066C828(pad, -1, 1);
        for (j = 3; j >= 0; j--) {
            pad_vars->prompt_timer[j] = 0;
        }
        func_L01_004450F0(pad, 1, -1);
        return;
    case 1:
        break;
    default:
        return;
    }
    if (pad_vars->w0 == -1) {
        return;
    }
    vehicle_team = -1;
    vehicle = 0;
    any_team = 1;
    if (pad_vars->vehicle_index >= 0) {
        Sub_004133A8 *vehicle_vars;

        vehicle = D_L40_0024845C + pad_vars->vehicle_index * 256;
        vehicle_vars = ((Ent_004133A8 *)vehicle)->p68;
        any_team = vehicle_vars->any_team;
        vehicle_team = D_L40_0035746C[0]->w88[vehicle_vars->team];
        if (*(s32 *)(D_L40_00241640 + 0x180) == 2) {
            any_team = 1;
        } else if (*(s32 *)(D_L40_00241640 + 0x180) == 1) {
            any_team = 0;
        }
    }
    for (player_index = 0; player_index < *D_L40_00241120; player_index++) {
        player = func_L39_0061BF38(player_index);
        func_0038CB00((u8 *)pad_vars + 0x40 + player[0x24C9] * 2);
        if (player != 0) {
            pad_vars->standing_player[player[0x24C9]] = 0;
            if (*(s32 *)(player + 0x2CC) == (s32)pad) {
                if ((Decode_004133A8(player + 0x19E6) ^ 0x14) != 0) {
                    if ((u8)IsState_004133A8(player, 0x31)) {
                        continue;
                    }
                    if (*(s16 *)(player + 0x2DE) < 0xC && D_L40_003AA6E0[*(s32 *)(player + 0x2544)].w0 != 5) {
                        flag = *(s32 *)(player + 0x251C) != 0;
                        pad_vars->standing_player[player[0x24C9]] = (s32)player;
                        if ((any_team != 0 || vehicle_team == *(s32 *)(player + 0x2548)) && flag == 0) {
                            D_L40_003AA6E0[*(s32 *)(player + 0x2544)].w0 = 4;
                            D_L40_003AA6E0[*(s32 *)(player + 0x2544)].w8 = 10;
                            if (vehicle != 0) {
                                pad_vars->prompt_text[player[0x24C9]] = 0xA40;
                            } else {
                                pad_vars->prompt_text[player[0x24C9]] = 0xA41;
                            }
                            if ((*(s32 *)(*(u8 **)(player + 0x2534) + 0x1A4) & 0x10) != 0) {
                                if (func_L39_006626C8(pad, *(s32 *)(player + 0x2544)) != 0) {
                                    return;
                                }
                                if ((Decode_004133A8(player + 0x19E4) ^ 0x66) == 0) {
                                    return;
                                }
                                {
                                    Buf_004133A8 pos;

                                    pos.q = *(Q_004133A8 *)(pad + 0x10);
                                    pos.f[2] = pos.f[2] + 0.2f;
                                    func_L40_00413200(pad, *(s32 *)(player + 0x2544), &pos, vehicle != 0, *(f32 *)(*(u8 **)(player + 0x2524) + 0xF8));
                                }
                                return;
                            }
                        } else {
                            pad_vars->prompt_text[player[0x24C9]] = -1;
                            if (flag != 0) {
                                if (*(s32 *)(player + 0x2548) == vehicle_team) {
                                    pad_vars->prompt_text[player[0x24C9]] = 0x1701;
                                } else if (*(s32 *)(D_L40_00241640 + 0x180) == 0) {
                                    pad_vars->prompt_text[player[0x24C9]] = 0xA3F;
                                }
                            } else if (*(s32 *)(D_L40_00241640 + 0x180) == 0) {
                                pad_vars->prompt_text[player[0x24C9]] = 0xA3F;
                            }
                        }
                        flag = func_L01_00436620(player[0x24C9]);
                        if (flag == 0) {
                            if (pad_vars->prompt_timer[player[0x24C9]] == 0 && pad_vars->prompt_text[player[0x24C9]] != -1) {
                                func_L01_00451F60(pad_vars->prompt_text[player[0x24C9]], -1, player[0x24C9]);
                                pad_vars->prompt_timer[player[0x24C9]] = 0x15E;
                                continue;
                            }
                        }
                        if (flag != 0) {
                            if (pad_vars->prompt_timer[player[0x24C9]] < 100) {
                                pad_vars->prompt_timer[player[0x24C9]] = 100;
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
