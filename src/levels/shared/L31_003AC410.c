#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L31_003ABC08.c, which this file was cut from */
extern s32 func_L01_004561B8(u8 *);
extern s32 func_003A52A0(s32, s32, u8 *);
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);
extern s32 func_0038CAD0(u8 *);
extern void func_L30_0034C8A8(u8 *, u8 *);
extern void func_L01_004450F0(u8 *m, s32 a, s32 b);

/* localdecomp:start func_L31_003AC410 */
/* Ps2EeAs only uses $gp for these if it knows their size before the use; D_L31_001DF340 gets
   no hint: retail reaches it through $gp only in a delay slot. */
__asm__(".extern D_L31_001DEB00, 4");
__asm__(".extern D_L31_001DEB04, 4");
__asm__(".extern D_L31_001DEB14, 4");
__asm__(".extern D_L31_001DEB18, 4");
__asm__(".extern D_L31_001DEB24, 4");
__asm__(".extern D_L31_001DEB28, 1");
extern s32 D_L31_001DEB00;
extern s32 D_L31_001DEB04;
extern f32 D_L31_001DEB14;
extern s32 D_L31_001DEB18;
extern s32 D_L31_001DEB24;
extern u8 D_L31_001DEB28;
extern s32 D_L31_001DF340;
extern u8 D_L31_001E1D10[] __attribute__((section(".sdata")));
extern u8 D_001A4C60[];
extern void func_L31_003AC578(u8 *, u8 *);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_003A52A0(s32, s32, u8 *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);
extern s32 func_0038CAD0(u8 *);
extern void func_L30_0034C8A8(u8 *, u8 *);

/* Update of an emitter moby: it sets up its particle emitter once, waits to be triggered, then
   hides and, after a set delay, keeps the emitter running. */
void func_L31_003AC410(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        *(f32 *)(moby + 0x14) = *(f32 *)(D_001A4C60 + 4);
        *(f32 *)(moby + 0x48) = 0.5f;
        if (D_L31_001DEB28 == 0) {
            D_L31_001DEB28 = 1;
            func_L03_0034B218(D_L31_001E1D10, D_L31_001DEB00, D_L31_001DEB04, D_L31_001DEB14, D_L31_001DEB18, (void *)func_L31_003AC578);
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L01_00456250(moby) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            if (D_L31_001DF340 >= 11) {
                func_003A52A0(0, 0, moby);
            }
            *(s32 *)(vars + 4) = D_L31_001DEB24;
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
        }
        if (func_0038CAD0(vars + 4) == 0 && D_L31_001DF340 > D_L31_001DEB24) {
            func_L30_0034C8A8(D_L31_001E1D10, moby);
        }
        break;
    }
}
/* localdecomp:end func_L31_003AC410 */

/* localdecomp:start func_L31_003AC578 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003AC578;
typedef struct {
    u8 pad0[3];
    u8 kind;
    s32 color;
    u8 alpha;
    u8 pad9;
    s16 age;
    f32 size;
    V4_003AC578 pos;
} P_003AC578;
typedef struct {
    u8 *anchor;
    s32 count;
    s16 life;
    u16 flags;
    u16 padC;
    u16 fade;
    f32 vx;
    f32 vz;
    f32 alpha;
} E_003AC578;
extern f32 D_L31_001DEAF0;
extern s32 D_L31_001DEAF4;
extern s32 D_L31_001DEAF8;
extern f32 D_L31_001DEAFC;
extern f32 D_L31_001DEB08;
extern f32 D_L31_001DEB0C;
extern f32 D_L31_001DEB10;
extern f32 D_L31_001DEB1C;
extern f32 D_L31_001DEB20;
__asm__(".extern D_L31_001DEAF0, 4");
__asm__(".extern D_L31_001DEAF4, 4");
__asm__(".extern D_L31_001DEAF8, 4");
__asm__(".extern D_L31_001DEAFC, 4");
__asm__(".extern D_L31_001DEB08, 4");
__asm__(".extern D_L31_001DEB0C, 4");
__asm__(".extern D_L31_001DEB10, 4");
__asm__(".extern D_L31_001DEB1C, 4");
__asm__(".extern D_L31_001DEB20, 4");

/* Per-particle update callback of the vid-comic 1 emitter (particle, emitter state): on a particle's first frame
 * places it at the anchor with a random outward velocity and colour; every frame fades its alpha with age/life,
 * moves it and sets its size. */
void func_L31_003AC578(u8 *particle, u8 *emitter) {
    extern void func_L30_0034C958(void *, f32);
    extern s32 func_L30_0034DBA0(s32, s32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_0038CEA8(void *);
    extern f32 func_003C4088(f32, f32, f32);
    extern f32 func_L03_0034B148(s32, s32, f32);
    P_003AC578 *p = (P_003AC578 *)particle;
    E_003AC578 *e = (E_003AC578 *)emitter;
    u8 *anchor;
    s32 alpha;
    s32 count;
    V4_003AC578 outward;
    f32 end_size, start_size;

    if (e == 0) return;
    anchor = e->anchor;
    count = e->count;
    if (anchor == 0) return;
    if (count == 0) return;
    if (e->flags & 1) {
        *(u128_t *)&p->pos = *(u128_t *)(anchor + 0x10);
        func_L30_0034C958(&p->pos, D_L31_001DEAFC);
        p->color = func_L30_0034DBA0(D_L31_001DEAF4, D_L31_001DEAF8);
        e->alpha = (f32)(p->color >> 24);
        __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(outward) : "m"(p->pos), "m"(*(V4_003AC578 *)(anchor + 0x10)) : "vf1", "vf2");
        func_0038CF68(&outward, &outward, func_003824E0(D_L31_001DEB20, D_L31_001DEB1C));
        e->vx = outward.x;
        e->vz = outward.z;
        if (func_0038CEA8(&outward) < D_L31_001DEAF0 * (D_L31_001DEB20 + D_L31_001DEB1C)) {
            p->kind = 0x44;
        } else {
            p->kind = 0x48;
        }
        p->size = func_003C4088(D_L31_001DEB10, D_L31_001DEB0C,
                                (func_0038CEA8(&outward) - D_L31_001DEB20) / (D_L31_001DEB1C - D_L31_001DEB20));
    }
    alpha = (s32)(e->alpha * (f32)p->age / (f32)e->life);
    p->color = (p->color & 0xFFFFFF) | (alpha << 24);
    p->pos.x = p->pos.x + e->vx;
    p->pos.z = p->pos.z + e->vz;
    start_size = (f32)(e->fade & 0xFF);
    end_size = start_size + D_L31_001DEB08 * (f32)e->life * (f32)(e->fade >> 8) * 0.00390625f;
    p->alpha = (s32)func_003C4088(start_size, end_size, func_L03_0034B148(p->age, e->life, 0.0f)) % 256;
}
/* localdecomp:end func_L31_003AC578 */
