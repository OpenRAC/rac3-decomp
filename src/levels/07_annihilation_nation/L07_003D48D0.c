#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L07_003D48D0 */
/* Adapted from func_L07_003D48D0, the level 6 sibling. */
typedef struct UV_003D48D0 { f32 u, v; } UV_003D48D0;
typedef struct Quad_003D48D0 {
    u8 vertices[0x50];
    UV_003D48D0 uv[4];
    unsigned long regs[4];
} Quad_003D48D0;
typedef struct Context_003D48D0 { u8 bytes[0x40]; } Context_003D48D0;
typedef struct State_003D48D0 { s32 timer; } State_003D48D0;
typedef struct Moby_003D48D0 {
    u8 pad0[0x20]; u8 state;
    u8 pad21[0x47]; State_003D48D0 *data;
    u8 pad6C[0x3E]; s16 type;
    u8 padAC[0x44]; f32 angle;
} Moby_003D48D0;
extern f32 D_L07_001DE7C8[] __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE7C8, 32");
extern f32 D_L07_001DE7CC[] __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE7CC, 28");
extern void func_0038D2A0(Context_003D48D0 *);
extern unsigned long func_00389598(s32);
extern void func_L06_00359C38(u8 *a0, s32 a1, s32 a2, f32 f);
extern void func_L06_00359B60(u8 *a0, u8 *a1, f32 scale, f32 angle);
extern void func_003D2DA0(Quad_003D48D0 *, Context_003D48D0 *, s32);
extern void func_L06_00359CA8(s32 arg0, s32 arg1);
/* Draws the landing marker of a mortar shell: textured quads that close in, pulse and turn red
   while the marker state runs, then stay red while the shell is on its way down. */
void func_L07_003D48D0(Moby_003D48D0 *moby) {
    Quad_003D48D0 quad;
    Context_003D48D0 transform;
    State_003D48D0 *pvars;
    f32 progress, blend, fade;
    s32 i;
    if (!moby || moby->state == 0xFE || moby->state == 0xFD) return;
    if (moby->type != 0x1C81) return;
    pvars = moby->data;
    if (moby->state < 3) return;
    if (moby->state == 3) progress = 1.0f - (f32)pvars->timer / 60.0f;
    else progress = 1.0f;
    func_0038D2A0(&transform);
    quad.regs[1] = func_00389598(0x27);
    quad.regs[2] = 0xFF9000000260UL;
    quad.regs[3] = 0x8000000044UL;
    quad.regs[0] = 0;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u = D_L07_001DE7C8[i * 2];
        quad.uv[i].v = D_L07_001DE7CC[i * 2];
    }
    switch (moby->state) {
    case 3:
        if (progress >= 0.0f && progress < 0.5f) {
            blend = (progress - 0.0f) * 2.0f;
            func_L06_00359C38((u8 *)&quad, 0x20A0A0A0, 0x80A0A0A0, blend);
            fade = 1.0f - blend;
            func_L06_00359B60((u8 *)pvars, (u8 *)&quad, 0.8f + fade * 0.8f * 0.5f, moby->angle + fade * 0.7853981852531433f);
            func_003D2DA0(&quad, &transform, 0);
            func_L06_00359B60((u8 *)pvars, (u8 *)&quad, 0.8f - fade * 0.8f * 0.5f, moby->angle + fade * -0.7853981852531433f);
            func_003D2DA0(&quad, &transform, 0);
        }
        if (progress >= 0.5f && progress < 0.9f) {
            blend = (progress - 0.5f) / 0.3999999761581421f;
            func_L06_00359C38((u8 *)&quad, 0x60A0A0A0, 0x00A0A0A0, blend);
            func_L06_00359B60((u8 *)pvars, (u8 *)&quad, 0.8f + blend * 0.8f * 0.05f, moby->angle);
            func_003D2DA0(&quad, &transform, 0);
        }
        if (progress >= 0.5f && progress < 1.0f) {
            blend = (progress - 0.5f) * 2.0f;
            func_L06_00359C38((u8 *)&quad, 0x80FFFFFF, 0x00808080, blend);
            func_L06_00359B60((u8 *)pvars, (u8 *)&quad, 0.8f + blend * 0.8f * 0.25f, moby->angle + blend * 0.2617993950843811f);
            func_003D2DA0(&quad, &transform, 0);
            func_L06_00359B60((u8 *)pvars, (u8 *)&quad, 0.8f - blend * 0.8f * 0.25f, moby->angle + blend * -0.2617993950843811f);
            func_003D2DA0(&quad, &transform, 0);
        }
        if (progress >= 0.5f && progress < 0.7f) {
            func_L06_00359C38((u8 *)&quad, 0x10808080, 0x800000FF, (progress - 0.5f) / 0.19999998807907104f);
            func_L06_00359B60((u8 *)pvars, (u8 *)&quad, 0.8f, moby->angle);
            func_003D2DA0(&quad, &transform, 0);
        }
        if (progress < 0.7f) break;
    case 4:
    case 5:
        func_L06_00359CA8((s32)&quad, 0x800000FF);
        func_L06_00359B60((u8 *)pvars, (u8 *)&quad, 0.8f, moby->angle);
        func_003D2DA0(&quad, &transform, 0);
        break;
    }
}
/* localdecomp:end func_L07_003D48D0 */

