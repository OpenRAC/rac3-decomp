/* NTSC-U counterpart of func_L01_004F0B78 (src/levels/shared/L01_004EF3A8.c). */
#include "common.h"
#include "vu0.h"
typedef struct { f32 v[4]; } Vec4_3A8;
#include "vu0.h"
#include "vu0.h"
extern f32 func_L01_0050D4D8(void *);
#include "vu0.h"
typedef int Q_004F05F0 __attribute__((mode(TI)));
typedef int s128_004ECCD8 __attribute__((mode(TI)));
typedef struct {
    u8 pad[128];
    s128_004ECCD8 out;
    u8 pad2[9972 - 144];
    s32 idx;
    s32 count;
} St_004ECCD8;
extern St_004ECCD8 D_001A4BE0;

/* localdecomp:start func_L01_004ECDA0 */
typedef struct {
    u8 p0[0x80]; vu0_v4 v80;
    vu0_v4 v90;
    u8 pA0[0xF0 - 0xA0]; vu0_v4 vF0;
    vu0_v4 v100;
    vu0_v4 v110;
    vu0_v4 v120;
    vu0_v4 v130;
    vu0_v4 v140;
    vu0_v4 v150;
    u8 p160[0x170 - 0x160]; f32 f170, f174, f178, f17C, f180, f184;
    u8 p188[0x1F0 - 0x188]; s16 h1F0;
    u8 p1F2[0x284 - 0x1F2]; f32 f284;
    u8 p288[0x28C - 0x288]; s32 f28C;
    u8 p290[0x2A7 - 0x290]; u8 b2A7;
    u8 p2A8[0x33C - 0x2A8]; f32 f33C;
    u8 p340[0x538 - 0x340]; s32 f538;
    u8 p53C[0x9E0 - 0x53C]; vu0_v4 v9E0;
    u8 p9F0[0x25C4 - 0x9F0]; s32 f25C4;
    u8 p25C8[0x25CC - 0x25C8]; s32 f25CC;
} Hero_004F0B78;
void func_L01_004ECDA0(void) {
    extern void func_L01_0050DB78(s32, void *, void *);
    extern f32 func_L01_0050D430(void *);
    extern void func_L01_0050D5B0(void *, void *, f32);
    extern f32 func_L01_0050D4D8(void *);
    extern void func_L01_0050D530(void *, void *, f32);
    extern f32 func_00388770(void *);
    extern void func_003886E8(Vec4_3A8 *, Vec4_3A8 *, f32);
    extern f32 func_003887A0(void *);
    extern void func_00388880(void *, void *, f32);
    extern void func_00388830(void *, void *, f32);
    extern void func_L01_004ECCD8(void);
    extern void func_L01_004EBA68_004ECDA0(void);
    extern void func_L01_004EC500(void);
    extern f32 func_00388730(void *, void *);
    extern void func_L01_0050D348(void *, void *);
    extern f32 func_L01_004EC818(Q_004F05F0 *);
    vu0_v4 previous, temp, vertical;
    s32 state;
    f32 magnitude, limit, dot;
    *(vu0_q *)&previous = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->v80;
    func_L01_0050DB78(((Hero_004F0B78 *)&D_001A4BE0)->f538, &((Hero_004F0B78 *)&D_001A4BE0)->v100, &((Hero_004F0B78 *)&D_001A4BE0)->v90);
    state = ((Hero_004F0B78 *)&D_001A4BE0)->f25C4;
    if (state == 20 || state == 95 || state == 92 || state == 162 || state == 134) {
        if (((Hero_004F0B78 *)&D_001A4BE0)->h1F0 == 0) {
            magnitude = func_L01_0050D430(&((Hero_004F0B78 *)&D_001A4BE0)->vF0);
            limit = ((Hero_004F0B78 *)&D_001A4BE0)->f284 - 0.02f;
            if (limit < magnitude) func_L01_0050D5B0(&((Hero_004F0B78 *)&D_001A4BE0)->vF0, &((Hero_004F0B78 *)&D_001A4BE0)->vF0, limit);
        }
        {
            f32 component = func_L01_0050D4D8(&((Hero_004F0B78 *)&D_001A4BE0)->vF0);
            if (component < 0.0f && component < -((Hero_004F0B78 *)&D_001A4BE0)->f33C) {
                if (component < -((Hero_004F0B78 *)&D_001A4BE0)->f33C - 0.1f)
                    component = -((Hero_004F0B78 *)&D_001A4BE0)->f33C - 0.1f;
                if (component > 0.0f) component = 0.0f;
                func_L01_0050D530(&((Hero_004F0B78 *)&D_001A4BE0)->vF0, &((Hero_004F0B78 *)&D_001A4BE0)->vF0, component);
            }
        }
        if (((Hero_004F0B78 *)&D_001A4BE0)->f25C4 == 20) {
            f32 mag2 = func_00388770(&((Hero_004F0B78 *)&D_001A4BE0)->vF0);
            f32 lim2 = ((Hero_004F0B78 *)&D_001A4BE0)->f284 - 0.02f;
            if (lim2 < mag2) func_003886E8((Vec4_3A8 *)&((Hero_004F0B78 *)&D_001A4BE0)->vF0, (Vec4_3A8 *)&((Hero_004F0B78 *)&D_001A4BE0)->vF0, lim2 / mag2);
        }
    } else {
        s32 stype = ((Hero_004F0B78 *)&D_001A4BE0)->f25CC;
        if (stype == 15) {
            if (((Hero_004F0B78 *)&D_001A4BE0)->h1F0 == 0) {
                magnitude = func_003887A0(&((Hero_004F0B78 *)&D_001A4BE0)->vF0);
                limit = ((Hero_004F0B78 *)&D_001A4BE0)->f284 - 0.02f;
                if (limit < magnitude) func_00388880(&((Hero_004F0B78 *)&D_001A4BE0)->vF0, &((Hero_004F0B78 *)&D_001A4BE0)->vF0, limit);
            }
        } else if (stype == 13) {
        } else if (stype == 14) {
        } else if (state != 68 && ((Hero_004F0B78 *)&D_001A4BE0)->h1F0 == 0) {
            magnitude = func_00388770(&((Hero_004F0B78 *)&D_001A4BE0)->vF0);
            limit = ((Hero_004F0B78 *)&D_001A4BE0)->f284 - 0.02f;
            if (limit < magnitude) func_00388830(&((Hero_004F0B78 *)&D_001A4BE0)->vF0, &((Hero_004F0B78 *)&D_001A4BE0)->vF0, limit);
        }
    }
    {
        vec_add_ab(&((Hero_004F0B78 *)&D_001A4BE0)->v80, &((Hero_004F0B78 *)&D_001A4BE0)->v80, &((Hero_004F0B78 *)&D_001A4BE0)->vF0);
        vec_add_ab(&((Hero_004F0B78 *)&D_001A4BE0)->v80, &((Hero_004F0B78 *)&D_001A4BE0)->v80, &((Hero_004F0B78 *)&D_001A4BE0)->v9E0);
        qzero(&((Hero_004F0B78 *)&D_001A4BE0)->v9E0);
        ((Hero_004F0B78 *)&D_001A4BE0)->b2A7 = 0;
        ((Hero_004F0B78 *)&D_001A4BE0)->f28C = 0;
        if (func_00388770(&((Hero_004F0B78 *)&D_001A4BE0)->v100) <= 0.00009999999747378752f) {
            func_L01_004ECCD8();
            func_L01_004EBA68_004ECDA0();
            vec_sub_ab(&((Hero_004F0B78 *)&D_001A4BE0)->v110, &((Hero_004F0B78 *)&D_001A4BE0)->v80, &previous);
            func_L01_004EC500();
        } else func_L01_004EBA68_004ECDA0();
    }
    {
        vec_sub_ba(&((Hero_004F0B78 *)&D_001A4BE0)->v120, &((Hero_004F0B78 *)&D_001A4BE0)->v80, &previous);
        *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->v140 = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->v120;
        *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->v130 = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->v120;
        func_00388830(&((Hero_004F0B78 *)&D_001A4BE0)->v120, &((Hero_004F0B78 *)&D_001A4BE0)->v120, 1.0f);
        dot = func_00388730(&((Hero_004F0B78 *)&D_001A4BE0)->v120, &((Hero_004F0B78 *)&D_001A4BE0)->vF0);
        if (dot < 0.0f) dot = 0.0f;
        func_00388830(&((Hero_004F0B78 *)&D_001A4BE0)->v120, &((Hero_004F0B78 *)&D_001A4BE0)->vF0, dot);
        *(vu0_q *)&temp = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->vF0;
        func_L01_0050D348(&temp, &temp);
        func_L01_0050D348(&((Hero_004F0B78 *)&D_001A4BE0)->v140, &((Hero_004F0B78 *)&D_001A4BE0)->v140);
        func_00388830(&((Hero_004F0B78 *)&D_001A4BE0)->v140, &((Hero_004F0B78 *)&D_001A4BE0)->v140, 1.0f);
        dot = func_00388730(&((Hero_004F0B78 *)&D_001A4BE0)->v140, &temp);
        if (dot < 0.0f) dot = 0.0f;
        func_00388830(&((Hero_004F0B78 *)&D_001A4BE0)->v140, &temp, dot);
        *(vu0_q *)&vertical = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->vF0;
        func_L01_0050D5B0(&vertical, &vertical, 0.0f);
        func_L01_0050D5B0(&((Hero_004F0B78 *)&D_001A4BE0)->v130, &((Hero_004F0B78 *)&D_001A4BE0)->v130, 0.0f);
        func_00388830(&((Hero_004F0B78 *)&D_001A4BE0)->v130, &((Hero_004F0B78 *)&D_001A4BE0)->v130, 1.0f);
        dot = func_00388730(&((Hero_004F0B78 *)&D_001A4BE0)->v130, &vertical);
        if (dot < 0.0f) dot = 0.0f;
        func_00388830(&((Hero_004F0B78 *)&D_001A4BE0)->v130, &vertical, dot);
        ((Hero_004F0B78 *)&D_001A4BE0)->f170 = func_00388770(&((Hero_004F0B78 *)&D_001A4BE0)->v120);
        ((Hero_004F0B78 *)&D_001A4BE0)->f174 = func_L01_0050D430(&((Hero_004F0B78 *)&D_001A4BE0)->v120);
        *(vu0_q *)&temp = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->v120;
        ((Hero_004F0B78 *)&D_001A4BE0)->f178 = func_L01_004EC818((Q_004F05F0 *)&temp);
        ((Hero_004F0B78 *)&D_001A4BE0)->f180 = func_L01_0050D4D8(&((Hero_004F0B78 *)&D_001A4BE0)->v120);
        if (((Hero_004F0B78 *)&D_001A4BE0)->f178 < 0.0f) ((Hero_004F0B78 *)&D_001A4BE0)->f178 = 0.0f;
        *(vu0_q *)&temp = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->v80;
        if (func_00388770(&((Hero_004F0B78 *)&D_001A4BE0)->v100) > 0.00009999999747378752f) {
            vec_add_ba(&((Hero_004F0B78 *)&D_001A4BE0)->v80, &((Hero_004F0B78 *)&D_001A4BE0)->v80, &((Hero_004F0B78 *)&D_001A4BE0)->v100);
            { f32 saved_w = ((Hero_004F0B78 *)&D_001A4BE0)->v100.w;
              qzero(&((Hero_004F0B78 *)&D_001A4BE0)->v100);
              ((Hero_004F0B78 *)&D_001A4BE0)->v100.w = saved_w;
            }
            func_L01_004ECCD8();
            func_L01_004EBA68_004ECDA0();
            vec_sub_ab(&((Hero_004F0B78 *)&D_001A4BE0)->v110, &((Hero_004F0B78 *)&D_001A4BE0)->v80, &previous);
            func_L01_004EC500();
        }
        vec_sub_ba(&((Hero_004F0B78 *)&D_001A4BE0)->v150, &((Hero_004F0B78 *)&D_001A4BE0)->v80, &temp);
        ((Hero_004F0B78 *)&D_001A4BE0)->f184 = func_00388770(&((Hero_004F0B78 *)&D_001A4BE0)->v150);
        ((Hero_004F0B78 *)&D_001A4BE0)->v150.w = ((Hero_004F0B78 *)&D_001A4BE0)->v100.w;
        ((Hero_004F0B78 *)&D_001A4BE0)->v100.w = 0.0f;
        vec_sub_ba(&((Hero_004F0B78 *)&D_001A4BE0)->v110, &((Hero_004F0B78 *)&D_001A4BE0)->v80, &previous);
        ((Hero_004F0B78 *)&D_001A4BE0)->f17C = 0.0f;
        if (((Hero_004F0B78 *)&D_001A4BE0)->f174 > 0.004000000189989805f) {
            ((Hero_004F0B78 *)&D_001A4BE0)->f17C = ((Hero_004F0B78 *)&D_001A4BE0)->v110.z / ((Hero_004F0B78 *)&D_001A4BE0)->f174;
            if (((Hero_004F0B78 *)&D_001A4BE0)->f17C > 0.5f) ((Hero_004F0B78 *)&D_001A4BE0)->f17C = 0.5f;
            else if (((Hero_004F0B78 *)&D_001A4BE0)->f17C < -0.5f) ((Hero_004F0B78 *)&D_001A4BE0)->f17C = -0.5f;
        }
    }
    if (((Hero_004F0B78 *)&D_001A4BE0)->f170 > 0.866666734f) {
        func_003886E8((Vec4_3A8 *)&((Hero_004F0B78 *)&D_001A4BE0)->v110, (Vec4_3A8 *)&((Hero_004F0B78 *)&D_001A4BE0)->v110, 0.866666734f / ((Hero_004F0B78 *)&D_001A4BE0)->f170);
        ((Hero_004F0B78 *)&D_001A4BE0)->f170 = 0.866666734f;
    }
}
/* localdecomp:end func_L01_004ECDA0 */
