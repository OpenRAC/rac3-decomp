#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_31.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `vidcomic_l31_shot_update`: `moby_anim_blend_us` gets 5, not 4; NTSC-U
 * addresses.
 */
/* localdecomp:start func_L31_0039EF10 */
#include "vu0.h"
extern f32 vidcomic_l31_shot_radius_us; __asm__(".extern D_L31_001DE780, 4");
extern f32 vidcomic_l31_shot_burst_end_radius_us; __asm__(".extern D_L31_001DE784, 4");
extern f32 vidcomic_l31_shot_fan_spawn_step_us; __asm__(".extern D_L31_001DE78C, 4");
extern f32 vidcomic_l31_shot_pitch_offset_neg_x_us; __asm__(".extern D_L31_001DE794, 4");
extern f32 vidcomic_l31_shot_pitch_offset_pos_x_us; __asm__(".extern D_L31_001DE798, 4");
extern s32 D_L31_001DE720_0039EF10; __asm__(".extern D_L31_001DE720_0039EF10, 4");
extern s32 D_L31_001DE724_0039EF10; __asm__(".extern D_L31_001DE724_0039EF10, 4");
extern u8 coll_result_vidcomic_l31_us[];
extern u8 sound_slots_base_us[];
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_wrap_us(f32);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern s32 timer_tick_us(void *);
extern void ball_damage_pushed(struct Moby *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 lerp_us(f32, f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_set_triggered(void *, s32);
extern void vidcomic_shot_particles(struct Moby *);
extern void vidcomic_shot_init(struct Moby *);
extern void vidcomic_shot_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern void vidcomic_shot_light(struct Moby *);
extern s32 vidcomic_l31_shot_spawn_us(void *m, void *a, void *b, void *c, s32 i4, s32 i5, s32 i6, s32 i7, s32 i8, f32 x, f32 y, f32 z);


/* Update of the vid-comic shot (class 0x18C5): flies under its acceleration, damaging what it
   passes, and bursts when it hits something or its timer runs out. A primary shot then throws off
   a fan of small shots before the moby is removed. */
void vidcomic_l31_shot_update_us(struct Moby *m) {
    struct VidcomicShotVars *s = m->pvar;
    vu0_v4 v10;
    f32 a = vidcomic_l31_shot_radius_us;
    f32 b;
    if (s->is_primary == 0) {
        a *= s->scale;
    }
    b = vidcomic_l31_shot_burst_end_radius_us;
    if (s->is_primary == 0) {
        b *= s->scale;
    }
    switch (m->state) {
    case 0:
        vidcomic_shot_init(m);
        moby_set_state(m, 1, -1);
        break;
    case 1: {
        s32 k;
        u8 *e;
        if (moby_is_triggered(m)) {
            moby_set_state(m, 2, -1);
        }
        vidcomic_shot_particles(m);
        m->rotation.x = angle_wrap_us(0.0f);
        m->rotation.z = -1.5707964f;
        moby_set_colour(m, 0xFF, 0xFF, 0xFF);
        k = s->sound_slot;
        if (k == -1 || ((struct SoundSlot *)(e = sound_slots_base_us + (k << 7)))->owner != m || e[0xD0] == 0) {
            s->sound_slot = moby_play_sound_us(1, 4, m);
        }
        break;
    }
    case 2: {
        s32 k;
        u8 *e;
        if (moby_state_entered(m) && m->cur_seq != 1) {
            moby_anim_blend_us(m, 1, 0, 5);
        }
        m->state_time += 1;
        s->vel.x += s->unk_20;
        s->vel.z += s->unk_24;
        vec_add_ba(&v10, &m->position, &s->vel);
        if (coll_sphere_push(&v10, a, 0x12, m) != 0 || timer_tick_us(&s->lifetime) != 0) {
            struct VidcomicL31ShotCarrierMotion *g = coll_result_vidcomic_l31_us;
            if (*(s32 *)&g->unk_18 != 0) {
                s->hit_moby = *(s32 *)&g->unk_18;
            }
            m->position = g->position;
            moby_set_state(m, 3, -1);
        } else {
            m->position = v10;
        }
        if (s->is_primary != 0) {
            ball_damage_pushed(m, &m->position, 1, 0, 1, 0, a, s->damage, 1.0f);
        }
        vidcomic_shot_particles(m);
        if (s->vel.z == 0.0f) {
            break;
        }
        if (s->vel.x == 0.0f) {
            m->rotation.x = 0.0f;
        } else {
            m->rotation.x = fast_atan2_us(s->vel.x, s->vel.z);
            m->rotation.x = angle_add_us(m->rotation.x,
                                               s->vel.x < 0.0f ? vidcomic_l31_shot_pitch_offset_neg_x_us : vidcomic_l31_shot_pitch_offset_pos_x_us);
        }
        m->rotation.z = -1.5707964f;
        moby_set_colour(m, 0xFF, 0xFF, 0xFF);
        k = s->sound_slot;
        if (k == -1 || ((struct SoundSlot *)(e = sound_slots_base_us + (k << 7)))->owner != m || e[0xD0] == 0) {
            s->sound_slot = moby_play_sound_us(1, 4, m);
        }
        break;
    }
    case 3: {
        vu0_v4 v20, v30, v40;
        struct VidcomicL31ShotCarrierMotion *t = 0;
        struct Moby *o = s->hit_moby;
        s32 i;
        f32 f;
        if (o != 0 && (o->mode_flags & 0x20)) {
            t = ((VidcomicL31ShotUpdateVars *)o->pvar)->carrier_motion;
        }
        if (moby_state_entered(m)) {
            if (s->is_primary != 0) {
                moby_play_sound_us(0, 0, m);
            }
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            s->lifetime = D_L31_001DE724_0039EF10;
            if (s->is_primary != 0) {
                for (i = 0; i < D_L31_001DE720_0039EF10; i++) {
                    vu0_v4 *pv = &v20;
                    vu0_v4 *up = &v40;
                    *(vu0_q *)&v40 = 0;
                    v40.y = 1.0f;
                    v40.w = 1.0f;
                    vec_set_length_us(pv, &s->vel, s->fragment_speed);
                    f = lerp_us(2.0420351f, 4.2411504f, (f32)i / (f32)D_L31_001DE720_0039EF10);
                    vec_rotate_axis_us(pv, pv, up, f);
                    if (t != 0) {
                        vec_add_ab(pv, pv, &t->unk_00[16]);
                    }
                    vec_scale_us(&v10, pv, vidcomic_l31_shot_fan_spawn_step_us);
                    vec_add_ba(&v10, &m->position, &v10);
                    qzero(&v30);
                    v30.x = s->unk_20;
                    v30.z = s->unk_24;
                    moby_set_triggered((void *)vidcomic_l31_shot_spawn_us(s->source, pv, &v10, &v30,
                                                        s->color_a0, s->color_a1,
                                                        s->color_b0, s->color_b1, 0,
                                                        1.0f, s->fragment_speed, s->scale), 1);
                }
            }
        }
        if (t != 0) {
            vec_add_ab(&m->position, &m->position, &t->unk_00[16]);
            if (t->unk_18 < 0.0f) {
                m->position.z -= t->unk_18;
            }
        }
        f = (f32)(D_L31_001DE724_0039EF10 - s->lifetime) / (f32)D_L31_001DE724_0039EF10;
        vidcomic_shot_particles(m);
        if (s->is_primary != 0) {
            f = lerp_us(a, b, 1.0f - f);
            ball_damage_pushed(m, &m->position, 1, 0, 1, 0, f, 20.0f, 1.0f);
        }
        if (timer_tick_us(&s->lifetime)) {
            moby_set_state(m, 4, -1);
        }
        break;
    }
    case 4:
        vidcomic_shot_remove(m);
        return;
    }
    if (s->is_primary > 0) {
        vidcomic_shot_light(m);
    }
}
/* localdecomp:end func_L31_0039EF10 */
