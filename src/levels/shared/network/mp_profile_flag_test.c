#include "common.h"

typedef struct { u8 pad[0xA4]; u8 flags[0x100]; } Tab_00648A20;

/* localdecomp:start func_L39_006487E8 */
typedef struct Obj00645F88 Obj00645F88;
typedef struct {
    u8 pad[28];
    s32 (*fn)(Obj00645F88 *, s32);
} VT00645F88;
struct Obj00645F88 {
    u8 pad[20];
    VT00645F88 *vt;
};

extern s32 func_L39_005B8928(u8 *);

/* Returns 1 if moby o is a squad bot (class 0x109D) whose pair b accepts it through the virtual
   call, or if func_L39_005B8928 holds (a live moby of class type 9); else 0. */
s32 func_L39_006487E8(u8 *moby, Obj00645F88 *b) {
    if (*(s16 *)(moby + 170) == 4253) {
        if (b->vt->fn(b, -1)) {
            return 1;
        }
    }
    return func_L39_005B8928(moby) != 0;
}
/* localdecomp:end func_L39_006487E8 */

/* localdecomp:start func_L39_00648840 */
typedef struct { u8 pad[0xF0]; s32 bits[64]; } S_00648840;
extern u8 D_001A5815 __attribute__((section(".data")));
extern s32 D_001D72F4_sda;
extern s32 *D_L39_00241120;
extern s32 D_L39_00240370[] __attribute__((section(".sdata")));
extern S_00648840 D_001FC6B0[];

/* Tests bit flag of the local player's profile flags. Returns 1 for a remote player, with more
   than one local player and in the other cases where the flag does not apply. */
s32 func_L39_00648840(u8 *hero, s32 flag) {
    if (hero[0x1A14] == 0 || D_001A5815 == 0) {
        return 1;
    }
    if (D_001D72F4_sda != 0) {
        return 1;
    }
    if (*D_L39_00241120 >= 2) {
        return 1;
    }
    return D_001FC6B0[D_L39_00240370[hero[0x24C9]]].bits[flag / 32] & (1 << (flag % 32));
}
/* localdecomp:end func_L39_00648840 */

/* localdecomp:start func_L39_006488E8 */
extern s32 D_00240370[] __attribute__((section(".sdata")));
/* Sets bit flag_arg of the local player's profile flags; does nothing for a remote player. */
void func_L39_006488E8(u8 *hero, u8 *flag_arg) {
    s32 flag = (s32)flag_arg;
    if (hero[0x1A14] != 0) {
        D_001FC6B0[D_00240370[hero[0x24C9]]].bits[flag / 32] |= 1 << (flag % 32);
    }
}
/* localdecomp:end func_L39_006488E8 */

/* localdecomp:start func_L39_00648960 */
typedef struct {
    s32 f00;
    u8 pad_04[0x20];
    s32 f24;
    s32 f28;
    u8 pad_2C[0x14];
    s32 f40;
    s32 f44;
} Req_648960;

typedef struct {
    u8 pad_00[0x24];
    s32 f24;
    u8 pad_28[0x44];
    s32 f6C;
    u8 pad_70[0x24];
    s32 f94;
} Src_648960;

typedef struct {
    s32 first;
    s32 second;
} Ent_648960;

extern u8 D_001A5815 __attribute__((section(".data")));
extern s32 D_001D5A1C_sda;
__asm__(".extern D_001D5A1C_sda, 4");
extern s32 D_001DA9C0_sda;
__asm__(".extern D_001DA9C0_sda, 4");
extern Req_648960 D_L39_004989E0;
extern Src_648960 D_L39_00225660;
extern const s32 D_L39_0047AA68[];
extern void func_L39_006488E8_00648960(u8 *, s32);

/* Multiplayer help_show: for a local player, when no help message is up and nothing else blocks
   it, queues message idx and marks it seen in the profile. */
void func_L39_00648960(u8 *hero, s32 message) {
    if (D_001A5815 != 0 && hero[0x1A14] != 0 && D_001D5A1C_sda >= 10 && D_L39_004989E0.f00 == 0 &&
        D_L39_004989E0.f24 == -1 && D_L39_00225660.f6C == 0 && D_L39_00225660.f24 == D_L39_004989E0.f24 &&
        D_L39_00225660.f94 == 0) {
        D_L39_004989E0.f24 = D_L39_0047AA68[message * 2];
        D_L39_004989E0.f28 = D_L39_0047AA68[message * 2 + 1];
        D_L39_004989E0.f40 = D_001DA9C0_sda;
        D_L39_004989E0.f44 = 0;
        func_L39_006488E8_00648960(hero, message);
    }
}
/* localdecomp:end func_L39_00648960 */

