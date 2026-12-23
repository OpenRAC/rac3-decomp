#include "common.h"

/* declared by functions of L39_0054A250.c, which this file was cut from */
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x80 - 0x2C];
} T_0054A250;
extern s32 func_L39_00648AE0(void *, s32);
extern T_0054A250 D_L39_0049C890[];
typedef int u128_0054C2B0 __attribute__((mode(TI)));
extern void func_0038CE20(u128_0054C2B0 *, u128_0054C2B0 *, f32);

/* localdecomp:start func_L39_0054C400 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[2];
    f32 f24;
    u8 pad28[0x58];
} E_0054C400;
typedef struct {
    u8 pad0[0x58];
    u8 *p58;
    f32 f5C;
} P_0054C400;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x48];
    P_0054C400 *p68;
} M_0054C400;
extern u8 D_L39_00242930[8];
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_L39_005B4398(s32);
extern void func_L01_00443B88(void *, f32, f32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns flame particles along the stretch the rocket moved this frame, from from_pos to its
   position. detail 2 and 3 thin them out for rockets far from the camera. */
void func_L39_0054C400(M_0054C400 *rocket, vu0_v4 *from_pos, s32 detail) {
    vu0_v4 base;
    vu0_v4 *base_ptr = &base;
    vu0_v4 point;
    vu0_v4 offset;
    vu0_v4 spawn_pos;
    vu0_v4 step;
    P_0054C400 *pvars;
    s32 h = 4;
    f32 speed;
    f32 count_f;
    f32 size;
    s32 count;
    s32 i;
    s32 spin;

    *base_ptr = *from_pos;
    pvars = rocket->p68;
    speed = (func_L39_00648AE0(pvars->p58, h) ? &((E_0054C400 *)D_L39_0049C890)[((E_0054C400 *)D_L39_0049C890)[h].b21] : &((E_0054C400 *)D_L39_0049C890)[h])->f24 *
          0.020000001f;
    count = speed / 0.1f;
    switch (detail) {
    case 2:
        count = count * 0.6f;
        break;
    case 3:
        count = count * 0.3f;
        break;
    }
    count_f = count;
    point = *base_ptr;
    vec_sub_ab(&offset, &rocket->pos, base_ptr);
    func_0038CF68(&offset, &offset, speed / count_f);
    func_0038CE20((u128_0054C2B0 *)&step, (u128_0054C2B0 *)&offset, 1.0f / count_f);
    for (i = 0; i < count; i++) {
        size = func_L39_005B4410(0.1f, 0.3f) * pvars->f5C;
        spin = func_L39_005B4398(0xFF);
        func_L01_00443B88(&spawn_pos, 0.0f, 0.1f);
        vec_add_ab(&spawn_pos, &spawn_pos, &point);
        func_L01_0046FB40(&spawn_pos, D_L39_00242930, 0xC, 0x80FFFFFF, spin, 0x20, 0, size * 210000.0f, size * 0.2f * 210000.0f, 0.0f, 0);
        vec_add_ab(&point, &point, &step);
    }
}
/* localdecomp:end func_L39_0054C400 */
