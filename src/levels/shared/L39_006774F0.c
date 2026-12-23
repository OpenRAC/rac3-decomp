#include "common.h"

/* localdecomp:start func_L39_006774F0 */
extern void *D_L39_002405E8;
__asm__(".extern D_L39_002405E8, 16");
extern void *D_L39_002405EC;
__asm__(".extern D_L39_002405EC, 16");
extern void *D_L39_002405F4;
__asm__(".extern D_L39_002405F4, 16");
extern void *D_L39_002405F8;
__asm__(".extern D_L39_002405F8, 16");
extern void *D_L39_002405FC;
__asm__(".extern D_L39_002405FC, 16");
extern void *D_L39_00240604;
__asm__(".extern D_L39_00240604, 16");
extern void *D_L39_0024060C;
__asm__(".extern D_L39_0024060C, 16");
extern void *D_L39_00240610;
__asm__(".extern D_L39_00240610, 16");
extern void *D_L39_00240614;
__asm__(".extern D_L39_00240614, 16");
extern struct { void *f0; void *f4; } D_L39_00240620;
__asm__(".extern D_L39_00240620, 16");
extern void *D_L39_00240618;
__asm__(".extern D_L39_00240618, 16");
extern s32 func_L39_006775E8(s32, s32, s32, u8 *);
extern s32 func_L39_006776D8(s32, s32, s32, void *);
extern s32 func_L39_00677B40(s32, s32, s32, s32);
extern s32 func_L39_00677B88(s32, s32, s32, void *);
extern s32 func_L39_00677CB8(s32, s32, s32, void *);
extern s32 func_L39_0066C110(s32, s32, s32, s32 *);
extern s32 func_L39_00677740(s32, s32, void *, u8 *);
extern s32 func_L39_006778A0(s32, s32, s32, void *);
extern s32 func_L39_006779A8(s32, s32, s32, void *);
extern s32 func_L39_00677A20(s32, s32, s32, void *);
extern void func_L01_00489FB0(void);
extern s32 func_L39_00677BB8(s32, s32, s32, void *);
/* Fills the table of network message handlers at D_L39_002405E8 with this level's handlers. Each
   handler returns the number of message bytes it used. */
void func_L39_006774F0(void) {
    D_L39_002405E8 = func_L39_006775E8;
    D_L39_002405EC = func_L39_006776D8;
    D_L39_002405F4 = func_L39_00677B40;
    D_L39_002405F8 = func_L39_00677B88;
    D_L39_002405FC = func_L39_00677CB8;
    D_L39_00240604 = func_L39_0066C110;
    D_L39_0024060C = func_L39_00677740;
    D_L39_00240610 = func_L39_006778A0;
    D_L39_00240614 = func_L39_006779A8;
    D_L39_00240620.f0 = func_L39_00677A20;
    D_L39_00240618 = func_L01_00489FB0;
    D_L39_00240620.f4 = func_L39_00677BB8;
}
/* localdecomp:end func_L39_006774F0 */

/* localdecomp:start func_L39_006775B8 */
__asm__(".extern D_L39_002405E8, 16");

/* Clears all 16 entries of the network message handler table. */
void func_L39_006775B8(void) {
    s32 i;
    for (i = 15; i >= 0; i--) {
        (&D_L39_002405E8)[i] = 0;
    }
}
/* localdecomp:end func_L39_006775B8 */

/* localdecomp:start func_L39_006775E8 */
/* shaped after func_L39_0055AD78 in L39_005598D8.c (same 0x19E4 check-byte scramble) */
extern u8 D_L39_004997E0[];
extern u8 *func_L39_0061BF50(s32);
extern void func_0038CC88(void *, void *, s32);

/* Network message handler (28 bytes, byte 0 is the player index): if that player is a live
   remote player, copies the message to the hero at +0x255C. */
s32 func_L39_006775E8(s32 a0, s32 a1, s32 a2, u8 *msg) {
    u8 *hero;
    u8 *p;
    s32 life_state;
    s16 is_remote;
    s32 i;
    long t;

    hero = func_L39_0061BF50(*msg);
    is_remote = 0;
    if (hero != 0) {
        u32 buf[2];
        u8 *b;
        p = hero + 0x19E4;
        life_state = 0;
        t = *p;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            life_state = buf[1];
        }
        if ((life_state ^ 0x92) != 0) {
            s32 *q = *(s32 **)(hero + 0x2558);
            if (q != 0) {
                if (q[1] != 0) {
                    is_remote++;
                }
            }
        }
    }
    if ((u8)is_remote) {
        func_0038CC88(hero + 0x255C, msg, 28);
    }
    return 28;
}
/* localdecomp:end func_L39_006775E8 */

/* localdecomp:start func_L39_006776D8 */
typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
    s32 w16;
    s32 w20;
    s32 w24;
    u8 b28;
    u8 pad[3];
} S_00674CF0;
extern void func_0038CC88(void *, void *, s32);
extern void func_L39_0053BED0(void *);
extern void func_L39_0066E100(s32, s32, s32, s32, s32, s32, s32, void *);
/* Network message handler (32 bytes) for something fired or spawned: type 13 is passed on as a
   shot event, any other type goes to func_L39_0066E100 with fields of the message. */
