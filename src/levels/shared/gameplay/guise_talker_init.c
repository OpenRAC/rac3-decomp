#include "common.h"

/* localdecomp:start func_L22_003B6698 */
/* from the NTSC-U draft (func_L22_003B4E48) with PAL names and constants; the 0x40 store is a struct field so it does not depend on the D_001D545C load (sched order) */
typedef int Q_003B6698 __attribute__((mode(TI)));
extern s32 func_00382468(s32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(void *, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
typedef struct { u8 pad[0x464]; u8 spent[1]; } S_003B6698;
extern S_003B6698 D_L22_00236640;
typedef struct { u8 pad[0x40]; f32 f40; } P_003B6698;
extern u8 D_001BBE90[];
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");

/* Initializes the talking creature: sets its draw and collision values, fills its pvars
   (turning, movement, damage and conversation settings), marks it already beaten if the level's
   kill table says so, creates the moby it holds when one is asked for, and picks the starting
   state. Always returns 0. */
s32 func_L22_003B6698(u8 *moby) {
    u8 *pvars;
    s32 uid, b, c;

    moby[0x30] = 64;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
    pvars = *(u8 **)(moby + 0x68);
    if (func_00382468(2)) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    *(Q_003B6698 *)(pvars + 0x4E0) = *(Q_003B6698 *)(moby + 0x10);
    *(Q_003B6698 *)(pvars + 0x4F0) = *(Q_003B6698 *)(moby + 0x10);
    *(f32 *)(pvars + 0x448) = func_L01_00443A18(0.0f, 20.0f) * 0.017453292f;
    pvars[0x170] = 17;
    *(s32 *)(pvars + 0x390) = 100;
    *(s32 *)(pvars + 0x394) = 167;
    *(f32 *)(pvars + 0x35C) = 2.7925267f;
    *(f32 *)(pvars + 0x358) = -2.7925267f;
    *(f32 *)(pvars + 0x354) = 1.5707964f;
    pvars[0x1A8] = 4;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    if (func_00382468(2)) {
        pvars[0x176] = 9;
        pvars[0x1D3] = 17;
        pvars[0x1D2] = 11;
    } else {
        pvars[0x1D3] = 19;
        pvars[0x176] = 10;
        pvars[0x1D2] = 10;
    }
    *(f32 *)(pvars + 0x17C) = 0.3f;
    *(f32 *)(pvars + 0x180) = 0.020000001f;
    *(f32 *)(pvars + 0x184) = 0.010000001f;
    *(f32 *)(pvars + 0x188) = 0.014f;
    *(f32 *)(pvars + 0x18C) = 0.00080000004f;
    pvars[0x1DA] = 4;
    pvars[0x1DB] = 255;
    pvars[0x1A9] = 1;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    *(f32 *)(pvars + 0x1A0) = *(f32 *)(moby + 0x18) - 10.0f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x70) = 0.5f;
    *(f32 *)(pvars + 0x74) = 0.25f;
    *(f32 *)(pvars + 0x78) = 0.65f;
    *(f32 *)(pvars + 0x80) = 1.553343f;
    *(f32 *)(pvars + 0xA0) = 0.17453292f;
    *(f32 *)(pvars + 0x9C) = 0.002f;
    *(f32 *)(pvars + 0xA4) = 0.3f;
    func_L01_0045BD78(moby, 0.0032000002f, 0.050000004f, 0.0050265486f, 0.12566371f);
    pvars[0x58] = 20;
    pvars[0x5A] = 14;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(f32 *)(pvars + 0x30) = 1.0f;
        *(u16 *)(pvars + 0x34) = 1;
    }
    uid = *(u16 *)(moby + 0xB2);
    if (D_L22_00236640.spent[(s16)uid] || (b = D_001BBE90[((s16)uid >> 1) + (D_001D545C << 10)], b = (uid & 1) ? (b >> 4) & 7 : b & 7)) {
        pvars[0x3E] = 1;
    } else {
        pvars[0x3E] = 3;
    }
    pvars[0x39] = 1;
    ((P_003B6698 *)pvars)->f40 = 0.5f;
    if (D_001D545C == 22) {
        pvars[0x64] = 0;
        pvars[0x3F] = 0;
    }
    *(s32 *)(pvars + 0x450) = 0;
    *(s32 *)(pvars + 0x4AC) = -1;
    *(s32 *)(pvars + 0x454) = 0;
    *(s32 *)(pvars + 0x458) = 0;
    *(s32 *)(pvars + 0x45C) = 0;
    *(s32 *)(pvars + 0x490) = 0;
    *(s32 *)(pvars + 0x494) = 0;
    *(s32 *)(pvars + 0x498) = 0;
    *(s32 *)(pvars + 0x49C) = 0;
    *(s32 *)(pvars + 0x4A0) = 0;
    *(s32 *)(pvars + 0x4A4) = 0;
    *(s32 *)(pvars + 0x460) = 0;
    *(s32 *)(pvars + 0x480) = 0;
    *(s32 *)(pvars + 0x484) = 0;
    *(s32 *)(pvars + 0x48C) = 0;
    *(s32 *)(pvars + 0x47C) = 0;
    uid = *(u16 *)(moby + 0xB2);
    if (D_L22_00236640.spent[(s16)uid] || (c = D_001BBE90[((s16)uid >> 1) + (D_001D545C << 10)], (uid & 1) ? (c >> 4) & 7 : c & 7)) {
        (*(s32 *)(pvars + 0x4A0))++;
    }
    if (*(s32 *)(pvars + 0x488)) {
        *(u8 **)(pvars + 0x48C) = func_003C24B0(0x1A3C, 128);
        if (*(u8 **)(pvars + 0x48C)) {
            func_L01_00456160(*(u8 **)(pvars + 0x48C), moby);
            (*(u8 **)(pvars + 0x48C))[0x30] = 0;
            *(u16 *)(*(u8 **)(pvars + 0x48C) + 0x32) = *(u16 *)(moby + 0x32);
            *(s32 *)(*(u8 **)(pvars + 0x48C) + 0x98) = 0;
            *(u16 *)(*(u8 **)(pvars + 0x48C) + 0x34) |= 2;
        }
    }
    func_00382468(10);
    if (*(s32 *)(pvars + 0x470) != -1) {
        func_003C3A10(moby, 0, func_00382468((*(u8 **)(*(u8 **)(moby + 0x24) + 0x48))[0x10]), 0);
        func_L01_004450F0(moby, 1, 0);
    } else {
        func_003C3A10(moby, 0, func_00382468((*(u8 **)(*(u8 **)(moby + 0x24) + 0x48))[0x10]), 0);
        func_L01_004450F0(moby, 4, 1);
    }
    return 0;
}
/* localdecomp:end func_L22_003B6698 */
