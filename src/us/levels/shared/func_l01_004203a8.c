#include "common.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

/* NTSC-U counterpart of func_L01_00423068. Both frame ranges are already in 60 Hz units. */
/* localdecomp:start func_L01_004203A8 */
typedef struct {
    vu0_v4 pos;
    u8 p10[0x10];
    s128 *buf;
    f32 f24;
    f32 f28;
    s32 f2C;
    u8 p30[0x10];
    void *f40[4];
} S_004203A8;
typedef struct {
    u8 p0[0x34];
    s32 f34;
    u8 p38[0x18];
    S_004203A8 *f50;
    u8 p54[0x1A0 - 0x54];
    void *list[1];
} G_004203A8;
typedef struct {
    vu0_v4 dir;
    vu0_v4 pos;
    vu0_v4 rot;
    f32 f30;
    f32 size;
    s32 lo;
    s32 hi;
    s32 idx;
    s32 f44[4];
} L_004203A8;
typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 p20[4];
    u8 *f24;
    u8 p28[4];
    f32 f2C;
    u8 p30[0xC0 - 0x30];
    u8 mtx[0x40];
} O_004203A8;
extern G_004203A8 D_L01_001E6E00;
extern u8 D_L01_001D6B00;
extern u8 D_L01_001D6B40;
extern u8 D_L01_001D6B80;
extern f32 D_L01_001D6B94;
extern u8 D_L01_001D6AF5;
__asm__(".extern D_L01_001D6B00, 1");
__asm__(".extern D_L01_001D6B40, 1");
__asm__(".extern D_L01_001D6B80, 1");
__asm__(".extern D_L01_001D6B94, 4");
__asm__(".extern D_L01_001D6AF5, 1");
extern void func_00388BD0(void *, void *);
extern void func_003888C8(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_L01_00402498(void *, s32);
extern void func_L01_00420978(void);
extern S_004203A8 D_L01_002E6920;
void func_L01_004207D0(s128 *a0, s32 a1);
void func_L01_00420818(s128 *a0, s32 a1);
void func_L01_00420868(void);

void func_L01_004203A8(L_004203A8 *l, s32 *a1, s32 a2, s32 a3, O_004203A8 *a4, s32 a5, s32 a6) {
    s128 mtx[3];
    vu0_v4 tmp;
    vu0_v4 q;
    s32 flag;
    s32 i;
    s32 j;
    s32 c;
    s32 base;
    f32 scale;
    f32 r;

    flag = 1;
    if (l->lo <= D_L01_001E6E00.f34 && D_L01_001E6E00.f34 <= l->hi) {
        scale = -1.0f;
        if (D_L01_002E6920.buf == 0) {
            D_L01_002E6920.buf = (s128 *)&D_L01_001D6B00;
        }
        func_00388BD0(mtx, &l->rot);
        for (i = 0; i < 4; i++) {
            *(s128 *)&q = 0;
            q.y = l->size;
            if (i < 2) {
                q.y = -l->size;
            }
            if (i & 1) {
                q.z = 1.0f;
            } else {
                q.z = -1.0f;
            }
            *(s128 *)&tmp = *(s128 *)&q;
            func_003888C8((s128 *)&D_L01_001D6B40 + i, &tmp, mtx);
            if (scale < 0.0f) {
                *(s128 *)&q = ((s128 *)&D_L01_001D6B40)[i];
                func_00388830(&q, &q, 1.0f);
                scale = 1.0f / fabs_asm(q.z);
            }
        }
        D_L01_002E6920.f28 = 1.0f / l->size;
        D_L01_002E6920.f24 = D_L01_001D6B94;
        *(s128 *)&D_L01_002E6920.pos = *(s128 *)&l->pos;
        func_003888C8(&D_L01_001D6B80, l, mtx);
        if (a4 == 0) {
            a4 = D_L01_001E6E00.list[l->idx];
        }
        r = a4->f2C / *(f32 *)(a4->f24 + 0x24);
        base = a6 * 4;
        for (j = 0; j < 4; j++) {
            func_00388830(&tmp, (s128 *)&D_L01_001D6B40 + j, l->f30 * scale);
            func_003888C8(D_L01_002E6920.buf + (base + j), &tmp, a4->mtx);
            func_003886E8(D_L01_002E6920.buf + (base + j), D_L01_002E6920.buf + (base + j), r);
            vec_add_ba(&D_L01_002E6920.buf[base + j], &D_L01_002E6920.buf[base + j], &a4->pos);
            vec_add_ba(&D_L01_002E6920.buf[base + j], &D_L01_002E6920.buf[base + j], &D_L01_001D6B80);
        }
        if (a1 != 0 && a1[0] <= D_L01_001E6E00.f34 && D_L01_001E6E00.f34 <= a1[1]) {
            func_L01_004207D0(D_L01_002E6920.buf + base, (s32)a1);
            func_L01_00402498(func_L01_00420868, 0);
            if (a1[5] == 0) {
                flag = 0;
            }
        }
        if (a2 != 0 && a3 != 0) {
            func_L01_00420818(D_L01_002E6920.buf, a2);
            func_L01_00402498(func_L01_00420978, 0);
            if (D_L01_001D6AF5 != 0) {
                flag = 0;
            }
        }
    } else {
        flag = 0;
    }
    if (flag != 0 && l->f44[0] >= 0) {
        D_L01_001E6E00.f50 = &D_L01_002E6920;
        for (c = 0; c < 4; c++) {
            if (l->f44[c] >= 0) {
                D_L01_001E6E00.f50->f40[c] = D_L01_001E6E00.list[l->f44[c]];
            } else {
                D_L01_001E6E00.f50->f40[c] = 0;
            }
        }
        D_L01_001E6E00.f50->f2C = a5;
    } else {
        D_L01_001E6E00.f50 = 0;
    }
}
/* localdecomp:end func_L01_004203A8 */
