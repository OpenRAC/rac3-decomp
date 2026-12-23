#include "common.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L34_003BB648, with 60 Hz movement and effect timing. */
/* localdecomp:start func_L34_003B9968 */
typedef struct {
    f32 f0;
    f32 f4;
    s32 f8;
} DropObjectVars;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} C_003BB648;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} DropObjectHeroPosition;

typedef struct {
    u8 pad0[0x80];
    DropObjectHeroPosition pos;
    u8 pad90[0x360 - 0x90];
    s32 f360;
} DropObjectHeroView;

extern DropObjectHeroView hero_us;
extern s16 D_001A4DC0[];
extern C_003BB648 D_L34_001E24C0;
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 fabsf(f32);

void drop_once_object_update_vidcomic3_us(u8 *a0) {
    DropObjectVars *v = *(DropObjectVars **)(a0 + 0x68);

    switch (a0[0x20]) {
    case 0:
        if (func_0037E0F0(&hero_us.pos, v->f8, 0) && hero_us.f360 != 0
            && fabsf(*(f32 *)(a0 + 0x10) - hero_us.pos.x) > 2.5f) {
            moby_set_state(a0, 1, -1);
        }
        break;
    case 1:
        D_001A4DC0[0] = 2;
        v->f4 += 0.011111111f;
        *(f32 *)(a0 + 0x18) -= v->f4;
        if (*(f32 *)(a0 + 0x18) < v->f0) {
            func_0039FE80(0, 0, a0);
            D_L34_001E24C0.f40 = 0.07f;
            D_L34_001E24C0.f48 = 37;
            D_L34_001E24C0.f2C = 0;
            *(f32 *)(a0 + 0x18) = v->f0;
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_L34_003B9968 */
