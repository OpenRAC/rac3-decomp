#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00330820 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos;
    u8 pad10[0x450];
} C_003EEB40;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[2];
    u8 bA;
    u8 bB;
    u8 padC[0x1C - 0xC];
    f32 f1C;
} P_003EEB40;
typedef struct {
    u8 pad0[9];
    u8 b9;
    s16 hA;
    u8 padC[0x20 - 0xC];
    P_003EEB40 sub;
} Q_003EEB40;

extern s32 D_001D52F0;
extern s32 D_001A71A0 __attribute__((section(".data")));
extern C_003EEB40 D_L01_001E2A40_00330820[];
extern u8 D_L01_001EAA20[];
extern f32 D_L01_002AF410[];
extern u8 D_L01_00221098[];
extern s32 D_L01_001DCF00;
__asm__(".extern D_L01_001DCF00, 4");

extern s32 func_L01_0044C638(u8 *, s32, u8 *, u8 *, u8 *, u8 *);
extern s32 func_0038CB00(void *);
extern f32 func_0038D160(f32, f32);
extern void func_L01_0044C870(u8 *, s32, u8 *, void *);
extern void func_00382580(void *, f32, f32);
extern s32 func_00382498(s32, s32);
extern void *func_L01_00470668(void *, void *, s32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern Q_003EEB40 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, s32, s32);
extern f32 func_00382538(void);
extern void *func_L01_002FB660(void *, void *, s32, s32, s32, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_L01_003FB640(void *, f32, s32, u8 *);
extern void func_L01_00404A10_00330820(void *, void *);
extern void func_L01_00331DD0(u8 *);
extern void func_003C2880(void *);

/* Update of the explosion moby: while its frame timer runs it follows its platform, spawns
   further bursts (glare, smoke, debris, sparks) at set timer counts and queues the flash
   drawing; then it removes itself. */
void func_L01_00330820(u8 *moby) {
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    vu0_v4 v4;
    vu0_v4 v5;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 camera_yaw;
    f32 a;
    f32 b;

    if (*(s32 *)(vars + 0x38) != 0) {
        func_L01_0044C638(moby, *(s32 *)(vars + 0x38), moby + 0x10, moby + 0xF0, moby + 0x10, moby + 0xF0);
    }
    if (func_0038CB00(vars + 0x10) == 0) {
        camera_yaw = func_0038D160(D_L01_001E2A40_00330820[D_001D52F0].pos.x - ((vu0_v4 *)(moby + 0x10))->x,
                            D_L01_001E2A40_00330820[D_001D52F0].pos.y - ((vu0_v4 *)(moby + 0x10))->y);
        qzero(&v0);
        if (*(s32 *)(vars + 0x38) != 0) {
            func_L01_0044C870(moby, *(s32 *)(vars + 0x38), moby + 0x10, &v0);
        }
        /* explosion_spawn starts the timer at 50 here, so counts 54 to 58 are probably left from
           60 Hz timing and never reached. */
        if (*(s16 *)(vars + 0x10) == 0x3A) {
            s32 i;
            for (i = 0; i < *(s16 *)(vars + 0x32); i++) {
                func_00382580(&v1, *(f32 *)(vars + 0xC) * 0.3f, *(f32 *)(vars + 0xC) * 0.40000004f);
                vec_add_ab(&v1, &v1, &v0);
                func_L01_00470668(moby + 0x10, &v1, (func_00382498(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
            }
        }
        if (*(s16 *)(vars + 0x10) == 0x39) {
            s32 i;
            s32 k;
            s32 sign = 1;
            for (i = 0; i < *(s32 *)(vars + 0x2C); i++) {
                Q_003EEB40 *q;
                sign = -sign;
                k = (D_L01_001DCF00 + 1) % 44;
                v1.x = ((vu0_v4 *)(moby + 0x10))->x + D_L01_002AF410[k] * *(f32 *)(vars + 0xC);
                D_L01_001DCF00 = k;
                k = (D_L01_001DCF00 + 1) % 44;
                v1.y = ((vu0_v4 *)(moby + 0x10))->y + D_L01_002AF410[k] * *(f32 *)(vars + 0xC);
                D_L01_001DCF00 = k;
                k = (D_L01_001DCF00 + 1) % 44;
                v1.z = ((vu0_v4 *)(moby + 0x10))->z + D_L01_002AF410[k] * *(f32 *)(vars + 0xC);
                D_L01_001DCF00 = k;
                a = func_003824E0(0.020000001f, 0.040000003f) * *(f32 *)(vars + 0xC);
                b = func_L01_00443A18(0.0f, 1.3962634f);
                func_00382760(&v2, a, func_0038DAB8(camera_yaw, func_L01_00443A18(0.0f, 1.5707964f)), b);
                vec_add_ab(&v2, &v2, &v0);
                q = func_L01_004669B0(&v1, 0.0f, 1.0f, 1.01f, *(f32 *)(vars + 0xC) * 1.5f * 210000.0f, sign, &v2,
                                      *(s32 *)(vars + 0x58), 0);
                if (q != 0) {
                    P_003EEB40 *p;
                    q->hA = (func_00382498(0x28, 0x46) * 5 + 2) / 6;
                    q->b9 = 0x44;
                    p = &q->sub;
                    p->w4 = 3;
                    p->f1C = (func_00382498(1, 10) * 5 + 2) / 6;
                    p->bA = 0x40;
                    p->bB = q->hA;
                }
            }
        }
        if (*(s16 *)(vars + 0x10) == 0x38) {
            s32 i;
            for (i = 0; i < *(s16 *)(vars + 0x30); i++) {
                a = func_003824E0(0.43633232f, 0.7853982f);
                b = func_00382538();
                func_00382760(&v1, func_003824E0(10.0f, 20.0f) * 0.020000001f * *(f32 *)(vars + 0xC), b, a);
                vec_add_ab(&v1, &v1, &v0);
                func_L01_002FB660(moby + 0x10, &v1, func_00382498(100, 125), 2, 0, 1);
            }
        }
        if (*(s16 *)(vars + 0x10) == 0x37 && *(s16 *)(vars + 0x3C) != 0) {
            u8 *g;
            s32 i;
            a = func_00382538();
            func_00382580(&v1, 1.0f, 1.0f);
            vec_sub_ba(&v2, &D_L01_001E2A40_00330820[D_001D52F0].pos, moby + 0x10);
            func_0038CE90(&v3, &v2, &v1);
            func_0038CF68(&v3, &v3, 1.0f);
            g = D_L01_00221098;
            for (i = 0; i < 100; i++) {
                s32 n;
                u8 *e;
                n = func_L01_00443A18(2.0f, 5.0f);
                func_0038D890(&v4, &v3, &v1, a);
                func_0038CF68(&v4, &v4, *(f32 *)(vars + 0xC) * 0.3f);
                e = func_L01_004713C8(moby + 0x10, &v4, (func_00382498(0x14, 0x1B) * 5 + 2) / 6,
                                      *(s32 *)(vars + 0x60), n, 0x4F, 0, *(f32 *)(vars + 0xC) * 231000.0f,
                                              *(f32 *)(vars + 0xC) * 252000.02f, 0.0f, 1);
                if (e != 0) {
                    e[2] = **(u8 **)(g + 0x170);
                }
                a = func_0038DAB8(a, 0.06346652f);
            }
        }
        if (*(s16 *)(vars + 0x10) == 0x36 && *(s16 *)(vars + 0x16) != 0) {
            a = func_00382538();
            if (func_L01_003FB640(moby + 0x10, 1.0f, 0x14, (u8 *)D_001A71A0) != 0) {
                v1 = *(vu0_v4 *)(D_L01_001EAA20 + 0x20);
                v2 = *(vu0_v4 *)D_L01_001EAA20;
            } else {
                func_00382580(&v1, 1.0f, 1.0f);
                v2 = *(vu0_v4 *)(moby + 0x10);
            }
            func_0038CF68(&v1, &v1, 0.05f);
            vec_add_ba(&v2, &v2, &v1);
            func_0038CF68(&v1, &v1, 1.0f);
            vec_sub_ba(&v3, &D_L01_001E2A40_00330820[D_001D52F0].pos, moby + 0x10);
            func_0038CE90(&v4, &v3, &v1);
            func_0038CF68(&v4, &v4, 1.0f);
            if (*(s16 *)(vars + 0x36) != 0) {
                u8 *g = D_L01_00221098;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    u8 *e;
                    n = func_L01_00443A18(2.0f, 5.0f);
                    func_0038D890(&v5, &v4, &v1, a);
                    func_0038CF68(&v5, &v5, func_003824E0(5.0f, 9.0f) * 0.020000001f * *(f32 *)(vars + 0xC));
                    if (i % 3 == 0) {
                        e = func_L01_004713C8(&v2, &v5, (func_00382498(0x14, 0x1B) * 5 + 2) / 6,
                                              *(s32 *)(vars + 0x60), n, 0x4F, 0, *(f32 *)(vars + 0xC) * 231000.0f,
                                              *(f32 *)(vars + 0xC) * 252000.02f, 0.0f, 1);
                        if (e != 0) {
                            e[2] = **(u8 **)(g + 0x170);
                        }
                    }
                    a = func_0038DAB8(a, 0.06346652f);
                }
            } else {
                u8 *g = D_L01_00221098;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    u8 *e;
                    n = func_L01_00443A18(2.0f, 5.0f);
                    func_0038D890(&v5, &v4, &v1, a);
                    func_0038CF68(&v5, &v5, *(f32 *)(vars + 0xC) * 0.3f);
                    e = func_L01_004713C8(&v2, &v5, (func_00382498(0x14, 0x1B) * 5 + 2) / 6,
                                          *(s32 *)(vars + 0x60), n, 0x4F, 0, *(f32 *)(vars + 0xC) * 231000.0f,
                                              *(f32 *)(vars + 0xC) * 252000.02f, 0.0f, 1);
                    if (e != 0) {
                        e[2] = **(u8 **)(g + 0x170);
                    }
                    a = func_0038DAB8(a, 0.06346652f);
                }
            }
        }
        func_0038CB00(vars + 0x14);
        func_L01_00404A10_00330820(func_L01_00331DD0, moby);
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L01_00330820 */

/* localdecomp:start func_L01_00331230 */
__asm__(".extern D_L01_001DCF00, 4");

extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L01_00459590(void *, s32, f32);
extern void func_L01_003006C0(u8 *, u8 *, s32, s32);
extern void func_L01_00331D28_00331230(u8 *, f32);
extern void func_L01_002F9578(f32, void *, void *, void *, s32, u8, u8, u8, u8);
extern u8 D_L01_002AF3C0[];
extern s32 D_L01_001D52F0;

typedef struct {
    u8 pad0[0xC];
    f32 scale;
    u8 pad10[0xC];
    s16 h1C;
    u8 pad1E[2];
    s32 n20;
    s32 n24;
    s32 n28;
    u8 pad2C[0x40 - 0x2C];
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4C;
    s32 w50;
    s32 w54;
    u8 pad58[4];
    s32 w5C;
    u8 pad60[0x6C - 0x60];
    f32 f6C;
} S_00331230;

typedef struct {
    u8 pad0[0x20];
    vu0_v4 v20;
} T_00331230;

/* Spawns an explosion's first effects from its settings: flame and spark particles, an optional
   shockwave dome, a light when it is in view, and area damage. */
void func_L01_00331230(u8 *moby, void *up, vu0_v4 *drift, f32 light_size) {
    vu0_v4 spark_pos;
    vu0_v4 spark_velocity;
    S_00331230 *vars = *(S_00331230 **)(moby + 0x68);
    u8 *particle;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 t;
    f32 camera_yaw;
    f32 a;
    f32 b;
    f32 c;
    f32 size_small;
    f32 size_large;

    size_small = vars->scale * 3.0f * 210000.0f;
    size_large = vars->scale * 4.5f * 210000.0f;
    particle = func_L01_0046FB40(moby + 0x10, drift, 0x19, vars->w40, 0, 0x64, 0,
                          size_small, size_large, 0, 0.0f);
    if (particle != 0) {
        particle[2] = **(u8 **)(D_L01_00221098 + 0x170);
    }
    particle = func_L01_0046FB40(moby + 0x10, drift, 0x19, vars->w44, 0, 0x64, 0,
                          size_small, size_large, 0, 0.0f);
    if (particle != 0) {
        particle[2] = **(u8 **)(D_L01_00221098 + 0x170);
    }
    for (i = 0; i < 2; i++) {
        u8 *g = D_L01_00221098;
        particle = func_L01_0046FB40(moby + 0x10, drift, 0x19, vars->w40, 0, 0x7F, 0,
                              size_small, size_large, 0, 0.0f);
        if (particle != 0) {
            particle[2] = (*(u8 **)(g + 0x170))[5];
        }
    }
    for (j = 0; j < 2; j++) {
        u8 *g = D_L01_00221098;
        particle = func_L01_0046FB40(moby + 0x10, drift, 0x19, vars->w40, 0, 0x7F, 0,
                              size_small, size_large, 0, 0.0f);
        if (particle != 0) {
            particle[2] = (*(u8 **)(g + 0x170))[6];
        }
    }
    camera_yaw = func_0038D160(D_L01_001E2A40_00330820[D_L01_001D52F0].pos.x - ((vu0_v4 *)(moby + 0x10))->x,
                        D_L01_001E2A40_00330820[D_L01_001D52F0].pos.y - ((vu0_v4 *)(moby + 0x10))->y);
    for (k = 0; k < vars->n20; k++) {
        s32 n;
        u8 *q;
        u8 *g;

        n = func_L01_00443A18(2.0f, 5.0f);
        D_L01_001DCF00 = (D_L01_001DCF00 + 1) % 44;
        spark_pos.x = ((vu0_v4 *)(moby + 0x10))->x + D_L01_002AF410[D_L01_001DCF00] * 0.1f * vars->scale;
        D_L01_001DCF00 = (D_L01_001DCF00 + 1) % 44;
        spark_pos.y = ((vu0_v4 *)(moby + 0x10))->y + D_L01_002AF410[D_L01_001DCF00] * 0.1f * vars->scale;
        D_L01_001DCF00 = (D_L01_001DCF00 + 1) % 44;
        spark_pos.z = ((vu0_v4 *)(moby + 0x10))->z + D_L01_002AF410[D_L01_001DCF00] * 0.1f * vars->scale;
        a = func_003824E0(0.6f, 1.0f) * vars->scale;
        b = func_003824E0(9.0f, 12.0f) * vars->scale;
        c = func_0038DAB8(camera_yaw, func_L01_00443A18(0.0f, 1.3962634f));
        b *= 0.020000001f;
        spark_velocity.x = func_0038D098(c) * b;
        spark_velocity.y = func_0038D0B0(c) * b;
        spark_velocity.z = 0.0f;
        b = func_003824E0(0.0f, 12.0f) * vars->scale;
        spark_velocity.z = b * 0.020000001f;
        vec_add_ba(&spark_velocity, &spark_velocity, drift);
        func_L01_004713C8(&spark_pos, &spark_velocity, (func_00382498(30, 50) * 5 + 2) / 6, vars->w48, n, 0x7F,
                          0x7F, a * 210000.0f, vars->scale * 0.01f * 210000.0f, 0.00584f, 1);
        g = D_L01_00221098;
        n *= -2;
        q = func_L01_004713C8(&spark_pos, &spark_velocity, (func_00382498(30, 50) * 5 + 2) / 6, vars->w4C, n, 0x30,
                              0x30, (a *= 6.0f) * 210000.0f, vars->scale * 0.02f * 210000.0f, 0.00584f, 0);
        if (q != 0) {
            q[2] = **(u8 **)(g + 0xD4);
        }
    }
    for (m = 0; m < vars->n24; m++) {
        s32 n;

        n = func_L01_00443A18(2.0f, 5.0f);
        D_L01_001DCF00 = (D_L01_001DCF00 + 1) % 44;
        spark_pos.x = ((vu0_v4 *)(moby + 0x10))->x + D_L01_002AF410[D_L01_001DCF00] * 0.1f * vars->scale;
        D_L01_001DCF00 = (D_L01_001DCF00 + 1) % 44;
        spark_pos.y = ((vu0_v4 *)(moby + 0x10))->y + D_L01_002AF410[D_L01_001DCF00] * 0.1f * vars->scale;
        D_L01_001DCF00 = (D_L01_001DCF00 + 1) % 44;
        spark_pos.z = ((vu0_v4 *)(moby + 0x10))->z + D_L01_002AF410[D_L01_001DCF00] * 0.1f * vars->scale;
        a = func_003824E0(0.75f, 1.5f) * vars->scale;
        b = func_003824E0(9.0f, 12.0f) * vars->scale;
        c = func_0038DAB8(camera_yaw, func_L01_00443A18(0.0f, 1.3962634f));
        b *= 0.020000001f;
        spark_velocity.x = func_0038D098(c) * b;
        spark_velocity.y = func_0038D0B0(c) * b;
        spark_velocity.z = 0.0f;
        b = func_003824E0(0.0f, 12.0f) * vars->scale;
        spark_velocity.z = b * 0.020000001f;
        vec_add_ba(&spark_velocity, &spark_velocity, drift);
        func_L01_004713C8(&spark_pos, &spark_velocity, (func_00382498(30, 50) * 5 + 2) / 6, vars->w50, n, 0x7F,
                          0x7F, a * 210000.0f, vars->scale * 0.01f * 210000.0f, 0.00584f, 5);
    }
    for (t = 0; t < vars->n28; t++) {
        s32 n;

        n = func_L01_00443A18(2.0f, 5.0f);
        D_L01_001DCF00 = (D_L01_001DCF00 + 1) % 44;
        spark_pos.x = ((vu0_v4 *)(moby + 0x10))->x + D_L01_002AF410[D_L01_001DCF00] * 0.1f * vars->scale;
        D_L01_001DCF00 = (D_L01_001DCF00 + 1) % 44;
        spark_pos.y = ((vu0_v4 *)(moby + 0x10))->y + D_L01_002AF410[D_L01_001DCF00] * 0.1f * vars->scale;
        D_L01_001DCF00 = (D_L01_001DCF00 + 1) % 44;
        spark_pos.z = ((vu0_v4 *)(moby + 0x10))->z + D_L01_002AF410[D_L01_001DCF00] * 0.1f * vars->scale;
        a = func_003824E0(0.6f, 1.0f) * vars->scale;
        b = func_003824E0(9.0f, 12.0f) * vars->scale;
        c = func_0038DAB8(camera_yaw, func_L01_00443A18(0.0f, 1.3962634f));
        b *= 0.020000001f;
        spark_velocity.x = func_0038D098(c) * b;
        spark_velocity.y = func_0038D0B0(c) * b;
        spark_velocity.z = 0.0f;
        b = func_003824E0(0.0f, 12.0f) * vars->scale;
        spark_velocity.z = b * 0.020000001f;
        vec_add_ba(&spark_velocity, &spark_velocity, drift);
        func_L01_004713C8(&spark_pos, &spark_velocity, (func_00382498(30, 50) * 5 + 2) / 6, vars->w54, n, 0x7F,
                          0x7F, a * 210000.0f, vars->scale * 2100.0f, 0.00584f, 3);
    }
    if (vars->h1C != 0) {
        s32 color;
        s32 c1;
        s32 c2;
        s32 c3;
        *(vu0_q *)&spark_velocity = 0;
        spark_velocity.z = vars->scale * 8.0f * 0.020000001f;
        *(vu0_q *)&spark_pos = *(vu0_q *)&spark_velocity;
        vec_add_ba(&spark_pos, &spark_pos, drift);
        color = vars->w5C;
        c2 = color >> 16;
        c1 = color >> 8;
        c3 = color >> 24;
        func_L01_002F9578(vars->scale * 3.5f, moby, moby + 0x10, &spark_pos, 0xD, color & 0xFF, c1 & 0xFF, c2 & 0xFF, c3 & 0xFF);
    }
    if (0.0f < light_size) {
        spark_pos = *(vu0_v4 *)(moby + 0x10);
        spark_pos.w = vars->scale * 3.0f;
        if (func_L01_00459590(&spark_pos, 0, 96.0f) > 0) {
            T_00331230 *p = (T_00331230 *)D_L01_002AF3C0;
            p->v20.y = light_size;
            p->v20.z = light_size;
            p->v20.x = light_size;
            func_L01_003006C0((u8 *)p, moby + 0x10, 0, 0);
        }
    }
    if (0.0f < vars->f6C) {
        func_L01_00331D28_00331230(moby, vars->f6C);
    }
}
/* localdecomp:end func_L01_00331230 */

/* localdecomp:start func_L01_00331D28 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_331D28;
typedef struct { V4_331D28 v; void *f10; s32 f14; u8 f18, f19; u16 f1A; f32 f1C; s32 f20; } S_331D28;
typedef struct { u8 p0[0x64]; s32 f64; f32 f68; } E_331D28;
typedef struct { u8 p0[0x10]; u8 f10[0x58]; E_331D28 *f68; u8 p6C[0xAA - 0x6C]; u16 fAA; } O_331D28;
extern u8 D_L01_001D66B0;
extern void func_0038CF68(void *, void *, f32);
extern void func_003D4D00(void *, s32, s32, void *, f32);
/* Damages the mobys within the explosion's radius (pvars +0x68) by the given amount. */
void func_L01_00331D28(O_331D28 *moby, f32 damage) {
    S_331D28 info;
    E_331D28 *vars;
    vars = moby->f68;
    info.f10 = moby;
    info.f14 = vars->f64;
    info.f1C = damage;
    info.f20 = 1;
    info.v = *(V4_331D28 *)&D_L01_001D66B0;
    func_0038CF68(&info, &info, 1.0f);
    info.v.w = 5627.9248046875f;
    { u8 b = 2; info.f18 = 3; info.f19 = b; }
    info.f1A = moby->fAA;
    func_003D4D00(moby->f10, 0, 0, &info, vars->f68);
}

/* localdecomp:end func_L01_00331D28 */

/* localdecomp:start func_L01_00331DD0 */
#include "vu0.h"
typedef struct { f32 inner, outer, brightness; u8 p0C[4]; s16 frame, duration, alpha, p16, ring, flash, p1C, beam; } State_00331DD0;
typedef struct { vu0_v4 pos; u8 pad10[0x1D0 - 0x10]; vu0_v4 v1D0; u8 pad1E0[0x460 - 0x1E0]; } C_00332160;
extern s16 D_L01_001CFEC0[];
extern s32 D_L01_001D52F0;
extern C_00332160 D_L01_001E2A40[];
extern void func_003A9440(long, long);
extern void func_0038AF30(s32, s32, s32, s32, unsigned long);
extern void func_L01_00332160(vu0_v4 *, s32, f32, f32, f32, f32, f32, s32);
extern void func_003C5180(void *, void *, s32);
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback of an explosion: a full-screen flash in the first two frames, a
   screen-distorting ring in the first ten frames, and a flare quad in front of the camera, each
   only if the explosion asks for it. */
void func_L01_00331DD0(u8 *moby) {
    u8 packet[0x90] __attribute__((aligned(16)));
    vu0_v4 gravity_up, from_camera, rotated, center, side, up, temp;
    State_00331DD0 *vars = *(State_00331DD0 **)(moby + 0x68);
    f32 scale;
    u32 color;
    if (vars->flash != 0 && vars->duration - vars->frame < 2) {
        if (vars->alpha != 0) {
            func_003A9440(0x42, 0x48);
            func_0038AF30(0, D_L01_001CFEC0[0xA9], 0, D_L01_001CFEC0[0xA8], (s32)0x80808080);
        }
    }
    if (vars->ring != 0) {
        s32 remaining = vars->duration - vars->frame;
        if (remaining < 10) {
            func_L01_00332160((vu0_v4 *)(moby + 0x10), 0x3B,
                vars->inner + (vars->outer - vars->inner) * ((f32)remaining / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((u16)(vars->frame - 46) < 4) {
            func_L01_00332160((vu0_v4 *)(moby + 0x10), 0x3B,
                vars->inner + (vars->outer - vars->inner) * ((f32)(vars->frame - 45) / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
    if (vars->beam != 0 && vars->alpha != 0) {
        func_003C5180(moby + 0x10, &gravity_up, 1);
        scale = (f32)vars->alpha * vars->brightness;
        func_003D93B0(packet, 11, 4, 128);
        color = ((s32)(scale * 255.0f) << 24) | 0xFFFFFF;
        *(u32 *)(packet + 0x40) = *(u32 *)(packet + 0x44) = *(u32 *)(packet + 0x48) = *(u32 *)(packet + 0x4C) = color;
        *(f32 *)(packet + 0x50) = 0.0f;
        *(f32 *)(packet + 0x54) = 0.0f;
        *(f32 *)(packet + 0x58) = 0.0f;
        *(f32 *)(packet + 0x5C) = 1.0f;
        *(f32 *)(packet + 0x60) = 1.0f;
        *(f32 *)(packet + 0x64) = 0.0f;
        *(f32 *)(packet + 0x68) = 1.0f;
        *(f32 *)(packet + 0x6C) = 1.0f;
        vec_sub_ab(&from_camera, moby + 0x10, &D_L01_001E2A40[D_L01_001D52F0].pos);
        func_0038CF68(&rotated, &from_camera, 0.1f);
        vec_add_ba(&center, &D_L01_001E2A40[D_L01_001D52F0].pos, &rotated);
        func_0038CE90(&side, &from_camera, &gravity_up);
        func_0038CF68(&side, &side, 0.075f);
        func_0038CE90(&up, &side, &from_camera);
        func_0038CF68(&up, &up, 0.075f);
        vec_add_ba(&temp, &center, &up);
        vec_add_ab(packet + 0x00, &temp, &side);
        vec_sub_ab(packet + 0x10, &temp, &side);
        vec_sub_ab(&temp, &center, &up);
        vec_add_ba(packet + 0x20, &temp, &side);
        vec_sub_ab(packet + 0x30, &temp, &side);
        func_003D2DA0(packet, 0, 0);
    }
}
/* localdecomp:end func_L01_00331DD0 */

/* localdecomp:start func_L01_00332160 */
typedef struct { f32 x, y; } P2_00332160;
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    P2_00332160 uv[4];
    u8 pad70[0x18];
    unsigned long tag;
} G_00332160;
extern vu0_v4 D_L01_001D7C50[];
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003A9440(long, long);
extern void func_003D2DA0(void *, void *, s32);
extern void func_00389478(void *, f32 *, f32 *);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);

/* Draws a camera-facing quad textured with what is behind it on screen, which distorts the view.
   The floats give its size, shift towards the camera, roll and random texture jitter; the flag
   samples from 0.8 of the quad's area around its center. */
void func_L01_00332160(vu0_v4 *point, s32 texture, f32 size, f32 camera_shift, f32 roll, f32 f15, f32 jitter, s32 shrink)
{
    G_00332160 quad;
    vu0_v4 to_camera, right, up, center, vD0, vE0, vF0;
    s32 i, j, k, m;
    char buf[16];
    C_00332160 *camera;

    func_003D93B0(&quad, texture, 1, 0x80);
    quad.tag = 0x800000004AUL;
    quad.col[3] = 0x80808080;
    quad.col[2] = 0x80808080;
    quad.col[1] = 0x80808080;
    quad.col[0] = 0x80808080;
    quad.uv[0].x = 0; quad.uv[0].y = 0;
    quad.uv[1].x = 0; quad.uv[1].y = 1.0f;
    quad.uv[2].x = 1.0f; quad.uv[2].y = 0;
    quad.uv[3].x = 1.0f; quad.uv[3].y = 1.0f;
    center = *point;
    vec_sub_ab(&to_camera, &D_L01_001E2A40[D_L01_001D52F0].pos, &center);
    func_0038CF68(&to_camera, &to_camera, 1.0f);
    camera = (C_00332160 *)&D_L01_001E2A40[D_L01_001D52F0];
    func_0038CE90(&right, &to_camera, &camera->v1D0);
    func_0038CF68(&right, &right, 1.0f);
    func_0038CE90(&up, &right, &to_camera);
    if (roll != 0.0f) {
        *(vu0_q *)&vD0 = 0;
        vD0.x = roll;
        func_0038D308(&vE0, &vD0);
        func_0038D5F0(&to_camera, &to_camera, &vE0);
    }
    func_0038CE20(&vD0, &to_camera, camera_shift);
    vec_add_ab(&center, &center, &vD0);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&quad.pos[i], &D_L01_001D7C50[i], size);
        func_0038D028(&quad.pos[i], &quad.pos[i], &to_camera);
    }
    func_003A9440(0x47, 0x31001);
    func_003D2DA0(&quad, 0, 0);
    if (shrink) {
        vE0 = quad.pos[0];
        for (j = 1; j < 4; j++) {
            vec_add_ba(&vE0, &vE0, &quad.pos[j]);
        }
        func_0038CE20(&vE0, &vE0, 0.25f);
        for (k = 0; k < 4; k++) {
            vec_sub_ba(&vF0, &quad.pos[k], &vE0);
            func_0038CE20(&vF0, &vF0, 0.8f);
            vec_add_ab(&vF0, &vE0, &vF0);
            func_00389478(&vF0, &quad.uv[k].x, &quad.uv[k].y);
            if (0.0f < jitter && func_00382468(1) == 0) {
                f32 n = -jitter;
                quad.uv[k].x += func_003824E0(n, jitter);
                quad.uv[k].y += func_003824E0(n, jitter);
            }
            if (quad.uv[k].x > 1.0f) quad.uv[k].x = 1.0f; else if (quad.uv[k].x < 0.0f) quad.uv[k].x = 0.0f;
            if (quad.uv[k].y > 1.0f) quad.uv[k].y = 1.0f; else if (quad.uv[k].y < 0.0f) quad.uv[k].y = 0.0f;
        }
    } else {
        for (m = 0; m < 4; m++) {
            func_00389478(&quad.pos[m], &quad.uv[m].x, &quad.uv[m].y);
            if (func_00382468(1) == 0) {
                f32 n = -jitter;
                quad.uv[m].x += func_003824E0(n, jitter);
                quad.uv[m].y += func_003824E0(n, jitter);
            }
            if (quad.uv[m].x > 1.0f) quad.uv[m].x = 1.0f; else if (quad.uv[m].x < 0.0f) quad.uv[m].x = 0.0f;
            if (quad.uv[m].y > 1.0f) quad.uv[m].y = 1.0f; else if (quad.uv[m].y < 0.0f) quad.uv[m].y = 0.0f;
        }
    }
    func_003D93B0(&quad, -1, 1, 0x80);
    quad.tag = 0x8000000054UL;
    func_003A9440(0x47, 0x53001);
    func_003D2DA0(&quad, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00332160 */
