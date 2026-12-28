#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/variants/levels/shared/weapons/small_missile_draw.h"
#include "pvars/shared_effects.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/effects_types.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"

extern void moby_remove(RibbonGlowDrawView *);
typedef struct {
    /* 0x00 */ u8 pad[0x1A];
    /* 0x1A */ s16 slot;
} V_347888;


LINKER_REMNANT("asm/levels", func_L01_00344C70);

/* localdecomp:start func_L01_00344C78 */
extern void small_missile_glow_draw(struct Moby *);

/* from rac2-decomp's func_L00_003CA650, renamed */
void small_missile_draw_callback(struct Moby *moby)
{
    /* Draw the glow only while the missile is flying (state 1). */
    if (moby->state == 1)
        small_missile_glow_draw(moby);
}
/* localdecomp:end func_L01_00344C78 */

/* localdecomp:start func_L01_00344CA8 */
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fx_glow_random_roll(u8 *a0, s32 a1, s32 a2);
extern void fx_arc_glow(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);

/* Draws a small missile's glow at a point 0.3 units behind it and an arc glow along its position
   history, in one of two colors picked by pvars+0x81. */
void small_missile_glow_draw(struct Moby *moby) {
    vu0_v4 tail;
    struct SmallMissileGlowVars *pvars = moby->pvar;
    s32 color;

    *(vu0_q *)&tail = 0;
    tail.x = -0.3f;
    tail.w = 1.0f;
    vec_rotate_by_matrix(&tail, &tail, moby->matrix);
    vec_add_ba(&tail, &tail, &moby->position);
    color = pvars->unk_81 != 0 ? 0x803010 : 0x103080;
    fx_glow_random_roll((u8 *)&tail, color, 0);
    fx_arc_glow((u8 *)&tail, pvars->unk_10, color, 4, pvars->unk_64, 0.25f);
}
/* localdecomp:end func_L01_00344CA8 */

/* localdecomp:start func_L01_00344D68 */
extern u8 item_weapon_rows[];
extern u8 camera_setting[];
extern struct Hero hero_00344D68;
extern FluxScopeUpdateView help_slots;
extern struct Pad *hero_pad_l01;
extern u8 sound_slots_base[];
extern u8 light_slot_positions[];
extern u8 flux_shot_rumble_pattern[];
extern void flux_scope_draw_callback(s32);
__asm__(".extern D_L01_001DD2A8, 4");
__asm__(".extern D_L01_001DD2AC, 4");
__asm__(".extern D_L01_001DD2B0, 4");
__asm__(".extern D_L01_001DD2B4, 4");
__asm__(".extern D_L01_001DD2B8, 4");
__asm__(".extern D_L01_001DD2BC, 1");
extern s32 game_mode_current;
extern s32 D_L01_001D7B88;
extern f32 D_L01_001DD2A8;
extern f32 D_L01_001DD2AC;
extern f32 D_L01_001DD2B0;
extern f32 D_L01_001DD2B4;
extern f32 flux_scope_fov;
extern u8 flux_scope_help_held;
extern f32 D_L01_001DF6E0;
extern u8 D_L01_001DF6E8;
extern f32 D_L01_001DF6F0;
extern u8 D_L01_001DF6F8;
extern u8 frame_counter;
extern f32 flux_scope_min_fov;
extern f32 D_L01_001E19FC[2];
extern u8 camera_transform[];
extern u8 camera_half_fov_tangent[];
extern struct WeaponRow weapon_table_l01_00344D68[];
extern void *coll_hit_moby[];

extern struct DamageRecord *moby_damage_record(void *);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern s32 timer_tick(void *);
extern int timer_tick_short(char *);
extern s32 zero_qwords(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern void sound_stop(s32);
extern s32 moby_play_sound_00344D68(s32, s32, void *);
extern void moby_point_position(s32 a, s32 b, void *c);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_is_class_500_to_540(void *);
extern s32 coll_line(void *, void *, s32, s32, void *);
extern void flux_rifle_shot(void *);
extern void func_L01_00348160_00344D68(s32);
extern s32 rumble_start(void *, void *);
extern void rumble_stop(s32, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void frame_draw_callback_add(void (*)(s32), void *);
extern s32 timer_tick_seconds(void *);
extern s32 help_hold();
extern s32 help_release();
extern s32 help_queue_add(s32, s32);
extern s32 light_add(f32, f32, void *, s32);
extern s32 light_remove(s32);
extern s32 moby_anim_blend_flags(void *, s32, s32, s32, s32);
extern s32 AcquireEntitySlot(void *, s32, s32 *);
extern u8 *align_l01_up_16(void *);
extern char *entity_slot_data(s32, s32);
extern void *entity_slot_header(s16, s32);
extern s32 zoom_scaled_distances_set(s32);
extern s32 game_mode_in_cutscene();
extern void hero_fire_anim(s32 i);
extern s32 hero_change_state(s32, s32);
extern s32 ammo_use(s32, s32);
extern s32 ammo_get(s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x1F8];
    /* 0x1F8 */ s32 unk_1F8;
} SmallMissileDrawFrameCounter;

typedef struct {
    /* 0x00 */ f32 light_fade;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x10];
    /* 0x1C */ f32 unk_1C;
} SmallMissileDrawDataEntry;


/* Updates the held Flux Rifle: runs the scope (zooming with the stick, looking for a target
   under the crosshair and showing its overlay), fires a shot when the button is pressed, times
   the reload and drives the muzzle light. */
