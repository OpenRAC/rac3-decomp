#include "common.h"

typedef struct {
    u8 pad00[0x20];
    s32 f20;
    s32 f24;
    u8 pad28[4];
    f32 f2C;
} Obj_00423310;
typedef struct S2_00423310 {
    u8 pad00[0x70];
    s32 f70;
    s32 f74;
    u8 pad78[0xC];
    s32 f84;
} S2_00423310;
typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0x47];
    S2_00423310 *f68;
    u8 pad6C[0x3C];
    u8 fA8;
} Self_00423310;

typedef union Buf_00422D80 {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} Buf_00422D80;

/* localdecomp:start func_L40_00422A78 */
extern s32 func_L39_0066DD30(s32, s32, s32);
/* pickup_event_pending: Tells whether an item pickup has an unsent network event of kind 1 (moby_guber_event_find).
 * @param a0 the pickup moby.
 */
s32 func_L40_00422A78(s32 moby) {
    return func_L39_0066DD30(moby, 1, 0) != 0;
}
/* localdecomp:end func_L40_00422A78 */

/* localdecomp:start func_L40_00422AA0 */
extern s32 func_L39_0066DCC8(s32, s32, s32, s32);
extern void func_L39_00662AA0(s32, s32 *, s32);

/* pickup_event_send_player: Queues a kind-1 network event (priority 250) for an item pickup and writes the UID of the player who took it.
 * @param a the pickup moby.
 * @param b the player's UID.
 */
void func_L40_00422AA0(s32 moby, s32 player_uid) {
    s32 data[4];
    s32 event = func_L39_0066DCC8(moby, 1, 0, 250);
    data[0] = player_uid;
    func_L39_00662AA0(event, data, 4);
}
/* localdecomp:end func_L40_00422AA0 */

/* localdecomp:start func_L40_00422AE8 */
/* pickup_class_to_item_index: Maps a pickup's class id to its item index: 0x1ABA 5, 0x1ABB 4, 0x1ABC 3, 0x1ABD 2, 0x1ABE 7, 0x1AC0 9, 0x1AC1 6, 0x1B09 15, 0x1ABF and 0x1B0A 12; -1 for others.
 * @param a0 the class id.
 */
s32 func_L40_00422AE8(s32 class_id) {
    s32 index;

    index = -1;
    switch (class_id) {
    case 0x1ABA: index = 5; break;
    case 0x1ABD: index = 2; break;
    case 0x1ABC: index = 3; break;
    case 0x1ABB: index = 4; break;
    case 0x1ABE: index = 7; break;
    case 0x1AC0: index = 9; break;
    case 0x1AC1: index = 6; break;
    case 0x1B09: index = 15; break;
    case 0x1ABF: case 0x1B0A:
        index = 12;
        break;
    }
    return index;
}
/* localdecomp:end func_L40_00422AE8 */

/* localdecomp:start func_L40_00422B60 */
/* item_index_to_held_class: Maps an item index to the class id of the item shown in the hand: 2 0x1087, 3 0x1096, 4 0x1089, 5 0x108A, 6 0x1098, 7 0x10A4, 9 0x10A7; -1 for others.
 * @param a0 the item index.
 */
s32 func_L40_00422B60(s32 index) {
    switch (index) {
    case 3: return 0x1096;
    case 2: return 0x1087;
    case 4: return 0x1089;
    case 5: return 0x108A;
    case 6: return 0x1098;
    case 9: return 0x10A7;
    case 7: return 0x10A4;
    case 8: break;
    }
    return -1;
}
/* localdecomp:end func_L40_00422B60 */

/* localdecomp:start func_L40_00422BC8 */
/* item_index_to_pickup_class: Maps an item index back to its pickup class id (the inverse of pickup_class_to_item_index for 2 to 7 and 9); -1 for others.
 * @param index the item index.
 */
s32 func_L40_00422BC8(s32 index)
{
    switch (index) {
    case 3: return 0x1ABC;
    case 2: return 0x1ABD;
    case 4: return 0x1ABB;
    case 5: return 0x1ABA;
    case 6: return 0x1AC1;
    case 9: return 0x1AC0;
    case 7: return 0x1ABE;
    case 8: break;
    }
    return -1;
}
/* localdecomp:end func_L40_00422BC8 */

/* localdecomp:start func_L40_00422C30 */
typedef struct S_422C30_B {
    char _p0[0x80];
    s32 f80;
} S_422C30_B;
typedef struct S_422C30_A {
    char _p0[0x68];
    S_422C30_B *f68;
    char _p6C[0xAA - 0x6C];
    s16 fAA;
} S_422C30_A;
extern s32 func_L40_00422B60(s32 arg0);

