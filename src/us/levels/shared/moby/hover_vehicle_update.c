#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/moby_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `hover_vehicle_update` in src/levels/shared/moby/moby_align_to_ground.c: h12E
 * threshold 120 against PAL's 100 (60 Hz).
 */
/* localdecomp:start func_L09_003C9D18 */
#include "vu0.h"


extern HoverVehicleMoby *moby_array_base_tyhrranosis_us;
extern s32 D_L09_001D6694;
extern u8 annihilation_alt_scale_flag_us __attribute__((section(".data")));
extern f32 annihilation_alt_health_scale_us;
extern f32 challenge_health_scale_by_level_us[];
extern f32 hover_vehicle_max_health_us;
extern f32 hover_vehicle_max_health_level18_us;
extern HoverVehicleMotion hover_vehicle_motion_low_us[];
extern HoverVehicleMotion hover_vehicle_motion_high_us[];
extern u8 D_L09_002BB3A0[];
extern u8 D_L09_002BB42C[];
extern s32 hero_state_us[];
extern u8 camera_transform_tyhrranosis_us[];
extern struct { u8 pad[0x1A4]; u32 w1A4; } *hero_pad_us;

extern s32 level_chunk_is_current_at(void *);
extern void moby_remove_us(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 challenge_mode_active(void);
extern void moby_set_state(u8 *, s32, s32);
extern void fill_words_us(void *, s32, s32);
extern void hover_vehicle_reset(u8 *);
extern void moby_align_to_ground(u8 *);
extern void joint_layer_hook(void *, s32, void *);
extern void (**class_vtable_get_kind0(s32, s32))(void *);
extern void hover_vehicle_gunner_anim_update_us(void *);
extern void hover_vehicle_seat_hero(u8 *);
extern void hover_vehicle_physics_update_us(void *);
extern void hover_vehicle_parts_update_us(void *);
extern void hover_vehicle_driver_fire_us(void *);
extern void hover_vehicle_dismount_hero_us(u8 *);
extern void hover_vehicle_try_mount(u8 *);
extern void hero_death_done_us(void);
extern void hover_vehicle_auto_turret_update_us(void *);
extern void hover_vehicle_damage_update_us(void *);
extern void skill_point_award(s32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

extern s32 level_current_us;
extern void hover_vehicle_sounds(void *);

/* Update function of the hover vehicle: hides or restores it, sets it up on first run, then by
   state (parked, driven, coasting after being left, respawning) runs mounting, physics, weapons,
   the gunner, damage and sounds. */
void hover_vehicle_update_us(HoverVehicleMoby *self) {
    HoverVehiclePvars *s;
    HoverVehicleMotion *o;
    struct Moby *m;
    f32 k;
    s32 i;
    s32 j;
    s32 n;
    s32 v;
    void (**fp)(void *);

    if (level_chunk_is_current_at(self->pos) == 0) {
        return;
    }
    s = self->sub;
    if (s->unk_62 == 1) {
        moby_remove_us(self);
        return;
    }
    if (D_L09_001D6694 == 2) {
        if ((*(u8 *)&self->mode_flags ^ 1) & 1) {
            self->collision = 0;
            self->mode_flags = (self->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(self, 1);
            s->unk_7D0 = 1;
        }
    } else if (s->unk_7D0 != 0) {
        self->mode_flags &= ~0x41;
        self->mode_flags |= self->pclass->unk_44 & 0x1000;
        self->collision = self->pclass->collision;
        s->unk_7D0 = 0;
    }
    o = s->motion_table;
    switch (self->state) {
    case 0:
        for (i = 0; i < 7; i++) {
            if (s->unk_7B4[i] != -1) {
                struct Moby *q = &moby_array_base_tyhrranosis_us[s->unk_7B4[i]];
                q->collision = 0;
                q->mode_flags |= 0x41;
            }
        }
        self->pclass->unk_46 = 13;
        s->unk_00 = &self->sub->health;
        self->mode_flags |= 0x5020;
        k = 1.0f;
        if (challenge_mode_active()) {
            v = level_current_us;
            if (v == 7 && annihilation_alt_scale_flag_us != 0) {
                k = annihilation_alt_health_scale_us;
            } else {
                k = challenge_health_scale_by_level_us[v];
            }
        }
        if (level_current_us == 0x12) {
            s->health = hover_vehicle_max_health_level18_us * k;
            s->max_health = s->health;
        } else if (level_current_us == 0x14) {
            s->health = 200.0f * k;
            s->max_health = s->health;
        } else {
            s->health = hover_vehicle_max_health_us * k;
            s->max_health = s->health;
        }
        s->unk_3E = 3;
        s->unk_40 = 0.95f;
        self->draw_dist = 0x1FF;
        self->update_dist = 0xFF;
        if (s->gunner_moby_index != -1) {
            m = &moby_array_base_tyhrranosis_us[s->gunner_moby_index];
            moby_set_state((u8 *)m, 1, -1);
            m->mode_flags |= 0x100;
            m->scale = m->pclass->scale * 0.78f;
        }
        if (self->pos[2] < 600.0f) {
            fill_words_us(hover_vehicle_motion_low_us, 0, 0x140);
            s->motion_table = hover_vehicle_motion_low_us;
        } else {
            fill_words_us(hover_vehicle_motion_high_us, 0, 0x140);
            s->motion_table = hover_vehicle_motion_high_us;
        }
        s->motion_table->unk_124 = 0;
        s->motion_table->vehicle = self;
        s->unk_760 = 0;
        s->unk_764[0] = 0;
        s->unk_764[1] = 0;
        s->unk_764[2] = 0;
        s->unk_764[3] = 0;
        s->unk_764[4] = 0;
        s->unk_762 = 0;
        s->unk_778 = -1;
        s->unk_77C = -1;
        s->unk_780 = -1;
        s->unk_784 = -1;
        s->unk_788 = 2;
        for (n = 3; n >= 0; n--) {
            s->unk_790[n] = 0;
        }
        s->unk_75C = 0;
        s->unk_6DC = self->pos[2];
        if (level_current_us == 0x15CC || level_current_us == 0xBC2 || level_current_us == 0x18) {
            s->unk_715 = 0;
            s->unk_720 = D_L09_002BB3A0;
        } else {
            s->unk_715 = 1;
            s->unk_720 = D_L09_002BB42C;
        }
        hover_vehicle_reset((u8 *)self);
        moby_align_to_ground((u8 *)self);
        s->motion_table->unk_E0 = *(vu0_q *)self->pos;
        s->motion_table->rotation = self->rotation;
        self->scale = self->pclass->unk_24 * 0.75f;
        for (j = 0; j < 17; j++) {
            if ((s->slots + j)->unk_01 == 0) {
                joint_layer_hook(self, j, s->slots + j);
            }
        }
        if (s->unk_1D0 > 0) {
            fp = class_vtable_get_kind0(0x19E1, 0x6C);
            s->unk_1D0 = -1;
            s->unk_1DE = 5;
            s->unk_1DF = 0;
            (*fp)(self);
        } else {
            if (s->gunner_moby_index != -1) {
                hover_vehicle_gunner_anim_update_us(self);
            }
            moby_set_state((u8 *)self, 1, -1);
        }
        break;
    case 2:
        hover_vehicle_seat_hero((u8 *)self);
        hover_vehicle_physics_update_us(self);
        hover_vehicle_parts_update_us(self);
        if (s->gunner_moby_index == -1) {
            hover_vehicle_driver_fire_us(self);
        }
        if (hero_pad_us->w1A4 & 0x10) {
            hover_vehicle_dismount_hero_us((u8 *)self);
        }
        break;
    case 3:
        if (__builtin_fabsf(s->motion_table->unk_138) < 0.001f && __builtin_fabsf(s->unk_650) < 0.001f
            && __builtin_fabsf(s->unk_654) < 0.001f && __builtin_fabsf(s->unk_658) < 0.001f) {
            o->unk_138 = 0.0f;
            qzero(&o->unk_C0);
            moby_set_state((u8 *)self, 1, -1);
        } else {
            hover_vehicle_physics_update_us(self);
            hover_vehicle_parts_update_us(self);
        }
    case 1:
        hover_vehicle_try_mount((u8 *)self);
        break;
    case 4:
        if (self->class_byte == 0) {
            if (hero_state_us[0] == 0x31) {
                hover_vehicle_dismount_hero_us((u8 *)self);
                hero_death_done_us();
            }
            moby_set_state((u8 *)self, 1, -1);
            if (s->gunner_moby_index != -1) {
                struct Moby *q = &moby_array_base_tyhrranosis_us[s->gunner_moby_index];
                q->mode_flags &= ~0x41;
                q->mode_flags |= q->pclass->mode_flags & 0x1000;
                q->collision = q->pclass->collision;
            }
        }
        break;
    }
    if (s->gunner_moby_index != -1) {
        if (s->unk_710 & 4) {
            hover_vehicle_auto_turret_update_us(self);
        }
        hover_vehicle_gunner_anim_update_us(self);
    }
    hover_vehicle_damage_update_us(self);
    self->counter++;
    if (s->motion_table != 0) {
        if (s->motion_table->unk_12A != 0) {
            s->motion_table->unk_12E = s->motion_table->unk_12A;
        }
        if (level_current_us == 0x12 && s->motion_table->unk_12A == 0 && s->motion_table->unk_12E > 120) {
            skill_point_award(0);
        }
    }
    if (self->in_view != 0) {
        if (vec_distance_squared(camera_transform_tyhrranosis_us, self->pos) < 484.0f) {
            moby_ground_probe(self);
            self->shadow_range = 20;
        }
    }
    hover_vehicle_sounds(self);
}
/* localdecomp:end func_L09_003C9D18 */
