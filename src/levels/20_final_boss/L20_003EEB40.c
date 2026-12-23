#include "common.h"

/* declared by functions of L20_003EE688.c, which this file was cut from */
extern void func_003C2880(void *);

/* localdecomp:start func_L20_003EEB40 */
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
extern C_003EEB40 D_L20_001E2E80[];
extern u8 D_L20_001E9BE0[];
extern f32 D_L20_002C51D0[];
extern u8 D_L20_00220258[];
extern s32 D_L20_001DF338;
__asm__(".extern D_L20_001DF338, 4");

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
extern void func_L01_00404A10(void *, void *);
extern void func_L20_003F0088(u8 *);
extern void func_003C2880(void *);

/* Update of the boss explosion: rides its carrier, spawns further glare, smoke, debris and
   sprite bursts at set values of its countdown, registers the draw callback and removes the moby
   when the countdown ends. */
void func_L20_003EEB40(u8 *moby) {
    vu0_v4 carry_delta;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    vu0_v4 v4;
    vu0_v4 v5;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 camera_yaw;
    f32 a;
    f32 b;

    if (*(s32 *)(pvars + 0x38) != 0) {
        func_L01_0044C638(moby, *(s32 *)(pvars + 0x38), moby + 0x10, moby + 0xF0, moby + 0x10, moby + 0xF0);
    }
    if (func_0038CB00(pvars + 0x10) == 0) {
        camera_yaw = func_0038D160(D_L20_001E2E80[D_001D52F0].pos.x - ((vu0_v4 *)(moby + 0x10))->x,
                            D_L20_001E2E80[D_001D52F0].pos.y - ((vu0_v4 *)(moby + 0x10))->y);
        qzero(&carry_delta);
        if (*(s32 *)(pvars + 0x38) != 0) {
            func_L01_0044C870(moby, *(s32 *)(pvars + 0x38), moby + 0x10, &carry_delta);
        }
        /* The counter values tested below are above the 50 that func_L20_003EE6E8 sets, so these
           bursts probably never fire; they look like 60 Hz frame numbers. */
        if (*(s16 *)(pvars + 0x10) == 0x3A) {
            s32 i;
            for (i = 0; i < *(s16 *)(pvars + 0x32); i++) {
                func_00382580(&v1, *(f32 *)(pvars + 0xC) * 0.3f, *(f32 *)(pvars + 0xC) * 0.40000004f);
                vec_add_ab(&v1, &v1, &carry_delta);
                func_L01_00470668(moby + 0x10, &v1, (func_00382498(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
            }
        }
        if (*(s16 *)(pvars + 0x10) == 0x39) {
            s32 i;
            s32 k;
            s32 spin_sign = 1;
            for (i = 0; i < *(s32 *)(pvars + 0x2C); i++) {
                Q_003EEB40 *q;
                spin_sign = -spin_sign;
                k = (D_L20_001DF338 + 1) % 44;
                v1.x = ((vu0_v4 *)(moby + 0x10))->x + D_L20_002C51D0[k] * *(f32 *)(pvars + 0xC);
                D_L20_001DF338 = k;
                k = (D_L20_001DF338 + 1) % 44;
                v1.y = ((vu0_v4 *)(moby + 0x10))->y + D_L20_002C51D0[k] * *(f32 *)(pvars + 0xC);
                D_L20_001DF338 = k;
                k = (D_L20_001DF338 + 1) % 44;
                v1.z = ((vu0_v4 *)(moby + 0x10))->z + D_L20_002C51D0[k] * *(f32 *)(pvars + 0xC);
                D_L20_001DF338 = k;
                a = func_003824E0(0.020000001f, 0.040000003f) * *(f32 *)(pvars + 0xC);
                b = func_L01_00443A18(0.0f, 1.3962634f);
                func_00382760(&v2, a, func_0038DAB8(camera_yaw, func_L01_00443A18(0.0f, 1.5707964f)), b);
                vec_add_ab(&v2, &v2, &carry_delta);
                q = func_L01_004669B0(&v1, 0.0f, 1.0f, 1.01f, *(f32 *)(pvars + 0xC) * 1.5f * 210000.0f, spin_sign, &v2,
                                      *(s32 *)(pvars + 0x58), 0);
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
        if (*(s16 *)(pvars + 0x10) == 0x38) {
            s32 i;
            for (i = 0; i < *(s16 *)(pvars + 0x30); i++) {
                a = func_003824E0(0.43633232f, 0.7853982f);
                b = func_00382538();
                func_00382760(&v1, func_003824E0(10.0f, 20.0f) * 0.020000001f * *(f32 *)(pvars + 0xC), b, a);
                vec_add_ab(&v1, &v1, &carry_delta);
                func_L01_002FB660(moby + 0x10, &v1, func_00382498(100, 125), 2, 0, 1);
            }
        }
        if (*(s16 *)(pvars + 0x10) == 0x37 && *(s16 *)(pvars + 0x3C) != 0) {
            u8 *g;
            s32 i;
            a = func_00382538();
            func_00382580(&v1, 1.0f, 1.0f);
            vec_sub_ba(&v2, &D_L20_001E2E80[D_001D52F0].pos, moby + 0x10);
            func_0038CE90(&v3, &v2, &v1);
            func_0038CF68(&v3, &v3, 1.0f);
            g = D_L20_00220258;
            for (i = 0; i < 100; i++) {
                s32 n;
                u8 *e;
                n = func_L01_00443A18(2.0f, 5.0f);
                func_0038D890(&v4, &v3, &v1, a);
                func_0038CF68(&v4, &v4, *(f32 *)(pvars + 0xC) * 0.3f);
                e = func_L01_004713C8(moby + 0x10, &v4, (func_00382498(0x14, 0x1B) * 5 + 2) / 6,
                                      *(s32 *)(pvars + 0x60), n, 0x4F, 0, *(f32 *)(pvars + 0xC) * 231000.0f,
                                              *(f32 *)(pvars + 0xC) * 252000.02f, 0.0f, 1);
                if (e != 0) {
                    e[2] = **(u8 **)(g + 0x170);
                }
                a = func_0038DAB8(a, 0.06346652f);
            }
        }
        if (*(s16 *)(pvars + 0x10) == 0x36 && *(s16 *)(pvars + 0x16) != 0) {
            a = func_00382538();
            if (func_L01_003FB640(moby + 0x10, 1.0f, 0x14, (u8 *)D_001A71A0) != 0) {
                v1 = *(vu0_v4 *)(D_L20_001E9BE0 + 0x20);
                v2 = *(vu0_v4 *)D_L20_001E9BE0;
            } else {
                func_00382580(&v1, 1.0f, 1.0f);
                v2 = *(vu0_v4 *)(moby + 0x10);
            }
            func_0038CF68(&v1, &v1, 0.05f);
            vec_add_ba(&v2, &v2, &v1);
            func_0038CF68(&v1, &v1, 1.0f);
            vec_sub_ba(&v3, &D_L20_001E2E80[D_001D52F0].pos, moby + 0x10);
            func_0038CE90(&v4, &v3, &v1);
            func_0038CF68(&v4, &v4, 1.0f);
            if (*(s16 *)(pvars + 0x36) != 0) {
                u8 *g = D_L20_00220258;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    u8 *e;
                    n = func_L01_00443A18(2.0f, 5.0f);
                    func_0038D890(&v5, &v4, &v1, a);
                    func_0038CF68(&v5, &v5, func_003824E0(5.0f, 9.0f) * 0.020000001f * *(f32 *)(pvars + 0xC));
                    if (i % 3 == 0) {
                        e = func_L01_004713C8(&v2, &v5, (func_00382498(0x14, 0x1B) * 5 + 2) / 6,
                                              *(s32 *)(pvars + 0x60), n, 0x4F, 0, *(f32 *)(pvars + 0xC) * 231000.0f,
                                              *(f32 *)(pvars + 0xC) * 252000.02f, 0.0f, 1);
                        if (e != 0) {
                            e[2] = **(u8 **)(g + 0x170);
                        }
                    }
                    a = func_0038DAB8(a, 0.06346652f);
                }
            } else {
                u8 *g = D_L20_00220258;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    u8 *e;
                    n = func_L01_00443A18(2.0f, 5.0f);
                    func_0038D890(&v5, &v4, &v1, a);
                    func_0038CF68(&v5, &v5, *(f32 *)(pvars + 0xC) * 0.3f);
                    e = func_L01_004713C8(&v2, &v5, (func_00382498(0x14, 0x1B) * 5 + 2) / 6,
                                          *(s32 *)(pvars + 0x60), n, 0x4F, 0, *(f32 *)(pvars + 0xC) * 231000.0f,
                                              *(f32 *)(pvars + 0xC) * 252000.02f, 0.0f, 1);
                    if (e != 0) {
                        e[2] = **(u8 **)(g + 0x170);
                    }
                    a = func_0038DAB8(a, 0.06346652f);
                }
            }
        }
        func_0038CB00(pvars + 0x14);
        func_L01_00404A10(func_L20_003F0088, moby);
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L20_003EEB40 */

/* localdecomp:start func_L20_003EF550 */
#include "vu0.h"

__asm__(".extern D_L20_001DF338, 4");
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L01_00459590(void *, s32, f32);
extern void func_L01_003006C0(u8 *, u8 *, s32, s32);
extern void func_L20_003EFFE0(u8 *, f32);
extern u8 D_L20_002C5180[];

typedef struct {
    u8 pad0[0xC];
    f32 scale;
    u8 pad10[0x20 - 0x10];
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
    u8 pad58[0x6C - 0x58];
    f32 f6C;
} S_003EF550;

typedef struct {
    u8 pad0[0x20];
    vu0_v4 v20;
} T_003EF550;

/* The explosion's first burst: flame particles at the center, then the fire, smoke and spark
   sprites counted in the pvars, an effect of size `effect_scale` if it is in view, and area
   damage if the damage is above 0. */
void func_L20_003EF550(u8 *moby, void *up, vu0_v4 *base_velocity, f32 effect_scale) {
    vu0_v4 position;
    vu0_v4 velocity;
    S_003EF550 *pvars = *(S_003EF550 **)(moby + 0x68);
    u8 *particle;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 t;
    f32 camera_yaw;
    f32 size;
    f32 speed;
    f32 yaw;
    f32 sx;
    f32 sy;

    sx = pvars->scale * 3.0f * 210000.0f;
    sy = pvars->scale * 4.5f * 210000.0f;
    particle = func_L01_0046FB40(moby + 0x10, base_velocity, 0x19, pvars->w40, 0, 0x64, 0,
                          sx, sy, 0, 0.0f);
    if (particle != 0) {
        particle[2] = **(u8 **)(D_L20_00220258 + 0x170);
    }
    particle = func_L01_0046FB40(moby + 0x10, base_velocity, 0x19, pvars->w44, 0, 0x64, 0,
                          sx, sy, 0, 0.0f);
    if (particle != 0) {
        particle[3] = 0x44;
        particle[2] = **(u8 **)(D_L20_00220258 + 0x170);
    }
    for (i = 0; i < 2; i++) {
        u8 *g = D_L20_00220258;
        particle = func_L01_0046FB40(moby + 0x10, base_velocity, 0x19, pvars->w40, 0, 0x7F, 0,
                              sx, sy, 0, 0.0f);
        if (particle != 0) {
            particle[2] = (*(u8 **)(g + 0x170))[5];
        }
    }
    for (j = 0; j < 2; j++) {
        u8 *g = D_L20_00220258;
        particle = func_L01_0046FB40(moby + 0x10, base_velocity, 0x19, pvars->w40, 0, 0x7F, 0,
                              sx, sy, 0, 0.0f);
        if (particle != 0) {
            particle[2] = (*(u8 **)(g + 0x170))[6];
        }
    }
    camera_yaw = func_0038D160(D_L20_001E2E80[D_001D52F0].pos.x - ((vu0_v4 *)(moby + 0x10))->x,
                        D_L20_001E2E80[D_001D52F0].pos.y - ((vu0_v4 *)(moby + 0x10))->y);
    for (k = 0; k < pvars->n20; k++) {
        s32 n;
        u8 *q;

        n = func_L01_00443A18(2.0f, 5.0f);
        D_L20_001DF338 = (D_L20_001DF338 + 1) % 44;
        position.x = ((vu0_v4 *)(moby + 0x10))->x + D_L20_002C51D0[D_L20_001DF338] * 0.1f * pvars->scale;
        D_L20_001DF338 = (D_L20_001DF338 + 1) % 44;
        position.y = ((vu0_v4 *)(moby + 0x10))->y + D_L20_002C51D0[D_L20_001DF338] * 0.1f * pvars->scale;
        D_L20_001DF338 = (D_L20_001DF338 + 1) % 44;
        position.z = ((vu0_v4 *)(moby + 0x10))->z + D_L20_002C51D0[D_L20_001DF338] * 0.1f * pvars->scale;
        size = func_003824E0(0.6f, 1.0f) * pvars->scale;
        speed = func_003824E0(9.0f, 12.0f) * pvars->scale;
        yaw = func_0038DAB8(camera_yaw, func_L01_00443A18(0.0f, 1.3962634f));
        speed *= 0.020000001f;
        velocity.x = func_0038D098(yaw) * speed;
        velocity.y = func_0038D0B0(yaw) * speed;
        velocity.z = 0.0f;
        speed = func_003824E0(0.0f, 12.0f) * pvars->scale;
        velocity.z = speed * 0.020000001f;
        vec_add_ba(&velocity, &velocity, base_velocity);
        q = func_L01_004713C8(&position, &velocity, (func_00382498(30, 50) * 5 + 2) / 6, pvars->w48, n, 0x7F,
                              0x7F, size * 210000.0f, pvars->scale * 0.01f * 210000.0f, 0.00584f, 1);
        if (q != 0) {
            u8 *g = D_L20_00220258;
            q[3] = 0x44;
            q[2] = **(u8 **)(g + 0xD4);
        }
        n *= -2;
        q = func_L01_004713C8(&position, &velocity, (func_00382498(30, 50) * 5 + 2) / 6, pvars->w4C, n, 0x30,
                              0x30, size * 6.0f * 210000.0f, pvars->scale * 0.02f * 210000.0f, 0.00584f, 0);
        if (q != 0) {
            u8 *g = D_L20_00220258;
            q[3] = 0x44;
            q[2] = **(u8 **)(g + 0xD4);
        }
    }
    for (m = 0; m < pvars->n24; m++) {
        s32 n;

        n = func_L01_00443A18(2.0f, 5.0f);
        D_L20_001DF338 = (D_L20_001DF338 + 1) % 44;
        position.x = ((vu0_v4 *)(moby + 0x10))->x + D_L20_002C51D0[D_L20_001DF338] * 0.1f * pvars->scale;
        D_L20_001DF338 = (D_L20_001DF338 + 1) % 44;
        position.y = ((vu0_v4 *)(moby + 0x10))->y + D_L20_002C51D0[D_L20_001DF338] * 0.1f * pvars->scale;
        D_L20_001DF338 = (D_L20_001DF338 + 1) % 44;
        position.z = ((vu0_v4 *)(moby + 0x10))->z + D_L20_002C51D0[D_L20_001DF338] * 0.1f * pvars->scale;
        size = func_003824E0(0.75f, 1.5f) * pvars->scale;
        speed = func_003824E0(9.0f, 12.0f) * pvars->scale;
        yaw = func_0038DAB8(camera_yaw, func_L01_00443A18(0.0f, 1.3962634f));
        speed *= 0.020000001f;
        velocity.x = func_0038D098(yaw) * speed;
        velocity.y = func_0038D0B0(yaw) * speed;
        velocity.z = 0.0f;
        speed = func_003824E0(0.0f, 12.0f) * pvars->scale;
        velocity.z = speed * 0.020000001f;
        vec_add_ba(&velocity, &velocity, base_velocity);
        func_L01_004713C8(&position, &velocity, (func_00382498(30, 50) * 5 + 2) / 6, pvars->w50, n, 0x7F,
                          0x7F, size * 210000.0f, pvars->scale * 0.01f * 210000.0f, 0.00584f, 5);
    }
    for (t = 0; t < pvars->n28; t++) {
        s32 n;

        n = func_L01_00443A18(2.0f, 5.0f);
        D_L20_001DF338 = (D_L20_001DF338 + 1) % 44;
        position.x = ((vu0_v4 *)(moby + 0x10))->x + D_L20_002C51D0[D_L20_001DF338] * 0.1f * pvars->scale;
        D_L20_001DF338 = (D_L20_001DF338 + 1) % 44;
        position.y = ((vu0_v4 *)(moby + 0x10))->y + D_L20_002C51D0[D_L20_001DF338] * 0.1f * pvars->scale;
        D_L20_001DF338 = (D_L20_001DF338 + 1) % 44;
        position.z = ((vu0_v4 *)(moby + 0x10))->z + D_L20_002C51D0[D_L20_001DF338] * 0.1f * pvars->scale;
        size = func_003824E0(0.6f, 1.0f) * pvars->scale;
        speed = func_003824E0(9.0f, 12.0f) * pvars->scale;
        yaw = func_0038DAB8(camera_yaw, func_L01_00443A18(0.0f, 1.3962634f));
        speed *= 0.020000001f;
        velocity.x = func_0038D098(yaw) * speed;
        velocity.y = func_0038D0B0(yaw) * speed;
        velocity.z = 0.0f;
        speed = func_003824E0(0.0f, 12.0f) * pvars->scale;
        velocity.z = speed * 0.020000001f;
        vec_add_ba(&velocity, &velocity, base_velocity);
        func_L01_004713C8(&position, &velocity, (func_00382498(30, 50) * 5 + 2) / 6, pvars->w54, n, 0x7F,
                          0x7F, size * 210000.0f, pvars->scale * 2100.0f, 0.00584f, 3);
    }
    if (0.0f < effect_scale) {
        position = *(vu0_v4 *)(moby + 0x10);
        position.w = pvars->scale * 3.0f;
        if (func_L01_00459590(&position, 0, 96.0f) > 0) {
            T_003EF550 *p = (T_003EF550 *)D_L20_002C5180;
            p->v20.y = effect_scale;
            p->v20.z = effect_scale;
            p->v20.x = effect_scale;
            func_L01_003006C0((u8 *)p, moby + 0x10, 0, 0);
        }
    }
    if (0.0f < pvars->f6C) {
        func_L20_003EFFE0(moby, pvars->f6C);
    }
}
/* localdecomp:end func_L20_003EF550 */

/* localdecomp:start func_L20_003EFFE0 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
    u8 *obj;
    s32 f14;
    u8 b18, b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
} Q_003EFFE0;

extern u128_t D_L20_001D66B0_003EFFE0 __attribute__((section(".sdata")));
extern void func_0038CF68(void *, void *, f32);
extern void func_003D4D00(void *, s32, void *, void *, f32);

/* Damages what is within the explosion's damage radius (pvars +0x68) with the given damage and
   the flags at pvars +0x64. */
void func_L20_003EFFE0(u8 *moby, f32 damage) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    Q_003EFFE0 damage_info;

    damage_info.obj = moby;
    damage_info.f14 = *(s32 *)(pvars + 0x64);
    damage_info.f1C = damage;
    damage_info.w20 = 1;
    *(u128_t *)&damage_info = D_L20_001D66B0_003EFFE0;
    func_0038CF68(&damage_info, &damage_info, 1.0f);
    {
    s32 mode = 2;
    damage_info.w = 5627.9248046875f;
    damage_info.b18 = 3;
    damage_info.b19 = mode;
    }
    damage_info.h1A = *(u16 *)(moby + 0xAA);
    func_003D4D00(moby + 0x10, 0, 0, &damage_info, *(f32 *)(pvars + 0x68));
}
/* localdecomp:end func_L20_003EFFE0 */

/* localdecomp:start func_L20_003F0088 */
typedef struct { f32 inner, outer, brightness; u8 p0C[4]; s16 frame, duration, alpha, p16, ring, flash, p1C, glow; } State_003F0088;
extern s16 D_L01_001CFEC0[];
extern void func_003A9440(long, long);
extern void func_0038AF30(s32, s32, s32, s32, unsigned long);
extern void func_L20_003F0418_003F0088(vu0_v4 *, s32, f32, f32, f32, f32, f32, s32);
extern void func_003C5180(void *, void *, s32);
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_003D2DA0(void *, s32, s32);

/* Draw callback of the boss explosion: a full-screen flash, a warping shock ring and a fading
   glow quad facing the camera, each as enabled in the pvars. */
void func_L20_003F0088(u8 *moby) {
    u8 quad[0x90] __attribute__((aligned(16)));
    vu0_v4 level_up, from_camera, near_offset, center, side, up, temp;
    State_003F0088 *pvars = *(State_003F0088 **)(moby + 0x68);
    f32 scale;
    u32 color;
    if (pvars->flash != 0 && pvars->duration - pvars->frame < 2) {
        if (pvars->alpha != 0) {
            func_003A9440(0x42, 0x48);
            func_0038AF30(0, D_L01_001CFEC0[0xA9], 0, D_L01_001CFEC0[0xA8], (s32)0x80808080);
        }
    }
    if (pvars->ring != 0) {
        s32 remaining = pvars->duration - pvars->frame;
        if (remaining < 10) {
            func_L20_003F0418_003F0088((vu0_v4 *)(moby + 0x10), 0x3B,
                pvars->inner + (pvars->outer - pvars->inner) * ((f32)remaining / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((u16)(pvars->frame - 46) < 4) {
            func_L20_003F0418_003F0088((vu0_v4 *)(moby + 0x10), 0x3B,
                pvars->inner + (pvars->outer - pvars->inner) * ((f32)(pvars->frame - 45) / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
    if (pvars->glow != 0 && pvars->alpha != 0) {
        func_003C5180(moby + 0x10, &level_up, 1);
        scale = (f32)pvars->alpha * pvars->brightness;
        func_003D93B0(quad, 11, 4, 128);
        color = ((s32)(scale * 255.0f) << 24) | 0xFFFFFF;
        *(u32 *)(quad + 0x40) = *(u32 *)(quad + 0x44) = *(u32 *)(quad + 0x48) = *(u32 *)(quad + 0x4C) = color;
        *(f32 *)(quad + 0x50) = 0.0f;
        *(f32 *)(quad + 0x54) = 0.0f;
        *(f32 *)(quad + 0x58) = 0.0f;
        *(f32 *)(quad + 0x5C) = 1.0f;
        *(f32 *)(quad + 0x60) = 1.0f;
        *(f32 *)(quad + 0x64) = 0.0f;
        *(f32 *)(quad + 0x68) = 1.0f;
        *(f32 *)(quad + 0x6C) = 1.0f;
        vec_sub_ab(&from_camera, moby + 0x10, &D_L20_001E2E80[D_001D52F0].pos);
        func_0038CF68(&near_offset, &from_camera, 0.1f);
        vec_add_ba(&center, &D_L20_001E2E80[D_001D52F0].pos, &near_offset);
        func_0038CE90(&side, &from_camera, &level_up);
        func_0038CF68(&side, &side, 0.075f);
        func_0038CE90(&up, &side, &from_camera);
        func_0038CF68(&up, &up, 0.075f);
        vec_add_ba(&temp, &center, &up);
        vec_add_ab(quad + 0x00, &temp, &side);
        vec_sub_ab(quad + 0x10, &temp, &side);
        vec_sub_ab(&temp, &center, &up);
        vec_add_ba(quad + 0x20, &temp, &side);
        vec_sub_ab(quad + 0x30, &temp, &side);
        func_003D2DA0(quad, 0, 0);
    }
}
/* localdecomp:end func_L20_003F0088 */

/* localdecomp:start func_L20_003F0418 */
#include "vu0.h"
typedef struct { f32 x, y; } P2_3F0418;
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    P2_3F0418 uv[4];
    u8 pad70[0x18];
    unsigned long tag;
} G_3F0418;
typedef struct { vu0_v4 pos; u8 pad10[0x1D0 - 0x10]; vu0_v4 v1D0; u8 pad1E0[0x460 - 0x1E0]; } C_3F0418;
extern s32 D_001D52F0;
extern vu0_v4 D_L20_001D7C50[];
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003A9440(long, long);
extern void func_003D2DA0(void *, s32, s32);
extern void func_00389478(void *, f32 *, f32 *);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);

/* Draws a camera-facing quad of the given size at a world point, moved `toward_camera` units and
   rolled by `roll`, then draws it again textured with the screen behind it, which warps the
   view. With `magnify` the screen is sampled from 80% of the way out from the center; `jitter`
   randomly shifts the sample points. */
void func_L20_003F0418(vu0_v4 *position, s32 texture, s32 magnify, f32 size, f32 toward_camera, f32 roll, f32 f15, f32 jitter)
{
    G_3F0418 quad;
    vu0_v4 axis_forward, axis_side, axis_up, center, offset, vE0, corner;
    s32 i, j, k, m;
    char buf[16];
    C_3F0418 *camera;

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
    center = *position;
    vec_sub_ab(&axis_forward, &D_L20_001E2E80[D_001D52F0].pos, &center);
    func_0038CF68(&axis_forward, &axis_forward, 1.0f);
    camera = (C_3F0418 *)&D_L20_001E2E80[D_001D52F0];
    func_0038CE90(&axis_side, &axis_forward, &camera->v1D0);
    func_0038CF68(&axis_side, &axis_side, 1.0f);
    func_0038CE90(&axis_up, &axis_side, &axis_forward);
    if (roll != 0.0f) {
        *(vu0_q *)&offset = 0;
        offset.x = roll;
        /* vE0 first holds the roll matrix and is later reused as the quad's centroid. */
        func_0038D308(&vE0, &offset);
        func_0038D5F0(&axis_forward, &axis_forward, &vE0);
    }
    func_0038CE20(&offset, &axis_forward, toward_camera);
    vec_add_ab(&center, &center, &offset);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&quad.pos[i], &D_L20_001D7C50[i], size);
        func_0038D028(&quad.pos[i], &quad.pos[i], &axis_forward);
    }
    func_003A9440(0x47, 0x31001);
    func_003D2DA0(&quad, 0, 0);
    if (magnify) {
        vE0 = quad.pos[0];
        for (j = 1; j < 4; j++) {
            vec_add_ba(&vE0, &vE0, &quad.pos[j]);
        }
        func_0038CE20(&vE0, &vE0, 0.25f);
        for (k = 0; k < 4; k++) {
            vec_sub_ba(&corner, &quad.pos[k], &vE0);
            func_0038CE20(&corner, &corner, 0.8f);
            vec_add_ab(&corner, &vE0, &corner);
            func_00389478(&corner, &quad.uv[k].x, &quad.uv[k].y);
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
/* localdecomp:end func_L20_003F0418 */

/* localdecomp:start func_L20_003F0960 */
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);

/* Removes the moby when the timer in its first pvars word runs out; until then copies the
   timer's low byte to moby +0x23, probably its opacity, so it fades. */
void func_L20_003F0960(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (func_0038CAD0(pvars) != 0) {
        func_003C2880(moby);
        return;
    }
    moby[0x23] = pvars[0];
}
/* localdecomp:end func_L20_003F0960 */