/* from rac4-decomp's func_L41_00411AD8 */
/* pickup_class_to_held_class: Maps a pickup moby's class to the class of the thing it grants (0x1ABA to 0x108A, 0x1ABB to 0x1089, 0x1ABC to 0x1096, 0x1ABD to 0x1087, 0x1ABE to 0x10A4, 0x1ABF to 0x10A5, 0x1AC0 to 0x10A7, 0x1AC1 to 0x1098,
 * 0x1AF2 to 0x1AF3, 0x1B09 to 0x1B0C, 0x1B0A to 0x1B0D, 0x1B0B to 0x1B0E; the random pickup 0x1F1E by its item index in pVar +0x80). -1 for others.
 * @param arg0 the pickup moby.
 */
s32 func_L40_00422C30(S_422C30_A *moby) {
    S_422C30_B *pvar = moby->f68;
    switch (moby->fAA) {
    case 0x1ABA: return 0x108A;
    case 0x1ABB: return 0x1089;
    case 0x1ABC: return 0x1096;
    case 0x1ABD: return 0x1087;
    case 0x1ABE: return 0x10A4;
    case 0x1ABF: return 0x10A5;
    case 0x1AC0: return 0x10A7;
    case 0x1AC1: return 0x1098;
    case 0x1AF2: return 0x1AF3;
    case 0x1B09: return 0x1B0C;
    case 0x1B0A: return 0x1B0D;
    case 0x1B0B: return 0x1B0E;
    case 0x1F1E: return func_L40_00422B60(pvar->f80);
    }
    return -1;
}
/* localdecomp:end func_L40_00422C30 */

/* localdecomp:start func_L40_00422D58 */
extern s32 func_L40_00422AE8(s32);
extern void func_L39_00672118(s32);
/* pickup_item_slot_info: Passes the pickup's item index (pickup_class_to_item_index of its class) to func_L39_00672118 and returns its result.
 * @param p the pickup moby.
 */
void func_L40_00422D58(u8 *moby) {
    func_L39_00672118(func_L40_00422AE8(*(s16 *)(moby + 0xAA)));
}
/* localdecomp:end func_L40_00422D58 */

/* localdecomp:start func_L40_00422D80 */
extern u8 D_L40_003BFE20[];
extern s32 func_L46_0041CCD0(s32);
extern s32 func_L40_004224E0(void *);
extern s32 func_L40_00422540(void *);
extern s32 func_L40_00422550(void *);
extern s32 func_L40_00422560(void *);

/* Tells whether a player may take a pickup. The player must be alive (checked through scrambled
   values: state, vehicle flags, health above 0). Weapon ammo, random weapon and special pickups
   (func_L40_004224E0, 00422540, 00422560) are always allowed; the health pickup
   (func_L40_00422550) only when health is below the maximum. The static decoders read values the
   game keeps scrambled in the player struct (+0x19E4, +0x19E6, +0x2476, +0x2554). @param player_
   the player @param pickup_ the pickup moby @return 1 when allowed */
