#include "common.h"

/* localdecomp:start func_L11_00350EE0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_350EE0;
typedef struct { u8 pad0[0x10]; V4_350EE0 pos; u8 pad20[0xE0]; } E_350EE0;
typedef struct { u8 pad0[0x30]; V4_350EE0 pos; u8 pad40[0x40]; } N_350EE0;
typedef struct { u8 pad0[0xF8]; f32 angle; } M_350EE0;
extern E_350EE0 *D_L11_001DEE1C;
extern N_350EE0 *D_L11_001DEF00;
extern u8 *D_001D52FC;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L11_003510D0(u8 *);
extern void func_L11_003514D8(void);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern void func_L01_00456230(void *, s32);

/* Update of a laser emitter. On the first frame it stores the beam's target (a cuboid, a moby,
   or 100 units straight ahead). Once triggered, or when two pad buttons (probably L2 and R2)
   were both pressed within 50 frames, it draws its beam every frame and sets off its linked
   moby. */
void func_L11_00350EE0(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i, j;

    if (moby[0x20] == 0) {
        i = *(s32 *)(pvars + 0x118);
        if (i == -1) {
            j = *(s32 *)(pvars + 0x11C);
            if (j == -1) {
                *(f32 *)(pvars + 0x100) = func_0038D098(*(f32 *)(moby + 0xF8)) * 100.0f;
                *(f32 *)(pvars + 0x104) = func_0038D0B0(*(f32 *)(moby + 0xF8)) * 100.0f;
                *(s32 *)(pvars + 0x108) = 0;
                vec_add_ab(pvars + 0x100, pvars + 0x100, moby + 0x10);
            } else {
                ((M_350EE0 *)moby)->angle = func_0038D160(D_L11_001DEE1C[j].pos.x - *(f32 *)(moby + 0x10), D_L11_001DEE1C[j].pos.y - *(f32 *)(moby + 0x14));
                *(V4_350EE0 *)(pvars + 0x100) = D_L11_001DEE1C[*(s32 *)(pvars + 0x11C)].pos;
            }
        } else {
            ((M_350EE0 *)moby)->angle = func_0038D160(D_L11_001DEF00[i].pos.x - *(f32 *)(moby + 0x10), D_L11_001DEF00[i].pos.y - *(f32 *)(moby + 0x14));
            *(V4_350EE0 *)(pvars + 0x100) = D_L11_001DEF00[*(s32 *)(pvars + 0x118)].pos;
        }
        func_L01_004450F0(moby, 1, -1);
        return;
    }
    if (*(s32 *)(pvars + 0x114) != 0) {
        func_L01_00404808(func_L11_003510D0, moby);
        if (*(s32 *)(D_001D52FC + 0x1B0) & 0x20) {
            func_L01_00404808(func_L11_003514D8, moby);
        }
        return;
    }
    if (func_L01_00456250(moby) != 0 || (func_L01_004606E8(1, 0x32, 0, 0) != 0 && func_L01_004606E8(2, 0x32, 0, 0) != 0)) {
        *(s32 *)(pvars + 0x114) = 1;
        if (*(s32 *)(pvars + 0x120) != -1) {
            func_L01_00456230(&D_L11_001DEE1C[*(s32 *)(pvars + 0x120)], 1);
        }
    }
}
/* localdecomp:end func_L11_00350EE0 */

/* localdecomp:start func_L11_003510D0 */
#include "vu0.h"
typedef struct { u8 pad0[0x18]; u8 *m; u8 pad1C[4]; vu0_v4 pos; } H_3510D0;
typedef struct { u8 pad0[0x80]; vu0_v4 pos; u8 pad90[0x1200 - 0x90]; u8 *gadget; u8 pad1204[0x25C0 - 0x1204]; u8 *hero; } G_3510D0;
extern H_3510D0 D_L11_001E84C0;
extern u8 D_L11_001D66B0[8];
extern u8 *D_L11_0021E558[];
extern G_3510D0 D_001A4BE0;
extern vu0_v4 D_001A4C60;
extern u8 *D_001D52FC;
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern u8 *func_L11_00351528();
extern void func_L01_00456230(void *, s32);
extern u8 *func_L01_00472F58(void *, void *, s32, f32);
extern u8 *func_L01_00472560(void *, void *, s32, s32, f32);
extern void func_L01_00471BF0(void *, void *, s32);

/* Draws and traces the laser from the emitter towards its target, up to 16 segments. Mirrors
   redirect it, a redirected segment moby continues it, a receiver is triggered, and a wall makes
   sparks. When it hits the hero while the button with pad bit 0x20 is down and he has a gadget
   out, the gadget sends it on in the direction it points. */
