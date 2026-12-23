#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad00[0x20];
    s32 f20;
    s32 f24;
    u8 pad28[4];
    f32 f2C;
} PickupHitRecord;
typedef struct PickupPollVars {
    u8 pad00[0x70];
    s32 f70;
    s32 f74;
    u8 pad78[0xC];
    s32 f84;
} PickupPollVars;
typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0x47];
    PickupPollVars *f68;
    u8 pad6C[0x3C];
    u8 fA8;
} Self_00423310;

typedef union PickupDecodeBuf {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} PickupDecodeBuf;

/* localdecomp:start func_L40_00422A78 */
extern s32 moby_guber_event_find(s32, s32, s32);
/* pickup_event_pending: Tells whether an item pickup has an unsent network event of kind 1 (moby_guber_event_find).
 * @param a0 the pickup moby.
 */
s32 pickup_event_pending(s32 moby) {
    return moby_guber_event_find(moby, 1, 0) != 0;
}
/* localdecomp:end func_L40_00422A78 */

/* localdecomp:start func_L40_00422AA0 */
extern s32 moby_guber_event_new(s32, s32, s32, s32);
extern void guber_event_write(s32, s32 *, s32);

/* pickup_event_send_player: Queues a kind-1 network event (priority 250) for an item pickup and writes the UID of the player who took it.
 * @param a the pickup moby.
 * @param b the player's UID.
 */
void pickup_event_send_player(s32 moby, s32 player_uid) {
    s32 data[4];
    s32 event = moby_guber_event_new(moby, 1, 0, 250);
    data[0] = player_uid;
    guber_event_write(event, data, 4);
}
/* localdecomp:end func_L40_00422AA0 */

/* localdecomp:start func_L40_00422AE8 */
/* pickup_class_to_item_index: Maps a pickup's class id to its item index: 0x1ABA 5, 0x1ABB 4, 0x1ABC 3, 0x1ABD 2, 0x1ABE 7, 0x1AC0 9, 0x1AC1 6, 0x1B09 15, 0x1ABF and 0x1B0A 12; -1 for others.
 * @param a0 the class id.
 */
