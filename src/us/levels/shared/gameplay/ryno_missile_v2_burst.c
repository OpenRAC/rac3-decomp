/* NTSC-U counterpart of func_L01_003DD9C8 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"
typedef struct { u8 pad[0x6C]; f32 scale; u8 pad70[0x80]; } Row_003DD9C8;
extern void func_L01_00443648(void *, void *, s32, f32, f32, f32, s32, s32, s32);
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_003DBDA0;
#include "vu0.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_003DBDA0;
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_003DBDA0 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_003DBDA0;
extern u8 D_00142657[];
extern Row_003DD9C8 D_L01_002C5640[];
extern f32 D_L01_001D66B0;
void func_L01_003DBDA0(u8 *owner, f32 *origin) {
    extern f32 func_00388A28(f32, f32);
    extern void func_L01_00443648(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_L01_00440918(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern u8 *func_L01_00466F98(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_L01_0046D570(void *, s32, s32, s32, s32, void *, s32, s32, s32, s32, f32, f32);
    vu0_v4 delta;
    f32 velocity[4], point[4];
    f32 heading, speed, pitch, angle;
    Row_003DD9C8 *row;
    f32 *v, *p;
    s32 spin, i;
    vec_sub_ab(&delta, &D_L01_001E2A40_003DBDA0, origin);
    heading = func_00388A28(delta.x, delta.y);
    row = &D_L01_002C5640[D_00142657[0]];
    func_L01_00443648(owner, origin, 0x08110000, 1.25f, row->scale, 1.0f, 0, 1, 0);
    p = point;
    v = velocity;
    for (i = 0; i < 4; i++) {
        speed = func_0037E250(0.5f, 1.0f);
        spin = (s32)func_L01_00440918(1.0f, 2.0f);
        func_0037E250(0.05f, 0.2f);
        {
            f32 units = 210000.0f;
            pitch = func_0037E250(0.0f, 1.3962633609771729f);
            angle = func_00389380(heading, func_L01_00440918(0.0f, 1.3962633609771729f));
            func_0037E4B8(v, speed * 0.0166666675f, angle, pitch);
            point[0] = origin[0] + func_L01_00440918(0.0f, 0.1f);
            point[1] = origin[1] + func_L01_00440918(0.0f, 0.1f);
            point[2] = origin[2] + func_L01_00440918(0.0f, 0.1f);
            func_L01_00466F98(p, v, 30, 127, 0x20207F, spin, func_0037E250(0.05f, 0.2f) * units, 500.0f, 1.0f, 0.0f, 1.0f);
        }
    }
    func_L01_0046D570(origin, 80, 0x64A0A0FF, 2, 4, &D_L01_001D66B0, 0, 1, 6, 1, 0.1f, 1.05f);
    func_L01_0046D570(origin, 60, 0x3C0A32F7, 2, 0, &D_L01_001D66B0, 0, 0, 6, 1, 0.4f, 2.05f);
    func_L01_0046D570(origin, 80, 0x320A32F7, 0, 2, &D_L01_001D66B0, 0, 4, 6, 1, 0.15f, 1.65f);
    func_L01_0046D570(origin, 54, 0x3C0014F7, 2, 0, &D_L01_001D66B0, 3, 0, 6, 1, 0.5f, 2.35f);
    func_L01_0046D570(origin, 54, 0x1E0014F7, 1, -2, &D_L01_001D66B0, 3, 4, 6, 1, 0.3f, 1.75f);
}
/* localdecomp:end func_L01_003DBDA0 */
