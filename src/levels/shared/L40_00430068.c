#include "common.h"

/* localdecomp:start func_L40_00430068 */
extern s32 func_L39_0066DD30(s32, s32, s32);
/* flag_event_pending_pickup: 1 when the flag moby has a queued pickup event (kind 0).
 * @return 1 or 0 */
s32 func_L40_00430068(s32 flag) {
    return func_L39_0066DD30(flag, 0, 0) != 0;
}
/* localdecomp:end func_L40_00430068 */

/* localdecomp:start func_L40_00430090 */
extern s32 func_L39_0066DCC8(s32 a0, s32 a1, s32 a2, s32 a3);
extern void func_L39_00662AA0(s32 a0, void *a1, s32 a2);
/* flag_event_send_pickup: sends the flag's pickup event (kind 0, delay 250) naming the player slot that touched it.
 * @param flag the flag moby
 * @param player_index the taker's slot */
void func_L40_00430090(s32 flag, s32 player_index) {
    s32 x;
    s32 event = func_L39_0066DCC8(flag, 0, 0, 250);
    x = player_index;
    func_L39_00662AA0(event, &x, 4);
}
/* localdecomp:end func_L40_00430090 */

/* localdecomp:start func_L40_004300D8 */
extern s32 func_L39_0066DD30(s32, s32, s32);
/* flag_event_pending_return: 1 when the flag has a queued return or score event (kind 1).
 * @return 1 or 0 */
s32 func_L40_004300D8(s32 flag) {
    return func_L39_0066DD30(flag, 1, 0) != 0;
}
/* localdecomp:end func_L40_004300D8 */

/* localdecomp:start func_L40_00430100 */
extern void func_L39_00662AA0(s32 a0, void *a1, s32 a2);
extern s32 func_L39_0066DCC8(s32, s32, s32, s32);
/* flag_event_send_return: sends the flag's return event (kind 1, no delay) with two bytes: scored (1 when the carrier captured it, 0 when it is only returned) and the player slot (255 for none, e.g. a timeout).
 * @param flag the flag moby
 * @param scored 1 for a capture
 * @param player_index slot of the player, or 255 */
void func_L40_00430100(s32 flag, s32 scored, u8 player_index) {
    u8 buf[4];
    s32 event = func_L39_0066DCC8(flag, 1, 0, 0);
    buf[0] = scored;
    ((void (*)(s32, u8 *, s32))func_L39_00662AA0)(event, buf, 1);
    buf[0] = player_index;
    ((void (*)(s32, u8 *, s32))func_L39_00662AA0)(event, buf, 1);
}
/* localdecomp:end func_L40_00430100 */

/* localdecomp:start func_L40_00430170 */
extern s32 func_L39_0066DD30(s32, s32, s32);
/* flag_event_pending_drop: 1 when the flag has a queued drop event (kind 2).
 * @return 1 or 0 */
s32 func_L40_00430170(s32 flag) {
    return func_L39_0066DD30(flag, 2, 0) != 0;
}
/* localdecomp:end func_L40_00430170 */

/* localdecomp:start func_L40_00430198 */
extern void func_L39_00662AA0(s32 a0, void *a1, s32 a2);
extern s32 func_L39_0066DCC8(s32, s32, s32, s32);

/* flag_event_send_drop: sends the flag's drop event (kind 2, delay 250) with the flag's current position (16 bytes), where the carrier let it fall.
 * @param flag the flag moby */
void func_L40_00430198(u8 *flag) {
    ((void (*)(void *, u8 *, s32))func_L39_00662AA0)(((void * (*)(u8 *, s32, s32, s32))func_L39_0066DCC8)(flag, 2, 0, 250), flag + 16, 16);
}
/* localdecomp:end func_L40_00430198 */

/* localdecomp:start func_L40_004301D8 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_004301D8;

typedef struct {
    u8 pad0[0x48];
    u8 a48[8];
    u8 a50[0x1C0];
    s32 *p210;
} S_004301D8;

extern u8 *D_L40_00249330[8] __attribute__((section(".sdata")));
extern S_004301D8 D_L40_00357260;
extern s32 D_001A5DF8[];
extern s32 *D_00241120;
extern void func_L39_00662B18(u8 *, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L39_0063D240(void *, s32);
extern void func_0038D308(void *, void *);
extern f32 func_0038CEA8(void *);
extern s32 func_L39_005F3488(s32, s32, void *, s32);
extern void func_L01_00451F60(s32, s32, s32);

static __inline__ void read_004301D8(u8 *pkt, void *dst, s32 n)
{
    func_L39_00662B18(pkt, dst, n);
}

/* flag_net_event: handles the Capture the Flag flag's guber events. Kind 0 (pickup): the player slot becomes its carrier (pVar +0x10, the player gets +0x251C and a carry flag), state 2, message 0x1411 or 0x1412 by flag colour (pVar +0x14).
 * Kind 1 (return or score): puts it back at its home position (pVar +0x00 and +0x20), frees the carrier, and for a capture counts the player in the stat table D_L40_00357260 +0x48 and the team score, messages 0x13D5 / 0x13D6; otherwise counts a return (+0x50), messages 0x1415 / 0x1416.
 * Kind 2 (drop): reads the position, state 1 there, copies the carrier's orientation and message 0x1413 / 0x1414. All three play a sound of class 0x1C2F and print the message on each local screen.
 * @param flag the flag moby
 * @param event the event */
