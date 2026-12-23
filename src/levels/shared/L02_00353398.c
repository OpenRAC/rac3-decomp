#include "common.h"

typedef struct S_L02_003532F0 {
    f32 x;
    f32 y;
    u8 pad08[0xC];
    s32 state;
    f32 t18;
    f32 t1C;
} S_L02_003532F0;
typedef struct T_L02_003532F0 {
    f32 thr;
    f32 pad[6];
} T_L02_003532F0;
typedef struct O_L02_003532F0 {
    u8 pad00[0x20];
    s32 count;
    u8 pad24[0xC];
    f32 vx;
    f32 vy;
} O_L02_003532F0;

typedef struct B_L02_00352C80 {
    s32 id;
    u8 pad04[0x1C];
    s32 cnt20;
    s32 a24;
    s32 a28;
    s32 r2C;
    u8 pad30[0x10];
    s32 cnt40;
    s32 a44;
    s32 a48;
    s32 r4C;
    s32 flag50;
    f32 f54;
    f32 f58;
} B_L02_00352C80;
typedef struct A_L02_00352C80 {
    u8 pad00[0x20];
    u8 b20;
    u8 pad21[0x47];
    B_L02_00352C80 *sub;
} A_L02_00352C80;

/* declared by functions of L02_00352C80.c, which this file was cut from */
extern s32 func_00382498(s32, s32);
extern s32 func_L02_00353398(A_L02_00352C80 *, B_L02_00352C80 *);

/* localdecomp:start func_L02_00353398 */
/* from the NTSC-U draft nonmatching/levels/func_L02_00353398.c (func_L02_00352288), with PAL names */
__asm__(".extern D_L02_001DCF90, 4");
__asm__(".extern D_L02_001DCF94, 4");
__asm__(".extern D_L02_001DCF98, 4");
__asm__(".extern D_L02_001DCF9C, 4");
extern s32 D_L02_001DCF90;
extern s32 D_L02_001DCF94;
extern f32 D_L02_001DCF98;
extern f32 D_L02_001DCF9C;
extern s32 func_L02_00352F60(A_L02_00352C80 *, B_L02_00352C80 *, void *, f32);
extern void *func_L01_002FB660(void *, void *, s32, s32, s32, s32);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern s32 func_00382498(s32, s32);
extern void func_00382760(void *, f32, f32, f32);

/* Throws one piece of debris upward from a random spawn point, with random speed and direction.
   Returns 0 if no point qualified and 1 otherwise. */
s32 func_L02_00353398(A_L02_00352C80 *moby, B_L02_00352C80 *pvars) {
    f32 point[4];
    f32 velocity[4];
    s32 r;
    f32 pitch;
    f32 yaw;
    void *piece;

    r = func_L02_00352F60(moby, pvars, point, 0.8f);
    if (r == 0) {
        return 0;
    }
    if (r == -1) {
        return 1;
    }
    pitch = func_003824E0(0.7853982f, 1.5707964f);
    yaw = func_00382538();
    func_00382760(velocity, func_003824E0(D_L02_001DCF98, D_L02_001DCF9C) * 0.020000001f, yaw, pitch);
    point[2] = point[2] + 0.1f;
    piece = func_L01_002FB660(point, velocity, func_00382498((D_L02_001DCF90 * 5 + 2) / 6, (D_L02_001DCF94 * 5 + 2) / 6), 2, 0, 0);
    if (piece != 0) {
        func_L01_0043B9E8(piece, 0x7F, 0x40, 0x20);
    }
    return 1;
}
/* localdecomp:end func_L02_00353398 */

/* localdecomp:start func_L02_003534D8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003534D8;
typedef struct {
    u8 pad0[4];
    f32 f4;
    u8 pad8[2];
    u8 bA;
    u8 padB[0x51];
    s32 w5C;
} O_003534D8;

extern f32 D_L02_001DCFC8;
extern f32 D_L02_001DCFA0;
extern f32 D_L02_001DCFB8;
extern f32 D_L02_001DCFCC;
extern s32 D_L02_001DCFBC;
extern s32 D_L02_001DCFC0;
extern s32 D_L02_001DCFB4;
extern f32 D_L02_001DCFA4;
extern f32 D_L02_001DCFA8;
extern f32 D_L02_001DCFAC;
extern f32 D_L02_001DCFB0;
extern f32 D_L02_001DCFC4;
__asm__(".extern D_L02_001DCFC8, 4");
__asm__(".extern D_L02_001DCFA0, 4");
__asm__(".extern D_L02_001DCFB8, 4");
__asm__(".extern D_L02_001DCFCC, 4");
__asm__(".extern D_L02_001DCFBC, 4");
__asm__(".extern D_L02_001DCFC0, 4");
__asm__(".extern D_L02_001DCFB4, 4");
__asm__(".extern D_L02_001DCFA4, 4");
__asm__(".extern D_L02_001DCFA8, 4");
__asm__(".extern D_L02_001DCFAC, 4");
__asm__(".extern D_L02_001DCFB0, 4");
__asm__(".extern D_L02_001DCFC4, 4");
extern u8 D_L02_001E1280[];
extern u8 *D_L02_0021E134[];
__asm__(".extern D_L02_0021E134, 16");
extern s32 func_L02_00352F60(A_L02_00352C80 *, B_L02_00352C80 *, void *, f32);
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns one rising flame particle at a random spawn point, fading its color toward 0 beyond
   three quarters of the range. Returns 0 if no point qualified and 1 otherwise. */
s32 func_L02_003534D8(A_L02_00352C80 *moby, B_L02_00352C80 *pvars) {
    O_003534D8 *o = (O_003534D8 *)pvars;
    V4_003534D8 point;
    V4_003534D8 velocity;
    s32 r;
    s32 spin;
    s32 lifetime;
    s32 color;
    f32 range_fraction;
    f32 start_size;
    f32 size_scale;
    u8 *particle;
    V4_003534D8 *pv;

    r = func_L02_00352F60(moby, pvars, &point, D_L02_001DCFC8);
    if (r == 0) {
        return 0;
    }
    if (r == -1) {
        return 1;
    }
    qzero(&velocity);
    point.z = point.z - D_L02_001DCFA0;
    velocity.z = D_L02_001DCFB8 * 0.020000001f;
    range_fraction = func_0038CF00(&point, D_L02_001E1280);
    range_fraction = range_fraction / (D_L02_001DCFC8 * o->f4);
    if (range_fraction < 0.75f) {
        color = o->w5C;
    } else {
        color = func_0038DBD8(o->w5C, 0, (range_fraction - 0.75f) * 4.0f);
    }
    size_scale = 1.0f;
    if (o->bA != 0) {
        size_scale = D_L02_001DCFCC;
    }
    pv = &velocity;
    lifetime = func_00382498((D_L02_001DCFBC * 5 + 2) / 6, (D_L02_001DCFC0 * 5 + 2) / 6);
    spin = func_00382498(-D_L02_001DCFB4, D_L02_001DCFB4);
    start_size = func_003824E0(D_L02_001DCFA4, D_L02_001DCFA8) * size_scale * 210000.0f;
    particle = func_L01_0046FB40(&point, pv, lifetime, color, spin, 0x7F, 0, 0, start_size, func_003824E0(D_L02_001DCFAC, D_L02_001DCFB0) * size_scale * 210000.0f, D_L02_001DCFC4);
    if (particle != 0) {
        particle[2] = D_L02_0021E134[0][0];
    }
    return 1;
}
/* localdecomp:end func_L02_003534D8 */
