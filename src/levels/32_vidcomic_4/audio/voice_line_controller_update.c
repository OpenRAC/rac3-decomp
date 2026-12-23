#include "common.h"

typedef struct {
    u8 pad0[0x34];
    s32 f34;
} S_Sub_003C3E50;
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x47];
    S_Sub_003C3E50 *f68;
} S_Obj_003C3E50;
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad1[0x44];
    s32 f6C;
    s16 f70;
    u8 pad2[4];
    s16 f76;
    u8 pad3[0x1C];
    s32 f94;
    s16 f98;
    u8 pad4[4];
    s16 f9E;
} S_1CCFD0_003C3E50;

/* localdecomp:start func_L32_003C3E50 */
extern S_1CCFD0_003C3E50 D_001CCFD0;
extern void func_L32_003C3EE8(void *);
extern void func_L32_003C3F10(S_Obj_003C3E50 *);
extern void func_L32_003C4000(void *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Update of a voice-line controller: initializes it, starts the next requested line when no
   voice stream is busy and none of its own is playing, and watches the current one. */
void func_L32_003C3E50(S_Obj_003C3E50 *moby) {
    S_Sub_003C3E50 *pvars = moby->f68;

    if (moby->f20 == 0) {
        func_L32_003C3EE8(moby);
        func_L01_004450F0((u8 *)moby, 1, -1);
    }
    if (D_001CCFD0.f6C == 0 && D_001CCFD0.f24 == -1 && D_001CCFD0.f94 == 0 && pvars->f34 == 0) {
        func_L32_003C4000(moby);
    }
    func_L32_003C3F10(moby);
}
/* localdecomp:end func_L32_003C3E50 */

/* localdecomp:start func_L32_003C3EE8 */
/* Initializes the voice-line controller: clears its five request flags and the playing flag. */
void func_L32_003C3EE8(void *moby) {
    unsigned char *bytes = moby;
    int *pvars = *(int **)(bytes + 0x68);
    bytes[0x30] = 0xFF;
    pvars[8] = 0; pvars[9] = 0; pvars[10] = 0; pvars[11] = 0; pvars[12] = 0; pvars[13] = 0;
}
/* localdecomp:end func_L32_003C3EE8 */

/* localdecomp:start func_L32_003C3F10 */
extern S_1CCFD0_003C3E50 D_001CCFD0;
extern void func_003A1798(void);

/* Clears the controller's playing flag once the voice stream is done, and starts a preloaded
   voice that is waiting. */
void func_L32_003C3F10(S_Obj_003C3E50 *moby) {
    S_Sub_003C3E50 *pvars = moby->f68;

    if (D_001CCFD0.f70 >= 7000) {
        if (pvars->f34 != 0) {
            pvars->f34 = 0;
        }
    }
    if (D_001CCFD0.f76 == 0 && D_001CCFD0.f9E == 3 && D_001CCFD0.f98 < 7000) {
        func_003A1798();
        pvars->f34 = 0;
    }
}
/* localdecomp:end func_L32_003C3F10 */

/* localdecomp:start func_L32_003C3F98 */
/* Asks the voice-line controller to play one of its lines: kinds 0 to 3 and 6 set a request
   flag, 4 and 5 do nothing. */
void func_L32_003C3F98(void *moby, s32 kind) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    switch (kind) {
    case 0:
        *(s32 *)((u8 *)pvars + 0x20) = 1;
        return;
    case 1:
        *(s32 *)((u8 *)pvars + 0x24) = 1;
        return;
    case 2:
        *(s32 *)((u8 *)pvars + 0x28) = 1;
        return;
    case 3:
        *(s32 *)((u8 *)pvars + 0x2C) = 1;
        return;
    case 6:
        *(s32 *)((u8 *)pvars + 0x30) = 1;
        break;
    case 4:
    case 5:
        break;
    }
}
/* localdecomp:end func_L32_003C3F98 */

/* localdecomp:start func_L32_003C4000 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[4];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
} V_003C4000;

typedef struct {
    u8 pad0[0x1B04];
    s32 f1B04;
    u8 pad1B08[0x30];
    s32 f1B38;
    u8 pad1B3C[0x25C4 - 0x1B3C];
    s32 f25C4;
} G_003C4000;

extern G_003C4000 D_001A4BE0;
extern void func_003A2B68(s32, s32);

/* Plays the first pending voice line and marks the controller busy. After the five requested
   kinds it checks two one-time lines triggered by the hero's state (hero +0x1B04 equal to 3, and
   hero state 0xAD). */
void func_L32_003C4000(void *moby) {
    V_003C4000 *pvars = *(V_003C4000 **)((u8 *)moby + 0x68);

    if (pvars->f20 != 0) {
        pvars->f20 = 0;
        func_003A2B68((pvars->f0 & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    } else if (pvars->f24 != 0) {
        pvars->f24 = 0;
        func_003A2B68((pvars->f4 & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    } else if (pvars->f28 != 0) {
        pvars->f28 = 0;
        func_003A2B68((pvars->f8 & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    } else if (pvars->f2C != 0) {
        pvars->f2C = 0;
        func_003A2B68((pvars->fC & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    } else if (pvars->f30 != 0) {
        pvars->f30 = 0;
        func_003A2B68((pvars->f18 & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    } else if (D_001A4BE0.f1B04 == 3 && ((*(u8 *)&D_001A4BE0.f1B38 ^ 1) & 1)) {
        D_001A4BE0.f1B38 |= 1;
        func_003A2B68((pvars->f10 & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    } else if (D_001A4BE0.f25C4 == 0xAD && !(D_001A4BE0.f1B38 & 2)) {
        D_001A4BE0.f1B38 |= 2;
        func_003A2B68((pvars->f14 & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    }
}
/* localdecomp:end func_L32_003C4000 */
