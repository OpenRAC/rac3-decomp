#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[0x18];
    f32 unk_18;
    u8 pad1[0x60 - 0x1C];
    f32 unk_60;
    f32 unk_64;
    f32 unk_68;
} TitaniumBoltSpinVars;
typedef struct {
    u8 pad0[0x24];
    f32 unk_24;
} TitaniumBoltClass;
typedef struct {
    u8 pad0[0x18];
    f32 unk_18;
    u8 pad1[0x20 - 0x1C];
    u8 state;
    u8 pad2[0x24 - 0x21];
    TitaniumBoltClass *cls;
    u8 pad3[0x2C - 0x28];
    f32 scale;
    u8 pad4[0x68 - 0x30];
    TitaniumBoltSpinVars *st;
    u8 pad5[0xF0 - 0x6C];
    f32 unk_F0;
    f32 unk_F4;
    f32 unk_F8;
    f32 unk_FC;
} TitaniumBoltMoby;
extern void titanium_bolt_spawn_sparkles_us(TitaniumBoltMoby *a0);
extern int rand_below_us(int);
#include "vu0.h"

/* localdecomp:start func_L02_003261F0 */
#include "vu0.h"
extern void vec_scale_us(void *, void *, float);
extern void moby_point_position_us(void *, int, void *);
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

/* Spawns four sparkle particles at the bolt: one with a random velocity and three more that each
   add some jitter to it. Outside state 1 nothing spawns below the height in D_001A4CC8. */
void titanium_bolt_spawn_sparkles_us(TitaniumBoltMoby *a0)
{
    vu0_v4 m, v1, v2;
    int i;

    if (a0->state == 1) {
        vec_scale_us(&m, a0, 0.0009765625f);
    } else {
        moby_point_position_us(a0, 0, &m);
        if (m.z < D_001A4CC8) return;
    }

    vec_random_direction_length(&v1, titanium_bolt_sparkle_speed_min_us * 0.016666668f, D_L02_001DC968_003261F0 * 0.016666668f);
    i = 2;
    particle_spawn_drift(&m, &v1, titanium_bolt_first_sparkle_colour_us, titanium_bolt_first_sparkle_size_us, titanium_bolt_sparkle_life_us, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
    do {
        i--;
        vec_random_direction_length(&v2, titanium_bolt_sparkle_jitter_min_us * 0.016666668f, titanium_bolt_sparkle_jitter_max_us * 0.016666668f);
        vec_add_ab(&v1, &v1, &v2);
        particle_spawn_drift(&m, &v1, titanium_bolt_extra_sparkle_colour_us, titanium_bolt_extra_sparkle_size_us, titanium_bolt_sparkle_life_us, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
    } while (i >= 0);
}
/* localdecomp:end func_L02_003261F0 */
