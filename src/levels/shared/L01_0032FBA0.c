#include "common.h"
#include "vu0.h"


/* localdecomp:start func_L01_0032FBA0 */
extern s32 func_0038CAD0(u8 *);
extern void func_L01_0032FF68(void *);

/* Draw callback of the upgraded turret: draws the muzzle flash while its timer runs. */
void func_L01_0032FBA0(u8 *moby) {
    if (((s32 (*)(s32))func_0038CAD0)(*(s32 *)(moby + 104) + 68) == 0) {
        func_L01_0032FF68(moby);
    }
}
/* localdecomp:end func_L01_0032FBA0 */

/* localdecomp:start func_L01_0032FBE0 */
/* Sets up a sprite quad for drawing: a 4 by 4 square in the YZ plane, standard texture
   coordinates and the default register words. */
void func_L01_0032FBE0(char *quad)
{
    *(long *)(quad + 112) = 0L;
    *(int *)(quad + 80) = 0;
    *(int *)(quad + 84) = 0;
    *(float *)(quad + 88) = 1.0f;
    *(int *)(quad + 92) = 0;
    *(int *)(quad + 96) = 0;
    *(float *)(quad + 100) = 1.0f;
    *(float *)(quad + 104) = 1.0f;
    *(float *)(quad + 108) = 1.0f;
    *(float *)(quad + 8) = -2.0f;
    *(float *)(quad + 24) = 2.0f;
    *(float *)(quad + 40) = -2.0f;
    *(float *)(quad + 56) = 2.0f;
    *(float *)(quad + 4) = -2.0f;
    *(float *)(quad + 36) = 2.0f;
    *(int *)(quad + 0) = 0;
    *(int *)(quad + 16) = 0;
    *(int *)(quad + 32) = 0;
    *(int *)(quad + 48) = 0;
    *(float *)(quad + 12) = 1.0f;
    *(float *)(quad + 28) = 1.0f;
    *(float *)(quad + 44) = 1.0f;
    *(long *)(quad + 128) = 0x0000FF9000000260L;
    *(float *)(quad + 20) = -2.0f;
    *(float *)(quad + 52) = 2.0f;
    *(float *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_0032FBE0 */

/* localdecomp:start func_L01_0032FC70 */
typedef struct { f32 x, y, z, w; } V_32FC70;
typedef union { vu0_q q; V_32FC70 v; } Q_32FC70;
typedef struct { Q_32FC70 v[4]; s32 col[4]; f32 uv[4][2]; long f70, f78, f80, f88; } S_32FC70;
extern long func_00389598(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_00382538(void);
extern void func_0038D328(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, void *, s32);
extern f32 D_L01_001E2880[];

/* Draws the upgraded turret's muzzle glow at a point as three camera-facing sprites, each half
   the size of the one before. */
void func_L01_0032FC70(void *a0, void *op) {
    f32 *pos = op;
    S_32FC70 quad;
    f32 transform[16] __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));
    f32 d[4] __attribute__((aligned(16)));
    f32 size;
    s32 color;
    f32 *camera;
    func_L01_0032FBE0((char *)&quad);
    quad.f78 = func_00389598(0x2C);
    quad.f80 = 0xFF9000000260UL;
    quad.f88 = 0x8000000048UL;
    quad.f70 = 0;
    color = (func_00382498(0x30, 0x40) << 24) + 0x8183F;
    quad.col[3] = color; quad.col[2] = color; quad.col[1] = color; quad.col[0] = color;
    camera = D_L01_001E2880;
    dir[3] = 0;
    dir[2] = func_0038D160(camera[80] - pos[0], camera[81] - pos[1]);
    dir[1] = -func_0038D160(func_0038CF38(pos, camera + 80), camera[82] - pos[2]);
    dir[0] = func_00382538();
    func_0038D328(transform, dir);
    vec_sub_ba(d, camera + 80, pos);
    func_0038CF68(d, d, 0.25f);
    transform[12] = pos[0] + d[0];
    transform[13] = pos[1] + d[1];
    transform[14] = pos[2] + d[2];
    transform[15] = 1.0f;
    size = func_003824E0(0.3f, 0.4f);
    func_0038CE20(&quad.v[0], &quad.v[0], size);
    func_0038CE20(&quad.v[1], &quad.v[1], size);
    func_0038CE20(&quad.v[2], &quad.v[2], size);
    func_0038CE20(&quad.v[3], &quad.v[3], size);
    func_003D2DA0(&quad, transform, 0);
    func_0038CE20(&quad.v[0], &quad.v[0], 0.5f);
    func_0038CE20(&quad.v[1], &quad.v[1], 0.5f);
    func_0038CE20(&quad.v[2], &quad.v[2], 0.5f);
    func_0038CE20(&quad.v[3], &quad.v[3], 0.5f);
    color = (func_00382498(0x40, 0x7F) << 24) + 0x103080;
    quad.col[3] = color; quad.col[2] = color; quad.col[1] = color; quad.col[0] = color;
    func_003D2DA0(&quad, transform, 0);
    func_0038CE20(&quad.v[0], &quad.v[0], 0.5f);
    func_0038CE20(&quad.v[1], &quad.v[1], 0.5f);
    func_0038CE20(&quad.v[2], &quad.v[2], 0.5f);
    func_0038CE20(&quad.v[3], &quad.v[3], 0.5f);
    color = (func_00382498(0x40, 0x7F) << 24) + 0x7F7F7F;
    quad.col[3] = color; quad.col[2] = color; quad.col[1] = color; quad.col[0] = color;
    func_003D2DA0(&quad, transform, 0);
}
/* localdecomp:end func_L01_0032FC70 */

/* localdecomp:start func_L01_0032FF68 */
#include "vu0.h"
typedef struct {
    vu0_v4 m[4];
    u32 col[4];
    f32 uv[8];
    long l70;
    long l78;
    long l80;
    long l88;
} A_0032FF68;
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DFB40, 16");
extern vu0_v4 D_L01_001E29C0;
extern void func_003C2F58(void *, s32, void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);

extern long func_00389598(s32);
extern void func_L01_0032FBE0(char *);
extern s32 func_0013D3E0();
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0(void *, void *, s32);

/* Draws the upgraded turret's muzzle flash: a glow and two streaks, a narrow one and a twice as
   wide one, along the barrel from joint point 1 or 2, alternating by frame. */
void func_L01_0032FF68(void *arg) {
    u8 *moby = arg;
    u8 *vars;
    A_0032FF68 inner_quad;
    A_0032FF68 outer_quad;
    vu0_v4 basis[4];
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 muzzle;
    vu0_v4 inner_half_width;
    vu0_v4 outer_half_width;
    f32 length;

    vars = *(u8 **)(moby + 0x68);
    if (D_L01_001DFB40 & 1) {
        func_003C2F58(moby, 1, &muzzle);
    } else {
        func_003C2F58(moby, 2, &muzzle);
    }
    start = muzzle;
    func_0038CF68(&end, vars + 0x30, func_003824E0(2.0f, 4.0f));
    func_0038D000(&end, &end, moby + 0xC0);
    vec_add_ab(&end, &end, &muzzle);
    func_L01_0032FC70(moby, &start);
    inner_quad.l78 = func_00389598(0x17);
    inner_quad.l80 = 0x0000FF9000000260L;
    inner_quad.col[0] = inner_quad.col[1] = 0x7F103080;
    inner_quad.l70 = 0;
    inner_quad.l88 = 0x0000008000000048L;
    inner_quad.col[2] = inner_quad.col[3] = 0x103080;
    outer_quad.l78 = func_00389598(0x17);
    *(vu0_q *)&inner_half_width = 0;
    *(vu0_q *)&outer_half_width = 0;
    outer_quad.l80 = 0x0000FF9000000260L;
    outer_quad.l88 = 0x0000008000000048L;
    outer_quad.l70 = 0;
    outer_quad.col[2] = outer_quad.col[3] = 0x103080;
    outer_quad.col[0] = outer_quad.col[1] = 0x3F103080;
    inner_half_width.w = 1.0f;
    outer_half_width.w = 1.0f;
    length = func_003824E0(0.1f, 0.3f);
    inner_half_width.z = length;
    outer_half_width.z = length + length;
    func_L01_0032FBE0((char *)&inner_quad);
    func_L01_0032FBE0((char *)&outer_quad);
    if ((func_0013D3E0() & 1) == 0) {
        inner_quad.uv[0] = 0.0f;
        inner_quad.uv[1] = 0.0f;
        inner_quad.uv[2] = 0.0f;
        inner_quad.uv[3] = 1.0f;
        inner_quad.uv[4] = 1.0f;
        inner_quad.uv[5] = 0.0f;
        inner_quad.uv[6] = 1.0f;
        inner_quad.uv[7] = 1.0f;
        outer_quad.uv[0] = 0.0f;
        outer_quad.uv[1] = 0.0f;
        outer_quad.uv[2] = 0.0f;
        outer_quad.uv[3] = 1.0f;
        outer_quad.uv[4] = 1.0f;
        outer_quad.uv[5] = 0.0f;
        outer_quad.uv[6] = 1.0f;
        outer_quad.uv[7] = 1.0f;
    } else {
        inner_quad.uv[0] = 0.0f;
        inner_quad.uv[1] = 1.0f;
        inner_quad.uv[2] = 0.0f;
        inner_quad.uv[3] = 0.0f;
        inner_quad.uv[4] = 1.0f;
        inner_quad.uv[5] = 1.0f;
        inner_quad.uv[6] = 1.0f;
        inner_quad.uv[7] = 0.0f;
        outer_quad.uv[0] = 0.0f;
        outer_quad.uv[1] = 1.0f;
        outer_quad.uv[2] = 0.0f;
        outer_quad.uv[3] = 0.0f;
        outer_quad.uv[4] = 1.0f;
        outer_quad.uv[5] = 1.0f;
        outer_quad.uv[6] = 1.0f;
        outer_quad.uv[7] = 0.0f;
    }
    vec_sub_ab(&basis[0], &end, &start);
    func_0038CF68(&basis[0], &basis[0], 1.0f);
    vec_sub_ab(&basis[1], &D_L01_001E29C0, &start);
    func_0038CE90(&basis[2], &basis[1], &basis[0]);
    func_0038CF68(&basis[2], &basis[2], 1.0f);
    func_0038CE90(&basis[1], &basis[0], &basis[2]);
    basis[3] = start;
    inner_quad.m[0] = inner_half_width;
    outer_quad.m[0] = outer_half_width;
    func_0038CE20(&inner_quad.m[1], &inner_quad.m[0], -1.0f);
    func_0038CE20(&outer_quad.m[1], &outer_quad.m[0], -1.0f);
    func_0038D028(&inner_quad.m[0], &inner_quad.m[0], basis);
    func_0038D028(&inner_quad.m[1], &inner_quad.m[1], basis);
    func_0038D028(&outer_quad.m[0], &outer_quad.m[0], basis);
    func_0038D028(&outer_quad.m[1], &outer_quad.m[1], basis);
    inner_half_width.z = inner_half_width.z * 0.15f;
    outer_half_width.z = inner_half_width.z + inner_half_width.z;
    basis[3] = end;
    inner_quad.m[2] = inner_half_width;
    outer_quad.m[2] = outer_half_width;
    func_0038CE20(&inner_quad.m[3], &inner_quad.m[2], -1.0f);
    func_0038CE20(&outer_quad.m[3], &outer_quad.m[2], -1.0f);
    func_0038D028(&inner_quad.m[2], &inner_quad.m[2], basis);
    func_0038D028(&inner_quad.m[3], &inner_quad.m[3], basis);
    func_0038D028(&outer_quad.m[2], &outer_quad.m[2], basis);
    func_0038D028(&outer_quad.m[3], &outer_quad.m[3], basis);
    func_003D2DA0(&inner_quad, 0, 0);
    func_003D2DA0(&outer_quad, 0, 0);
}
/* localdecomp:end func_L01_0032FF68 */

/* localdecomp:start func_L01_00330390 */
/* Switches an upgraded turret that is not already being destroyed to state 8, which blows it up. */
void func_L01_00330390(void *moby) {
    if ((u8) (*(u8 *)((u8 *)moby + 0x20)) < 8U) {
        *(u8 *)((u8 *)moby + 0x20) = 8U;
    }
}
/* localdecomp:end func_L01_00330390 */

LINKER_REMNANT("asm/levels", func_L01_003303B0);
