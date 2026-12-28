#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_0034DFD0 */
extern struct WeaponRow weapon_table_l01_us[];
static __inline__ struct WeaponRow *row_0034EAA0(u32 base, s32 index) {
    return (struct WeaponRow *)(base + index * sizeof(struct WeaponRow));
}
extern u8 item_weapon_rows_us[];
extern u8 zero_vector_us_l01[8];
extern f32 lightning_bolt_jitter_min_us;
__asm__(".extern D_L01_001DD450, 4");
extern f32 lightning_bolt_jitter_max_us;
__asm__(".extern D_L01_001DD454, 4");
extern f32 lightning_bolt_short_wave_amplitude_us;
__asm__(".extern D_L01_001DD458, 4");
extern f32 lightning_bolt_short_wave_speed_degrees_us;
__asm__(".extern D_L01_001DD45C, 4");
extern f32 lightning_bolt_long_wave_speed_us;
__asm__(".extern D_L01_001DD460, 4");
extern f32 lightning_bolt_long_wave_point_step_us;
__asm__(".extern D_L01_001DD464, 4");
extern f32 lightning_bolt_long_swell_speed_us;
__asm__(".extern D_L01_001DD468, 4");
extern f32 lightning_bolt_long_swell_point_step_us;
__asm__(".extern D_L01_001DD46C, 4");
extern f32 lightning_bolt_long_height_amplitude_us;
__asm__(".extern D_L01_001DD470, 4");
extern f32 lightning_bolt_long_side_amplitude_us;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
} LightningBoltStepUnk00Entry;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
} LightningBoltStepUnk04Entry;


__asm__(".extern D_L01_001DD474, 4");
/* When the bolt's reach timer expires, hits the target, with damage that depends on the source
   moby's class. Each frame it lays the two jagged lines out as far as the bolt has reached and
   queues their draw; once fully reached it also throws sparkles at the end point. */
