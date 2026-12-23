#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003C6990();
extern s32 func_003A52A0();
/* --- end of declarations from other files --- */

typedef int Q_3C1440 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3C1440;
typedef struct { u8 p0[0x10]; V_3C1440 pos; u8 p20[0xA0]; u8 fC0[0x30]; V_3C1440 fF0; } O_3C1440;
typedef struct {
    V_3C1440 f0; V_3C1440 f10; u8 f20[0x10]; f32 f30[3]; f32 f3C[3]; f32 f48[3]; f32 f54[3];
    f32 f60; f32 f64; f32 f68; f32 f6C; f32 f70; f32 f74; f32 f78[3]; f32 f84[3]; f32 f90[3]; f32 f9C[3]; s32 fA8; s32 fAC;
} C_3C1440;
typedef struct { u8 p0[0x80]; V_3C1440 f80; u8 p90[0x2CC]; O_3C1440 *f35C; s32 f360; } W_3C1440;
extern W_3C1440 D_1A4BE0;
extern s32 func_0011A264(void *, s32, s32);
extern void func_003C5060();
extern s32 func_0038CAD0(void *);
extern f32 func_0038DAB8_003C6990(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_0038D308();
extern void func_0038D5F0();
extern void func_0038D000(void *, void *, void *);
extern void func_003C52F8(void *, void *, void *, f32);
extern s32 func_003C4D58();
extern void func_003C4DA8();
#define VSUB_3C1440(d, a, b) { Q_3C1440 p, q; __asm__("lqc2 %0, %1" : "=j"(p) : "m"(a)); __asm__("lqc2 %0, %1" : "=j"(q) : "m"(b)); __asm__("vsub.xyz %0, %1, %2" : "=j"(p) : "j"(p), "j"(q)); __asm__("sqc2 %1, %0" : "=m"(d) : "j"(p)); }
/* localdecomp:start func_003C6990 */
#include "vu0.h"
/* Updates a swaying moby each frame: a damped spring pushed by a given point, or by the hero
   standing on it, plus a sine wobble. It tilts the moby about its pivot, sinks it along gravity
   and records the motion for moving collision. */
void func_003C6990(O_3C1440 *moby, C_3C1440 *sway, V_3C1440 *push_point) {
    V_3C1440 old_pos, old_angles;
    f32 push[4] __attribute__((aligned(16)));
    V_3C1440 offset, tilt, f, tilt_matrix[3], pivot_now, correction, movement;
    s32 n;
    f32 *wobble;
    s32 motion_record;
    s32 m;
    old_pos = moby->pos;
    old_angles = moby->fF0;
    func_0011A264(push, 0, 0x10);
    if (push_point != 0 || (D_1A4BE0.f35C == moby && D_1A4BE0.f360 >= 2)) {
        if (push_point != 0) vec_sub_ab(&offset, push_point, &moby->pos);
        else vec_sub_ab(&offset, &D_1A4BE0.f80, &moby->pos);
        func_003C5060(moby, &offset, &offset, 0);
        vec_sub_ab(&offset, &offset, &sway->f10);
        push[0] = -offset.y * sway->f6C;
        push[1] = offset.x * sway->f70;
        push[2] = -sway->f74;
        if (sway->fAC == 0) {
            for (m = 0; m < 3; m++) sway->f3C[m] += push[m] * sway->f78[m];
            sway->fAC = 8;
        }
    } else {
        func_0038CAD0(&sway->fAC);
    }
    wobble = &offset.x;
    for (n = 0; n < 3; n++) {
        sway->f3C[n] += sway->f48[n] * (push[n] - sway->f30[n]);
        sway->f3C[n] -= sway->f54[n] * sway->f3C[n];
        sway->f30[n] += sway->f3C[n];
        sway->f84[n] = func_0038DAB8_003C6990(sway->f84[n], sway->f90[n]);
        wobble[n] = sway->f9C[n] * func_0038D0B0(sway->f84[n]);
    }
    *(Q_3C1440 *)&f = 0;
    f.x = sway->f30[0] + offset.x;
    f.y = sway->f30[1] + offset.y;
    tilt = f;
    if (sway->f60 < tilt.x) tilt.x = sway->f60;
    else if (tilt.x < -sway->f60) tilt.x = -sway->f60;
    if (tilt.y > sway->f64) tilt.y = sway->f64;
    else if (tilt.y < -sway->f64) tilt.y = -sway->f64;
    func_0038D308(tilt_matrix, &tilt);
    func_0038D308(moby->fC0, sway->f20);
    func_0038D5F0(moby->fC0, moby->fC0, tilt_matrix);
    f = sway->f10;
    f.z = f.z + offset.z;
    func_0038D000(&pivot_now, &f, moby->fC0);
    {
        Q_3C1440 t1, t2, t3, t4, w, t5, t6, t7, t8;
        __asm__("lqc2 %0, %1" : "=j"(t1) : "m"(pivot_now));
        __asm__("lqc2 %0, %1" : "=j"(t2) : "m"(moby->pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(t3) : "j"(t1), "j"(t2));
        __asm__("sqc2 %1, %0" : "=m"(pivot_now) : "j"(t3));
        __asm__("lqc2 %0, %1" : "=j"(w) : "m"(moby->pos));
        __asm__("lqc2 %0, %1" : "=j"(t4) : "m"(sway->f0));
        __asm__("lqc2 %0, %1" : "=j"(t5) : "m"(pivot_now));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(t6) : "j"(t4), "j"(t5));
        __asm__("sqc2 %1, %0" : "=m"(correction) : "j"(t6));
        __asm__("lqc2 %0, %1" : "=j"(t7) : "m"(correction));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(t8) : "j"(w), "j"(t7));
        __asm__("sqc2 %1, %0" : "=m"(moby->pos) : "j"(t8));
    }
    {
        f32 v = -sway->f30[2];
        if (sway->f68 < v) v = sway->f68;
        else if (v < -sway->f68) v = -sway->f68;
        func_003C52F8(moby, &moby->pos, &moby->pos, v);
    }
    motion_record = func_003C4D58(moby);
    if (motion_record != 0) {
        vec_sub_ba(&movement, &moby->pos, &old_pos);
        func_003C4DA8(motion_record, &movement, &old_angles, &moby->fF0);
    }
}
/* localdecomp:end func_003C6990 */