/* localdecomp:start func_L39_00648A20 */
extern Tab_00648A20 D_001A5810;
extern void func_L39_00648960_00648A20(u8 *, u8 *);
extern void func_L39_006488E8(u8 *, u8 *);

/* Shows help message message_alt if the player's camera setting is not 0, else message, and
   marks message as seen. */
void func_L39_00648A20(u8 *hero, u8 *message, u8 *message_alt) {
    if (D_001A5810.flags[*(s32 *)(hero + 0x2544)]) {
        func_L39_00648960_00648A20(hero, message_alt);
    } else {
        func_L39_00648960_00648A20(hero, message);
    }
    func_L39_006488E8(hero, message);
}
/* localdecomp:end func_L39_00648A20 */

/* localdecomp:start func_L39_00648A90 */
extern s32 func_L39_0061D1D8(s32);

/* Returns the guber whose UID is at object+0x90, or 0 when object is null. */
s32 func_L39_00648A90(u8 *object) {
    s32 guber;
    if (object == 0) {
        guber = 0;
    } else {
        guber = func_L39_0061D1D8(*(s32 *)(object + 144));
    }
    return guber;
}
/* localdecomp:end func_L39_00648A90 */

/* localdecomp:start func_L39_00648AB8 */
/* Returns whether the hero's value at +0x2548, probably the team, equals team. */
s32 func_L39_00648AB8(u8 *hero, s32 team) {
    return *(s32 *)(hero + 0x2548) == team;
}
/* localdecomp:end func_L39_00648AB8 */

LINKER_REMNANT("asm/levels", func_L39_00648AC8);

/* localdecomp:start func_L39_00648AE0 */
extern u8 D_L39_00483A00[];

/* Returns whether weapon sh is upgraded: bit weapon_id of the hero's scrambled 16-bit mask at
   +0x1A41. */
s32 func_L39_00648AE0(u8 *hero, s32 weapon_id) {
    u32 buf[2];
    u8 *p;
    u8 *dst;
    u32 n, m, base, t, a, b, q;
    s32 i;
    u16 x;

    p = hero + 0x1A41;
    if (hero[0x1A41] == 0) {
        x = 0;
    } else {
        n = hero[0x1A41];
        m = n + 1;
        base = ((u32)p - n) & 7;
        dst = (u8 *)buf;
        i = 0;
        do {
            t = (base + i) & 7;
            i += 3;
            *dst++ = D_L39_00483A00[t * 209 + m];
        } while (i < 24);
        a = buf[0] ^ (u32)p;
        b = buf[1] ^ a;
        buf[0] = a;
        q = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        buf[1] = q;
        x = *(u16 *)(buf + 1);
    }
    return ((s16)x >> weapon_id) & 1;
}
/* localdecomp:end func_L39_00648AE0 */

LINKER_REMNANT("asm/levels", func_L39_00648B98);

/* localdecomp:start func_L39_00648BA8 */
/* Always returns 0. */
s32 func_L39_00648BA8(void) {
    return 0;
}
/* localdecomp:end func_L39_00648BA8 */

/* localdecomp:start func_L39_00648BB0 */
extern s32 func_L01_003EB2D8(s32);

/* Returns whether camera_look_blocked is true for the value at +0x94 of the record at +0x50 of
   the hero's camera (+0x2530). */
s32 func_L39_00648BB0(u8 *hero) {
    return func_L01_003EB2D8(*(s32 *)(*(u8 **)(*(u8 **)(hero + 9520) + 80) + 148)) != 0;
}
/* localdecomp:end func_L39_00648BB0 */

LINKER_REMNANT("asm/levels", func_L39_00648BD8);

/* localdecomp:start func_L39_00648BF8 */
/* BLOCKED: retail bytes are 4 linker-remnant pairs (sltu/addiu sp + nop) followed by the real 8-byte `jr; li $v0,1` */
s32 func_L39_00648BF8(void) {
    return 1;
}
/* localdecomp:end func_L39_00648BF8 */

/* localdecomp:start func_L39_00648C00 */
/* Always returns 1. */
s32 func_L39_00648C00(void) {
    return 1;
}
/* localdecomp:end func_L39_00648C00 */
