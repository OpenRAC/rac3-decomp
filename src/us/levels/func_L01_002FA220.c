/* NTSC-U counterpart of func_L01_002FA1F8 (src/levels/shared/L01_002F7800.c). */
#include "common.h"

/* localdecomp:start func_L01_002FA220 */
#include "vu0.h"
typedef int Q_002FA1F8 __attribute__((mode(TI)));
typedef struct { Q_002FA1F8 q[5]; } Params_002FA1F8;
typedef struct { s32 c[6]; } Cols_002FA1F8;
extern Params_002FA1F8 D_L01_002BE860_002FA220;
extern Cols_002FA1F8 D_L01_001DC358_002FA220;
extern Cols_002FA1F8 D_L01_001DC370;
typedef struct { vu0_v4 pos; u8 pad[0x10]; f32 amount; s32 unused, duration, state; } Cam_002FA1F8;
extern Cam_002FA1F8 D_L01_001E2AC0_002FA220;
extern u8 D_L01_001EEB00[];
void func_L01_002FA220(u8 *self, f32 *dir, f32 *axis) {
    extern void func_003886E8(f32 *, f32 *, f32);
    extern f32 func_00388770(void *);
    extern s32 func_003CF790(u8 *, f32, s32, u8 *, s32);
    extern void func_L01_004445E0(u8 *, vu0_v4 *, u8 *, s32, s32, s32, f32, s32, s32, s32, f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_00388730(f32 *, f32 *);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_0037E1D8(s32);
    extern void func_L01_0040C188(f32 *, f32 *, f32);
    extern s32 func_L01_00445C50(s32, s32);
    extern void func_L01_00461128(u8 *, f32 *, s32, s32, f32, s32, s32, f32, s32, s32);
    extern u8 *func_L01_00303E00(u8 *, u8 *, f32 *, s32, f32, s32, s32, s32, s32);
    extern void func_L01_00445BF0(s32 *, s32 *, s32 *, s32);
    extern s32 func_0039FE80(s32, s32, void *);
    extern void func_L01_00300650(void *, u8 *, s32, s32);
    extern u8 *func_L01_002FB638(Q_002FA1F8 *, Q_002FA1F8 *, s32, s32, s32, s32);
    Params_002FA1F8 params;
    vu0_v4 v60, v70, v80, v90;
    Cols_002FA1F8 colsA, colsB;
    s32 r1, g1, b1;
    s32 r2, g2, b2;
    s32 *vars;
    f32 scale;
    f32 dist, twice, speed, force, dot;
    s32 i, n, hit, count, ca, cb, na;

    params = D_L01_002BE860_002FA220;
    vars = *(s32 **)(self + 0x68);
    scale = 2.0f;
    func_003886E8(dir, dir, scale);
    vec_sub_ba(&v60, &D_L01_001E2AC0_002FA220.pos, self + 0x10);
    dist = func_00388770(&v60);
    hit = func_003CF790(self + 0x10, 1.0f, 0x10, self, 0);
    *(Q_002FA1F8 *)&v80 = *(Q_002FA1F8 *)(self + 0x10);
    func_L01_004445E0(self, &v80, D_L01_001EEB00, hit, 0, 0x01030000, 1.0f, 2, 1, -1, 1.0f, 1.0f);
    self[0x20] = 1;
    for (i = 0; i < 10; i++) {
        *(Q_002FA1F8 *)&v90 = 0;
        v90.x = func_0037E250(-1.0f, 1.0f);
        v90.y = func_0037E250(-1.0f, 1.0f);
        *(Q_002FA1F8 *)&v80 = *(Q_002FA1F8 *)&v90;
        dot = func_00388730((f32 *)&v80, axis);
        func_00388830(&v70, axis, dot);
        vec_sub_ab(&v80, &v80, &v70);
        func_00388830(&v70, axis, func_0037E250(0.0f, 1.0f));
        vec_add_ab(&v80, &v80, &v70);
        func_00388830(&v80, &v80, scale * func_0037E250(3.5f, 6.5f) * 0.016666668f);
        vec_add_ab(&v80, &v80, dir);
        func_L01_002FB638((Q_002FA1F8 *)(self + 0x10), (Q_002FA1F8 *)&v80, func_0037E208(60, 120), 0, 1, 0);
    }
    twice = dist + dist;
    for (n = 0; n < 4; n++) {
        *(Q_002FA1F8 *)&v90 = 0;
        v90.x = func_0037E250(-1.0f, 1.0f);
        v90.y = func_0037E250(-1.0f, 1.0f);
        *(Q_002FA1F8 *)&v80 = *(Q_002FA1F8 *)&v90;
        dot = func_00388730((f32 *)&v80, axis);
        func_00388830(&v70, axis, dot);
        vec_sub_ab(&v80, &v80, &v70);
        func_00388830(&v70, axis, func_0037E250(0.0f, 1.0f));
        vec_add_ab(&v80, &v80, &v70);
        func_00388830(&v80, &v80, scale * func_0037E250(6.5f, 10.0f) * 0.016666668f);
        vec_add_ab(&v80, &v80, dir);
        func_L01_002FB638((Q_002FA1F8 *)(self + 0x10), (Q_002FA1F8 *)&v80, func_0037E208(60, 90), 1, 1, 0);
    }
    *(Q_002FA1F8 *)&v90 = 0;
    v90.x = func_0037E250(-1.0f, 1.0f);
    v90.y = func_0037E250(-1.0f, 1.0f);
    v90.z = func_0037E250(-1.0f, 1.0f);
    v60.z = v60.z + dist * 0.5f;
    *(Q_002FA1F8 *)&v80 = *(Q_002FA1F8 *)&v90;
    func_00388830(&v80, &v80, dist / 5.0f * 0.016666668f);
    func_00388830(&v60, &v60, twice * 0.016666668f);
    vec_add_ab(&v80, &v80, &v60);
    func_L01_0040C188((f32 *)&v80, (f32 *)&v80, 0.16666667f);
    func_L01_002FB638((Q_002FA1F8 *)(self + 0x10), (Q_002FA1F8 *)&v80, func_0037E208(60, 90), 1, 1, 0);
    if (dist < 6.0f) {
        count = (s32)dist + 1;
    } else {
        count = 4;
    }
    twice = 0.0f;
    if (dist < 7.0f) {
        twice = 7.0f - dist;
    }
    for (i = 0; i < count; i++) {
        force = scale;
        speed = scale * func_0037E250(8.0f, 10.0f);
        speed *= 0.016666668f;
        force *= 400000.0f;
        colsA = D_L01_001DC358_002FA220;
        colsB = D_L01_001DC370;
        speed -= twice * 0.016666668f;
        ca = func_L01_00445C50(colsA.c[func_0037E1D8(6)], 1);
        cb = func_L01_00445C50(colsB.c[func_0037E1D8(6)], 1);
        na = func_0037E208(15, 20);
        func_L01_00461128(self + 0x10, dir, ca, cb, force, na, func_0037E208(25, 30), speed, 0, 0);
    }
    if (dist > 9.0f) {
        f32 size = scale * 4.0f;
        func_L01_00303E00(self, self + 0x10, dir, 15, size, 0x7F, 0x7F, 0x7F, 0x20);
        r1 = 0x7F;
        g1 = 0x20;
        b1 = 0;
        func_L01_00445BF0(&r1, &g1, &b1, 1);
        func_L01_00303E00(self, self + 0x10, dir, 24, size, (u8)r1, (u8)g1, (u8)b1, 0x20);
    }
    r2 = 0x7F;
    g2 = 0x3F;
    b2 = 0;
    func_L01_00445BF0(&r2, &g2, &b2, 1);
    func_L01_00303E00(self, self + 0x10, dir, 20, scale * 4.0f, (u8)r2, (u8)g2, (u8)b2, 0x30);
    r2 = 0x60;
    g2 = 0x10;
    b2 = 0;
    func_L01_00445BF0(&r2, &g2, &b2, 1);
    func_L01_00303E00(self, self + 0x10, dir, 27, scale * 3.5f, (u8)r2, (u8)g2, (u8)b2, 0x40);
    r2 = 0x20;
    g2 = 0;
    b2 = 0;
    func_L01_00445BF0(&r2, &g2, &b2, 1);
    func_L01_00303E00(self, self + 0x10, dir, 29, scale * 3.0f, (u8)r2, (u8)g2, (u8)b2, 0x20);
    *vars = 0;
    self[0xBC] = 0;
    func_0039FE80(0, 0, self);
    {
        Cam_002FA1F8 *cam = &D_L01_001E2AC0_002FA220;
        if (dist < 20.0f) {
            cam->amount = 0.4f - dist * 0.0175f;
        } else {
            cam->amount = 0.050000012f;
        }
    }
    D_L01_001E2AC0_002FA220.duration = 25;
    D_L01_001E2AC0_002FA220.state = 0;
    func_L01_00300650(&params, self + 0x10, 0, 0);
}
/* localdecomp:end func_L01_002FA220 */
