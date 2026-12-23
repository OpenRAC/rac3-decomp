#include "common.h"

typedef struct {
    f32 value;
    s32 pad;
} Item_408D28;

LINKER_REMNANT("asm/levels", func_L01_0040A8B8);

/* localdecomp:start func_L01_0040A8C0 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos[4];
    s32 color[4];
    f32 uv[4][2];
    u8 data[32];
} Packet_0040A8C0;
typedef struct {
    vu0_v4 p0;
    vu0_v4 p1;
    Packet_0040A8C0 pkt;
    vu0_v4 dir;
    vu0_v4 view;
    vu0_v4 side;
} Frame_0040A8C0;
extern vu0_v4 D_L01_001E29C0;
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_003D2DA0(void *, void *, s32);
/* Draws a camera-facing beam quad from one point to the other, width wide at the start and width
   * ratio at the end, with four corner colors and the texture scrolled by scroll. */
void func_L01_0040A8C0(vu0_v4 *from, vu0_v4 *to, s32 tex, s32 blend, f32 width, f32 ratio, f32 scroll, s32 c0, s32 c1, s32 c2, s32 c3) {
    Frame_0040A8C0 f;
    f32 end_width, one, zero, u0, u1;
    one = 1.0f;
    f.p0 = *from;
    f.p1 = *to;
    func_003D93B0(&f.pkt, tex, blend, 128);
    vec_sub_ba(&f.dir, &f.p1, &f.p0);
    vec_sub_ab(&f.view, &D_L01_001E29C0, &f.p0);
    func_0038CF68(&f.view, &f.view, one);
    func_0038CE90(&f.side, &f.dir, &f.view);
    func_0038CF68(&f.side, &f.side, width);
    vec_add_ba(&f.pkt.pos[0], &f.side, &f.p0);
    func_0038CF68(&f.side, &f.side, -width);
    vec_add_ba(&f.pkt.pos[1], &f.side, &f.p0);
    func_0038CE90(&f.side, &f.dir, &f.view);
    end_width = width * ratio;
    func_0038CF68(&f.side, &f.side, end_width);
    vec_add_ba(&f.pkt.pos[2], &f.side, &f.p1);
    func_0038CF68(&f.side, &f.side, -end_width);
    vec_add_ab(&f.pkt.pos[3], &f.side, &f.p1);
    zero = 0.0f;
    u0 = scroll + zero;
    u1 = scroll + one;
    f.pkt.pos[3].w = one;
    f.pkt.pos[2].w = one;
    f.pkt.pos[1].w = one;
    f.pkt.pos[0].w = one;
    f.pkt.uv[0][0] = u0;
    f.pkt.uv[0][1] = zero;
    f.pkt.uv[1][0] = u0;
    f.pkt.uv[1][1] = one;
    f.pkt.uv[2][0] = u1;
    f.pkt.uv[2][1] = zero;
    f.pkt.uv[3][0] = u1;
    f.pkt.uv[3][1] = one;
    f.pkt.color[0] = c0;
    f.pkt.color[1] = c1;
    f.pkt.color[2] = c2;
    f.pkt.color[3] = c3;
    func_003D2DA0(&f.pkt, 0, 0);
}
/* localdecomp:end func_L01_0040A8C0 */

