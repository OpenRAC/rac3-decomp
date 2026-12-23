#include "common.h"

/* localdecomp:start func_L30_00346D08 */
extern s32 D_L30_001DCF4C;
extern s32 D_L30_001DCF44;
extern f32 D_L30_001DCF40;
extern u8 D_L30_001E11A8[];

extern int func_L01_004561B8(u8 *);
extern void func_L01_004AAC98(int, int, u8 *, int);
extern void func_L30_0034CB68(u8 *, void *, int, int, int, int, f32, f32);
extern void func_L30_0034C8A8(void *, u8 *);
extern int func_0038CAD0(void *);
extern void func_003C2880(u8 *);

/* Fireball explosion state: on entry it starts a countdown and plays a sound; each frame it
   deals ball damage and emits particles, and removes the moby when the countdown ends. */
void func_L30_00346D08(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (func_L01_004561B8(moby)) {
        *(s32 *)(pvars + 164) = D_L30_001DCF4C;
        func_L01_004AAC98(29, 0, moby, 4963);
    }
    func_L30_0034CB68(moby, pvars + 144, 0, -1, 0, 0, (f32)D_L30_001DCF44, D_L30_001DCF40);
    func_L30_0034C8A8(D_L30_001E11A8, moby);
    if (func_0038CAD0(pvars + 164)) {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L30_00346D08 */

/* localdecomp:start func_L30_00346DA8 */
typedef int q_00346DA8 __attribute__((mode(TI)));
extern s32 D_L30_001DCF50;
extern s32 D_L30_001DCF54;
extern f32 D_L30_001DCF60;
extern f32 D_L30_001DCF64;
extern f32 D_L30_001DCF68;
extern f32 D_L30_001DCF74;
extern void func_L30_0034C958(u8 *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, f32, s32);
extern s32 func_00382498(s32, s32);

/* Update for the fireball's flight particles: on the first frame it places the particle near the
   fireball with a random color, rotation and size and a share of the fireball's velocity; after
   that it drifts and shrinks. */
void func_L30_00346DA8(u8 *particle, u8 *params) {
    s32 owner;
    u8 *pvars;
    f32 velocity_share;
    s32 system;
    if (params != 0) {
        owner = *(s32 *)params;
        system = *(s32 *)(params + 4);
        pvars = *(u8 **)(owner + 0x68);
        if (owner != 0 && pvars != 0 && system != 0) {
        if (*(u16 *)(params + 0xA) & 1) {
            *(q_00346DA8 *)(particle + 0x10) = *(q_00346DA8 *)(owner + 0x10);
            func_L30_0034C958(particle + 0x10, D_L30_001DCF60);
            velocity_share = D_L30_001DCF74;
            *(f32 *)(params + 0x10) = velocity_share * *(f32 *)(pvars + 0x90);
            *(f32 *)(params + 0x14) = velocity_share * *(f32 *)(pvars + 0x98);
            *(s32 *)(particle + 4) = func_0038DBD8(D_L30_001DCF50, func_003824E0(0.0f, 1.0f), D_L30_001DCF54);
            *(u8 *)(particle + 8) = func_00382498(0, 0xFF);
            *(f32 *)(particle + 0xC) = func_003824E0(D_L30_001DCF68, D_L30_001DCF64);
        }
        {
            s16 life_left = *(s16 *)(particle + 0xA);
            f32 shrink = (f32)life_left / (f32)(life_left + 1);
            *(f32 *)(particle + 0x10) = *(f32 *)(particle + 0x10) + *(f32 *)(params + 0x10);
            *(f32 *)(particle + 0x18) = *(f32 *)(particle + 0x18) + *(f32 *)(params + 0x14);
            *(f32 *)(particle + 0xC) = *(f32 *)(particle + 0xC) * shrink;
        }
    }
    }
}
/* localdecomp:end func_L30_00346DA8 */
