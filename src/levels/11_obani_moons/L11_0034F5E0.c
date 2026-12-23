#include "common.h"

/* localdecomp:start func_L11_0034F5E0 */
typedef int Q128_34F5E0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_34F5E0;

typedef struct {
    s16 f0, f2, f4;
    u8 pad6[2];
    f32 f8, fC, f10, f14;
    s32 f18, f1C, f20, f24, f28, f2C, f30, f34, f38;
} V_34F5E0;

typedef struct {
    u8 pad0[0x10];
    f32 x, y, z;
    u8 pad1C[0x68 - 0x1C];
    V_34F5E0 *v;
    u8 pad6C[0xC0 - 0x6C];
    V4_34F5E0 q0;
    V4_34F5E0 q1;
} M_34F5E0;

__asm__(".extern D_L11_001D66B0, 16");
extern u8 D_L11_001D66B0;
extern u8 D_L11_001E15C0[];
extern u8 *D_L11_0021E558[];
extern u8 *D_L11_0021E6C8[];
__asm__(".extern D_L11_001DD328, 4");
extern f32 D_L11_001DD328;
__asm__(".extern D_L11_001DD32C, 4");
extern f32 D_L11_001DD32C;
__asm__(".extern D_L11_001DD330, 4");
extern s32 D_L11_001DD330;

extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern u8 *func_L01_00470668(void *, void *, s32, f32);
extern void func_L01_002F9578(f32, void *, void *, void *, s32, u8, u8, u8, u8);
extern void func_L01_0044AF78(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void func_00382760(void *, f32, f32, f32);

/* Emits the opening burst of a blast effect moby: flame puffs, sprays of sprites and smoke
   thrown towards the camera's side, glares, an optional expanding dome and flying blast pieces,
   with counts, scale and color taken from its pvars. */
void func_L11_0034F5E0(u8 *moby)
{
    M_34F5E0 *m = (M_34F5E0 *)moby;
    V_34F5E0 *pvars = m->v;
    V4_34F5E0 pos, vel, tmp;
    u8 *r0;
    f32 fa, fb, heading, speed;

    fa = D_L11_001DD328 * pvars->f14 * 210000.0f;
    fb = D_L11_001DD32C * pvars->f14 * 210000.0f;
    r0 = func_L01_0046FB40(&m->x, &D_L11_001D66B0, (D_L11_001DD330 * 5 + 2) / 6,
                           pvars->f38 | 0x7F000000, 0, 0x64, 0, fa, fb, 0, 0.0f);
    if (r0 != 0) {
        r0[2] = D_L11_0021E6C8[0][0];
    }
    r0 = func_L01_0046FB40(&m->x, &D_L11_001D66B0, (D_L11_001DD330 * 5 + 2) / 6,
                           pvars->f38, 0, 0x64, 0, fa, fb, 0, 0.0f);
    if (r0 != 0) {
        r0[2] = D_L11_0021E6C8[0][0];
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            r0 = func_L01_0046FB40(&m->x, &D_L11_001D66B0, (D_L11_001DD330 * 5 + 2) / 6,
                                   pvars->f38 | 0x7F000000, 0, 0x7F, 0, fa, fb, 0, 0.0f);
            if (r0 != 0) {
                r0[2] = D_L11_0021E558[0x5C][5];
            }
        }
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            r0 = func_L01_0046FB40(&m->x, &D_L11_001D66B0, (D_L11_001DD330 * 5 + 2) / 6,
                                   pvars->f38 | 0x7F000000, 0, 0x7F, 0, fa, fb, 0, 0.0f);
            if (r0 != 0) {
                r0[2] = D_L11_0021E558[0x5C][6];
            }
        }
    }
    {
        s32 i, n, r;
        f32 head, heading, mag;
        u8 *rr;
        for (i = 0; i < pvars->f20; i++) {
            u8 *hp = D_L11_001E15C0;
            head = func_0038D160(*(f32 *)(hp + 0x140) - m->x,
                                 *(f32 *)(hp + 0x144) - m->y);
            r = (s32)func_L01_00443A18(2.0f, 5.0f);
            n = func_00382498(30, 50);
            pos.x = m->x + func_L01_00443A18(0.0f, 0.1f) * pvars->f14;
            pos.y = m->y + func_L01_00443A18(0.0f, 0.1f) * pvars->f14;
            pos.z = m->z + func_L01_00443A18(0.0f, 0.1f) * pvars->f14;
            speed = func_003824E0(0.6f, 1.0f) * pvars->f14;
            mag = func_003824E0(9.0f, 12.0f) * pvars->f14;
            heading = func_0038DAB8(head, func_L01_00443A18(0.0f, 1.3962634f));
            mag = mag * 0.020000001f;
            vel.x = func_0038D098(heading) * mag;
            vel.y = func_0038D0B0(heading) * mag;
            vel.z = 0.0f;
            mag = func_003824E0(0.0f, 12.0f) * pvars->f14;
            vel.z = mag * 0.020000001f;
            func_L01_004713C8(&pos, &vel, (n * 5 + 2) / 6, pvars->f38,
                              r, 0x7F, 0x7F, speed * 210000.0f, pvars->f14 * 0.01f * 210000.0f, 0.0058400002f, 1);
            speed *= 6.0f;
            rr = func_L01_004713C8(&pos, &vel, (n * 5 + 2) / 6, pvars->f38 & 0xFFFFFF,
                                   -(r * 2), 0x30, 0x30, speed * 210000.0f,
                                   pvars->f14 * 0.02f * 210000.0f, 0.0058400002f, 0);
            if (rr != 0) {
                rr[2] = D_L11_0021E558[0x35][0];
            }
        }
    }
    {
        s32 i, n, r;
        f32 head, heading, mag;
        for (i = 0; i < pvars->f24; i++) {
            u8 *hp = D_L11_001E15C0;
            head = func_0038D160(*(f32 *)(hp + 0x140) - m->x,
                                 *(f32 *)(hp + 0x144) - m->y);
            r = (s32)func_L01_00443A18(2.0f, 5.0f);
            n = func_00382498(30, 50);
            pos.x = m->x + func_L01_00443A18(0.0f, 0.1f) * pvars->f14;
            pos.y = m->y + func_L01_00443A18(0.0f, 0.1f) * pvars->f14;
            pos.z = m->z + func_L01_00443A18(0.0f, 0.1f) * pvars->f14;
            speed = func_003824E0(0.75f, 1.5f) * pvars->f14;
            mag = func_003824E0(9.0f, 12.0f) * pvars->f14;
            heading = func_0038DAB8(head, func_L01_00443A18(0.0f, 1.3962634f));
            mag = mag * 0.020000001f;
            vel.x = func_0038D098(heading) * mag;
            vel.y = func_0038D0B0(heading) * mag;
            vel.z = 0.0f;
            mag = func_003824E0(0.0f, 12.0f) * pvars->f14;
            vel.z = mag * 0.020000001f;
            func_L01_004713C8(&pos, &vel, (n * 5 + 2) / 6, pvars->f38 & 0xFFFFFF,
                              r, 0x7F, 0x7F, speed * 210000.0f, pvars->f14 * 0.01f * 210000.0f, 0.0058400002f, 5);
        }
    }
    {
        s32 i, n, r;
        f32 head, heading, mag;
        for (i = 0; i < pvars->f28; i++) {
            u8 *hp = D_L11_001E15C0;
            head = func_0038D160(*(f32 *)(hp + 0x140) - m->x,
                                 *(f32 *)(hp + 0x144) - m->y);
            r = (s32)func_L01_00443A18(2.0f, 5.0f);
            n = func_00382498(30, 50);
            pos.x = m->x + func_L01_00443A18(0.0f, 0.1f) * pvars->f14;
            pos.y = m->y + func_L01_00443A18(0.0f, 0.1f) * pvars->f14;
            pos.z = m->z + func_L01_00443A18(0.0f, 0.1f) * pvars->f14;
            speed = func_003824E0(0.6f, 1.0f) * pvars->f14;
            mag = func_003824E0(9.0f, 12.0f) * pvars->f14;
            heading = func_0038DAB8(head, func_L01_00443A18(0.0f, 1.3962634f));
            mag = mag * 0.020000001f;
            vel.x = func_0038D098(heading) * mag;
            vel.y = func_0038D0B0(heading) * mag;
            vel.z = 0.0f;
            mag = func_003824E0(0.0f, 12.0f) * pvars->f14;
            vel.z = mag * 0.020000001f;
            func_L01_004713C8(&pos, &vel, (n * 5 + 2) / 6, pvars->f38 & 0xFFFFFF,
                              r, 0x7F, 0x7F, speed * 210000.0f, pvars->f14 * 2100.0f, 0.0058400002f, 3);
        }
    }
    {
        s32 i;
        f32 speed, qa, qb;
        for (i = 0; i < pvars->f30; i++) {
            u8 *rr;
            speed = func_003824E0(15.0f, 20.0f) * pvars->f14;
            func_0038CE20(&pos, &m->q0, speed * 0.020000001f);
            qa = func_L01_00443A18(0.2617994f, 1.3962634f);
            qb = func_L01_00443A18(0.2617994f, 1.3962634f);
            func_003C4840(&tmp, &m->q1, qa);
            func_0038D850(&vel, &pos, &tmp);
            func_003C4840(&tmp, &m->q0, qb);
            func_0038D850(&vel, &vel, &tmp);
            rr = func_L01_00470668(&m->x, &vel, (func_00382498(20, 35) * 5 + 2) / 6,
                                   0.0058400002f);
            if (rr != 0) {
                s32 flag = pvars->f38 | 0x7F000000;
                *(s32 *)(rr + 4) = flag;
                *(s32 *)(rr + 0xC) = flag;
            }
        }
    }
    if (pvars->f34 != 0) {
        *(Q128_34F5E0 *)&vel = 0;
        vel.z = pvars->f14 * 8.0f * 0.020000001f;
        pos = vel;
        func_L01_002F9578(pvars->f14 * 3.5f, moby, &m->x, &pos, 0xD,
                          pvars->f38, *(u8 *)((u8 *)pvars + 0x39), *(u8 *)((u8 *)pvars + 0x3A), 0x2D);
    }
    {
        s32 i, r;
        f32 speed, tilt, angle;

        r = 1;
        func_L01_0044AF78(moby, &D_L11_001D66B0, &m->x, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f,
                          -1, 0, 0, -1, 0, 0x1010001, 9.0f, 0.0f, pvars->f14 * 20.0f);
        {
            u8 *hp = D_L11_001E15C0;
            heading = func_0038D160(*(f32 *)(hp + 0x140) - m->x,
                                    *(f32 *)(hp + 0x144) - m->y);
        }
        for (i = 0; i < pvars->f2C; i++) {
            u8 *rr;
            r = -r;
            pos.x = m->x + func_L01_00443A18(0.0f, 1.0f) * pvars->f14;
            pos.y = m->y + func_L01_00443A18(0.0f, 1.0f) * pvars->f14;
            pos.z = m->z + func_L01_00443A18(0.0f, 1.0f) * pvars->f14;
            speed = func_003824E0(0.020000001f, 0.040000003f) * pvars->f14;
            tilt = func_L01_00443A18(0.0f, 1.3962634f);
            angle = func_0038DAB8(heading, func_L01_00443A18(0.0f, 1.5707964f));
            func_00382760(&vel, speed, angle, tilt);
            rr = func_L01_004669B0(&pos, 0.0f, 1.0f, 1.01f, pvars->f14 * 1.5f * 210000.0f,
                                   r, &vel, pvars->f38 | 0x7F0000, 0);
            if (rr != 0) {
                u8 *q = rr + 0x20;
                *(s16 *)(rr + 0xA) = (func_00382498(40, 70) * 5 + 2) / 6;
                rr[9] = 0x44;
                *(s32 *)(q + 4) = 3;
                *(f32 *)(q + 0x1C) = (func_00382498(1, 10) * 5 + 2) / 6;
                q[0xA] = 0x40;
                q[0xB] = rr[0xA];
            }
        }
    }
}
/* localdecomp:end func_L11_0034F5E0 */

