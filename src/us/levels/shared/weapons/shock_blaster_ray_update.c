#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "version.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/particle.h"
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
extern s32 timer_tick_us(void *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
#include "vu0.h"
#include "vu0.h"
#include "structs/sound.h"


/* localdecomp:start func_L01_00369CC0 */
#include "vu0.h"
extern u8 *sparkle_textures_us[];
extern u8 *particle_type_textures_us[];
/* Update of a Shock Blaster ray: advances its tail, removes the moby when its timer ends or it
   leaves the level bounds, and on the first state spawns sparkles at the end, glows along the ray
   and queues the ribbon drawing. */
void shock_blaster_ray_update_us(struct Moby *obj) {
    extern void gravity_direction_us(void *, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 timer_tick_us(void *);
    extern void moby_remove_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 rand_below_us(s32);
    extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void shock_blaster_ray_ribbon(u8 *);
    extern void draw_callback_add(void (*)(u8 *), struct Moby *);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    vu0_v4 samples[3];
    vu0_v4 head, point;
    struct ShockBlasterRayVars *state = obj->pvar;
    struct Particle *particle;
    s32 rotation, count, i;
    f32 t, angle, size;
    samples[0] = obj->position;
    gravity_direction_us(&obj->position, &samples[1], 1);
    samples[2] = obj->position;
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(&obj->position, &obj->position);
        vec_copy_unless_flag(&state->pos, &state->pos);
        vec_copy_unless_flag(state, state);
    }
    if (obj->state == 0) {
        vec_add_ab(&state->pos, &state->pos, &state->velocity);
        if (timer_tick_us(state->unk_38)) {
            moby_remove_us(obj);
            return;
        }
        vec_set_length_us(&head, &state->velocity, -0.5f);
        vec_add_ba(&head, &obj->position, &head);
        rotation = rand_below_us(255);
        particle = particle_spawn_flame(&head, zero_vector_us_l01, 2, 0x202080, rotation, 32, 16, 420000.0f, 420000.0f, 0.0f, 2);
        if (particle) particle->texture = *sparkle_textures_us[0];
        rotation = (rotation + 128) % 255;
        particle = particle_spawn_flame(&head, zero_vector_us_l01, 2, 0x204080, rotation, 32, 16, 420000.0f, 420000.0f, 0.0f, 2);
        if (particle) particle->texture = *sparkle_textures_us[0];
        draw_callback_add(shock_blaster_ray_ribbon, obj);
        for (i = 1; i >= 0; i--) {
            s32 spin;
            f32 len;
            t = rand_range_us(0.0f, 1.0f);
            vec3_lerp_us(&point, state, &head, t);
            spin = rand_below_us(255);
            angle = -BY_VERSION(state->unk_60 * 180.0f / DEG_TO_RAD(180.0f), state->unk_60 * 180.0f / DEG_TO_RAD(180.0f), state->unk_60 * 57.295776f);
            size = 1.8f - angle * 0.01f * 5.0f;
            count = (s32)(t * 20.0f - angle);
            if (count >= 10) count = 9;
            else if (count <= 1) count = 2;
            point.x += rand_range_signed_us(0.0f, 0.04f);
            point.y += rand_range_signed_us(0.0f, 0.04f);
            point.z += rand_range_signed_us(0.0f, 0.04f);
#ifndef VERSION_KR
            len = size * 0.2f * 210000.0f;
#endif
            count = (count);
            angle = angle * 5.0f * 0.000277777785f;
            { u8 *spark = particle_spawn_flame(&point, &state->velocity, count, 0xFF1010, spin, 48, 0, size * 210000.0f, BY_VERSION(len, len, size * 0.2f * 210000.0f), angle, 2);
            if (spark) spark[2] = *particle_type_textures_us[91]; }
            size *= 0.5f;
#ifndef VERSION_KR
            len = size * 0.2f * 210000.0f;
#endif
            { u8 *spark = particle_spawn_flame(&point, &state->velocity, count, 0x808080, spin, 48, 0, size * 210000.0f, BY_VERSION(len, len, size * 0.2f * 210000.0f), angle, 2);
            if (spark) spark[2] = *particle_type_textures_us[91]; }
        }
    }
    if (obj->position.x < 2.0f || obj->position.x > 1021.0f ||
        obj->position.y < 2.0f || obj->position.y > 1021.0f ||
        obj->position.z < 2.0f || obj->position.z > 1021.0f) moby_remove_us(obj);
}
/* localdecomp:end func_L01_00369CC0 */