s32 func_L39_006776D8(s32 a0, s32 a1, s32 a2, void *msg) {
    S_00674CF0 event;
    func_0038CC88(&event, msg, 32);
    if (event.b28 == 13) {
        func_L39_0053BED0(&event);
    } else {
        func_L39_0066E100(event.w16, event.w20, event.b28, 0, event.w24, event.w12, 0, &event);
    }
    return 32;
}
/* localdecomp:end func_L39_006776D8 */

/* localdecomp:start func_L39_00677740 */
/* same check-byte scramble as func_L39_006775E8 */
extern u8 D_L39_004997E0[];
extern void func_0038CC88(void *, void *, s32);
extern u8 *func_L39_0061BED0(void *, s32);
extern s32 func_L39_0066F260(s32, void *);
extern void func_0019AF90(void *, void *);

/* Network message handler for a remote player's state update. Copies the message first if it is
   unaligned, finds the player, decodes the variable part and queues it on the player's network
   record. Returns the message length, which depends on the payload and one flag bit. */
s32 func_L39_00677740(s32 a0, s32 a1, void *a2, u8 *msg) {
    u8 buf[0x98];
    u8 *hero;
    u8 *p;
    s32 life_state;
    s16 is_remote;
    s32 i;
    long t;
    s32 length = 0x18;

    if ((u32)msg & 3) {
        func_0038CC88(buf, msg, 0x98);
        msg = buf;
    }
    hero = func_L39_0061BED0(a2, (*(u32 *)(msg + 0x14) >> 25) & 1);
    is_remote = 0;
    if (hero != 0) {
        u32 sb[2];
        u8 *b;
        p = hero + 0x19E4;
        life_state = 0;
        t = *p;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)sb;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            sb[0] ^= (u32)p;
            sb[1] ^= sb[0];
            life_state = sb[1];
        }
        if ((life_state ^ 0x92) != 0) {
            s32 *q = *(s32 **)(hero + 0x2558);
            if (q != 0) {
                if (q[1] != 0) {
                    is_remote++;
                }
            }
        }
    }
    if ((u8)is_remote) {
        void *q = *(void **)(hero + 0x2558);
        s32 r = func_L39_0066F260(*(u32 *)(msg + 0x14) >> 28, msg + 0x18);
        length = r + 0x18;
        if (*(u32 *)(msg + 0x14) & 0x1000000) {
            length = r + 0x29;
        }
        func_0019AF90(q, msg);
    }
    return length;
}
/* localdecomp:end func_L39_00677740 */

/* localdecomp:start func_L39_006778A0 */
/* same check-byte scramble as func_L39_006775E8 */
extern u8 D_L39_004997E0[];
extern u8 *D_L39_0024CE20[];
extern void func_0038CC88(void *, void *, s32);

/* Network message handler (32 bytes, byte 0 is the player index): for a live remote player,
   stores the message in the network record at +0x1D0 and sets flag 2 at +0x1AC. */
s32 func_L39_006778A0(s32 a0, s32 a1, s32 a2, void *msg) {
    u8 *hero;
    u8 *p;
    s32 life_state;
    s16 is_remote;
    s32 i;
    long t;

    hero = D_L39_0024CE20[*(u8 *)msg];
    is_remote = 0;
    if (hero != 0) {
        u32 sb[2];
        u8 *b;
        p = hero + 0x19E4;
        life_state = 0;
        t = *p;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)sb;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            sb[0] ^= (u32)p;
            sb[1] ^= sb[0];
            life_state = sb[1];
        }
        if ((life_state ^ 0x92) != 0) {
            s32 *q = *(s32 **)(hero + 0x2558);
            if (q != 0) {
                if (q[1] != 0) {
                    is_remote++;
                }
            }
        }
    }
    if ((u8)is_remote) {
        *(s32 *)(*(u8 **)(hero + 0x2558) + 0x1AC) |= 2;
        func_0038CC88(*(u8 **)(hero + 0x2558) + 0x1D0, msg, 0x20);
    }
    return 32;
}
/* localdecomp:end func_L39_006778A0 */

/* localdecomp:start func_L39_006779A8 */
extern u8 *D_L39_0024BF5C;
extern void func_0038CC88(void *dst, void *src, s32 n);
/* Network message handler (8 bytes: moby index, value): stores the value in the first word of
   that moby's pvars if it still holds -1 and the moby is not deleted. */
s32 func_L39_006779A8(s32 a0, s32 a1, s32 a2, void *msg) {
    s32 buf[2];
    u8 *moby;
    s32 *pvars;
    func_0038CC88(buf, msg, 8);
    if (buf[0] >= 0) {
        moby = D_L39_0024BF5C + (buf[0] << 8);
        if (moby != 0 && moby[32] != 254 && moby[32] != 253) {
            pvars = *(s32 **)(moby + 104);
            if (pvars != 0 && *pvars == -1) {
                *pvars = buf[1];
            }
        }
    }
    return 8;
}
/* localdecomp:end func_L39_006779A8 */

