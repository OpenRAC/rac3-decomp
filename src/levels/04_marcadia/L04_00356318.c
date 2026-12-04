#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_00356318 */
typedef int u128_t_356318 __attribute__((mode(TI)));
extern u8 D_001A4BE0[];
__asm__(".extern D_001D545C, 16");
extern s32 D_001D545C;

extern u8 *D_L04_001E9598[];
extern u8 D_L04_001D66B0[8];
__asm__(".extern D_L04_001D66B0, 16");
__asm__(".extern D_L04_001DD310, 4");
__asm__(".extern D_L04_001DD314, 4");
__asm__(".extern D_L04_001DD318, 4");
extern f32 D_L04_001DD310;
extern f32 D_L04_001DD314;
extern f32 D_L04_001DD318;
extern s32 func_L01_0044C108(void *);
extern f32 func_00382538(void);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_004EDE10(void);
extern f32 func_0038CF38(void *, void *);
extern void func_003C2880(void *);
extern void func_0038CE50(f32 *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00404808(void *, void *);
extern void func_L04_00356690(void *);
extern f32 func_003C4138(f32 *, f32, f32);

void func_L04_00356318(u8 *a0) {
    f32 *q = *(f32 **)(a0 + 0x68);
    vu0_v4 a;
    vu0_v4 b;
    u8 c[0x30];
    vu0_v4 e;
    u8 *h;
    u8 *h2;
    f32 dt;
    s32 i;
    f32 k;
    f32 *p;

    if (func_L01_0044C108(a0 + 0x10) == 0)
        return;
    switch (a0[0x20]) {
    case 0:
        q[0] = 1.0f;
        q[8] = func_00382538();
        q[2] = 0.5f;
        q[1] = 0.0f;
        q[0] = 1.0f;
        for (i = 0; i < 4; i++)
            q[4 + i] = 1.0f;
        a0[0x30] = 0xFF;
        func_L01_004450F0(a0, 1, -1);
        a0[0x31] = 0;
        *(u16 *)(a0 + 0x34) |= 1;
        break;
    case 1:
        if (D_001D545C == 0x10) {
            *(u128_t_356318 *)&a = *(u128_t_356318 *)(D_001A4BE0 + 0x80);
            h = D_001A4BE0;
            func_0038CF68(&b, *(u8 **)(h + 0x25C0) + 0xE0, 0.75f);
            vec_add_ab(&a, &a, &b);
            if (func_L01_003FB640(&a, 0, *(u8 **)(h + 0x25C0), 0.5f) != 0 && D_L04_001E9598[0] != 0 && D_L04_001E9598[0] == a0) {
                func_L01_00446760(c, a0, 1, 100.0f, D_L04_001D66B0);
                *(u16 *)(c + 0x1A) = *(u16 *)(a0 + 0xAA);
                func_L01_004EDE10();
            }
            h2 = D_001A4BE0;
            if (*(u8 **)(h2 + 0x35C) != 0 && *(u8 **)(h2 + 0x35C) == a0 && *(s32 *)(h2 + 0x360) != 0) {
                e.x = 0.0f;
                e.y = 1.0f;
                e.z = 0.0f;
                e.w = 1.0f;
                func_0038CF68(&e, &e, 10.0f);
                func_L01_00446760(c, a0, 1, 10.0f, &e);
                *(u16 *)(c + 0x1A) = *(u16 *)(a0 + 0xAA);
                func_L01_004EDE10();
            }
        }
        break;
    case 2:
        break;
    }
    if (func_0038CF38(a0 + 0x10, D_001A4BE0 + 0x80) < 8.0f) {
        func_003C2880(a0);
        return;
    }
    if (q[0] == 0.0f)
        return;
    dt = 0.020000001f;
    func_0038CE50(&a.x, a0, 0.0009765625f);
    q[8] = func_0038DAB8(q[8], D_L04_001DD310 * 0.017453292f * dt);
    q[3] = q[3] + (D_L04_001DD314 + func_L01_00443A18(0.25f, 0.5f)) * dt;
    if (1.0f < q[3])
        q[3] = q[3] - 1.0f;
    k = D_L04_001DD318 * dt;
    p = q + 1;
    for (i = 0; i < 2; i++) {
        *p = *p + k;
        if (1.0f < *p)
            *p = *p - 1.0f;
        p++;
    }
    func_L01_00404808(func_L04_00356690, a0);
    func_003C4138(q, 1.0f, 0.010000001f);
}
/* localdecomp:end func_L04_00356318 */

/* localdecomp:start func_L04_00356690 */
#include "vu0.h"
typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    u8 pad10[0x10];
    f32 f20;
} P_00356690;
extern u8 D_L04_001E27C0[];
__asm__(".extern D_L04_001DD370, 4");
__asm__(".extern D_L04_001DD320, 4");
__asm__(".extern D_L04_001DD330, 4");
__asm__(".extern D_L04_001DD350_00356690, 4");
__asm__(".extern D_L04_001DD390, 4");
__asm__(".extern D_L04_001DD3D0, 4");
__asm__(".extern D_L04_001DD410, 4");
__asm__(".extern D_L04_001DD450, 4");
__asm__(".extern D_L04_001DD454, 4");
__asm__(".extern D_L04_001DD458, 4");
__asm__(".extern D_L04_001DD45C, 4");
__asm__(".extern D_L04_001DD460, 4");
extern s32 D_L04_001DD370;
extern s32 D_L04_001DD374;
extern s32 D_L04_001DD378[2];
extern s32 D_L04_001DD320;
extern s32 D_L04_001DD324;
extern u8 D_L04_001DD330[] __attribute__((section(".sdata")));
extern u8 D_L04_001DD350_00356690[] __attribute__((section(".sdata")));
extern vu0_v4 D_L04_001DD390[] __attribute__((section(".sdata")));
extern vu0_v4 D_L04_001DD3D0[] __attribute__((section(".sdata")));
extern vu0_v4 D_L04_001DD410[] __attribute__((section(".sdata")));
extern f32 D_L04_001DD450;
extern f32 D_L04_001DD454;
extern f32 D_L04_001DD458;
extern s32 D_L04_001DD45C;
extern s32 D_L04_001DD460;

