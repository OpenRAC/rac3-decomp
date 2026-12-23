#include "common.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004C4938;
typedef struct {
    V4_004C4938 v0;
    u8 pad10[0xF0 - 0x10];
    V4_004C4938 pos;
    u8 pad100[0x290 - 0x100];
    s32 w290;
    u8 pad294[0x25C0 - 0x294];
    void *p25C0;
    u8 pad25C4[8];
    s32 w25CC;
} G_004C4938;
typedef struct { u8 pad0[0x18]; s32 w18; s32 w1C; u8 pad20[0x20]; V4_004C4938 v40; } H_004C4938;

/* localdecomp:start func_L02_004C4938 */
#include "vu0.h"

extern G_004C4938 D_001A4BE0;
extern H_004C4938 D_L02_001E8040;
__asm__(".extern D_L02_001E8040, 16");
extern f32 func_L01_00511408(void *);
extern void func_L01_005110E8(f32 *, f32, f32, f32, s32);
extern f32 func_0038CED8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00511508(void *dst, void *src, f32 k);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D5630(void);
extern f32 func_L01_00511848(void *);
extern f32 func_0038CE68(void *, void *);

/* While the hero moves, probes ahead at two heights for a steep wall (50 degrees or more) and
   removes the part of his velocity going into it. use_facing probes along his facing instead of
   his velocity. */
void func_L02_004C4938(s32 use_facing)
{
    V4_004C4938 probe_from;
    V4_004C4938 probe_to;
    V4_004C4938 low_from;
    V4_004C4938 low_to;
    f32 probe_height;
    f32 probe_length;
    f32 wall_angle;
    f32 into_wall;
    s32 low_material;

    if (func_L01_00511408(&D_001A4BE0.pos) < 0.002f) {
        return;
    }
    probe_height = 0.395f;
    probe_length = 0.5f;
    if ((u32)(D_001A4BE0.w25CC - 0x11) < 2) {
        probe_height = 0.0f;
        probe_length = 0.7f;
    }
    func_L01_005110E8(&probe_from.x, 0.0f, 0.0f, probe_height, 1);
    func_L01_005110E8(&low_from.x, 0.0f, 0.0f, probe_height * 0.3f, 1);
    if (use_facing != 0 || func_0038CED8(&D_001A4BE0.pos) < 0.01f) {
        func_0038CF68(&probe_to, &D_001A4BE0.v0, probe_length);
        func_0038CF68(&low_to, &D_001A4BE0.v0, probe_length * 1.4f);
    } else {
        func_L01_00511508(&probe_to, &D_001A4BE0.pos, 0.0f);
        func_0038CF68(&probe_to, &probe_to, probe_length);
        func_0038CE20(&low_to, &probe_to, 1.4f);
    }
    vec_add_ba(&probe_to, &probe_to, &probe_from);
    vec_add_ab(&low_to, &low_to, &low_from);
    low_material = -1;
    if (func_003D3CB0(&low_from, &low_to, 2, D_001A4BE0.p25C0, 0) != 0 && D_L02_001E8040.w1C > 0) {
        low_material = func_003D5630();
    }
    wall_angle = 0.0f;
    if (func_003D3CB0(&probe_from, &probe_to, 2, D_001A4BE0.p25C0, 0) != 0 && D_L02_001E8040.w1C > 0) {
        wall_angle = func_L01_00511848(&D_L02_001E8040.v40);
    }
    if (wall_angle >= 0.87266463f || low_material == 8 || low_material == 12) {
        D_001A4BE0.w290 = D_L02_001E8040.w18;
        func_L01_00511508(&D_L02_001E8040.v40, &D_L02_001E8040.v40, 0.0f);
        func_0038CF68(&D_L02_001E8040.v40, &D_L02_001E8040.v40, 1.0f);
        into_wall = func_0038CE68(&D_L02_001E8040.v40, &D_001A4BE0.pos);
        if (into_wall < 0.0f) {
            func_0038CE20(&D_L02_001E8040.v40, &D_L02_001E8040.v40, -into_wall);
            vec_add_ba(&D_001A4BE0.pos, &D_001A4BE0.pos, &D_L02_001E8040.v40);
        }
    }
}
/* localdecomp:end func_L02_004C4938 */