void func_L40_004301D8(u8 *flag, u8 *event)
{
    u8 *vars = *(u8 **)(flag + 0x68);
    struct {
        u8 a;
        u8 b;
    } ab;
    V_004301D8 tmp;
    V_004301D8 tmp2;
    s32 id;
    s32 msg = -1;
    s32 snd = -1;
    u8 *h;
    s32 i;

    switch (*(u32 *)event & 0xF) {
    case 0:
        read_004301D8(event, &id, 4);
        func_L01_004450F0(flag, 2, -1);
        *(s32 *)(vars + 0x10) = id;
        {
            u8 *e = D_L40_00249330[id];

            if (e != 0) {
                e[0x1A0E] = 1;
                *(u8 **)(e + 0x251C) = flag;
            }
        }
        msg = 0x1411;
        if (*(s16 *)(vars + 0x14) == 0) {
            msg = 0x1412;
        }
        snd = 0;
        break;
    case 1:
        read_004301D8(event, &ab.a, 1);
        read_004301D8(event, &ab.b, 1);
        *(V_004301D8 *)(flag + 0x10) = *(V_004301D8 *)(vars + 0x0);
        *(V_004301D8 *)(flag + 0xF0) = *(V_004301D8 *)(vars + 0x20);
        if (*(s32 *)(vars + 0x10) >= 0) {
            u8 *e = D_L40_00249330[*(s32 *)(vars + 0x10)];

            if (e != 0) {
                func_L39_0063D240(e, 1);
            }
        }
        *(s32 *)(vars + 0x10) = -1;
        if (ab.a != 0) {
            snd = 3;
            if (ab.b != 0xFF) {
                S_004301D8 *d = &D_L40_00357260;
                u8 *q = d->a48;
                u8 *p = &q[ab.b];
                if (*p < 0xFE) {
                    (*p)++;
                }
            }
            if (*(s16 *)(vars + 0x14) == 0) {
                msg = 0x13D5;
                D_L40_00357260.p210[3]++;
            } else {
                msg = 0x13D6;
                D_L40_00357260.p210[2]++;
            }
        } else {
            if (ab.b != 0xFF) {
                S_004301D8 *d = &D_L40_00357260;
                u8 *q = d->a50;
                u8 *p = &q[ab.b];
                snd = 2;
                if (*p < 0xFE) {
                    (*p)++;
                }
            }
            msg = 0x1416;
            if (*(s16 *)(vars + 0x14) == 0) {
                msg = 0x1415;
            }
        }
        tmp = *(V_004301D8 *)(vars + 0x20);
        tmp.y += -1.5707964f;
        func_0038D308(flag + 0xC0, &tmp);
        *(s32 *)(vars + 0x1C) = D_001A5DF8[0];
        func_L01_004450F0(flag, 1, -1);
        break;
    case 2: {
        s32 snap = 1;

        read_004301D8(event, &tmp, 0x10);
        snd = 1;
        func_L01_004450F0(flag, 1, -1);
        *(V_004301D8 *)(flag + 0x10) = tmp;
        if (*(s32 *)(vars + 0x10) >= 0 && (h = D_L40_00249330[*(s32 *)(vars + 0x10)]) != 0) {
            func_L39_0063D240(h, 1);
            if (func_0038CEA8(*(u8 **)(h + 0x2524) + 0xC0) > 0.99f && func_0038CEA8(*(u8 **)(h + 0x2524) + 0xD0) > 0.99f) {
                snap = 0;
                *(V_004301D8 *)(flag + 0xC0) = *(V_004301D8 *)(*(u8 **)(h + 0x2524) + 0xE0);
                *(V_004301D8 *)(flag + 0xD0) = *(V_004301D8 *)(*(u8 **)(h + 0x2524) + 0xD0);
                *(V_004301D8 *)(flag + 0xE0) = *(V_004301D8 *)(*(u8 **)(h + 0x2524) + 0xC0);
            }
        }
        msg = 0x1413;
        if (*(s16 *)(vars + 0x14) == 0) {
            msg = 0x1414;
        }
        if (snap) {
            tmp2 = *(V_004301D8 *)(vars + 0x20);
            tmp2.y += -1.5707964f;
            func_0038D308(flag + 0xC0, &tmp2);
        }
        *(s32 *)(vars + 0x1C) = D_001A5DF8[0];
        *(s32 *)(vars + 0x10) = -1;
        break;
    }
    }
    if (snd >= 0) {
        func_L39_005F3488(snd, 0x110, flag, 0x1C2F);
    }
    if (msg >= 0) {
        for (i = 0; i < *D_00241120; i++) {
            func_L01_00451F60(msg, -1, i);
        }
    }
}
/* localdecomp:end func_L40_004301D8 */

