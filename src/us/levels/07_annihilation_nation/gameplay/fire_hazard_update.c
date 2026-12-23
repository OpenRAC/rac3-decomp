#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_003A4F28 */
#include "vu0.h"
__asm__(".extern D_L07_001DEF40, 4");
extern s32 annihilation_frame_counter_us;
extern u8 *sphere_hit_mobys_l07_us[];
extern s32 player_bolts_us[];
extern u8 zero_vector_l07_us[] __attribute__((section(".sdata")));
extern s32 arena_controller_hero_in_area(s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 func_00388398(void *);
extern void func_L07_003A5720(void *);
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void class_sounds_stop(s32, void *);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern f32 func_00388730(void *, void *);
extern void damage_queue_add(u8 *, u8 *, s32, void *, void *, f32);
extern s32 func_0037E1D8(s32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern u8 *particle_spawn_on_moby(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32, f32);
extern void func_L07_003A57F0(u8 *, s32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

void fire_hazard_update(u8 *self) {
    vu0_v4 velocity;
    vu0_v4 v;
    u8 *s = *(u8 **)(self + 0x68);
    s32 i;
    s32 count;
    f32 size;
    f32 step;

    if (self[0x20] != 0 && *(s32 *)(s + 0x74) != 0 && !arena_controller_hero_in_area(*(s32 *)(s + 0x74), *(s32 *)(s + 0x70))) return;
    if (self[0x20] == 3 && *(s16 *)(s + 0x7C) == 0) moby_set_state(self, 2, -1);
    if (self[0x20] == 2 && *(s16 *)(s + 0x78) == 0) moby_set_state(self, 4, -1);
    switch (self[0x20]) {
    case 0:
        self[0x30] = 0xFF;
        *(s16 *)(self + 0x32) = 0x40;
        self[0x31] = 0;
        *(s32 *)(s + 0x74) = 0;
        *(s32 *)(s + 0x70) = -1;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (*(s32 *)(s + 0x70) != -1) moby_set_state(self, 2, -1);
        break;
    case 2:
        if (moby_state_entered(self)) *(s32 *)(s + 0x84) = *(s16 *)(s + 0x78);
        if (func_00388398(s + 0x84)) moby_set_state(self, 4, -1);
        else if (*(s32 *)(s + 0x84) < 40 && (annihilation_frame_counter_us & 3) == (((s32)self >> 8) & 3)) func_L07_003A5720(self);
        break;
    case 4:
        if (moby_state_entered(self)) {
            *(s32 *)(s + 0x84) = *(s16 *)(s + 0x7A);
            class_sound_play(0, 4, self, 0x197E);
        }
        if (*(s32 *)(s + 0x84) < 3) func_L07_003A5720(self);
        if (func_00388398(s + 0x84)) {
            class_sounds_stop(0, self);
            moby_set_state(self, 3, -1);
            break;
        }
        *(vu0_q *)&v = 0;
        v.x = rand_range_signed(0.0f, 0.02f);
        v.y = rand_range_signed(0.0f, 0.02f);
        v.z = func_0037E250(0.06666667f, 0.10000001f);
        *(vu0_q *)&velocity = *(vu0_q *)&v;
        size = func_0037E250(0.6f, 1.2f) * 210000.0f;
        step = size * 0.25f;
        for (i = 0; i < 9; i++) {
            particle_spawn_flame(s + 0xA0 + i * 16, &velocity, func_0037E208(8, 16), 0x7F7F7F, 1, 0x7F, 0,
                              size, step, 0, -0.003f);
        }
        count = func_003CF790(self + 0x10, 0, self, 0, 2.9f);
        for (i = 0; i < count; i++) {
            __asm__ __volatile__(
                "lqc2 $vf2, 16(%1)\n"
                "lqc2 $vf1, 16(%2)\n"
                "vsub.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, %0\n"
                : "=m"(v) : "r"(self), "r"(sphere_hit_mobys_l07_us[i]) : "memory");
            if (v.z >= 0.0f && v.z < 1.0f && fabs_asm(func_00388730(&v, self + 0xC0)) < 2.0f &&
                fabs_asm(func_00388730(&v, self + 0xD0)) < 2.0f) {
                damage_queue_add(sphere_hit_mobys_l07_us[i], self, 0x10001, sphere_hit_mobys_l07_us[i] + 0x10, zero_vector_l07_us,
                                  (f32)player_bolts_us[2] * 0.25f);
            }
        }
        if (func_0037E1D8(4) == 0) particle_spawn_spark_us(s + 0xA0 + func_0037E1D8(9) * 16, &velocity, 0, -1.0f, 0.0f);
        for (i = 0; i < 9; i++) {
            particle_spawn_on_moby(s + 0xA0 + i * 16, 0, 0x20204080, -1, 1, 315000.0f, 1.0f, 3, 0, -1, 0, 0, 1.0f);
        }
        break;
    case 3:
        if (moby_state_entered(self)) {
            *(s32 *)(s + 0x84) = *(s16 *)(s + 0x7C);
            if (*(s32 *)(s + 0x84) < 0) *(s32 *)(s + 0x84) = 0;
            func_L07_003A57F0(self, 1);
        }
        if (func_00388398(s + 0x84)) moby_set_state(self, 2, -1);
        else if (*(s32 *)(s + 0x84) + *(s16 *)(s + 0x78) < 40 && (annihilation_frame_counter_us & 3) == (((s32)self >> 8) & 3)) func_L07_003A5720(self);
        break;
    case 5:
    default:
        break;
    }
    if (self[0x31]) moby_colour_pulse(self, s + 0x154, 0x80A0A0A0, 0x80202020, 0.122173056f);
    func_L07_003A57F0(self, 0);
}
/* localdecomp:end func_L07_003A4F28 */