void flux_scope_update(struct Moby *moby) {
    s32 ix;
    u8 *pp;
    vu0_v4 position;
    vu0_v4 light_position;
    vu0_v4 light_offset;
    s32 slot_existed;
    u8 *slot_data;
    u8 *cursor;
    struct DamageRecord *target_health;
    f32 default_fov;
    f32 light_fade;
    f32 fov;
    f32 full_fov;
    f32 min_fov;
    f32 zoom_blend;
    f32 zoom_input_other;
    f32 zoom_input;
    s32 lock_frames;
    s16 target_class_id;
    s32 expired_light;
    s32 dropped_light;
    s32 fired_light;
    s32 slot_index;
    s32 zoom_in_sound_slot;
    s32 zoom_out_sound_slot;
    s32 rumble;
    s32 idle_sound_slot;
    s32 exit_sound_slot;
    s32 slot;
    s32 lockon_target;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 can_fire;
    s32 i;
    u8 level;
    u8 state;
    struct SoundSlot *zoom_in_sound;
    struct SoundSlot *zoom_out_sound;
    struct SoundSlot *idle_sound;
    struct SoundSlot *exit_sound;
    struct Moby *target;
    struct FluxScopeVars *pvars;
    struct FluxScopeSlotOffsets *slot_offsets;
    struct MobyClass *target_class;
    struct Pad *pad;

    pvars = (moby->pvar);
    if (weapon_table_l01_00344D68[item_weapon_rows[0x6F]].level >= 2U) {
        D_L01_001E19FC[1] = 0.17453292f;
    } else {
        D_L01_001E19FC[1] = 0.34906584f;
    }
    if (help_slots.unk_144 == 0) {
        if ((weapon_table_l01_00344D68[item_weapon_rows[0x6F]].level == 0) && (hero_00344D68.look_cam_mode == 0)) {
            help_queue_add(0xB78, 0x1B);
        }
    }
    if (help_slots.unk_1074 == 0) {
        if (weapon_table_l01_00344D68[item_weapon_rows[0x6F]].level == 0) {
            if (hero_00344D68.look_cam_mode > 0) {
                help_queue_add(0x186F, 0x15F);
            }
        }
    }
    level = weapon_table_l01_00344D68[item_weapon_rows[0x6F]].level;
    if (level == 1) {
        (moby->bangles) = level;
    } else if (level == 2) {
        (moby->bangles) = 3;
    } else if (level >= 3) {
        (moby->bangles) = 7;
    }
    if (((moby->prev_seq) == (moby->cur_seq)) && ((moby->anim_flags) & 2)) {
        moby_anim_blend_flags(moby, 1, 0, 2, 0);
    }
    if (hero_00344D68.item_slots[0].state == 3) {
        if ((moby->state) != 0) {
            ((SmallMissileDrawView *)&D_L01_001DF6E8)->unk_00 = (f32) (D_L01_001DD2A8);
            ((SmallMissileDrawView *)&D_L01_001DF6F0)->unk_00 = (f32) (D_L01_001DD2AC);
            ((SmallMissileDrawView *)&D_L01_001DF6F8)->unk_00 = (f32) (D_L01_001DD2B0);
            (((SmallMissileDrawView *)&D_L01_001DF6E0)->unk_00) = (f32) (D_L01_001DD2B4);
            camera_fov_set(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
            fired_light = (pvars->unk_10);
            if (fired_light >= 0) {
                light_remove(fired_light);
            }
            (pvars->unk_10) = -1;
            (D_L01_001D7B88) = 0xE0;
            zoom_scaled_distances_set(1);
        }
    } else if ((hero_00344D68.state == 0x74) || ((game_mode_current) != 0) || (game_mode_in_cutscene() != 0)) {
            if ((moby->state) != 4) {
                (moby->state) = 4U;
                dropped_light = (pvars->unk_10);
                if (dropped_light >= 0) {
                    light_remove(dropped_light);
                }
                pvars->unk_10 = -1;
                ((SmallMissileDrawView *)&D_L01_001DF6E8)->unk_00 = (D_L01_001DD2A8);
                ((SmallMissileDrawView *)&D_L01_001DF6F0)->unk_00 = (f32) (D_L01_001DD2AC);
                ((SmallMissileDrawView *)&D_L01_001DF6F8)->unk_00 = (f32) (D_L01_001DD2B0);
                (((SmallMissileDrawView *)&D_L01_001DF6E0)->unk_00) = (f32) (D_L01_001DD2B4);
                camera_fov_set(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
                zoom_scaled_distances_set(1);
            }
    } else {
                if ((moby->state) == 4) {
                    (moby->state) = 0U;
                }
                position = moby->position;
                temp_v1 = hero_00344D68.state;
                if (((temp_v1 == 1) || (temp_v1 == 0x1D)) && (hero_00344D68.look_cam_ready != 0)) {
                    help_hold();
                    (flux_scope_help_held) = 1U;
                } else if ((flux_scope_help_held) != 0) {
                    help_release();
                    (flux_scope_help_held) = 0U;
                }
                temp_v1_2 = hero_00344D68.state;
                if (((temp_v1_2 == 1) || (temp_v1_2 == 0x1D)) && (hero_00344D68.look_cam_ready != 0) && ((moby->state) != 0)) {
                    (moby->in_view) = 0;
                    (moby->mode_flags) = (u16) ((moby->mode_flags) | 1);
                    frame_draw_callback_add(flux_scope_draw_callback, moby);
                    ((SmallMissileDrawFrameCounter *)(&frame_counter))->unk_1F8 = 1;
                    if ((*(s32 *)&frame_counter & 4) && ((pvars->target) = 0, (pvars->unk_28) = 0, vec_set_length(&light_position, pp = (u8 *)camera_transform + 0x380, 128.0f), vec_add_ab(&light_position, &light_position, camera_transform), (coll_line(camera_transform, &light_position, 0x10, (s32)hero_00344D68.body_moby, 0) != 0))) {
                        target = coll_hit_moby[0];
                        if ((target != 0) && ((target->in_view) != 0)) {
                            target_health = moby_damage_record(target);
                            if (moby_is_class_500_to_540(target) == 0) {
                                if ((target_health != 0) && (target_health->health > 0.0f)) {
                                    target_class = (target->pclass);
                                    if (target_class != 0) {
                                        if ((target_class->kind) == 5) {
                                            target_class_id = (target->oclass);
                                            if (target_class_id != 0x19C0) {
                                                if (target_class_id != 0x1AE6) {
                                                    goto block_62;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
block_62:
                                (pvars->unk_28) = 1;
                                ((void *)(void *)pvars->target) = target;
                            }
                        }
                    }
                    if ((hero_00344D68.aim_fire_delay == 0) && ((pvars->unk_28) != 0)) {
                        lock_frames = (pvars->lock_frames) + 1;
                        (pvars->lock_frames) = (u16) lock_frames;
                        if ((s16) lock_frames >= 0x1A) {
                            (pvars->lock_frames) = 0U;
                        }
                        if (((pvars->timer_4) <= 0.0f) && (ammo_get(-1) != 0) && ((s16) (pvars->lock_frames) >= 0xD)) {
                            reticle_marker_add(0, moby, 0x200000FF, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                        }
                    }
                } else {
                    ((SmallMissileDrawFrameCounter *)(&frame_counter))->unk_1F8 = 0;
                }
                state = (moby->state);
                /* States: 0 set up, 1 ready (and scoped), 2 firing, 3 reloading; 4, set above,
                   means the rifle is put away for now. In pvars: +0x00 zoomed, +0x08 widest
                   field of view, +0x10 muzzle light, +0x14 its frames left, +0x18 data slot,
                   +0x1C rumble, +0x28/+0x2C target under the crosshair, +0x30 zoom sound. */
                switch (state) {                /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    (pvars->unk_00) = 0;
                    (pvars->timer_4) = 0.36666667f;
                    (moby->state) = 3U;
                    default_fov = 2.0f * fast_atan2(1.0f, *(f32 *)camera_half_fov_tangent);
                    pvars->unk_08 = default_fov;
                    (D_L01_001DD2A8) = (f32) ((SmallMissileDrawView *)&D_L01_001DF6E8)->unk_00;
                    (D_L01_001DD2AC) = (f32) ((SmallMissileDrawView *)&D_L01_001DF6F0)->unk_00;
                    (D_L01_001DD2B0) = (f32) ((SmallMissileDrawView *)&D_L01_001DF6F8)->unk_00;
                    (flux_scope_fov) = (f32) (default_fov + ((flux_scope_min_fov - default_fov) * 0.25f));
                    (D_L01_001DD2B4) = (f32) ((SmallMissileDrawView *)&D_L01_001DF6E0)->unk_00;
                    (pvars->timer_14) = 0;
                    (pvars->unk_28) = 0;
                    (pvars->lock_frames) = 0U;
                    ((void *)(void *)pvars->target) = 0;
                    (pvars->unk_10) = -1;
                    slot = AcquireEntitySlot(moby, 0, &slot_existed);
                    (pvars->slot) = slot;
                    if (slot_existed == 0) {
                        cursor = (u8 *)entity_slot_data((moby->oclass), slot);
                        ((u8 *)(void *)pvars->cursor) = cursor;
                        slot_data = cursor;
                        slot_offsets = entity_slot_header((moby->oclass), (pvars->slot));
                        cursor = align_l01_up_16(slot_data + 0xC);
                        for (i = 0; i < 3; i++) {
                            ((u8 **)slot_data)[i] = cursor;
                            cursor += 0xF00;
                        }
                        cursor = align_l01_up_16(cursor);
                        (slot_offsets->unk_00) = (s32) (cursor - slot_data);
                        zero_qwords(cursor, 0x120);
                        cursor = align_l01_up_16(cursor + 0x120);
                        (slot_offsets->unk_04) = (s32) (cursor - slot_data);
                        zero_qwords(cursor, 0x1E00);
                    }
                    slot_index = (pvars->slot);
                    if (slot_index >= 0) {
                        func_L01_00348160_00344D68(slot_index);
                    }
                    break;
                case 1:                             /* switch 2 */
                    if (hero_00344D68.state != 1) {
                        goto block_90;
                    }
                    hero_change_state(0x1D, 1);
                    if (hero_00344D68.state != 1) {
block_90:
                        if (hero_00344D68.state == 0x1D) {
                            goto block_92;
                        }
                    } else {
block_92:
                        if (hero_00344D68.look_cam_ready != 0) {
                            if ((pvars->unk_00) == 0) {
                                (D_L01_001D7B88) = 0;
                            }
                            (pvars->unk_00) = 1;
                        }
                    }
                    lockon_target = (s32)hero_00344D68.lockon_target;
                    if (lockon_target != 0) {
                        *(s32 *)&hero_00344D68.aimed_target = lockon_target;
                    }
                    temp_v1_5 = hero_00344D68.state;
                    if (((temp_v1_5 == 1) || (temp_v1_5 == 0x1D)) && (hero_00344D68.look_cam_ready != 0)) {
                        if (camera_setting[0] != 0) {
                            pad = (struct Pad *)hero_pad_l01;
                            zoom_input_other = (pad->analog[3]);
                            goto block_104;
                        }
                        pad = (struct Pad *)hero_pad_l01;
                        zoom_input = (pad->analog[13]);
                        zoom_input_other = (pad->analog[15]);
                        if (zoom_input < zoom_input_other) {
block_104:
                            zoom_input = -zoom_input_other;
                        }
                        if (zoom_input > 0.0f) {
                            if ((flux_scope_fov) > D_L01_001E19FC[1]) {
                                zoom_in_sound_slot = (pvars->unk_30);
                                if ((zoom_in_sound_slot == -1) || (zoom_in_sound = (struct SoundSlot *)((zoom_in_sound_slot << 7) + sound_slots_base), (zoom_in_sound->owner != moby)) || ((zoom_in_sound->state) == 0)) {
                                    (pvars->unk_30) = moby_play_sound_00344D68(2, 4, moby);
                                }
                                (flux_scope_fov) = (f32) ((flux_scope_fov) - 0.01f);
                            } else {
                                goto block_113;
                            }
                        } else {
block_113:
                            if ((zoom_input < 0.0f) && ((flux_scope_fov) < (pvars->unk_08))) {
                                zoom_out_sound_slot = (pvars->unk_30);
                                if ((zoom_out_sound_slot == -1) || (zoom_out_sound = (struct SoundSlot *)((zoom_out_sound_slot << 7) + sound_slots_base), (zoom_out_sound->owner != moby)) || ((zoom_out_sound->state) == 0)) {
                                    (pvars->unk_30) = moby_play_sound_00344D68(3, 4, moby);
                                }
                                (flux_scope_fov) = (f32) ((flux_scope_fov) + 0.01f);
                            } else {
                                idle_sound_slot = (pvars->unk_30);
                                if (idle_sound_slot != -1) {
                                    idle_sound = (struct SoundSlot *)((idle_sound_slot << 7) + sound_slots_base);
                                    if (((idle_sound->owner) == moby) && ((idle_sound->state) != 0)) {
                                        sound_stop(idle_sound_slot);
                                    }
                                }
                                (pvars->unk_30) = -1;
                            }
                        }
                        fov = (flux_scope_fov);
                        if ((pvars->unk_08) < fov) {
                            (flux_scope_fov) = (pvars->unk_08);
                        } else if (fov < D_L01_001E19FC[1]) {
                            (flux_scope_fov) = D_L01_001E19FC[1];
                        }
                        camera_fov_set(0, 0, 3, (flux_scope_fov), 0.02f, 0.2f, 0.0f);
                        zoom_scaled_distances_set(0);
                    } else {
                        if ((pvars->unk_00) != 0) {
                            full_fov = (pvars->unk_08);
                            (flux_scope_fov) = (f32) (full_fov + ((D_L01_001E19FC[1] - full_fov) * 0.25f));
                            camera_fov_set(0, 0, 3, full_fov, 0.005f, 0.2f, 0.0f);
                            (pvars->unk_00) = 0;
                            D_L01_001D7B88 = 0xE0;
                            zoom_scaled_distances_set(1);
                        }
                        exit_sound_slot = (pvars->unk_30);
                        if (exit_sound_slot != -1) {
                            exit_sound = (struct SoundSlot *)((exit_sound_slot << 7) + sound_slots_base);
                            if (((exit_sound->owner) == moby) && ((exit_sound->state) != 0)) {
                                sound_stop(exit_sound_slot);
                            }
                        }
                        (pvars->unk_30) = -1;
                    }
                    min_fov = D_L01_001E19FC[1];
                    can_fire = 1;
                    zoom_blend = ((*(f32 *)&flux_scope_fov) - min_fov) / ((pvars->unk_08) - min_fov);
                    temp_v1_6 = hero_00344D68.state;
                    ((SmallMissileDrawView *)&D_L01_001DF6E8)->unk_00 = (f32) ((((*(f32 *)&D_L01_001DD2A8) - 0.03f) * zoom_blend) + 0.03f);
                    (((SmallMissileDrawView *)&D_L01_001DF6F0)->unk_00) = (f32) ((((*(f32 *)&D_L01_001DD2AC) - 0.4f) * zoom_blend) + 0.4f);
                    ((SmallMissileDrawView *)&D_L01_001DF6E0)->unk_00 = (f32) ((((*(f32 *)&D_L01_001DD2B4) - 0.010471975f) * zoom_blend) + 0.010471975f);
                    if (((temp_v1_6 == 1) || (temp_v1_6 == 0x1D)) && (hero_00344D68.look_cam_ready != 0)) {
                        if (timer_tick(&hero_00344D68.aim_fire_delay) == 0) {
                            can_fire = 0;
                        }
                    } else {
                        hero_00344D68.aim_fire_delay = 0x21;
                    }
                    if ((hero_00344D68.no_firing == 0) && ((hero_pad_l01->pressed) & hero_00344D68.item_slots[0].fire_button) && (can_fire != 0)) {
                        if (ammo_use(-1, 1) != 0) {
                            hero_fire_anim(-1);
                            (pvars->rumble) = rumble_start(flux_shot_rumble_pattern, 0);
                            (pvars->timer_2) = 2;
                            (moby->state) = 2U;
                            moby_anim_blend(moby, 2, 0, 0);
                        } else {
                            moby_play_sound_00344D68(1, 0, moby);
                        }
                        if (!((hero_pad_l01->held) & hero_00344D68.item_slots[0].fire_button) || (ammo_get(-1) == 0) || (hero_00344D68.firing == 0)) {
                            rumble = (pvars->rumble);
                            if (rumble >= 0) {
                                rumble_stop(rumble, 0);
                                (pvars->rumble) = -1;
                            }
                        }
                    }
                    break;
                case 2:                             /* switch 2 */
                    temp_v0_9 = (s32)hero_00344D68.lockon_target;
                    if (temp_v0_9 != 0) {
                        *(s32 *)&hero_00344D68.aimed_target = temp_v0_9;
                    }
                    if ((timer_tick_short(&pvars->timer_2) != 0) || ((pvars->unk_00) != 0)) {
                        moby_play_sound_00344D68(0, 0, moby);
                        flux_rifle_shot(moby);
                        pvars->timer_4 = 1.0f / ((struct WeaponRow *)((u8 *)weapon_table_l01_00344D68 + item_weapon_rows[0x6F] * 0xF0))->shots_per_second;
                        (moby->state) = 3U;
                    }
                    break;
                case 3:                             /* switch 2 */
                    if (timer_tick_seconds(&pvars->timer_4) != 0) {
                        (moby->state) = 1U;
                    }
                    break;
                }
                if ((pvars->timer_14) != 0) {
                    if (timer_tick(&pvars->timer_14) != 0) {
                        expired_light = (pvars->unk_10);
                        if (expired_light >= 0) {
                            light_remove(expired_light);
                        }
                        (pvars->unk_10) = -1;
                    } else {
                        if ((pvars->unk_10) == -1) {
                            (pvars->unk_10) = light_add(10.0f, 0.0f, &moby->position, 0xFF0000FF);
                        }
                        if ((pvars->unk_10) >= 0) {
                            if (hero_00344D68.gun_points_up == 1) {
                                moby_point_position((s32)moby, 1, &light_position);
                                vec_set_length(&light_offset, &moby->matrix[1], -1.5f);
                            } else {
                                moby_point_position((s32)moby, 1, &light_position);
                                vec_set_length(&light_offset, &hero_00344D68.aim_matrix[3], 1.5f);
                            }
                            vec_add_ab(light_slot_positions + ((pvars->unk_10) << 5), &light_position, &light_offset);
                            {
                                u8 *eb = light_slot_positions - 0x10;
                                ((SmallMissileDrawDataEntry *)eb)[pvars->unk_10].unk_1C = 10.0f;
                                light_fade = (f32) (pvars->timer_14) / 25.0f;
                                ((SmallMissileDrawDataEntry *)eb)[pvars->unk_10].light_fade = light_fade;
                                ((SmallMissileDrawDataEntry *)eb)[pvars->unk_10].unk_04 = light_fade * 0.7f;
                                ix = (pvars->unk_10);
                                ((SmallMissileDrawDataEntry *)eb)[ix].unk_08 = 0;
                            }
                        }
                    }
                }
    }
}
/* localdecomp:end func_L01_00344D68 */

/* localdecomp:start func_L01_00345C08 */
extern struct Hero hero;
#define ROW_345C08 (*(struct WeaponRow *)((u8 *)D_L01_002C5600_00344D68 + D_001425C0[0x6F] * 0xF0))
extern u8 camera_matrix[];
extern u8 gun_target_now[];
extern u8 zero_vector[] __attribute__((section(".sdata")));

extern s32 carry_platform;


/* Fires one Flux Rifle shot from the muzzle: aims it (scoped, locked on or along the gun),
   spawns the light, the damage ball, the shot moby and the level's muzzle flash; from the scope
   it spawns the hitscan beam instead of the flash. */
void flux_rifle_shot(void *moby_ptr) {
    struct Moby *self = moby_ptr;
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    extern s32 light_add(f32, f32, void *, s32);
    extern void aim_bend_to_point(void *, void *, f32, f32, f32);
    extern void aim_at_target(u8 *, void *, void *, f32);
    extern void ball_damage_pushed(struct FluxOwner *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern struct Moby *flux_shot_spawn(u8 *, u8 *, s32, s32);
    extern void flux_scope_beam_spawn(struct FluxOwner *, void *, void *, void *, s32, s32, s32, f32);
    extern void rand_direction(void *, f32, f32);
    extern s32 rand_int(s32, s32);
    extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
    extern u8 *particle_spawn_sparkle(void *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);
    extern u8 *particle_spawn_burst(u8 *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
    SpawnExplosionEffectsView muzzle, shot_velocity, aim_point, to_target, scratch;
    struct FluxRifleShotVars *pvars = self->pvar;
    u8 *velocity_ptr;
    struct Moby *target; struct Moby *shot;
    f32 speed, along_distance;
    s32 mode, ratchet_state, level;
    s32 flash_color, flash_color_2;

    speed = ROW_345C08.shot_speed * 0.020000001415610313f;
    if (hero.gun_points_up == 1) {
        moby_point_position((s32)self, 1, &muzzle);
        vec_set_length(&shot_velocity, &self->matrix[1], -speed);
    } else if (hero.look_cam_mode != 0) {
        moby_point_position((s32)self, 1, &muzzle);
        vec_set_length(&shot_velocity, camera_matrix, speed);
    } else {
        moby_point_position((s32)self, 1, &muzzle);
        vec_set_length(&shot_velocity, &*(u8 *)&((struct Hero *)&hero)->aim_matrix[3].x, speed);
    }
    velocity_ptr = (u8 *)&shot_velocity;
    mode = 0;
    pvars->light = light_add(10.0f, 0.0f, &muzzle, 0xFF0000FF);
    pvars->unk_14 = 0x19;
    ratchet_state = hero.state;
    if (ratchet_state == 1 || ratchet_state == 0x1D) {
        if (hero.look_cam_ready != 0) {
            mode = 2;
            aim_bend_to_point(velocity_ptr, &muzzle, speed, 128.0f, 0.3490658402442932f);
            goto have_flag;
        }
    }
    if (hero.aimed_target != 0) aim_at_target((u8 *)hero.aimed_target, &muzzle, velocity_ptr, speed);
have_flag:
    if (carry_platform != 0) {
        target = pvars->target;
        if ((target != 0 && hero.look_cam_mode != 0) ||
            (hero.aimed_target != 0 && hero.look_cam_mode == 0)) {
            if (target != 0) aim_point = *(SpawnExplosionEffectsView *)&*(vu0_q *)&target->position;
            else aim_point = *(SpawnExplosionEffectsView *)gun_target_now;
            vec_sub_ab(&to_target, &aim_point, &muzzle);
            vec_set_length(&scratch, velocity_ptr, 1.0f);
            along_distance = vec3_dot(&scratch, &to_target);
            vec_scale(velocity_ptr, &scratch, along_distance + 3.0f);
            mode = 2;
        }
    }
    vec_scale(&aim_point, &self->matrix[1], -1.5f);
    vec_add_ab(&aim_point, &aim_point, &self->position);
    vec_scale(&to_target, &self->matrix[0], 0.2750000059604645f);
    vec_add_ab(&aim_point, &aim_point, &to_target);
    ball_damage_pushed(self, &muzzle, 0x10000, 0, 1, 0, 1.5f, ROW_345C08.damage, 1.0f);
    shot = flux_shot_spawn((u8 *)&muzzle, velocity_ptr, pvars->unk_18, mode);
    if (shot != 0) shot->parent = self;

    ratchet_state = hero.state;
    if ((ratchet_state != 1 && ratchet_state != 0x1D) || hero.look_cam_ready == 0) {
        flash_color = 0xBF204080;
        flash_color_2 = 0xBF2040A0;
        level = ROW_345C08.level;
        if (level == 0) {
            {
            s32 cnt;
            for (cnt = 0; cnt < 10; cnt++) {
                    rand_direction(&scratch, 0.10000000894069672f, 0.20000001788139343f);
                    particle_spawn_moving_ray(&muzzle, &scratch, (rand_int(10, 25) * 5 + 2) / 6, 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0x80408020, 0xFF00, 0, 0);
            }
            }
            flash_color = 0xBF408020;
            flash_color_2 = 0xBF406020;
        }
        if (ROW_345C08.level == 1) {
            {
            s32 cnt;
            for (cnt = 0; cnt < 10; cnt++) {
                    rand_direction(&scratch, 0.10000000894069672f, 0.20000001788139343f);
                    particle_spawn_moving_ray(&muzzle, &scratch, (rand_int(10, 25) * 5 + 2) / 6, 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0x80804020, 0xFF0000, 0, 0);
            }
            }
            flash_color = 0xBF804020;
            flash_color_2 = 0xBF604020;
        }
        if (ROW_345C08.level == 2) {
            flash_color = 0xBF804020;
            flash_color_2 = 0xBF204080;
            {
            s32 cnt;
            for (cnt = 0; cnt < 10; cnt++) {
                    rand_direction(&scratch, 0.10000000894069672f, 0.20000001788139343f);
                    particle_spawn_moving_ray(&muzzle, &scratch, (rand_int(10, 25) * 5 + 2) / 6, 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0xBF1432A0, 0xFF, 0, 0);
            }
            }
        }
        if (ROW_345C08.level == 3) {
            flash_color = 0xBF204080;
            flash_color_2 = 0xBF2040A0;
            {
            s32 cnt;
            for (cnt = 0; cnt < 12; cnt++) {
                    rand_direction(&scratch, 0.10000000894069672f, 0.20000001788139343f);
                    particle_spawn_moving_ray(&muzzle, &scratch, (rand_int(10, 25) * 5 + 2) / 6, 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0xBF1414A0, 0xFF, 0, 0);
            }
            }
        }
        if (ROW_345C08.level >= 4) {
            flash_color = 0xBF804020;
            flash_color_2 = 0xBF604020;
            {
            s32 cnt;
            for (cnt = 0; cnt < 14; cnt++) {
                    rand_direction(&scratch, 0.10000000894069672f, 0.20000001788139343f);
                    particle_spawn_moving_ray(&muzzle, &scratch, (rand_int(10, 25) * 5 + 2) / 6, 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0xBF1414A0, 0xFF, 0, 0);
            }
            }
        }
        particle_spawn_sparkle(&muzzle, 0xE, 5.25f, 0.10000000149011612f, flash_color, 2, 1, zero_vector, 0.0f, 1);
        particle_spawn_sparkle(&muzzle, 0xE, 3.75f, 0.10000000149011612f, flash_color_2, 2, -1, zero_vector, 0.0f, 1);
        particle_spawn_sparkle(&muzzle, 0xE, 2.625f, 0.10000000149011612f, 0xC0FFFFFF, 2, 1, zero_vector, 0.0f, 1);
        particle_spawn_sparkle(&muzzle, 0xE, 1.875f, 0.10000000149011612f, 0xB0FFFFFF, 2, -1, zero_vector, 0.0f, 1);
        particle_spawn_burst((u8 *)&muzzle, 0x11, 1.0800000429153442f, 0.8400000333786011f, 0x46787878, 2, 2, zero_vector, 0, 2, 6, 1);
        particle_spawn_burst((u8 *)&muzzle, 0x11, 2.0400002002716064f, 0.8400000333786011f, 0x46787878, 2, -1, zero_vector, 1, 2, 6, 1);
        particle_spawn_burst((u8 *)&muzzle, 0x11, 2.4000000953674316f, 1.8000000715255737f, 0x2D787878, 2, 1, zero_vector, 1, 2, 6, 1);
    } else {
            if (hero.look_cam_mode != 0 || ratchet_state == 0x1D) {
                struct WeaponRow *row = &ROW_345C08;
                flux_scope_beam_spawn(self, camera_transform, velocity_ptr, camera_transform + 0x380,
                                  (row->level >= 3) ? 0x110000 : 0x10000, 0, 1, row->damage);
            }
    }
}
/* localdecomp:end func_L01_00345C08 */

/* localdecomp:start func_L01_00346620 */
extern void flux_scope_draw(f32 *, f32, f32, f32, f32);

/* Draw callback for the Flux Rifle's scope: takes the position of the moby's joint 1 and draws
   the scope overlay. */
void flux_scope_draw_callback(s32 moby) {
    f32 position[4];
    ((void (*)(s32, s32, f32 *))moby_point_position)(moby, 1, position);
    flux_scope_draw(position, 1.0f, 0.0f, 0.0f, 0.9f);
}
/* localdecomp:end func_L01_00346620 */

/* localdecomp:start func_L01_00346668 */
__asm__(".extern D_L01_001DD2C0, 4");
__asm__(".extern D_L01_001DD2C4, 4");
__asm__(".extern D_L01_001DD2C8, 4");
__asm__(".extern D_L01_001DD2CC, 4");
__asm__(".extern D_L01_001DD2D0, 4");
__asm__(".extern D_L01_001DD2D4, 4");
__asm__(".extern D_L01_001DD2D8, 4");
__asm__(".extern D_L01_001DD2DC, 4");
__asm__(".extern D_L01_001DD2E0, 4");
__asm__(".extern D_L01_001DD2E4, 4");
__asm__(".extern D_L01_001DD2E8, 4");
__asm__(".extern D_L01_001DD2EC, 4");
__asm__(".extern D_L01_001DD2F0, 4");
__asm__(".extern D_L01_001DD2F4, 4");
__asm__(".extern D_L01_001DD2F8, 4");
__asm__(".extern D_L01_001DD2FC, 4");
__asm__(".extern D_L01_001DD300, 4");
__asm__(".extern D_L01_001DD304, 4");
extern s32 flux_scope_shade_texture;
extern s32 flux_scope_shade_color;
extern s32 flux_scope_lens_color;
extern s32 flux_scope_shade_blend_a;
extern s32 flux_scope_shade_blend_b;
extern s32 flux_scope_shade_blend_c;
extern s32 flux_scope_shade_blend_d;
extern s32 flux_scope_lens_blend_a;
extern s32 flux_scope_lens_blend_b;
extern s32 flux_scope_lens_blend_c;
extern s32 flux_scope_lens_blend_d;
extern s32 flux_scope_lens_u;
extern s32 flux_scope_lens_v;
extern s32 flux_scope_lens_uv_width;
extern s32 flux_scope_lens_uv_height;
extern s32 flux_scope_frame_width;
extern s32 flux_scope_frame_height;
extern s32 flux_scope_lens_texture;
extern s32 screen_width_l39;
extern s32 screen_height_l39;
extern s32 video_mode_flag_mp;
extern void gs_alpha_blend_state_add(void);
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, long c, long d);

/*
 * The Flux Rifle's scope over the screen: texture 0x46 as four mirrored quarter-screen quads into
 * the frame's alpha, the shading quarter in its texture, then the frame drawn over the whole
 * screen where that alpha allows (the lens).
 */
void flux_scope_draw(f32 *v, f32 x, f32 y, f32 z, f32 w)
{
    s32 width;
    s32 height;
    long tex;

    gs_alpha_blend_state_add();
    height = screen_height_l39;
    width = screen_width_l39;
    /* drawn into a frame of its own: its size */
    if (video_mode_flag_mp != 0) {
        flux_scope_lens_texture = -1;
        flux_scope_lens_uv_width = 0xEC;
        flux_scope_lens_uv_height = 0xF0;
        width = flux_scope_frame_width;
        height = flux_scope_frame_height;
    }
    packet_set_gs_register(0x47, 0x513F1);
    /* the scope's top-left quarter, mirrored into each quarter */
    fx_screen_rect_textured(0, 0, (s32)(width * 0.5f), (s32)(height * 0.5f), 0, 0, 0x7F, 0x7F, 0x50101010,
                  fx_tex0(0x46));
    fx_screen_rect_textured(width, 0, -(s32)(width * 0.5f), (s32)(height * 0.5f), 0, 0, 0x7F, 0x7F, 0x50101010,
                  fx_tex0(0x46));
    fx_screen_rect_textured(0, height, (s32)(width * 0.5f), -(s32)(height * 0.5f), 0, 0, 0x7F, 0x7F, 0x50101010,
                  fx_tex0(0x46));
    fx_screen_rect_textured(width, height, -(s32)(width * 0.5f), -(s32)(height * 0.5f), 0, 0, 0x7F, 0x7F,
                  0x50101010, fx_tex0(0x46));
    /* the shading quarter, the same way */
    packet_set_gs_register(0x42, (long)flux_scope_shade_blend_a | ((long)flux_scope_shade_blend_b << 2) | ((long)flux_scope_shade_blend_c << 4)
                  | ((long)flux_scope_shade_blend_d << 6) | (0x80L << 32));
    tex = fx_tex0(flux_scope_shade_texture);
    fx_screen_rect_textured(0, 0, (s32)(width * 0.5f), (s32)(height * 0.5f), 0, 0, 0xFF, 0xFF, flux_scope_shade_color,
                  tex);
    fx_screen_rect_textured(width, 0, -(s32)(width * 0.5f), (s32)(height * 0.5f), 0, 0, 0xFF, 0xFF,
                  flux_scope_shade_color, tex);
    fx_screen_rect_textured(0, height, (s32)(width * 0.5f), -(s32)(height * 0.5f), 0, 0, 0xFF, 0xFF,
                  flux_scope_shade_color, tex);
    fx_screen_rect_textured(width, height, -(s32)(width * 0.5f), -(s32)(height * 0.5f), 0, 0, 0xFF, 0xFF,
                  flux_scope_shade_color, tex);
    /* the frame over the whole screen where the alpha allows: the lens */
    packet_set_gs_register(0x42, (long)flux_scope_lens_blend_a | ((long)flux_scope_lens_blend_b << 2) | ((long)flux_scope_lens_blend_c << 4)
                  | ((long)flux_scope_lens_blend_d << 6) | (0x80L << 32));
    fx_screen_rect_textured(0, 0, width, height, flux_scope_lens_u, flux_scope_lens_v, flux_scope_lens_uv_width, flux_scope_lens_uv_height,
                  flux_scope_lens_color, fx_tex0(flux_scope_lens_texture));
}
/* localdecomp:end func_L01_00346668 */

/* localdecomp:start func_L01_00346998 */
extern s32 throw_landing_find(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern struct Pad *hero_pad;
extern void lob_velocity(void *a, void *b, s32 i, s32 j, f32 f0, f32 f1, f32 f2, f32 f3);
extern s32 timer_tick(void *p);
extern s32 ammo_use(s32 i, s32 n);
extern s32 ammo_get(s32 i);
extern void hero_fire_stop(void);
extern void moby_play_sound(s32, s32, void *);
extern u8 *miniturret_turret_spawn(void *a, void *b);
extern void miniturret_marker_draw(struct Moby *self);
extern void draw_callback_add_00346998(void *, struct Moby *);

/* Updates the Miniturret Glove: each step predicts the throw, throws a turret when fire is
   pressed (or plays the empty sound), and registers the landing marker's draw. */
void miniturret_update(struct Moby *self) {
    u8 origin[16];
    u8 velocity[16];
    struct Miniturret2Vars *pvars = self->pvar;
    s32 ready;
    struct Moby *turret;

    moby_point_position((s32)self, 0, origin);
    lob_velocity(velocity, origin, 0, 0, 1.5f, 11.0f, 0.3f, 0.0044f);
    pvars->unk_24 = throw_landing_find(0.0044f, origin, velocity, pvars, pvars->unk_10, self, 0, (s32)(pvars->unk_2C));
    ready = 1;
    if (hero.state == 29) {
        if (!timer_tick(&hero.aim_fire_delay)) ready = 0;
    } else {
        hero.aim_fire_delay = 33;
    }
    /* States: 0 set up, 1 waiting for fire, 2 throw animation, 3 short pause before the next
       throw. */
    switch (self->state) {
    case 0:
        self->state = 1;
        pvars->unk_28 = 1;
        pvars->unk_24 = 0;
    case 1:
        if ((hero_pad->pressed & hero.item_slots[0].fire_button) &&
            !hero.no_firing && ready && pvars->unk_28 != 0) {
            if (ammo_use(-1, 1)) {
                hero_fire_anim(-1);
                self->state = 2;
                pvars->timer = 17;
            } else {
                moby_play_sound(2, 0, self);
            }
        } else if (!ammo_get(-1) &&
                   (hero_pad->pressed & hero.item_slots[0].fire_button)) {
            moby_play_sound(2, 0, self);
        }
        break;
    case 2:
        if (timer_tick(&pvars->timer) || hero.speed_own_a > 0.0f) {
            moby_play_sound(0, 0, self);
            turret = miniturret_turret_spawn(origin, velocity);
            turret->parent = self;
            hero_fire_stop();
            self->state = 3;
            pvars->timer = 8;
        }
        break;
    case 3:
        if (timer_tick(&pvars->timer)) self->state = 1;
        break;
    }
    draw_callback_add_00346998(miniturret_marker_draw, self);
}
/* localdecomp:end func_L01_00346998 */

/* localdecomp:start func_L01_00346C18 */
extern void landing_marker_draw(u8 *, u8 *, s32, s32, float);

extern s32 material_class(s32);
extern s32 hero_ground_carry_check(void);
extern s32 miniturret_out_count[];

/* Draw callback for the Miniturret Glove: decides whether a turret can be placed at the
   predicted landing point (not on two of the surface materials, and not when too many are out)
   and draws the landing marker if so. */
void miniturret_marker_draw(struct Moby *moby) {
    struct MiniturretMarkerVars *pvars;

    RETURN_IF_REMOVED(moby);
    pvars = moby->pvar;

    if (pvars->surface != 0) {
        if ((u32)(material_class(pvars->surface) - 1) < 2) {
            pvars->can_place = 0;
        } else if (pvars->landing_found == 0 || (miniturret_out_count[0] >= 9 && hero_ground_carry_check() == 0)) {
            pvars->can_place = 0;
        } else {
            pvars->can_place = 1;
        }
    }
    if (pvars->landing_found != 0 && pvars->can_place != 0) {
        ((void (*)(void *, void *, s32, s32, f32))landing_marker_draw)(pvars, &pvars->unk_00[16], 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_00346C18 */

/* localdecomp:start func_L01_00346CC8 */
__asm__(".extern D_L01_001DD310, 4");
__asm__(".extern D_L01_001DD314, 4");
__asm__(".extern D_L01_001DD318, 4");
__asm__(".extern D_L01_001DD320, 4");
__asm__(".extern D_L01_001DD3A8, 4");
__asm__(".extern D_L01_001DD3AC, 4");
__asm__(".extern D_L01_001DD3B0, 4");
__asm__(".extern D_L01_001DD3B4, 4");
__asm__(".extern D_L01_001DD308, 4");
__asm__(".extern D_L01_001DD30C, 4");
__asm__(".extern D_L01_001DD32C, 4");
__asm__(".extern D_L01_001DD330, 4");
__asm__(".extern D_L01_001DD334, 4");
__asm__(".extern D_L01_001DD338, 4");
__asm__(".extern D_L01_001DD360, 4");
__asm__(".extern D_L01_001DD364, 4");
__asm__(".extern D_L01_001DD368, 4");
__asm__(".extern D_L01_001DD378, 4");
__asm__(".extern D_L01_001DD37C, 4");
__asm__(".extern D_L01_001DD388, 4");
__asm__(".extern D_L01_001DD38C, 4");
__asm__(".extern D_L01_001DD3BC, 4");
__asm__(".extern D_L01_001DD3C0, 4");
extern f32 D_L01_001DD310;
extern f32 flux_trail_spin_min;
extern f32 flux_trail_spin_max;
extern f32 flux_trail_width;
extern f32 flux_sprite_start_size_min;
extern f32 flux_sprite_start_size_max;
extern f32 flux_sprite_end_size_min;
extern f32 flux_sprite_end_size_max;
extern s32 flux_next_trail_slot;
extern s32 flux_trail_fade_frames;
extern s32 flux_ribbon_core_start_color;
extern s32 flux_ribbon_glow_start_color;
extern s32 flux_ribbon_core_end_color;
extern s32 flux_ribbon_glow_end_color;
extern s32 flux_tube_ring_rgb;
extern s32 flux_tube_ring_first_color;
extern s32 flux_tube_ring_alpha;
extern s32 flux_tube_ribbon_first_color;
extern s32 flux_tube_ribbon_rgb;
extern s32 flux_tube_outer_first_color;
extern s32 flux_tube_outer_rgb;
extern s32 flux_sprite_color_high;
extern s32 flux_sprite_color_low;
extern s32 flux_sprite_texture;
extern u8 camera_position[];

/* Spawns a shot of the current weapon level (tier tables set per level) at a0 heading a1. */
struct Moby *flux_shot_spawn(u8 *a0, u8 *a1, s32 a2, s32 a3) {
    extern s32 entity_slot_is_held(s32, s32);
    extern struct Moby *moby_spawn(s32, s32);
    extern void carry_position_by_delta(void *, void *, void *);
    extern void gravity_direction(void *, void *, s32);
    extern void vec_scale(void *, void *, f32);
    extern void flux_shot_orient(struct Moby *, void *);
    extern void flux_trail_tube_add(struct Moby *);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern s32 flux_shot_hit(struct Moby *, void *);
    SpawnExplosionEffectsView tmp, tmp2;
    SpawnExplosionEffectsView *pos;
    struct Moby *o;
    struct FluxShotVars *v;
    struct WeaponRow *row;
    s32 c, life, n;
    f32 f;

    if (a2 == -1) return 0;
    if (entity_slot_is_held(0xC04, a2) == 0) return 0;
    o = moby_spawn(0xCF7, 0x80);
    if (o != 0) {
        v = o->pvar;
        c = weapon_table_l01_00344D68[item_weapon_rows[0x6F]].level;
        if (c == 0) {
            D_L01_001DD310 = 0.10000000149011612f;
            flux_trail_spin_min = 1.0f;
            flux_trail_spin_max = 1.0f;
            flux_trail_width = 0.30000001192092896f;
            flux_ribbon_core_start_color = 0x408000;
            flux_ribbon_glow_start_color = 0x10FF10;
            flux_ribbon_core_end_color = 0xFF00FF00;
            flux_ribbon_glow_end_color = 0x80408000;
            flux_tube_ring_rgb = 0x404010;
            flux_tube_ring_first_color = 0x7FFF00;
            flux_tube_ring_alpha = 0x40;
            flux_tube_ribbon_first_color = 0x7FFF00;
            flux_tube_ribbon_rgb = 0xFF7F00;
            flux_tube_outer_first_color = 0x20FFFF;
            flux_tube_outer_rgb = 0xFF00;
        } else if (c == 1) {
            D_L01_001DD310 = 0.15000000596046448f;
            flux_trail_spin_min = 3.0f;
            flux_trail_spin_max = 3.0f;
            flux_trail_width = 0.44999998807907104f;
            flux_ribbon_core_start_color = 0x804000;
            flux_ribbon_glow_start_color = 0xFF1010;
            flux_ribbon_core_end_color = -0x100;
            flux_ribbon_glow_end_color = 0x80404000;
            flux_tube_ring_rgb = 0x804020;
            flux_tube_ring_first_color = 0x804020;
            flux_tube_ring_alpha = 0x40;
            flux_tube_ribbon_first_color = 0x804020;
            flux_tube_ribbon_rgb = 0x804020;
            flux_tube_outer_first_color = 0x7F7F7F;
            flux_tube_outer_rgb = 0x804020;
        } else if (c == 2) {
            D_L01_001DD310 = 0.20000000298023224f;
            flux_trail_spin_min = 4.0f;
            flux_trail_spin_max = 4.0f;
            flux_trail_width = 0.44999998807907104f;
            flux_ribbon_core_start_color = 0xFF8040;
            flux_ribbon_glow_start_color = 0xFF8040;
            flux_ribbon_core_end_color = -0x100;
            flux_ribbon_glow_end_color = 0x80404000;
            flux_tube_ring_rgb = 0xFF2080;
            flux_tube_ring_first_color = 0xFF2080;
            flux_tube_ring_alpha = 0x40;
            flux_tube_ribbon_first_color = 0xFF2040;
            flux_tube_ribbon_rgb = 0xFF2040;
            flux_tube_outer_first_color = 0xFF2040;
            flux_tube_outer_rgb = 0xFF7F00;
            flux_sprite_color_high = 0xFF8040;
            flux_sprite_color_low = 0xFF4020;
            flux_sprite_texture = 0x36;
            flux_sprite_start_size_min = 0.30000001192092896f;
            flux_sprite_start_size_max = 0.5f;
            flux_sprite_end_size_min = 0.75f;
            flux_sprite_end_size_max = 1.25f;
        } else if (c == 3) {
            D_L01_001DD310 = 0.20000000298023224f;
            flux_trail_spin_min = 5.0f;
            flux_trail_spin_max = 5.0f;
            flux_trail_width = 0.44999998807907104f;
            flux_ribbon_core_start_color = 0x4080;
            flux_ribbon_glow_start_color = 0x1010FF;
            flux_ribbon_core_end_color = 0xFF00FFFF;
            flux_ribbon_glow_end_color = 0x80004040;
            flux_tube_ring_rgb = 0x104040;
            flux_tube_ring_first_color = 0xFF;
            flux_tube_ring_alpha = 0x40;
            flux_tube_ribbon_first_color = 0x4040;
            flux_tube_ribbon_rgb = 0xFF;
            flux_tube_outer_first_color = 0xFFFF;
            flux_tube_outer_rgb = 0xFF;
            flux_sprite_color_high = 0x307F7F;
            flux_sprite_color_low = 0x30307F;
            flux_sprite_texture = 0x36;
            flux_sprite_start_size_min = 0.30000001192092896f;
            flux_sprite_start_size_max = 0.5f;
            flux_sprite_end_size_min = 0.75f;
            flux_sprite_end_size_max = 1.25f;
        } else if (c >= 4) {
            D_L01_001DD310 = 0.20000000298023224f;
            flux_trail_spin_min = 5.0f;
            flux_trail_spin_max = 5.0f;
            flux_trail_width = 0.44999998807907104f;
            flux_ribbon_core_start_color = 0x4080;
            flux_ribbon_glow_start_color = 0x1010FF;
            flux_ribbon_core_end_color = 0xFF00FFFF;
            flux_ribbon_glow_end_color = 0x80004040;
            flux_tube_ring_rgb = 0x104040;
            flux_tube_ring_first_color = 0xFF;
            flux_tube_ring_alpha = 0x40;
            flux_tube_ribbon_first_color = 0x4040;
            flux_tube_ribbon_rgb = 0xFF;
            flux_tube_outer_first_color = 0xFFFF;
            flux_tube_outer_rgb = 0xFF;
            flux_sprite_color_high = 0x307F7F;
            flux_sprite_color_low = 0x30307F;
            flux_sprite_texture = 9;
            flux_sprite_start_size_min = 0.30000001192092896f;
            flux_sprite_start_size_max = 0.5f;
            flux_sprite_end_size_min = 0.75f;
            flux_sprite_end_size_max = 1.25f;
        }
        o->draw_dist = o->update_dist = 0xFF;
        o->in_view = 1;
        pos = (SpawnExplosionEffectsView *)&o->position;
        *pos = *(SpawnExplosionEffectsView *)a0;
        o->state = 0;
        carry_position_by_delta(v, a1, a0);
        row = &weapon_table_l01_00344D68[item_weapon_rows[0x6F]];
        f = row->shot_speed * 0.020000001415610313f;
        v->slot = a2;
        n = (s32)(128.0f / f);
        life = (n * 5 + 2) / 6;
        v->life = life;
        v->unk_14 = 1.0f / (f32)life;
        {
            char *p = entity_slot_data(0xC04, a2);
            v->unk_22 = (flux_trail_fade_frames * 5 + 2) / 6;
            v->unk_1C = p;
        }
        v->unk_20 = 0;
        v->unk_28 = a3;
        v->unk_24 = 1.0f / (f32)v->unk_22;
        gravity_direction(pos, &tmp, 1);
        vec_scale(&tmp, &tmp, -1.0f);
        flux_shot_orient(o, &tmp);
        if ((u32)flux_next_trail_slot >= 4) flux_next_trail_slot = 0;
        {
            s32 next = (flux_next_trail_slot + 1) % 3;
            v->unk_18 = flux_next_trail_slot;
            flux_next_trail_slot = next;
        }
        flux_trail_tube_add(o);
        if (a3 == 1) {
            *(SpawnExplosionEffectsView *)&v->unk_40 = *(SpawnExplosionEffectsView *)camera_position;
            vec_set_length(&v->unk_30, camera_position + 0x20, vec_length(a1));
        }
        if (a3 == 2) {
            *(SpawnExplosionEffectsView *)&tmp2 = *(SpawnExplosionEffectsView *)a0;
            vec_add_ab(pos, a0, a1);
            if (flux_shot_hit(o, &tmp2)) o->state = a3;
        }
    }
    return o;
}
/* localdecomp:end func_L01_00346CC8 */

/* localdecomp:start func_L01_00347348 */
extern struct WeaponRow weapon_table_l01[];
#include "vu0.h"
extern u8 flux_rifle_weapon_row[];
/* Updates a Flux Rifle shot: moves it, lays its trail, and ends it when it hits something, its
   lifetime runs out or it leaves the map. A spent shot (state 2) stays until its trail has
   faded. */
void flux_shot_update(struct Moby *moby) {
    extern s32 entity_slot_is_held(s32, s32);
    extern void flux_shot_effects_update(RibbonGlowDrawView *obj);
    extern void flux_shot_trail(struct Moby *shot, vu0_q *pos);
    extern void flux_trail_sprite_add(struct Moby *, void *);
    extern s32 flux_shot_hit(struct Moby *, void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    vu0_v4 previous;
    vu0_v4 point;
    struct FluxShot2Vars *pvars = moby->pvar;
    s32 level = (flux_rifle_weapon_row[0] + weapon_table_l01)->level;
    s32 i;
    f32 map_limit;
    if (!entity_slot_is_held(0xC04, pvars->slot)) {
        moby_remove((RibbonGlowDrawView *)moby);
        return;
    }
    if (moby->state == 2) {
        vec_copy_unless_flag(&moby->position, &moby->position);
        flux_shot_effects_update((RibbonGlowDrawView *)moby);
        return;
    }
    if (pvars->unk_28 == 1) {
        *(vu0_q *)&previous = *(vu0_q *)&pvars->unk_40;
    } else {
        *(vu0_q *)&previous = *(vu0_q *)&moby->position;
    }
    vec_add_ab(&moby->position, &moby->position, pvars);
    if (pvars->unk_28 == 1) vec_add_ab(&pvars->unk_40, &pvars->unk_40, &pvars->unk_30);
    if (moby->state == 0) moby->state = 1;
    for (i = 0; i < 4; i++) {
        vec3_lerp(&point, &previous, &moby->position, i * 0.25f);
        flux_shot_trail(moby, (vu0_q *)&point);
    }
    if (level >= 2) {
        flux_trail_sprite_add(moby, &moby->position);
        vec3_lerp(&point, &previous, &moby->position, 0.5f);
        flux_trail_sprite_add(moby, &point);
    }
    if (moby->position.x < 2.0f || moby->position.x > 1021.0f ||
        moby->position.y < 2.0f || moby->position.y > 1021.0f ||
        moby->position.z < 2.0f || moby->position.z > 1021.0f) {
        if (moby->position.x < 5.0f) moby->position.x = 5.0f;
        if (moby->position.y < 5.0f) moby->position.y = 5.0f;
        if (moby->position.z < 5.0f) moby->position.z = 5.0f;
        map_limit = 1016.0f;
        if (map_limit < moby->position.x) moby->position.x = map_limit;
        if (map_limit < moby->position.y) moby->position.y = map_limit;
        if (map_limit < moby->position.z) moby->position.z = map_limit;
        moby->state = 2;
    } else if (flux_shot_hit(moby, &previous) || timer_tick(pvars->unk_10)) {
        moby->state = 2;
    } else {
        flux_shot_effects_update((RibbonGlowDrawView *)moby);
    }
}
/* localdecomp:end func_L01_00347348 */

/* localdecomp:start func_L01_00347640 */
extern void vec_set_length(void *out, void *in, f32 s);
extern void vec3_cross(void *dst, void *a, void *b);
/* Builds the moby's rotation rows from its velocity (the pvars' first vector) and an up vector:
   forward, side, then up again at right angles. */
void flux_shot_orient(struct Moby *moby, void *up) {
    f32 one = 1.0f;
    ((void (*)(f32 s, void *dst, void *src))vec_set_length)(one, moby->matrix, moby->pvar);
    vec3_cross(&moby->matrix[1], moby->matrix, up);
    ((void (*)(f32 s, void *dst, void *src))vec_set_length)(one, &moby->matrix[1], &moby->matrix[1]);
    vec3_cross(&moby->matrix[2], &moby->matrix[1], moby->matrix);
}
/* localdecomp:end func_L01_00347640 */

/* localdecomp:start func_L01_003476D8 */
typedef struct {
    vu0_v4 dir;
    void *owner;
    s32 flags;
    u8 unk_18, unk_19;
    u16 classid;
    f32 damage;
    s32 mode;
} FluxDamageInfo;
typedef struct {
    /* 0x00 */ u8 pad[0x6C];
    /* 0x6C */ f32 damage;
    /* 0x70 */ u8 rest[0x80];
} Row;
extern vu0_v4 coll_hit_point_l01[];
extern s32 hero_moby[];
/* Line-tests a Flux Rifle shot between its previous and current positions with the weapon row's
   damage; on a hit it runs the landing effects. Returns 1 if the shot should end (world hit or a
   damageable moby), 0 otherwise. */
s32 flux_shot_hit(struct Moby *moby, vu0_v4 *previous) {
    extern void vec_set_length(void *out, void *in, f32 s);
    extern s32 coll_line(void *, void *, s32, s32, void *);
    extern void flux_shot_landing(struct Moby *, void *);
    extern s32 moby_damageable(void *);
    FluxDamageInfo damage_info;
    vu0_v4 current, landing;
    vu0_v4 *impact;
    struct FluxShot2Vars *pvars = moby->pvar;
    damage_info.owner = moby;
    damage_info.flags = 0x10000;
    damage_info.damage = ((Row *)weapon_table_l01)[flux_rifle_weapon_row[0]].damage;
    damage_info.mode = 1;
    *(vu0_q *)&damage_info.dir = *(vu0_q *)&pvars->dir;
    vec_set_length(&damage_info, &damage_info, 1.0f);
    damage_info.dir.w = 5627.925f;
    damage_info.classid = (u16)moby->oclass;
    damage_info.unk_18 = 1;
    damage_info.unk_19 = 1;
    if (pvars->unk_28 == 1) *(vu0_q *)&current = *(vu0_q *)&pvars->unk_40;
    else *(vu0_q *)&current = *(vu0_q *)&moby->position;
    if (!coll_line(previous, &current, 0, hero_moby[0], &damage_info)) return 0;
    vec_sub_ba(&landing, previous, &current);
    vec_set_length(&landing, &landing, 0.25f);
    impact = coll_hit_point_l01;
    vec_add_ab(&landing, &landing, impact);
    flux_shot_landing(moby, &landing);
    if (((void **)impact)[-2] == 0 || moby_damageable(((void **)impact)[-2])) return 1;
    return 0;
}
/* localdecomp:end func_L01_003476D8 */

/* localdecomp:start func_L01_00347838 */
extern struct WeaponRow weapon_table_l01_00347838[];
typedef struct {
    /* 0x00 */ u8 pad[0x70];
    /* 0x70 */ f32 damage;
    /* 0x74 */ u8 rest[0x7C];
} Row_00347838;
extern vu0_v4 camera_position_00347838;
extern f32 zero_vector_00347838;
extern void gravity_direction(void *, void *, s32);
extern void blast_pieces_spawn(void *, void *, void *, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void particle_spawn_glare(void *, void *, s32, f32);
extern void ball_damage(void *, s32, s32, void *, f32);
extern void particle_spawn_sparkle_00347838(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst_00347838(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);

/* A Flux Rifle shot's landing: at V1 glows and sparks; from V2 an explosion sized by level and
   area damage, with a larger ring effect from V4. */
void flux_shot_landing(struct Moby *moby, void *impact) {
    vu0_v4 point;
    vu0_v4 spark_velocity;
    FluxDamageInfo damage_info;
    struct FluxShot2Vars *pvars = moby->pvar;
    vu0_v4 *pp;

    point = *(vu0_v4 *)impact;
    pp = &point;
    if ((item_weapon_rows[0x6F] + weapon_table_l01_00347838)->level != 0) {
        s32 i;
        struct Hero *ratchet;
        if ((item_weapon_rows[0x6F] + weapon_table_l01_00347838)->level > 2) {
            gravity_direction(pp, &spark_velocity, 1);
            blast_pieces_spawn(moby, &spark_velocity, pp, 0.0f, 0.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x1010001,
                              4.0f, 2.0f, 9.0f, 1.0f, 15.0f);
        }
        if ((item_weapon_rows[0x6F] + weapon_table_l01_00347838)->level == 1) {
            explosion_spawn(pp, 0, 40, 20, 30, 40, 0, 0, 0.2f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000,
                              0xFF8F00, 0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        }
        if ((item_weapon_rows[0x6F] + weapon_table_l01_00347838)->level == 2) {
            explosion_spawn(pp, 0, 40, 20, 30, 40, 0, 2, 0.3f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 0x10000, 0, 0x388EFF, 0xF7637F, 0xFF7F00, 0xFF2000,
                              0xFF8F00, 0x3064FF, 0x7FFFA060, 0x28FF007F, 0xFF647F, 0);
        }
        if ((item_weapon_rows[0x6F] + weapon_table_l01_00347838)->level == 3) {
            explosion_spawn(pp, 0, 40, 20, 30, 40, 50, 2, 0.4f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x110000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                              0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        if ((item_weapon_rows[0x6F] + weapon_table_l01_00347838)->level > 3) {
            explosion_spawn(pp, 0, 40, 20, 30, 40, 50, 2, 0.5f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x110000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                              0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        vec_sub_ba(&spark_velocity, &camera_position_00347838, &moby->position);
        vec_set_length(&spark_velocity, &spark_velocity, rand_range(0.1f, 0.2f));
        for (i = 0; i < 2; i++) {
            spark_velocity.x += rand_range(-0.05f, 0.05f);
            spark_velocity.y += rand_range(-0.05f, 0.05f);
            spark_velocity.z += rand_range(-0.05f, 0.05f);
            particle_spawn_glare(&point, &spark_velocity, (rand_int(25, 40) * 5 + 2) / 6, 0.00584f);
        }
        damage_info.flags = 0x1010000;
        damage_info.mode = 1;
        damage_info.owner = moby;
        damage_info.damage = ((Row_00347838 *)weapon_table_l01_00347838)[item_weapon_rows[0x6F]].damage;
        *(vu0_q *)&damage_info.dir = *(vu0_q *)&pvars->dir;
        vec_set_length(&damage_info, &damage_info, 1.0f);
        damage_info.dir.w = 5627.925f;
        damage_info.unk_18 = 3;
        damage_info.unk_19 = 2;
        damage_info.classid = (u16)moby->oclass;
        ratchet = &hero;
        ball_damage(&point, 1, (s32)ratchet->body_moby, &damage_info, 2.0f);
    } else {
        s32 i;
        vec_sub_ba(&spark_velocity, &camera_position_00347838, &point);
        vec_set_length(&spark_velocity, &spark_velocity, rand_range(0.075f, 0.15f));
        for (i = 0; i < 10; i++) {
            spark_velocity.x += rand_range(-0.05f, 0.05f);
            spark_velocity.y += rand_range(-0.05f, 0.05f);
            spark_velocity.z += rand_range(-0.05f, 0.05f);
            particle_spawn_glare(&point, &spark_velocity, (rand_int(25, 40) * 5 + 2) / 6, 0.00584f);
        }
        particle_spawn_sparkle_00347838(&point, 0x11, 5.25f, 0.1f, 0xBF408020, 2, 1, &zero_vector_00347838, 0.0f, 1);
        particle_spawn_sparkle_00347838(&point, 0x11, 3.75f, 0.1f, 0xBF40A020, 2, -1, &zero_vector_00347838, 0.0f, 1);
        particle_spawn_sparkle_00347838(&point, 0x11, 2.625f, 0.1f, 0xC0FFFFFF, 2, 1, &zero_vector_00347838, 0.0f, 1);
        particle_spawn_sparkle_00347838(&point, 0x11, 1.875f, 0.1f, 0xB0FFFFFF, 2, -1, &zero_vector_00347838, 0.0f, 1);
        particle_spawn_burst_00347838(&point, 0x19, 1.08f, 0.84000003f, 0x46787878, 2, 2, &zero_vector_00347838, 0, 2, 6, 1);
        particle_spawn_burst_00347838(&point, 0x19, 2.0400002f, 0.84000003f, 0x46787878, 2, -1, &zero_vector_00347838, 1, 2, 6, 1);
        particle_spawn_burst_00347838(&point, 0x19, 2.4f, 1.8000001f, 0x2D787878, 2, 1, &zero_vector_00347838, 1, 2, 6, 1);
    }
}
/* localdecomp:end func_L01_00347838 */

/* localdecomp:start func_L01_00348160 */
/* Does nothing. */
void func_L01_00348160(void) {

}
/* localdecomp:end func_L01_00348160 */

/* localdecomp:start func_L01_00348168 */
extern void flux_shot_effects_draw(struct Moby *o);

extern int flux_trail_step(RibbonGlowDrawView *);
extern int flux_trail_tube_update(RibbonGlowDrawView *);
extern int flux_trail_sprites_update(RibbonGlowDrawView *);
extern void draw_callback_add_00348168(void (*)(void), RibbonGlowDrawView *);

/* Steps the shot's three trail effects. While any is still alive it registers their draw
   callback; once all are gone and the shot is spent (state 2), it removes the moby. */
void flux_shot_effects_update(struct Moby *moby) {
    int trail_alive = flux_trail_step(moby);
    int sprites_alive = flux_trail_tube_update(moby);
    int extra_alive = flux_trail_sprites_update(moby);

    if (trail_alive == 0 && sprites_alive == 0 && extra_alive == 0) {
        if (moby->state == 2) {
            moby_remove(moby);
        }
    } else {
        draw_callback_add_00348168(((void (*)(void))flux_shot_effects_draw), moby);
    }
}
/* localdecomp:end func_L01_00348168 */

/* localdecomp:start func_L01_003481F8 */
extern s32 entity_slot_is_held(s32, s32);
extern void flux_trail_ribbon_draw(struct Moby *);
extern void flux_trail_tubes_draw(struct Moby *);
extern void flux_trail_sprites_draw(struct Moby *);
/* Draw callback for a Flux Rifle shot's trail effects; removes the shot if its data slot is
   gone. */
void flux_shot_effects_draw(struct Moby *moby) {
    if (entity_slot_is_held(3076, ((V_347888 *)moby->pvar)->slot) == 0) {
        ((void (*)(struct Moby *))moby_remove)(moby);
    } else {
        flux_trail_ribbon_draw(moby);
        flux_trail_tubes_draw(moby);
        flux_trail_sprites_draw(moby);
    }
}
/* localdecomp:end func_L01_003481F8 */

/* localdecomp:start func_L01_00348258 */

__asm__(".extern D_L01_001DD314, 4");
__asm__(".extern D_L01_001DD318, 4");
__asm__(".extern D_L01_001DD31C, 4");
__asm__(".extern D_L01_001DD320, 4");
__asm__(".extern D_L01_001DD324, 4");
__asm__(".extern D_L01_001DD328, 4");
extern f32 flux_trail_angle_step;
extern f32 flux_trail_drift_min;
extern f32 flux_trail_drift_max;
extern f32 angle_wrap(f32);
extern f32 rand_range_signed(f32, f32);
extern void flux_trail_point_offset(FluxTrailPoint *points, s32 count);

/*
 * A per-step call of the Flux Rifle shot that lays its trail: the next point of its list at pos,
 * its angle from n x 40 degrees (`flux_trail_angle_step`), a spin of 1 to 1 degree
 * (`flux_trail_spin_min`, `flux_trail_spin_max`), width 0.3 (`flux_trail_width`) and a drift of
 * 0.01-0.5 either way (`flux_trail_drift_min`, `flux_trail_drift_max`) x 0.02.
 */
void flux_shot_trail(struct Moby *shot, vu0_q *pos)
{
    struct FluxShot2Vars *vars = shot->pvar;
    u32 lists;
    FluxTrailPoint **list;
    s32 n;

    if (vars == 0) {
        return;
    }
    lists = (u32)entity_slot_data(0xC04, vars->slot);
    if (lists == 0) {
        return;
    }
    n = vars->points;
    /* the shot's own list among them */
    list = (FluxTrailPoint **)(vars->trail * 4 + lists);
    *(vu0_q *)(*list)[n].pos = *pos;
    (*list)[n].angle = angle_wrap(n * (flux_trail_angle_step * 0.017453292f));
    (*list)[n].spin = rand_range(flux_trail_spin_min, flux_trail_spin_max) * 0.017453292f;
    (*list)[n].width = flux_trail_width;
    (*list)[n].drift = rand_range_signed(flux_trail_drift_min, flux_trail_drift_max) * 0.020000001f;
    flux_trail_point_offset(*list, n);
    vars->points++;
}
/* localdecomp:end func_L01_00348258 */

/* localdecomp:start func_L01_00348380 */
#include "vu0.h"
extern s32 level_custom_gravity;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} FluxTrailPointPad0;

__asm__(".extern D_L01_001DD310, 4");
/* Places the drawn point of trail point count: its width away from the centerline, turned about
   the last segment by the point's angle (straight up for the first point or a zero angle). */
void flux_trail_point_offset(FluxTrailPoint *points, s32 index) {
    extern void gravity_direction(void *, void *, s32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void quat_rotate_vec(void *, void *, void *);
    vu0_v4 up;
    vu0_v4 offset;
    vu0_v4 segment;
    vu0_v4 rotation;
    f32 one = 1.0f;
    *(vu0_q *)&up = 0;
    up.z = one;
    if (level_custom_gravity) gravity_direction(&up, points[index].pos, 1);
    if ((f32)index == 0.0f || fabs_asm(points[index].angle) < 0.00001f) {
        vec_scale(&offset, &up, points[index].width);
    } else {
        vec_sub_ba(&segment, points[index].pos, points[index - 1].pos);
        vec_set_length(&rotation, &segment, one);
        quaternion_from_axis_angle(&rotation, &rotation, points[index].angle);
        quat_rotate_vec(&offset, &up, &rotation);
        vec_scale(&offset, &offset, points[index].width);
    }
    vec_add_ba(points[index].pad0, points[index].pos, &offset);
    ((FluxTrailPointPad0 *)points[index].pad0)->unk_0C = D_L01_001DD310;
}
/* localdecomp:end func_L01_00348380 */

/* localdecomp:start func_L01_00348500 */
__asm__(".extern D_L01_001DD340, 4");
extern float flux_ribbon_u_offset;
__asm__(".extern D_L01_001DD344, 4");
extern float flux_trail_scroll_speed;

/* Spins every point of the shot's corkscrew trail and scrolls its texture. Returns 1 while the
   trail's timer (pvars+0x22) is still running. */
int flux_trail_step(RibbonGlowDrawView *shot)
{
    extern char *entity_slot_data(int, int);
    extern float angle_add(float, float);
    extern void flux_trail_point_offset(FluxTrailPoint *, s32);
    extern int timer_tick_short(char *);
    struct Moby *moby = (char *)shot;
    struct FluxTrailStepVars *pvars;
    char *lists;
    struct FluxTrailStepPoint *points;
    struct FluxTrailStepPoint *point;
    int trail;
    int count;
    int i = 0;
    float scroll;

    pvars = moby->pvar;
    lists = entity_slot_data(0xC04, pvars->slot);
    trail = pvars->trail;
    points = (struct FluxTrailStepPoint *)((char **)lists)[trail];
    count = pvars->count;
    if (count > 0) {
        point = points;
        do {
            point->angle = angle_add(point->angle, point->angle2);
            flux_trail_point_offset((FluxTrailPoint *)points, i);
            point = (struct FluxTrailStepPoint *)(point->unk_30);
            i++;
        } while (i < count);
    }
    scroll = flux_ribbon_u_offset;
    if (scroll > 7.0f) {
        flux_ribbon_u_offset = 0.0f;
    } else if (scroll < -7.0f) {
        flux_ribbon_u_offset = 0.0f;
    }
    flux_ribbon_u_offset = flux_ribbon_u_offset - flux_trail_scroll_speed;
    if (flux_ribbon_u_offset <= -4.0f) {
        flux_ribbon_u_offset = flux_ribbon_u_offset + 4.0f;
    }
    return timer_tick_short(pvars->unk_22) == 0;
}
/* localdecomp:end func_L01_00348500 */