LINKER_REMNANT("asm/remnants", func_003C6E48);

/* localdecomp:start func_003C6EA0 */
typedef struct { u16 id; u16 t; } E_C1950;
typedef struct { u8 p0[0x10]; u8 k; u8 p11; u8 n; u8 p13[9]; E_C1950 e[1]; } Y_C1950;
typedef struct { u8 p0[0xC]; u8 cnt; u8 pD[0x3B]; Y_C1950 *y[1]; } X_C1950;
typedef struct { u8 p0[0x24]; X_C1950 *x; } O_C1950;
/* Plays the trigger sounds of a moby's animation sequence that lie at or before the keyframe. */
void func_003C6EA0(O_C1950 *moby, s32 sequence, u16 keyframe) {
    X_C1950 *moby_class = moby->x;
    Y_C1950 *anim;
    E_C1950 *triggers;
    s32 i;
    if (moby_class != 0 && sequence < moby_class->cnt) {
        anim = moby_class->y[sequence];
        if (anim->n != 0) {
            triggers = (E_C1950 *)((u8 *)anim + (anim->k * 4 + 0x1C));
            for (i = 0; i < anim->n && (keyframe << 4) >= triggers[i].t; i++) {
                func_003A52A0(triggers[i].id, 0, moby);
            }
        }
    }
}
/* localdecomp:end func_003C6EA0 */

LINKER_REMNANT("asm/remnants", func_003C6F78);

/* localdecomp:start func_003C6F90 */
/* Packs four fields into one 64-bit word (a in the top half; b, c shifted by 8 and d shifted by
   16 below), stores it at +0x38 and returns it. */
unsigned long func_003C6F90(u8 *p, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    register unsigned long shifted __asm__("$5") = a << 32;
    __asm__ volatile("" : "+r"(shifted));
    c <<= 8;
    d <<= 16;
    __asm__ volatile("" : "+r"(d));
    return *(unsigned long *)(p + 0x38) = shifted | b | c | d;
}
/* localdecomp:end func_003C6F90 */
