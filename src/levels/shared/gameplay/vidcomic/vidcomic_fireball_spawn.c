#include "common.h"
typedef int Q_00347348 __attribute__((mode(TI)));

/* localdecomp:start func_L30_00347348 */
#include "vu0.h"
__asm__(".extern D_L30_001DCF48, 4");
extern f32 D_L30_001DCF48;
extern Q_00347348 D_L30_001E9020;
extern u8 *func_003C24B0(s32, s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L30_00346ED8(u8 *);
extern s32 func_L30_0034DB30(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Spawns a vid-comic fireball (class 0x15C6) at a position, flying at the given angle in the x-z
   plane. If a wall lies between it and the hero's side it starts at the hit point, already
   exploding. */
void func_L30_00347348(Q_00347348 *pos, f32 angle) {
    u8 *moby = func_003C24B0(0x15C6, 0xB0);
    u8 *pvars;
    if (moby == 0) {
        return;
    }
    *(Q_00347348 *)(moby + 0x10) = *pos;
    pvars = *(u8 **)(moby + 0x68);
    moby[0x30] = 0xFF;
    qzero(pvars + 0x80);
    qzero(pvars + 0x90);
    *(f32 *)(pvars + 0x90) = func_0038D098(angle) * D_L30_001DCF48;
    *(f32 *)(pvars + 0x98) = func_0038D0B0(angle) * D_L30_001DCF48;
    *(f32 *)(pvars + 0xA0) = angle;
    func_L30_00346ED8(moby);
    if (func_L30_0034DB30(moby)) {
        *(Q_00347348 *)(moby + 0x10) = D_L30_001E9020;
        func_L01_004450F0(moby, 2, -1);
    } else {
        func_L01_004450F0(moby, 1, -1);
    }
}
/* localdecomp:end func_L30_00347348 */

/* localdecomp:start func_L30_00347428 */
__asm__(".extern D_L30_001DF2C0, 4");
extern s32 D_L30_001DF2C0;
extern u8 D_001A30B0[];
extern void func_L30_00347EF0(u8 *);
extern void func_L30_00348198(u8 *);
extern s32 func_L30_00347600(u8 *);
extern void func_L30_00347FC8(u8 *);
extern s32 func_L30_0034D8D8(u8 *, f32);
extern void func_L30_003477C8(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_L01_00456250(void *);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);

/* Update of a hazard that crawls along walls. After init it searches for a surface, crawls along
   it with a looping sound, or waits to be triggered or to come into view, depending on its
   flags. State 0x42 stops the sound. Every state ends with the effects and damage step. */
void func_L30_00347428(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *sound_slot;
    s32 slot;

    switch (moby[0x20]) {
    case 0x42:
        slot = *(s32 *)(pvars + 0x64);
        if (slot != -1 && *(u8 **)((sound_slot = D_001A30B0 + (slot << 7)) + 0xDC) == moby && sound_slot[0xD0] != 0) {
            func_003A4F28(slot);
        }
        *(s32 *)(pvars + 0x64) = -1;
        break;
    case 0:
        func_L30_00347EF0(moby);
        if (*(s32 *)(pvars + 0x6C) != 0) {
            func_L01_004450F0(moby, 3, -1);
        } else if (*(s32 *)(pvars + 0x68) & 1) {
            func_L01_004450F0(moby, 4, -1);
        } else {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 1:
        func_L30_00348198(moby);
        if (func_L30_00347600(moby)) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        func_L30_00347FC8(moby);
        func_L30_00348198(moby);
        func_L30_00347600(moby);
        if (*(s32 *)(pvars + 0x64) == -1 || *(u8 **)((sound_slot = D_001A30B0 + (*(s32 *)(pvars + 0x64) << 7)) + 0xDC) != moby || sound_slot[0xD0] == 0) {
            *(s32 *)(pvars + 0x64) = func_003A52A0(0, 4, moby);
        }
        break;
    case 3:
        if (func_L01_00456250(moby)) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 4:
        if (func_L30_0034D8D8(moby + 0x10, 1.0f) && D_L30_001DF2C0 >= 6) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    }
    func_L30_003477C8(moby);
}
/* localdecomp:end func_L30_00347428 */

/* localdecomp:start func_L30_00347600 */
#include "vu0.h"
extern Q_00347348 D_L30_001E9020;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
__asm__(".extern D_L30_001DD000, 4");
extern f32 D_L30_001DD000;
__asm__(".extern D_L30_001DD010, 4");
extern f32 D_L30_001DD010;
extern f32 func_0038DB48(f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);

/* Keeps the crawler stuck to a surface: probes around its heading in widening steps up to 90
   degrees, and on a hit adopts that angle, pulls itself back to its radius and returns 1. With
   no surface it steps along its heading and returns 0. */
s32 func_L30_00347600(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 sweep = 0.0f;
    f32 angle;
    vu0_v4 probe;
    u8 *pos = moby + 0x10;

    do {
        angle = func_0038DB48(*(f32 *)(pvars + 0x48) + sweep);
        probe.x = func_0038D098(angle) * (*(f32 *)(pvars + 0x40) + *(f32 *)(pvars + 0x44));
        probe.z = func_0038D0B0(angle) * (*(f32 *)(pvars + 0x40) + *(f32 *)(pvars + 0x44));
        probe.y = 0.0f;
        vec_add_ba(&probe, &probe, moby + 0x10);
        if (func_003D3CB0(pos, &probe, 0x12, moby, 0)) {
            *(f32 *)(pvars + 0x48) = angle;
            __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(probe) : "m"(*(vu0_v4 *)&D_L30_001E9020), "m"(*(vu0_v4 *)(moby + 0x10)) : "vf1", "vf2");
            if (*(f32 *)(pvars + 0x40) < func_0038CEA8(&probe)) {
                func_0038CF68(&probe, &probe, func_0038CEA8(&probe) - *(f32 *)(pvars + 0x40));
                __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                        : "=m"(*(vu0_v4 *)(moby + 0x10)) : "m"(*(vu0_v4 *)(moby + 0x10)), "m"(probe) : "vf1", "vf2");
            }
            return 1;
        }
        sweep = sweep <= 0.0f ? D_L30_001DD010 - sweep : -sweep;
    } while (sweep < 1.5707964f);
    probe.x = func_0038D098(*(f32 *)(pvars + 0x48)) * D_L30_001DD000;
    probe.z = func_0038D0B0(*(f32 *)(pvars + 0x48)) * D_L30_001DD000;
    probe.y = 0.0f;
    vec_add_ab(moby + 0x10, moby + 0x10, &probe);
    return 0;
}
/* localdecomp:end func_L30_00347600 */
