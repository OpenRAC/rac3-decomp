#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/system_types.h"
extern void vec_scale_us(void *, void *, f32);
extern u8 D_L19_001D66F0_003D5E78;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_0032FE90_003D5E78(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);
extern void vec3_cross_us(void *, void *, void *);

/* localdecomp:start func_L19_003D5E78 */
extern u8 sound_slots_base_us[];
extern vu0_v4 hero_position_us;
__asm__(".extern D_L19_001DED40, 4");
__asm__(".extern D_L19_001DED44, 4");
__asm__(".extern D_L19_001DED48, 4");
__asm__(".extern D_L19_001DED4C, 4");
__asm__(".extern D_L19_001DED50, 4");
__asm__(".extern D_L19_001DED54, 4");
__asm__(".extern D_L19_001DED58, 4");
extern f32 swivel_moby_explosion_scale_us;
extern f32 swivel_moby_particle_spread_us;
extern s32 swivel_moby_start_delay_us;
extern f32 swivel_moby_yaw_limit_us;
extern f32 swivel_moby_turn_speed_us;
extern f32 swivel_moby_notice_distance_squared_us;
extern f32 swivel_moby_lose_distance_squared_us;
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void sound_stop_us(s32);
extern void matrix_invert_rotation(void *, void *);
extern s32 float_within(f32, f32, f32);

/* Update of a swiveling moby: it sweeps left and right within a limit, and while the hero is near
   turns to face him as far as the limit allows, looping a sound whenever it turns. A hit destroys
   it with debris and an explosion. */