/* localdecomp:start func_L39_00677A20 */
/* same check-byte scramble as func_L39_006775E8 */
typedef struct {
    s16 h0;
    u8 b2;
    u8 b3;
    s32 w4;
    u8 pad[28];
} S_00677A20;
extern u8 D_L39_004997E0[];
extern u8 *D_L39_0024CE20_00677A20[16] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20_00677A20, 64");
extern void func_0038CC88(void *, void *, s32);
extern void func_L39_00672DD8(u8 *, s32, s32, s32, s32, void *);

/* Network message handler (36 bytes) for a remote player's weapon action: queues it on that
   player's weapon state. */
s32 func_L39_00677A20(s32 a0, s32 a1, s32 a2, void *msg) {
    S_00677A20 event;
    u8 *hero;
    u8 *p;
    s32 life_state;
    s16 is_remote;
    s32 i;
    long t;
    s32 player_index;

    ((void *(*)(void *, void *, s32))func_0038CC88)(&event, msg, 36);
    player_index = event.b2 & 0xF;
    hero = D_L39_0024CE20_00677A20[player_index];
    is_remote = 0;
    if (hero != 0) {
        u32 sb[2];
        u8 *b;
        p = hero + 0x19E4;
        life_state = 0;
        t = *p;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)sb;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            sb[0] ^= (u32)p;
            sb[1] ^= sb[0];
            life_state = sb[1];
        }
        if ((life_state ^ 0x92) != 0) {
            s32 *q = *(s32 **)(hero + 0x2558);
            if (q != 0) {
                if (q[1] != 0) {
                    is_remote++;
                }
            }
        }
    }
    if ((u8)is_remote) {
        func_L39_00672DD8(D_L39_0024CE20_00677A20[player_index] + 0x1A40, event.b3, event.w4, event.h0, 0, &event);
    }
    return 36;
}
/* localdecomp:end func_L39_00677A20 */

/* localdecomp:start func_L39_00677B40 */
extern void func_0038CC88(void *dst, void *src, s32 n);
extern void func_L39_006684A0(void *a0);
/* Network message handler (36 bytes): when the low nibble of byte 31 is 3, passes the message to
   func_L39_006684A0. */
s32 func_L39_00677B40(s32 a0, s32 a1, s32 a2, s32 msg) {
    u8 event[36];
    ((void (*)(void *a0, s32 a1, s32 a2))func_0038CC88)(event, msg, 36);
    if ((event[31] & 0xF) == 3) {
        func_L39_006684A0(event);
    }
    return 36;
}
/* localdecomp:end func_L39_00677B40 */

/* localdecomp:start func_L39_00677B88 */
extern void func_0038CC88(void *, void *, s32);
extern void func_L39_00670AE0(void *);
/* Network message handler (12 bytes): passes the message to func_L39_00670AE0, which updates the
   per-player match counters. */
s32 func_L39_00677B88(s32 a0, s32 a1, s32 a2, void *msg) {
    u8 event[12];
    func_0038CC88(event, msg, 12);
    func_L39_00670AE0(event);
    return 12;
}
/* localdecomp:end func_L39_00677B88 */

/* localdecomp:start func_L39_00677BB8 */
/* same check-byte scramble as func_L39_006775E8 */
extern u8 D_L39_004997E0[];
extern u8 *D_L39_0024CE20[];
extern void func_0038CC88(void *, void *, s32);
extern void func_L39_00627F88(void *, void *);

/* Network message handler (16 bytes, byte 13 holds the player index): for a live remote player,
   adds the message's vector to the player's pending push (func_L39_00627F88). */
s32 func_L39_00677BB8(s32 a0, s32 a1, s32 a2, void *msg) {
    u8 event[16];
    u8 *hero;
    u8 *p;
    s32 life_state;
    s16 is_remote;
    s32 i;
    long t;

    func_0038CC88(event, msg, 16);
    hero = D_L39_0024CE20[event[13] & 0xF];
    is_remote = 0;
    if (hero != 0) {
        u32 sb[2];
        u8 *b;
        p = hero + 0x19E4;
        life_state = 0;
        t = *p;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)sb;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            sb[0] ^= (u32)p;
            sb[1] ^= sb[0];
            life_state = sb[1];
        }
        if ((life_state ^ 0x92) != 0) {
            s32 *q = *(s32 **)(hero + 0x2558);
            if (q != 0) {
                if (q[1] != 0) {
                    is_remote++;
                }
            }
        }
    }
    if ((u8)is_remote) {
        func_L39_00627F88(hero, event);
    }
    return 16;
}
/* localdecomp:end func_L39_00677BB8 */

/* localdecomp:start func_L39_00677CB8 */
extern void func_0038CC88(void *, void *, s32);
extern void func_L39_0066FA90(void *);
/* Network message handler (104 bytes): passes the match state packet to func_L39_0066FA90. */
s32 func_L39_00677CB8(s32 a0, s32 a1, s32 a2, void *msg) {
    u8 packet[104];
    func_0038CC88(packet, msg, 104);
    func_L39_0066FA90(packet);
    return 104;
}
/* localdecomp:end func_L39_00677CB8 */