s32 func_L40_00422D80(void *player_, void *pickup_) {
    u8 *player = player_;
    u8 *pickup = pickup_;
    u8 allowed;
    u32 x;
    u32 player_state;
    s16 in_vehicle;
    u8 *p;
    f32 health;
    f32 max_health;

    allowed = func_L46_0041CCD0((s32)pickup) ^ 1;
    if (allowed) {
        {
            u8 *q = player + 0x19E6;
            Buf_00422D80 buf;
            s32 n, k, m, i;
            u8 *d;
            if (*q == 0) {
                x = 0;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
                }
                buf.w[0] ^= (u32)q;
                buf.w[1] ^= buf.w[0];
                x = buf.w[1];
            }
        }
        if ((x ^ 20) != 0) {
            p = *(u8 **)(player + 0x2530);
            if (p != 0 && p[0x27B] != 0) {
                in_vehicle = 0;
            {
                u8 *q = player + 0x19E4;
                Buf_00422D80 buf;
                s32 n, k, m, i;
                u8 *d;
                if (*q == 0) {
                    player_state = 0;
                } else {
                    n = *q;
                    k = ((u32)q - n) & 7;
                    m = n + 1;
                    d = buf.b;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
                    }
                    buf.w[0] ^= (u32)q;
                    buf.w[1] ^= buf.w[0];
                    player_state = buf.w[1];
                }
            }
                if ((player_state ^ 0x31) == 0) {
                    in_vehicle++;
                }
            } else {
                in_vehicle = 0;
            }
            if (!(u8)in_vehicle) {
                f32 zero = 0.0f;
                s16 is_alive;
                {
                    u8 *q = player + 0x2476;
                    Buf_00422D80 buf;
                    s32 n, k, m, i;
                    u8 *d;
                    if (*q == 0) {
                        health = zero;
                    } else {
                        n = *q;
                        k = ((u32)q - n) & 7;
                        m = n + 1;
                        d = buf.b;
                        for (i = 0; i < 40; i += 5) {
                            *d++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
                        }
                        buf.w[0] ^= (u32)q;
                        buf.w[1] ^= buf.w[0];
                        health = buf.f[1];
                    }
                }
                is_alive = zero < health;
                if ((u8)is_alive) {
                    if (func_L40_004224E0(pickup)) {
                        allowed = 1;
                    } else if (func_L40_00422540(pickup)) {
                        allowed = 1;
                    } else if (func_L40_00422550(pickup)) {
                        {
                            u8 *q = player + 0x2554;
                            Buf_00422D80 buf;
                            s32 n, k, m, i;
                            u8 *d;
                            if (*q == 0) {
                                max_health = 0.0f;
                            } else {
                                n = *q;
                                k = ((u32)q - n) & 7;
                                m = n + 1;
                                d = buf.b;
                                for (i = 0; i < 40; i += 5) {
                                    *d++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
                                }
                                buf.w[0] ^= (u32)q;
                                buf.w[1] ^= buf.w[0];
                                max_health = buf.f[1];
                            }
                        }
                        {
                            u8 *q = player + 0x2476;
                            Buf_00422D80 buf;
                            s32 n, k, m, i;
                            u8 *d;
                            if (*q == 0) {
                                health = 0.0f;
                            } else {
                                n = *q;
                                k = ((u32)q - n) & 7;
                                m = n + 1;
                                d = buf.b;
                                for (i = 0; i < 40; i += 5) {
                                    *d++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
                                }
                                buf.w[0] ^= (u32)q;
                                buf.w[1] ^= buf.w[0];
                                health = buf.f[1];
                            }
                        }
                        allowed = health < max_health;
                    } else {
                        if (func_L40_00422560(pickup)) {
                            allowed = 1;
                        }
                    }
                }
            }
        }
    }
    return allowed;
}
/* localdecomp:end func_L40_00422D80 */

/* localdecomp:start func_L40_00423120 */
typedef struct {
    u8 pad00[0x30];
    s32 f30;
    u8 pad34[0x40];
    s32 f74;
    u8 pad78[8];
    s32 f80;
} S2_423120;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0x13];
    u16 f34;
    u8 pad36[0x32];
    S2_423120 *f68;
    u8 pad6C[0x2C];
    s32 f98;
} Obj_423120;

extern void func_L01_004450F0(void *, s32, s32);
extern void func_L39_005F2FF8(void *, s32);
extern s32 func_L39_0061BFB0(s32);
extern void func_L39_00662B18(s32 *, void *, s32);
extern s32 func_L40_004224E0(void *);
extern s32 func_L40_00422540(void *);
extern s32 func_L40_00422550(void *);
extern s32 func_L40_00422560(void *);
extern void func_L40_00422570(void *);
extern void func_L40_00422678(void *, s32, s32);
extern void func_L40_00423CB0(void *);
extern void func_L40_00423E90(void *, s32);
extern void func_L40_00424540(void *, s32, s32);
extern void func_L40_004C5C78(s32, s32, void *, s32);
extern s32 D_001A5DF8[];

/* from rac4-decomp's func_L41_00411D70 */
/* pickup_event_handler: Handles a network event for an item pickup, by kind (low 4 bits of the first word): 0 respawn or reset (state 1 or 2 back to idle, reads the item index for the random pickup);
 * 1 collected by the player named in the event (give it with pickup_give_to_player, state 6); 2 removed (func_L40_00422678 and the sound-effect call 0x15).
 * @param obj the pickup moby.
 * @param msg the event.
 */
