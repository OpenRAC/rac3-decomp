#include "common.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_4D1678;
typedef struct {
    V4_4D1678 v0;
    u8 pad10[0xF0 - 0x10];
    V4_4D1678 pos;
    u8 pad100[0x290 - 0x100];
    s32 w290;
    u8 pad294[0x25C0 - 0x294];
    void *p25C0;
    u8 pad25C4[8];
    s32 w25CC;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 b25E4;
} G_4D1678;
typedef struct { u8 pad0[0x18]; s32 w18; s32 w1C; u8 pad20[0x20]; V4_4D1678 v40; } H_4D1678;

/* localdecomp:start func_L23_004D1678 */
#include "vu0.h"
extern G_4D1678 D_001A4BE0;
extern H_4D1678 D_L23_001E8780;
__asm__(".extern D_L23_001E8780, 16");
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

/* Stops the hero moving into walls: casts two lines ahead at different heights and, on a steep
   hit or material 8 or 12, removes the part of the velocity that points into the surface. With
   `force` set, or when nearly still, the lines follow the facing direction. */
void func_L23_004D1678(s32 force)
{
    V4_4D1678 upper_start;
    V4_4D1678 upper_end;
    V4_4D1678 lower_start;
    V4_4D1678 lower_end;
    f32 height;
    f32 reach;
    f32 surface_angle;
    f32 into_wall;
    s32 material;

    if (func_L01_00511408(&D_001A4BE0.pos) < 0.002f) {
        return;
    }
    height = 0.395f;
    reach = 0.5f;
    if ((u32)(D_001A4BE0.w25CC - 0x11) < 2) {
        height = 0.0f;
        reach = 0.7f;
    } else if (D_001A4BE0.b25E4 == 1) {
        height = 0.35f;
        reach = 0.27f;
    } else if (D_001A4BE0.b25E4 == 2) {
        height = 0.75f;
        reach = 3.75f;
    }
    func_L01_005110E8(&upper_start.x, 0.0f, 0.0f, height, 1);
    func_L01_005110E8(&lower_start.x, 0.0f, 0.0f, height * 0.3f, 1);
    if (force != 0 || func_0038CED8(&D_001A4BE0.pos) < 0.01f) {
        func_0038CF68(&upper_end, &D_001A4BE0.v0, reach);
        func_0038CF68(&lower_end, &D_001A4BE0.v0, reach * 1.4f);
    } else {
        func_L01_00511508(&upper_end, &D_001A4BE0.pos, 0.0f);
        func_0038CF68(&upper_end, &upper_end, reach);
        func_0038CE20(&lower_end, &upper_end, 1.4f);
    }
    vec_add_ba(&upper_end, &upper_end, &upper_start);
    vec_add_ab(&lower_end, &lower_end, &lower_start);
    material = -1;
    if (func_003D3CB0(&lower_start, &lower_end, 2, D_001A4BE0.p25C0, 0) != 0 && D_L23_001E8780.w1C > 0) {
        material = func_003D5630();
    }
    surface_angle = 0.0f;
    if (func_003D3CB0(&upper_start, &upper_end, 2, D_001A4BE0.p25C0, 0) != 0 && D_L23_001E8780.w1C > 0) {
        surface_angle = func_L01_00511848(&D_L23_001E8780.v40);
    }
    if (surface_angle >= 0.87266463f || material == 8 || material == 12) {
        D_001A4BE0.w290 = D_L23_001E8780.w18;
        func_L01_00511508(&D_L23_001E8780.v40, &D_L23_001E8780.v40, 0.0f);
        func_0038CF68(&D_L23_001E8780.v40, &D_L23_001E8780.v40, 1.0f);
        into_wall = func_0038CE68(&D_L23_001E8780.v40, &D_001A4BE0.pos);
        if (into_wall < 0.0f) {
            func_0038CE20(&D_L23_001E8780.v40, &D_L23_001E8780.v40, -into_wall);
            vec_add_ba(&D_001A4BE0.pos, &D_001A4BE0.pos, &D_L23_001E8780.v40);
        }
    }
}
/* localdecomp:end func_L23_004D1678 */
