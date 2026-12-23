#include "common.h"

/* localdecomp:start func_L03_0039AA48 */
extern f32 D_L03_001DE354;
__asm__(".extern D_L03_001DE354, 4");
extern f32 D_L03_001DE358;
__asm__(".extern D_L03_001DE358, 4");
extern f32 D_L03_001DE35C;
__asm__(".extern D_L03_001DE35C, 4");
extern f32 D_L03_001DE360;
__asm__(".extern D_L03_001DE360, 4");
extern f32 D_L03_001DE364;
__asm__(".extern D_L03_001DE364, 4");
extern f32 D_L03_001DE368;
__asm__(".extern D_L03_001DE368, 4");
extern f32 D_L03_001DE36C;
__asm__(".extern D_L03_001DE36C, 4");
extern f32 D_L03_001DE370;
__asm__(".extern D_L03_001DE370, 4");

extern void func_L03_0039AE90(u8 *m);
extern void func_L01_0044F450(void *, void *);
extern f32 func_003C41A0(void *, void *, f32, f32, f32, f32);
extern void func_L01_004450F0(u8 *o, s32 a, s32 b);
extern s32 func_L03_0039AFB0();
extern f32 func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

typedef struct T_0039AA48 {
    u8 p0[0x4B0];
    f32 f4B0;
    u8 p4B4[0x1C];
    f32 f4D0;
    u8 p4D4[0x10];
    f32 f4E4;
    f32 f4E8;
    u8 p4EC[0x10];
    f32 f4FC;
    u8 p500[8];
    f32 f508;
} T_0039AA48;

/* Updates a moving structure that follows the hero's presence in its cuboid: it lowers, turns
   its two attachments, then slides them out, and reverses each step when the hero leaves. */
void func_L03_0039AA48(u8 *moby) {
    T_0039AA48 *pvars;
    f32 extension;
    f32 retraction;

    pvars = *(T_0039AA48 **)(moby + 0x68);
    func_L03_0039AE90(moby);
    func_L01_0044F450(moby, pvars);
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        func_003C41A0(moby + 0x18, (u8 *)pvars + 0x500, D_L03_001DE35C, D_L03_001DE358 * 0.00040000002f, D_L03_001DE358 * 0.00040000002f, D_L03_001DE354 * 0.020000001f);
        if (*(f32 *)(moby + 0x18) <= D_L03_001DE35C) {
            func_L01_004450F0(moby, 3, -1);
        }
        if (func_L03_0039AFB0(moby) != 0) {
            return;
        }
        func_L01_004450F0(moby, 8, -1);
        return;
    case 3:
        func_L01_00448890(&pvars->f4B0, (u8 *)pvars + 0x504, 0, D_L03_001DE368 * 0.017453292f, D_L03_001DE364 * 0.017453292f * 0.00040000002f, D_L03_001DE364 * 0.017453292f * 0.00040000002f, D_L03_001DE360 * 0.017453292f * 0.020000001f);
        pvars->f4D0 = pvars->f4B0;
        if (pvars->f4B0 == D_L03_001DE368 * 0.017453292f) {
            func_L01_004450F0(moby, 4, -1);
        }
        if (func_L03_0039AFB0(moby) != 0) {
            return;
        }
        func_L01_004450F0(moby, 7, -1);
        return;
    case 4:
        pvars->f508 = pvars->f508 + D_L03_001DE370 * 1.2f;
        if (1.0f <= pvars->f508) {
            pvars->f508 = 1.0f;
            func_L01_004450F0(moby, 5, -1);
        }
        extension = (1.0f - func_0038D098(pvars->f508 * 3.1415927f)) * 0.5f;
        pvars->f4E4 = -D_L03_001DE36C * func_0038D0B0(pvars->f4D0) * extension;
        pvars->f4E8 = D_L03_001DE36C * func_0038D098(pvars->f4D0) * extension;
        if (func_L03_0039AFB0(moby) != 0) {
            return;
        }
        func_L01_004450F0(moby, 6, -1);
        return;
    case 5:
        if (func_L03_0039AFB0(moby) != 0) {
            return;
        }
        func_L01_004450F0(moby, 6, -1);
        return;
    case 6:
        pvars->f508 = pvars->f508 - D_L03_001DE370 * 1.2f;
        if (pvars->f508 <= 0.0f) {
            pvars->f508 = 0.0f;
            func_L01_004450F0(moby, 7, -1);
        }
        retraction = (1.0f - func_0038D098(pvars->f508 * 3.1415927f)) * 0.5f;
        pvars->f4E4 = -D_L03_001DE36C * func_0038D0B0(pvars->f4D0) * retraction;
        pvars->f4E8 = D_L03_001DE36C * func_0038D098(pvars->f4D0) * retraction;
        if (func_L03_0039AFB0(moby) == 0) {
            return;
        }
        func_L01_004450F0(moby, 4, -1);
        return;
    case 7:
        func_L01_00448890(&pvars->f4B0, (u8 *)pvars + 0x504, 0, 0.0f, D_L03_001DE364 * 0.017453292f * 0.00040000002f, D_L03_001DE364 * 0.017453292f * 0.00040000002f, D_L03_001DE360 * 0.017453292f * 0.020000001f);
        pvars->f4D0 = pvars->f4B0;
        if (pvars->f4B0 == 0.0f) {
            func_L01_004450F0(moby, 8, -1);
        }
        if (func_L03_0039AFB0(moby) == 0) {
            return;
        }
        func_L01_004450F0(moby, 3, -1);
        return;
    case 8:
        func_003C41A0(moby + 0x18, (u8 *)pvars + 0x500, pvars->f4FC, D_L03_001DE358 * 0.00040000002f, D_L03_001DE358 * 0.00040000002f, D_L03_001DE354 * 0.020000001f);
        if (pvars->f4FC <= *(f32 *)(moby + 0x18)) {
            func_L01_004450F0(moby, 1, -1);
        }
        if (func_L03_0039AFB0(moby) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        return;
    }
}
/* localdecomp:end func_L03_0039AA48 */

