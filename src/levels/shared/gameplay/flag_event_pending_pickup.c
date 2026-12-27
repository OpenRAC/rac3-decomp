#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L40_00430068 */
extern s32 moby_guber_event_find(s32, s32, s32);
/*
 * 1 when the flag moby has a queued pickup event (kind 0).
 * @return 1 or 0.
 */
s32 flag_event_pending_pickup(s32 flag) {
    return moby_guber_event_find(flag, 0, 0) != 0;
}
/* localdecomp:end func_L40_00430068 */

/* localdecomp:start func_L40_00430090 */
extern s32 moby_guber_event_new(s32 a0, s32 a1, s32 a2, s32 a3);
extern void guber_event_write(s32 a0, void *a1, s32 a2);
/*
 * Sends the flag's pickup event (kind 0, delay 250) naming the player slot that touched it.
 * @param flag the flag moby
 * @param player_index the taker's slot.
 */
void flag_event_send_pickup(s32 flag, s32 player_index) {
    s32 payload;
    s32 event = moby_guber_event_new(flag, 0, 0, 250);
    payload = player_index;
    guber_event_write(event, &payload, 4);
}
/* localdecomp:end func_L40_00430090 */

/* localdecomp:start func_L40_004300D8 */
/*
 * 1 when the flag has a queued return or score event (kind 1).
 * @return 1 or 0.
 */
s32 flag_event_pending_return(s32 flag) {
    return moby_guber_event_find(flag, 1, 0) != 0;
}
/* localdecomp:end func_L40_004300D8 */

/* localdecomp:start func_L40_00430100 */
extern s32 moby_guber_event_new(s32, s32, s32, s32);
/*
 * Sends the flag's return event (kind 1, no delay) with two bytes: scored (1 when the carrier
 * captured it, 0 when it is only returned) and the player slot (255 for none, e.g. a timeout).
 * @param flag the flag moby
 * @param scored 1 for a capture
 * @param player_index slot of the player, or 255.
 */
void flag_event_send_return(s32 flag, s32 scored, u8 player_index) {
    u8 payload[4];
    s32 event = moby_guber_event_new(flag, 1, 0, 0);
    payload[0] = scored;
    ((void (*)(s32, u8 *, s32))guber_event_write)(event, payload, 1);
    payload[0] = player_index;
    ((void (*)(s32, u8 *, s32))guber_event_write)(event, payload, 1);
}
/* localdecomp:end func_L40_00430100 */

/* localdecomp:start func_L40_00430170 */
/*
 * 1 when the flag has a queued drop event (kind 2).
 * @return 1 or 0.
 */
s32 flag_event_pending_drop(s32 flag) {
    return moby_guber_event_find(flag, 2, 0) != 0;
}
/* localdecomp:end func_L40_00430170 */

/* localdecomp:start func_L40_00430198 */

/*
 * Sends the flag's drop event (kind 2, delay 250) with the flag's current position (16 bytes),
 * where the carrier let it fall.
 * @param flag the flag moby.
 */
void flag_event_send_drop(u8 *flag) {
    ((void (*)(void *, u8 *, s32))guber_event_write)(((void * (*)(u8 *, s32, s32, s32))moby_guber_event_new)(flag, 2, 0, 250), flag + 16, 16);
}
/* localdecomp:end func_L40_00430198 */

/* localdecomp:start func_L40_004301D8 */


