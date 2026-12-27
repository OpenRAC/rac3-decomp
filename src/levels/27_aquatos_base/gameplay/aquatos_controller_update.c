#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_27.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_27.h"
#include "names/levels/shared.h"
#include "names/variants/levels/27_aquatos_base/gameplay/aquatos_controller_update.h"
#include "pvars/aquatos_base.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L27_003A1250 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 unk_0C;
} S_1250_V;
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 pad21[0x13];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 pad36[0x32];
    /* 0x68 */ S_1250_V *unk_68;
    /* 0x6C */ u8 pad6C[0x2C];
    /* 0x98 */ s32 unk_98;
} S_1250_E;
extern u8 *moby_array;
extern struct AquatosCuboid *cuboid_table;
extern s16 *moby_groups[];
extern u8 sound_slots_base[];
extern struct HeroPosition hero_position;
extern s32 game_mode_aquatos;
__asm__(".extern D_L27_001D6694, 4");
extern s32 game_mode_requested;
extern CutscenePlayback playing_scene_record_aquatos_base;
extern f32 D_L27_001D6720;
extern u8 popup_queue[];
extern s32 D_00142C68[];
extern u8 D_00142CC1[];
extern u8 D_00142D61[];
extern s16 D_001A7464[];
extern s32 moby_group_count_aquatos;
__asm__(".extern D_001DED58_sda, 4");
extern s32 D_001DE060_sda;
__asm__(".extern D_001DE060_sda, 4");
extern s32 mp_stats_unlock_progress;
__asm__(".extern D_001DE0A0_sda, 4");
extern s32 D_001DE0A4_sda;
__asm__(".extern D_001DE0A4_sda, 4");
extern f32 D_001DE0A8_sda;
__asm__(".extern D_001DE0A8_sda, 4");
extern f32 D_001DE0AC_sda;
__asm__(".extern D_001DE0AC_sda, 4");
extern s32 level_chunk_is_current_at(void *);
extern void moby_sounds_stop(void *, s32);
extern void sound_stop(s32);
extern void aquatos_controller_init(struct Moby *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
extern void objectives_refresh_all(void);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void aquatos_controller_part1_update(struct Moby *);
extern void aquatos_controller_part2_update(struct Moby *);
extern void aquatos_controller_start_reactions();
extern void aquatos_security_update();
extern f32 dist2_xy(void *, void *);
extern f32 vec3_dot(void *, void *);
extern void fx_curve_wobble_init(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void hero_damage(s32);
extern s32 hero_change_state_aquatos_base(s32, s32);
extern void curve_handles_wobble(void *, void *);
extern void draw_callback2_add(void *, void *);
extern void aquatos_security_beam_draw(struct Moby *);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x19DC];
    /* 0x19DC */ f32 unk_19DC;
    /* 0x19E0 */ u8 pad_19E0[0xDF0];
    /* 0x27D0 */ s32 unk_27D0;
} AquatosControllerUpdateHeroPosition;


/*
 * Update of the moby that runs Aquatos Base's scripted sequence and security: steps its states,
 * queues cutscenes and hands over to the two part updates chosen by the sub-state. When the alert
 * state is 1 it picks the nearest member of its moby group that faces the hero, then damages him
 * by all his health and draws a beam between them.
 */
void aquatos_controller_update(struct Moby *self) {
    struct AquatosControllerVars *pvars;
    s32 v;
    u8 part;
    if (level_chunk_is_current_at(&self->position) == 0) return;
    pvars = self->pvar;
    if (game_mode_aquatos == 1 || game_mode_aquatos == 2 || game_mode_requested == 1 || game_mode_requested == 2) {
        if (game_mode_aquatos == 2 && playing_scene_record_aquatos_base.slot == 1) {
            ((S_1250_E *)((pvars->unk_58 << 8) + (s32)moby_array))->unk_34 |= 0x41;
            ((S_1250_E *)((pvars->unk_58 << 8) + (s32)moby_array))->unk_34 &= 0xEFFF;
            ((S_1250_E *)((pvars->unk_58 << 8) + (s32)moby_array))->unk_98 = 0;
            moby_sounds_stop(moby_array + (pvars->unk_58 << 8), 1);
        }
        if (pvars->slot != -1) {
            struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (pvars->slot << 7));
            if (e->owner == self && e->state != 0) sound_stop(pvars->slot);
        }
        pvars->slot = -1;
        return;
    }
    part = self->behavior;
    if (part == 0) {
        if (self->state == 0) aquatos_controller_init(self);
        if (self->state == 1) {
            if (point_in_cuboid(&hero_position, pvars->unk_28, 0) != 0) moby_set_state(self, 2, -1);
        }
        if (self->state == 2) {
            if (moby_state_entered(self) != 0) {
                if (pvars->unk_50 == 0 && popup_queue_push(popup_queue, 0xC6) != 0) {
                    popup_queue_show_next(popup_queue);
                    D_L27_001D6720 = 2.0f;
                    pvars->unk_50 = 1;
                }
            } else {
                moby_set_state(self, 4, 2);
            }
        }
        if (self->state == 3) {
            if (moby_state_entered(self) != 0) {
                if ((D_00142C68[0] & 0x200) == 0 && pvars->unk_53 == 0 && popup_queue_push(popup_queue, 0xC9) != 0) {
                    popup_queue_show_next(popup_queue);
                    pvars->unk_53 = 1;
                    D_00142CC1[0] = 1;
                    D_00142D61[0] = 1;
                    objectives_refresh_all();
                }
            } else {
                D_001A7464[0] = 0;
            }
        }
        if (self->state == 3 && pvars->unk_5C == 0 && game_mode_in_cutscene() == 0) {
            pvars->unk_5C = 1;
            hero_teleport((u8 *)cuboid_table + (pvars->unk_1E0 << 7) + 0x30, (u8 *)cuboid_table + (pvars->unk_1E0 << 7) + 0x70, 0, 1);
        }
        ((S_1250_E *)((pvars->unk_F4 << 8) + (s32)moby_array))->unk_68->unk_0C = ((S_1250_E *)((pvars->unk_124 << 8) + (s32)moby_array))->unk_68->unk_00;
    } else if (part == 1) {
        aquatos_controller_part1_update(self);
    } else if (part == 2) {
        aquatos_controller_part2_update(self);
    }
    aquatos_controller_start_reactions(self);
    aquatos_security_update(self);
    if (pvars->unk_6C == 1) {
        u8 *nearest = 0;
        f32 nearest_distance = 100000000.0f;
        s16 *group_entry = moby_groups[pvars->moby_group_index];
        vu0_v4 to_hero;
        while ((pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= moby_group_count_aquatos && group_entry != 0 && (group_entry[-1] >= 0 || group_entry == moby_groups[pvars->moby_group_index])) {
            u8 *e = moby_array + ((*(u16 *)group_entry & 0x7FFF) << 8);
            f32 dist;
            if (e == 0) break;
            dist = dist2_xy(e + 0x10, &hero_position);
            if (dist < nearest_distance) {
                vec_sub_ba(&to_hero, &hero_position, e + 0x10);
                if (0.0f < vec3_dot(&to_hero, e + 0xE0)) {
                    nearest_distance = dist;
                    nearest = e;
                }
            }
            group_entry++;
        }
        if (nearest != 0) {
            fx_curve_wobble_init(&pvars->curve, &D_001DE060_sda);
            vec_scale(&pvars->curve, nearest + 0xE0, D_001DE0AC_sda);
            vec_add_ba(&pvars->curve, &pvars->curve, nearest + 0x10);
            *(vu0_q *)&pvars->unk_140 = *(vu0_q *)&hero_position;
            pvars->unk_140.z += D_001DE0A8_sda;
            pvars->unk_150 = pvars->unk_154 = mp_stats_unlock_progress;
            pvars->unk_158 = pvars->unk_15C = D_001DE0A4_sda;
            /* The damage is the hero's current health (hero +0x2850), so the hit is fatal. */
            hero_damage(((AquatosControllerUpdateHeroPosition *)(&hero_position))->unk_27D0);
            hero_change_state_aquatos_base(0x82, 1);
            pvars->unk_6C = 2;
        }
    }
    if (pvars->unk_6C == 2) {
        *(vu0_q *)&pvars->unk_140 = *(vu0_q *)&hero_position;
        pvars->unk_140.z += D_001DE0A8_sda;
        curve_handles_wobble(&pvars->curve, &D_001DE060_sda);
        draw_callback2_add(aquatos_security_beam_draw, self);
    }
}
/* localdecomp:end func_L27_003A1250 */