void swivel_tracker_update_us(struct Moby *self) {
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 g;
    vu0_v4 h;
    f32 ft, a, old, dist, t, r;
    s32 *tp;
    struct SoundSlot *o;

    tp = (s32 *)&self->anim_speed;
    vec_sub_ab(&d, &hero_position_us, &self->position);
    switch (self->state) {
    case 0:
        *(s32 *)&self->anim_speed = -1;
        self->mode_flags |= 0x100;
        self->rotation = self->matrix[0];
        r = rand_range_us(-swivel_moby_yaw_limit_us, swivel_moby_yaw_limit_us);
        self->rotation.w = r;
        if (r < 0.0f)
            moby_set_state(self, 2, -1);
        else
            moby_set_state(self, 1, -1);
        break;
    case 1:
        if (swivel_moby_start_delay_us < self->state_time) {
            f32 lim, fc;
            if (*tp == -1 || (o = (struct SoundSlot *)(sound_slots_base_us + (*tp << 7)))->owner != self || !o->state)
                *tp = moby_play_sound_us(1, 4, self);
            fc = self->rotation.w - swivel_moby_turn_speed_us;
            lim = -swivel_moby_yaw_limit_us;
            self->rotation.w = fc;
            if (fc < lim) {
                if (*tp != -1) {
                    o = (struct SoundSlot *)(sound_slots_base_us + (*tp << 7));
                    if (o->owner == (void *)self && o->state)
                        sound_stop_us(*tp);
                }
                *tp = -1;
                self->rotation.w = -swivel_moby_yaw_limit_us;
                moby_set_state(self, 2, -1);
            }
        }
        break;
    case 2:
        if (swivel_moby_start_delay_us < self->state_time) {
            f32 lim, fc;
            if (*tp == -1 || (o = (struct SoundSlot *)(sound_slots_base_us + (*tp << 7)))->owner != (void *)self || !o->state)
                *tp = moby_play_sound_us(1, 4, self);
            lim = swivel_moby_yaw_limit_us;
            fc = self->rotation.w + swivel_moby_turn_speed_us;
            self->rotation.w = fc;
            if (lim < fc) {
                if (*tp != -1) {
                    o = (struct SoundSlot *)(sound_slots_base_us + (*tp << 7));
                    if (o->owner == (void *)self && o->state)
                        sound_stop_us(*tp);
                }
                *tp = -1;
                self->rotation.w = swivel_moby_yaw_limit_us;
                moby_set_state(self, 1, -1);
            }
        }
        break;
    case 3:
        if (swivel_moby_start_delay_us < self->state_time) {
            g = self->matrix[2];
            e = self->rotation;
            old = self->rotation.w;
            vec3_cross_us(&f, &g, &e);
            matrix_invert_rotation(&e, &e);
            vec_rotate_by_matrix_us(&h, &d, &e);
            h.z = 0.0f;
            vec_set_length_us(&h, &h, 1.0f);
            a = 0.0f;
            if (h.x < a) {
                if (h.y < a)
                    a = -swivel_moby_yaw_limit_us;
                else
                    a = swivel_moby_yaw_limit_us;
            } else {
                ft = h.y * 180.0f / 3.1415927f;
                if (ft < -swivel_moby_yaw_limit_us)
                    a = -swivel_moby_yaw_limit_us;
                else if (swivel_moby_yaw_limit_us < ft)
                    a = swivel_moby_yaw_limit_us;
                else
                    a = ft;
            }
            if (a < self->rotation.w) {
                self->rotation.w -= swivel_moby_turn_speed_us;
                if (self->rotation.w < a)
                    self->rotation.w = a;
            } else {
                self->rotation.w += swivel_moby_turn_speed_us;
                if (a < self->rotation.w)
                    self->rotation.w = a;
            }
            if (float_within(old, self->rotation.w, 0.01f)) {
                if (*tp != -1) {
                    o = (struct SoundSlot *)(sound_slots_base_us + (*tp << 7));
                    if (o->owner == (void *)self && o->state)
                        sound_stop_us(*tp);
                }
                *tp = -1;
            } else {
                if (*tp == -1 || (o = (struct SoundSlot *)(sound_slots_base_us + (*tp << 7)))->owner != (void *)self || !o->state)
                    *tp = moby_play_sound_us(1, 4, self);
            }
        }
        break;
    default:
        break;
    }
    d.z = 0.0f;
    dist = vec3_dot_us(&d, &d);
    if (self->state != 3) {
        if (dist < swivel_moby_notice_distance_squared_us) {
            moby_set_state(self, 3, -1);
            if (*tp != -1) {
                o = (struct SoundSlot *)(sound_slots_base_us + (*tp << 7));
                if (o->owner == (void *)self && o->state)
                    sound_stop_us(*tp);
            }
            *tp = -1;
        }
    } else {
        if (swivel_moby_lose_distance_squared_us < dist) {
            if (*tp != -1) {
                o = (struct SoundSlot *)(sound_slots_base_us + (*tp << 7));
                if (o->owner == (void *)self && o->state)
                    sound_stop_us(*tp);
            }
            *tp = -1;
            if (0.0f < self->rotation.w)
                moby_set_state(self, 1, -1);
            else
                moby_set_state(self, 2, -1);
        }
    }
    swivel_apply_yaw((u8 *)self);
    if (self->state_time <= 0xFFFE)
        self->state_time = self->state_time + 1;
    if (damage_queue_get(self, -1, 0) != 0) {
        if (*tp != -1) {
            o = (struct SoundSlot *)(sound_slots_base_us + (*tp << 7));
            if (o->owner == (void *)self && o->state)
                sound_stop_us(*tp);
        }
        *tp = -1;
        moby_play_sound_us(0, 0, self);
        crate_debris_spawn_us(self, 0x1F, &D_L19_001D66F0_003D5E78, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        t = 1.0f / ((SwivelMobyClass *)self->pclass)->scale;
        *(vu0_q *)&e = 0;
        e.x = 0.1f;
        e.z = 0.4f;
        vec_scale_us(&e, &e, t);
        *(vu0_q *)&f = 0;
        f.z = -0.116666675f;
        moby_particle_spray_us(self, &e, 0.1f, &f, 0x14, 0, 0.15f, swivel_moby_particle_spread_us * t * self->scale, 20.0f, 1.0f, 0);
        vec_scale_us(&e, &e, self->scale);
        vec_rotate_by_matrix_us(&e, &e, &self->matrix[0]);
        vec_add_ab(&e, &e, &self->position);
        func_L01_0032FE90_003D5E78(&e, 0, 0, 0, 0, 2, 5, 0, swivel_moby_explosion_scale_us * t * self->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        bolts_drop_level(self, 1, 0.0f);
        moby_remove_us(self);
    }
}
/* localdecomp:end func_L19_003D5E78 */
