#include "common.h"

/* localdecomp:start func_L39_005601D0 */
extern void *func_L39_0066DD30(s32, s32, s32);
/* Returns whether a kind 0 network event (a player taking the pickup) is pending for this moby. */
s32 func_L39_005601D0(s32 moby) {
    return func_L39_0066DD30(moby, 0, 0) != 0;
}
/* localdecomp:end func_L39_005601D0 */

/* localdecomp:start func_L39_005601F8 */
extern void *func_L39_0066DD30(s32, s32, s32);
/* Returns whether a kind 1 network event (new pickup contents) is pending for this moby. */
s32 func_L39_005601F8(s32 moby) {
    return func_L39_0066DD30(moby, 1, 0) != 0;
}
/* localdecomp:end func_L39_005601F8 */

/* localdecomp:start func_L39_00560220 */
extern void *func_L39_0066DD30(s32, s32, s32);
/* Returns whether a kind 2 network event is pending for this moby; the pickup sends that kind
   when it times out. */
s32 func_L39_00560220(s32 moby) {
    return func_L39_0066DD30(moby, 2, 0) != 0;
}
/* localdecomp:end func_L39_00560220 */

/* localdecomp:start func_L39_00560248 */
extern s32 func_L39_0066DCC8(s32 a0, s32 a1, s32 a2, s32 a3);
extern void func_L39_00662AA0(s32 a0, void *a1, s32 a2);
/* Sends the kind 0 pickup event, carrying the id of the player who takes it. */
void func_L39_00560248(s32 moby, s32 player_id) {
    s32 payload;
    s32 event = func_L39_0066DCC8(moby, 0, 0, 250);
    payload = player_id;
    func_L39_00662AA0(event, &payload, 4);
}
/* localdecomp:end func_L39_00560248 */

/* localdecomp:start func_L39_00560290 */
extern void func_L39_00662AA0(s32 a0, void *a1, s32 a2);
extern s32 func_L39_0066DCC8(s32 a0, s32 a1, s32 a2, s32 a3);
/* Sends the kind 1 pickup event, carrying the two 16-bit weapon masks from the moby's pvars (+8
   and +10). */
void func_L39_00560290(u8 *moby) {
    u16 payload;
    void *event = ((void * (*)(void *moby, s32 a1, s32 a2, s32 a3))func_L39_0066DCC8)(moby, 1, 0, 250);
    u8 *pvars = *(u8 **)(moby + 104);
    payload = *(u16 *)(pvars + 8);
    ((void (*)(void *moby, void *a1, s32 a2))func_L39_00662AA0)(event, &payload, 2);
    payload = *(u16 *)(pvars + 10);
    ((void (*)(void *moby, void *a1, s32 a2))func_L39_00662AA0)(event, &payload, 2);
}
/* localdecomp:end func_L39_00560290 */

/* localdecomp:start func_L39_00560308 */
extern s32 func_L39_0066DCC8(s32 a0, s32 a1, s32 a2, s32 a3);
/* Sends the kind 2 pickup event, which has no payload. */
void func_L39_00560308(s32 moby) {
    ((void (*)(s32, s32, s32, s32))func_L39_0066DCC8)(moby, 2, 0, 250);
}
/* localdecomp:end func_L39_00560308 */

/* localdecomp:start func_L39_00560330 */
typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_00560330;
extern u8 D_L39_004997E0[];
extern u8 D_L39_00483A00[];
/* func_L39_005601D0 in level 39; levels 40-53 call a copy with the same code (func_L40_004279D8 in 40-45 and 50-53, func_L40_0041E458 in 46-49) */
extern s32 func_L39_005601D0_00560330(s32);

/* Decodes the obfuscated 32-bit value whose key byte is at p, using a lookup table and the
   address of p. A zero key decodes to 0. */