s32 pickup_class_to_item_index(s32 class_id) {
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
s32 item_index_to_held_class(s32 index) {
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
s32 item_index_to_pickup_class(s32 index)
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
extern s32 item_index_to_held_class(s32 arg0);

/* from rac4-decomp's func_L41_00411AD8 */
/* pickup_class_to_held_class: Maps a pickup moby's class to the class of the thing it grants (0x1ABA to 0x108A, 0x1ABB to 0x1089, 0x1ABC to 0x1096, 0x1ABD to 0x1087, 0x1ABE to 0x10A4, 0x1ABF to 0x10A5, 0x1AC0 to 0x10A7, 0x1AC1 to 0x1098,
 * 0x1AF2 to 0x1AF3, 0x1B09 to 0x1B0C, 0x1B0A to 0x1B0D, 0x1B0B to 0x1B0E; the random pickup 0x1F1E by its item index in pVar +0x80). -1 for others.
 * @param arg0 the pickup moby.
 */
s32 pickup_class_to_held_class(S_422C30_A *moby) {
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
    case 0x1F1E: return item_index_to_held_class(pvar->f80);
    }
    return -1;
}
/* localdecomp:end func_L40_00422C30 */

/* localdecomp:start func_L40_00422D58 */
extern s32 pickup_class_to_item_index(s32);
extern void mp_source_to_stat_slot(s32);
/* pickup_item_slot_info: Passes the pickup's item index (pickup_class_to_item_index of its class) to `mp_source_to_stat_slot` and returns its result.
 * @param p the pickup moby.
 */
void pickup_item_slot_info(u8 *moby) {
    mp_source_to_stat_slot(pickup_class_to_item_index(*(s16 *)(moby + 0xAA)));
}
/* localdecomp:end func_L40_00422D58 */

/* localdecomp:start func_L40_00422D80 */
extern u8 scramble_table[];
extern s32 func_L46_0041CCD0(s32);
extern s32 moby_has_attachment(void *);
extern s32 moby_is_class_1f1e(void *);
extern s32 moby_is_class_1af2(void *);
extern s32 moby_is_class_1b0b(void *);

/* Tells whether a player may take a pickup. The player must be alive (checked through scrambled
   values: state, vehicle flags, health above 0). Weapon ammo, random weapon and special pickups
   (`moby_has_attachment`, 00422540, 00422560) are always allowed; the health pickup
   (`moby_is_class_1af2`) only when health is below the maximum. The static decoders read values the
   game keeps scrambled in the player struct (+0x19E4, +0x19E6, +0x2476, +0x2554). @param player_
   the player @param pickup_ the pickup moby @return 1 when allowed */
s32 player_can_collect_pickup(void *player_, void *pickup_) {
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
            PickupDecodeBuf buf;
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
                    *d++ = scramble_table[m + ((k + i) & 7) * 255];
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
                PickupDecodeBuf buf;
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
                        *d++ = scramble_table[m + ((k + i) & 7) * 255];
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
                    PickupDecodeBuf buf;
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
                            *d++ = scramble_table[m + ((k + i) & 7) * 255];
                        }
                        buf.w[0] ^= (u32)q;
                        buf.w[1] ^= buf.w[0];
                        health = buf.f[1];
                    }
                }
                is_alive = zero < health;
                if ((u8)is_alive) {
                    if (moby_has_attachment(pickup)) {
                        allowed = 1;
                    } else if (moby_is_class_1f1e(pickup)) {
                        allowed = 1;
                    } else if (moby_is_class_1af2(pickup)) {
                        {
                            u8 *q = player + 0x2554;
                            PickupDecodeBuf buf;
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
                                    *d++ = scramble_table[m + ((k + i) & 7) * 255];
                                }
                                buf.w[0] ^= (u32)q;
                                buf.w[1] ^= buf.w[0];
                                max_health = buf.f[1];
                            }
                        }
                        {
                            u8 *q = player + 0x2476;
                            PickupDecodeBuf buf;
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
                                    *d++ = scramble_table[m + ((k + i) & 7) * 255];
                                }
                                buf.w[0] ^= (u32)q;
                                buf.w[1] ^= buf.w[0];
                                health = buf.f[1];
                            }
                        }
                        allowed = health < max_health;
                    } else {
                        if (moby_is_class_1b0b(pickup)) {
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
} PickupEventVars;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0x13];
    u16 f34;
    u8 pad36[0x32];
    PickupEventVars *f68;
    u8 pad6C[0x2C];
    s32 f98;
} PickupMoby;

extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern s32 guber_find_player(s32);
extern void guber_event_read(s32 *, void *, s32);
extern s32 moby_has_attachment(void *);
extern s32 moby_is_class_1f1e(void *);
extern s32 moby_is_class_1af2(void *);
extern s32 moby_is_class_1b0b(void *);
extern void moby_remove_attached(void *);
extern void moby_revive_to_idle(void *, s32, s32);
extern void moby_spawn_attached_child(void *);
extern void pickup_give_to_player(void *, s32);
extern void pickup_collect_effects(void *, s32, s32);
extern void ambient_sound_start(s32, s32, void *, s32);
extern s32 net_time[];

/* from rac4-decomp's func_L41_00411D70 */
/* pickup_event_handler: Handles a network event for an item pickup, by kind (low 4 bits of the first word): 0 respawn or reset (state 1 or 2 back to idle, reads the item index for the random pickup);
 * 1 collected by the player named in the event (give it with pickup_give_to_player, state 6); 2 removed (`moby_revive_to_idle` and the sound-effect call 0x15).
 * @param obj the pickup moby.
 * @param msg the event.
 */
