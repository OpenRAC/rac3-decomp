#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/final_boss_records.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/particle.h"

#include "vu0.h"
extern u8 D_L20_001E2E00_003CE638[];
extern f32 rand_range_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void draw_callback2_add(void (*)(void *), void *);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);

/* localdecomp:start func_L20_003CE638 */
#include "vu0.h"

extern u8 sound_slots_base_us[];
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern vu0_v4 hero_beam_target_block_us;
extern u8 D_L20_00220258_003CE638[];
extern s32 orb_lightning_draw_threshold_us;
__asm__(".extern D_L20_001DEBBC, 4");

extern s32 class_sound_play(s32, s32, struct Moby *, s32);
extern void sound_stop_us(s32);
extern void moby_remove_us(void *);
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 fast_cos_us(f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 rand_angle_us(void);
extern s32 timer_tick_short_us(void *);
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern struct Particle *particle_spawn_ray_us(void *, void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void twin_lightning_bolt_spawn_us(struct Moby *);
extern void twin_lightning_bolt_step(struct Moby *);
extern void final_boss_orb_draw_beam(u8 *);
extern void final_boss_orb_draw_glow_us(u8 *a0);
extern void twin_lightning_bolt_draw(u8 *);
extern void distortion_quad_draw_by_distance(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xD4];
    /* 0xD4 */ u8 *unk_D4;
} FinalBossOrbUpdateData;


/* Update for the energy orb (probably the charged shot the final boss releases). Keeps its
   looping sound playing and removes it after 360 frames, sets up twelve beam directions, runs a
   timer-driven state machine for the lightning bolts, fires the beam at the hero and emits sparks
   and particles. */
void final_boss_orb_update_us(struct Moby *obj)
{
    struct TwinLightningBoltVars *v;
    s32 h;
    struct SoundSlot *e;
    s32 i;
    s32 i2;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;

    (obj->state_time)++;
    v = obj->pvar;
    {
        s32 t = v->sound_slot;
        if (t == -1 || (e = sound_slots_base_us + (t << 7), e->owner != obj) || e->state == 0) {
            v->sound_slot = class_sound_play(0xB, 4, obj, 0x1AFD);
        }
    }
    if (obj->state_time > 360 && level_current_us != 0x45) {
        h = v->sound_slot;
        if (h != -1) {
            e = sound_slots_base_us + (h << 7);
            if (e->owner == obj && e->state != 0) {
                sound_stop_us(h);
            }
        }
        v->sound_slot = -1;
        if (&v->unk_D74->bsphere != 0) {
            moby_remove_us(&v->unk_D74->bsphere);
        }
        moby_remove_us(obj);
        return;
    }

    v->angle = angle_add_us(v->angle, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME);
    v->angle2 = angle_add_us(v->angle2, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME);

    switch (obj->state) {
    case 0: {
        struct Moby *p;
        vu0_v4 *pv;
        s32 j;

        p = moby_spawn_us(0x1DA0, 0x40);
        v->unk_D74 = p;
        if (p != 0) {
            p->rotation = obj->rotation;
            v->unk_D74->position = obj->position;
            v->unk_D74->update_dist = 0xFF;
            v->unk_D74->parent = obj;
        }
        v->unk_D50 = hero_beam_target_block_us;
        vec_sub_ba(&a, &obj->position, &hero_beam_target_block_us);
        vec_set_length_us(&a, &a, -25.0f);
        vec_add_ab(&v->unk_D50, &a, &v->unk_D50);
        for (j = 0; j < 12; j++) {
            ((f32 *)&v->unk_C4C[196])[j] = rand_range_us(DEG_TO_RAD(50.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME);
            v->unk_2C = 2.0f;
            b.x = fast_cos_us(obj->rotation.z);
            b.y = fast_sin_us(obj->rotation.z);
            b.z = 0.0f;
            vec_sub_ba(&c, &D_L20_001E2E00_003CE638, &obj->position);
            vec_set_length_us(&c, &c, 1.0f);
            pv = (vu0_v4 *)&v->unk_C4C[4] + j;
            vec3_cross_us(pv, &b, &c);
            vec_set_length_us(pv, pv, v->unk_2C);
            vec_rotate_axis_us(pv, pv, &c, rand_angle_us());
        }
        twin_lightning_bolt_spawn_us(obj);
        v->timer_20 = v->unk_1C;
        obj->state = 2;
        v->unk_0C = 2.5f;
        v->unk_18 = 1;
        v->unk_1A = 1;
        break;
    }
    case 2:
        if (timer_tick_short_us(&v->timer_20)) {
            obj->state = 3;
            v->timer_20 = v->unk_14;
            twin_lightning_bolt_spawn_us(obj);
        }
        break;
    case 3:
        if (timer_tick_short_us(&v->timer_20)) {
            if (v->unk_16 != 0) {
                obj->state = 2;
                v->timer_20 = 5;
            } else {
                v->timer_20 = 5;
            }
        } else if (v->timer_22 == 0) {
            twin_lightning_bolt_spawn_us(obj);
        }
        break;
    }

    switch (obj->behavior) {
    case 0:
        if (obj->state_time > 3) {
            obj->behavior = 2;
            v->start_pos = obj->position;
            v->unk_D50 = hero_beam_target_block_us;
            vec_sub_ba(&a, &obj->position, &hero_beam_target_block_us);
            a.z = 0.0f;
            vec_set_length_us(&a, &a, 25.0f);
            vec_add_ab(&v->unk_D50, &a, &v->unk_D50);
        }
        break;
    case 2: {
        s32 k;
        s32 n;
        struct Particle *p;

        draw_callback2_add(final_boss_orb_draw_beam, obj);
        v->unk_D4C += 0.166666672f;
        v->unk_D44 = 1.0f;
        if (v->unk_D4C > 1.0f) {
            v->unk_D4C = 1.0f;
        }
        v->unk_D48 += 0.0333333351f;
        if (v->unk_D48 > 1.0f) {
            v->unk_D48 = 1.0f;
        }
        for (k = 0; k < 3; k++) {
            FinalBossOrbUpdateData *g = D_L20_00220258_003CE638;

            rand_direction_us(&a, 0.05000000447034836f, 0.0666666701f);
            if (a.z < 0.0f) {
                a.z = -a.z;
            }
            n = rand_range_signed_us(2.0f, 3.0f);
            p = particle_spawn_sprite_us(&v->start_pos, &a, 0x14, 0, n, 0x7F, 0x7F, rand_range_us(0.8f, 1.25f) * 210000.0f, 2100.0f, 0.0f, 6);
            if (p != 0) {
                p->blend = 0x44;
                p->texture = *g->unk_D4;
            }
            n = rand_range_signed_us(2.0f, 3.0f);
            p = particle_spawn_sprite_us(&v->start_pos, &a, 0x14, 0x7C0030, n, 0x30, 0x30, rand_range_us(0.8f, 1.25f) * 210000.0f * 1.25f, 4200.0f, 0.0f, 0);
            if (p != 0) {
                p->blend = 0x44;
                p->texture = *g->unk_D4;
            }
        }
        coll_line_damage(obj, &obj->position, &v->start_pos, 1, 0, 1, 0, 45.0f, 1.0f);
        break;
    }
    }

    for (i = 0; i < 1; i++) {
        struct Particle *p;

        rand_direction_us(&a, 0.025f, 0.15f);
        vec_add_ba(&a, &a, &obj->position);
        vec_sub_ba(&b, &obj->position, &a);
        vec_set_length_us(&b, &b, 0.0125000011f);
        p = particle_spawn_ray_us(&a, &b, 0xF, 3.0f);
        if (p != 0) {
            p->color = 0xFFFF2020;
        }
    }
    for (i2 = 0; i2 < 1; i2++) {
        struct Particle *p;

        rand_direction_us(&a, 0.025f, 0.15f);
        vec_add_ba(&a, &a, &obj->position);
        vec_sub_ba(&b, &obj->position, &a);
        vec_set_length_us(&b, &b, 0.0125000011f);
        p = particle_spawn_ray_us(&a, &b, 0xF, 1.5f);
        if (p != 0) {
            p->color = 0x7FFFFFFF;
        }
    }

    draw_callback_add(distortion_quad_draw_by_distance, obj);
    draw_callback_add(final_boss_orb_draw_glow_us, obj);
    if (v->timer_22 != 0) {
        twin_lightning_bolt_step(obj);
        if (orb_lightning_draw_threshold_us < v->timer_22) {
            draw_callback_add(twin_lightning_bolt_draw, obj);
        }
    }
    if (&v->unk_D74->bsphere != 0) {
        vec_sub_ba(&c, &v->unk_D50, &obj->position);
        v->unk_D74->rotation.y = -fast_atan2_us(vec_length_xy_us(&c), c.z);
        v->unk_D74->rotation.z = fast_atan2_us(c.x, c.y);
    }
}
/* localdecomp:end func_L20_003CE638 */