void lightning_bolt_step_us(struct Moby *obj) {
    extern f32 vec_distance_us(void *, void *);
    extern s32 timer_tick_short_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void damage_queue(void *, void *);
    extern f32 angle_add_us(f32, f32);
    extern f32 angle_sub_us(f32, f32);
    extern f32 angle_wrap(f32);
    extern f32 fast_sin_us(f32);
    extern f32 fast_cos_us(f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern void draw_callback_add(void (*)(u8 *), struct Moby *);
    extern void lightning_bolt_draw_us(u8 *);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern s32 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);
    LightningBoltHit hit;
    struct LightningBoltStepVars *state = obj->pvar;
    f32 distance = vec_distance_us(&obj->position, &state->end_point);
    f32 step, z, phase, phase2, height, wave, noise;
    f32 speed, yaw, pitch, size;
    s32 i, spin;
    if (state->timer && timer_tick_short_us(&state->timer)) {
        if (&state->struck_moby->bsphere) {
            hit.flags = 0x01010000;
            hit.enabled = 1;
            hit.source = obj;
            vec_sub_ba(&hit.direction, &state->end_point, &obj->position);
            vec_set_length_us(&hit.direction, &hit.direction, 1.0f);
            hit.direction.w = 5627.9248046875f;
            hit.kind = 3;
            hit.subtype = 2;
            hit.class_id = obj->oclass;
            hit.damage = row_0034EAA0((u32)weapon_table_l01_us, item_weapon_rows_us[0x16])->damage;
            if (state->source) {
                s32 kind = ((struct Moby *)state->source)->oclass;
                if (kind == 0x184E) {
                    hit.damage = row_0034EAA0((u32)weapon_table_l01_us, item_weapon_rows_us[0x47])->damage * 0.5f;
                    hit.class_id = ((struct Moby *)state->source)->oclass;
                    hit.source = state->source;
                    hit.flags = 0x00410000;
                    vec_set_length_us(&hit.direction, &hit.direction, 0.5f);
                } else if (kind == 0x186D) {
                    hit.damage = row_0034EAA0((u32)weapon_table_l01_us, item_weapon_rows_us[0x67])->damage;
                    hit.class_id = ((struct Moby *)state->source)->oclass;
                    hit.source = state->source;
                    hit.flags = 0x00410000;
                    vec_set_length_us(&hit.direction, &hit.direction, 0.5f);
                } else if (kind == 0x186B) {
                    hit.damage = row_0034EAA0((u32)weapon_table_l01_us, item_weapon_rows_us[0x5F])->damage * 0.1f;
                    hit.class_id = ((struct Moby *)state->source)->oclass;
                    hit.source = state->source;
                    hit.flags = 0x00410000;
                    vec_set_length_us(&hit.direction, &hit.direction, 0.5f);
                }
            }
            damage_queue(&state->struck_moby->bsphere, &hit);
        }
    }
#ifdef VERSION_KR
    {
        f32 part = (f32)state->timer / 6.0f;
        step = (distance + (0.01f - distance) * part) / 10.0f;
    }
#else
    step = (distance + ((0.07f / 7.0f) - distance) * ((f32)state->timer / 6.0f)) / 10.0f;
#endif
    {
    f32 r;
    f32 d;
    r = angle_add_us(state->angle, lightning_bolt_short_wave_speed_degrees_us * DEG_TO_RAD(1.0f));
    d = lightning_bolt_long_wave_speed_us;
    state->angle = r;
    r = angle_sub_us(state->angle2, d);
    d = lightning_bolt_long_swell_speed_us;
    state->angle2 = r;
    state->angle3 = angle_add_us(state->angle3, d);
    }
    {
    s32 j;
    for (j = 0; j < 10; j++) {
        f32 index = (f32)j;
        z = lightning_bolt_short_wave_amplitude_us;
        if (j == 0 || j == 9) z = 0.0f;
        else {
            z *= fast_sin_us(angle_wrap(state->angle + index * DEG_TO_RAD(36.0f)));
            z += rand_range_signed_us(0.0f, lightning_bolt_jitter_max_us);
        }
        ((LightningBoltStepUnk00Entry *)state->unk_00)[j].unk_08 = z;
        ((LightningBoltStepUnk00Entry *)state->unk_00)[j].unk_04 = 0;
        ((LightningBoltStepUnk00Entry *)state->unk_00)[j].unk_00 = step * index;
        ((LightningBoltStepUnk00Entry *)state->unk_00)[j].unk_0C = 1.0f;
    }
    }
    for (i = 0; i < 19; i++) {
        f32 index = (f32)i;
        {
            f32 offset = index * lightning_bolt_long_wave_point_step_us;
            *(s32 *)&((LightningBoltStepUnk04Entry *)state->unk_04)[i].unk_08 = 0;
            phase = angle_wrap(state->angle2 + offset);
        }
        phase2 = angle_wrap(state->angle3 + index * lightning_bolt_long_swell_point_step_us);
        height = lightning_bolt_long_height_amplitude_us * fast_sin_us(phase2);
        wave = fast_sin_us(phase);
        noise = rand_range_signed_us(lightning_bolt_jitter_min_us, lightning_bolt_jitter_max_us);
        z = height * wave + noise;
        ((LightningBoltStepUnk04Entry *)state->unk_04)[i].unk_08 += z;
        ((LightningBoltStepUnk04Entry *)state->unk_04)[i].unk_04 = lightning_bolt_long_side_amplitude_us * fast_cos_us(phase);
        ((LightningBoltStepUnk04Entry *)state->unk_04)[i].unk_00 = step * index;
        ((LightningBoltStepUnk04Entry *)state->unk_04)[i].unk_0C = 1.0f;
    }
    draw_callback_add(lightning_bolt_draw_us, obj);
    if (state->timer <= 0) {
        f32 speed_scale = NTSC_FRAME_TIME;
        {
        s32 j;
        for (j = 4; j >= 0; j--) {
            speed = rand_range_us(1.0f, 6.0f) * NTSC_FRAME_TIME;
            yaw = rand_angle_us();
            pitch = rand_angle_us();
            dir_from_angles_us(&hit.direction, speed, yaw, pitch);
            spin = rand_int_us(1, 4);
            if (rand_below_us(2)) spin = -spin;
            size = rand_range_us(0.4f, 0.8f);
            {
            particle_spawn_sparkle(&state->end_point, 15, size * 0.3f, size, state->unk_24 | 0x7F000000, 0, spin, &hit.direction, 0.0f, 0);
            }
            particle_spawn_sparkle(&state->end_point, 15, size * 0.15f, size * 0.5f, 0x307F7F7F, 0, -spin, &hit.direction, 0.0f, 0);
        }
        }
        spin = rand_int_us(1, 8);
        if (rand_below_us(2)) spin = -spin;
        {
        f32 final_size = rand_range_us(0.15f, 3.0f);
        particle_spawn_sparkle(&state->end_point, 12, final_size * 0.1f, final_size, state->unk_24 | 0x7F000000, 0, spin, zero_vector_us_l01, 0.0f, 0);
        }
    }
}
/* localdecomp:end func_L01_0034DFD0 */
