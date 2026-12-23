#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D52A8 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0x40];
    u8 mtx[0x15];
    u8 alpha;
    u8 pad56[0x60 - 0x56];
} FlutterPiece;
typedef struct {
    FlutterPiece elem[10];
    u8 pad[0x3C4 - 0x3C0];
    s16 h3C4;
    s16 h3C6;
    u8 pad3C8[0x3D0 - 0x3C8];
    u8 mode;
    u8 pad3D1;
    u8 count;
    u8 pad3D3[0x3D8 - 0x3D3];
    f32 w;
    f32 h;
    u8 pad3E0[0x3EC - 0x3E0];
    u32 color;
} FlutterPiecesVars;
typedef struct {
    u8 pad[0x68];
    FlutterPiecesVars *data;
} FlutterPiecesOwnerMoby;
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern s32 func_00388398(s32 *);
extern f32 func_00388A28(f32, f32);
extern void moby_set_state(u8 *, s32, s32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void func_003BD360(u8 *);
extern void moby_set_state(u8 *, int, int);


/* localdecomp:start func_L01_003D3818 */
extern vu0_v4 D_L01_001D66E0 __attribute__((section(".sdata")));
extern f32 func_00388A28(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void func_003886E8(void *, void *, f32);
extern s32 func_00388398(s32 *);
extern f32 angle_wrap(f32);
extern f32 func_00388978(f32);
extern f32 func_0037E250(f32, f32);
extern void flutter_hero_push(vu0_v4 *);
extern void moby_set_state(u8 *, int, int);
extern void func_003BD360(u8 *);
extern void flutter_pieces_draw(FlutterPiecesOwnerMoby *);
extern void draw_callback2_add(void *, void *);

void flutter_pieces_update(u8 *m) {
    vu0_v4 origin, temp;
    s32 i = 0, finished;
    u8 *p = *(u8 **)(m + 0x68);
    origin = *(vu0_v4 *)(m + 0x10);
    origin.w = *(f32 *)(p + 0x3D8) * 3.0f;
    finished = 0;
    for (; i < p[0x3D2] && i < 10; i++) {
        f32 w = *(f32 *)(p + i * 0x60 + 0xC);
        f32 radius = *(f32 *)(p + i * 0x60 + 0x4C);
        f32 fall = *(f32 *)(p + i * 0x60 + 0x1C);
        switch (p[i * 0x60 + 0x54]) {
        case 0: {
            u8 *q = p + i * 0x60;
            *(f32 *)(q + 0x48) = func_00388A28(*(f32 *)(q + 0x10), *(f32 *)(q + 0x14));
            *(f32 *)(q + 0x44) = 3.1415927f;
            q[0x54] = 1;
            *(s32 *)(q + 0x50) = (func_0037E208(10, 20));
            break;
        }
        case 1: {
            u8 *q;
            vec_add_ab(p + i * 0x60, p + i * 0x60, p + i * 0x60 + 0x10);
            q = p + i * 0x60;
            func_003886E8(q + 0x10, q + 0x10, 0.920000017f);
            if (func_00388398((s32 *)(q + 0x50))) {
                func_003886E8(&temp, q + 0x30, -radius);
                vec_add_ab(q + 0x20, &temp, q);
                *(f32 *)(q + 0x28) -= radius * 0.5f;
                *(f32 *)(q + 0x58) = 1.5707964f;
                *(f32 *)(q + 0x5C) = 3.1415927f / (w + w);
                q[0x54] = 2;
                *(s32 *)(q + 0x50) = 1200;
            }
            break;
        }
        case 2: {
            f32 angle, sine, height, vertical, linear;
            u8 *q;
            *(f32 *)(p + i * 0x60 + 0x28) -= fall;
            angle = angle_wrap(*(f32 *)(p + i * 0x60 + 0x5C) * w);
            sine = func_00388978(angle);
            linear = sine * 3.0f;
            if (sine >= 0.0f) {
                height = radius * (sqrt_asm(sine) + linear) * 0.25f;
            } else {
                height = radius * (-sqrt_asm(-sine) + linear) * 0.25f;
            }
            q = p + i * 0x60;
            vertical = radius * sine * sine * (*(f32 *)(q + 0x58) / 1.5707964f) * 0.5f;
            *(f32 *)(q + 0x44) = -(*(f32 *)(q + 0x58) * sine + 1.5707964f);
            *(f32 *)(q + 0x48) = -(*(f32 *)(q + 0x58) * func_00388978(angle_wrap((*(f32 *)(q + 0x5C) * w) * 2.0f)) + 1.5707964f);
            if (p[0x3D1]) flutter_hero_push((vu0_v4 *)(q + 0x20));
            func_003886E8(&temp, &D_L01_001D66E0, vertical);
            vec_add_ab(q, &temp, q + 0x20);
            func_003886E8(&temp, q + 0x30, height);
            vec_add_ab(q, &temp, q);
            if (fabs_asm(angle) < 0.1f) *(f32 *)(q + 0x58) = func_0037E250(30.0f, 60.0f) * 0.017453292f;
            if (*(f32 *)(q + 8) < *(f32 *)(p + 0x3D4) || func_00388398((s32 *)(q + 0x50))) {
                q[0x54] = 3;
                *(s32 *)(q + 0x50) = 60;
            }
            break;
        }
        case 3: {
            u8 *q = p + i * 0x60;
            *(f32 *)(q + 0x44) = (*(f32 *)(q + 0x44) + 1.5707964f) * 0.949999988f - 1.5707964f;
            q[0x55] = ((f32)*(s32 *)(q + 0x50) / 60.0f) * 127.0f;
            if (func_00388398((s32 *)(q + 0x50))) {
                *(s32 *)(q + 0x50) = 0;
                q[0x54] = 4;
            }
            break;
        }
        case 4:
            finished++;
            break;
        }
        {
            u8 *q = p + i * 0x60;
            *(f32 *)(q + 0xC) = w;
            *(f32 *)(q + 0x4C) = radius;
            *(f32 *)(q + 0x1C) = fall;
            *(f32 *)(q + 0x5C) += 1.0f;
        }
    }
    moby_set_state(m, 1, -1);
    if (finished == p[0x3D2]) {
        moby_set_state(m, 4, -1);
        func_003BD360(m);
    } else if (m[0x20] != 0 && m[0x20] != 4) {
        draw_callback2_add(flutter_pieces_draw, m);
    }
}
/* localdecomp:end func_L01_003D3818 */