/* localdecomp:start func_L03_0039AE90 */
extern char *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern void func_L01_0044ED88(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044F888(void *, s32, s32, void *, s32);
extern void func_L01_004450F0(u8 *o, s32 a, s32 b);

/* First-frame set-up of the structure: saves its height, places its attachments, links those of
   classes 0x191F and 0x1920 to their transform slots and goes to state 1. */
void func_L03_0039AE90(u8 *moby) {
    u8 *pvars;
    s32 i;
    if (moby[0x20] != 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(pvars + 0x4FC) = *(f32 *)(moby + 0x18);
    *(s32 *)(pvars + 0x500) = 0;
    func_L01_0044ED88(moby, pvars, 0xF, *(s32 *)(pvars + 0x4F0), *(s32 *)(pvars + 0x4F4), -1, 7, 0);
    for (i = 0; i < 15; i++) {
        u8 *link = (u8 *)((s32)pvars + i * 0x50);
        if (link[0x4C] == 0) {
            u8 *other = (u8 *)D_L03_001DF99C + (*(s16 *)(link + 0x48) << 8);
            if (*(s16 *)(other + 0xAA) == 0x191F) {
                func_L01_0044F888(pvars, 0, *(s16 *)(link + 0x48), pvars + 0x4B0, 0);
            }
            if (*(s16 *)(other + 0xAA) == 0x1920) {
                func_L01_0044F888(pvars, 0, *(s16 *)(link + 0x48), pvars + 0x4D0, 0);
            }
        }
    }
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L03_0039AE90 */

/* localdecomp:start func_L03_0039AFB0 */
typedef struct {
    u8 pad[0x68];
    u8 *w68;
} Moby_003998B0;

extern u8 D_001A4C60[];
extern s32 func_00382380(void *, s32, s32);

/* Returns whether the hero is inside the cuboid numbered at pvars +0x4F8; 0 when there is none. */
s32 func_L03_0039AFB0(Moby_003998B0 *moby) {
    s32 inside;
    s32 cuboid = *(s32 *)(moby->w68 + 1272);
    if (cuboid == -1) {
        inside = 0;
    } else {
        inside = func_00382380(D_001A4C60, cuboid, 0) != 0;
    }
    return inside;
}
/* localdecomp:end func_L03_0039AFB0 */