/* localdecomp:start func_L27_003A17B0 */
extern u8 progress_flags[];
extern s32 level_current;
extern s32 game_mode_cooldown_active(void);
extern void refresh_moby_spatial_bounds_from_basis(void *);

/* First-frame setup of the Aquatos Base controller: resets its flags, lowers moby f90 by 15
   units, shows or hides its two other mobys, and restores the later states from the level's
   progress flags. */
void aquatos_controller_init(struct Moby *self) {
    struct AquatosControllerVars *pvars = self->pvar;
    AquatosControllerUpdateView *rising_moby;
    pvars->unk_50 = 0;
    pvars->unk_51 = 0;
    pvars->unk_52 = 0;
    pvars->unk_53 = 0;
    rising_moby = (AquatosControllerUpdateView *)(moby_array + (pvars->unk_90 << 8));
    pvars->unk_18 = 0;
    pvars->unk_14 = 0xFA;
    pvars->slot = -1;
    pvars->unk_24 = -1;
    pvars->unk_1C = 0;
    pvars->unk_74 = 0;
    pvars->unk_6C = 0;
    pvars->volume = 0;
    pvars->counter = 0;
    pvars->unk_80 = rising_moby->unk_10;
    rising_moby->unk_36 = 0x7F80;
    rising_moby->unk_10.z += -15.0f;
    moby_set_state(self, 1, 0);
    if (game_mode_cooldown_active() != 0) {
        pvars->unk_51 = 1;
        *(vu0_q *)&((AquatosControllerUpdateView *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_10 = *(vu0_q *)&((Cuboid *)cuboid_table)[pvars->unk_60].position;
        *(vu0_q *)&((AquatosControllerUpdateView *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_F0 = *(vu0_q *)&((Cuboid *)cuboid_table)[pvars->unk_60].angles;
        ((AquatosControllerUpdateView *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_34 &= 0xFFBE;
        ((AquatosControllerUpdateView *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_34 |= ((AquatosControllerUpdateView *)((pvars->unk_04 << 8) + moby_array))->unk_24->unk_44 & 0x1000;
        ((AquatosControllerUpdateView *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_98 = ((AquatosControllerUpdateView *)((pvars->unk_04 << 8) + moby_array))->unk_24->unk_10;
        ((AquatosControllerUpdateView *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_34 &= 0xFFFD;
        ((AquatosControllerUpdateView *)((pvars->unk_58 << 8) + (s32)moby_array))->unk_34 |= 0x41;
        ((AquatosControllerUpdateView *)((pvars->unk_58 << 8) + (s32)moby_array))->unk_34 &= 0xEFFF;
        ((AquatosControllerUpdateView *)((pvars->unk_58 << 8) + (s32)moby_array))->unk_98 = 0;
        moby_sounds_stop(moby_array + (pvars->unk_58 << 8), 1);
    } else {
        pvars->unk_51 = 0;
        ((AquatosControllerUpdateView *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_34 |= 0x41;
        ((AquatosControllerUpdateView *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_34 &= 0xEFFF;
        ((AquatosControllerUpdateView *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_98 = 0;
        moby_sounds_stop(moby_array + (pvars->unk_04 << 8), 1);
        ((AquatosControllerUpdateView *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_34 |= 2;
    }
    if (progress_flags[pvars->unk_2C + (level_current << 4)] & 0x80) {
        pvars->unk_50 = 1;
        moby_set_state(self, 4, 2);
    }
    if (progress_flags[pvars->flag + (level_current << 4)] & 0x80) {
        pvars->unk_52 = 1;
        moby_set_state(self, 5, 1);
    }
    if (progress_flags[pvars->unk_34 + (level_current << 4)] & 0x80) {
        rising_moby->unk_10 = pvars->unk_80;
        pvars->unk_74 = 1;
        moby_set_state(self, 6, 2);
    }
    if (progress_flags[pvars->flag2 + (level_current << 4)] & 0x80) {
        moby_set_state(self, 7, 1);
    }
    refresh_moby_spatial_bounds_from_basis(rising_moby);
}
/* localdecomp:end func_L27_003A17B0 */

/* localdecomp:start func_L27_003A1B30 */
/*
 * Notes: the file's own context already declares `aquatos_controller_part1_update`(u8 *) and
 * `point_in_cuboid` / `vec_scale` / `hero_change_state_aquatos_base`, so their declarations are
 * not repeated here. - D_001A818C, not D_001B818C: retail's %hi/%lo pair points at 0x001A818C. -
 * the trailing `point_in_cuboid` call passes d->f68 (0x68 of the S_D), not d. - each `i = d->fXX`
 * is a block-scoped local: one shared variable stays in $a1 across blocks, while retail uses
 * $v1/$a0/$a1 per block. - the o0->pos / o0->vF0 copies are vu0_q casts, not struct/vu0_v4
 * assignments: the integer store makes gcc reload d->f78 and `cuboid_table` after it, as retail
 * does. - d->f70 = 0 comes before the o0/o4 address computations; that order is what makes the
 * first DEE load precede the moby base load. - the action if body is the whole middle (stops cse
 * of 1.0f); `hero` is the Hero union (ptr[0x970] / i[0x971]); vec_sub_ba / vec_add_ab for the
 * vector block; d->f70 += 1.0f through a temporary and a.z + -15.0f (not -=).
 */


extern struct Hero hero;
extern u8 *moby_array_sda;
__asm__(".extern D_001DED1C_sda, 4");
extern struct Moby *moby_array_003A1B30;
__asm__(".extern D_L27_001DED1C_003A1B30, 16");
extern AquatosControllerPart1UpdateView *cuboid_table_003A1B30;
__asm__(".extern D_L27_001DEE00_003A1B30, 16");
extern s32 D_001A818C[4];
extern u8 camera_transform_aquatos[];
extern s32 moby_substate_entered(void *);
extern void aquatos_controller_part1_enter();
extern s32 point_in_shape_group(void *, s32);
extern void help_show(s32, s32);
extern f32 fast_atan2(f32, f32);
extern void guise_talker_walk_to(void *, f32, void *, s32);

extern void enter_state_32_if_flagged(void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 moby_is_triggered(void *);

extern s32 moby_play_sound(s32, s32, void *);
extern f32 vec_distance_xy(void *, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void progress_flag_set(s32);


/* First part of the controller's work (sub-state 1): raises the alert once any watched moby is
   missing or destroyed, sends living creatures to probable door buttons while those are unused,
   copies each button's output to what it operates, raises moby f90 from the floor under a
   scripted camera, and moves to the next state when the hero reaches a cuboid. */
void aquatos_controller_part1_update(struct Moby *moby) {
    struct Moby *self = moby;
    AquatosPart1Vars *pvars = self->pvar;
    struct Moby *rising_moby, *lead_moby, *partner_moby;
    struct SoundSlot *sound;
    vu0_v4 a, raised_position, offset;
    f32 frames, ratio, progress;

    if (moby_substate_entered(self) != 0) {
        aquatos_controller_part1_enter(self);
        pvars->unk_DC = 0;
    }
    if (pvars->unk_6C == 0) {
        if ((pvars->unk_C4 == -1 || ((struct Moby *)((pvars->unk_C4 << 8) + (s32)moby_array_sda))->state == 0xFE || ((struct Moby *)((pvars->unk_C4 << 8) + moby_array_sda))->state == 0xFD) ||
            (pvars->unk_C8 == -1 || ((struct Moby *)((pvars->unk_C8 << 8) + (s32)moby_array_sda))->state == 0xFE || ((struct Moby *)((pvars->unk_C8 << 8) + moby_array_sda))->state == 0xFD) ||
            (pvars->unk_CC == -1 || ((struct Moby *)((pvars->unk_CC << 8) + (s32)moby_array_sda))->state == 0xFE || ((struct Moby *)((pvars->unk_CC << 8) + moby_array_sda))->state == 0xFD) ||
            (pvars->unk_D0 == -1 || ((struct Moby *)((pvars->unk_D0 << 8) + (s32)moby_array_sda))->state == 0xFE || ((struct Moby *)((pvars->unk_D0 << 8) + moby_array_sda))->state == 0xFD) ||
            (pvars->unk_7C == -1 || ((struct Moby *)((pvars->unk_7C << 8) + (s32)moby_array_sda))->state == 0xFE || ((struct Moby *)((pvars->unk_7C << 8) + moby_array_sda))->state == 0xFD) ||
            (pvars->unk_D4 == -1 || ((struct Moby *)((pvars->unk_D4 << 8) + (s32)moby_array_sda))->state == 0xFE || ((struct Moby *)((pvars->unk_D4 << 8) + moby_array_sda))->state == 0xFD) ||
            (pvars->unk_98 == -1 || ((struct Moby *)((pvars->unk_98 << 8) + (s32)moby_array_sda))->state == 0xFE || ((struct Moby *)((pvars->unk_98 << 8) + (s32)moby_array_sda))->state == 0xFD) ||
            (pvars->unk_9C == -1 || ((struct Moby *)((pvars->unk_9C << 8) + (s32)moby_array_sda))->state == 0xFE || ((struct Moby *)((pvars->unk_9C << 8) + (s32)moby_array_sda))->state == 0xFD))
            pvars->unk_6C = 1;
    }
    if (point_in_shape_group(&hero.pos, pvars->zone) == 0) {
        if ((progress_flags[pvars->flag + (level_current << 4)] & 0x80) == 0) {
            if (hero.body_moby->oclass != 0x1A4E &&
                hero.state_type != 0x14 && hero.state_type != 0x19 && D_001A818C[0] >= 0) {
                help_show(0xBA6, 0x49);
            }
        }
    }
    if (((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_E0].pvar)->unk_0C == 0) {
        s32 i = pvars->unk_C4;
        if (i != -1 && moby_array_003A1B30[i].state != 0xFE && moby_array_003A1B30[i].state != 0xFD &&
            ((AquatosLinkedVars *)moby_array_003A1B30[i].pvar)->unk_4A0 > 0) {
            a = moby_array_003A1B30[pvars->unk_118].position;
            guise_talker_walk_to(&moby_array_003A1B30[i],
                fast_atan2(hero.body_moby->position.x - moby_array_003A1B30[pvars->unk_118].position.x,
                              hero.body_moby->position.y - moby_array_003A1B30[pvars->unk_118].position.y), &a, 0);
        }
    }
    /* Each of these copies one moby's output word (pvars +0x0) into another's input word (pvars
       +0xC). */
    ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_E0].pvar)->unk_0C = ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_118].pvar)->unk_00;

    if (((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_E4].pvar)->unk_0C == 0) {
        s32 i = pvars->unk_CC;
        if (i != -1 && moby_array_003A1B30[i].state != 0xFE && moby_array_003A1B30[i].state != 0xFD &&
            ((AquatosLinkedVars *)moby_array_003A1B30[i].pvar)->unk_4A0 > 0) {
            a = moby_array_003A1B30[pvars->unk_11C].position;
            guise_talker_walk_to(&moby_array_003A1B30[i],
                fast_atan2(hero.body_moby->position.x - moby_array_003A1B30[pvars->unk_11C].position.x,
                              hero.body_moby->position.y - moby_array_003A1B30[pvars->unk_11C].position.y), &a, 0);
        }
    }
    ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_E4].pvar)->unk_0C = ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_11C].pvar)->unk_00;

    if (((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_E8].pvar)->unk_0C == 0) {
        s32 i = pvars->unk_D4;
        if (i != -1 && moby_array_003A1B30[i].state != 0xFE && moby_array_003A1B30[i].state != 0xFD &&
            ((AquatosLinkedVars *)moby_array_003A1B30[i].pvar)->unk_4A0 > 0) {
            a = moby_array_003A1B30[pvars->unk_120].position;
            guise_talker_walk_to(&moby_array_003A1B30[i],
                fast_atan2(hero.body_moby->position.x - moby_array_003A1B30[pvars->unk_120].position.x,
                              hero.body_moby->position.y - moby_array_003A1B30[pvars->unk_120].position.y), &a, 0);
        }
    }
    ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_E8].pvar)->unk_0C = ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_120].pvar)->unk_00;
    ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_F4].pvar)->unk_0C = ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_124].pvar)->unk_00;
    ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_F8].pvar)->unk_0C = 1;
    ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_FC].pvar)->unk_0C = ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_128].pvar)->unk_00;

    if (pvars->unk_74 == 0) {
        if (pvars->unk_7C != -1 && moby_array_003A1B30[pvars->unk_7C].state != 0xFE &&
            moby_array_003A1B30[pvars->unk_7C].state != 0xFD && ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_7C].pvar)->unk_4A0 > 0) {
            rising_moby = &moby_array_003A1B30[pvars->unk_90];
            if (hero.state != 0x74 && hero.state != 0x58) {
                if (hero.body_moby->oclass == 0x1A4E) {
                    hero_change_state_aquatos_base(0x58, 0);
                } else {
                    hero_change_state_aquatos_base(0x74, 0);
                }
                enter_state_32_if_flagged(&moby_array_003A1B30[pvars->unk_7C]);
                camera_scripted_set(0, camera_transform_aquatos, camera_transform_aquatos + 0x10, 0, 0, 0);
                camera_scripted_set_position(0, &cuboid_table_003A1B30[pvars->unk_94].position);
                pvars->frames = 0;
                lead_moby = &moby_array_003A1B30[pvars->unk_00];
                partner_moby = &moby_array_003A1B30[pvars->unk_04];
                *(vu0_q *)&lead_moby->position = *(vu0_q *)&cuboid_table_003A1B30[pvars->unk_78].position;
                lead_moby->rotation = cuboid_table_003A1B30[pvars->unk_78].rotation;
                moby_anim_blend(lead_moby, 0x14, 0, 4);
                a.x = -fast_cos(lead_moby->rotation.z);
                a.y = -fast_sin(lead_moby->rotation.z);
                a.z = 0;
                a.w = 1.0f;
                vec_add_ab(&partner_moby->position, &lead_moby->position, &a);
                partner_moby->rotation = lead_moby->rotation;
            }
            if (moby_is_triggered(&moby_array_003A1B30[pvars->unk_7C]) != 0) {
                frames = pvars->frames + 1.0f;
                pvars->frames = frames;
                ratio = frames / 250.0f;
                progress = ratio > 1.0f ? 1.0f : ratio;
                a = pvars->unk_80;
                a.z = a.z + -15.0f;
                raised_position = pvars->unk_80;
                vec_sub_ba(&offset, &raised_position, &a);
                vec_scale(&offset, &offset, progress);
                vec_add_ab(&rising_moby->position, &offset, &a);
                refresh_moby_spatial_bounds_from_basis(rising_moby);
                {
                s32 i = pvars->sound;
                if (i == -1 || ((struct SoundSlot *)(sound_slots_base + (i << 7)))->owner != rising_moby ||
                    ((struct SoundSlot *)(sound_slots_base + (i << 7)))->state == 0) {
                    pvars->sound = moby_play_sound(0, 4, rising_moby);
                }
                }
                if (progress >= 1.0f) {
                    s32 i;
                    pvars->unk_74 = 1;
                    i = pvars->sound;
                    if (i != -1) {
                        sound = (struct SoundSlot *)(sound_slots_base + (i << 7));
                        if (sound->owner == rising_moby && sound->state != 0) sound_stop(i);
                    }
                    pvars->sound = -1;
                }
            }
            a.x = 0;
            a.y = -fast_atan2(vec_distance_xy(&cuboid_table_003A1B30[pvars->unk_94].position, &rising_moby->position),
                                 rising_moby->position.z - cuboid_table_003A1B30[pvars->unk_94].position.z);
            a.z = fast_atan2(rising_moby->position.x - cuboid_table_003A1B30[pvars->unk_94].position.x,
                                rising_moby->position.y - cuboid_table_003A1B30[pvars->unk_94].position.y);
            camera_scripted_set_angles(0, &a);
        }
    }
    if (((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_A0].pvar)->unk_00 == 0) {
        if (pvars->unk_98 != -1 && moby_array_003A1B30[pvars->unk_98].state != 0xFE &&
            moby_array_003A1B30[pvars->unk_98].state != 0xFD && ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_98].pvar)->unk_4A0 > 0) {
            if (moby_is_triggered(&moby_array_003A1B30[pvars->unk_98]) == 0) {
                enter_state_32_if_flagged(&moby_array_003A1B30[pvars->unk_98]);
            } else {
                ((AquatosLinkedVars *)moby_array_003A1B30[pvars->unk_A0].pvar)->unk_00 = 1;
            }
        }
    }
    if (pvars->unk_74 != 0) {
        if (self->state == 5) {
            progress_flag_set(pvars->flag);
            moby_array_003A1B30[pvars->unk_90].position = pvars->unk_80;
            moby_set_state(self, 6, 2);
        }
    }
    if (point_in_cuboid(&hero.pos, pvars->cuboid_index, 0) != 0) {
        progress_flag_set(pvars->flag2);
        moby_set_state(self, 3, 0);
    }
}
/* localdecomp:end func_L27_003A1B30 */

