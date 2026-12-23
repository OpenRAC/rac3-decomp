#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/weapons/homing_orb_chase.h"

/* declared by functions of L32_003C4E00.c, which this file was cut from */
void moby_set_state(void *, s32, s32);
void homing_orb_chase(void *);
extern f32 homing_orb_base_radius;
extern s32 moby_state_entered(u8 *);
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 sound_slots_base[];

/* localdecomp:start func_L32_003C50B0 */
#include "vu0.h"
extern s32 moby_state_entered(u8 *);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void moby_set_state(void *, s32, s32);
extern u8 sound_slots_base[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern vu0_v4 hero_position;
extern u8 *coll_hit_moby __attribute__((section(".data")));
extern s32 ring_boss_frame_counter;
__asm__(".extern D_L32_001DF9C0, 16");
extern s32 homing_orb_pulse_period;
extern const f32 homing_orb_pulse_radius;
extern f32 homing_orb_base_radius;
extern s32 homing_orb_spark_color_a_to;
extern f32 homing_orb_light_size;
extern f32 homing_orb_accel;
extern f32 homing_orb_max_speed;
extern f32 homing_orb_speed_damping;
extern f32 homing_orb_spin_speed;

/* State 2 of the orb, the chase: pulses its size, keeps its sound and light, accelerates toward
   the hero and moves with collision. It explodes when it touches the hero's body or a moby of
   class 0x19D1. */
void homing_orb_chase(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars;
    u8 *sound_slot;
    u8 *hit_moby;
    s32 slot;
    vu0_v4 to_hero;

    pvars = *(u8 **)(moby + 0x68);
    moby_state_entered(moby);
    *(f32 *)(pvars + 0x10) = lerp(homing_orb_pulse_radius, homing_orb_base_radius,
        cycle_phase_curve(1, 0, 5, (f32)ring_boss_frame_counter, (f32)homing_orb_pulse_period, 1.0f));

    slot = *(s32 *)(pvars + 0x20);
    if (slot == -1) {
        *(s32 *)(pvars + 0x20) = class_sound_play(10, 4, (s32)moby, 0x19D1);
    } else {
        sound_slot = sound_slots_base + (slot << 7);
        if (*(s32 *)(sound_slot + 0xDC) != (s32)moby || *(u8 *)(sound_slot + 0xD0) == 0) {
            *(s32 *)(pvars + 0x20) = class_sound_play(10, 4, (s32)moby, 0x19D1);
        }
    }
    vidcomic_light_update(moby + 0x10, pvars + 0x14, homing_orb_spark_color_a_to, homing_orb_light_size, 0.0f);
    vec_sub_ba(&to_hero, &hero_position, moby + 0x10);
    vec_set_length(&to_hero, &to_hero, homing_orb_accel);
    vec_add_ba(pvars, pvars, &to_hero);
    sphere_move_collide(moby, moby + 0x10, pvars, zero_vector, *(f32 *)(pvars + 0x10), *(f32 *)(pvars + 0x10),
                      homing_orb_max_speed, homing_orb_max_speed, homing_orb_speed_damping, 0.0f, 1, 0, 0, 1);
    *(f32 *)(pvars + 0x1C) = angle_add(*(f32 *)(pvars + 0x1C), homing_orb_spin_speed);
    if (coll_sphere_push(moby + 0x10, 1, moby, homing_orb_pulse_radius) != 0) {
        hit_moby = coll_hit_moby;
        if (hit_moby != 0) {
            if (*(s16 *)(hit_moby + 0xAA) == *(s16 *)(*(u8 **)((u8 *)&hero_position + 0x2540) + 0xAA) ||
                *(s16 *)(hit_moby + 0xAA) == 0x19D1) {
                moby_set_state(moby, 1, -1);
            }
        }
    }
}
/* localdecomp:end func_L32_003C50B0 */
