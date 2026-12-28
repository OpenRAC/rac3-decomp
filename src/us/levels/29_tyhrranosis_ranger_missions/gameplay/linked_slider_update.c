#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_29.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/sound.h"
/* localdecomp:start func_L29_003D18C0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x70];
    s32 unk_70;
    u8 pad74[0xA];
    u8 unk_7E;
    u8 pad7F;
    s32 reverse;
    u8 pad84[4];
    f32 track_pos;
    s32 driver_index;
    vu0_v4 position;
    vu0_v4 position2;
    f32 accel;
    f32 velocity;
    f32 max_speed;
    f32 length;
    s32 sound;
} LinkedSliderVars;
extern u8 *moby_table_base_tyhrranosis_missions;
extern u8 sound_slots_base_us[];
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void (**class_vtable_get_kind0(s32, s32))(u8 *);
extern f32 (**class_vtable_get(s32, s32, s32))(u8 *);
extern void vec_lerp_cosine_eased(void *, void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);

/* Update of a moby that slides along a straight track (probably a platform or door). */
void linked_slider_update_us(struct Moby *self) {
    LinkedSliderVars *s1;
    vu0_v4 d;
    f32 t0, t1;
    f32 ang, hf, f20, f21, f22, f23, g0, g1, g2, f1;
    struct Moby *s0;
    struct Moby *s0b;
    struct SoundSlot *e;
    s32 a0;
    s32 a1;

    s1 = self->pvar;
    switch (self->state) {
    case 0:
        s1->velocity = 0.0f;
        s1->sound = -1;
        s1->position2 = self->position;
        ang = angle_add_us(self->rotation.z, s1->reverse != 0 ? DEG_TO_RAD(270.0f) : DEG_TO_RAD(90.0f));
        d.x = fast_cos_us(ang) * s1->length;
        d.y = fast_sin_us(ang) * s1->length;
        d.z = 0.0f;
        vec_add_ba(&self->position, &self->position, &d);
        s1->position = self->position;
        if (s1->unk_70 >= 0) {
            s1->max_speed = s1->max_speed * NTSC_FRAME_TIME;
            s1->accel = s1->accel * NTSC_FRAME_TIME;
            if (s1->unk_70 > 0) {
                void (**tt)(u8 *) = class_vtable_get_kind0(0x19E1, 0x6C);
                s1->unk_70 = -1;
                s1->unk_7E = 2;
                (*tt)((u8 *)self);
                return;
            }
        }
        s1->track_pos = 0.0f;
        if (s1->driver_index >= 0) {
            s0 = (struct Moby *)(moby_table_base_tyhrranosis_missions + (s1->driver_index << 8));
            hf = (*class_vtable_get(s0->oclass, 6, 4))(s0) * s1->length;
            s1->track_pos = hf;
            vec_lerp_cosine_eased(&self->position, &s1->position, &s1->position2, hf / s1->length);
            moby_set_state(self, 1, -1);
        } else {
            self->position = s1->position2;
            self->mode_flags = self->mode_flags | 2;
        }
        break;
    case 1:
        if (s1->driver_index == -1) {
            return;
        }
        s0b = (struct Moby *)(moby_table_base_tyhrranosis_missions + (s1->driver_index << 8));
        f23 = (*class_vtable_get(s0b->oclass, 6, 4))(s0b) * s1->length;
        if (s1->track_pos != f23) {
            a0 = s1->sound;
            if (a0 == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (a0 << 7)), e->owner != self) || e->state == 0) {
                s1->sound = moby_play_sound_us(0, 4, self);
            }
            f20 = s1->accel;
            if (f23 < s1->track_pos) {
                f20 = -f20;
            }
            if (s1->velocity != 0.0f) {
                g0 = fabs_asm(f23 - s1->track_pos);
                g1 = fabs_asm(s1->velocity);
                f22 = g0 / g1;
                t0 = 0.0f;
                t1 = 0.0f;
                if (quadratic_solve(&t0, &t1, s1->accel * -0.5f, g1, -g0) > 0) {
                    if (t0 > 0.0f && f22 < t0) {
                        f20 = -f20;
                    }
                }
            }
            s1->velocity = s1->velocity + f20;
            if (s1->velocity > s1->max_speed) {
                s1->velocity = s1->max_speed;
            }
            if (s1->velocity < -s1->max_speed) {
                s1->velocity = -s1->max_speed;
            }
            s1->track_pos = s1->track_pos + s1->velocity;
            if (s1->track_pos > s1->length) {
                s1->track_pos = s1->length;
            }
            if (s1->track_pos < 0.0f) {
                s1->track_pos = 0.0f;
            }
            if ((s1->velocity < 0.0f && s1->track_pos < f23) || (s1->velocity > 0.0f && s1->track_pos > f23)) {
                s1->track_pos = f23;
            }
            vec_lerp_cosine_eased(&self->position, &s1->position, &s1->position2, s1->track_pos / s1->length);
        } else {
            s1->velocity = 0.0f;
            a1 = s1->sound;
            if (a1 != -1) {
                e = (struct SoundSlot *)(sound_slots_base_us + (a1 << 7));
                if (e->owner == self && e->state != 0) {
                    sound_stop_us(a1);
                }
            }
            s1->sound = -1;
        }
        break;
    }
}
/* localdecomp:end func_L29_003D18C0 */
