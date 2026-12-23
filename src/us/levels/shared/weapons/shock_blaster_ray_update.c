#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0036AB88 (src/levels/shared/L01_00363E68.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
#include "vu0.h"
extern void fe_func_003A4F28(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && *(u8 **)(slot_00366400(h) + 0xDC) == (self) && slot_00366400(h)[0xD0] != 0) { \
        fe_func_003A4F28(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || *(u8 **)(slot_00366400(h) + 0xDC) != (self) || slot_00366400(h)[0xD0] == 0)
#include "vu0.h"
typedef struct {
    u8 pad[0x1200];
    u8 *p1200;
    u8 pad2[0x24];
    s32 mode1228;
} RefractorHeldItemView;
extern RefractorHeldItemView hero_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
extern s32 func_00388398(void *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
typedef struct {
    u8 p0[0x80];
    s128 x80;
    u8 p90[0x1210 - 0x90];
    s32 x1210;
    u8 p1214[0x1220 - 0x1214];
    s32 x1220;
    u8 p1224[0x16B0 - 0x1224];
    s32 x16B0;
    u8 p16B4[0x25C0 - 0x16B4];
    u8 *x25C0;
    s32 x25C4;
    u8 p25C8[0x25ED - 0x25C8];
    u8 x25ED;
    u8 p25EE[0x2874 - 0x25EE];
    s16 x2874;
} H_00369700;
#define H369700 (*(H_00369700 *)&D_001A4BE0)
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_00369CC0 */
#include "vu0.h"
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern u8 *sparkle_textures_us[];
extern u8 *particle_type_textures_us[];
void shock_blaster_ray_update_us(u8 *obj) {
    extern void func_003BFC18(void *, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 func_00388398(void *);
    extern void func_003BD360(void *);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_0037E1D8(s32);
    extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void shock_blaster_ray_ribbon(u8 *);
    extern void draw_callback_add(void (*)(u8 *), u8 *);
    extern f32 func_0037E250(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern void func_003886C0(void *, void *, void *, f32);
    vu0_v4 samples[3];
    vu0_v4 head, point;
    u8 *state = *(u8 **)(obj + 0x68);
    u8 *particle;
    s32 rotation, count, i;
    f32 t, angle, size;
    samples[0] = *(vu0_v4 *)(obj + 0x10);
    func_003BFC18(obj + 0x10, &samples[1], 1);
    samples[2] = *(vu0_v4 *)(obj + 0x10);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(obj + 0x10, obj + 0x10);
        vec_copy_unless_flag(state + 0x50, state + 0x50);
        vec_copy_unless_flag(state, state);
    }
    if (obj[0x20] == 0) {
        vec_add_ab(state + 0x50, state + 0x50, state + 0x20);
        if (func_00388398(state + 0x38)) {
            func_003BD360(obj);
            return;
        }
        func_00388830(&head, state + 0x20, -0.5f);
        vec_add_ba(&head, obj + 0x10, &head);
        rotation = func_0037E1D8(255);
        particle = particle_spawn_flame(&head, zero_vector_us_l01, 2, 0x202080, rotation, 32, 16, 420000.0f, 420000.0f, 0.0f, 2);
        if (particle) particle[2] = *sparkle_textures_us[0];
        rotation = (rotation + 128) % 255;
        particle = particle_spawn_flame(&head, zero_vector_us_l01, 2, 0x204080, rotation, 32, 16, 420000.0f, 420000.0f, 0.0f, 2);
        if (particle) particle[2] = *sparkle_textures_us[0];
        draw_callback_add(shock_blaster_ray_ribbon, obj);
        for (i = 1; i >= 0; i--) {
            s32 spin;
            f32 len;
            t = func_0037E250(0.0f, 1.0f);
            func_003886C0(&point, state, &head, t);
            spin = func_0037E1D8(255);
            angle = -(*(f32 *)(state + 0x60) * 180.0f / 3.1415927410125732f);
            size = 1.8f - angle * 0.01f * 5.0f;
            count = (s32)(t * 20.0f - angle);
            if (count >= 10) count = 9;
            else if (count <= 1) count = 2;
            point.x += rand_range_signed(0.0f, 0.04f);
            point.y += rand_range_signed(0.0f, 0.04f);
            point.z += rand_range_signed(0.0f, 0.04f);
            len = size * 0.2f * 210000.0f;
            count = (count);
            angle = angle * 5.0f * 0.000277777785f;
            { u8 *spark = particle_spawn_flame(&point, state + 0x20, count, 0xFF1010, spin, 48, 0, size * 210000.0f, len, angle, 2);
            if (spark) spark[2] = *particle_type_textures_us[91]; }
            size *= 0.5f;
            len = size * 0.2f * 210000.0f;
            { u8 *spark = particle_spawn_flame(&point, state + 0x20, count, 0x808080, spin, 48, 0, size * 210000.0f, len, angle, 2);
            if (spark) spark[2] = *particle_type_textures_us[91]; }
        }
    }
    if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f ||
        *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f ||
        *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) func_003BD360(obj);
}
/* localdecomp:end func_L01_00369CC0 */