/* localdecomp:start func_L11_00350360 */
#include "vu0.h"
typedef struct { f32 x, y; } P2_350360;
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    P2_350360 uv[4];
    u8 pad70[0x18];
    unsigned long tag;
} G_350360;
extern vu0_v4 D_L11_001E1700;
extern vu0_v4 D_L11_001D7AD0[];
extern u8 D_001A4EC0[];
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

/* Draws a camera-facing textured quad at position, then draws it a second time sampling screen
   coordinates, which distorts what is behind it. size scales the quad, f13 moves it towards the
   camera, f14 rolls it and f16 is the random jitter of the sample points; with shrink_samples
   set they are pulled 80% of the way towards the center, which magnifies. */
void func_L11_00350360(vu0_v4 *position, s32 texture, s32 shrink_samples, f32 size, f32 camera_offset, f32 roll, f32 f15, f32 jitter)
{
    G_350360 quad;
    vu0_v4 v90, vA0, vB0, vC0, vD0, vE0, vF0;
    s32 i, j, k, m;
    char buf[16];

    func_003D93B0(&quad, texture, 1, 0x80);
    quad.tag = 0x800000004AUL;
    vC0 = *position;
    quad.col[3] = 0x80808080;
    quad.col[2] = 0x80808080;
    quad.col[1] = 0x80808080;
    quad.col[0] = 0x80808080;
    quad.uv[0].x = 0; quad.uv[0].y = 0;
    quad.uv[1].x = 0; quad.uv[1].y = 1.0f;
    quad.uv[2].x = 1.0f; quad.uv[2].y = 0;
    quad.uv[3].x = 1.0f; quad.uv[3].y = 1.0f;
    vec_sub_ab(&v90, &D_L11_001E1700, &vC0);
    func_0038CF68(&v90, &v90, 1.0f);
    func_0038CE90(&vA0, &v90, D_001A4EC0);
    func_0038CF68(&vA0, &vA0, 1.0f);
    func_0038CE90(&vB0, &vA0, &v90);
    if (roll != 0.0f) {
        *(vu0_q *)&vD0 = 0;
        vD0.x = roll;
        func_0038D308(&vE0, &vD0);
        func_0038D5F0(&v90, &v90, &vE0);
    }
    func_0038CE20(&vD0, &v90, camera_offset);
    vec_add_ab(&vC0, &vC0, &vD0);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&quad.pos[i], &D_L11_001D7AD0[i], size);
        func_0038D028(&quad.pos[i], &quad.pos[i], &v90);
    }
    func_003A9440(0x47, 0x31001);
    func_003D2DA0(&quad, 0, 0);
    if (shrink_samples) {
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
            if (func_00382468(1) == 0) {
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
    func_003A9440(0x47, 0x33001);
    func_003D2DA0(&quad, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L11_00350360 */
