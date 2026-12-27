#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_004613A8 */
extern vu0_v4 D_L01_001E2A40_004613A8;
__asm__(".extern D_L01_001DFBCC, 16");
extern f32 frame_load_ratio_l01_us;
/* Update for the fireball (type 11): moves it with drag, sizes it on a curve and shrinks it near
   the camera, splits off children at 85% of its life, then turns into longer-lived smoke before
   being freed. */
void particle_fireball_update_us(Particle *particle) {
    extern void vec_scale_us(void *, void *, f32);
    extern f32 func_L01_004408C0_004613A8(f32, f32);
    extern s32 func_L01_00440878_004613A8(s32, s32);
    extern void func_L01_00461128_004613A8(void *, void *, u32, u32, s32, s32, s32, f32, s32, f32);
    extern f32 vec_distance_us(void *, void *);
    extern u32 colour_lerp_us(u32, u32, f32);
    extern void fast_subtract_rotations_cf(void *);
    extern void vec_set_length_us(void *, void *, f32);
    Particle *p = particle;
    FireballData *data = &p->data.fireball;
    s32 i, second, first;
    u8 *life_pointer;
    u8 *spin_pointer;
    f32 a, b, c, age, root1, root0, discriminant, distance;
    p->spin++;
    if (((data->flags ^ 1) & 1)) {
        __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "+m"(p->position) : "m"(data->velocity) : "vf1", "vf2");
        if (data->flags & 4) data->velocity.z += 0.00272222236f;
        vec_scale_us(&data->velocity, &data->velocity, (data->flags & 2) ? 0.6f : 0.8f);
        spin_pointer = &data->spin;
        life_pointer = &p->timer;
        if (p->timer == (s32)(data->total_life * 0.85f) && data->generation < 2 && !(data->flags & 4)) {
            vu0_v4 *position = &p->position;
            for (i = 4; i >= 0; i--) {
                s32 life, spin;
                f32 scale, size;
                u8 flags;
                life = (s32)(data->total_life * func_L01_004408C0_004613A8(0.9f, 1.1f));
                spin = data->spin;
                scale = func_L01_004408C0_004613A8(0.85f, 1.0f);
                size = data->size;
                flags = data->flags;
                func_L01_00461128_004613A8(position, &data->velocity, data->start_color, data->end_color, life, spin,
                    data->generation + 1, size, flags, data->velocity.w * scale);
            }
        }
        if (!(data->flags & 4)) {
            f32 size = data->size;
            f32 duration = data->total_life;
            b = (duration * 8.0f - duration * 3.0f * size) / ((size * 8.0f) * size + size * 8.0f);
            a = (duration * 3.0f + b * 8.0f * size) / (size * -8.0f);
            age = duration - p->timer;
            discriminant = sqrt_asm(b * b - a * 4.0f * age);
            root1 = -b + discriminant;
            root0 = -b - discriminant;
            root0 /= a + a;
            root1 /= a + a;
            if (root0 < root1) p->size = root1;
            else p->size = root0;
            distance = vec_distance_us(&p->position, &D_L01_001E2A40_004613A8);
            if (distance < 10.0f) p->size *= distance * 0.075f + 0.25f;
        }
        if (data->flags & 2) {
            p->color = colour_lerp_us(data->start_color, 0x0FFFFFFF, (f32)p->timer / (f32)data->total_life);
        } else {
            p->color = colour_lerp_us(data->end_color, data->start_color, (f32)p->timer / (f32)data->total_life);
        }
        fast_subtract_rotations_cf(spin_pointer);
        if (timer_tick_short_us(life_pointer)) {
            if (data->flags & 2) {
                s32 duration = data->total_life * 3;
                p->timer = duration;
                data->total_life = duration;
                data->flags = (data->flags & ~2) | 4;
                vec_set_length_us(&data->velocity, &data->velocity, data->velocity.w * func_L01_004408C0_004613A8(1.6f, 2.0f));
            } else {
                s32 life;
                data->start_color = data->end_color;
                data->end_color = p->blend == 0x48 ? 0 : 0x0F2F3F3F;
                data->flags |= 1;
                life = func_L01_00440878_004613A8(data->total_life * 2, data->total_life * 3);
                if (data->flags & 8) life *= 5;
                data->total_life = life;
                p->timer = (u8)life;
            }
        }
    } else {
        second = (s32)(data->total_life * 0.75f) + 1;
        first = (s32)(data->total_life * 0.25f) + 1;
        data->velocity.z += 0.000833333354f;
        vec_add_ab(&p->position, &p->position, &data->velocity);
        vec_scale_us(&data->velocity, &data->velocity, 0.9800000190734863f);
        if (second < p->timer) {
            p->color = colour_lerp_us(data->end_color, data->start_color, (f32)(p->timer - second) / (f32)first);
        } else if (p->blend == 0x48) {
            p->timer = 0;
        } else {
            p->color = (p->color & 0xFFFFFF) | ((p->timer * 15 / second) << 24);
        }
        life_pointer = &p->timer;
        if (frame_load_ratio_l01_us > 1.0f) timer_tick_short_us(life_pointer);
        if (timer_tick_short_us(life_pointer)) particle_free_us(particle);
    }
}
/* localdecomp:end func_L01_004613A8 */