void func_L04_00356690(void *arg) {
    extern void func_0038D570(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003C5060(void *, void *, void *, s32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern void func_003D9450(void *, s32, s32, void *, void *, s32);
    extern void func_0038D308(void *, void *);
    extern void func_L04_0041AE18(void *, s32, void *, s32, void *);
    extern void *func_0011A264(void *, s32, s32);
    u8 *a = arg;
    P_00356690 *p;
    vu0_v4 m[4];
    vu0_v4 v;
    vu0_v4 mesh[7][9];
    s32 cc[2];
    vu0_v4 vA;
    vu0_v4 vV;
    vu0_v4 vT;
    vu0_v4 k0;
    vu0_v4 k1;
    vu0_v4 z[2];
    vu0_v4 rot[3];
    s32 col0, col1;
    f32 f, h;
    s32 k, i;

    p = *(P_00356690 **)(a + 0x68);
    func_0038D570(&m[0], a + 0xC0);
    m[3] = *(vu0_v4 *)(a + 0x10);
    m[3].w = 1.0f;
    func_0038CF68(&m[0], &m[0], 4.0f);
    func_0038CF68(&m[1], &m[1], 10.0f);
    vec_sub_ba(&v, D_L04_001E27C0, a + 0x10);
    func_003C5060(a, &v, &v, 0);
    if (v.x < 0.0f) {
        func_0038CE20(&m[0], &m[0], -1.0f);
    }
    h = func_0038D0B0(p->f20) * 0.5f + 0.5f;
    col0 = func_0038DBD8(D_L04_001DD370, D_L04_001DD374, h);
    col1 = func_0038DBD8(D_L04_001DD378[0], D_L04_001DD378[1], h);
    f = p->f04;
    f = (f < 0.2f) ? 1.0f - f * 5.0f : f;
    cc[0] = func_0038DBD8(D_L04_001DD378[1], D_L04_001DD378[1] & 0xFFFFFF, f);
    f = p->f08;
    f = (f < 0.2f) ? 1.0f - f * 5.0f : f;
    cc[1] = func_0038DBD8(D_L04_001DD378[1], D_L04_001DD378[1] & 0xFFFFFF, f);
    if (p->f00 < 1.0f) {
        col0 = func_0038DBD8(col0 & 0xFFFFFF, col0, p->f00);
        col1 = func_0038DBD8(col1 & 0xFFFFFF, col1, p->f00);
        cc[0] = func_0038DBD8(cc[0] & 0xFFFFFF, cc[0], p->f00);
        cc[1] = func_0038DBD8(cc[1] & 0xFFFFFF, cc[1], p->f00);
    }
    func_003D9450(mesh[0], D_L04_001DD320, col0, D_L04_001DD330, D_L04_001DD390, 1);
    func_003D9450(mesh[1], D_L04_001DD324, col1, D_L04_001DD350_00356690, D_L04_001DD3D0, 1);
    func_003D9450(mesh[2], D_L04_001DD324, col1, D_L04_001DD350_00356690, D_L04_001DD410, 1);
    func_003D9450(mesh[3], D_L04_001DD324, cc[0], D_L04_001DD350_00356690, D_L04_001DD3D0, 1);
    func_003D9450(mesh[4], D_L04_001DD324, cc[0], D_L04_001DD350_00356690, D_L04_001DD410, 1);
    func_003D9450(mesh[5], D_L04_001DD324, cc[1], D_L04_001DD350_00356690, D_L04_001DD3D0, 1);
    func_003D9450(mesh[6], D_L04_001DD324, cc[1], D_L04_001DD350_00356690, D_L04_001DD410, 1);
    for (k = 0; k < 4; k++) {
        ((f32 *)&mesh[1][5])[2 * k] += p->f0C;
        ((f32 *)&mesh[2][5])[2 * k] -= p->f0C;
        ((f32 *)&mesh[3][5])[2 * k] += p->f0C;
        ((f32 *)&mesh[4][5])[2 * k] -= p->f0C;
        ((f32 *)&mesh[5][5])[2 * k] += p->f0C;
        ((f32 *)&mesh[6][5])[2 * k] -= p->f0C;
        mesh[3][k].z -= p->f04 * D_L04_001DD454;
        mesh[4][k].z += p->f04 * D_L04_001DD454;
        mesh[5][k].z -= p->f08 * D_L04_001DD454;
        mesh[6][k].z += p->f08 * D_L04_001DD454;
    }
    *(vu0_q *)&vV = 0;
    *(vu0_q *)&vT = 0;
    vT.z = D_L04_001DD450;
    vV.z = -3.1415927f / D_L04_001DD458;
    vA = vV;
    vV = vT;
    func_0011A264(z, 0, 0x20);
    z[0].z = p->f04 * D_L04_001DD454;
    z[1].z = p->f08 * D_L04_001DD454;
    k0 = z[0];
    k1 = z[1];
    func_0038D308(rot, &vA);
    func_L04_0041AE18(mesh, D_L04_001DD45C, rot, D_L04_001DD460, m);
    for (i = 0; i < 4; i++) {
        vec_add_ba(&mesh[0][i], &D_L04_001DD390[i], &vV);
        vec_add_ba(&mesh[1][i], &D_L04_001DD3D0[i], &vV);
        vec_add_ba(&mesh[2][i], &D_L04_001DD410[i], &vV);
        vec_add_ba(&mesh[3][i], &D_L04_001DD3D0[i], &vV);
        vec_add_ba(&mesh[4][i], &D_L04_001DD410[i], &vV);
        vec_add_ba(&mesh[5][i], &D_L04_001DD3D0[i], &vV);
        vec_add_ba(&mesh[6][i], &D_L04_001DD410[i], &vV);
        vec_sub_ab(&mesh[3][i], &mesh[3][i], &k0);
        vec_add_ab(&mesh[4][i], &mesh[4][i], &k0);
        vec_sub_ab(&mesh[5][i], &mesh[5][i], &k1);
        vec_add_ab(&mesh[6][i], &mesh[6][i], &k1);
    }
    func_0038D308(rot, &vA);
    func_L04_0041AE18(mesh, D_L04_001DD45C, rot, D_L04_001DD460, m);
}
/* localdecomp:end func_L04_00356690 */
