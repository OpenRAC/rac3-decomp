#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
extern s32 random_point_near_us(s32, unsigned long);
#include "vu0.h"
extern s32 random_point_near_us(s32 a, unsigned long b);
#include "vu0.h"
extern void sound_stop_us(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && (u8 *)((struct SoundSlot *)slot_00366400(h))->owner == (u8 *)(self) && ((struct SoundSlot *)slot_00366400(h))->state != 0) { \
        sound_stop_us(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || (u8 *)((struct SoundSlot *)slot_00366400(h))->owner != (u8 *)(self) || ((struct SoundSlot *)slot_00366400(h))->state == 0)
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/render_types.h"
#include "structs/sound.h"
extern vu0_q camera_transform_us[];


/* localdecomp:start func_L01_003685F8 */
#include "vu0.h"
/* Draw callback for that object: three red glows at its position, fading out between 32 and 40
   units, plus particles that start around it and drift inward. */
void red_glow_draw_us(struct Moby *m) {
    extern f32 vec_distance_squared(void *, void *);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern f32 rand_angle_us(void);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern void fx_billboard_us(void *, s32, u32, s32, f32, f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern void rand_direction_us(void *, f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_q *position;
    f32 distance, fade, scale, size;
    s32 count, life;
    u32 color;
    distance = vec_distance_squared(camera_transform_us, &m->position);
    if (distance > 1600.0f) return;
    if (distance > 1024.0f) { distance = sqrt_asm(distance) - 32.0f; fade = distance * 0.125f; }
    else fade = 0.0f;
    random_point_near_us(0x47, 0x53001);
    scale = m->scale / ((RedGlowClass *)m->pclass)->scale / 1.5f * 1.4f;
    color = colour_lerp_us(0x7FFF2020, 0x7F000000, fade);
    size = scale * 1.25f;
    position = &m->position;
    fx_billboard_us(position, 0x39, color, 1, size, 0.05f, rand_angle_us());
    color = colour_lerp_us(0x4FFF2020, 0x7F000000, fade);
    fx_billboard_us(position, 0x39, color, 1, size, 0.05f, rand_angle_us());
    color = colour_lerp_us(0x7F503040, 0x7F000000, fade);
    fx_billboard_us(position, 0x31, color, 1, size, 0.05f, rand_angle_us());
    count = rand_range_signed_us(2.0f, 5.0f);
    rand_direction_us(&point, scale * 0.8f, scale);
    vec_add_ab(&point, &point, &m->position);
    vec_sub_ab(&velocity, &m->position, &point);
    vec_set_length_us(&velocity, &velocity, 0.0125000011f);
    color = colour_lerp_us(0x00FF2020, 0xFF000000, fade);
    life = (rand_int_us(55, 70));
    particle_spawn_sprite_us(&point, &velocity, life, color, count, 0, 95, rand_range_us(0.025f, 0.04f) * 210000.0f,
        25200.0f, 0.0f, 6);
}
/* localdecomp:end func_L01_003685F8 */