void pickup_event_handler(PickupMoby *moby, s32 *event) {
    u8 item_byte;
    s32 player_uid;
    PickupEventVars *pvar;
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
                pickup_collect_effects(moby, 0, 0);
            } else {
                moby->f98 = 0;
                moby->f34 = flags | 0x41;
                moby_sounds_stop_mp(moby, 1);
                moby_set_state(moby, 4, -1);
            }
            if (moby_is_class_1f1e(moby) != 0) {
                guber_event_read(event, &item_byte, 1);
                pvar->f80 = item_byte;
            }
            if (moby_has_attachment(moby) != 0 || moby_is_class_1b0b(moby) != 0 || moby_is_class_1f1e(moby) != 0) {
                moby_spawn_attached_child(moby);
            }
        }
        break;
    case 1:
        guber_event_read(event, &player_uid, 4);
        player = guber_find_player(player_uid);
        if ((u32)(moby->f20 - 4) < 2) {
            pickup_give_to_player(moby, player);
        }
        moby->f98 = 0;
        moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        moby_remove_attached(moby);
        pvar->f74 = net_time[0];
        moby_set_state(moby, 6, -1);
        break;
    case 2:
        moby_revive_to_idle(moby, -1, 0);
        ambient_sound_start(0x15, 0, moby, 0);
        if (moby_is_class_1af2(moby) != 0) {
            moby_spawn_attached_child(moby);
        }
        break;
    }
}
/* localdecomp:end func_L40_00423120 */

/* localdecomp:start func_L40_00423310 */
extern u8 *damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 func_L47_0041F2F0(void *);
extern void moby_send_use_event(void *, void *);
extern s32 player_can_collect_pickup(void *, void *);
extern void pickup_event_send_player(s32, s32);
extern void pickup_collect_effects(void *, s32, s32);
extern u8 *moby_owner_player(s32);
extern s32 pickup_expire_event_pending(void *);
extern void pickup_send_expire_event(void *);
extern s32 net_time[];
extern s32 *mp_player_table[8] __attribute__((section(".sdata")));

/* pickup_poll_state: Per-frame check of an item pickup's state. State 1 (waiting) turns a hit into a collection effect (pickup_collect_effects); states 4 and 5 look for a player within 2 units who may take it and send the collect event (pickup_event_send_player);
 * state 6 respawns the pickup after its delay (pVar +0x70 in frames).
 * @param self the pickup moby.
 */
s32 pickup_poll_state(Self_00423310 *moby) {
    PickupPollVars *pvar = moby->f68;
    PickupHitRecord *hit = (PickupHitRecord *)damage_queue_get(moby, 0x0B030001, 0);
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
                pickup_collect_effects(moby, 0, (s32)hit);
                send_use = 1;
                moby_set_state(moby, 2, -1);
                attacker = 0;
                if (hit->f20 != 0) {
                    attacker = moby_owner_player(hit->f20);
                    if (attacker != 0 && attacker[0x1A14] == 0) {
                        send_use = 0;
                    }
                }
                if (send_use != 0) {
                    moby_send_use_event(moby, attacker);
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
            player = mp_player_table[i];
            if (player != 0 && vec_distance_squared((u8 *)player + 0xA0, (u8 *)moby + 0x10) < 4.0f && player_can_collect_pickup(player, moby) != 0) {
                pickup_event_send_player((s32)moby, *player);
                break;
            }
        }
        break;
    case 6:
        if (pvar->f84 != 0 && pvar->f70 > 0) {
            if (pvar->f70 < net_time[0] - pvar->f74) {
                if (pickup_expire_event_pending(moby) == 0) {
                    pickup_send_expire_event(moby);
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
s32 pickup_interface_data_none(s32 moby, s32 *data_out, s32 *size_out) {
    *size_out = 0;
    *data_out = 0;
    return 0;
}
/* localdecomp:end func_L40_00423510 */
