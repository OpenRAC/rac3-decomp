#include "common.h"

/* declared by functions of L03_003B11C8.c, which this file was cut from */
extern s32 func_0038CAD0(void *);
extern f32 func_003824E0(f32, f32);
extern void func_L03_003B1520(void *);

/* localdecomp:start func_L03_003B1520 */
#include "vu0.h"

extern u8 D_001A4BE0[];
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);

/* Turns the character's head and upper body towards a forced point, the hero when close and in
   front, or a random point picked every few seconds, within angle limits. */
void func_L03_003B1520(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars;
    f32 spring = 0.02f;
    f32 max_step = 0.3f;
    f32 yaw;
    f32 pitch;
    vu0_v4 to_target;
    vu0_q qt, qp, qd;
    vu0_v4 target;
    vu0_v4 pos;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x42] == 1) {
        yaw = 0.0f;
        pitch = yaw;
    } else {
        if (*(s32 *)(pvars + 0x124) != 0) {
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(moby + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(vu0_v4 *)(pvars + 0x100)));
        } else {
            if (func_0038CF38(moby + 0x10, D_001A4BE0 + 0x80) < 8.0f) {
                u8 *hero = D_001A4BE0;
                f32 ang = func_0038D160(*(f32 *)(hero + 0xE0) - *(f32 *)(moby + 0x10),
                                        *(f32 *)(hero + 0xE4) - *(f32 *)(moby + 0x14));
                if (func_0038DBA0(*(f32 *)(moby + 0xF8), ang) < 1.5707964f) {
                    if (func_0038CEA8(D_001A4BE0 + 0x110) > 0.01f) {
                        *(s32 *)(pvars + 0x114) = 100;
                    } else {
                        func_0038CAD0(pvars + 0x114);
                    }
                    goto timer;
                }
            }
            if (*(s32 *)(pvars + 0x114) != 0) {
                *(s32 *)(pvars + 0x114) = 0;
                *(vu0_q *)(pvars + 0x100) = *(vu0_q *)(D_001A4BE0 + 0xE0);
            }
        timer:
            if (func_0038CAD0(pvars + 0x118)) {
                f32 r = 6.0f;
                f32 h;
                f32 p;
                *(s32 *)(pvars + 0x118) = (func_003824E0(180.0f, 300.0f) * 5.0f + 2.0f) / r;
                h = func_0038DAB8(*(f32 *)(moby + 0xF8), func_003824E0(-90.0f, 90.0f) * 0.017453292f);
                p = func_003824E0(0.0f, 30.0f) * 0.017453292f;
                func_00382760(pvars + 0x100, r, h, p);
                vec_add_ab(pvars + 0x100, pvars + 0x100, moby + 0x10);
            }
            if (*(s32 *)(pvars + 0x114) != 0) {
                spring = 0.04f;
                max_step = 0.3f;
                *(vu0_q *)&target = *(vu0_q *)(D_001A4BE0 + 0xE0);
            } else {
                *(vu0_q *)&target = *(vu0_q *)(pvars + 0x100);
            }
            *(vu0_q *)&pos = *(vu0_q *)(moby + 0x10);
            pos.z += 2.0f;
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(target));
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(pos));
        }
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qd) : "j"(qt), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(to_target) : "j"(qd));
        yaw = func_0038DB00(func_0038D160(to_target.x, to_target.y), *(f32 *)(moby + 0xF8));
        pitch = -func_0038D160(func_0038CED8(&to_target), to_target.z);
    }
    if (yaw > 1.2217305f) {
        yaw = 1.2217305f;
    } else if (yaw < -1.2217305f) {
        yaw = -1.2217305f;
    }
    if (pitch > 0.5235988f) {
        pitch = 0.5235988f;
    } else if (pitch < -0.5235988f) {
        pitch = -0.5235988f;
    }
    *(f32 *)(pvars + 0x68) = yaw * 0.8f;
    *(f32 *)(pvars + 0xE8) = yaw * 0.2f;
    *(f32 *)(pvars + 0x64) = pitch;
    func_L01_0044E850(moby, pvars, 0, spring * 1.44f, max_step * 1.44f);
    func_L01_0044E850(moby, pvars + 0x80, 1, spring * 1.44f, max_step * 1.44f);
}
/* localdecomp:end func_L03_003B1520 */