extern u8 *mp_player_table[8] __attribute__((section(".sdata")));
extern struct SiegeMatchState siege_match_state;
extern s32 net_time[];
extern s32 *local_player_count_ptr;
extern void guber_event_read(u8 *, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void hero_drop_flag_mp(void *, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 vec_length(void *);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void message_show(s32, s32, s32);

static __inline__ void read_004301D8(u8 *pkt, void *dst, s32 n)
{
    guber_event_read(pkt, dst, n);
}

/*
 * Handles the Capture the Flag flag's guber events. Kind 0 (pickup): the player slot becomes its
 * carrier (pVar +0x10, the player gets +0x251C and a carry flag), state 2, message 0x1411 or
 * 0x1412 by flag colour (pVar +0x14). Kind 1 (return or score): puts it back at its home position
 * (pVar +0x00 and +0x20), frees the carrier, and for a capture counts the player in the stat table
 * `siege_match_state` +0x48 and the team score, messages 0x13D5 / 0x13D6; otherwise counts a
 * return, messages 0x1415 / 0x1416. Kind 2 (drop): reads the position, state 1 there, copies the
 * carrier's orientation and message 0x1413 / 0x1414. All three play a sound of class 0x1C2F and
 * print the message on each local screen.
 * @param flag the flag moby
 * @param event the event.
 */
void flag_net_event(struct Moby *flag, u8 *event)
{
    struct FlagNetEventVars *vars = flag->pvar;
    struct {
        u8 a;
        u8 b;
    } flags;
    vu0_v4 rotation_or_position;
    vu0_v4 home_rotation;
    s32 player_slot;
    s32 msg = -1;
    s32 snd = -1;
    struct MpHero *carrier;
    s32 i;

    switch (*(u32 *)event & 0xF) {
    case 0:
        read_004301D8(event, &player_slot, 4);
        moby_set_state(flag, 2, -1);
        vars->player_slot = player_slot;
        {
            struct MpHero *e = mp_player_table[player_slot];

            if (e != 0) {
                e->no_hold = 1;
                e->unk_251C = flag;
            }
        }
        msg = 0x1411;
        if (vars->unk_14 == 0) {
            msg = 0x1412;
        }
        snd = 0;
        break;
    case 1:
        read_004301D8(event, &flags.a, 1);
        read_004301D8(event, &flags.b, 1);
        *(vu0_v4 *)&flag->position = *(vu0_v4 *)&vars->unk_00;
        *(vu0_v4 *)&flag->rotation = *(vu0_v4 *)&vars->rotation_or_position;
        if (vars->player_slot >= 0) {
            struct MpHero *e = mp_player_table[vars->player_slot];

            if (e != 0) {
                hero_drop_flag_mp(e, 1);
            }
        }
        vars->player_slot = -1;
        if (flags.a != 0) {
            snd = 3;
            if (flags.b != 0xFF) {
                struct SiegeMatchState *d = &siege_match_state;
                u8 *q = d->unk_48;
                u8 *p = &q[flags.b];
                if (*p < 0xFE) {
                    (*p)++;
                }
            }
            if (vars->unk_14 == 0) {
                msg = 0x13D5;
                siege_match_state.unk_210[3]++;
            } else {
                msg = 0x13D6;
                siege_match_state.unk_210[2]++;
            }
        } else {
            if (flags.b != 0xFF) {
                struct SiegeMatchState *d = &siege_match_state;
                u8 *q = d->unk_50;
                u8 *p = &q[flags.b];
                snd = 2;
                if (*p < 0xFE) {
                    (*p)++;
                }
            }
            msg = 0x1416;
            if (vars->unk_14 == 0) {
                msg = 0x1415;
            }
        }
        rotation_or_position = *(vu0_v4 *)&vars->rotation_or_position;
        rotation_or_position.y += -1.5707964f;
        mat3_from_euler_vu0(flag->matrix, &rotation_or_position);
        vars->unk_1C = net_time[0];
        moby_set_state(flag, 1, -1);
        break;
    case 2: {
        s32 snap = 1;

        read_004301D8(event, &rotation_or_position, 0x10);
        snd = 1;
        moby_set_state(flag, 1, -1);
        *(vu0_v4 *)&flag->position = rotation_or_position;
        if (vars->player_slot >= 0 && (carrier = mp_player_table[vars->player_slot]) != 0) {
            hero_drop_flag_mp(carrier, 1);
            if (vec_length(carrier->body_moby->matrix) > 0.99f && vec_length(&carrier->body_moby->matrix[1]) > 0.99f) {
                snap = 0;
                *(vu0_v4 *)&flag->matrix[0] = carrier->body_moby->matrix[2];
                *(vu0_v4 *)&flag->matrix[1] = carrier->body_moby->matrix[1];
                *(vu0_v4 *)&flag->matrix[2] = carrier->body_moby->matrix[0];
            }
        }
        msg = 0x1413;
        if (vars->unk_14 == 0) {
            msg = 0x1414;
        }
        if (snap) {
            home_rotation = *(vu0_v4 *)&vars->rotation_or_position;
            home_rotation.y += -1.5707964f;
            mat3_from_euler_vu0(flag->matrix, &home_rotation);
        }
        vars->unk_1C = net_time[0];
        vars->player_slot = -1;
        break;
    }
    }
    if (snd >= 0) {
        class_sound_play_mp(snd, 0x110, flag, 0x1C2F);
    }
    if (msg >= 0) {
        for (i = 0; i < *local_player_count_ptr; i++) {
            message_show(msg, -1, i);
        }
    }
}
/* localdecomp:end func_L40_004301D8 */

/* localdecomp:start func_L40_004305B0 */
f32 vec_distance_squared(void *, void *);

/*
 * 1 when the flag has no carrier (pVar +0x10 is -1) and sits within 2 of its home position (pVar
 * +0x00).
 * @return 1 or 0.
 */
s32 flag_is_at_home(struct Moby *flag) {
    s32 at_home;
    struct FlagVars *vars;

    vars = flag->pvar;
    at_home = 0;
    if (((vars->unk_10) == -1) && (vec_distance_squared(&flag->position, vars) < 4.0f)) {
        at_home = 1;
    }
    return at_home;
}
/* localdecomp:end func_L40_004305B0 */

/* localdecomp:start func_L40_00430608 */
extern f32 vec_distance_squared(void *, void *);
extern s32 flag_event_pending_pickup(s32 a0);
extern void flag_event_send_pickup(s32 a0, s32 a1);
extern s32 flag_event_pending_return(s32 a0);
extern void flag_event_send_return(s32 a0, s32 a1, u8 a2);
extern s32 flag_is_at_home(struct Moby *arg0);
extern u8 scramble_table[];
extern f32 ctf_flag_touch_radius;

/* Returns the 32-bit value hidden behind a scrambled byte: the byte selects eight entries of the
   key table `scramble_table`, which are then XORed with the byte's address. A zero byte means 0. */
static __inline__ s32 decode_00430608(u8 *scrambled)
{
    union {
        u8 bytes[8];
        u32 words[2];
    } decoded;
    u8 *out;
    s32 step;
    s32 key_index;
    s32 key_offset;

    if (*scrambled == 0) {
        return 0;
    }
    out = decoded.bytes;
    step = 0;
    key_index = *scrambled + 1;
    key_offset = ((s32)scrambled - *scrambled) & 7;
    do {
        *out++ = scramble_table[key_index + ((key_offset + step) & 7) * 255];
        step += 5;
    } while (step < 40);
    decoded.words[0] ^= (u32)scrambled;
    decoded.words[1] ^= decoded.words[0];
    return decoded.words[1];
}

/*
 * Returns 1 when the player should not touch the flag: he has an object whose byte +0x27B is set
 * and his state is the given one.
 */
static __inline__ s32 ignored_00430608(struct MpPlayerTableRecord *player, u32 state)
{
    u8 ignored;

    if (player->unk_2530 != 0) {
        ignored = 0;
        if (((u8 *)player->unk_2530)[0x27B] != 0 && (decode_00430608(player->unk_19E4) ^ state) == 0) {
            ignored |= 1;
        }
    } else {
        ignored = 0;
    }
    return ignored;
}

/*
 * The flag's touch check, run in state 1 (on the ground or at home) when skip is 0: once 1500 ms
 * have passed since its last event (and 40000 ms away from home returns it by
 * flag_event_send_return) it scans the eight players: a living player (+0x19E6 is not 0x14, +0x350
 * at least 0x97) who is on foot, not in vehicle state 0x31 and not riding a class 0x10C3 moby,
 * within range `ctf_flag_touch_radius`, takes the flag when on the other team
 * (flag_event_send_pickup), or returns it when on its team and the flag is away from home
 * (flag_event_send_return).
 * @param flag the flag moby
 * @param skip non-zero to do nothing
 * @return 0.
 */
s32 flag_think_touch(struct Moby *flag, s32 skip)
{
    struct FlagVars *vars = flag->pvar;
    struct MpPlayerTableRecord *player;
    struct Moby *ridden_moby;
    s32 player_slot;
    s32 may_scan;
    u8 ignore;
    f32 range;

    if (skip == 0) {
        if (flag->state != 1) {
            return 0;
        }
        if (!flag_event_pending_return((s32)flag) && !flag_event_pending_pickup((s32)flag) && net_time[0] > vars->unk_1C + 1500) {
            may_scan = 1;
            if (vars->unk_1C + 40000 < net_time[0] && !flag_is_at_home(flag)) {
                flag_event_send_return((s32)flag, 0, 255);
                may_scan = 0;
            }
            if (may_scan) {
                for (player_slot = 0; player_slot < 8; player_slot++) {
                    player = mp_player_table[player_slot];
                    if (!player) {
                        continue;
                    }
                    if ((decode_00430608(player->unk_19E6) ^ 20) == 0) {
                        continue;
                    }
                    if (player->unk_350 < 0x97) {
                        continue;
                    }
                    if (player->unk_2528) {
                        continue;
                    }
                    ignore = ignored_00430608(player, 0x31);
                    if (ignore) {
                        continue;
                    }
                    ridden_moby = player->ridden_moby;
                    if (ridden_moby && ridden_moby->oclass == 0x10C3) {
                        continue;
                    }
                    range = ctf_flag_touch_radius;
                    range *= range;
                    if (vec_distance_squared(&flag->position, &player->unk_A0) < range) {
                        if (player->unk_2548 != vars->unk_14) {
                            flag_event_send_pickup((s32)flag, player_slot);
                            return 0;
                        }
                        if (0.1f < vec_distance_squared(vars, &flag->position)) {
                            flag_event_send_return((s32)flag, 0, player->player_index);
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L40_00430608 */
