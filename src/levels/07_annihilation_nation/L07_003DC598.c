#include "common.h"

/* localdecomp:start func_L07_003DC598 */
extern void func_0038CC88(void *, void *, s32);
extern f32 func_003C4088(f32, f32, f32);
extern int func_L01_00448070(int, int, f32);

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
    u8 pad[8];
} S_3DC598;

/* Blends two rope parameter sets into dst by t, copying one of them outright when t is at an end
   or both are the same. */
void func_L07_003DC598(S_3DC598 *dst, S_3DC598 *from, S_3DC598 *to, f32 t) {
    if (from == to || t <= 0.0f) {
        func_0038CC88(dst, from, 0x20);
    } else if (t >= 1.0f) {
        func_0038CC88(dst, to, 0x20);
    } else {
        dst->f0 = func_003C4088(from->f0, to->f0, t);
        dst->f4 = func_003C4088(from->f4, to->f4, t);
        dst->f8 = func_003C4088(from->f8, to->f8, t);
        dst->fC = func_003C4088(from->fC, to->fC, t);
        dst->f10 = func_003C4088(from->f10, to->f10, t);
        dst->b14 = func_L01_00448070(from->b14, to->b14, t);
        dst->b15 = func_L01_00448070(from->b15, to->b15, t);
        dst->b16 = func_L01_00448070(from->b16, to->b16, t);
        dst->b17 = func_L01_00448070(from->b17, to->b17, t);
    }
}
/* localdecomp:end func_L07_003DC598 */

/* localdecomp:start func_L07_003DC6E8 */
typedef int Q_3DC6E8 __attribute__((mode(TI)));

typedef struct {
    u8 p0[0x10];
    Q_3DC6E8 pos;
} M_3DC6E8;

typedef struct {
    u8 p0[0x68];
    u8 *f68;
    u8 p6C[0xB8 - 0x6C];
    M_3DC6E8 *fB8;
} S_3DC6E8;

typedef struct {
    u8 p0[0xE0];
    Q_3DC6E8 aE0;
    u8 pF0[0x25C0 - 0xF0];
    M_3DC6E8 *a25C0;
} H_3DC6E8;

extern f32 func_L01_0040E548(void *, void *);
extern void func_L07_003DC790(S_3DC6E8 *, M_3DC6E8 *, Q_3DC6E8 *, f32);
extern M_3DC6E8 *D_L07_0021C460[];
extern H_3DC6E8 D_001A4BE0;

/* Tests every moby in the target list, except the rope's owner, and then the hero against the
   rope. */
void func_L07_003DC6E8(S_3DC6E8 *rope) {
    f32 reach_sq;
    s32 i;
    M_3DC6E8 *target;
    Q_3DC6E8 position;

    reach_sq = func_L01_0040E548(rope->f68, rope->f68 + 0x70);
    for (i = 0; (target = D_L07_0021C460[i]) != 0; i++) {
        if (target != rope->fB8) {
            position = target->pos;
            func_L07_003DC790(rope, target, &position, reach_sq);
        }
    }
    position = D_001A4BE0.aE0;
    func_L07_003DC790(rope, D_001A4BE0.a25C0, &position, reach_sq);
}
/* localdecomp:end func_L07_003DC6E8 */

/* localdecomp:start func_L07_003DC790 */
/* If a position within reach of the rope's base lies within 1 unit of the rope, queues damage on
   the target, pushing it the way that part of the rope is moving. */
void func_L07_003DC790(S_3DC6E8 *rope, M_3DC6E8 *target, Q_3DC6E8 *position, f32 reach_sq) {
    extern f32 func_L01_0040E570(void *, void *);
    extern f32 func_L01_0040E548(void *, void *);
    extern void func_L01_00446630(void *, void *, void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
    Q_3DC6E8 direction, projected, point;
    u8 *pvars=rope->f68;
    s32 point_address=(s32)&point;
    s32 projected_address;
    s32 direction_address;
    s32 best=0;
    s32 i, neighbor, offset;
    u8 *cur;
    f32 closest_sq, d, prev;
    point=*position;
    closest_sq=func_L01_0040E570((void *)point_address,(u8 *)rope+0x10);
    if (reach_sq < closest_sq) return;
    cur=pvars+16;
    i=1;
    projected_address=(s32)&projected;
    for (;i<7;i++,cur+=16) {
        d=func_L01_0040E570((void *)point_address,cur);
        if (d<closest_sq) { closest_sq=d; best=i; }
    }
    offset=best*16;
    prev=func_L01_0040E570((void *)point_address,pvars+(offset-16));
    neighbor=best+1;
    d=func_L01_0040E570((void *)point_address,pvars+(offset+16));
    if (prev<d) neighbor=best-1;
    func_L01_00446630((void *)projected_address,pvars+best*16,pvars+neighbor*16,(void *)point_address);
    d=func_L01_0040E548((void *)point_address,(void *)projected_address);
    if (1.0f < d) return;
    __asm__ __volatile__("lqc2 $vf1, 0x80(%0)\n\tlqc2 $vf2, 0(%0)" : : "r"(pvars+best*16) : "vf1", "vf2");
    direction_address=(s32)&direction;
    __asm__ __volatile__("vsub.xyz $vf2, $vf2, $vf1" : : : "vf1", "vf2");
    __asm__("sqc2 $vf2, %0" : "=m"(direction) : : "vf2");
    func_0038CE20((void *)direction_address,(void *)direction_address,1.0f);
    func_L01_00446A70(target,rope,0x10001,(void *)projected_address,(void *)direction_address,*(f32 *)(pvars+0x11C));
}
/* localdecomp:end func_L07_003DC790 */

/* localdecomp:start func_L07_003DC940 */
typedef int Q_003DC940 __attribute__((mode(TI)));
extern void func_L07_003DCFF8(void *, void *, void *);
extern f32 func_003824E0(f32, f32);
extern void func_L07_003DCB60(void *, s32, s32, s32, s32, s32, f32, f32);

/* Draws the rope: scrolls its texture, draws the glow along each of the seven segments and then
   a ribbon through the points, wider when moby byte 0x95 is 1. */
void func_L07_003DC940(u8 *moby)
{
    u8 *pvars;
    s32 i;
    Q_003DC940 *point;
    f32 width, width_ratio;
    Q_003DC940 a, b;

    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(pvars + 0x120) += 0.1f;
    if (*(f32 *)(pvars + 0x120) >= 4.0f) {
        *(f32 *)(pvars + 0x120) -= 4.0f;
    }
    point = (Q_003DC940 *)(pvars + 0x10);
    for (i = 0; i < 7; i++) {
        a = point[-1];
        b = point[0];
        point++;
        func_L07_003DCFF8(moby, &a, &b);
    }
    width = func_003824E0(0.03f, 0.05f);
    width_ratio = func_003824E0(3.0f, 5.0f);
    if (moby[0x95] == 1) {
        width = func_003824E0(0.05f, 0.07f);
        width_ratio = func_003824E0(3.0f, 5.0f);
    }
    func_L07_003DCB60(pvars, 7, 79, 0x7F7F7F, 0xFF2020, 0, width, width_ratio);
}
/* localdecomp:end func_L07_003DC940 */