static __inline__ u32 dec5_00560330(u8 *key) {
    Buf_00560330 buf;
    u32 a;
    u32 b;
    s32 seed;
    s32 phase;
    s32 m;
    s32 i;
    u8 *dst;

    if (*key == 0) {
        return 0;
    }
    seed = *key;
    phase = ((u32)key - seed) & 7;
    m = seed + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((phase + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)key;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Decodes the obfuscated 16-bit value whose key byte is at p, using a second lookup table. A
   zero key decodes to 0. */
static __inline__ u16 dec3_00560330(u8 *key) {
    Buf_00560330 buf;
    u8 *dst;
    s32 i;
    s32 seed;
    s32 m;
    s32 phase;
    u32 a;
    u32 b2;

    if (*key == 0) {
        return 0;
    }
    seed = *key;
    phase = ((u32)key - seed) & 7;
    m = seed + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_00483A00[((phase + i) & 7) * 209 + m];
    }
    a = buf.w[0] ^ (u32)key;
    b2 = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b2 >> 16) / (((b2 ^ (b2 >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Returns whether the pickup offers the player a weapon (pvars mask +8) or upgraded weapon (mask
   +10) not already held. Always false while a kind 0 event is pending, when the decoded hero
   field at +0x19E6 is 0x14, or while the object at hero +0x2530 has byte +0x27B set and +0x19E4
   decodes to 0x31. */
s32 func_L39_00560330(u8 *player, u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    u8 *q;
    u8 host;
    s32 eligible;

    eligible = 0;
    q = *(u8 **)(player + 0x2530);
    if (!(host = q != 0 ? (q[0x27B] != 0 && (dec5_00560330(player + 0x19E4) ^ 0x31) == 0) : 0)) {
        if ((dec5_00560330(player + 0x19E6) ^ 0x14) != 0) {
            eligible = func_L39_005601D0_00560330((s32)moby) == 0;
        }
    }
    if (eligible != 0) {
        if ((((s16)dec3_00560330(player + 0x1A41) ^ *(u16 *)(pvars + 10)) & *(u16 *)(pvars + 10)) != 0) {
            return 1;
        }
        if ((((s16)dec3_00560330(player + 0x1A40) ^ *(u16 *)(pvars + 8)) & *(u16 *)(pvars + 8)) != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00560330 */

/* localdecomp:start func_L39_00560618 */
typedef union {
    u8 b[8];
    u32 w[2];
} Buf_00560618;
extern u8 D_L39_004997E0[];
/* func_L39_005601D0 in level 39; levels 40-53 call a copy with the same code (func_L40_004279D8 in 40-45 and 50-53, func_L40_0041E458 in 46-49) */
extern s32 func_L39_005601D0_00560618(s32);

/* Decodes the obfuscated 32-bit value whose key byte is at p, using a lookup table and the
   address of p. A zero key decodes to 0. */
static __inline__ u32 dec5_00560618(u8 *key) {
    Buf_00560618 buf;
    u32 a;
    u32 b;
    s32 seed;
    s32 phase;
    s32 m;
    s32 i;
    u8 *dst;

    if (*key == 0) {
        return 0;
    }
    seed = *key;
    phase = ((u32)key - seed) & 7;
    m = seed + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((phase + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)key;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns 1 if the player may collect from the pickup: the decoded hero field at +0x19E6 is not
   0x14, the word at +0x350 is at least 0x1F, and the +0x2530 object condition (byte +0x27B set
   with +0x19E4 decoding to 0x31) does not hold. When check_pending is set it also returns 0
   while a kind 0 event is already pending. */
s32 func_L39_00560618(u8 *player, u8 *moby, s32 check_pending) {
    s32 result = 0;
    u8 *q;
    u8 host;

    if ((dec5_00560618(player + 0x19E6) ^ 0x14) != 0) {
        q = *(u8 **)(player + 0x2530);
        if (!(host = q != 0 ? (q[0x27B] != 0 && (dec5_00560618(player + 0x19E4) ^ 0x31) == 0) : 0) && *(s32 *)(player + 0x350) >= 0x1F) {
            if (check_pending == 0 || func_L39_005601D0_00560618((s32)moby) == 0) {
                result = 1;
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_00560618 */
