#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"

/*
 * NTSC-U version of `flag_net_event` in src/levels/shared/gameplay/flag_event_pending_pickup.c:
 * the frame counter is `net_time_us` on NTSC-U.
 */
/* localdecomp:start func_L40_0042F750 */


extern u8 *mp_player_table_us[8] __attribute__((section(".sdata")));
extern struct SiegeMatchState siege_match_state_us;
extern s32 net_time_us[];
extern s32 *D_L40_002412A0;
extern void guber_event_read(u8 *, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void hero_drop_flag_mp_us(void *, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 vec_length_us(void *);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void message_show(s32, s32, s32);

static __inline__ void read_0042F750(u8 *pkt, void *dst, s32 n)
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
void flag_net_event_us(struct Moby *o, u8 *pkt)
{
    struct FlagNetEventRecord *v = o->pvar;
    struct {
        u8 a;
        u8 b;
    } ab;
    vu0_v4 tmp;
    vu0_v4 tmp2;
    s32 id;
    s32 msg = -1;
    s32 snd = -1;
    struct MpHero *h;
    s32 i;

    switch (*(u32 *)pkt & 0xF) {
    case 0:
        read_0042F750(pkt, &id, 4);
        moby_set_state(o, 2, -1);
        v->mp_player_index = id;
        {
            struct MpHero *e = mp_player_table_us[id];

            if (e != 0) {
                e->no_hold = 1;
                e->unk_251C = o;
            }
        }
        msg = 0x1411;
        if (v->unk_14 == 0) {
            msg = 0x1412;
        }
        snd = 0;
        break;
    case 1:
        read_0042F750(pkt, &ab.a, 1);
        read_0042F750(pkt, &ab.b, 1);
        *(vu0_v4 *)&o->position = *(vu0_v4 *)&v->unk_00;
        *(vu0_v4 *)&o->rotation = *(vu0_v4 *)&v->rotation_or_position;
        if (v->mp_player_index >= 0) {
            u8 *e = mp_player_table_us[v->mp_player_index];

            if (e != 0) {
                hero_drop_flag_mp_us(e, 1);
            }
        }
        v->mp_player_index = -1;
        if (ab.a != 0) {
            snd = 3;
            if (ab.b != 0xFF) {
                struct SiegeMatchState *d = &siege_match_state_us;
                u8 *q = d->unk_48;
                u8 *p = &q[ab.b];
                if (*p < 0xFE) {
                    (*p)++;
                }
            }
            if (v->unk_14 == 0) {
                msg = 0x13D5;
                siege_match_state_us.unk_210[3]++;
            } else {
                msg = 0x13D6;
                siege_match_state_us.unk_210[2]++;
            }
        } else {
            if (ab.b != 0xFF) {
                struct SiegeMatchState *d = &siege_match_state_us;
                u8 *q = d->unk_50;
                u8 *p = &q[ab.b];
                snd = 2;
                if (*p < 0xFE) {
                    (*p)++;
                }
            }
            msg = 0x1416;
            if (v->unk_14 == 0) {
                msg = 0x1415;
            }
        }
        tmp = *(vu0_v4 *)&v->rotation_or_position;
        tmp.y += -DEG_TO_RAD(90.0f);
        mat3_from_euler_vu0_us(&o->matrix[0], &tmp);
        v->unk_1C = net_time_us[0];
        moby_set_state(o, 1, -1);
        break;
    case 2: {
        s32 snap = 1;

        read_0042F750(pkt, &tmp, 0x10);
        snd = 1;
        moby_set_state(o, 1, -1);
        *(vu0_v4 *)&o->position = tmp;
        if (v->mp_player_index >= 0 && (h = mp_player_table_us[v->mp_player_index]) != 0) {
            hero_drop_flag_mp_us(h, 1);
            if (vec_length_us(h->body_moby->matrix) > 0.99f && vec_length_us(&h->body_moby->matrix[1]) > 0.99f) {
                snap = 0;
                *(vu0_v4 *)&o->matrix[0] = h->body_moby->matrix[2];
                *(vu0_v4 *)&o->matrix[1] = h->body_moby->matrix[1];
                *(vu0_v4 *)&o->matrix[2] = h->body_moby->matrix[0];
            }
        }
        msg = 0x1413;
        if (v->unk_14 == 0) {
            msg = 0x1414;
        }
        if (snap) {
            tmp2 = *(vu0_v4 *)&v->rotation_or_position;
            tmp2.y += -DEG_TO_RAD(90.0f);
            mat3_from_euler_vu0_us(&o->matrix[0], &tmp2);
        }
        v->unk_1C = net_time_us[0];
        v->mp_player_index = -1;
        break;
    }
    }
    if (snd >= 0) {
        class_sound_play_mp(snd, 0x110, o, 0x1C2F);
    }
    if (msg >= 0) {
        for (i = 0; i < *D_L40_002412A0; i++) {
            message_show(msg, -1, i);
        }
    }
}
/* localdecomp:end func_L40_0042F750 */