void func_L11_003510D0(u8 *emitter)
{
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 hit;
    vu0_v4 mtx[4];
    vu0_v4 p;
    s32 color = 0x3F2020FF;
    s32 segment_count = 0;
    u8 *hit_moby;
    u8 *particle;
    vu0_v4 *pp;
    s16 class_id;

    from = *(vu0_v4 *)(emitter + 0x10);
    to = *(vu0_v4 *)(*(u8 **)(emitter + 0x68) + 0x100);
    do {
        if (func_003D3CB0(&from, &to, 0, emitter, 0) == 0) {
            goto miss;
        }
        pp = &D_L11_001E84C0.pos;
        hit = *pp;
        func_L01_0040A8C0(&from, &hit, 0xE, 1, color, color, color, color, 0.1f, 1.0f, 0.5f);
        hit_moby = ((u8 **)pp)[-2];
        if (hit_moby == 0) {
            goto sparks;
        }
        if (hit_moby == D_001A4BE0.hero && color != 0x3FFF2020) {
            if ((*(s32 *)(D_001D52FC + 0x1A8) & 0x20) || (*(s32 *)(D_001D52FC + 0x1B0) & 0x20)) {
                if (D_001A4BE0.gadget != 0) {
                    func_003C2EC0(D_001A4BE0.gadget, 0, mtx);
                    from = mtx[3];
                    func_0038CF68(&hit, &mtx[1], -100.0f);
                    vec_add_ab(&to, &hit, &from);
                    if (*(s32 *)(D_001D52FC + 0x1A8) & 0x20) {
                        p = D_001A4BE0.pos;
                        p.z += 2.0f;
                        func_L01_004F50C8(&p, (u8 *)&D_001A4BE0 + 0x90, 0, 1);
                        func_L11_00351528((void *)mtx, (void *)&from, (void *)&to);
                    }
                    goto next;
                }
            }
            vec_sub_ab(&hit, &D_001A4C60, &D_L11_001E84C0.pos);
            func_0038CF68(&hit, &hit, 1.0f);
            return;
        }
        hit_moby = D_L11_001E84C0.m;
        class_id = *(s16 *)(hit_moby + 0xAA);
        if (class_id == 0x168D) {
            from = D_L11_001E84C0.pos;
            func_0038CF68(&hit, hit_moby + 0xC0, 100.0f);
            color = 0x3F2020FF;
        } else if (class_id == 0x1695) {
            u8 *q = *(u8 **)(hit_moby + 0x68);
            color = 0x3FFF2020;
            from = *(vu0_v4 *)(q + 0x40);
            to = *(vu0_v4 *)(q + 0x50);
            goto next;
        } else if (class_id == 0x1682) {
            if (*(s32 *)(D_001D52FC + 0x1B0) & 0x20) {
                goto next;
            }
            func_L01_00456230(hit_moby, 1);
            return;
        } else {
            from = D_L11_001E84C0.pos;
            func_0038CF68(&hit, hit_moby + 0xC0, 100.0f);
        }
        vec_add_ab(&to, &hit, &from);
        goto next;
sparks:
            hit = *(vu0_v4 *)D_L11_001D66B0;
            hit.z = 0.015000001f;
            particle = func_L01_00472F58(pp, &hit, 0x44, 0.1f);
            if (particle != 0) {
                particle[2] = *D_L11_0021E558[0x170 / 4];
            }
            particle = func_L01_00472560(pp, D_L11_001D66B0, 0x44, 0x2A, 0.3f);
            if (particle != 0) {
                particle[2] = *D_L11_0021E558[0x170 / 4];
            }
            hit = *(vu0_v4 *)D_L11_001D66B0;
            hit.z = -0.030000001f;
            func_L01_00471BF0(pp, &hit, 0x19);
            return;
miss:
    func_L01_0040A8C0(&from, &to, 0xE, 1, color, color, color, color, 0.1f, 1.0f, 0.5f);
    return;
next:
        segment_count++;
    } while (segment_count < 16);
}
/* localdecomp:end func_L11_003510D0 */

/* localdecomp:start func_L11_003514D8 */
extern char D_001A4CC0[];
extern void func_003D9508(void *, int, int, int, float, float, float);

/* Draws a blue glow billboard at the point D_001A4CC0, on the hero. */
void func_L11_003514D8(void) {
    func_003D9508(D_001A4CC0, 5, 0x3FFF2020, 1, 1.2f, 0.08f, 0.0f);
}
/* localdecomp:end func_L11_003514D8 */

/* localdecomp:start func_L11_00351528 */
typedef int u128_351528 __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
__asm__(".extern D_L11_001DD3A0, 4");
extern s32 D_L11_001DD3A0;

/* Spawns the moby (class 0x1695) that carries a redirected laser segment: its pvars get the
   first row of the matrix and the segment's two end points. Returns it, or 0. */
u8 *func_L11_00351528(u128_351528 *matrix, u128_351528 *from, u128_351528 *to)
{
    u128_351528 data[6];
    u8 *moby;
    u128_351528 *pvars;

    data[0] = matrix[0];
    data[1] = matrix[1];
    data[2] = matrix[2];
    data[3] = matrix[3];
    data[4] = *from;
    data[5] = *to;
    moby = func_003C24B0(0x1695, 0x80);
    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(u16 *)(moby + 0x32) = 0x40;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u128_351528 *)(moby + 0x10) = *(u128_351528 *)D_001A4CC0;
        pvars = *(u128_351528 **)(moby + 0x68);
        pvars[0] = data[0];
        pvars[4] = data[4];
        pvars[5] = data[5];
        D_L11_001DD3A0++;
    }
    return moby;
}
/* localdecomp:end func_L11_00351528 */

/* localdecomp:start func_L11_003515E0 */
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L11_0034F0F0(void *, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32);
extern void func_003C2880(void *);

/* When the moby takes damage, spawns a blue blast effect at it and removes it. */
void func_L11_003515E0(u8 *moby) {
    if (func_L01_00447490(moby, 0x10000, 0) != 0) {
        func_L11_0034F0F0(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 2.0f, 1, 1, 0x3FFF2020);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L11_003515E0 */
