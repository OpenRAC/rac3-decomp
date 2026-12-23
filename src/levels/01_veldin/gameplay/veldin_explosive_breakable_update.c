#include "common.h"

/* localdecomp:start func_L01_003B8190 */
typedef struct { u8 p0[0x20]; f32 f20; u8 p24[4]; s32 f28; s32 f2C; } S_83C0_G;
typedef struct { u8 p0[0x5F]; u8 b5F; } S_83C0_D;
typedef struct { u8 p0[0x64]; void *f64; S_83C0_D *f68; } S_83C0_R;
typedef struct { u8 p0[0x7C]; u16 h7C; } S_83C0_O;
extern S_83C0_G D_L01_001E2A40;
extern f32 D_L01_001DE774, D_L01_001DE778;
__asm__(".extern D_L01_001DE774, 4");
__asm__(".extern D_L01_001DE778, 4");
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_0038CF68(f32 *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern S_83C0_R *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void func_L01_003E37F0(void);
extern void func_003C2880(void *);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Q_8190;
typedef struct { Q_8190 q; void *a; s32 b; s32 c; f32 d; s32 e; s32 pad[3]; } S_8190_X;
extern u8 D_L01_001D66B0;
extern f32 D_L01_001DE760, D_L01_001DE764, D_L01_001DE768, D_L01_001DE76C, D_L01_001DE770;
__asm__(".extern D_L01_001DE760, 4");
__asm__(".extern D_L01_001DE764, 4");
__asm__(".extern D_L01_001DE768, 4");
__asm__(".extern D_L01_001DE76C, 4");
__asm__(".extern D_L01_001DE770, 4");
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_003D4D00(f32 *, s32, f32, void *, void *);
/* Explosive breakable: on a hit it shakes the camera (probably), throws off a class 0x1A53 piece
   along the hit's push, scatters debris, damages everything around it and removes itself. */
void func_L01_003B8190(S_83C0_O *moby) {
    f32 launch_velocity[4];
    S_8190_X damage;
    Q_8190 blast_pos;
    u8 *hit;
    f32 speed;
    S_83C0_R *piece;
    hit = (u8 *)func_L01_00447490(moby, -1, 0);
    if (hit != 0) {
        func_003A52A0(0, 0, moby);
        D_L01_001E2A40.f20 = 0.2f;
        D_L01_001E2A40.f28 = 0x7D;
        D_L01_001E2A40.f2C = 0;
        func_0038CF68(launch_velocity, hit + 0x10, D_L01_001DE760 * 0.020000001f);
        speed = func_003824E0(8.0f, 12.0f);
        piece = func_L01_003F79D8(moby, 2, 0x1A53, 0, (u8 *)moby + 0x10, (u8 *)moby + 0xF0, launch_velocity, 0xFF, speed, D_L01_001DE764, func_00382498(0x78, 0xB4), 0, 0x80);
        piece->f64 = func_L01_003E37F0;
        moby->h7C &= ~1;
        piece->f68->b5F = 8;
        speed = func_003824E0(10.0f, 20.0f);
        func_L01_00451FE0(moby, 0x1FE, &D_L01_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, D_L01_001DE768 * 0.6f, D_L01_001DE768, D_L01_001DE76C * 0.5f, D_L01_001DE76C, speed, -1.0f, 1.0f, 1.0f);
        damage.q = *(Q_8190 *)((u8 *)moby + 0xC0);
        damage.a = moby;
        damage.d = 2.0f;
        damage.e = 0;
        func_0038CF68(&blast_pos.x, (u8 *)moby + 0xE0, 0.5f);
        blast_pos = *(Q_8190 *)((u8 *)moby + 0x10);
        damage.b = 0x8000000;
        blast_pos.z += D_L01_001DE770;
        func_003D4D00(&blast_pos.x, 0x10, 10.0f, moby, &damage);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L01_003B8190 */

/* localdecomp:start func_L01_003B83C0 */
/* Breakable: on a hit it shakes the camera (probably), throws off a class 0x1A54 piece along the
   hit's push and removes itself, without the blast damage of func_L01_003B8190. */
void func_L01_003B83C0(S_83C0_O *moby) {
    f32 launch_velocity[4];
    u8 *hit;
    f32 speed;
    S_83C0_R *piece;
    hit = (u8 *)func_L01_00447490(moby, -1, 0);
    if (hit != 0) {
        func_003A52A0(0, 0, moby);
        D_L01_001E2A40.f20 = 0.2f;
        D_L01_001E2A40.f28 = 0x7D;
        D_L01_001E2A40.f2C = 0;
        func_0038CF68(launch_velocity, hit + 0x10, D_L01_001DE774 * 0.020000001f);
        speed = func_003824E0(12.0f, 16.0f);
        piece = func_L01_003F79D8(moby, 2, 0x1A54, 0, (u8 *)moby + 0x10, (u8 *)moby + 0xF0, launch_velocity, 0xFF, speed, D_L01_001DE778, func_00382498(0x78, 0xB4), 0, 0x80);
        piece->f64 = func_L01_003E37F0;
        moby->h7C &= ~1;
        piece->f68->b5F = 5;
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L01_003B83C0 */