/* localdecomp:start func_L01_0040AAC8 */
#include "vu0.h"
typedef struct {
    vu0_v4 off;      /* 0x00 */
    vu0_v4 q;        /* 0x10 */
    vu0_v4 r2;       /* 0x20 */
    vu0_v4 view;     /* 0x30 */
    vu0_v4 side;     /* 0x40 */
    vu0_v4 up;       /* 0x50 */
    vu0_v4 pos;      /* 0x60 */
    vu0_v4 roll;     /* 0x70 */
    vu0_v4 rollm[4]; /* 0x80: func_0038D830 writes a 3-row matrix here */
} Frame_0040AAC8;
extern vu0_v4 D_L01_001E29C0;
typedef struct { f32 x, y, z; } V3_0040AAC8;
extern V3_0040AAC8 D_L01_001E9080[];
/* the colour table: retail passes and walks it through an la (adjacent lui/addiu), small data to the compiler (docs/build/globals.md) */
extern u32 D_L01_001DFA20[16] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DFA20, 64");
extern f32 D_L01_001E9140[];
extern f32 D_L01_002C5200[];
extern f32 D_L01_002C5308[];
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038D750(void *, s32, f32);
extern void func_0038D830(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038C750(void);
extern long func_00389598(s32);
extern void func_003A9440(s32, unsigned long);
extern void func_003D3A24(s32, void *, void *, void *, s32);

/* Draws a 16-sided disc facing the camera: first the mask texture, then a second texture rotated
   by uv_angle, in the given color. radius sizes the disc, uv_scale scales the texture, push
   moves it towards the camera. */
void func_L01_0040AAC8(vu0_v4 *pos, s32 mask_texture, s32 texture, s32 colour, s32 mix, f32 radius, f32 uv_scale, f32 unused, f32 roll,
                       f32 uv_angle, f32 push) {
    Frame_0040AAC8 f;
    f32 one, half, sn, cs, tA, tB;
    s32 i, j;
    u32 *c;

    one = 1.0f;
    f.pos = *pos;
    vec_sub_ab(&f.view, &D_L01_001E29C0, &f.pos);
    func_0038CF68(&f.view, &f.view, one);
    func_0038CE90(&f.side, &f.view, (u8 *)&D_L01_001E29C0 + 0x40);
    func_0038CF68(&f.side, &f.side, one);
    func_0038CE90(&f.up, &f.side, &f.view);
    if (roll != 0.0f) {
        func_0038D750(&f.roll, 0, roll);
        func_0038D830(&f.roll, &f.rollm[0]);
        func_0038D5F0(&f.view, &f.view, &f.rollm[0]);
    }
    uv_scale = one / uv_scale;
    func_0038CE20(&f.off, &f.view, push);
    vec_add_ab(&f.pos, &f.pos, &f.off);
    half = 0.5f;
    func_0038CE20(&f.side, &f.side, radius);
    func_0038CE20(&f.up, &f.up, radius);
    qzero(&f.q);
    for (i = 0, c = D_L01_001DFA20; i < 16; i++) {
        j = (i * ((((i & 1) << 1) - 1) << 2)) & 0x3C;
        f.q.y = D_L01_002C5308[j];
        f.q.z = D_L01_002C5200[j];
        func_0038D028(&f.r2, &f.q, &f.view);
        D_L01_001E9080[i].x = f.r2.x;
        D_L01_001E9080[i].y = f.r2.y;
        D_L01_001E9080[i].z = f.r2.z;
        *c++ = 0x80808080;
        D_L01_001E9140[i * 2] = f.q.y * half * uv_scale + half;
        D_L01_001E9140[i * 2 + 1] = f.q.z * half * uv_scale + half;
    }
    func_003A9440(8, 5);
    func_003A9440(0x14, 0xFF9000000260UL);
    func_003A9440(0x47, 0x513F1UL);
    func_0038C750();
    func_003A9440(6, func_00389598(mask_texture));
    func_003A9440(0x42, 0x800000006AUL);
    func_003D3A24(16, D_L01_001E9080, D_L01_001DFA20, D_L01_001E9140, 1);
    sn = func_0038D098(uv_angle);
    cs = func_0038D0B0(uv_angle);
    for (i = 0; i < 16; i++) {
        j = (i * ((((i & 1) << 1) - 1) << 2)) & 0x3C;
        D_L01_001DFA20[i] = colour;
        tB = D_L01_002C5308[j];
        tA = D_L01_002C5200[j];
        f.q.z = tA;
        f.q.y = tB;
        D_L01_001E9140[i * 2] = (tB * sn - tA * cs) * 0.5f * uv_scale + 0.5f;
        D_L01_001E9140[i * 2 + 1] = (tA * sn + tB * cs) * 0.5f * uv_scale + 0.5f;
    }
    func_003A9440(6, func_00389598(texture));
    if (mix != 0) {
        func_003A9440(0x42, 0x8000000054UL);
    } else {
        func_003A9440(0x42, 0x8000000058UL);
    }
    func_003D3A24(16, D_L01_001E9080, D_L01_001DFA20, D_L01_001E9140, 1);
    func_003A9440(0x47, 0x5360BUL);
}
/* localdecomp:end func_L01_0040AAC8 */

LINKER_REMNANT("asm/levels", func_L01_0040AF50);
