/* NTSC-U counterpart of func_L05_003BD5E0 (src/levels/shared/L05_003BD448.c). */
#include "common.h"

typedef struct { s16 h[4]; } Row_3BD448;
extern Row_3BD448 D_L05_002A6540[];
#include "vu0.h"

/* localdecomp:start func_L05_003BB658 */
typedef struct {
    u8 pad[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x47];
    u8 *vars;
    u8 pad6C[0x3E];
    s16 type;
    u8 padAC[0xC];
    void *parent;
} M_003BD5E0;

extern void func_003BDA38(void *, s32, void *);
extern void func_003BFC18(void *, void *, s32);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_0037E250(f32, f32);
extern void func_00389158(void *, void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void func_003886E8(void *, void *, f32);
extern u8 *func_0037E0B8(void *);
extern void func_L01_00443628(void *, void *, s32, void *, f32);
extern s32 func_003CF790(void *, s32, void *, void *, f32);
/* called with three arguments here; its definition below takes one */
extern void func_L05_003BC008();
extern s32 func_00388398(void *);
extern void func_003BD360(void *);
extern u8 *func_L01_0046C468(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_004026A0(void *, void *);
extern void func_L05_003BBBC8();

extern M_003BD5E0 *D_001A71A0[];
extern void func_L05_003BB120(u8 *);
extern s32 D_L05_001DEB20;
__asm__(".extern D_L05_001DEB20, 4");
extern f32 D_L05_001DEB24;
__asm__(".extern D_L05_001DEB24, 4");
extern vu0_v4 D_L05_001EA760[];
extern u8 D_L05_002207D8[];
extern u8 D_L05_001D66B0[8];
__asm__(".extern D_L05_001D66B0, 16");

void func_L05_003BB658(M_003BD5E0 *m) {
    vu0_v4 p0, p10, p20, p30, hit, dir;
    struct { u8 pad[0x18]; u8 a18; u8 a19; u16 type; u8 pad1C[0x14]; } damage;
    u8 *v = m->vars;
    f32 angle;
    s32 i;
    u8 *part;
    u8 *tbl;

    func_003BDA38(m->parent, *(s32 *)(v + 0x1C), &p0);
    *(vu0_q *)&m->pos = *(vu0_q *)&p0;
    func_003BFC18(&m->pos, &p10, 1);
    *(vu0_q *)&p20 = *(vu0_q *)&m->pos;
    vec_sub_ba(&p30, v + 0x30, &m->pos);
    func_00388830(&p30, &p30, 1.0f);
    angle = func_00388A28(*(f32 *)(v + 0x30) - (*D_001A71A0)->pos.x, *(f32 *)(v + 0x34) - (*D_001A71A0)->pos.y);
    if (angle < 1.57079637f) {
        angle = func_0037E250(0.0f, -0.785398185f);
    } else {
        angle = func_0037E250(0.0f, 0.785398185f);
    }
    *(vu0_q *)(v + 0x40) = *(vu0_q *)&m->pos;
    *(f32 *)(v + 0x48) -= D_L05_001DEB24;
    vec_sub_ba(v + 0x40, v + 0x40, &m->pos);
    func_00389158(v + 0x40, v + 0x40, &p30, angle);
    vec_add_ab(v + 0x40, &m->pos, v + 0x40);
    switch (m->state) {
    case 0:
        if (((M_003BD5E0 *)m->parent)->type != 0x1BF6) {
            if (func_003CE740(&m->pos, v + 0x30, 2, m->parent, 0)) {
                *(vu0_q *)(v + 0x30) = *(vu0_q *)D_L05_001EA760;
            }
            if (func_003CE740(&m->pos, v + 0x30, 0, m->parent, 0)) {
                f32 scale;
                u8 *other;
                *(vu0_q *)&hit = *(vu0_q *)D_L05_001EA760;
                vec_sub_ba(&dir, v + 0x30, &m->pos);
                func_00388830(&dir, &dir, 1.0f);
                func_003886E8(&dir, &dir, 1.0f);
                dir.w = 5627.9248046875f;
                scale = 1.0f;
                other = func_0037E0B8(m->parent);
                if (other) {
                    scale = (f32)other[0x14];
                }
                func_L01_00443628(&damage, m, 1, &dir, scale);
                damage.a18 = 1;
                damage.a19 = 1;
                damage.type = m->type;
                func_003CF790(&hit, 0, m, &damage, 0.25f);
                other = *(u8 **)((u8 *)D_L05_001EA760 - 8);
                if (!other) {
                    func_L05_003BC008(&hit, 15, m);
                } else if (*(s32 *)(other + 0x98)) {
                    func_L05_003BC008(&hit, 10, m);
                }
                m->state = 1;
                *(s32 *)(v + 0x10) = D_L05_001DEB20;
                if (((M_003BD5E0 *)m->parent)->type == 0x1BF6) {
                    *(s32 *)(v + 0x10) <<= 3;
                }
            } else {
                m->state = 1;
                *(s32 *)(v + 0x10) = D_L05_001DEB20;
                if (((M_003BD5E0 *)m->parent)->type == 0x1BF6) {
                    *(s32 *)(v + 0x10) <<= 3;
                }
            }
        } else {
            m->state = 1;
            *(s32 *)(v + 0x10) = D_L05_001DEB20;
            if (((M_003BD5E0 *)m->parent)->type == 0x1BF6) {
                *(s32 *)(v + 0x10) <<= 3;
            }
        }
        break;
    case 1:
        if (func_00388398(v + 0x10)) {
            *(s32 *)(v + 0xC) = 0;
            D_L05_002A6540[*(s32 *)(v + 0x60)].h[0] = 0;
            func_003BD360(m);
            return;
        }
        tbl = D_L05_002207D8;
        for (i = 9; i >= 0; i--) {
            f32 size = func_0037E250(0.15f, 0.25f) * 210000.0f;
            /* both outcomes are the same colour (the sibling func_L05_003BBBC8 picks two); the test leaves no
             * code, but the two-way set keeps the constant in $s0 across both spawner calls */
            u32 col = 0x1010FF;
            if (((M_003BD5E0 *)m->parent)->type == 0x1BF6) {
                col = 0x1010FF;
            }
            part = func_L01_0046C468(&m->pos, D_L05_001D66B0, 2, col, 2, 127, 16, size, size, 0.0f, 0);
            if (part) {
                part[2] = **(u8 **)(tbl + 0x64);
            }
            part = func_L01_0046C468(&m->pos, D_L05_001D66B0, 2, col, -1, 127, 16, size, size, 0.0f, 0);
            if (part) {
                part[2] = **(u8 **)(tbl + 0x1A0);
            }
        }
        if (*(s32 *)(v + 0x10) >= 6) {
            func_L05_003BB120((u8 *)m);
        }
        func_L01_004026A0(func_L05_003BBBC8, m);
        break;
    }
    if (m->pos.x < 2.0f || m->pos.x > 1021.0f || m->pos.y < 2.0f || m->pos.y > 1021.0f || m->pos.z < 2.0f || m->pos.z > 1021.0f) {
        D_L05_002A6540[*(s32 *)(v + 0x60)].h[0] = 0;
        func_003BD360(m);
    }
}
/* localdecomp:end func_L05_003BB658 */
