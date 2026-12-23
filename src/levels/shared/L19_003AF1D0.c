#include "common.h"

/* localdecomp:start func_L19_003AF1D0 */
typedef struct V4_003AF1D0 {
    f32 x, y, z, w;
} V4_003AF1D0;
typedef struct Eff_003AF1D0 {
    u8 pad0[0x2C];
    f32 f2C;
} Eff_003AF1D0;
typedef struct Hero_003AF1D0 {
    u8 pad0[0x98];
    f32 f98;
    u8 pad9C[0x1A30 - 0x9C];
    V4_003AF1D0 v1A30;
    V4_003AF1D0 v1A40;
    Eff_003AF1D0 *eff1A50;
    s32 w1A54;
    u8 pad1A58[4];
    f32 f1A5C;
    s32 w1A60;
    u8 pad1A64[0x25C0 - 0x1A64];
    void *w25C0;
    s32 w25C4;
    u8 pad25C8[4];
    s32 w25CC;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 b25E4;
} Hero_003AF1D0;
extern Hero_003AF1D0 D_001A4BE0;
extern f32 D_L19_001DE5C8;
__asm__(".extern D_L19_001DE5C8, 4");
extern f32 D_L19_001DE5CC;
__asm__(".extern D_L19_001DE5CC, 4");
extern f32 D_L19_001DE5D0;
__asm__(".extern D_L19_001DE5D0, 4");
extern f32 D_L19_001DE5D4;
__asm__(".extern D_L19_001DE5D4, 16");
extern f32 D_L19_001E2098[];
__asm__(".extern D_L19_001E2098, 16");
extern f32 D_L19_001E2114[];
__asm__(".extern D_L19_001E2114, 16");
extern u8 *D_001D52FC;
extern void func_L01_005110E8(void *, s32, f32, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_L01_004C7A18(f32, void *, void *, void *, void *, void *, s32, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_004F4E70(s32, s32);
extern void func_L19_004F32A0(s32, s32);
extern void func_L10_003A7160(void *);
extern Eff_003AF1D0 *func_L19_003AF428(void *, void *, void *);

/* When the hero's body kind is 1, previews a throw: aims from the hero's facing (or the camera
   in action 1) and traces where it would land. On a fire button press with the cooldown over,
   replaces the previous projectile with a new one. */
void func_L19_003AF1D0(void) {
    V4_003AF1D0 origin;
    V4_003AF1D0 velocity;
    V4_003AF1D0 aux;
    f32 elevation;
    f32 heading;
    f32 speed;
    f32 gravity;
    Eff_003AF1D0 *shot;
    s32 state;

    if (D_001A4BE0.b25E4 == 1) {
        gravity = D_L19_001DE5D4 * 0.00040000002f;
        elevation = D_L19_001DE5CC;
        heading = D_001A4BE0.f98;
        speed = D_L19_001DE5D0;
        if (D_001A4BE0.f1A5C != 0.0f) {
            elevation = D_001A4BE0.f1A5C;
        }
        func_L01_005110E8(&origin, 1, 0.4f, -0.2f, 0.45f);
        if (D_001A4BE0.w25C4 == 1) {
            f32 max_elevation;

            heading = D_L19_001E2098[0];
            elevation = func_0038DAB8(-D_L19_001E2114[0], elevation);
            elevation = func_0038DAB8(elevation, 0.32f);
            max_elevation = D_L19_001DE5C8;
            if (max_elevation < elevation) {
                elevation = max_elevation;
            }
            if (elevation < -max_elevation) {
                elevation = -max_elevation;
            }
        }
        func_00382760(&velocity, speed, heading, elevation);
        func_L01_004C7A18(gravity, &origin, &velocity, &D_001A4BE0.v1A30, &D_001A4BE0.v1A40, D_001A4BE0.w25C0, 0, (s32)&aux);
        D_001A4BE0.w1A54 = 1;
        state = D_001A4BE0.w25CC;
        if (state == 0 || state == 4 || state == 1) {
            if (func_0038CAD0(&D_001A4BE0.w1A60) != 0 && (*(s32 *)(D_001D52FC + 0x1A4) & 0x28) != 0) {
                func_L01_004F4E70(0x19, 0);
                if (D_001A4BE0.w25C4 != 1 && D_001A4BE0.w25C4 != 0x1D && D_001A4BE0.w25CC != 4) {
                    func_L19_004F32A0(0x4F, 1);
                }
                if (D_001A4BE0.eff1A50 != 0) {
                    func_L10_003A7160(D_001A4BE0.eff1A50);
                    D_001A4BE0.eff1A50 = 0;
                }
                D_001A4BE0.w1A60 = 0x21;
                shot = func_L19_003AF428(D_001A4BE0.w25C0, &origin, &velocity);
                D_001A4BE0.eff1A50 = shot;
                shot->f2C = shot->f2C * 1.7f;
            }
        }
    }
}
/* localdecomp:end func_L19_003AF1D0 */

/* localdecomp:start func_L19_003AF428 */
/* from the NTSC-U draft of func_L19_003AD7D8 (nonmatching/levels/func_L19_003AF428.c) */
#include "vu0.h"

extern vu0_v4 D_L19_001E8E60;
extern u8 *func_003C24B0(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00456160(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
struct Eff_003AF1D0; /* func_L19_003AF1D0 declares this function as Eff_003AF1D0 *(void *, void *, void *) */

/* Spawns the thrown projectile (class 0x1AB7) at origin with the given velocity and a random
   spin, and returns it, or 0 if no moby is free. If something is just behind the start point, it
   starts from a fixed hit point with the velocity reversed. */
struct Eff_003AF1D0 *func_L19_003AF428(void *thrower, void *origin, void *velocity) {
    f32 behind[4] __attribute__((aligned(16)));
    f32 start[4] __attribute__((aligned(16)));
    u8 *shot;
    u8 *pvars;
    vu0_q position;

    shot = func_003C24B0(0x1AB7, 0x80);
    if (shot != 0) {
        pvars = *(u8 **)(shot + 0x68);
        *(s32 *)pvars = 0xA7;
        *(f32 *)(pvars + 8) = func_003824E0(-0.041887905f, 0.041887905f);
        *(vu0_q *)(pvars + 0x20) = *(vu0_q *)velocity;
        func_L01_00456160(shot, thrower);
        position = *(vu0_q *)origin;
        *(vu0_q *)(shot + 0x10) = position;
        *(vu0_q *)start = position;
        func_0038CF68(behind, pvars + 0x20, -0.5f);
        vec_add_ab(behind, behind, start);
        if (func_003D3CB0(behind, start, 2, 0, 0) != 0) {
            *(vu0_q *)(shot + 0x10) = *(vu0_q *)&D_L19_001E8E60;
            func_0038CE20(pvars + 0x20, pvars + 0x20, -1.0f);
        }
        func_L01_004450F0(shot, 0, 0);
    }
    return (struct Eff_003AF1D0 *)shot;
}
/* localdecomp:end func_L19_003AF428 */
