#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_29.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L29_003D34E8 */
#include "vu0.h"
typedef int s128_003D34E8 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x70];
    s32 w70;
    u8 pad74[0xA];
    u8 b7E;
    u8 pad7F;
    s32 reverse;
    u8 pad84[4];
    f32 track_pos;
    s32 driver_index;
    vu0_v4 far_end;
    vu0_v4 placed_pos;
    f32 accel;
    f32 velocity;
    f32 max_speed;
    f32 length;
    s32 sound_slot;
} LinkedSliderVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[0x13];
    u16 h34;
    u8 pad36[0x32];
    LinkedSliderVars *p68;
    u8 pad6C[0x8C];
    f32 fF8;
} LinkedSliderMoby;
extern u8 *moby_table_base_tyhrranosis_missions;
extern u8 sound_slots_base[];
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void (**class_vtable_get_kind0(s32, s32))(u8 *);
extern f32 (**class_vtable_get(s32, s32, s32))(u8 *);
extern void vec_lerp_cosine_eased(void *, void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);

/* Update of a moby that slides along a straight track (probably a platform or door). State 0
   lays the track out sideways from its placed position; state 1 eases it towards the distance
   reported by a linked driver moby, with limited acceleration and speed and a looping sound
   while moving. */
void linked_slider_update(LinkedSliderMoby *self) {
    LinkedSliderVars *pvars;
    vu0_v4 offset;
    f32 root_high, root_low;
    f32 angle, start_dist, accel, f21, brake_time, goal_dist, distance_left, speed, g2, f1;
    u8 *driver;
    u8 *driver_now;
    u8 *slot;
    s32 a0;
    s32 a1;

    pvars = self->p68;
    switch (self->b20) {
    case 0:
        pvars->velocity = 0.0f;
        pvars->sound_slot = -1;
        *(s128_003D34E8 *)&pvars->placed_pos = *(s128_003D34E8 *)&self->pos;
        angle = angle_add(self->fF8, pvars->reverse != 0 ? 4.71238899f : 1.57079637f);
        offset.x = fast_cos(angle) * pvars->length;
        offset.y = fast_sin(angle) * pvars->length;
        offset.z = 0.0f;
        vec_add_ba(&self->pos, &self->pos, &offset);
        *(s128_003D34E8 *)&pvars->far_end = *(s128_003D34E8 *)&self->pos;
        if (pvars->w70 >= 0) {
            pvars->max_speed = pvars->max_speed * 0.020000001f;
            pvars->accel = pvars->accel * 0.020000001f;
            if (pvars->w70 > 0) {
                void (**vtable)(u8 *) = class_vtable_get_kind0(0x19E1, 0x6C);
                pvars->w70 = -1;
                pvars->b7E = 2;
                (*vtable)((u8 *)self);
                return;
            }
        }
        pvars->track_pos = 0.0f;
        if (pvars->driver_index >= 0) {
            driver = moby_table_base_tyhrranosis_missions + (pvars->driver_index << 8);
            start_dist = (*class_vtable_get(*(s16 *)(driver + 0xAA), 6, 4))(driver) * pvars->length;
            pvars->track_pos = start_dist;
            vec_lerp_cosine_eased(&self->pos, &pvars->far_end, &pvars->placed_pos, start_dist / pvars->length);
            moby_set_state(self, 1, -1);
        } else {
            *(s128_003D34E8 *)&self->pos = *(s128_003D34E8 *)&pvars->placed_pos;
            self->h34 = self->h34 | 2;
        }
        break;
    case 1:
        if (pvars->driver_index == -1) {
            return;
        }
        driver_now = moby_table_base_tyhrranosis_missions + (pvars->driver_index << 8);
        goal_dist = (*class_vtable_get(*(s16 *)(driver_now + 0xAA), 6, 4))(driver_now) * pvars->length;
        if (pvars->track_pos != goal_dist) {
            a0 = pvars->sound_slot;
            if (a0 == -1 || (slot = sound_slots_base + (a0 << 7), *(void **)(slot + 0xDC) != self) || slot[0xD0] == 0) {
                pvars->sound_slot = moby_play_sound(0, 4, self);
            }
            accel = pvars->accel;
            if (goal_dist < pvars->track_pos) {
                accel = -accel;
            }
            if (pvars->velocity != 0.0f) {
                distance_left = fabs_asm(goal_dist - pvars->track_pos);
                speed = fabs_asm(pvars->velocity);
                brake_time = distance_left / speed;
                root_high = 0.0f;
                root_low = 0.0f;
                if (quadratic_solve(&root_high, &root_low, pvars->accel * -0.5f, speed, -distance_left) > 0) {
                    if (root_high > 0.0f && brake_time < root_high) {
                        accel = -accel;
                    }
                }
            }
            pvars->velocity = pvars->velocity + accel;
            if (pvars->velocity > pvars->max_speed) {
                pvars->velocity = pvars->max_speed;
            }
            if (pvars->velocity < -pvars->max_speed) {
                pvars->velocity = -pvars->max_speed;
            }
            pvars->track_pos = pvars->track_pos + pvars->velocity;
            if (pvars->track_pos > pvars->length) {
                pvars->track_pos = pvars->length;
            }
            if (pvars->track_pos < 0.0f) {
                pvars->track_pos = 0.0f;
            }
            if ((pvars->velocity < 0.0f && pvars->track_pos < goal_dist) || (pvars->velocity > 0.0f && pvars->track_pos > goal_dist)) {
                pvars->track_pos = goal_dist;
            }
            vec_lerp_cosine_eased(&self->pos, &pvars->far_end, &pvars->placed_pos, pvars->track_pos / pvars->length);
        } else {
            pvars->velocity = 0.0f;
            a1 = pvars->sound_slot;
            if (a1 != -1) {
                slot = sound_slots_base + (a1 << 7);
                if (*(void **)(slot + 0xDC) == self && slot[0xD0] != 0) {
                    sound_stop(a1);
                }
            }
            pvars->sound_slot = -1;
        }
        break;
    }
}
/* localdecomp:end func_L29_003D34E8 */

/* localdecomp:start func_L29_003D3930 */
typedef struct { u8 p0[4]; f32 length; u8 p8[0x20]; s32 driver_index; u8 p2C[0x34]; f32 max_speed; f32 accel; } S_3930_S;
typedef struct { u8 p0[0x80]; s32 f80; u8 p84[8]; s32 f8C; u8 p90[0x20]; f32 fB0; u8 pB4[4]; f32 fB8; f32 fBC; } S_3930_D;
typedef struct { u8 p0[0x68]; void *f68; } S_3930_O;
/* Copies a settings moby's values into a sliding moby's pvars: track length (a negative value
   reverses the direction, -1 leaves it alone), acceleration (default 0.01), top speed (default
   1.75) and the driver moby's index. */
void linked_slider_configure(S_3930_O *moby, S_3930_O *settings) {
    S_3930_D *pvars = moby->f68;
    S_3930_S *params = settings->f68;
    pvars->f80 = 0;
    if (params->length != -1.0f) {
        if (params->length < 0.0f) {
            pvars->f80 = 1;
            pvars->fBC = -params->length;
        } else {
            pvars->fBC = params->length;
        }
    }
    if (params->accel >= 0.0f) pvars->fB0 = params->accel; else pvars->fB0 = 0.01f;
    if (params->max_speed >= 0.0f) pvars->fB8 = params->max_speed; else pvars->fB8 = 1.75f;
    pvars->f8C = params->driver_index;
}
/* localdecomp:end func_L29_003D3930 */
