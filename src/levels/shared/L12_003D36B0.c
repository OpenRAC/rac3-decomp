#include "common.h"

typedef struct {
    void (*f0)(u8 *);
    void (*f4)(u8 *);
} Vt003D1AA8;
typedef struct {
    s32 a;
    f32 b;
    s32 c;
    f32 d;
} Src_3D1EB8;

typedef struct {
    u8 pad0[0x19E0];
    u8 *f19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    s32 f25C0;
} G_003D1BE8;
typedef struct {
    u8 pad0[0x140];
    s32 target;
    u8 pad144[0x160 - 0x144];
    u8 f160[0x1C8 - 0x160];
    f32 yaw_target;
    u8 pad1CC[0x1E0 - 0x1CC];
    u8 f1E0[0x240 - 0x1E0];
    f32 pitch_target;
    u8 pad244[0x274 - 0x244];
    f32 aim_yaw;
    f32 aim_pitch;
} P_003D1BE8;

/* declared by functions of L12_003D2E60.c, which this file was cut from */
extern void func_L12_003D36B0(u8 *, s32);
extern s32 func_L12_003D3748(s32, u8 *, s32);
extern void func_L12_003D37F0(u8 *, P_003D1BE8 *);
extern Vt003D1AA8 *func_L01_0043B548(s32 a0, s32 a1);

/* localdecomp:start func_L12_003D36B0 */
extern void func_L01_0044EA78(u8 *a0, u8 *a1);
extern Vt003D1AA8 *func_L01_0043B548(s32 a0, s32 a1);
extern void func_003C2880(u8 *a0);
/* Removes the turret: unhooks its two joint layers, then either passes the moby to class
   0x19E1's handler (also calling its second entry when a1 is set) or deletes it. */
void func_L12_003D36B0(u8 *moby, s32 full) {
    u8 *pvars = *(u8 **)(moby + 104);
    Vt003D1AA8 *handler;
    func_L01_0044EA78(moby, pvars + 352);
    func_L01_0044EA78(moby, pvars + 480);
    if (*(s32 *)(pvars + 336) != 0) {
        handler = func_L01_0043B548(6625, 108);
        handler->f0(moby);
        if (full != 0) {
            handler->f4(moby);
        }
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L12_003D36B0 */

/* localdecomp:start func_L12_003D3748 */
extern void func_L01_00456C98(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Looks for an enemy target using one of two search settings in the pvars (a2 non-zero picks the
   +0x260 pair, else the +0x268 pair) and returns whether one is held at pvars +0x14C. */
s32 func_L12_003D3748(s32 moby, u8 *pvars, s32 first_set) {
    if (first_set) {
        func_L01_00456C98(moby, *(s32 *)(pvars + 608), 0, 0, 0, 1, 1, 0, 0, 0,
                      *(f32 *)(pvars + 612), *(f32 *)(pvars + 612) + *(f32 *)(pvars + 612), 1.0f);
    } else {
        func_L01_00456C98(moby, *(s32 *)(pvars + 616), 0, 0, 0, 1, 1, 0, 0, 0,
                      *(f32 *)(pvars + 620), *(f32 *)(pvars + 620) + *(f32 *)(pvars + 620), 1.0f);
    }
    return *(s16 *)(pvars + 332) != 0;
}
/* localdecomp:end func_L12_003D3748 */

/* localdecomp:start func_L12_003D37F0 */
/* PAL port of the NTSC-U match src/us/levels/func_L12_003D1BE8.c */


extern G_003D1BE8 D_001A4BE0_003D1BE8;
extern f32 func_0038DB00(f32, f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern u8 D_L12_001E2780[];
extern f32 D_L12_001DEEF0;
extern f32 D_L12_001DEEF4;
extern f32 D_L12_001DEEFC;
extern f32 D_L12_001DEF00;
__asm__(".extern D_L12_001DEEF0, 4");
__asm__(".extern D_L12_001DEEF4, 4");
__asm__(".extern D_L12_001DEEFC, 4");
__asm__(".extern D_L12_001DEF00, 4");

/* Drives the turret's two joint layers toward its aim angles each frame, twice as strongly while
   the target is the hero in the class 0x1A17 vehicle, and probes the ground when drawn and near
   the camera. */
void func_L12_003D37F0(u8 *moby, P_003D1BE8 *pvars)
{
    if (pvars->target == D_001A4BE0_003D1BE8.f25C0 && D_001A4BE0_003D1BE8.f19E0 != 0 &&
        *(s16 *)(D_001A4BE0_003D1BE8.f19E0 + 0xAA) == 0x1A17) {
        pvars->yaw_target = func_0038DB00(pvars->aim_yaw, *(f32 *)(moby + 0xF8));
        func_L01_0044E850(moby, pvars->f160, 0, D_L12_001DEEF0 * 2.0f * 1.44f, D_L12_001DEEF4 * 2.0f * 1.44f);
        pvars->pitch_target = pvars->aim_pitch;
        func_L01_0044E850(moby, pvars->f1E0, 2, D_L12_001DEEFC * 2.0f * 1.44f, D_L12_001DEF00 * 2.0f * 1.44f);
    } else {
        pvars->yaw_target = func_0038DB00(pvars->aim_yaw, *(f32 *)(moby + 0xF8));
        func_L01_0044E850(moby, pvars->f160, 0, D_L12_001DEEF0 * 1.44f, D_L12_001DEEF4 * 1.44f);
        pvars->pitch_target = pvars->aim_pitch;
        func_L01_0044E850(moby, pvars->f1E0, 2, D_L12_001DEEFC * 1.44f, D_L12_001DEF00 * 1.44f);
    }
    if (moby[0x31] != 0 && func_L01_0040E548(D_L12_001E2780, moby + 0x10) < 576.0f) {
        func_L01_004472C0(moby);
        moby[0x6F] = 0x16;
    }
}
/* localdecomp:end func_L12_003D37F0 */