/* localdecomp:start func_L27_003A2548 */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 pad21[3];
    /* 0x24 */ AquatosControllerInitView *unk_24;
    /* 0x28 */ u8 pad28[0xC];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 pad36[0x32];
    /* 0x68 */ AquatosControllerPart2UpdateView *unk_68;
    /* 0x6C */ u8 pad6C[0x2C];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad9C[0x54];
    /* 0xF0 */ vu0_v4 unk_F0;
} S_2548_E;
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
} S_2548_F;
typedef struct {
    /* 0x000 */ u8 unk_00[0x29C];
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ u8 unk_2A0[0xA4];
    /* 0x344 */ s32 unk_344;
    /* 0x348 */ u8 unk_348[8];
    /* 0x350 */ u32 unk_350;
    /* 0x354 */ u8 unk_354[8];
    /* 0x35C */ s32 unk_35C;
    /* 0x360 */ u8 unk_360[0x944];
    /* 0xCA4 */ s32 unk_CA4;
} S_2548_G;
extern S_2548_G help_slots;
extern s32 D_001A663C[];
extern f32 D_L27_001DE6D0;
extern S_2548_F *camera_volume_add(s32, s32);
extern void camera_volume_remove(s32, void *);
extern void camera_timed_blend_start(s32, s32, f32);
extern void screen_fade_in_start(s32, f32);
extern void aquatos_controller_part2_enter();

