#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_29.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/sound.h"

/* localdecomp:start func_L29_003D34E8 */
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
    vu0_v4 far_end;
    vu0_v4 placed_pos;
    f32 accel;
    f32 velocity;
    f32 max_speed;
    f32 length;
    s32 sound_slot;
} LinkedSliderVars;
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
void linked_slider_update(struct Moby *self) {
    LinkedSliderVars *pvars;
    vu0_v4 offset;
    f32 root_high, root_low;
    f32 angle, start_dist, accel, f21, brake_time, goal_dist, distance_left, speed, g2, f1;
    struct Moby *driver;
    struct Moby *driver_now;
    struct SoundSlot *slot;
    s32 a0;
    s32 a1;

    pvars = self->pvar;
    switch (self->state) {
    case 0:
        pvars->velocity = 0.0f;
        pvars->sound_slot = -1;
        pvars->placed_pos = self->position;
        angle = angle_add(self->rotation.z, pvars->reverse != 0 ? 4.71238899f : 1.57079637f);
        offset.x = fast_cos(angle) * pvars->length;
        offset.y = fast_sin(angle) * pvars->length;
        offset.z = 0.0f;
        vec_add_ba(&self->position, &self->position, &offset);
        pvars->far_end = self->position;
        if (pvars->unk_70 >= 0) {
            pvars->max_speed = pvars->max_speed * 0.020000001f;
            pvars->accel = pvars->accel * 0.020000001f;
            if (pvars->unk_70 > 0) {
                void (**vtable)(u8 *) = class_vtable_get_kind0(0x19E1, 0x6C);
                pvars->unk_70 = -1;
                pvars->unk_7E = 2;
                (*vtable)((u8 *)self);
                return;
            }
        }
        pvars->track_pos = 0.0f;
        if (pvars->driver_index >= 0) {
            driver = moby_table_base_tyhrranosis_missions + (pvars->driver_index << 8);
            start_dist = (*class_vtable_get(driver->oclass, 6, 4))(driver) * pvars->length;
            pvars->track_pos = start_dist;
            vec_lerp_cosine_eased(&self->position, &pvars->far_end, &pvars->placed_pos, start_dist / pvars->length);
            moby_set_state(self, 1, -1);
        } else {
            self->position = pvars->placed_pos;
            self->mode_flags = self->mode_flags | 2;
        }
        break;
    case 1:
        if (pvars->driver_index == -1) {
            return;
        }
        driver_now = (struct Moby *)(moby_table_base_tyhrranosis_missions + (pvars->driver_index << 8));
        goal_dist = (*class_vtable_get(driver_now->oclass, 6, 4))(driver_now) * pvars->length;
        if (pvars->track_pos != goal_dist) {
            a0 = pvars->sound_slot;
            if (a0 == -1 || (slot = (struct SoundSlot *)(sound_slots_base + (a0 << 7)), slot->owner != self) || slot->state == 0) {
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
            vec_lerp_cosine_eased(&self->position, &pvars->far_end, &pvars->placed_pos, pvars->track_pos / pvars->length);
        } else {
            pvars->velocity = 0.0f;
            a1 = pvars->sound_slot;
            if (a1 != -1) {
                slot = (struct SoundSlot *)(sound_slots_base + (a1 << 7));
                if (slot->owner == self && slot->state != 0) {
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
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 length;
    /* 0x08 */ u8 unk_08[0x20];
    /* 0x28 */ s32 driver_index;
    /* 0x2C */ u8 unk_2C[0x34];
    /* 0x60 */ f32 max_speed;
    /* 0x64 */ f32 accel;
} S_3930_S;
typedef struct {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 unk_84[8];
    /* 0x8C */ s32 driver_index;
    /* 0x90 */ u8 unk_90[0x20];
    /* 0xB0 */ f32 accel;
    /* 0xB4 */ u8 unk_B4[4];
    /* 0xB8 */ f32 max_speed;
    /* 0xBC */ f32 length;
} S_3930_D;
typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ void *pvars;
} S_3930_O;
/* Copies a settings moby's values into a sliding moby's pvars: track length (a negative value
   reverses the direction, -1 leaves it alone), acceleration (default 0.01), top speed (default
   1.75) and the driver moby's index. */
void linked_slider_configure(struct Moby *moby, S_3930_O *settings) {
    S_3930_D *pvars = moby->pvar;
    S_3930_S *params = settings->pvars;
    pvars->unk_80 = 0;
    if (params->length != -1.0f) {
        if (params->length < 0.0f) {
            pvars->unk_80 = 1;
            pvars->length = -params->length;
        } else {
            pvars->length = params->length;
        }
    }
    if (params->accel >= 0.0f) pvars->accel = params->accel; else pvars->accel = 0.01f;
    if (params->max_speed >= 0.0f) pvars->max_speed = params->max_speed; else pvars->max_speed = 1.75f;
    pvars->driver_index = params->driver_index;
}
/* localdecomp:end func_L29_003D3930 */