void func_L40_00423120(Obj_423120 *moby, s32 *event) {
    u8 item_byte;
    s32 player_uid;
    S2_423120 *pvar;
    u32 type;
    s32 player;
    type = *event & 0xF;
    pvar = moby->f68;
    switch (type) {
    case 0:
        if ((u32)(moby->f20 - 1) < 2) {
            u16 flags;
            pvar->f30 = 0;
            flags = moby->f34 & 0xEFFF;
            moby->f34 = flags;
            if (moby->f20 == 1) {
                func_L40_00424540(moby, 0, 0);
            } else {
                moby->f98 = 0;
                moby->f34 = flags | 0x41;
                func_L39_005F2FF8(moby, 1);
                func_L01_004450F0(moby, 4, -1);
            }
            if (func_L40_00422540(moby) != 0) {
                func_L39_00662B18(event, &item_byte, 1);
                pvar->f80 = item_byte;
            }
            if (func_L40_004224E0(moby) != 0 || func_L40_00422560(moby) != 0 || func_L40_00422540(moby) != 0) {
                func_L40_00423CB0(moby);
            }
        }
        break;
    case 1:
        func_L39_00662B18(event, &player_uid, 4);
        player = func_L39_0061BFB0(player_uid);
        if ((u32)(moby->f20 - 4) < 2) {
            func_L40_00423E90(moby, player);
        }
        moby->f98 = 0;
        moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
        func_L39_005F2FF8(moby, 1);
        func_L40_00422570(moby);
        pvar->f74 = D_001A5DF8[0];
        func_L01_004450F0(moby, 6, -1);
        break;
    case 2:
        func_L40_00422678(moby, -1, 0);
        func_L40_004C5C78(0x15, 0, moby, 0);
        if (func_L40_00422550(moby) != 0) {
            func_L40_00423CB0(moby);
        }
        break;
    }
}
/* localdecomp:end func_L40_00423120 */

/* localdecomp:start func_L40_00423310 */
extern u8 *func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L47_0041F2F0(void *);
extern void func_L40_00422870(void *, void *);
extern s32 func_L40_00422D80(void *, void *);
extern void func_L40_00422AA0(s32, s32);
extern void func_L40_00424540(void *, s32, s32);
extern u8 *func_L39_0061CF40(s32);
extern s32 func_L39_00560220(void *);
extern void func_L39_00560308(void *);
extern s32 D_001A5DF8[];
extern s32 *D_L40_00249330[8] __attribute__((section(".sdata")));

/* pickup_poll_state: Per-frame check of an item pickup's state. State 1 (waiting) turns a hit into a collection effect (pickup_collect_effects); states 4 and 5 look for a player within 2 units who may take it and send the collect event (pickup_event_send_player);
 * state 6 respawns the pickup after its delay (pVar +0x70 in frames).
 * @param self the pickup moby.
 */
s32 func_L40_00423310(Self_00423310 *moby) {
    S2_00423310 *pvar = moby->f68;
    Obj_00423310 *hit = (Obj_00423310 *)func_L01_00447490(moby, 0x0B030001, 0);
    s32 i;
    s32 send_use;
    u8 *attacker;
    s32 *player;

    if (hit != 0) {
        if (hit->f24 == 0x2000000) {
            hit = 0;
        }
    }
    moby->fA8 = 0xFF;
    switch (moby->f20) {
    case 1:
        if (hit != 0 && 0.0f < hit->f2C) {
            if (func_L47_0041F2F0(moby) == 0) {
                func_L40_00424540(moby, 0, (s32)hit);
                send_use = 1;
                func_L01_004450F0(moby, 2, -1);
                attacker = 0;
                if (hit->f20 != 0) {
                    attacker = func_L39_0061CF40(hit->f20);
                    if (attacker != 0 && attacker[0x1A14] == 0) {
                        send_use = 0;
                    }
                }
                if (send_use != 0) {
                    func_L40_00422870(moby, attacker);
                }
            }
        }
        break;
    case 2:
    case 3:
        break;
    case 4:
    case 5:
        for (i = 0; i < 8; i++) {
            player = D_L40_00249330[i];
            if (player != 0 && func_L01_0040E548((u8 *)player + 0xA0, (u8 *)moby + 0x10) < 4.0f && func_L40_00422D80(player, moby) != 0) {
                func_L40_00422AA0((s32)moby, *player);
                break;
            }
        }
        break;
    case 6:
        if (pvar->f84 != 0 && pvar->f70 > 0) {
            if (pvar->f70 < D_001A5DF8[0] - pvar->f74) {
                if (func_L39_00560220(moby) == 0) {
                    func_L39_00560308(moby);
                }
            }
        }
        break;
    }
    return 0;
}
/* localdecomp:end func_L40_00423310 */

/* localdecomp:start func_L40_00423510 */
/* pickup_interface_data_none: Class interface lookup with no data: sets both outputs to 0 and returns 0.
 * @param arg0 the moby (not used).
 * @param arg1 receives 0.
 * @param arg2 receives 0.
 */
s32 func_L40_00423510(s32 moby, s32 *data_out, s32 *size_out) {
    *size_out = 0;
    *data_out = 0;
    return 0;
}
/* localdecomp:end func_L40_00423510 */
