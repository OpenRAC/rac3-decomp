#include "common.h"

/* localdecomp:start func_L03_00397E90 */
typedef int Q_00397E90 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x4D8];
    s32 cuboid;
    f32 speed;
    f32 start_y;
    s32 timer;
    s32 sound_slot;
} V_00397E90;

extern void func_L03_00398500(u8 *);
extern void func_L01_0044F450(void *, void *);
extern u8 *D_L03_001DFA80;
extern u8 D_001426E8[], D_001A30B0[], D_001A4C60[];
extern s32 D_L03_002D09B0[];
extern u8 *D_001D52FC;
extern s16 D_001A4DF2[];
extern u16 D_001A801C[], D_001A8538[];
extern s32 D_001A74A4[];
extern u8 D_001D5530[] __attribute__((section(".sdata")));
extern u8 D_00142660[], D_001426E0[], D_001426F4[];
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L03_00398E30(u8 *, s32, s32);
extern void func_L03_00399010(u8 *, s32, s32);
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_005003D0(s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_L01_003F3740(s32);
extern void func_L01_003F3768(s32);
extern s32 func_0038CAD0(void *);
extern void func_L01_0041A5B0(s32, s32);
extern f32 func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern s32 func_0039EF28(void);
extern void func_L01_0041BE28(s32, s32);
extern void func_L03_00398900(u8 *);
extern void func_L03_00398A78(u8 *);
extern void func_L03_00398D50(u8 *);

/* Updates a transport that carries the hero between its start position and y = 325. The hero
   boards its cuboid and presses Triangle, the segmented parts at the departure end move, it
   travels, and the parts at the other end move. The cuboid follows it. */
void func_L03_00397E90(u8 *moby) {
    V_00397E90 *pvars;
    s32 i;
    func_L03_00398500(moby);
    pvars = *(V_00397E90 **)(moby + 0x68);
    func_L01_0044F450(moby, pvars);
    *(Q_00397E90 *)(D_L03_001DFA80 + (pvars->cuboid << 7) + 0x30) = *(Q_00397E90 *)(moby + 0x10);
    switch (moby[0x20]) {
    case 1:
        if (D_001426E8[0]) {
            { s32 slot = pvars->sound_slot; u8 *sound;
            if (slot == -1 || ((sound = D_001A30B0 + (slot << 7)), (*(u8 **)(sound + 0xDC) != moby || sound[0xD0] == 0)))
                pvars->sound_slot = func_003A52A0(1, 4, moby); }
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        func_L03_00398E30(moby, 0, 3);
        break;
    case 3:
        if (func_00382380(D_001A4C60, pvars->cuboid, 0)) func_L01_004450F0(moby, 4, -1);
        break;
    case 4:
        if (!func_00382380(D_001A4C60, pvars->cuboid, 0)) {
            func_L01_004450F0(moby, 3, -1);
            break;
        }
        func_L01_00452560(0, 11, 0xA26, 1, 0, 0, 0);
        if (D_L03_002D09B0[0] == 11 && (*(s32 *)(D_001D52FC + 0x1A4) & 0x10)) {
            *(s32 *)(D_001A4C60 + 0x2844) = 1;
            func_L01_005003D0(0x74, 1);
            { s32 slot = pvars->sound_slot; u8 *sound;
            if (slot == -1 || ((sound = D_001A30B0 + (slot << 7)), (*(u8 **)(sound + 0xDC) != moby || sound[0xD0] == 0)))
                pvars->sound_slot = func_003A52A0(1, 4, moby); }
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 5:
        func_L03_00399010(moby, 0, 6);
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            func_L01_003F3740(0);
            pvars->timer = 125;
        }
        D_001A4DF2[0] = 4;
        if (func_0038CAD0(&pvars->timer) && !D_001A801C[0]) func_L01_0041A5B0(0xB88, 0x2B);
        func_003C41A0((f32 *)(moby + 0x14), &pvars->speed, 325.0f, 0.003200000152f, 0.003200000152f, 0.3200000226f);
        if (*(f32 *)(moby + 0x14) == 325.0f) {
            { s32 slot = pvars->sound_slot; u8 *sound;
            if (slot != -1 && ((sound = D_001A30B0 + (slot << 7)), (*(u8 **)(sound + 0xDC) == moby && sound[0xD0]))) func_003A4F28(slot); }
            pvars->sound_slot = -1;
            pvars->sound_slot = func_003A52A0(1, 4, moby);
            func_L01_003F3768(0);
            func_L01_004450F0(moby, 7, -1);
        }
        break;
    case 7:
        func_L03_00398E30(moby, 1, 9);
        break;
    case 9:
        if (func_00382380(D_001A4C60, pvars->cuboid, 0)) func_L01_004450F0(moby, 10, -1);
        break;
    case 10: {
        s32 on = 1;
        func_L01_00452560(0, 11, 0xA27, on, 0, 0, 0);
        if (D_L03_002D09B0[0] == 11 && (*(s32 *)(D_001D52FC + 0x1A4) & 0x10)) {
            D_001A74A4[0] = on;
            func_L01_005003D0(0x74, 1);
            { s32 slot = pvars->sound_slot; u8 *sound;
            if (slot == -1 || ((sound = D_001A30B0 + (slot << 7)), (*(u8 **)(sound + 0xDC) != moby || sound[0xD0] == 0)))
                pvars->sound_slot = func_003A52A0(1, 4, moby); }
            func_L01_004450F0(moby, 11, -1);
        } else if (!func_00382380(D_001A4C60, pvars->cuboid, 0)) {
            func_L01_004450F0(moby, 9, -1);
        }
        break;
    }
    case 11:
        func_L03_00399010(moby, 1, 12);
        break;
    case 12:
        if (func_L01_004561B8(moby)) func_L01_003F3740(0);
        if (D_001D5530[4] && !D_001A8538[0]) func_L01_0041A5B0(0xCF1, 0x98);
        D_001A4DF2[0] = 4;
        func_003C41A0((f32 *)(moby + 0x14), &pvars->speed, pvars->start_y, 0.003200000152f, 0.003200000152f, 0.3200000226f);
        if (*(f32 *)(moby + 0x14) == pvars->start_y) {
            /* Back at the start: shows a help message for each armor newly earned and not yet
               announced. */
            u8 *game_state = D_00142660;
            for (i = 1; i < 5; i++) {
                if ((u32)i < 8 && ((D_001426E0[0x3E] >> i) & 1)
                    && ((u32)i >= 8 || (((D_001426E0[0x75] >> i) ^ 1) & 1))
                    && *(s16 *)(game_state + 0x40) < i) {
                    if ((u32)i < 8) D_001426E0[0x75] |= 1 << i;
                    func_0039EF28();
                    func_L01_0041A5B0(0xC9A, 0x5D);
                    switch (i) {
                    case 2: func_L01_0041BE28(0x15FA, 0x131); break;
                    case 3: func_L01_0041BE28(0x15FB, 0x132); break;
                    }
                }
            }
            { s32 slot = pvars->sound_slot; u8 *sound;
            if (slot != -1 && ((sound = D_001A30B0 + (slot << 7)), (*(u8 **)(sound + 0xDC) == moby && sound[0xD0]))) func_003A4F28(slot); }
            pvars->sound_slot = -1;
            pvars->sound_slot = func_003A52A0(1, 4, moby);
            func_L01_004450F0(moby, 2, -1);
            func_L01_003F3768(0);
        }
        break;
    case 13:
        if (D_001426F4[0]) {
            func_L03_00398900(moby);
            func_L03_00398A78(moby);
            func_L03_00398D50(moby);
            func_L01_004450F0(moby, 9, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_00397E90 */

/* localdecomp:start func_L03_00398500 */
extern u8 *D_L03_001DF99C_00398500;
extern s32 D_001D545C;
extern u8 D_00142CBE[];
extern s32 D_00142C14[];
extern u8 D_00142754[];
extern s32 D_00142C18[];
extern u8 D_001426F4[];
extern f32 D_001A4C64[];
extern void func_L01_0044ED88_00398500(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044F888_00398500(void *, s32, s32, void *, s32);
extern void func_L01_004450F0_00398500(void *, s32, s32);
extern void func_L03_00398760_00398500(u8 *);
extern void func_L03_00398A78_00398500(u8 *);
extern void func_L03_00398BF0_00398500(u8 *);
extern void func_L03_00398D50_00398500(u8 *);
extern void func_L03_00398DA0_00398500(u8 *, s32, s32);

/* First-frame set-up of the transport: places its attached parts, then picks the starting state,
   hidden sets and part angles from the level number, the progress bytes and where it was last
   left. */
void func_L03_00398500(u8 *moby) {
    u8 *pvars;
    s32 i;
    if (moby[0x20] != 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(pvars + 0x4E0) = *(f32 *)(moby + 0x14);
    func_L01_0044ED88_00398500(moby, pvars, 0xC, *(s32 *)(pvars + 0x4C4), *(s32 *)(pvars + 0x4C0), -1, 7, 0);
    for (i = 0; i < 12; i++) {
        u8 *link = (u8 *)((s32)pvars + i * 0x50);
        if (link[0x4C] == 0) {
            s16 id = *(s16 *)(link + 0x48);
            u8 *other = D_L03_001DF99C_00398500 + (id << 8);
            s16 k = *(s16 *)(other + 0xAA);
            if (k == 0x18DD || k == 0x18EB) {
                u8 *other_pvars = *(u8 **)(other + 0x68);
                func_L01_0044F888_00398500(pvars, 0, id, pvars + 0x3C0 + other_pvars[0] * 0x80 + other_pvars[1] * 0x20, 0x80);
            }
        }
    }
    if (D_001D545C == 3) {
        if ((D_00142CBE[0] != 0 && !(D_00142C14[0] & 0x400000)) ||
            (D_00142754[0] != 0 && !(D_00142C18[0] & 0x1000000))) {
            func_L03_00398D50_00398500(moby);
            func_L01_004450F0_00398500(moby, 9, -1);
        } else {
            func_L03_00398DA0_00398500(moby, 0, -1);
            func_L03_00398DA0_00398500(moby, 1, -1);
            func_L01_004450F0_00398500(moby, 1, -1);
        }
        *(s16 *)(pvars + 0x4EC) = -1;
        *(s32 *)(pvars + 0x4E8) = -1;
    } else if (D_001426F4[0] != 0) {
        func_L03_00398A78_00398500(moby);
        if (*(f32 *)(moby + 0x14) > D_001A4C64[0]) {
            func_L03_00398DA0_00398500(moby, 0, 1);
            func_L03_00398DA0_00398500(moby, 1, -1);
            func_L01_004450F0_00398500(moby, 3, -1);
        } else {
            func_L03_00398D50_00398500(moby);
            func_L01_004450F0_00398500(moby, 9, -1);
        }
    } else {
        func_L03_00398760_00398500(moby);
        func_L03_00398BF0_00398500(moby);
        func_L01_004450F0_00398500(moby, 0xD, -1);
    }
}
/* localdecomp:end func_L03_00398500 */

/* localdecomp:start func_L03_00398760 */
typedef struct {
    u8 pad0[0x3C];
    u16 flags3C;
} E_A_00398760;

typedef struct {
    u8 pad0[0x24];
    u8 *p24;
    u8 pad28[0xC];
    u16 flags34;
    u8 pad36[0x62];
    s32 w98;
} E_B_00398760;

extern s16 **D_L03_001D6764_00398760;
extern u8 *D_L03_001E0854_00398760;
extern E_A_00398760 *D_L03_0023A700_00398760[];
extern s16 *D_L03_0021C620_00398760[];
extern u8 *D_L03_001DF99C_00398760;
extern s32 D_L03_001DF9D8_00398760;
extern void func_L01_004AA7E8_00398760(E_B_00398760 *, s32);

/* Hides the transport's first set: flags the scenery listed for group pvars +0x4C0 and makes the
   mobys of group +0x4C4 invisible, without collision or sound. */
void func_L03_00398760(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s16 *scenery;
    u8 *e;
    E_B_00398760 *other;
    s16 *members;
    s32 n;
    scenery = D_L03_001D6764_00398760[*(s32 *)(pvars + 0x4C0)];
    while (scenery != 0) {
        if (scenery[-1] < 0 && scenery != D_L03_001D6764_00398760[*(s32 *)(pvars + 0x4C0)]) break;
        e = D_L03_001E0854_00398760 + ((u16)scenery[0] & 0x7FFF) * 32;
        if (e == 0) break;
        scenery += 1;
        D_L03_0023A700_00398760[e[0x1D]]->flags3C |= 1;
    }
    members = D_L03_0021C620_00398760[*(s32 *)(pvars + 0x4C4)];
    while (((n = *(s32 *)(pvars + 0x4C4)) & 0xFF) != 0xFF && n <= D_L03_001DF9D8_00398760 && members != 0) {
        if (members[-1] < 0 && members != D_L03_0021C620_00398760[n]) break;
        other = (E_B_00398760 *)(D_L03_001DF99C_00398760 + (((u16)members[0] & 0x7FFF) << 8));
        if (other == 0) break;
        other->w98 = 0;
        other->flags34 |= 0x41;
        other->flags34 &= 0xEFFF;
        func_L01_004AA7E8_00398760(other, 1);
        members += 1;
    }
}
/* localdecomp:end func_L03_00398760 */

/* localdecomp:start func_L03_00398900 */
typedef struct {
    u8 pad0[0x3C];
    u16 flags3C;
} E_A_00398900;

typedef struct {
    u8 pad0[0x24];
    u8 *p24;
    u8 pad28[0xC];
    u16 flags34;
    u8 pad36[0x62];
    s32 w98;
} E_B_00398900;

extern s16 **D_L03_001D6764_00398900;
extern u8 *D_L03_001E0854_00398900;
extern E_A_00398900 *D_L03_0023A700_00398900[];
extern s16 *D_L03_0021C620_00398900[];
extern u8 *D_L03_001DF99C_00398900;
extern s32 D_L03_001DF9D8_00398900;

/* Shows the transport's first set again: unflags the scenery of group pvars +0x4C0 and restores
   the flags and collision of the mobys of group +0x4C4. */
void func_L03_00398900(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s16 *scenery;
    u8 *e;
    E_B_00398900 *other;
    s16 *members;
    s32 n;
    scenery = D_L03_001D6764_00398900[*(s32 *)(pvars + 0x4C0)];
    while (scenery != 0) {
        if (scenery[-1] < 0 && scenery != D_L03_001D6764_00398900[*(s32 *)(pvars + 0x4C0)]) break;
        e = D_L03_001E0854_00398900 + ((u16)scenery[0] & 0x7FFF) * 32;
        if (e == 0) break;
        scenery += 1;
        D_L03_0023A700_00398900[e[0x1D]]->flags3C &= 0xFFFE;
    }
    members = D_L03_0021C620_00398900[*(s32 *)(pvars + 0x4C4)];
    while (((n = *(s32 *)(pvars + 0x4C4)) & 0xFF) != 0xFF && n <= D_L03_001DF9D8_00398900 && members != 0) {
        if (members[-1] < 0 && members != D_L03_0021C620_00398900[n]) break;
        other = (E_B_00398900 *)(D_L03_001DF99C_00398900 + (((u16)members[0] & 0x7FFF) << 8));
        if (other == 0) break;
        other->flags34 &= 0xFFBE;
        other->flags34 |= *(u16 *)(other->p24 + 0x44) & 0x1000;
        other->w98 = *(s32 *)(other->p24 + 0x10);
        members += 1;
    }
}
/* localdecomp:end func_L03_00398900 */

/* localdecomp:start func_L03_00398A78 */
typedef struct {
    u8 pad0[0x3C];
    u16 flags3C;
} E_A_00398A78;

typedef struct {
    u8 pad0[0x24];
    u8 *p24;
    u8 pad28[0xC];
    u16 flags34;
    u8 pad36[0x62];
    s32 w98;
} E_B_00398A78;

extern s16 **D_L03_001D6764_00398A78;
__asm__(".extern D_L03_001D6764_00398A78, 4");
extern u8 *D_L03_001E0854_00398A78;
extern E_A_00398A78 *D_L03_0023A700_00398A78[];
extern s16 *D_L03_0021C620_00398A78[];
extern u8 *D_L03_001DF99C_00398A78;
extern s32 D_L03_001DF9D8_00398A78;
__asm__(".extern D_L03_001DF9D8_00398A78, 4");
extern void func_L01_004AA7E8_00398A78(E_B_00398A78 *, s32);

/* Hides the transport's second set: the scenery group at pvars +0x4C8 and the moby group at
   +0x4CC, each skipped when -1. */
void func_L03_00398A78(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s16 *scenery;
    u8 *e;
    E_B_00398A78 *other;
    s32 n;
    if (*(s32 *)(pvars + 0x4C8) != -1) {
        s16 **list = D_L03_001D6764_00398A78;
        scenery = list[*(s32 *)(pvars + 0x4C8)];
        while (scenery != 0) {
            if (scenery[-1] < 0 && scenery != D_L03_001D6764_00398A78[*(s32 *)(pvars + 0x4C8)]) break;
            e = D_L03_001E0854_00398A78 + ((u16)scenery[0] & 0x7FFF) * 32;
            if (e == 0) break;
            scenery += 1;
            D_L03_0023A700_00398A78[e[0x1D]]->flags3C |= 1;
        }
    }
    if (*(s32 *)(pvars + 0x4CC) != -1) {
        s16 *members = D_L03_0021C620_00398A78[*(s32 *)(pvars + 0x4CC)];
        while (((n = *(s32 *)(pvars + 0x4CC)) & 0xFF) != 0xFF && n <= D_L03_001DF9D8_00398A78 && members != 0) {
            if (members[-1] < 0 && members != D_L03_0021C620_00398A78[n]) break;
            other = (E_B_00398A78 *)(D_L03_001DF99C_00398A78 + (((u16)members[0] & 0x7FFF) << 8));
            if (other == 0) break;
            other->w98 = 0;
            other->flags34 |= 0x41;
            other->flags34 &= 0xEFFF;
            func_L01_004AA7E8_00398A78(other, 1);
            members += 1;
        }
    }
}
/* localdecomp:end func_L03_00398A78 */

/* localdecomp:start func_L03_00398BF0 */
typedef struct {
    u8 pad0[0x3C];
    u16 flags3C;
} E_A_00398BF0;

typedef struct {
    u8 pad0[0x24];
    u8 *p24;
    u8 pad28[0xC];
    u16 flags34;
    u8 pad36[0x62];
    s32 w98;
} E_B_00398BF0;

extern s16 **D_L03_001D6764_00398BF0;
__asm__(".extern D_L03_001D6764_00398BF0, 4");
extern u8 *D_L03_001E0854_00398BF0;
extern E_A_00398900 *D_L03_0023A700_00398BF0[];
extern s16 *D_L03_0021C620_00398BF0[];
extern u8 *D_L03_001DF99C_00398BF0;
extern s32 D_L03_001DF9D8_00398BF0;
__asm__(".extern D_L03_001DF9D8_00398BF0, 4");

/* Shows the transport's second set again: the scenery group at pvars +0x4C8 and the moby group
   at +0x4CC, each skipped when -1. */
void func_L03_00398BF0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s16 *scenery;
    u8 *e;
    E_B_00398BF0 *other;
    u8 *q;
    s32 m;
    s32 n;
    if (*(s32 *)(pvars + 0x4C8) != -1) {
        s16 **list = D_L03_001D6764_00398BF0;
        scenery = list[*(s32 *)(pvars + 0x4C8)];
        m = -2;
        while (scenery != 0) {
            if (scenery[-1] < 0 && scenery != D_L03_001D6764_00398BF0[*(s32 *)(pvars + 0x4C8)]) break;
            e = D_L03_001E0854_00398BF0 + ((u16)scenery[0] & 0x7FFF) * 32;
            if (e == 0) break;
            scenery += 1;
            D_L03_0023A700_00398BF0[e[0x1D]]->flags3C &= m;
        }
    }
    if (*(s32 *)(pvars + 0x4CC) != -1) {
        s16 *members = D_L03_0021C620_00398BF0[*(s32 *)(pvars + 0x4CC)];
        while (((n = *(s32 *)(pvars + 0x4CC)) & 0xFF) != 0xFF && n <= D_L03_001DF9D8_00398BF0 && members != 0) {
            if (members[-1] < 0 && members != D_L03_0021C620_00398BF0[n]) break;
            other = (E_B_00398BF0 *)(D_L03_001DF99C_00398BF0 + (((u16)members[0] & 0x7FFF) << 8));
            members += 1;
            if (other == 0) break;
            other->flags34 &= 0xFFBE;
            other->flags34 |= *(u16 *)(other->p24 + 0x44) & 0x1000;
            other->w98 = *(s32 *)(other->p24 + 0x10);
        }
    }
}
/* localdecomp:end func_L03_00398BF0 */

/* localdecomp:start func_L03_00398D50 */
extern void func_L03_00398DA0(u8 *, s32, s32);

/* Puts the transport at its far end: the parts of end 0 spread, those of end 1 folded, and y at
   325. */
void func_L03_00398D50(u8 *moby) {
    func_L03_00398DA0(moby, 0, -1);
    func_L03_00398DA0(moby, 1, 1);
    *(f32 *)(moby + 20) = 325.0f;
}
/* localdecomp:end func_L03_00398D50 */

/* localdecomp:start func_L03_00398DA0 */
/* Sets the four part angles of one end at once: folded (all about 22.5 degrees) when mode is 1,
   otherwise spread in steps of -22.5 degrees. */
void func_L03_00398DA0(u8 *moby, s32 end, s32 mode) {
    s32 k;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 *angle;
    pvars += 0x3C0;
    angle = (f32 *)((end << 7) + (s32)pvars);
    for (k = 0; k < 4; k++) {
        if (mode == 1) {
            *angle = (f32)k * 0.0047996556f + 0.39269909f;
        } else {
            *angle = (f32)k * -0.39269909f;
        }
        angle += 8;
    }
}
/* localdecomp:end func_L03_00398DA0 */

/* localdecomp:start func_L03_00398E30 */
typedef struct {
    u8 pad[0x4D0];
    f32 target;
    f32 speed;
    u8 pad4D8[0x10];
    s32 sound_slot;
    s16 part;
} Vars_398E30;
extern f32 func_L03_00399218(s32, s32);
extern f32 func_L01_00448890(void *, void *, f32, f32, f32, f32, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern u8 D_001A30B0[];
extern void func_003A4F28(s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Folds the parts of one end a frame at a time, starting with part 3 and carrying the parts
   above along; when part 0 arrives, stops the sound and sets the given state. */
void func_L03_00398E30(u8 *moby, s32 end, s32 next_state) {
    Vars_398E30 *pvars = *(Vars_398E30 **)(moby + 0x68);
    f32 *angle;
    f32 step, target;
    s32 i;
    s32 sound_slot;
    u8 *sound;
    if (pvars->part == -1) {
        pvars->speed = 0.0f;
        pvars->part = 3;
        pvars->target = func_L03_00399218(3, 1);
    }
    angle = (f32 *)((u8 *)pvars + 0x3C0 + (end << 7) + pvars->part * 0x20);
    target = func_L03_00399218(0, 1);
    step = func_L01_00448890(angle, &pvars->speed, target, 0.00069813174f, 0.00069813174f, 54.000004f, 0);
    for (i = 3; i > pvars->part; i--) {
        f32 *p = (f32 *)((end << 7) + (u32)pvars + (i << 5));
        *(f32 *)((u8 *)p + 0x3C0) = func_0038DAB8(*(f32 *)((u8 *)p + 0x3C0), step);
    }
    if (func_0038DB00(*(f32 *)((u8 *)pvars + ((pvars->part << 5) + (end << 7)) + 0x3C0), pvars->target) >= 0.0f) {
        if (pvars->part > 0) {
            pvars->part--;
            pvars->target = func_L03_00399218(pvars->part, 1);
        } else {
            pvars->speed = 0.0f;
            pvars->part = -1;
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                sound = D_001A30B0 + (sound_slot << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0]) {
                    func_003A4F28(sound_slot);
                }
            }
            pvars->sound_slot = -1;
            func_L01_004450F0(moby, next_state, -1);
        }
    }
}
/* localdecomp:end func_L03_00398E30 */

/* localdecomp:start func_L03_00399010 */
typedef struct {
    u8 pad[0x4D0];
    f32 target;
    f32 speed;
    u8 pad4D8[0x10];
    s32 sound_slot;
    s16 part;
} Vars_399010;
extern f32 func_L03_00399218(s32, s32);
extern f32 func_L01_00448890(void *, void *, f32, f32, f32, f32, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern s32 D_001A74A4[];
__asm__(".extern D_001A74A4, 16");
extern u8 D_001A30B0[];
extern void func_L01_005003D0(s32, s32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_004450F0(void *, s32, s32);

/* Spreads the parts of one end a frame at a time, starting with part 0; when part 3 arrives,
   returns the hero to state 0, plays a sound and sets the given state. */
void func_L03_00399010(u8 *moby, s32 end, s32 next_state) {
    Vars_399010 *pvars = *(Vars_399010 **)(moby + 0x68);
    f32 *angle;
    f32 step, target;
    s32 i;
    s32 sound_slot;
    u8 *sound;
    if (pvars->part == -1) {
        pvars->part = 0;
        pvars->speed = 0.0f;
        pvars->target = func_L03_00399218(0, -1);
    }
    angle = (f32 *)((u8 *)pvars + 0x3C0 + (end << 7) + pvars->part * 0x20);
    target = func_L03_00399218(3, -1);
    step = func_L01_00448890(angle, &pvars->speed, target, 0.00069813174f, 0.00069813174f, 54.000004f, 0);
    for (i = 3; i > pvars->part; i--) {
        f32 *p = (f32 *)((end << 7) + (u32)pvars + (i << 5));
        *(f32 *)((u8 *)p + 0x3C0) = func_0038DAB8(*(f32 *)((u8 *)p + 0x3C0), step);
    }
    if (func_0038DB00(*(f32 *)((u8 *)pvars + ((pvars->part << 5) + (end << 7)) + 0x3C0), pvars->target) <= 0.0f) {
        if (pvars->part < 3) {
            pvars->part++;
            pvars->target = func_L03_00399218(pvars->part, -1);
        } else {
            pvars->speed = 0.0f;
            pvars->part = -1;
            D_001A74A4[0] = 0;
            func_L01_005003D0(0, 1);
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                sound = D_001A30B0 + (sound_slot << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0]) {
                    func_003A4F28(sound_slot);
                }
            }
            pvars->sound_slot = -1;
            pvars->sound_slot = func_003A52A0(0, 4, moby);
            func_L01_004450F0(moby, next_state, -1);
        }
    }
}
/* localdecomp:end func_L03_00399010 */

/* localdecomp:start func_L03_00399218 */
/* Returns the goal angle of part k: -22.5 degrees times k, or, with mode 1, times k - 1 plus a
   slight offset. */
f32 func_L03_00399218(s32 part, s32 mode) {
    if (mode == 1) {
        return (f32)(part - 1) * -0.39269909262657166f + 0.0047996556386351585f;
    }
    return (f32)part * -0.39269909262657166f;
}
/* localdecomp:end func_L03_00399218 */
