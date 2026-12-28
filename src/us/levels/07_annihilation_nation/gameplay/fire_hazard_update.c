#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003A4F28 */
#include "vu0.h"
__asm__(".extern D_L07_001DEF40, 4");
extern s32 annihilation_frame_counter_us;
extern u8 *sphere_hit_mobys_l07_us[];
extern s32 player_bolts_us[];
extern u8 zero_vector_l07_us[] __attribute__((section(".sdata")));
extern s32 arena_controller_hero_in_area(s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 timer_tick_us(void *);
extern void fire_hazard_emit_smoke_us(void *);
extern s32 class_sound_play(s32, s32, struct Moby *, s32);
extern void class_sounds_stop(s32, void *);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern f32 vec3_dot_us(void *, void *);
extern void damage_queue_add(u8 *, struct Moby *, s32, void *, void *, f32);
extern s32 rand_below_us(s32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern u8 *particle_spawn_on_moby(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32, f32);
extern void fire_hazard_glow_us(struct Moby *, s32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

/* Update of an arena fire hazard: once triggered it cycles through a smoking warning, a burst of
   flames that damages what stands in it, and a cool-down. */
void fire_hazard_update_us(struct Moby *self) {
    vu0_v4 velocity;
    vu0_v4 v;
    struct FireHazardVars *s = self->pvar;
    s32 i;
    s32 count;
    f32 size;
    f32 step;

    if (self->state != 0 && s->controller != 0 && !arena_controller_hero_in_area(s->controller, s->key)) return;
    if (self->state == 3 && s->unk_7C == 0) moby_set_state(self, 2, -1);
    if (self->state == 2 && s->delay == 0) moby_set_state(self, 4, -1);
    switch (self->state) {
    case 0:
        self->update_dist = 0xFF;
        self->draw_dist = 0x40;
        self->in_view = 0;
        s->controller = 0;
        s->key = -1;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (s->key != -1) moby_set_state(self, 2, -1);
        break;
    case 2:
        if (moby_state_entered(self)) s->timer_84 = s->delay;
        if (timer_tick_us(&s->timer_84)) moby_set_state(self, 4, -1);
        else if (s->timer_84 < 40 && (annihilation_frame_counter_us & 3) == (((s32)self >> 8) & 3)) fire_hazard_emit_smoke_us(self);
        break;
    case 4:
        if (moby_state_entered(self)) {
            s->timer_84 = s->burn;
            class_sound_play(0, 4, self, 0x197E);
        }
        if (s->timer_84 < 3) fire_hazard_emit_smoke_us(self);
        if (timer_tick_us(&s->timer_84)) {
            class_sounds_stop(0, self);
            moby_set_state(self, 3, -1);
            break;
        }
        *(vu0_q *)&v = 0;
        v.x = rand_range_signed_us(0.0f, 0.02f);
        v.y = rand_range_signed_us(0.0f, 0.02f);
        v.z = rand_range_us(0.06666667f, 0.10000001f);
        velocity = v;
        size = rand_range_us(0.6f, 1.2f) * 210000.0f;
        step = size * 0.25f;
        for (i = 0; i < 9; i++) {
            particle_spawn_flame((u8 *)s->grid + i * 16, &velocity, rand_int_us(8, 16), 0x7F7F7F, 1, 0x7F, 0,
                              size, step, 0, -0.003f);
        }
        count = ball_damage_us(&self->position, 0, self, 0, 2.9f);
        for (i = 0; i < count; i++) {
            __asm__ __volatile__(
                "lqc2 $vf2, 16(%1)\n"
                "lqc2 $vf1, 16(%2)\n"
                "vsub.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, %0\n"
                : "=m"(v) : "r"(self), "r"(sphere_hit_mobys_l07_us[i]) : "memory");
            if (v.z >= 0.0f && v.z < 1.0f && fabs_asm(vec3_dot_us(&v, self->matrix)) < 2.0f &&
                fabs_asm(vec3_dot_us(&v, &self->matrix[1])) < 2.0f) {
                damage_queue_add(sphere_hit_mobys_l07_us[i], self, 0x10001, sphere_hit_mobys_l07_us[i] + 0x10, zero_vector_l07_us,
                                  (f32)player_bolts_us[2] * 0.25f);
            }
        }
        if (rand_below_us(4) == 0) particle_spawn_spark_us((u8 *)s->grid + rand_below_us(9) * 16, &velocity, 0, -1.0f, 0.0f);
        for (i = 0; i < 9; i++) {
            particle_spawn_on_moby((u8 *)s->grid + i * 16, 0, 0x20204080, -1, 1, 315000.0f, 1.0f, 3, 0, -1, 0, 0, 1.0f);
        }
        break;
    case 3:
        if (moby_state_entered(self)) {
            s->timer_84 = s->unk_7C;
            if (s->timer_84 < 0) s->timer_84 = 0;
            fire_hazard_glow_us(self, 1);
        }
        if (timer_tick_us(&s->timer_84)) moby_set_state(self, 2, -1);
        else if (s->timer_84 + s->delay < 40 && (annihilation_frame_counter_us & 3) == (((s32)self >> 8) & 3)) fire_hazard_emit_smoke_us(self);
        break;
    case 5:
    default:
        break;
    }
    if (self->in_view) moby_colour_pulse(self, s->phase, 0x80A0A0A0, 0x80202020, DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME);
    fire_hazard_glow_us(self, 0);
}
/* localdecomp:end func_L07_003A4F28 */
