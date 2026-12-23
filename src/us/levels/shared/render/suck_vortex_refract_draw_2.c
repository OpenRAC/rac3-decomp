#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003693F8 (src/levels/shared/L01_00363E68.c). */
#include "common.h"
#include "vu0.h"
extern s32 func_003A3EF0(s32, unsigned long);
#include "vu0.h"
extern s32 func_003A3EF0(s32 a, unsigned long b);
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
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
typedef struct { u8 pad0[0x24]; f32 scale; } RedGlowClass;
typedef struct {
 u8 pad0[0x10]; s128 pos; u8 state; u8 pad21[3]; RedGlowClass *cls;
 u8 pad28[4]; f32 scale; u8 pad30[4]; u16 flags;
 u8 pad36[0x62]; s32 data; u8 pad9C[0x24]; s128 rot[3]; f32 angles[4];
} RedGlowMoby;
extern s128 camera_transform_us[];


/* localdecomp:start func_L01_003685F8 */
#include "vu0.h"
void red_glow_draw_us(RedGlowMoby *m) {
    extern f32 vec_distance_squared(void *, void *);
    extern s32 func_003894A0(s32, s32, f32);
    extern f32 func_0037E2A8(void);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern void func_003D3FA0(void *, s32, u32, s32, f32, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern void func_0037E2F0(void *, f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern void particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    vu0_v4 point;
    vu0_v4 velocity;
    s128 *position;
    f32 distance, fade, scale, size;
    s32 count, life;
    u32 color;
    distance = vec_distance_squared(camera_transform_us, &m->pos);
    if (distance > 1600.0f) return;
    if (distance > 1024.0f) { distance = sqrt_asm(distance) - 32.0f; fade = distance * 0.125f; }
    else fade = 0.0f;
    func_003A3EF0(0x47, 0x53001);
    scale = m->scale / m->cls->scale / 1.5f * 1.4f;
    color = func_003894A0(0x7FFF2020, 0x7F000000, fade);
    size = scale * 1.25f;
    position = &m->pos;
    func_003D3FA0(position, 0x39, color, 1, size, 0.05f, func_0037E2A8());
    color = func_003894A0(0x4FFF2020, 0x7F000000, fade);
    func_003D3FA0(position, 0x39, color, 1, size, 0.05f, func_0037E2A8());
    color = func_003894A0(0x7F503040, 0x7F000000, fade);
    func_003D3FA0(position, 0x31, color, 1, size, 0.05f, func_0037E2A8());
    count = rand_range_signed(2.0f, 5.0f);
    func_0037E2F0(&point, scale * 0.8f, scale);
    vec_add_ab(&point, &point, &m->pos);
    vec_sub_ab(&velocity, &m->pos, &point);
    func_00388830(&velocity, &velocity, 0.0125000011f);
    color = func_003894A0(0x00FF2020, 0xFF000000, fade);
    life = (func_0037E208(55, 70));
    particle_spawn_sprite(&point, &velocity, life, color, count, 0, 95, func_0037E250(0.025f, 0.04f) * 210000.0f,
        25200.0f, 0.0f, 6);
}
/* localdecomp:end func_L01_003685F8 */