/* Second part of the controller's work (sub-state 2): links switches to what they operate, shows
   timed help messages and cutscenes while the hero stands in particular cuboids, keeps a camera
   volume while he is in one, and moves to states 5 and 7 as he reaches the later areas. */
void aquatos_controller_part2_update(struct Moby *self) {
    struct AquatosControllerVars *pvars = self->pvar;
    S_2548_F *volume;
    if (moby_substate_entered(self) != 0) {
        aquatos_controller_part2_enter(self);
        pvars->counter = 0;
    }
    ((S_2548_E *)((pvars->unk_EC << 8) + (s32)moby_array))->unk_68->unk_0C = ((S_2548_E *)((pvars->unk_104 << 8) + (s32)moby_array))->unk_68->unk_00 != 0 || ((S_2548_E *)((pvars->unk_108 << 8) + (s32)moby_array))->unk_68->unk_00 != 0;
    ((S_2548_E *)((pvars->unk_F0 << 8) + (s32)moby_array))->unk_68->unk_0C = ((S_2548_E *)((pvars->unk_110 << 8) + (s32)moby_array))->unk_68->unk_00 != 0 || ((S_2548_E *)((pvars->unk_114 << 8) + (s32)moby_array))->unk_68->unk_00 != 0;
    ((S_2548_E *)((pvars->unk_A8 << 8) + (s32)moby_array))->unk_68->unk_98 = ((S_2548_E *)((pvars->unk_12C << 8) + (s32)moby_array))->unk_68->unk_00;
    if (pvars->unk_54 >= 0 && point_in_cuboid(&hero_position, pvars->unk_54, 0) != 0) {
        if (help_slots.unk_CA4 >= 0) help_show(0x140B, 0x10D);
        pvars->unk_54 = -1;
    }
    if ((S_2548_F *)(void *)pvars->volume == 0 && point_in_cuboid(&hero_position, pvars->unk_BC, 0) != 0) {
        volume = camera_volume_add(0, 5);
        pvars->volume = volume;
        if (volume != 0) volume->unk_04 = 3.0f;
    } else if ((S_2548_F *)(void *)pvars->volume != 0 && point_in_cuboid(&hero_position, pvars->unk_BC, 0) == 0) {
        camera_volume_remove(0, pvars->volume);
        pvars->volume = 0;
    }
    if (((S_2548_E *)((pvars->unk_A4 << 8) + (s32)moby_array))->unk_68->unk_00 == 0) {
        if (point_in_cuboid(&hero_position, pvars->unk_AC, 0) != 0) {
            *(f32 *)&(&hero_position)->unk_129C[1856] = 0.43633232f;
            if (pvars->unk_51 == 0 && popup_queue_push(popup_queue, 0xC7) != 0) {
                popup_queue_show_next(popup_queue);
                pvars->unk_51 = 1;
            } else if (pvars->unk_51 != 0) {
                if (pvars->unk_60 >= 0) {
                    *(vu0_q *)&((S_2548_E *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_10 = *(vu0_q *)&((Cuboid *)cuboid_table)[pvars->unk_60].position;
                    *(vu0_q *)&((S_2548_E *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_F0 = *(vu0_q *)&((Cuboid *)cuboid_table)[pvars->unk_60].angles;
                    ((S_2548_E *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_34 &= 0xFFBE;
                    ((S_2548_E *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_34 |= ((S_2548_E *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_24->unk_44 & 0x1000;
                    ((S_2548_E *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_98 = ((S_2548_E *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_24->unk_10;
                    ((S_2548_E *)((pvars->unk_04 << 8) + (s32)moby_array))->unk_34 &= 0xFFFD;
                    ((S_2548_E *)((pvars->unk_58 << 8) + (s32)moby_array))->unk_34 |= 0x41;
                    ((S_2548_E *)((pvars->unk_58 << 8) + (s32)moby_array))->unk_34 &= 0xEFFF;
                    ((S_2548_E *)((pvars->unk_58 << 8) + (s32)moby_array))->unk_98 = 0;
                    moby_sounds_stop(moby_array + (pvars->unk_58 << 8), 1);
                    pvars->unk_60 = -1;
                }
                if ((help_slots.unk_344 & 0x80000000) == 0) help_show(0xBA2, 0x45);
                if (++pvars->counter >= 0x5DD && (help_slots.unk_350 & 0x80000000) == 0) help_show(0xBA3, 0x46);
            }
        }
        if (((S_2548_E *)((pvars->unk_10C << 8) + (s32)moby_array))->unk_68->unk_00 != 0) {
            ((S_2548_E *)((pvars->unk_A4 << 8) + (s32)moby_array))->unk_68->unk_00 = 1;
            D_001A663C[0] = 0;
            pvars->counter = 0;
        }
    }
    if (pvars->unk_B0 >= 0 && point_in_cuboid(&hero_position, pvars->unk_B0, 0) != 0) {
        if (++pvars->counter >= 0xFB) {
            if (help_slots.unk_35C >= 0) help_show(0xBA4, 0x47);
            pvars->counter = 0;
            pvars->unk_B0 = -1;
        }
    }
    if (pvars->unk_B4 >= 0 && point_in_cuboid(&hero_position, pvars->unk_B4, 0) != 0 && pvars->unk_C0 != -1
        && ((S_2548_E *)((pvars->unk_C0 << 8) + (s32)moby_array))->unk_20 != 0xFE && ((S_2548_E *)((pvars->unk_C0 << 8) + (s32)moby_array))->unk_20 != 0xFD) {
        if (++pvars->counter >= 0x1F5) {
            if (help_slots.unk_29C >= 0) help_show(0xB94, 0x37);
            pvars->unk_B4 = -1;
            pvars->counter = 0;
        }
    }
    ((S_2548_E *)((pvars->unk_100 << 8) + (s32)moby_array))->unk_68->unk_0C = moby_is_triggered(moby_array + (pvars->unk_D8 << 8));
    if (pvars->unk_74 == 0 && point_in_cuboid(&hero_position, pvars->unk_78, 0) != 0) {
        if (pvars->unk_52 == 0 && popup_queue_push(popup_queue, 0xC8) != 0) {
            popup_queue_show_next(popup_queue);
            pvars->unk_52 = 1;
        } else if (pvars->unk_52 != 0) {
            progress_flag_set(pvars->flag);
            moby_set_state(self, 5, 1);
        }
    }
    if (point_in_cuboid(&hero_position, pvars->unk_64, 0) != 0) {
        camera_timed_blend_start(0, 1, 25.0f);
        if (1.0f <= D_L27_001DE6D0) {
            screen_fade_in_start(0, 25.0f);
            progress_flag_set(pvars->flag2);
            moby_set_state(self, 7, 1);
        }
    }
}
/* localdecomp:end func_L27_003A2548 */

/* localdecomp:start func_L27_003A2B98 */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ AquatosControllerInitView *unk_24;
    /* 0x28 */ u8 pad28[0xC];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 pad36[0x62];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad9C[0x54];
    /* 0xF0 */ vu0_v4 unk_F0;
} S_2B98_E1;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[0x38];
    /* 0x40 */ s32 cuboid_index;
    /* 0x44 */ u8 pad44[4];
    /* 0x48 */ s32 cuboid_index2;
    /* 0x4C */ s32 unk_4C;
} S_2B98_D;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ S_2B98_D *pvars;
} S_2B98_O;
typedef struct AquatosCuboid {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ vu0_v4 position;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ f32 angles_x;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 angle;
    /* 0x7C */ u8 unk_7C[4];
} S_2B98_E;
extern void camera_end_current(s32, s32);
extern void hero_set_character(s32, s32, void *);
extern void hero_move_to(void *, s32, f32);
extern S_2B98_E *cuboid_table;

/* Entry into a new sub-state during the second part: ends the current camera and turns the hero
   into Clank at moby f0, then for state 4 or 6 teleports him to a cuboid and walks him forward.
   State 6 also places and shows moby f4 just behind f0. */
void aquatos_controller_part2_enter(S_2B98_O *self) {
    S_2B98_D *pvars = self->pvars;
    vu0_v4 goal;
    camera_end_current(0, 2);
    hero_set_character(1, 0x3F, moby_array + (pvars->unk_00 << 8));
    if (self->unk_20 == 4) {
        hero_teleport(&cuboid_table[pvars->cuboid_index].position, &cuboid_table[pvars->cuboid_index].angles_x, -1, 1);
        goal.x = fast_cos(cuboid_table[pvars->cuboid_index].angle);
        goal.y = fast_sin(cuboid_table[pvars->cuboid_index].angle);
        goal.z = 0;
        vec_add_ab(&goal, &goal, &cuboid_table[pvars->cuboid_index].position);
        hero_move_to(&goal, 1, cuboid_table[pvars->cuboid_index].angle);
    } else if (self->unk_20 == 6) {
        S_2B98_E1 *lead_moby;
        S_2B98_E1 *partner_moby;
        hero_teleport(&cuboid_table[pvars->cuboid_index2].position, &cuboid_table[pvars->cuboid_index2].angles_x, -1, 0);
        lead_moby = (S_2B98_E1 *)(moby_array + (pvars->unk_00 << 8));
        partner_moby = (S_2B98_E1 *)(moby_array + (pvars->unk_04 << 8));
        goal.x = -fast_cos(lead_moby->unk_F0.z);
        goal.y = -fast_sin(lead_moby->unk_F0.z);
        goal.z = 0;
        goal.w = 1.0f;
        vec_add_ba(&partner_moby->unk_10, &lead_moby->unk_10, &goal);
        *(vu0_q *)&partner_moby->unk_F0 = *(vu0_q *)&lead_moby->unk_F0;
        partner_moby->unk_34 &= 0xFFBE;
        partner_moby->unk_34 |= partner_moby->unk_24->unk_44 & 0x1000;
        partner_moby->unk_98 = partner_moby->unk_24->unk_10;
        partner_moby->unk_34 &= 0xFFFD;
        goal.x = fast_cos(cuboid_table[pvars->cuboid_index2].angle);
        goal.y = fast_sin(cuboid_table[pvars->cuboid_index2].angle);
        goal.z = 0;
        vec_add_ab(&goal, &goal, &cuboid_table[pvars->cuboid_index2].position);
        hero_move_to(&goal, 1, cuboid_table[pvars->cuboid_index2].angle);
    }
}
/* localdecomp:end func_L27_003A2B98 */

/* localdecomp:start func_L27_003A2E08 */
typedef struct {
    /* 0x00 */ u8 pad[0x44];
    /* 0x44 */ s32 cuboid_index;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 cuboid_index2;
} S_2E08_D;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ S_2E08_D *pvars;
} S_2E08_O;
typedef struct AquatosCuboid S_2E08_E;
extern void hero_restore_character(s32);
extern void hero_guise_spawn(void);
extern void hero_change_to_idle(s32);
extern S_2E08_E *cuboid_table;

/* Entry into a new sub-state during the first part: ends the current camera, restores Ratchet
   and spawns his disguise, then for state 5 teleports him to a cuboid and sets him idle, or for
   state 7 teleports him and walks him one unit forward. */
void aquatos_controller_part1_enter(S_2E08_O *self) {
    S_2E08_D *pvars = self->pvars;
    vu0_v4 goal;
    camera_end_current(0, 2);
    D_001A7464[0] = 1;
    hero_restore_character(0);
    hero_guise_spawn();
    if (self->unk_20 == 5) {
        hero_teleport(&cuboid_table[pvars->cuboid_index].position, &cuboid_table[pvars->cuboid_index].angles_x, -1, 1);
        hero_change_to_idle(0);
    } else if (self->unk_20 == 7) {
        hero_teleport(&cuboid_table[pvars->cuboid_index2].position, &cuboid_table[pvars->cuboid_index2].angles_x, -1, 1);
        goal.x = fast_cos(cuboid_table[pvars->cuboid_index2].angle);
        goal.y = fast_sin(cuboid_table[pvars->cuboid_index2].angle);
        goal.z = 0;
        vec_add_ab(&goal, &goal, &cuboid_table[pvars->cuboid_index2].position);
        hero_move_to(&goal, 1, cuboid_table[pvars->cuboid_index2].angle);
    }
}
/* localdecomp:end func_L27_003A2E08 */

/* localdecomp:start func_L27_003A2F58 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x4A0];
    /* 0x4A0 */ s32 unk_4A0;
} S_2F58_D;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ S_2F58_D *unk_68;
} S_2F58_E;
typedef struct {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 unk_A0[0x24];
    /* 0xC4 */ s32 unk_C4;
    /* 0xC8 */ s32 unk_C8;
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ s32 unk_D0;
} S_2F58_P;
typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ S_2F58_P *pvars;
    /* 0x6C */ u8 unk_6C[0x29];
    /* 0x95 */ u8 unk_95;
} S_2F58_O;
__asm__(".extern D_001DED1C_sda, 4");
extern u8 *moby_array_003A2F58;
__asm__(".extern D_L27_001DED1C_003A2F58, 16");
extern void start_bump_reaction(void *, void *);

/* While the sub-state is not 0, checks three watched mobys and, for each one that is missing,
   destroyed or out of health, calls `start_bump_reaction` with it and its partner moby. */
void aquatos_controller_start_reactions(S_2F58_O *self) {
    S_2F58_P *pvars;
    s32 i;
    s32 j;
    pvars = self->pvars;
    if (self->unk_95 == 0) return;
    i = pvars->unk_C4;
    if (i == -1 || ((S_2F58_E *)((i << 8) + (s32)moby_array_sda))->unk_20 == 0xFE || ((S_2F58_E *)((i << 8) + (s32)moby_array_sda))->unk_20 == 0xFD || ((S_2F58_E *)((i << 8) + (s32)moby_array_sda))->unk_68->unk_4A0 <= 0) {
        start_bump_reaction(moby_array_003A2F58 + (i << 8), moby_array_003A2F58 + (pvars->unk_C8 << 8));
    }
    i = pvars->unk_CC;
    if (i == -1 || ((S_2F58_E *)((i << 8) + (s32)moby_array_sda))->unk_20 == 0xFE || ((S_2F58_E *)((i << 8) + (s32)moby_array_sda))->unk_20 == 0xFD || ((S_2F58_E *)((i << 8) + (s32)moby_array_sda))->unk_68->unk_4A0 <= 0) {
        start_bump_reaction(moby_array_003A2F58 + (i << 8), moby_array_003A2F58 + (pvars->unk_D0 << 8));
    }
    j = pvars->unk_98;
    if (j == -1 || ((S_2F58_E *)((j << 8) + (s32)moby_array_sda))->unk_20 == 0xFE || ((S_2F58_E *)((j << 8) + (s32)moby_array_sda))->unk_20 == 0xFD || ((S_2F58_E *)((j << 8) + (s32)moby_array_sda))->unk_68->unk_4A0 <= 0) {
        start_bump_reaction(moby_array_sda + (j << 8), moby_array_sda + (pvars->unk_9C << 8));
    }
}
/* localdecomp:end func_L27_003A2F58 */

/* localdecomp:start func_L27_003A3098 */
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 safe_zone;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 group;
    /* 0x14 */ s32 alert_timer;
    /* 0x18 */ s32 armed;
    /* 0x1C */ s32 was_armed;
    /* 0x20 */ s32 alarm_slot;
    /* 0x24 */ u8 unk_24[0x48];
    /* 0x6C */ s32 alert_state;
} S_3098_D;
typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ S_3098_D *pvars;
    /* 0x6C */ u8 unk_6C[0x29];
    /* 0x95 */ u8 unk_95;
} S_3098_O;
typedef struct {
    /* 0x00 */ u8 pad[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 pad36[0x42];
    /* 0x78 */ u32 color;
} S_3098_T;
__asm__(".extern D_L27_001DED1C, 16");
__asm__(".extern D_001DED58_sda, 4");
extern void timer_tick(void *);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern void aquatos_security_markers_draw(u8 *);

/* Updates the security alarm: it is armed while the hero is outside the safe zone and not
   disguised, counts down before raising the alert, plays the alarm sound while armed, and tints
   and flags every member of the moby group. */
void aquatos_security_update(S_3098_O *self) {
    S_3098_D *pvars = self->pvars;
    s16 *group_entry;
    u32 color;
    s32 changed;
    if (pvars->alert_state != 0) {
        pvars->armed = 1;
    } else if (self->unk_95 == 2) {
        pvars->armed = 0;
    } else {
        s32 armed = 0;
        if (point_in_shape_group(&hero_position, pvars->safe_zone) == 0) {
            armed = ((AquatosSecurityUpdateView *)hero_position.moby)->unk_AA != 0x1A4E;
        }
        pvars->armed = armed;
    }
    if (pvars->armed != 0 && pvars->alert_state == 0) {
        timer_tick(&pvars->alert_timer);
        if (pvars->alert_timer <= 0) {
            pvars->alert_state = 1;
        } else if (pvars->alert_timer >= 0xE2) {
            return;
        }
    } else {
        pvars->alert_timer = 0xFA;
    }
    if (pvars->armed != 0) {
        changed = pvars->was_armed == 0;
        color = 0x7F2020FF;
        draw_callback2_add(aquatos_security_markers_draw, self);
    } else {
        changed = pvars->was_armed;
        color = 0x7F000040;
    }
    if (changed == 0) return;
    pvars->was_armed = pvars->armed;
    if (pvars->armed != 0) {
        if (pvars->alarm_slot != -1) {
            struct SoundSlot *sound = (struct SoundSlot *)(sound_slots_base + (pvars->alarm_slot << 7));
            if (sound->owner == (void *)self && sound->state != 0) sound_stop(pvars->alarm_slot);
        }
        pvars->alarm_slot = -1;
        pvars->alarm_slot = level_l01_sound_play(0x10, 4, self, 0);
    } else {
        if (pvars->alarm_slot != -1) {
            struct SoundSlot *sound = (struct SoundSlot *)(sound_slots_base + (pvars->alarm_slot << 7));
            if (sound->owner == (void *)self && sound->state != 0) sound_stop(pvars->alarm_slot);
        }
        pvars->alarm_slot = -1;
    }
    group_entry = moby_groups[pvars->group];
    while ((pvars->group & 0xFF) != 0xFF && pvars->group <= moby_group_count_aquatos && group_entry != 0 && (group_entry[-1] >= 0 || group_entry == moby_groups[pvars->group])) {
        S_3098_T *t = (S_3098_T *)(moby_array + ((*(u16 *)group_entry & 0x7FFF) << 8));
        if (t == 0) break;
        t->unk_34 |= 0x10;
        t->color = color;
        group_entry++;
    }
}
/* localdecomp:end func_L27_003A3098 */

/* localdecomp:start func_L27_003A3310 */
extern void jagged_curve_draw(void *, void *);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
__asm__(".extern D_001DE060_sda, 4");
extern f32 D_001DE0B0_sda;
__asm__(".extern D_001DE0B0_sda, 4");
extern f32 D_001DE0B4_sda;
__asm__(".extern D_001DE0B4_sda, 4");

/*
 * Draw callback for the security beam: draws the jagged curve in the pvars and a flickering
 * billboard of random color blend, size and roll at each of its two ends.
 */
void aquatos_security_beam_draw(struct Moby *moby) {
    struct AquatosSecurityBeamVars *pvars;
    s32 start_color;
    s32 end_color;
    f32 start_size; f32 end_size;
    u8 *end;
    pvars = moby->pvar;
    jagged_curve_draw(pvars->unk_130, &D_001DE060_sda);
    start_color = colour_lerp(pvars->unk_150, pvars->unk_158, rand_range(0.0f, 1.0f)) | 0x60000000;
    start_size = D_001DE0B0_sda * rand_range(0.75f, 1.25f);
    fx_billboard(pvars->unk_130, 0x31, start_color, 1, start_size, D_001DE0B4_sda, rand_range(-3.1415927f, 3.1415927f));
    end = &pvars->unk_130[16];
    end_color = colour_lerp(pvars->unk_150, pvars->unk_158, rand_range(0.0f, 1.0f)) | 0x60000000;
    end_size = D_001DE0B0_sda * rand_range(0.75f, 1.25f);
    fx_billboard(end, 0x31, end_color, 1, end_size, D_001DE0B4_sda, rand_range(-3.1415927f, 3.1415927f));
}
/* localdecomp:end func_L27_003A3310 */

/* localdecomp:start func_L27_003A3498 */
typedef struct {
    /* 0x00 */ f32 v[16];
    /* 0x40 */ s32 c0;
    /* 0x44 */ s32 c1;
    /* 0x48 */ s32 c2;
    /* 0x4C */ s32 c3;
    /* 0x50 */ s32 z0;
    /* 0x54 */ s32 z1;
    /* 0x58 */ s32 z2;
    /* 0x5C */ f32 g0;
    /* 0x60 */ f32 g1;
    /* 0x64 */ s32 z3;
    /* 0x68 */ f32 g2;
    /* 0x6C */ f32 g3;
    /* 0x70 */ u8 unk_70[0x20];
} S_3498_S;
typedef struct {
    /* 0x00 */ vu0_v4 r[4];
} S_3498_M;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 moby_group_index;
} S_3498_D;
typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ S_3498_D *pvars;
} S_3498_O;
extern void fx_quad_setup(void *, s32, s32, long);
extern void mat4_from_mat3(void *, void *);
extern void matrix_from_angles(void *, void *);
extern void mat4_multiply(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);
extern s32 frame_counter;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} AquatosControllerUpdateData;


/* Draw callback for the armed alarm: on every member of the moby group it draws two mirrored
   quads that turn a full circle every 90 frames. */
void aquatos_security_markers_draw(u8 *self) {
    S_3498_D *pvars = ((S_3498_O *)self)->pvars;
    S_3498_S quad;
    S_3498_M matrix;
    vu0_v4 angles;
    S_3498_M spin;
    s16 *group_entry;
    fx_quad_setup(&quad, 0x16, 1, 0x80);
    quad.z0 = 0;
    quad.z1 = 0;
    quad.z2 = 0;
    quad.g0 = 1.0f;
    quad.g1 = 1.0f;
    quad.z3 = 0;
    quad.g2 = 1.0f;
    quad.c1 = 0x80;
    quad.g3 = 1.0f;
    quad.c3 = 0x60000080;
    quad.c0 = 0x80;
    quad.c2 = 0x60000080;
    group_entry = moby_groups[pvars->moby_group_index];
    while ((pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= moby_group_count_aquatos && group_entry != 0 && (group_entry[-1] >= 0 || group_entry == moby_groups[pvars->moby_group_index])) {
        u8 *e = moby_array + ((*(u16 *)group_entry & 0x7FFF) << 8);
        if (e == 0) break;
        mat4_from_mat3(&matrix, e + 0xC0);
        *(vu0_q *)&matrix.r[3] = ((AquatosControllerUpdateData *)e)->unk_10;
        matrix.r[3].w = 1.0f;
        qzero(&angles);
        angles.z = (f32)(frame_counter % 90) * 6.2831855f / 90.0f + -3.1415927f;
        matrix_from_angles(&spin, &angles);
        mat4_multiply(&matrix, &matrix, &spin);
        quad.v[0] = 0; quad.v[1] = 1.5f; quad.v[2] = 0.2f; quad.v[3] = 1.0f;
        quad.v[4] = 1.5f; quad.v[5] = 0; quad.v[6] = 0.2f; quad.v[7] = 1.0f;
        quad.v[8] = 0; quad.v[9] = 0.1f; quad.v[10] = 0.2f; quad.v[11] = 1.0f;
        quad.v[12] = 0.1f; quad.v[13] = 0; quad.v[14] = 0.2f; quad.v[15] = 1.0f;
        fx_quad_draw(&quad, &matrix, 1);
        quad.v[0] = 0; quad.v[1] = -1.5f; quad.v[2] = 0.2f; quad.v[3] = 1.0f;
        quad.v[4] = -1.5f; quad.v[5] = 0; quad.v[6] = 0.2f; quad.v[7] = 1.0f;
        quad.v[8] = 0; quad.v[9] = -0.1f; quad.v[10] = 0.2f; quad.v[11] = 1.0f;
        quad.v[12] = -0.1f; quad.v[13] = 0; quad.v[14] = 0.2f; quad.v[15] = 1.0f;
        fx_quad_draw(&quad, &matrix, 1);
        group_entry++;
    }
}
/* localdecomp:end func_L27_003A3498 */
