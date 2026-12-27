#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_camera.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_00349C78 */
typedef struct {
    /* 0x00 */ u8 b[0x80];
} SoundSlotRow;

extern SoundSlotRow sound_slots_base_us[];
extern f32 D_001DD660_sda;
extern f32 D_001DD664_sda;
__asm__(".extern D_001DD660_sda, 4");
__asm__(".extern D_001DD664_sda, 4");
extern void timed_lowering_switch_take_hit(void *);
extern void front_moby_wobble_init_us(void *, void *, s32, s32, void *, s32, s32, s32, void *, void *, s32);
extern void moby_sway_update_us(void *, void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern f32 moby_anim_frame_number(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);

/* Steps a moby's five-state animation cycle (rise, hold, idle, wait, lower), easing its height
 * toward a target, blending animations, playing a sound at state 2 and stopping it when the cycle
 * ends. */
void moby_l03_hit_lowered_part_update_us(struct Moby *self) {
    struct MobyHitLoweredPartVars *s = self->pvar;
    SoundSlotRow *e;
    s32 id;
    u16 h;

    timed_lowering_switch_take_hit(self);
    switch (self->state) {
    case 0:
        s->position_z = self->position.z;
        front_moby_wobble_init_us(self, &s->wobble, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        *(vu0_q *)&s->wobble = *(vu0_q *)&self->position;
        s->wobble.z = s->wobble.z + D_001DD660_sda;
        if (self->cur_seq != 0) {
            moby_anim_blend_us(self, 0, 0, 0xA);
        }
        moby_set_state(self, 4, -1);
        break;
    case 1:
        s->wobble.z = s->wobble.z + ((s->position_z + D_001DD660_sda) - s->wobble.z) * D_001DD664_sda;
        if (self->class_byte != 0) {
            if (self->cur_seq != 1) {
                moby_anim_blend_us(self, 1, 0, 0xA);
            }
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        s->wobble.z = s->wobble.z + (s->position_z - s->wobble.z) * D_001DD664_sda;
        if (moby_state_entered(self) != 0) {
            self->collision = self->pclass->collision;
            s->sound_slot = moby_play_sound_us(0, 4, self);
        }
        if (self->anim_flags & 2) {
            if (self->cur_seq != 2) {
                moby_anim_blend_us(self, 2, 0, 0xA);
            }
            moby_set_state(self, 3, -1);
        }
        break;
    case 3:
        s->wobble.z = s->wobble.z + (s->position_z - s->wobble.z) * D_001DD664_sda;
        if (moby_state_entered(self) != 0) {
            s->unk_148 = 0xF0;
        }
        h = self->state_time;
        self->state_time = h + 1;
        if ((s->unk_150 + s->unk_154) * 60.0f < (f32)h) {
            if (self->cur_seq != 3) {
                moby_anim_blend_us(self, 3, 0, 0xA);
            }
            moby_set_state(self, 4, -1);
        }
        break;
    case 4:
        s->wobble.z = s->wobble.z + ((s->position_z + D_001DD660_sda) - s->wobble.z) * D_001DD664_sda;
        if (self->prev_seq == 3) {
            if (moby_anim_frame_number(self) > 5.0f) {
                self->collision = 0;
            }
        }
        if (self->anim_flags & 2) {
            if (self->cur_seq != 0) {
                moby_anim_blend_us(self, 0, 0, 0xA);
            }
            self->class_byte = 0;
            self->collision = 0;
            moby_set_state(self, 1, -1);
            id = s->sound_slot;
            if (id != -1) {
                e = &sound_slots_base_us[id];
                if (*(u8 **)&e->b[0xDC] == self && e->b[0xD0] != 0) {
                    sound_stop_us(id);
                }
            }
            s->sound_slot = -1;
        }
        break;
    }
    moby_sway_update_us(self, &s->wobble, 0);
}
/* localdecomp:end func_L03_00349C78 */
