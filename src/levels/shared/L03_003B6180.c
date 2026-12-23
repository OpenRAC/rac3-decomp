#include "common.h"

/* localdecomp:start func_L03_003B6180 */
typedef struct {
    u8 pad0[0x24];
    s32 state;
    u8 pad28[0xC];
    f32 angle;
    f32 f38;
    f32 f3C;
} B6180Data_003B6180;

typedef struct {
    u8 pad0[0x10];
    u8 pos[0x58];
    B6180Data_003B6180 *data;
} B6180Obj_003B6180;

extern f32 func_0038DAB8(f32 a, f32 b);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L03_0034B248_003B6180(void *, void *);
extern void func_003D9508(u8 *, s32, s32, s32, f32, f32, f32);
extern u8 D_L03_001E1DC8_003B6180[];
extern f32 D_L03_001DE9FC_003B6180;
__asm__(".extern D_L03_001DE9FC_003B6180, 4");
extern f32 D_L03_001DEA00_003B6180;
__asm__(".extern D_L03_001DEA00_003B6180, 4");
extern f32 D_L03_001DEA04_003B6180;
__asm__(".extern D_L03_001DEA04_003B6180, 4");
extern s32 D_L03_001DEA10_003B6180;
__asm__(".extern D_L03_001DEA10_003B6180, 4");
extern s32 D_L03_001DEA14_003B6180;
__asm__(".extern D_L03_001DEA14_003B6180, 4");
extern s32 D_L03_001DEA18_003B6180;
__asm__(".extern D_L03_001DEA18_003B6180, 4");
extern s32 D_L03_001DEA1C_003B6180;
__asm__(".extern D_L03_001DEA1C_003B6180, 4");
extern f32 D_L03_001DEA20_003B6180;
__asm__(".extern D_L03_001DEA20_003B6180, 4");
extern s32 D_L03_001DEA24_003B6180;
__asm__(".extern D_L03_001DEA24_003B6180, 4");
extern s32 D_L03_001DEA28_003B6180;
__asm__(".extern D_L03_001DEA28_003B6180, 4");
extern s32 D_L03_001DEA2C_003B6180;
__asm__(".extern D_L03_001DEA2C_003B6180, 4");

/* Draw callback of a ring projectile: emits its particles and draws its two counter-spinning
   billboards, pulsing in size for kind 6, then advances the spin. */
void func_L03_003B6180(B6180Obj_003B6180 *moby)
{
    B6180Data_003B6180 *vars = moby->data;
    f32 angle;
    f32 size;

    angle = func_0038DAB8(0.0f, vars->angle * 0.017453292f);
    if (vars->state == 0 || vars->state == 3 || vars->state == 6) {
        func_L03_0034B248_003B6180(D_L03_001E1DC8_003B6180, moby);
        if (vars->state == 6) {
            if (func_003C4138(&vars->f38, vars->f3C, D_L03_001DEA04_003B6180) == 0.0f) {
                if (vars->f3C == D_L03_001DE9FC_003B6180) {
                    vars->f3C = D_L03_001DEA00_003B6180;
                } else {
                    vars->f3C = D_L03_001DE9FC_003B6180;
                }
            }
            func_003D9508(moby->pos, D_L03_001DEA28_003B6180, D_L03_001DEA2C_003B6180, 1, vars->f38, 0.0f, -angle);
            func_003D9508(moby->pos, D_L03_001DEA24_003B6180, D_L03_001DEA2C_003B6180, 1, vars->f38 * 0.9f, 0.0f, angle);
        }
    } else {
        size = D_L03_001DEA20_003B6180;
        func_L03_0034B248_003B6180(D_L03_001E1DC8_003B6180, moby);
        func_003D9508(moby->pos, D_L03_001DEA1C_003B6180, D_L03_001DEA14_003B6180, 1, size, 0.0f, -angle);
        func_003D9508(moby->pos, D_L03_001DEA18_003B6180, D_L03_001DEA10_003B6180, 1, size, 0.0f, angle);
    }
    vars->angle += 1.0f;
    if (359.0f < vars->angle) {
        vars->angle = 0.0f;
    } else if (vars->angle < 0.0f) {
        vars->angle = 359.0f;
    }
}
/* localdecomp:end func_L03_003B6180 */
