#include "common.h"

typedef struct {
    char pad0[0x10];
    char pos[0x2];
    s16 active;
    char pad14[0x18 - 0x14];
    f32 unk18;
    f32 unk1C;
    char pad20[0x40 - 0x20];
} Entry;
typedef struct {
    char pad0[0x1A];
    s16 unk1A;
} Vars;
typedef struct {
    char pad0[0x68];
    Vars *vars;
} Moby;
typedef struct {
    s32 unk0;
    s32 offset;
} Info;
typedef struct {
    u8 pad0[24];
    s32 x18;
    u8 pad1[20];
} S_27F600;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    u8 f10[16];
} Src_0034C508;
typedef struct {
    u8 pad0[24];
    Src_0034C508 *src;
    u8 pad1C[20];
} Ent_0034C508;
typedef struct {
    u8 pad0[124];
    s32 owner;
    u8 pad128[8];
    s32 reach_left;
    u8 pad140[20];
} Sub_0034CC80;
typedef struct {
    u8 pad0[48];
    Sub_0034CC80 sub;
} Entry_0034CC80;
typedef int s128 __attribute__((mode(TI)));



/* declared by earlier blocks of L01_00348620.c, which this file was cut from */
extern s32 func_0038CB00(void *);
extern void func_0038CE20(f32 *, f32 *, f32);

/* localdecomp:start func_L01_0034D2F0 */
#include "vu0.h"
extern Entry_0034CC80 D_L01_0027FB20[];
/* Per-frame update of the arcs that belong to owner: places each end on its moby, advances the
   wobble (100 times faster while the arc is still reaching), extends the tip toward the target
   and, on arrival, queues the damage hit and throws sparks. An arc is freed once its linger time
   ends. */
