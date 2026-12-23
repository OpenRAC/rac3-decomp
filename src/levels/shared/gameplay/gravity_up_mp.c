#include "common.h"

/* localdecomp:start func_L39_005FF198 */
#include "vu0.h"
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D5630(void);

/* Writes the up direction at a point into a2: the hero's body up while he is on a magnetic
   surface and that surface is still below the point, otherwise straight up (0, 0, 1). */
void func_L39_005FF198(u8 *hero, vu0_v4 *point, vu0_v4 *up) {
    vu0_v4 start;
    vu0_v4 end;

    if (hero != 0 && *(s16 *)(hero + 0x2D8) != 0) {
        *up = *(vu0_v4 *)(*(u8 **)(hero + 0x2524) + 0xE0);
        func_0038CF68(&start, up, 0.1f);
        vec_add_ba(&start, &start, point);
        func_0038CF68(&end, up, -6.0f);
        vec_add_ba(&end, &end, point);
        if (func_003D3CB0(&start, &end, 2, 0, 0) != 0 && func_003D5630() == 2) {
            return;
        }
    }
    __asm__ __volatile__(
        "vmr32.xyzw $vf1, $vf0\n"
        "sqc2 $vf1, 0(%0)\n"
        : : "r"(up) : "memory");
}
/* localdecomp:end func_L39_005FF198 */

/* localdecomp:start func_L39_005FF270 */
#include "vu0.h"

typedef int q_005FF270 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x18];
    u8 *f18;
} S_005FF270;

extern u8 *D_L39_0024CE20[] __attribute__((section(".sdata")));
extern S_005FF270 D_L39_0025F740;
extern q_005FF270 D_L39_0025F760;
extern q_005FF270 D_L39_0025F770;
extern vu0_v4 D_L39_0025F780;
extern void func_L39_005FF198(u8 *, vu0_v4 *, vu0_v4 *);
extern void func_L39_005FFDF8(s32);
extern void func_L39_005FFE78(void);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_L01_0040E790(f32 *, f32 *, f32 *);
extern s32 func_L01_003FB640(f32, void *, s32, u8 *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D5630(void);

/* Moves a projectile's collision test one step and resolves any hit: returns 0 for no hit or an
   ignored moby class, 1 when it bounced off a steep surface or a type-5 moby, 2 when it came to
   rest. The hit moby, material and normal are written back into the record. */
s32 func_L39_005FF270(u8 *shot, s32 a1)
{
    vu0_v4 up;
    vu0_v4 sweep_end;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 *pp;
    vu0_q q1, q2;
    s32 result = 0;
    s32 hit_kind;
    s32 i;
    u8 *owner;
    f32 len;

    func_L39_005FF198(D_L39_0024CE20[a1], (vu0_v4 *)(*(u8 **)(shot + 0x30) + 0x10), &up);
    if (*(s32 *)(shot + 0x58) != 0) {
        func_0038CF68(&sweep_end, *(u8 **)(shot + 0x30) + 0xE0, *(f32 *)(shot + 0x5C));
        pp = &sweep_end;
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(sweep_end));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)(shot + 0x10)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(sweep_end) : "j"(q1));
    } else {
        *(q_005FF270 *)&sweep_end = *(q_005FF270 *)(shot + 0x10);
        pp = &sweep_end;
    }
    owner = D_L39_0024CE20[a1];
    a1 = -1;
    if (owner != 0) {
        a1 = *(s32 *)(owner + 0x2548);
    }
    func_L39_005FFDF8(a1);
    if (func_L01_003FB640(*(f32 *)(shot + 0x3C), pp, *(s32 *)(shot + 0x4C), *(u8 **)(shot + 0x30))) {
        hit_kind = 1;
    } else if (func_003D3CB0(shot, shot + 0x10, *(s32 *)(shot + 0x4C), *(void **)(shot + 0x30), 0) != 0) {
        hit_kind = 2;
    } else {
        hit_kind = 0;
    }
    func_L39_005FFE78();
    *(u8 **)(shot + 0x30) = 0;
    if (hit_kind != 0) {
        *(s32 *)(shot + 0x54) = func_003D5630();
        if (D_L39_0025F740.f18 != 0) {
            for (i = 0; i < *(s32 *)(shot + 0x38); i++) {
                if (*(s16 *)(D_L39_0025F740.f18 + 0xAA) == (*(s32 **)(shot + 0x34))[i]) {
                    return 0;
                }
            }
            *(u8 **)(shot + 0x30) = D_L39_0025F740.f18;
        }
        if (hit_kind == 1) {
            *(q_005FF270 *)(shot + 0x10) = D_L39_0025F770;
        } else {
            *(q_005FF270 *)(shot + 0x10) = D_L39_0025F760;
        }
        func_0038CE20(shot, &D_L39_0025F780, 1.0f / 1024.0f);
        func_0038CF68(shot, shot, 1.0f);
        if (func_0038CE68(&up, shot) < *(f32 *)(shot + 0x44)
            || (*(u8 **)(shot + 0x30) != 0 && *(*(u8 **)(*(u8 **)(shot + 0x30) + 0x24) + 0x46) == 5
                && *(s32 *)(shot + 0x50) != 0)) {
            func_L01_0040E790((f32 *)(shot + 0x20), (f32 *)(shot + 0x20), (f32 *)shot);
            result = 1;
            len = func_0038CE68(shot + 0x20, shot);
            func_0038CE20(&a, shot, len);
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(a));
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)(shot + 0x20)));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
            __asm__("sqc2 %1, %0" : "=m"(b) : "j"(q1));
            func_0038CE20(shot + 0x20, &a, *(f32 *)(shot + 0x40));
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)(shot + 0x20)));
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(b));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(shot + 0x20)) : "j"(q1));
        } else {
            result = 2;
            *(q_005FF270 *)(shot + 0x10) = D_L39_0025F760;
        }
    }
    return result;
}
/* localdecomp:end func_L39_005FF270 */

LINKER_REMNANT("asm/levels", func_L39_005FF528);
