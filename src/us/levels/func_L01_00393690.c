/* NTSC-U counterpart of func_L01_00394AF0 (src/levels/shared/L01_00391F98.c). */
#include "common.h"
#include "vu0.h"
extern void func_00388830(void *dst, void *src, f32 scale);
extern void func_L01_004C6EC8(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_003BD360(u8 *);
extern void func_00388830(void *out, void *in, f32 length);
extern void func_003BD360(u8 *);
#include "vu0.h"
extern void func_003BD360(u8 *);
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
extern float fe_func_00382538(void),func_0037E250(float,float),func_L01_00443A18(float,float);
extern void fe_func_0038D890(void *,void *,void *,float),func_00388830(void *,void *,float);
#include "vu0.h"
#include "vu0.h"
extern void func_00388830(void *dst, void *src, f32 s);


/* localdecomp:start func_L01_00393690 */
#include "vu0.h"
extern s32 D_L01_001DFBC0_00393690;
extern u8 D_0014263F[];
extern u8 D_L01_002C5640[][240];
typedef struct { u8 pad[0x20]; f32 strength; s32 pad24; s32 frames, timer; } Effect_00394AF0;
extern Effect_00394AF0 D_L01_001E2AC0;
extern s32 D_L01_001D673C;
extern vu0_q D_L01_001EAAA0;
void func_L01_00393690(u8 *m) {
    extern s32 func_L01_004C7670(void *);
    extern void func_L01_004C6EC8(void *, void *);
    extern void func_L01_004C4AD8(s32, void *, s32);
    extern void func_L01_004C4AB8(s32);
    extern void func_00388830(void *, void *, f32);
    extern void func_L01_004C41E8(void *, void *);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern void func_L01_00393BC0(void *);
    extern void func_L01_0032FE90(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void func_L01_00443648(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern s32 func_003D00C0(void);
    extern void func_L01_00393E28(void *, s32);
    extern f32 func_0037E250(f32, f32);
    extern u8 *func_L01_00301508(void *, s32, f32, f32);
    extern void func_L01_00438908(void *, s32, s32, s32);
    extern void func_L01_00441FB8(void *, s32, s32);
    extern void func_003BD360(u8 *);
    vu0_v4 ray, delta, origin;
    vu0_q impact;
    u8 *p = *(u8 **)(m + 0x68);
    s32 old, kind, cheap, small, surface, rest, next;
    u8 (*rows)[0xF0];
    vu0_v4 *position;
    u8 *spawned;
    if (func_L01_004C7670(m)) func_L01_004C6EC8(m + 0x10, m + 0x10);
    switch (m[0x20]) {
    case 0:
        func_L01_004C4AD8(*(s32 *)(p + 0x4C), p, 0);
        vec_add_ab((vu0_v4 *)(m + 0x10), p, m + 0x10);
        rest = D_L01_001DFBC0_00393690 % 3;
        position = (vu0_v4 *)(m + 0x10);
        old = *(s32 *)(p + 0x34);
        next = old + 1;
        *(s32 *)(p + 0x34) = next;
        if (rest == 0 && next >= 11) {
            if ((u32)(old - 11) < 2) {
                D_L01_001E2AC0.strength = 0.45f;
                D_L01_001E2AC0.frames = 25;
                D_L01_001E2AC0.timer = 0;
            }
            rows = D_L01_002C5640;
            kind = rows[D_0014263F[0]][1];
            func_L01_004C41E8(position, &ray);
            func_00388830(&ray, &ray, -10.0f);
            func_00388830(&delta, p, -6.0f);
            vec_add_ba(&origin, &delta, m + 0x10);
            vec_add_ab(&ray, &ray, &origin);
            if (func_003CE740(&origin, &ray, 0, m, 0)) {
                impact = D_L01_001EAAA0;
                small = kind < 4;
                cheap = D_L01_001D673C == 0;
                if (!small) {
                    func_L01_00393BC0(&impact);
                    func_L01_0032FE90(&impact, 0.5f, 0, 2, 2, 2, 5, 2, 0, 0.0f, 0.0f, 2.0f, cheap, 0, 0, 0, 0, 0, 0x10000, 0, 0x00FF2E10, 0x00FF8020, 0x00FF7F40, 0x00FF3020, 0x00FF8F5F, 0x00FF8020, 0x7FFF3030, 0x28FF8020, 0x00FF8040, 0);
                    func_L01_00443648(m, &impact, 0x210000, 0, 1, 0, 2.0f, *(f32 *)(p + 0x3C) * 0.5f, 0.5f);
                } else {
                    func_L01_0032FE90(&impact, 0.5f, 0, 2, 2, 2, 5, 2, 0, 0.0f, 0.0f, 2.0f, cheap, 0, 0, 0, 0, 0, 0x10000, 0, 0x00FF2E10, 0x00FF8020, 0x00FF7F40, 0x00FF3020, 0x00FF8F5F, 0x00FF8020, 0x7FFF3030, 0x28FF8020, 0x00FF8040, 0);
                    func_L01_00443648(m, &impact, 0x210000, 0, 1, 0, 2.0f, *(f32 *)(p + 0x3C) * 0.5f, 0.5f);
                }
                surface = func_003D00C0();
                if ((u32)surface >= 2 && surface != 11) func_L01_00393E28(&impact, !small);
                spawned = func_L01_00301508(&impact, 5, func_0037E250(3.5f, 4.5f), 1.04f);
                if (spawned) {
                    if (!small) func_L01_00438908(spawned, 64, 16, 255);
                    else func_L01_00438908(spawned, 16, 16, 255);
                }
            }
        }
        if (*(s32 *)(p + 0x34) >= 41 || *(f32 *)(m + 0x10) < 2.0f || *(f32 *)(m + 0x10) > 1021.0f ||
            *(f32 *)(m + 0x14) < 2.0f || *(f32 *)(m + 0x14) > 1021.0f ||
            *(f32 *)(m + 0x18) < 2.0f || *(f32 *)(m + 0x18) > 1021.0f) {
            func_L01_00441FB8(m, 1, -1);
        }
        break;
    case 1:
        func_L01_004C4AB8(*(s32 *)(p + 0x4C));
        func_003BD360(m);
        break;
    }
}
/* localdecomp:end func_L01_00393690 */