void func_L01_0034D2F0(u8 *shock_moby) {
    extern u8 *func_00382348(void *);
    extern void func_003C5180(void *, f32 *, s32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern s32 func_0038CAD0(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00446760(void *, void *, s32, f32, void *);
    extern void func_L01_00446978(void *, void *);
    extern void func_L01_0034E080(void *, s32, s32);
    vu0_v4 delta;
    vu0_q damage[3];
    vu0_v4 first, second, temporary;
    s32 i;
    for (i = 0; i < 48; i++) {
        u8 *arc = (u8 *)&D_L01_0027FB20[i];
        u8 *damage_record;
        if (*(u8 **)(arc + 0xAC) != shock_moby) continue;
        *(vu0_q *)(arc + 0x20) = *(vu0_q *)(arc + 0x40);
        if (*(u8 **)(arc + 0xB4)) {
            damage_record = func_00382348(*(u8 **)(arc + 0xB4));
            if (damage_record) {
                func_003C5180(*(u8 **)(arc + 0xB4) + 0x10, (f32 *)&delta, 1);
                func_0038CE20((f32 *)&delta, (f32 *)&delta, *(f32 *)(damage_record + 0x10));
                vec_copy(&temporary, &delta);
                __asm__(
                    "lqc2 $vf2, %3\n\t"
                    "lqc2 $vf1, %4\n\t"
                    "sqc2 $vf2, %1\n\t"
                    "lqc2 $vf2, %5\n\t"
                    "vadd.xyz $vf1, $vf2, $vf1\n\t"
                    "sqc2 $vf1, %0\n\t"
                    "lqc2 $vf1, %0\n\t"
                    "lqc2 $vf2, %1\n\t"
                    "vadd.xyz $vf1, $vf1, $vf2\n\t"
                    "sqc2 $vf1, %2"
                    : "=m"(delta), "=m"(first), "=m"(*(vu0_v4 *)(arc + 0x20))
                    : "m"(*(vu0_v4 *)(arc + 0x20)), "m"(*(vu0_v4 *)(*(u8 **)(arc + 0xB4) + 0x10)), "m"(temporary)
                    : "vf1", "vf2");
            } else {
                *(vu0_q *)(arc + 0x20) = *(vu0_q *)(*(u8 **)(arc + 0xB4) + 0x10);
            }
        }
        if (*(s32 *)(arc + 0xB8)) {
            *(f32 *)(arc + 0x60) = func_0038DAB8(*(f32 *)(arc + 0x60), *(f32 *)(arc + 0x6C) * 100.0f);
            *(f32 *)(arc + 0x64) = func_0038DAB8(*(f32 *)(arc + 0x64), *(f32 *)(arc + 0x70) * 100.0f);
            *(f32 *)(arc + 0x68) = func_0038DAB8(*(f32 *)(arc + 0x68), *(f32 *)(arc + 0x74) * 100.0f);
            *(f32 *)(arc + 0x84) = func_0038DAB8(*(f32 *)(arc + 0x84), *(f32 *)(arc + 0x90) * 100.0f);
            *(f32 *)(arc + 0x88) = func_0038DAB8(*(f32 *)(arc + 0x88), *(f32 *)(arc + 0x94) * 100.0f);
            *(f32 *)(arc + 0x8C) = func_0038DAB8(*(f32 *)(arc + 0x8C), *(f32 *)(arc + 0x98) * 100.0f);
        } else {
            *(f32 *)(arc + 0x60) = func_0038DAB8(*(f32 *)(arc + 0x60), *(f32 *)(arc + 0x6C));
            *(f32 *)(arc + 0x64) = func_0038DAB8(*(f32 *)(arc + 0x64), *(f32 *)(arc + 0x70));
            *(f32 *)(arc + 0x68) = func_0038DAB8(*(f32 *)(arc + 0x68), *(f32 *)(arc + 0x74));
            *(f32 *)(arc + 0x84) = func_0038DAB8(*(f32 *)(arc + 0x84), *(f32 *)(arc + 0x90));
            *(f32 *)(arc + 0x88) = func_0038DAB8(*(f32 *)(arc + 0x88), *(f32 *)(arc + 0x94));
            *(f32 *)(arc + 0x8C) = func_0038DAB8(*(f32 *)(arc + 0x8C), *(f32 *)(arc + 0x98));
        }
        *(f32 *)(arc + 0) = func_0038D098(*(f32 *)(arc + 0x60)) * *(f32 *)(arc + 0x78);
        *(f32 *)(arc + 4) = func_0038D0B0(*(f32 *)(arc + 0x64)) * *(f32 *)(arc + 0x7C);
        *(f32 *)(arc + 8) = -func_0038D0B0(*(f32 *)(arc + 0x68)) * *(f32 *)(arc + 0x80);
        *(f32 *)(arc + 0x10) = func_0038D098(*(f32 *)(arc + 0x84)) * *(f32 *)(arc + 0x9C);
        *(f32 *)(arc + 0x14) = func_0038D0B0(*(f32 *)(arc + 0x88)) * *(f32 *)(arc + 0xA0);
        *(f32 *)(arc + 0x18) = -func_0038D0B0(*(f32 *)(arc + 0x8C)) * *(f32 *)(arc + 0xA4);
        *(vu0_q *)(arc + 0x30) = *(vu0_q *)(arc + 0x50);
        if (*(u8 **)(arc + 0xB0)) {
            damage_record = func_00382348(*(u8 **)(arc + 0xB0));
            if (damage_record) {
                func_003C5180(*(u8 **)(arc + 0xB0) + 0x10, (f32 *)&delta, 1);
                func_0038CE20((f32 *)&delta, (f32 *)&delta, *(f32 *)(damage_record + 0x10));
                vec_copy(&temporary, &delta);
                __asm__(
                    "lqc2 $vf2, %3\n\t"
                    "lqc2 $vf1, %4\n\t"
                    "sqc2 $vf2, %1\n\t"
                    "lqc2 $vf2, %5\n\t"
                    "vadd.xyz $vf1, $vf2, $vf1\n\t"
                    "sqc2 $vf1, %0\n\t"
                    "lqc2 $vf1, %0\n\t"
                    "lqc2 $vf2, %1\n\t"
                    "vadd.xyz $vf1, $vf1, $vf2\n\t"
                    "sqc2 $vf1, %2"
                    : "=m"(delta), "=m"(second), "=m"(*(vu0_v4 *)(arc + 0x30))
                    : "m"(*(vu0_v4 *)(arc + 0x30)), "m"(*(vu0_v4 *)(*(u8 **)(arc + 0xB0) + 0x10)), "m"(temporary)
                    : "vf1", "vf2");
            } else {
                *(vu0_q *)(arc + 0x30) = *(vu0_q *)(*(u8 **)(arc + 0xB0) + 0x10);
            }
        }
        func_0038CDF8(arc + 0x30, arc + 0x20, arc + 0x30, 1.0f - (f32)*(s32 *)(arc + 0xB8) / (f32)*(s32 *)(arc + 0xBC));
        if (func_0038CAD0(arc + 0xB8)) {
            if (*(s32 *)(*(u8 **)(arc + 0xB0) + 0x98) && !*(s32 *)(arc + 0xC0) && *(s32 *)(arc + 0xC4)) {
                vec_sub_ab(&delta, arc + 0x30, arc + 0x20);
                func_0038CF68(&delta, &delta, 0.0400000028f);
                {
                    f32 arc_damage = *(f32 *)(arc + 0xC8);
                    *(s32 *)(shock_moby + 0xB8) = *(s32 *)(*(u8 **)(arc + 0xCC) + 0x20);
                    func_L01_00446760(damage, shock_moby, 0x410000, arc_damage, &delta);
                }
                ((u8 *)damage)[0x18] = 5;
                ((u8 *)damage)[0x19] = 3;
                *(u16 *)((u8 *)damage + 0x1A) = *(u16 *)(shock_moby + 0xAA);
                func_L01_00446978(*(u8 **)(arc + 0xB0), damage);
                *(s32 *)(arc + 0xC0) = 1;
                func_L01_0034E080(arc + 0x30, 10, 1);
            }
            if (func_0038CAD0(arc + 0xA8)) *(s32 *)(arc + 0xAC) = 0;
        }
    }
}
/* localdecomp:end func_L01_0034D2F0 */

/* localdecomp:start func_L01_0034D700 */


extern Entry_0034CC80 D_L01_0027FB20[];
extern void func_L01_0034D9E0(s32, Entry_0034CC80 *);
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);

/* Draws every arc that belongs to the moby arg0, and adds two glows at the tip of those that
   have reached their target. */
void func_L01_0034D700(s32 shock_moby) {
    s32 i;
    Entry_0034CC80 *arc;
    Sub_0034CC80 *arc_tip;

    for (i = 47; i >= 0; i--) {
        arc = &D_L01_0027FB20[47 - i];
        arc_tip = &arc->sub;
        if (arc_tip->owner == shock_moby) {
            func_L01_0034D9E0(shock_moby, arc);
            if (arc_tip->reach_left == 0) {
                func_003D9508(arc_tip, 49, (func_00382498(80, 96) << 24) | 0x103080, 1, 0.5f, 0.1f, func_00382538());
                func_003D9508(arc_tip, 49, (func_00382498(80, 96) << 24) | 0xFFFFFF, 1, 0.5f, 0.1f, func_00382538());
            }
        }
    }
}
/* localdecomp:end func_L01_0034D700 */

/* localdecomp:start func_L01_0034D840 */
/* Fills an effect quad packet with defaults: a unit quad in the y-z plane, texture coordinates
   over the whole texture and the fixed GS words. */
void func_L01_0034D840(u8 *quad)
{
    *(unsigned long *)(quad + 128) = 0xFF9000000260;
    *(unsigned long *)(quad + 112) = 0;
    *(f32 *)(quad + 80) = 0.0f;
    *(f32 *)(quad + 84) = 0.0f;
    *(f32 *)(quad + 88) = 1.0f;
    *(f32 *)(quad + 92) = 0.0f;
    *(f32 *)(quad + 96) = 0.0f;
    *(f32 *)(quad + 100) = 1.0f;
    *(f32 *)(quad + 104) = 1.0f;
    *(f32 *)(quad + 108) = 1.0f;
    *(f32 *)(quad + 8) = -1.0f;
    *(f32 *)(quad + 24) = 1.0f;
    *(f32 *)(quad + 40) = -1.0f;
    *(f32 *)(quad + 56) = 1.0f;
    *(f32 *)(quad + 4) = -1.0f;
    *(f32 *)(quad + 36) = 1.0f;
    *(f32 *)(quad + 52) = 1.0f;
    *(f32 *)(quad + 0) = 0.0f;
    *(f32 *)(quad + 16) = 0.0f;
    *(f32 *)(quad + 32) = 0.0f;
    *(f32 *)(quad + 48) = 0.0f;
    *(f32 *)(quad + 12) = 1.0f;
    *(f32 *)(quad + 28) = 1.0f;
    *(f32 *)(quad + 20) = -1.0f;
    *(f32 *)(quad + 44) = 1.0f;
    *(f32 *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_0034D840 */

/* localdecomp:start func_L01_0034D8C8 */
typedef int Quad_0034D8C8 __attribute__((mode(TI)));
/* Cubic interpolation from start (t = 0) to end (t = 1), shaped by the neighboring points before
   and after; writes x, y, z to dst and clears w. */
void func_L01_0034D8C8(f32 *dst, f32 *start, f32 *end, f32 *before, f32 *after, f32 t)
{
    f32 t2, t3, p, q, r, s;
    if (t == 0.0f) {
        *(Quad_0034D8C8 *)dst = *(Quad_0034D8C8 *)start;
        return;
    }
    if (t == 1.0f) {
        *(Quad_0034D8C8 *)dst = *(Quad_0034D8C8 *)end;
        return;
    }
    t2 = t * t;
    t3 = t2 * t;
    p = (after[0] - end[0]) - (before[0] - start[0]);
    q = (before[0] - start[0]) - p;
    r = end[0] - before[0];
    s = start[0];
    dst[0] = p * t3 + q * t2 + r * t + s;
    p = (after[1] - end[1]) - (before[1] - start[1]);
    q = (before[1] - start[1]) - p;
    r = end[1] - before[1];
    s = start[1];
    dst[1] = p * t3 + q * t2 + r * t + s;
    p = (after[2] - end[2]) - (before[2] - start[2]);
    q = (before[2] - start[2]) - p;
    r = end[2] - before[2];
    s = start[2];
    dst[2] = p * t3 + q * t2 + r * t + s;
    dst[3] = 0.0f;
}
/* localdecomp:end func_L01_0034D8C8 */

/* localdecomp:start func_L01_0034D9E0 */
typedef struct {
    f32 start_bend[4], end_bend[4], start[4], tip[4];
    f32 angle[3], velocity[3], scale[3];
    f32 angle2[3], velocity2[3], scale2[3];
    s32 timer, linger_frames;
    u8 *owner;
    s32 remaining, duration, finished;
} Effect_0034D9E0;
#include "vu0.h"
/* Builds 25 points along an arc, a cubic from its start to its tip bent by its two wobble
   offsets with a little random jitter, and draws them as a ribbon at a random strength, weaker
   once fewer than 8 linger frames remain. */
void func_L01_0034D9E0(s32 owner_, Entry_0034CC80 *in_) {
    u8 *owner = (u8 *)owner_;
    void *in = in_;
    extern void func_L01_0034D8C8_0034D9E0(void *, void *, void *, void *, void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_0034DBE8_0034D9E0(void *, s32, void *, s32);
    Effect_0034D9E0 *arc = (Effect_0034D9E0 *)in;
    vu0_q points[25];
    vu0_v4 a, b, random;
    vu0_q *out = points;
    s32 i;
    for (i = 0; i < 24; i++, out++) {
        /* both ends go into VU0 registers first; the "j" class has only vf1 and vf2, so the second
           is spilled to the stack around the first sum (retail's sqc2/lqc2 at sp+0x1C0) */
        vu0_q qo, qe, qa, qb;
        __asm__("lqc2 %0, %1" : "=j"(qo) : "m"(*(vu0_v4 *)arc->start));
        __asm__("lqc2 %0, %1" : "=j"(qe) : "m"(*(vu0_v4 *)arc->tip));
        *(vu0_q *)&a = *(vu0_q *)arc->start_bend;
        *(vu0_q *)&b = *(vu0_q *)arc->end_bend;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&a));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qo));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&a) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&b));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qe));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&b) : "j"(qb));
        func_L01_0034D8C8_0034D9E0(out, arc->start, arc->tip, &a, &b, (f32)i / 23.0f);
        random.w = 0.0f;
        random.x = func_003824E0(-1.0f, 1.0f);
        random.y = func_003824E0(-1.0f, 1.0f);
        random.z = func_003824E0(-1.0f, 1.0f);
        func_0038CF68(&random, &random, 0.075f);
        vec_add_ab(out, out, &random);
    }
    if (*(s32 *)((u8 *)arc + 0xA8) >= 8) func_L01_0034DBE8_0034D9E0(owner, func_00382498(64, 128), points, 25);
    else func_L01_0034DBE8_0034D9E0(owner, func_00382498(0, 64), points, 25);
}
/* localdecomp:end func_L01_0034D9E0 */

/* localdecomp:start func_L01_0034DBA8 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_0034DBA8;
/* Sets the last of n points by continuing the step between the two before it. */
void func_L01_0034DBA8(Vec_0034DBA8 *points, s32 count)
{
    Vec_0034DBA8 delta;
    vec_sub_ab(&delta, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &delta);
}
/* localdecomp:end func_L01_0034DBA8 */

/* localdecomp:start func_L01_0034DBE8 */
extern u8 D_L01_001E29C0[];
extern struct Hero D_001A4BE0;
#include "vu0.h"
/* Draws a line of points as a camera-facing ribbon in two layers, a thin core and a wider glow
   with a scrolling texture. The glow is blue, or red while held item 47 is out; color sets the
   blend strength, a third of it for the glow. */
