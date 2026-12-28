#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_0039B580 */
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern s32 D_001D545C_sda_0039B580;
__asm__(".extern D_001D545C_sda_0039B580, 4");
extern u8 progress_flags_us[][16];
__asm__(".extern D_001BBC40, 16");
extern u8 hero_position_us[];
extern s16 *moby_groups_l02_us[];
extern u8 sound_slots_base_us[];
extern void joint_layer_drive(void *a, void *b, int c, float x, float y);
extern void swinging_structure_init_us(SwingingStructure *);
extern s32 point_in_shape_group(void *, s32);
extern void camera_flythrough_start(s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 timer_tick_short_us(void *);
extern float cosine_ease_us(float, float, float);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern s32 point_in_cuboid_us(void *, s32, s32);

/* Steps a door-like moby's state machine: opens or closes it when the level flag or group condition
 * changes, animates its rotation and height with cosine_ease, plays its sound, and returns to rest
 * (states 5 and 6). */
void swinging_structure_update_us(struct Moby *self) {
    SwingingStructureVars *p = self->pvar;
    float one, t, a;
    struct SoundSlot *e;
    s32 i;
    swinging_structure_init_us(self);
    switch (self->state) {
    case 1:
        if (p->zone == -1) break;
        if (point_in_shape_group(hero_position_us, p->zone) == 0) break;
        if (p->unk_A4 != 0 && (progress_flags_us[D_001D545C_sda_0039B580][self->mission] & 0x80)) break;
        if (p->record_index != -1) camera_flythrough_start(p->record_index);
        self->state = 3;
        p->damping = 0;
        p->timer = 120;
        one = 1.0f;
        t = p->damping;
        joint_layer_drive(self, p->layer, 0, one, t);
        break;
    case 2:
        if (p->zone != -1 && point_in_shape_group(hero_position_us, p->zone) != 0) {
            self->state = 4;
            p->damping = 0;
            p->timer = 120;
            one = 1.0f;
            t = p->damping;
            joint_layer_drive(self, p->layer, 0, one, t);
        }
        if (p->moby_group != 0xFF && moby_groups_l02_us[p->moby_group] != 0) {
            if (moby_group_count(p->moby_group, -1, 0) == 0) {
                self->state = 4;
                p->damping = 0;
                p->timer = 120;
                one = 1.0f;
                t = p->damping;
                joint_layer_drive(self, p->layer, 0, one, t);
            } else {
                if (progress_flags_us[D_001D545C_sda_0039B580][self->mission] & 0x80) {
                    self->state = 4;
                    p->damping = 0;
                    p->timer = 120;
                    one = 1.0f;
                    t = p->damping;
                    joint_layer_drive(self, p->layer, 0, one, t);
                }
                break;
            }
        }
        if (progress_flags_us[level_current_us][self->mission] & 0x80) {
            self->state = 4;
            p->damping = 0;
            p->timer = 120;
            one = 1.0f;
            t = p->damping;
            joint_layer_drive(self, p->layer, 0, one, t);
        }
        break;
    case 3:
        if (timer_tick_short_us(&p->timer)) {
            self->state = 6;
            break;
        }
        a = (float)p->timer * p->unk_08;
        if (p->unk_90 != 0) {
            p->damping = cosine_ease_us(DEG_TO_RAD(360.0f), 0.0f, a);
            joint_layer_drive(self, p->layer, 0, 1.0f, 0.0f);
            self->rotation.y = cosine_ease_us(-DEG_TO_RAD(90.0f), 0.0f, a);
            self->position.z = cosine_ease_us(p->unk_0C + 10.0f, p->unk_0C, a);
        } else {
            self->rotation.y = cosine_ease_us(DEG_TO_RAD(90.0f), 0.0f, a);
        }
        goto tail;
    case 4:
        if (timer_tick_short_us(&p->timer)) {
            self->state = 5;
            break;
        }
        a = (float)p->timer * p->unk_08;
        if (p->unk_90 != 0) {
            p->damping = cosine_ease_us(0.0f, DEG_TO_RAD(360.0f), a);
            joint_layer_drive(self, p->layer, 0, 1.0f, 0.0f);
            self->rotation.y = cosine_ease_us(0.0f, -DEG_TO_RAD(90.0f), a);
            self->position.z = cosine_ease_us(p->unk_0C, p->unk_0C + 10.0f, a);
        } else {
            self->rotation.y = cosine_ease_us(0.0f, DEG_TO_RAD(90.0f), a);
        }
    tail:
        if (sound_slot_active_for_moby(self, p->sound_slot) == 0) {
            p->sound_slot = moby_play_sound_us(0, 4, self);
        }
        break;
    case 5:
    case 6:
        p->damping = 0;
        one = 1.0f;
        t = p->damping;
        joint_layer_drive(self, p->layer, 0, one, t);
        i = p->sound_slot;
        if (i != -1) {
            e = (struct SoundSlot *)&sound_slots_base_us[i << 7];
            if (e->owner == self && e->state != 0) sound_stop_us(i);
        }
        p->sound_slot = -1;
        if (self->state == 6) {
            if (point_in_cuboid_us(hero_position_us, p->cuboid_index, 0) != 0) {
                self->state = 4;
                p->damping = 0;
                p->timer = 120;
                one = 1.0f;
                t = p->damping;
                joint_layer_drive(self, p->layer, 0, one, t);
            }
        }
        break;
    }
}

/* localdecomp:end func_L02_0039B580 */
