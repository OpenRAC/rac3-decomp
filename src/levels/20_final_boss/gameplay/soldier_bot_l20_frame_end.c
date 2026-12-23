#include "common.h"

typedef struct { u8 pad0[0x394]; s32 x394; u8 pad1[0x5C]; s16 x3F4; } T_003FB630;
typedef struct { u8 pad0[0x68]; T_003FB630 *x68; } O_003FB630;

/* declared by functions of L20_003FB630.c, which this file was cut from */
extern s32 func_L20_003FB3B0(void *);

/* localdecomp:start func_L20_003FEBA8 */
#include "vu0.h"
typedef struct { u8 p0[0xF8]; u8 xF8[4]; } E_003FEBA8;
typedef struct {
    u8 p0[0x220]; vu0_v4 v220; u8 p230[0xA0]; u8 x2D0[0xFC]; u8 x3CC[4]; u8 x3D0[4]; u8 x3D4[4];
    u8 p3D8[0x14]; E_003FEBA8 *x3EC;
} P_003FEBA8;
extern f32 D_L20_001E2E80[];
__asm__(".extern D_L20_001E2E80, 16");
__asm__(".extern D_L20_001DF5F0, 4");
__asm__(".extern D_L20_001DF5F4, 4");
__asm__(".extern D_L20_001DF5F8, 4");
extern f32 D_L20_001DF5F0;
extern f32 D_L20_001DF5F4;
extern f32 D_L20_001DF5F8;
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern void func_L01_00451DF8(void *, void *, s32, s32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L01_0040EE50(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L20_003FB350(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D0C8(f32);
extern f32 func_L01_00448728(s32, f32, s32, f32, f32, f32, s32);
extern void func_L20_003FF448(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L05_0035B1A0(u8 *);
extern void func_L05_0035B308(u8 *);

/* Per-frame upkeep: ticks two timers and the frame counter, turns a joint of the companion
   toward the target point at pvars +0x220 (or lets it settle back when the target is behind),
   and queues the draw callbacks while the moby is visible. */
void func_L20_003FEBA8(u8 *moby) {
    P_003FEBA8 *pvars = *(P_003FEBA8 **)(moby + 0x68);
    vu0_v4 to_target;
    vu0_v4 inverse_rotation[3];
    f32 angle;

    func_0038CAD0(pvars->x3D0);
    func_0038CB00(pvars->x3D4);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    }
    func_L01_00451DF8(pvars->x3EC, pvars->x2D0, 3, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L20_001E2E80, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
    vec_sub_ba(&to_target, &pvars->v220, moby + 0x10);
    func_L01_0040EE50(inverse_rotation, moby + 0xC0);
    func_0038D000(&to_target, &to_target, inverse_rotation);
    if (to_target.x > 0.0f || func_L20_003FB350(pvars->x3EC) != 0) {
        func_0038CF68(&to_target, &to_target, 1.0f);
        angle = func_0038D0C8(to_target.y);
        func_L01_00448728((s32)pvars->x3EC->xF8, angle, (s32)pvars->x3CC,
                          D_L20_001DF5F0 * 0.017453292f * 0.00040000002f,
                          D_L20_001DF5F4 * 0.017453292f * 0.00040000002f,
                          D_L20_001DF5F8 * 0.017453292f * 0.020000001f, 0);
    } else {
        func_L01_00448728((s32)pvars->x3EC->xF8, 0.0f, (s32)pvars->x3CC,
                          D_L20_001DF5F0 * 0.017453292f * 0.00040000002f,
                          D_L20_001DF5F4 * 0.017453292f * 0.00040000002f,
                          D_L20_001DF5F8 * 0.017453292f * 0.020000001f, 0);
    }
    if (moby[0x31] != 0) {
        if (func_L20_003FB3B0(moby) != 0) {
            func_L20_003FF448(moby);
            func_L01_00404808(func_L05_0035B308, moby);
        }
        func_L01_00404808(func_L05_0035B1A0, moby);
    }
}
/* localdecomp:end func_L20_003FEBA8 */
