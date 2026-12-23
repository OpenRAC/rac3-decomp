#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of PAL func_L07_003CCAF0. */
/* localdecomp:start func_L07_003CB0D8 */
typedef int Quad_3CCAF0 __attribute__((mode(TI)));
typedef struct BladeBotMoby {
    u8 pad0[0x10];
    Quad_3CCAF0 pos;
    u8 pad20[0x68 - 0x20];
    u8 *vars;
    u8 pad6C[0xF0 - 0x6C];
    Quad_3CCAF0 qF0;
} BladeBotMoby;
typedef struct BladeBotVars {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x44 - 0x36];
    u8 b44, b45, b46;
    u8 pad47[0x150 - 0x47];
    f32 f150, f154, f158, f15C, f160;
    u8 pad164[0x17C - 0x164];
    f32 f17C, f180, f184;
    u8 pad188[0x280 - 0x188];
    Quad_3CCAF0 q280;
    Quad_3CCAF0 q290;
    u8 pad2A0[0x400 - 0x2A0];
    s32 w400;
    u8 pad404[0x40C - 0x404];
    s32 w40C;
} BladeBotVars;
extern void moby_set_class(void *, s32);
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void blade_bot_deactivate(void *);

void blade_bot_init_us(BladeBotMoby *obj) {
    BladeBotVars *vars = (BladeBotVars *)obj->vars;
    u8 *p;
    u8 *q;
    s32 height;
    s32 k;
    f32 scale;

    moby_set_class(obj, 0x1769);
    k = arena_get_mode();
    p = (u8 *)vars + 0x30;
    scale = annihilation_mode_scale(k);
    height = (f32)vars->h34 * scale;
    *(s16 *)(p + 4) = height;
    vars->f30 = (f32)(s16)height;
    p[0x14] = (f32)vars->b44 * scale;
    p[0x15] = (f32)vars->b45 * scale;
    p[0x16] = (f32)vars->b46 * scale;
    if (k == 1) {
        moby_class_change(obj, 0x1D8B, 0x1769);
    }
    q = (u8 *)vars + 0x70;
    p[0x28] = 0x14;
    p[0x2A] = 0xE;
    *(f32 *)(p + 0x10) = 1.25f;
    p[9] = 0;
    p[0xF] = 0;
    *(f32 *)(q + 0x30) = 0.5f;
    *(f32 *)(q + 0x34) = 0.5f;
    *(f32 *)(q + 0x3C) = 0.15f;
    q[0x48] = 0xFF;
    q[0x10] = 2;
    if (vars->w40C != -1) {
        q[0x7B] = 0x1A;
        q[0x11] = 0x12;
        q[0x78] = 0;
        q[0x6C] = 0;
        q[0x6D] = 0;
        q[0x12] = 0x12;
        q[0x79] = 0;
        q[0x6E] = 0;
        q[0x6F] = 0;
    }
    vars->f150 = 0.65f;
    vars->f154 = 0.15f;
    vars->f158 = 0.5f;
    vars->f15C = 1.5f;
    vars->f160 = 1.48352981f;
    vars->f180 = 0.34906584f;
    vars->f17C = 0.0027222224f;
    vars->f184 = 0.2f;
    walker_set_params(obj, 0.0022222223f, 0.041666668f, 0.0034906587f, 0.104719765f);
    vars->w400 = 0;
    vars->q280 = obj->pos;
    vars->q290 = obj->qF0;
    blade_bot_deactivate(obj);
}
/* localdecomp:end func_L07_003CB0D8 */
