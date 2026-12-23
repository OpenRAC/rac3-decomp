#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_00326A80 (src/levels/shared/L02_00326430.c) */
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x60 - 0x1C];
    f32 f60;
    f32 f64;
    f32 f68;
} TitaniumBoltSpinVars;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} TitaniumBoltClass;
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x20 - 0x1C];
    u8 b20;
    u8 pad2[0x24 - 0x21];
    TitaniumBoltClass *cls;
    u8 pad3[0x2C - 0x28];
    f32 f2C;
    u8 pad4[0x68 - 0x30];
    TitaniumBoltSpinVars *st;
    u8 pad5[0xF0 - 0x6C];
    f32 fF0;
    f32 fF4;
    f32 fF8;
    f32 fFC;
} TitaniumBoltMoby;
extern void titanium_bolt_spawn_sparkles_us(TitaniumBoltMoby *a0);
extern int func_0037E1D8(int);
#include "vu0.h"

/* localdecomp:start func_L02_003261F0 */
#include "vu0.h"
extern void func_003886E8(void *, void *, float);
extern void func_003BDA38(void *, int, void *);
extern void vec_random_direction_length(void *, float, float);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern float D_001A4CC8 __attribute__((section(".data")));
extern float titanium_bolt_sparkle_speed_min_us;
extern float D_L02_001DC968_003261F0;
extern float titanium_bolt_sparkle_jitter_min_us;
extern float titanium_bolt_sparkle_jitter_max_us;
extern int titanium_bolt_sparkle_life_us;
extern int titanium_bolt_first_sparkle_colour_us;
extern int titanium_bolt_extra_sparkle_colour_us;
extern float titanium_bolt_first_sparkle_size_us;
extern float titanium_bolt_extra_sparkle_size_us;
__asm__(".extern D_L02_001DC964, 4");
__asm__(".extern D_L02_001DC968_003261F0, 4");
__asm__(".extern D_L02_001DC96C, 4");
__asm__(".extern D_L02_001DC970, 4");
__asm__(".extern D_L02_001DC974, 4");
__asm__(".extern D_L02_001DC978, 4");
__asm__(".extern D_L02_001DC97C, 4");
__asm__(".extern D_L02_001DC980, 4");
__asm__(".extern D_L02_001DC984, 4");

void titanium_bolt_spawn_sparkles_us(TitaniumBoltMoby *a0)
{
    vu0_v4 m, v1, v2;
    int i;

    if (a0->b20 == 1) {
        func_003886E8(&m, a0, 0.0009765625f);
    } else {
        func_003BDA38(a0, 0, &m);
        if (m.z < D_001A4CC8) return;
    }

    vec_random_direction_length(&v1, titanium_bolt_sparkle_speed_min_us * 0.016666668f, D_L02_001DC968_003261F0 * 0.016666668f);
    i = 2;
    particle_spawn_drift(&m, &v1, titanium_bolt_first_sparkle_colour_us, titanium_bolt_first_sparkle_size_us, titanium_bolt_sparkle_life_us, func_0037E1D8(0xFF) & 0xFF, 0, 0x40, 0);
    do {
        i--;
        vec_random_direction_length(&v2, titanium_bolt_sparkle_jitter_min_us * 0.016666668f, titanium_bolt_sparkle_jitter_max_us * 0.016666668f);
        vec_add_ab(&v1, &v1, &v2);
        particle_spawn_drift(&m, &v1, titanium_bolt_extra_sparkle_colour_us, titanium_bolt_extra_sparkle_size_us, titanium_bolt_sparkle_life_us, func_0037E1D8(0xFF) & 0xFF, 0, 0x40, 0);
    } while (i >= 0);
}
/* localdecomp:end func_L02_003261F0 */