void func_L01_0034DBE8(s32 unused, s32 strength, f32 (*points)[4], s32 point_count) {
    extern long func_00389598(s32);
    extern void func_L01_0034DBA8(Vec_0034DBA8 *, s32);
    extern void func_L01_0034D840(u8 *);
    extern void func_003D2DA0(void *, s32, s32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038D028(void *, void *, void *);
    f32 core[36] __attribute__((aligned(16)));
    f32 glow[36] __attribute__((aligned(16)));
    f32 along[4] __attribute__((aligned(16)));
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 inner[4] __attribute__((aligned(16)));
    f32 outer[4] __attribute__((aligned(16)));
    s32 glow_color = 0x80FF0000;
    s32 i;
    unsigned long texture;
    f32 u, v;
    f32 k;
    if (*(s32 *)((u8 *)&D_001A4BE0 + 0x1228) == 47) glow_color = 0x800000FF; /* hero.held_item */
    texture = func_00389598(43);
    *(unsigned long *)(core + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(core + 34) = ((unsigned long)(u32)strength << 32) | 104;
    *(s32 *)(core + 17) = 0x7FFFFFFF;
    *(s32 *)(core + 16) = 0x7FFFFFFF;
    *(unsigned long *)(core + 30) = texture;
    *(unsigned long *)(core + 28) = 0;
    texture = func_00389598(43);
    *(unsigned long *)(glow + 28) = 0;
    *(unsigned long *)(glow + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(glow + 34) = ((unsigned long)(u32)(strength / 3) << 32) | 104;
    *(unsigned long *)(glow + 30) = texture;
    *(vu0_q *)inner = 0;
    *(vu0_q *)outer = 0;
    inner[2] = 0.05f;
    outer[2] = 0.2f;
    *(s32 *)(core + 17) = glow_color;
    *(s32 *)(glow + 16) = glow_color;
    inner[3] = 1.0f; outer[3] = 1.0f;
    func_L01_0034DBA8((Vec_0034DBA8 *)points, point_count);
    func_L01_0034D840((u8 *)core);
    func_L01_0034D840((u8 *)glow);
    core[20]=0.0f; core[21]=0.0f; core[22]=0.0f; core[23]=1.0f;
    core[24]=1.0f; core[25]=0.0f; core[26]=1.0f; core[27]=1.0f;
    glow[20]=0.0f; glow[21]=0.0f; glow[22]=0.0f; glow[23]=1.0f;
    glow[24]=0.33f; glow[25]=0.0f; glow[26]=0.33f; glow[27]=1.0f;
    vec_sub_ba(along, points[1], points[0]);
    func_0038CF68(along, along, 1.0f);
    vec_sub_ab(to_camera, (f32 *)D_L01_001E29C0, points[0]);
    func_0038CE90(side, to_camera, along);
    func_0038CF68(side, side, 1.0f);
    func_0038CE90(to_camera, along, side);
    *(vu0_q *)pos = *(vu0_q *)points[0];
    *(vu0_q *)core = *(vu0_q *)inner;
    func_0038CE20(core + 4, core, -1.0f);
    func_0038D028(core, core, along);
    func_0038D028(core + 4, core + 4, along);
    *(vu0_q *)glow = *(vu0_q *)outer;
    func_0038CE20(glow + 4, glow, -1.0f);
    func_0038D028(glow, glow, along);
    func_0038D028(glow + 4, glow + 4, along);
    for (i = 1; i < point_count - 1; i++) {
        *(vu0_q *)(core + 8) = *(vu0_q *)inner;
        func_0038CE20(core + 12, core + 8, -1.0f);
        *(vu0_q *)(glow + 8) = *(vu0_q *)outer;
        func_0038CE20(glow + 12, glow + 8, -1.0f);
        vec_sub_ab(along, points[i + 1], points[i]);
        func_0038CF68(along, along, 1.0f);
        vec_sub_ab(to_camera, (f32 *)D_L01_001E29C0, points[i]);
        func_0038CE90(side, to_camera, along);
        func_0038CF68(side, side, 1.0f);
        func_0038CE90(to_camera, along, side);
        *(vu0_q *)pos = *(vu0_q *)points[i];
        func_0038D028(core + 8, core + 8, along);
        func_0038D028(core + 12, core + 12, along);
        func_0038D028(glow + 8, glow + 8, along);
        k = 0.33f;
        func_0038D028(glow + 12, glow + 12, along);
        *(s32 *)(core + 19) = 0x7F7F7F7F;
        *(s32 *)(core + 18) = 0x7F7F7F7F;
        *(s32 *)(glow + 19) = glow_color;
        *(s32 *)(glow + 18) = glow_color;
        func_003D2DA0(core, 0, 0);
        func_003D2DA0(glow, 0, 0);
        u = i * k;
        v = u + k;
        if (u >= 1.0f) { u -= 1.0f; v -= 1.0f; }
        glow[20] = u; glow[24] = v; glow[22] = u; glow[26] = v;
        *(vu0_q *)core = *(vu0_q *)(core + 8);
        *(vu0_q *)(core + 4) = *(vu0_q *)(core + 12);
        *(vu0_q *)glow = *(vu0_q *)(glow + 8);
        *(vu0_q *)(glow + 4) = *(vu0_q *)(glow + 12);
    }
}
/* localdecomp:end func_L01_0034DBE8 */

/* localdecomp:start func_L01_0034E080 */
extern u8 D_L01_001E29C0[];
extern struct Hero D_001A4BE0;
extern vu0_v4 D_001A4C90;
extern s32 D_L01_001D673C;
extern f32 D_L01_001DD3F0;
__asm__(".extern D_L01_001DD3F0, 4");
extern f32 D_L01_001DD3F4;
__asm__(".extern D_L01_001DD3F4, 4");
extern f32 D_L01_001DD3DC;
__asm__(".extern D_L01_001DD3DC, 4");
extern f32 D_L01_001DD3E0;
__asm__(".extern D_L01_001DD3E0, 4");
extern f32 D_L01_001DD3E4;
__asm__(".extern D_L01_001DD3E4, 4");
extern f32 D_L01_001DD3E8;
__asm__(".extern D_L01_001DD3E8, 4");
extern f32 D_L01_001DD3EC;
__asm__(".extern D_L01_001DD3EC, 4");

/* Throws count sparks from pos, fanned around the direction to the camera in the ground plane
   (the hero's plane when gravity is custom), each a colored sparkle with a smaller white one.
   Blue, or red while held item 47 is out; kind 0 makes them larger than other values. */
void func_L01_0034E080(vu0_v4 *center, s32 spark_count, s32 style) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern s32 func_00382468(s32);
    extern u32 func_0013D3E0(void);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038D890(void *, void *, void *, f32);
    extern u8 *func_L01_0046B458(void *, s32, u32, f32, f32, f32, s32, s32, void *, s32);
    vu0_v4 velocity;
    vu0_v4 position;
    vu0_v4 to_camera;
    vu0_v4 up;
    vu0_v4 toward;
    s32 i;
    s32 spin;
    u32 color;
    f32 size;
    f32 speed;
    f32 angle;
    u8 *p;

    vec_sub_ab(&to_camera, D_L01_001E29C0, center);
    if (D_L01_001D673C == 0) {
        to_camera.z = 0.0f;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        up.w = 1.0f;
    } else {
        vec_sub_ab(&toward, center, &D_001A4C90);
        func_0038CF68(&up, &toward, 1.0f);
        func_0038CE20((f32 *)&toward, (f32 *)&up, func_0038CE68(&up, &to_camera));
        vec_sub_ab(&to_camera, &to_camera, &toward);
    }
    for (i = 0; i < spark_count; i++) {
        color = 0x7F800000;
        size = func_003824E0(D_L01_001DD3F0, D_L01_001DD3F4);
        spin = func_00382468(2);
        if (spin == 0) {
            spin--;
        }
        angle = func_003824E0(-1.0471976f, 1.0471976f);
        func_0038D890(&velocity, &to_camera, &up, angle);
        speed = func_003824E0(D_L01_001DD3DC, D_L01_001DD3E0) * 0.020000001f;
        func_0038CF68(&velocity, &velocity, speed);
        velocity.z = func_003824E0(D_L01_001DD3E4, D_L01_001DD3E8) * 0.020000001f;
        *(vu0_q *)&position = *(vu0_q *)center;
        position.x += func_L01_00443A18(0.0f, 0.15f);
        position.y += func_L01_00443A18(0.0f, 0.15f);
        position.z += func_L01_00443A18(0.0f, 0.15f);
        if (*(s32 *)((u8 *)&D_001A4BE0 + 0x1228) == 47) {
            color = 0x7F000080;
        }
        if (style == 0) {
            if ((func_0013D3E0() & 1) == 0) {
                f32 scale = 3.5f;

                func_0038CE20((f32 *)&velocity, (f32 *)&velocity, 1.5f);
                p = func_L01_0046B458(&position, 50, color, size * 0.1f * scale, size, D_L01_001DD3EC * 1.44f, 0, spin, &velocity, 0);
                if (p != 0) {
                    p[9] = 0x74;
                }
                p = func_L01_0046B458(&position, 50, 0x7F7F7F7F, size * 0.07f * scale, size * 0.7f, D_L01_001DD3EC * 1.44f, 1, -spin, &velocity, 0);
                if (p != 0) {
                    p[9] = 0x74;
                }
            } else {
                f32 scale;

                vec_sub_ba(&toward, D_L01_001E29C0, &position);
                scale = 20.5f;
                func_0038CF68(&toward, &toward, speed);
                vec_add_ab(&velocity, &velocity, &toward);
                p = func_L01_0046B458(&position, 33, color, size * 0.1f * scale, size, D_L01_001DD3EC * 1.44f, 0, spin, &velocity, 0);
                if (p != 0) {
                    p[9] = 0x74;
                }
                p = func_L01_0046B458(&position, 33, 0x7F7F7F7F, size * 0.07f * scale, size * 0.7f, D_L01_001DD3EC * 1.44f, 1, -spin, &velocity, 0);
                if (p != 0) {
                    p[9] = 0x74;
                }
            }
        } else {
            if ((func_0013D3E0() & 1) == 0) {
                f32 scale = 3.0f;

                func_0038CE20((f32 *)&velocity, (f32 *)&velocity, 1.5f);
                p = func_L01_0046B458(&position, 50, color, size * 0.1f * scale, size, D_L01_001DD3EC * 1.44f, 0, spin, &velocity, 0);
                if (p != 0) {
                    p[9] = 0x74;
                }
                p = func_L01_0046B458(&position, 50, 0x7F7F7F7F, size * 0.07f * scale, size * 0.7f, D_L01_001DD3EC * 1.44f, 1, -spin, &velocity, 0);
                if (p != 0) {
                    p[9] = 0x74;
                }
            } else {
                f32 scale;

                vec_sub_ba(&toward, D_L01_001E29C0, &position);
                scale = 2.5f;
                func_0038CF68(&toward, &toward, speed);
                vec_add_ab(&velocity, &velocity, &toward);
                p = func_L01_0046B458(&position, 33, color, size * 0.1f * scale, size, D_L01_001DD3EC * 1.44f, 0, spin, &velocity, 0);
                if (p != 0) {
                    p[9] = 0x74;
                }
                p = func_L01_0046B458(&position, 33, 0x7F7F7F7F, size * 0.07f * scale, size * 0.7f, D_L01_001DD3EC * 1.44f, 1, -spin, &velocity, 0);
                if (p != 0) {
                    p[9] = 0x74;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0034E080 */

/* localdecomp:start func_L01_0034E558 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_0034E558;
extern struct Hero D_001A4BE0;
extern f32 D_001A4C70[];
extern s32 D_L01_001DD44C;
extern s32 D_L01_001DD3F8;
extern s32 D_L01_001DD3FC;
extern u8 D_L01_00283BA0[][160];
extern u8 D_L01_00283E20[][320];
extern V_0034E558 D_L01_001EAA20;
__asm__(".extern D_L01_001DD44C, 4");
__asm__(".extern D_L01_001DD3F8, 4");
__asm__(".extern D_L01_001DD3FC, 4");
/* Spawns a lightning bolt moby that strikes target, ending at end_point (the target's position
   if that is zero) and starting at a point on parent or just above the hero; the end is pulled
   in to the first surface in the way. Returns the moby, or 0 if none is free. */
u8 *func_L01_0034E558(u8 *target,s32 unused,s128 *end_point,u8 *parent,s32 joint)
{
    extern u8 *func_003C24B0(s32,s32);
    extern void func_0038D308(void *,void *);
    extern void func_003C2F58(void *,s32,void *);
    extern void func_0038CE20(f32 *,f32 *,f32);
    extern s32 func_003D3CB0(void *,void *,s32,void *,s32);
    extern void func_0038CF68(void *,void *,f32);
    extern void func_L01_0034E9E0(char *);
    V_0034E558 saved;
    V_0034E558 *savedp=&saved;
    s32 slot;
    V_0034E558 v;
    u8 *moby,*pvars;
    *(s128 *)savedp=*end_point;
    moby=func_003C24B0(4501,128);
    if(moby) {
        moby[0x20]=1;
        moby[0x30]=255;
        pvars=(u8 *)((Moby *)moby)->vars;
        *(s16 *)(pvars+0x1E)=(D_L01_001DD44C*5+2)/6;
        *(s32 *)(pvars+0x18)=-1;
        func_0038D308(moby+0xC0,D_001A4C70);
        slot=D_L01_001DD3F8;
        { u8 *a=D_L01_00283BA0[slot];
          u8 *b=D_L01_00283E20[slot];
          *(u8 **)(pvars+0)=a;
          *(u8 **)(pvars+4)=b; }
        if((u32)slot>=4)D_L01_001DD3F8=0;
        D_L01_001DD3F8=(D_L01_001DD3F8+1)%4;
        *(u8 **)(pvars+0x20)=target;
        if(parent) {
            if(*(s16 *)(parent+0xAA)==6251) *(s32 *)(pvars+0x24)=0x800530;
            else *(s32 *)(pvars+0x24)=D_L01_001DD3FC;
        } else *(s32 *)(pvars+0x24)=D_L01_001DD3FC;
        *(s128 *)(pvars+0x30)=*(s128 *)savedp;
        if(parent && (*(s16 *)(parent+0xAA)==6222 || *(s16 *)(parent+0xAA)==6253)) {
            *(u8 **)(pvars+0x40)=parent;
            *(s32 *)(pvars+0x44)=joint;
            func_003C2F58(parent,joint,moby+16);
        } else if(parent && *(s16 *)(parent+0xAA)==6251) {
            *(u8 **)(pvars+0x40)=parent;
            *(s128 *)(moby+16)=*(s128 *)(parent+16);
        } else {
            func_0038CE20((f32 *)&v,(f32 *)((u8 *)D_001A4BE0.hero_moby+0xE0),0.75f);
            vec_add_ab((V_0034E558 *)(moby+16), &(D_001A4BE0.pos), &v);
        }
        if(*(f32 *)(pvars+0x30)==0 && *(f32 *)(pvars+0x34)==0 && *(f32 *)(pvars+0x38)==0)
            *(s128 *)(pvars+0x30)=*(s128 *)(*(u8 **)(pvars+0x20)+16);
        if(func_003D3CB0(moby+16,pvars+0x30,16,D_001A4BE0.hero_moby,0)) {
            vec_sub_ab(&v, (V_0034E558 *)(moby+16), &D_L01_001EAA20);
            func_0038CF68(&v,&v,0.2f);
            vec_add_ab((V_0034E558 *)(pvars+0x30), &D_L01_001EAA20, &v);
        }
        func_L01_0034E9E0((char *)moby);
    }
    return moby;
}
/* localdecomp:end func_L01_0034E558 */

/* localdecomp:start func_L01_0034E808 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; s128 pos; u8 state; u8 pad21[0xAA-0x21]; s16 cls; u8 padAC[0xE0-0xAC]; f32 axis[4]; } Obj_0034E808;
typedef struct { u8 pad0[0x18]; s32 sound_slot; u8 pad1C[2]; s16 life_left; Obj_0034E808 *struck_moby; u8 pad24[12]; s128 end_point; Obj_0034E808 *source; s32 joint; } State_0034E808;
typedef struct { u8 pad[0x80]; s128 pos; u8 pad90[0x25C0-0x90]; Obj_0034E808 *obj; } Hero_0034E808;
static __inline__ s32 cls_0034E808(Obj_0034E808 *t) { s32 value=t->cls; return value; }
extern Hero_0034E808 D_001A4BE0_0034E808;
extern u8 D_001A30B0[];
/* Update of the lightning bolt: removes it when its life ends, keeps its start on the source
   moby (or above the hero) and its end on the target while that is alive, then advances and lays
   out its lines, or stops its sound when the bolt is no longer in state 1. */
void func_L01_0034E808(char *moby) {
    extern void func_003C2880(char *);
    extern void func_003C2F58(Obj_0034E808 *,s32,s128 *);
    extern void *func_00382348(Obj_0034E808 *);
    extern void func_L01_0034F7E8_0034E808(char *);
    extern void func_L01_0034EAA0(char *);
    extern void func_003A4F28(s32);
    vu0_v4 offset;
    State_0034E808 *bolt=*(State_0034E808 **)(moby+0x68);
    Obj_0034E808 *source;
    if(func_0038CB00(&bolt->life_left)) {
        func_003C2880(moby);
        return;
    }
    source=bolt->source;
    if(!source) goto fallback;
    { s32 cls=source->cls; s32 state;
    if(cls==0xDC1) goto fallback;
    state=source->state;
    if(state==0xFE) goto joint;
    if(state==0xFD) goto joint;
    if(cls==0x186B) {
        *(s128 *)(moby+0x10)=source->pos;
        goto positioned;
    }
    }
joint:
    source=bolt->source;
    if(!source) goto fallback;
    if(source->state==0xFE) goto fallback;
    if(source->state==0xFD) goto fallback;
    if(cls_0034E808(source)==0x184E || cls_0034E808(source)==0x186D) {
        func_003C2F58(source,bolt->joint,(s128 *)(moby+0x10));
        goto positioned;
    }
fallback:
    func_0038CE20((f32 *)&offset,D_001A4BE0_0034E808.obj->axis,0.75f);
    __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(*(s128 *)(moby+0x10)) : "m"(D_001A4BE0_0034E808.pos),"m"(offset) : "vf1","vf2");
positioned:
    if(bolt->struck_moby) {
        if(bolt->struck_moby->state==0xFE) goto clear_owner;
        if(bolt->struck_moby->state==0xFD) {
clear_owner:
            bolt->struck_moby=0;
        }
        if(bolt->struck_moby) {
            void *info;
            bolt->end_point=bolt->struck_moby->pos;
            info=func_00382348(bolt->struck_moby);
            if(info) {
                func_0038CE20((f32 *)&offset,bolt->struck_moby->axis,*(f32 *)((u8 *)info+0x10));
                __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(bolt->end_point) : "m"(bolt->end_point),"m"(offset) : "vf1","vf2");
            }
        }
    }
    if((u8)moby[0x20]==1) {
        func_L01_0034F7E8_0034E808(moby);
        func_L01_0034EAA0(moby);
    } else if(bolt->sound_slot>=0) {
        if(bolt->sound_slot!=-1) {
            u8 *row=D_001A30B0+(bolt->sound_slot<<7);
            if(*(char **)(row+0xDC)==moby && row[0xD0]) func_003A4F28(bolt->sound_slot);
        }
        bolt->sound_slot=-1;
    }
}
/* localdecomp:end func_L01_0034E808 */

/* localdecomp:start func_L01_0034E9E0 */
/* Clears the bolt's two lines of 10 and 20 points and resets its scroll and wobble phases, with
   a 5-frame reach timer. */
void func_L01_0034E9E0(char *moby)
{
    char *pvars = *(char **)(moby + 0x68);
    int i;

    for (i = 0; i < 10; i++) {
        *(int *)(*(char **)(pvars + 0) + i * 16 + 0) = 0;
        *(int *)(*(char **)(pvars + 0) + i * 16 + 4) = 0;
        *(int *)(*(char **)(pvars + 0) + i * 16 + 8) = 0;
        *(float *)(*(char **)(pvars + 0) + i * 16 + 12) = 1.0f;
    }

    for (i = 0; i < 20; i++) {
        *(int *)(*(char **)(pvars + 4) + i * 16 + 0) = 0;
        *(int *)(*(char **)(pvars + 4) + i * 16 + 4) = 0;
        *(int *)(*(char **)(pvars + 4) + i * 16 + 8) = 0;
        *(float *)(*(char **)(pvars + 4) + i * 16 + 12) = 1.0f;
    }

    *(int *)(pvars + 0xC) = 0;
    *(short *)(pvars + 0x1C) = 5;
    *(int *)(pvars + 0x10) = 0;
    *(int *)(pvars + 0x14) = 0;
    *(int *)(pvars + 0x8) = 0;
}
/* localdecomp:end func_L01_0034E9E0 */

/* localdecomp:start func_L01_0034EAA0 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_0034EAA0;
typedef struct {
    Vec_0034EAA0 direction;
    u8 *source;
    u32 flags;
    u8 kind, subtype;
    u16 class_id;
    f32 damage;
    s32 enabled;
} Hit_0034EAA0;
typedef struct { u8 pad[0x6C]; f32 damage; u8 tail[0x80]; } Row_0034EAA0;
extern Row_0034EAA0 D_L01_002C5600[];
static __inline__ Row_0034EAA0 *row_0034EAA0(u32 base, s32 index) {
    return (Row_0034EAA0 *)(base + index * sizeof(Row_0034EAA0));
}
extern u8 D_001425C0[];
extern u8 D_L01_001D66B0[8];
extern f32 D_L01_001DD410;
__asm__(".extern D_L01_001DD410, 4");
extern f32 D_L01_001DD414;
__asm__(".extern D_L01_001DD414, 4");
extern f32 D_L01_001DD418;
__asm__(".extern D_L01_001DD418, 4");
extern f32 D_L01_001DD41C;
__asm__(".extern D_L01_001DD41C, 4");
extern f32 D_L01_001DD420;
__asm__(".extern D_L01_001DD420, 4");
extern f32 D_L01_001DD424;
__asm__(".extern D_L01_001DD424, 4");
extern f32 D_L01_001DD428;
__asm__(".extern D_L01_001DD428, 4");
extern f32 D_L01_001DD42C;
__asm__(".extern D_L01_001DD42C, 4");
extern f32 D_L01_001DD430;
__asm__(".extern D_L01_001DD430, 4");
extern f32 D_L01_001DD434;
__asm__(".extern D_L01_001DD434, 4");
/* When the bolt's reach timer expires, hits the target, with damage that depends on the source
   moby's class. Each frame it lays the two jagged lines out as far as the bolt has reached and
   queues their draw; once fully reached it also throws sparkles at the end point. */
void func_L01_0034EAA0(u8 *moby) {
    extern f32 func_0038CF00(void *, void *);
    extern s32 func_0038CB00(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00446978(void *, void *);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern f32 func_L01_0044AE78(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D098(f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern void func_L01_00404A10(void (*)(u8 *), u8 *);
    extern void func_L01_0034F0B0(u8 *);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern s32 func_00382498(s32, s32);
    extern s32 func_00382468(s32);
    extern void func_00382760(void *, f32, f32, f32);
    extern u8 *func_L01_0046B458(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);
    Hit_0034EAA0 hit;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 length = func_0038CF00(moby + 0x10, pvars + 0x30);
    f32 segment_length, z, phase, phase2, height, wave, noise;
    f32 speed, yaw, pitch, size;
    s32 i, spin;
    if (*(s16 *)(pvars + 0x1C) && func_0038CB00(pvars + 0x1C)) {
        if (*(void **)(pvars + 0x20)) {
            hit.flags = 0x01010000;
            hit.enabled = 1;
            hit.source = moby;
            vec_sub_ba(&hit.direction, pvars + 0x30, moby + 0x10);
            func_0038CF68(&hit.direction, &hit.direction, 1.0f);
            hit.direction.w = 5627.9248046875f;
            hit.kind = 3;
            hit.subtype = 2;
            hit.class_id = *(u16 *)(moby + 0xAA);
            hit.damage = row_0034EAA0((u32)D_L01_002C5600, D_001425C0[0x16])->damage;
            if (*(u8 **)(pvars + 0x40)) {
                s32 kind = *(s16 *)(*(u8 **)(pvars + 0x40) + 0xAA);
                if (kind == 0x184E) {
                    hit.damage = row_0034EAA0((u32)D_L01_002C5600, D_001425C0[0x47])->damage * 0.5f;
                    hit.class_id = *(u16 *)(*(u8 **)(pvars + 0x40) + 0xAA);
                    hit.source = *(u8 **)(pvars + 0x40);
                    hit.flags = 0x00410000;
                    func_0038CF68(&hit.direction, &hit.direction, 0.5f);
                } else if (kind == 0x186D) {
                    hit.damage = row_0034EAA0((u32)D_L01_002C5600, D_001425C0[0x67])->damage;
                    hit.class_id = *(u16 *)(*(u8 **)(pvars + 0x40) + 0xAA);
                    hit.source = *(u8 **)(pvars + 0x40);
                    hit.flags = 0x00410000;
                    func_0038CF68(&hit.direction, &hit.direction, 0.5f);
                } else if (kind == 0x186B) {
                    hit.damage = row_0034EAA0((u32)D_L01_002C5600, D_001425C0[0x5F])->damage * 0.1f;
                    hit.class_id = *(u16 *)(*(u8 **)(pvars + 0x40) + 0xAA);
                    hit.source = *(u8 **)(pvars + 0x40);
                    hit.flags = 0x00410000;
                    func_0038CF68(&hit.direction, &hit.direction, 0.5f);
                }
            }
            func_L01_00446978(*(void **)(pvars + 0x20), &hit);
        }
    }
    segment_length = (length + (0.01f - length) * ((f32)*(s16 *)(pvars + 0x1C) / 5.0f)) / 10.0f;
    {
    f32 r;
    f32 d;
    r = func_0038DAB8(*(f32 *)(pvars + 8), D_L01_001DD41C * 0.01745329238474369f);
    d = D_L01_001DD420;
    *(f32 *)(pvars + 8) = r;
    r = func_0038DB00(*(f32 *)(pvars + 0xC), d);
    d = D_L01_001DD428;
    *(f32 *)(pvars + 0xC) = r;
    *(f32 *)(pvars + 0x10) = func_0038DAB8(*(f32 *)(pvars + 0x10), d);
    }
    {
    s32 j;
    for (j = 0; j < 10; j++) {
        f32 index = (f32)j;
        z = D_L01_001DD418;
        if (j == 0 || j == 9) z = 0.0f;
        else {
            z *= func_0038D0B0(func_L01_0044AE78(*(f32 *)(pvars + 8) + index * 0.6283185482025146f));
            z += func_L01_00443A18(0.0f, D_L01_001DD414);
        }
        *(f32 *)(*(u8 **)pvars + j * 16 + 8) = z;
        *(s32 *)(*(u8 **)pvars + j * 16 + 4) = 0;
        *(f32 *)(*(u8 **)pvars + j * 16) = segment_length * index;
        *(f32 *)(*(u8 **)pvars + j * 16 + 12) = 1.0f;
    }
    }
    for (i = 0; i < 19; i++) {
        f32 index = (f32)i;
        {
            f32 offset = index * D_L01_001DD424;
            *(s32 *)(*(u8 **)(pvars + 4) + i * 16 + 8) = 0;
            phase = func_L01_0044AE78(*(f32 *)(pvars + 0xC) + offset);
        }
        phase2 = func_L01_0044AE78(*(f32 *)(pvars + 0x10) + index * D_L01_001DD42C);
        height = D_L01_001DD430 * func_0038D0B0(phase2);
        wave = func_0038D0B0(phase);
        noise = func_L01_00443A18(D_L01_001DD410, D_L01_001DD414);
        z = height * wave + noise;
        *(f32 *)(*(u8 **)(pvars + 4) + i * 16 + 8) += z;
        *(f32 *)(*(u8 **)(pvars + 4) + i * 16 + 4) = D_L01_001DD434 * func_0038D098(phase);
        *(f32 *)(*(u8 **)(pvars + 4) + i * 16) = segment_length * index;
        *(f32 *)(*(u8 **)(pvars + 4) + i * 16 + 12) = 1.0f;
    }
    func_L01_00404A10(func_L01_0034F0B0, moby);
    if (*(s16 *)(pvars + 0x1C) <= 0) {
        f32 speed_scale = 0.020000001415610313f;
        {
        s32 j;
        for (j = 4; j >= 0; j--) {
            speed = func_003824E0(1.0f, 6.0f) * 0.020000001415610313f;
            yaw = func_00382538();
            pitch = func_00382538();
            func_00382760(&hit.direction, speed, yaw, pitch);
            spin = func_00382498(1, 4);
            if (func_00382468(2)) spin = -spin;
            size = func_003824E0(0.4f, 0.8f);
            {
            func_L01_0046B458(pvars + 0x30, 12, size * 0.3f, size, *(u32 *)(pvars + 0x24) | 0x7F000000, 0, spin, &hit.direction, 0.0f, 0);
            }
            func_L01_0046B458(pvars + 0x30, 12, size * 0.15f, size * 0.5f, 0x307F7F7F, 0, -spin, &hit.direction, 0.0f, 0);
        }
        }
        spin = func_00382498(1, 8);
        if (func_00382468(2)) spin = -spin;
        {
        f32 final_size = func_003824E0(0.15f, 3.0f);
        func_L01_0046B458(pvars + 0x30, 10, final_size * 0.1f, final_size, *(u32 *)(pvars + 0x24) | 0x7F000000, 0, spin, D_L01_001D66B0, 0.0f, 0);
        }
    }
}
/* localdecomp:end func_L01_0034EAA0 */

/* localdecomp:start func_L01_0034F0B0 */
__asm__(".extern D_L01_001DD438, 4");
__asm__(".extern D_L01_001DD43C, 4");
__asm__(".extern D_L01_001DD440, 4");
__asm__(".extern D_L01_001DD444, 4");
__asm__(".extern D_L01_001DD448, 4");
extern s32 D_L01_001DD438;
extern s32 D_L01_001DD43C;
extern s32 D_L01_001DD440;
extern s32 D_L01_001DD444;
extern f32 D_L01_001DD448;
extern void func_003A9440(s32, unsigned long);
extern void func_L01_0034F168(u8 *bolt, s32 line, s32 core_alpha, s32 glow_alpha, s32 points);

/* lightning_bolt_draw: scrolls the ribbons' u, then draws each of the bolt's two lines as
   two added ribbons, a core and a glow in the bolt's colour. */
void func_L01_0034F0B0(u8 *bolt)
{
    u8 *vars = *(u8 **)(bolt + 0x68);
    f32 u;

    /* u scrolls 0.2 a frame (D_L01_001DD448), x 1.2 for PAL's 50 Hz, wrapping by 8 */
    u = *(f32 *)(vars + 0x14) - D_L01_001DD448 * 1.2f;
    *(f32 *)(vars + 0x14) = u;
    if (u <= -8.0f) {
        *(f32 *)(vars + 0x14) = u + 8.0f;
    }
    func_003A9440(0x47, 0x51001);
    /* the core at alpha 0x80, the glow at 0x40; the first line of 10 points, the second of 20 */
    func_L01_0034F168(bolt, *(s32 *)vars, D_L01_001DD438, D_L01_001DD440, 10);
    func_L01_0034F168(bolt, *(s32 *)(vars + 4), D_L01_001DD43C, D_L01_001DD444, 20);
}
/* localdecomp:end func_L01_0034F0B0 */

/* localdecomp:start func_L01_0034F168 */
/* lightning_ribbon_draw: draws one of the bolt's lines (`points` points at `line`) as two strips of
   GS quads, the core and the glow, each segment turned to face the camera (D_L01_001E29C0); the core's
   half width eases from D_L01_001DD408 to D_L01_001DD404 along the line, the glow's is that x
   D_L01_001DD40C. The second line's glow fades its first and last segments' outer edge. */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    u32 rgba[4];
    f32 st[4][2];
    unsigned long tag[4];
} Quad_0034F168;
extern s32 D_L01_001DD400;
__asm__(".extern D_L01_001DD400, 4");
extern f32 D_L01_001DD404;
__asm__(".extern D_L01_001DD404, 4");
extern f32 D_L01_001DD408;
__asm__(".extern D_L01_001DD408, 4");
extern f32 D_L01_001DD40C;
__asm__(".extern D_L01_001DD40C, 4");
extern s32 D_L01_001DD444;
__asm__(".extern D_L01_001DD444, 4");
extern u8 D_L01_001E29C0[];
extern long func_00389598(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0(void *, s32, s32);
extern f32 func_L01_004451D0(f32, f32, f32, f32, f32);

void func_L01_0034F168(u8 *bolt, s32 line, s32 core_alpha, s32 glow_alpha, s32 points) {
    vu0_v4 *line_points = (vu0_v4 *)line;
    Quad_0034F168 core_quad;
    Quad_0034F168 glow_quad;
    vu0_v4 core;
    vu0_v4 glow;
    vu0_v4 dir0;
    vu0_v4 dir;
    vu0_v4 side;
    vu0_v4 up;
    vu0_v4 pos;
    vu0_v4 p0;
    vu0_v4 p1;
    vu0_v4 fwd;
    vu0_v4 eye;
    vu0_v4 nrm;
    vu0_v4 last;
    u8 *vars = *(u8 **)(bolt + 0x68);
    s32 i = 1;
    u32 core_rgba;
    u32 glow_rgba;
    f32 width_ease;
    f32 base_v;

    core_quad.tag[1] = func_00389598(0x17);
    core_quad.tag[3] = 0x8000000048UL;
    core_quad.tag[2] = 0xFF9000000260UL;
    core_rgba = (D_L01_001DD400 & 0xFFFFFF) | (core_alpha << 24);
    core_quad.rgba[0] = core_quad.rgba[1] = core_quad.rgba[2] = core_quad.rgba[3] = core_rgba;
    core_quad.tag[0] = 0;
    glow_quad.tag[1] = func_00389598(0xE);
    glow_rgba = (*(s32 *)(vars + 0x24) & 0xFFFFFF) | (glow_alpha << 24);
    glow_quad.st[0][1] = 0.0f;
    glow_quad.rgba[0] = glow_quad.rgba[1] = glow_quad.rgba[2] = glow_quad.rgba[3] = glow_rgba;
    glow_quad.tag[3] = core_quad.tag[3];
    glow_quad.tag[2] = core_quad.tag[2];
    glow_quad.tag[0] = core_quad.tag[0];
    glow_quad.st[0][0] = 1.0f;
    glow_quad.st[1][0] = 1.0f;
    glow_quad.st[1][1] = 1.0f;
    glow_quad.st[2][0] = 0.0f;
    glow_quad.st[2][1] = 0.0f;
    glow_quad.st[3][0] = 0.0f;
    glow_quad.st[3][1] = 1.0f;
    base_v = glow_quad.st[0][1];
    core_quad.st[0][0] = *(f32 *)(vars + 0x14) + base_v;
    core_quad.st[0][1] = base_v;
    core_quad.st[1][0] = *(f32 *)(vars + 0x14) + base_v;
    core_quad.st[1][1] = 1.0f;
    core_quad.st[2][0] = *(f32 *)(vars + 0x14) + 1.0f;
    core_quad.st[2][1] = base_v;
    core_quad.st[3][0] = *(f32 *)(vars + 0x14) + 1.0f;
    core_quad.st[3][1] = 1.0f;
    *(vu0_q *)&core = 0;
    *(vu0_q *)&glow = 0;
    core.w = 1.0f;
    core.z = D_L01_001DD408;
    glow.w = 1.0f;
    glow.z = D_L01_001DD408 * D_L01_001DD40C;
    vec_sub_ba(&dir0, vars + 0x30, bolt + 0x10);
    func_0038CF68(&dir0, &dir0, 1.0f);
    dir = dir0;
    func_0038CE90(&side, &dir, bolt + 0xE0);
    func_0038CF68(&side, &side, 1.0f);
    func_0038CE90(&up, &side, &dir);
    core_quad.v[0] = core;
    pos = *(vu0_v4 *)(bolt + 0x10);
    func_0038CE20((f32 *)&core_quad.v[1], (f32 *)&core_quad.v[0], -1.0f);
    glow_quad.v[0] = glow;
    func_0038CE20((f32 *)&glow_quad.v[1], (f32 *)&glow_quad.v[0], -1.0f);
    func_0038D028(&p0, &line_points[0], &dir);
    func_0038D028(&p1, &line_points[1], &dir);
    vec_sub_ba(&fwd, &p1, &p0);
    func_0038CF68(&fwd, &fwd, 1.0f);
    vec_sub_ba(&eye, D_L01_001E29C0, &p0);
    func_0038CE90(&nrm, &eye, &fwd);
    func_0038CF68(&nrm, &nrm, 1.0f);
    func_0038CE90(&eye, &fwd, &nrm);
    last = p0;
    func_0038D028(&core_quad.v[0], &core_quad.v[0], &fwd);
    func_0038D028(&core_quad.v[1], &core_quad.v[1], &fwd);
    func_0038D028(&glow_quad.v[0], &glow_quad.v[0], &fwd);
    func_0038D028(&glow_quad.v[1], &glow_quad.v[1], &fwd);
    for (; i < points; i++) {
        core_quad.v[2] = core;
        func_0038CE20((f32 *)&core_quad.v[3], (f32 *)&core_quad.v[2], -1.0f);
        glow_quad.v[2] = glow;
        func_0038CE20((f32 *)&glow_quad.v[3], (f32 *)&glow_quad.v[2], -1.0f);
        if (i == points - 1) {
            func_0038D028(&last, &line_points[i], &dir);
        } else {
            func_0038D028(&p0, &line_points[i], &dir);
            func_0038D028(&p1, &line_points[i + 1], &dir);
            vec_sub_ab(&fwd, &p1, &p0);
            func_0038CF68(&fwd, &fwd, 1.0f);
            vec_sub_ba(&eye, D_L01_001E29C0, &p0);
            func_0038CE90(&nrm, &eye, &fwd);
            func_0038CF68(&nrm, &nrm, 1.0f);
            func_0038CE90(&eye, &fwd, &nrm);
            last = p0;
        }
        func_0038D028(&core_quad.v[2], &core_quad.v[2], &fwd);
        func_0038D028(&core_quad.v[3], &core_quad.v[3], &fwd);
        func_0038D028(&glow_quad.v[2], &glow_quad.v[2], &fwd);
        func_0038D028(&glow_quad.v[3], &glow_quad.v[3], &fwd);
        if (i == 1 && D_L01_001DD444 == glow_alpha) {
            u32 core_rgba = core_quad.rgba[0];
            u32 glow_rgba;
            core_quad.rgba[1] = 0xFFFFFF;
            core_quad.rgba[0] = 0xFFFFFF;
            glow_rgba = glow_quad.rgba[0];
            glow_quad.rgba[0] = glow_quad.rgba[1] = *(s32 *)(vars + 0x24) & 0xFFFFFF;
            func_003D2DA0(&core_quad, 0, 0);
            func_003D2DA0(&glow_quad, 0, 0);
            core_quad.rgba[0] = core_quad.rgba[1] = core_quad.rgba[2] = core_quad.rgba[3] = core_rgba;
            glow_quad.rgba[0] = glow_quad.rgba[1] = glow_quad.rgba[2] = glow_quad.rgba[3] = glow_rgba;
        } else if (i == points - 2 && D_L01_001DD444 == glow_alpha) {
            u32 core_rgba = core_quad.rgba[2];
            u32 glow_rgba;
            core_quad.rgba[3] = 0xFFFFFF;
            core_quad.rgba[2] = 0xFFFFFF;
            glow_rgba = glow_quad.rgba[2];
            glow_quad.rgba[2] = glow_quad.rgba[3] = *(s32 *)(vars + 0x24) & 0xFFFFFF;
            func_003D2DA0(&core_quad, 0, 0);
            func_003D2DA0(&glow_quad, 0, 0);
            core_quad.rgba[0] = core_quad.rgba[1] = core_quad.rgba[2] = core_quad.rgba[3] = core_rgba;
            glow_quad.rgba[0] = glow_quad.rgba[1] = glow_quad.rgba[2] = glow_quad.rgba[3] = glow_rgba;
        } else {
            func_003D2DA0(&core_quad, 0, 0);
            func_003D2DA0(&glow_quad, 0, 0);
        }
        core_quad.v[0] = core_quad.v[2];
        core_quad.v[1] = core_quad.v[3];
        glow_quad.v[0] = glow_quad.v[2];
        glow_quad.v[1] = glow_quad.v[3];
        width_ease = func_L01_004451D0(-1.0f, base_v, 1.0f, base_v, (f32)i / (f32)points);
        core.z = D_L01_001DD408 + (D_L01_001DD404 - D_L01_001DD408) * width_ease;
        glow.z = core.z * D_L01_001DD40C;
        core_quad.st[0][0] = *(f32 *)(vars + 0x14) + base_v;
        core_quad.st[0][1] = base_v;
        core_quad.st[1][0] = *(f32 *)(vars + 0x14) + base_v;
        core_quad.st[1][1] = 1.0f;
        core_quad.st[2][0] = *(f32 *)(vars + 0x14) + 1.0f;
        core_quad.st[2][1] = base_v;
        core_quad.st[3][0] = *(f32 *)(vars + 0x14) + 1.0f;
        core_quad.st[3][1] = 1.0f;
    }
}
/* localdecomp:end func_L01_0034F168 */

/* localdecomp:start func_L01_0034F7E8 */
/* Does nothing. */
void func_L01_0034F7E8(void) {

}
/* localdecomp:end func_L01_0034F7E8 */

/* localdecomp:start func_L01_0034F7F0 */
extern s32 D_L01_001E2EC4[];
extern f32 D_L01_001E2EC8[];
extern s32 D_L01_001E1A0C;
extern s32 D_001D545C;
extern s128 D_L01_002B2AB0[];
extern void func_L01_0034FA00(u8 *);
extern f32 func_L01_0034F908(u8 *);
extern void func_L01_0034FC28();
extern void func_L01_00404808(void (*)(void), u8 *);
/* Update of the lens flare moby: on its first frame picks the flare's texture set and source
   position for the current level and sets up its elements; afterwards measures how visible the
   source is and queues the flare's draw. */
void func_L01_0034F7F0(u8 *moby) {
    s128 *pvars = *(s128 **)(moby + 104);
    s32 level;
    s32 i;
    switch (moby[32]) {
    case 0:
        moby[48] = 255;
        moby[32] = 1;
        D_L01_001E2EC4[0] = 0;
        level = D_001D545C;
        i = 0;
        if (level == 1) {
            D_L01_001E1A0C = 100;
        } else if (level == 2) {
            D_L01_001E1A0C = 101;
            i = 1;
        } else if (level == 5) {
            D_L01_001E1A0C = 105;
            i = 2;
        } else if (level == 16) {
            D_L01_001E1A0C = 100;
            i = 3;
        } else if (level == 26) {
            D_L01_001E1A0C = 100;
            i = 5;
        }
        *pvars = D_L01_002B2AB0[i];
        func_L01_0034FA00(moby);
        break;
    case 1:
        D_L01_001E2EC8[0] = func_L01_0034F908(moby);
        func_L01_00404808(func_L01_0034FC28, moby);
        break;
    }
}
/* localdecomp:end func_L01_0034F7F0 */

/* localdecomp:start func_L01_0034F908 */
#include "vu0.h"
/* VU0 j-form: needs -mvu0-use-vf0-vf2 on this file (config/levels/text_parts.txt). */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_0034F908;
extern u8 D_L01_001E29C0[];
extern s32 D_001D4BC0;
extern s32 D_001D4BC0_0034F908[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1A08, 4");
extern f32 D_L01_001E1A08;
/* Returns how visible the flare's source is, for the flare's brightness: -1 when it is behind
   the camera or off screen, otherwise probably the unoccluded share of a 16 by 8 box around its
   screen position. */
f32 func_L01_0034F908(u8 *moby)
{
    extern f32 func_0038CE68(void *, void *);
    extern void func_L01_0044FBC8(void *, s32 *, s32 *);
    extern s32 func_L01_00407808(s32, u16, u16, s32, s32, s32, f32 *);
    Vec_0034F908 v;
    s32 x, y;
    s32 t;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 facing;
    {
        vu0_q a, b, r;
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(Vec_0034F908 *)D_L01_001E29C0));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(Vec_0034F908 *)pvars));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
        __asm__("sqc2 %1, %0" : "=m"(v) : "j"(r));
    }

    facing = func_0038CE68(&v, D_L01_001E29C0 + 0x20);
    func_L01_0044FBC8(pvars, &x, &y);
    t = x;
    if (t < 0 || t >= D_001D4BC0 - 16) goto invalid;
    t = y;
    if (t < 0 || t >= D_001D4BC0_0034F908[1] - 8 || !(facing > 0.0f)) goto invalid;
    if (func_L01_00407808(-1, x, y, 16, 8, 0, &D_L01_001E1A08) == -1) {
invalid:
        D_L01_001E1A08 = -1.0f;
    }
    return D_L01_001E1A08;
}
/* localdecomp:end func_L01_0034F908 */

/* localdecomp:start func_L01_0034FA00 */
#include "vu0.h"
typedef struct {
    u8 *owner;          /* 0x00: the moby that set the flare up */
    s32 initialized;    /* 0x04 */
    f32 brightness;     /* 0x08: overall brightness */
    s32 valueC;
    s16 alpha[16];          /* 0x10 */
    s16 texture_offset[16]; /* 0x30: texture index offset */
    s32 color[16];          /* 0x50 */
    f32 line_position[16];  /* 0x90: place along the line through the screen centre */
    f32 size[16];           /* 0xD0 */
} State_0034FA00;
extern State_0034FA00 D_L01_001E2EC0;
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);

/* Sets up the lens flare's 14 sprites once: a large main glow at the source, and 13 others with
   random reddish tints, textures and places along the line through the screen center. */
void func_L01_0034FA00(u8 *moby) {
    s32 i;
    s32 tint;
    s32 r, g;
    f32 t;
    if (D_L01_001E2EC0.initialized == 1) return;
    D_L01_001E2EC0.owner = moby;
    D_L01_001E2EC0.initialized = 1;
    for (i = 1; i < 14; i++) {
        tint = func_00382468(63) + 1;
        switch (func_00382468(6)) {
        case 0: D_L01_001E2EC0.color[i] = 0x202080 - (tint << 16) + tint; break;
        case 1: D_L01_001E2EC0.color[i] = 0x202080 + (tint << 8) + tint; break;
        case 2: D_L01_001E2EC0.color[i] = 0x202080 + (func_00382468(tint) << 8) + tint; break;
        case 3:
            r = func_00382468(tint);
            g = func_00382468(tint);
            D_L01_001E2EC0.color[i] = 0x202080 + (r << 16) + (g << 8) + tint;
            break;
        default: D_L01_001E2EC0.color[i] = 0x202080; break;
        }
        D_L01_001E2EC0.texture_offset[i] = func_00382468(30) / 10 + 1;
        D_L01_001E2EC0.line_position[i] = func_003824E0(-0.95f, 2.4f);
        t = fabs_asm(func_0038D098(func_0038DB48(D_L01_001E2EC0.line_position[i] + 1.0f)));
        D_L01_001E2EC0.size[i] = t * t * t * 1.4f;
        D_L01_001E2EC0.alpha[i] = 32;
    }
    D_L01_001E2EC0.line_position[0] = -1.0f;
    D_L01_001E2EC0.size[0] = 2.0f;
    D_L01_001E2EC0.color[0] = 0x808080;
    D_L01_001E2EC0.texture_offset[0] = 0;
    D_L01_001E2EC0.alpha[0] = 127;
}
/* localdecomp:end func_L01_0034FA00 */

/* localdecomp:start func_L01_0034FC28 */
#include "vu0.h"
/* the same object as func_L01_0034FA00's D_L01_001E2EC0 */
typedef struct {
    u8 *owner;
    s32 initialized;
    f32 brightness;
    s32 valueC;
    s16 alpha[16];
    s16 texture_offset[16];
    s32 color[16];
    f32 line_position[16];
    f32 size[16];
} State_0034FC28;
extern State_0034FC28 D_L01_001E2EC0_0034FC28;
extern s32 D_L01_001E1A0C;
extern u8 D_L01_001E29C0[];
extern s32 D_001D4BC8;
extern s32 D_001D4BCC;
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
__asm__(".extern D_001D4BC8, 16");
__asm__(".extern D_001D4BCC, 16");
__asm__(".extern D_001D4BD0, 16");
__asm__(".extern D_001D4BD4, 16");
extern f32 func_0038CF00(void *, void *);
extern void func_003860A8(f32 *, void *);
extern long func_00389598(s32);
extern void func_003A9440(s32, unsigned long);
extern void func_0038B4D0(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

/* Draw callback of the lens flare: places each sprite on the line from the source through the
   screen center and draws it, fading near the screen edges and when the camera is within 6 units
   of the source. Drops the flare if its owner moby is gone. */
void func_L01_0034FC28(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 source_screen[4];
    f32 screen_center[4];
    f32 to_center[4];
    f32 o[4];
    f32 q[4];
    f32 camera_distance;
    f32 a, b, e;
    s32 base_size;
    s32 i;
    s32 sz;
    s32 rgba;
    long tex;

    if (D_L01_001E2EC0_0034FC28.initialized != 1) {
        D_L01_001E2EC0_0034FC28.initialized = 0;
        return;
    }
    if (D_L01_001E2EC0_0034FC28.owner[0x20] & 0x80) {
        D_L01_001E2EC0_0034FC28.initialized = 0;
        return;
    }
    if (D_L01_001E2EC0_0034FC28.brightness <= 0.0f) return;
    camera_distance = func_0038CF00(D_L01_001E29C0, pvars);
    screen_center[0] = D_001D4BC8;
    screen_center[1] = D_001D4BCC;
    i = 0;
    base_size = 64;
    func_003860A8(source_screen, pvars);
    source_screen[0] = (source_screen[0] - D_001D4BD0) * 0.0625f;
    source_screen[1] = (source_screen[1] - D_001D4BD4) * 0.0625f;
    to_center[0] = screen_center[0] - source_screen[0];
    to_center[1] = screen_center[1] - source_screen[1];
    for (; i < 14; i++) {
        tex = func_00389598(D_L01_001E1A0C + D_L01_001E2EC0_0034FC28.texture_offset[i]);
        o[0] = to_center[0] * D_L01_001E2EC0_0034FC28.line_position[i];
        o[1] = to_center[1] * D_L01_001E2EC0_0034FC28.line_position[i];
        q[0] = screen_center[0] + o[0];
        q[1] = screen_center[1] + o[1];
        a = camera_distance - 5.0f;
        if (a > 1.0f) a = 1.0f;
        else if (a < 0.0f) a = 0.0f;
        b = fabs_asm(to_center[0]) / screen_center[0] * -5.0f + 5.5f;
        if (b > 1.0f) b = 1.0f;
        else if (b < 0.0f) b = 0.0f;
        e = fabs_asm(to_center[1]) / screen_center[1] * -5.0f + 5.5f;
        if (e > 1.0f) e = 1.0f;
        else if (e < 0.0f) e = 0.0f;
        a = a * (b * e * D_L01_001E2EC0_0034FC28.brightness);
        rgba = ((s32)(a * D_L01_001E2EC0_0034FC28.alpha[i]) << 24)
             | (D_L01_001E2EC0_0034FC28.color[i] & 0xFFFFFF);
        sz = (f32)base_size * D_L01_001E2EC0_0034FC28.size[i];
        func_003A9440(0x42, 0x8000000048);
        func_0038B4D0(q[0] - (sz >> 1), q[1] - (sz >> 1), sz, sz, 0, 0, 64, 64, rgba, tex);
    }
    D_L01_001E2EC0_0034FC28.brightness = 0.0f;
}
/* localdecomp:end func_L01_0034FC28 */

/* localdecomp:start func_L01_0034FFE8 */
extern void func_003C2880(char *object);

/* from rac2-decomp's func_L00_0040DF00, renamed */
void func_L01_0034FFE8(char *moby)
{
    char *timers = *(char **)(moby + 104);
    /* The first timer in the pvars decides when the moby is removed; the second (+4) only counts
       down while the first is running. */
    if (func_0038CB00(timers) == 0)
        func_0038CB00(timers + 4);
    else
        func_003C2880(moby);
}
/* localdecomp:end func_L01_0034FFE8 */