/* localdecomp:start func_L40_004305B0 */
f32 func_L01_0040E548(void *, void *);

/* flag_is_at_home: 1 when the flag has no carrier (pVar +0x10 is -1) and sits within 2 of its home position (pVar +0x00).
 * @return 1 or 0 */
s32 func_L40_004305B0(void *flag) {
    s32 result;
    void *vars;

    vars = *(void **)((u8 *)flag + 0x68);
    result = 0;
    if (((*(s32 *)((u8 *)vars + 0x10)) == -1) && (func_L01_0040E548(flag + 0x10, vars) < 4.0f)) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L40_004305B0 */

/* localdecomp:start func_L40_00430608 */
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L40_00430068(s32 a0);
extern void func_L40_00430090(s32 a0, s32 a1);
extern s32 func_L40_004300D8(s32 a0);
extern void func_L40_00430100(s32 a0, s32 a1, u8 a2);
extern s32 func_L40_004305B0(void *arg0);
extern u8 D_L40_003BFE20[];
extern u8 *D_L40_00249330[8] __attribute__((section(".sdata")));
extern s32 D_001A5DF8[];
extern f32 D_L40_002479D0;

static __inline__ s32 decode_00430608(u8 *key)
{
    union {
        u8 bytes[8];
        u32 words[2];
    } value;
    u8 *out;
    s32 step;
    s32 index;
    s32 base;

    if (*key == 0) {
        return 0;
    }
    out = value.bytes;
    step = 0;
    index = *key + 1;
    base = ((s32)key - *key) & 7;
    do {
        *out++ = D_L40_003BFE20[index + ((base + step) & 7) * 255];
        step += 5;
    } while (step < 40);
    value.words[0] ^= (u32)key;
    value.words[1] ^= value.words[0];
    return value.words[1];
}

static __inline__ s32 ignored_00430608(u8 *o, u32 st)
{
    u8 r;

    if (*(u8 **)(o + 0x2530) != 0) {
        r = 0;
        if ((*(u8 **)(o + 0x2530))[0x27B] != 0 && (decode_00430608(o + 0x19E4) ^ st) == 0) {
            r |= 1;
        }
    } else {
        r = 0;
    }
    return r;
}

/* flag_think_touch: the flag's touch check, run in state 1 (on the ground or at home) when skip is 0: once 1500 ms have passed since its last event (and 40000 ms away from home returns it by flag_event_send_return) it scans the eight players:
 * a living player (+0x19E6 is not 0x14, +0x350 at least 0x97) who is on foot, not in vehicle state 0x31 and not riding a class 0x10C3 moby, within range D_L40_002479D0, takes the flag when on the other team (flag_event_send_pickup),
 * or returns it when on its team and the flag is away from home (flag_event_send_return).
 * @param flag the flag moby
 * @param skip non-zero to do nothing
 * @return 0 */
s32 func_L40_00430608(u8 *flag, s32 skip)
{
    u8 *vars = *(u8 **)(flag + 0x68);
    u8 *hero;
    u8 *rider;
    s32 x;
    s32 ok;
    u8 ignore;
    f32 range;

    if (skip == 0) {
        if (flag[0x20] != 1) {
            return 0;
        }
        if (!func_L40_004300D8((s32)flag) && !func_L40_00430068((s32)flag) && D_001A5DF8[0] > *(s32 *)(vars + 0x1C) + 1500) {
            ok = 1;
            if (*(s32 *)(vars + 0x1C) + 40000 < D_001A5DF8[0] && !func_L40_004305B0(flag)) {
                func_L40_00430100((s32)flag, 0, 255);
                ok = 0;
            }
            if (ok) {
                for (x = 0; x < 8; x++) {
                    hero = D_L40_00249330[x];
                    if (!hero) {
                        continue;
                    }
                    if ((decode_00430608(hero + 0x19E6) ^ 20) == 0) {
                        continue;
                    }
                    if (*(s32 *)(hero + 0x350) < 0x97) {
                        continue;
                    }
                    if (*(s32 *)(hero + 0x2528)) {
                        continue;
                    }
                    ignore = ignored_00430608(hero, 0x31);
                    if (ignore) {
                        continue;
                    }
                    rider = *(u8 **)(hero + 0x2CC);
                    if (rider && *(s16 *)(rider + 0xAA) == 0x10C3) {
                        continue;
                    }
                    range = D_L40_002479D0;
                    range *= range;
                    if (func_L01_0040E548(flag + 0x10, hero + 0xA0) < range) {
                        if (*(s32 *)(hero + 0x2548) != *(s16 *)(vars + 0x14)) {
                            func_L40_00430090((s32)flag, x);
                            return 0;
                        }
                        if (0.1f < func_L01_0040E548(vars, flag + 0x10)) {
                            func_L40_00430100((s32)flag, 0, hero[0x2544]);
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