/* localdecomp:start func_L07_003D4DB8 */
typedef struct { s32 id; u8 pad4[4]; u8 stage; u8 pad9[0x24 - 9]; s32 index; f32 progress; } Vars_003D4DB8;
extern u8 *D_L07_001DF41C_003D4DB8[] __attribute__((section(".sdata")));
extern void func_L07_003D5008(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_00456230(u8 *, s32);
extern s32 func_L07_00334868(s32);
extern void func_L07_003D51D8(u8 *);

/* Update for a five-segment mechanism that opens and then raises a linked moby. vars->stage is
   the requested position (1, 2 or 3); states 4 to 7 move progress between the positions 0, 1 and
   2. */
void func_L07_003D4DB8(u8 *moby) {
    Vars_003D4DB8 *pvars;
    func_L07_003D5008(moby);
    pvars = *(Vars_003D4DB8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        if (pvars->stage >= 2) func_L01_004450F0(moby, 4, -1);
        break;
    case 2:
        if (pvars->stage >= 3) func_L01_004450F0(moby, 6, -1);
        if (pvars->stage < 2) func_L01_004450F0(moby, 5, -1);
        break;
    case 3:
        if (func_L01_004561B8(moby)) func_L01_00456230(D_L07_001DF41C_003D4DB8[0] + (pvars->index << 8), 1);
        if (func_L07_00334868(pvars->id) != 4) func_L01_00456230(D_L07_001DF41C_003D4DB8[0] + (pvars->index << 8), 0);
        if (pvars->stage < 3) {
            func_L01_00456230(D_L07_001DF41C_003D4DB8[0] + (pvars->index << 8), 0);
            func_L01_004450F0(moby, 7, -1);
        }
        break;
    case 4:
        pvars->progress += 0.012f;
        if (pvars->progress >= 1.0f) {
            pvars->progress = 1.0f;
            func_L01_004450F0(moby, 2, -1);
        }
        func_L07_003D51D8(moby);
        break;
    case 5:
        pvars->progress -= 0.012f;
        if (pvars->progress <= 0.0f) {
            pvars->progress = 0.0f;
            func_L01_004450F0(moby, 1, -1);
        }
        func_L07_003D51D8(moby);
        break;
    case 6:
        pvars->progress += 0.012f;
        if (pvars->progress >= 2.0f) {
            pvars->progress = 2.0f;
            func_L01_004450F0(moby, 3, -1);
        }
        func_L07_003D51D8(moby);
        break;
    case 7:
        pvars->progress -= 0.012f;
        if (pvars->progress <= 1.0f) {
            pvars->progress = 1.0f;
            func_L01_004450F0(moby, 2, -1);
        }
        func_L07_003D51D8(moby);
        break;
    }
}
/* localdecomp:end func_L07_003D4DB8 */
