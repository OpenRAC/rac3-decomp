#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/pad.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_003444B0 */
extern u8 item_weapon_rows_us[];
extern u8 camera_setting_us[];
extern struct Hero hero_us;
extern FluxScopeUpdateView help_slots_us;
extern struct Pad *hero_pad_us;
extern u8 sound_slots_base_us[];
extern u8 D_L01_001F1BD0_003444B0[];
extern u8 D_L01_002B2970_003444B0[];
extern void flux_scope_draw_callback(s32);
__asm__(".extern D_L01_001DD2E8_003444B0, 4");
__asm__(".extern D_L01_001DD2EC_003444B0, 4");
__asm__(".extern D_L01_001DD2F0_003444B0, 4");
__asm__(".extern D_L01_001DD2F4_003444B0, 4");
__asm__(".extern D_L01_001DD2F8_003444B0, 4");
__asm__(".extern D_L01_001DD2FC_003444B0, 1");
extern s32 D_L01_001D6694_003444B0;
extern s32 D_L01_001D7B88_003444B0;
extern f32 D_L01_001DD2E8_003444B0;
extern f32 D_L01_001DD2EC_003444B0;
extern f32 D_L01_001DD2F0_003444B0;
extern f32 D_L01_001DD2F4_003444B0;
extern f32 D_L01_001DD2F8_003444B0;
extern u8 D_L01_001DD2FC_003444B0;
extern f32 D_L01_001DF720_003444B0;
extern u8 D_L01_001DF728_003444B0;
extern f32 D_L01_001DF730_003444B0;
extern u8 D_L01_001DF738_003444B0;
extern u8 D_L01_001DFBC0_003444B0;
extern f32 D_L01_001E1A80_003444B0;
extern f32 D_L01_001E1A7C_003444B0[2];
extern u8 D_L01_001E2AC0_003444B0[];
extern u8 D_L01_001E76B0_003444B0[];
extern struct WeaponRow D_L01_002C5640_003444B0[];
extern void *D_L01_001EAA98_003444B0[];

extern struct DamageRecord *moby_damage_record_us(void *);
extern void camera_fov_set_us(s32, s32, s32, f32, f32, f32, f32);
extern s32 timer_tick_us(void *);
extern int timer_tick_short_us(char *);
extern s32 zero_qwords_us(void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_point_position_us(s32 a, s32 b, void *c);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_is_class_500_to_540_us(void *);
extern s32 coll_line_us(void *, void *, s32, s32, void *);
extern void flux_rifle_shot_us(void *);
extern void func_L01_003477F0(s32);
extern s32 rumble_start(void *, void *);
extern void rumble_stop(s32, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void frame_draw_callback_add(void (*)(s32), void *);
extern s32 timer_tick_seconds(void *);
extern s32 help_hold_us();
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
extern void hero_fire_anim_us(s32 i);
extern s32 func_L01_004FC518_003444B0(s32, s32);
extern s32 ammo_use(s32, s32);
extern s32 ammo_get(s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x1F8];
    /* 0x1F8 */ s32 unk_1F8;
} FluxScopeUpdateData;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x10];
    /* 0x1C */ f32 unk_1C;
} FluxScopeUpdateDataEntry;


/* Updates the held Flux Rifle: runs the scope (zooming with the stick, looking for a target under
   the crosshair and showing its overlay), fires a shot when the button is pressed, times the
   reload and drives the muzzle light. */
void flux_scope_update_us(struct Moby *moby) {
    s32 ix;
    u8 *pp;
    vu0_v4 position;
    vu0_v4 sp10;
    vu0_v4 sp20;
    s32 sp30;
    u8 *temp_v0_4;
    u8 *cursor;
    struct DamageRecord *temp_s1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f3;
    f32 var_f0_2;
    f32 zoom_input;
    s32 lock_frames;
    s16 oclass;
    s32 slot;
    s32 temp_a0_11;
    s32 temp_a0_12;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_5;
    s32 rumble;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_v0_3;
    s32 lockon_target;
    s32 temp_v0_9;
    s32 state;
    s32 temp_v1_2;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 var_s0_2;
    s32 var_v1;
    u8 level;
    u8 temp_v1_4;
    struct SoundSlot *temp_a0_4;
    struct SoundSlot *temp_a0_6;
    struct SoundSlot *temp_a0_7;
    struct SoundSlot *temp_a0_8;
    struct Moby *target;
    struct FluxScopeVars *pvars;
    struct FluxScopeTempS4 *temp_s4;
    struct MobyClass *pclass;
    struct Pad *temp_v0_8;

    pvars = (moby->pvar);
    if (D_L01_002C5640_003444B0[item_weapon_rows_us[0x6F]].level >= 2U) {
        D_L01_001E1A7C_003444B0[1] = DEG_TO_RAD(10.0f);
    } else {
        D_L01_001E1A7C_003444B0[1] = DEG_TO_RAD(20.0f);
    }
    if (help_slots_us.unk_144 == 0) {
        if ((D_L01_002C5640_003444B0[item_weapon_rows_us[0x6F]].level == 0) && (hero_us.look_cam_mode == 0)) {
            help_queue_add(0xB78, 0x1B);
        }
    }
    if (help_slots_us.unk_1074 == 0) {
        if (D_L01_002C5640_003444B0[item_weapon_rows_us[0x6F]].level == 0) {
            if (hero_us.look_cam_mode > 0) {
                help_queue_add(0x186F, 0x15F);
            }
        }
    }
    level = D_L01_002C5640_003444B0[item_weapon_rows_us[0x6F]].level;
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
    if (hero_us.item_slots[0].state == 3) {
        if ((moby->state) != 0) {
            ((SmallMissileDrawView *)&D_L01_001DF728_003444B0)->unk_00 = (f32) (D_L01_001DD2E8_003444B0);
            ((SmallMissileDrawView *)&D_L01_001DF730_003444B0)->unk_00 = (f32) (D_L01_001DD2EC_003444B0);
            ((SmallMissileDrawView *)&D_L01_001DF738_003444B0)->unk_00 = (f32) (D_L01_001DD2F0_003444B0);
            (((SmallMissileDrawView *)&D_L01_001DF720_003444B0)->unk_00) = (f32) (D_L01_001DD2F4_003444B0);
            camera_fov_set_us(0, 0, 3, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
            temp_a0_12 = (pvars->unk_10);
            if (temp_a0_12 >= 0) {
                light_remove(temp_a0_12);
            }
            (pvars->unk_10) = -1;
            (D_L01_001D7B88_003444B0) = 0xE0;
            zoom_scaled_distances_set(1);
        }
    } else if ((hero_us.state == 0x74) || ((D_L01_001D6694_003444B0) != 0) || (game_mode_in_cutscene() != 0)) {
            if ((moby->state) != 4) {
                (moby->state) = 4U;
                temp_a0_11 = (pvars->unk_10);
                if (temp_a0_11 >= 0) {
                    light_remove(temp_a0_11);
                }
                pvars->unk_10 = -1;
                ((SmallMissileDrawView *)&D_L01_001DF728_003444B0)->unk_00 = (D_L01_001DD2E8_003444B0);
                ((SmallMissileDrawView *)&D_L01_001DF730_003444B0)->unk_00 = (f32) (D_L01_001DD2EC_003444B0);
                ((SmallMissileDrawView *)&D_L01_001DF738_003444B0)->unk_00 = (f32) (D_L01_001DD2F0_003444B0);
                (((SmallMissileDrawView *)&D_L01_001DF720_003444B0)->unk_00) = (f32) (D_L01_001DD2F4_003444B0);
                camera_fov_set_us(0, 0, 3, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
                zoom_scaled_distances_set(1);
            }
    } else {
                if ((moby->state) == 4) {
                    (moby->state) = 0U;
                }
                position = moby->position;
                state = hero_us.state;
                if (((state == 1) || (state == 0x1D)) && (hero_us.look_cam_ready != 0)) {
                    help_hold_us();
                    (D_L01_001DD2FC_003444B0) = 1U;
                } else if ((D_L01_001DD2FC_003444B0) != 0) {
                    help_release();
                    (D_L01_001DD2FC_003444B0) = 0U;
                }
                temp_v1_2 = hero_us.state;
                if (((temp_v1_2 == 1) || (temp_v1_2 == 0x1D)) && (hero_us.look_cam_ready != 0) && ((moby->state) != 0)) {
                    (moby->in_view) = 0;
                    (moby->mode_flags) = (u16) ((moby->mode_flags) | 1);
                    frame_draw_callback_add(flux_scope_draw_callback, moby);
                    ((FluxScopeUpdateData *)(&D_L01_001DFBC0_003444B0))->unk_1F8 = 1;
                    if ((*(s32 *)&D_L01_001DFBC0_003444B0 & 4) && ((pvars->target) = 0, (pvars->unk_28) = 0, vec_set_length_us(&sp10, pp = (u8 *)D_L01_001E2AC0_003444B0 + 0x380, 128.0f), vec_add_ab(&sp10, &sp10, D_L01_001E2AC0_003444B0), (coll_line_us(D_L01_001E2AC0_003444B0, &sp10, 0x10, (s32)hero_us.body_moby, 0) != 0))) {
                        target = D_L01_001EAA98_003444B0[0];
                        if ((target != 0) && ((target->in_view) != 0)) {
                            temp_s1 = moby_damage_record_us(target);
                            if (moby_is_class_500_to_540_us(target) == 0) {
                                if ((temp_s1 != 0) && (temp_s1->health > 0.0f)) {
                                    pclass = (target->pclass);
                                    if (pclass != 0) {
                                        if ((pclass->kind) == 5) {
                                            oclass = (target->oclass);
                                            if (oclass != 0x19C0) {
                                                if (oclass != 0x1AE6) {
                                                    goto block_62;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
block_62:
                                (pvars->unk_28) = 1;
                                (pvars->target) = target;
                            }
                        }
                    }
                    if ((hero_us.aim_fire_delay == 0) && ((pvars->unk_28) != 0)) {
                        lock_frames = (pvars->lock_frames) + 1;
                        (pvars->lock_frames) = (u16) lock_frames;
                        if ((s16) lock_frames >= 0x1f) {
                            (pvars->lock_frames) = 0U;
                        }
                        if (((pvars->timer_4) <= 0.0f) && (ammo_get(-1) != 0) && ((s16) (pvars->lock_frames) >= 0x10)) {
                            reticle_marker_add(0, moby, 0x200000FF, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                        }
                    }
                } else {
                    ((FluxScopeUpdateData *)(&D_L01_001DFBC0_003444B0))->unk_1F8 = 0;
                }
                temp_v1_4 = (moby->state);
                switch (temp_v1_4) {                /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    (pvars->unk_00) = 0;
                    (pvars->timer_4) = 0.36666667f;
                    (moby->state) = 3U;
                    temp_f0 = 2.0f * fast_atan2_us(1.0f, *(f32 *)D_L01_001E76B0_003444B0);
                    pvars->unk_08 = temp_f0;
                    (D_L01_001DD2E8_003444B0) = (f32) ((SmallMissileDrawView *)&D_L01_001DF728_003444B0)->unk_00;
                    (D_L01_001DD2EC_003444B0) = (f32) ((SmallMissileDrawView *)&D_L01_001DF730_003444B0)->unk_00;
                    (D_L01_001DD2F0_003444B0) = (f32) ((SmallMissileDrawView *)&D_L01_001DF738_003444B0)->unk_00;
                    (D_L01_001DD2F8_003444B0) = (f32) (temp_f0 + ((D_L01_001E1A80_003444B0 - temp_f0) * 0.25f));
                    (D_L01_001DD2F4_003444B0) = (f32) ((SmallMissileDrawView *)&D_L01_001DF720_003444B0)->unk_00;
                    (pvars->timer_14) = 0;
                    (pvars->unk_28) = 0;
                    (pvars->lock_frames) = 0U;
                    ((void *)(void *)pvars->target) = 0;
                    (pvars->unk_10) = -1;
                    temp_v0_3 = AcquireEntitySlot(moby, 0, &sp30);
                    (pvars->slot) = temp_v0_3;
                    if (sp30 == 0) {
                        cursor = (u8 *)entity_slot_data((moby->oclass), temp_v0_3);
                        ((u8 *)(void *)pvars->cursor) = cursor;
                        temp_v0_4 = cursor;
                        temp_s4 = entity_slot_header((moby->oclass), (pvars->slot));
                        cursor = align_l01_up_16(temp_v0_4 + 0xC);
                        for (var_v1 = 0; var_v1 < 3; var_v1++) {
                            ((u8 **)temp_v0_4)[var_v1] = cursor;
                            cursor += 0xF00;
                        }
                        cursor = align_l01_up_16(cursor);
                        (temp_s4->unk_00) = (s32) (cursor - temp_v0_4);
                        zero_qwords_us(cursor, 0x120);
                        cursor = align_l01_up_16(cursor + 0x120);
                        (temp_s4->unk_04) = (s32) (cursor - temp_v0_4);
                        zero_qwords_us(cursor, 0x1E00);
                    }
                    temp_a0_2 = (pvars->slot);
                    if (temp_a0_2 >= 0) {
                        func_L01_003477F0(temp_a0_2);
                    }
                    break;
                case 1:                             /* switch 2 */
                    if (hero_us.state != 1) {
                        goto block_90;
                    }
                    func_L01_004FC518_003444B0(0x1D, 1);
                    if (hero_us.state != 1) {
block_90:
                        if (hero_us.state == 0x1D) {
                            goto block_92;
                        }
                    } else {
block_92:
                        if (hero_us.look_cam_ready != 0) {
                            if ((pvars->unk_00) == 0) {
                                (D_L01_001D7B88_003444B0) = 0;
                            }
                            (pvars->unk_00) = 1;
                        }
                    }
                    lockon_target = (s32)hero_us.lockon_target;
                    if (lockon_target != 0) {
                        *(s32 *)&hero_us.aimed_target = lockon_target;
                    }
                    temp_v1_5 = hero_us.state;
                    if (((temp_v1_5 == 1) || (temp_v1_5 == 0x1D)) && (hero_us.look_cam_ready != 0)) {
                        if (camera_setting_us[0] != 0) {
                            temp_v0_8 = (struct Pad *)hero_pad_us;
                            var_f0_2 = (temp_v0_8->analog[3]);
                            goto block_104;
                        }
                        temp_v0_8 = (struct Pad *)hero_pad_us;
                        zoom_input = (temp_v0_8->analog[13]);
                        var_f0_2 = (temp_v0_8->analog[15]);
                        if (zoom_input < var_f0_2) {
block_104:
                            zoom_input = -var_f0_2;
                        }
                        if (zoom_input > 0.0f) {
                            if ((D_L01_001DD2F8_003444B0) > D_L01_001E1A7C_003444B0[1]) {
                                temp_a0_3 = (pvars->unk_30);
                                if ((temp_a0_3 == -1) || (temp_a0_4 = (struct SoundSlot *)((temp_a0_3 << 7) + sound_slots_base_us), (temp_a0_4->owner != moby)) || ((temp_a0_4->state) == 0)) {
                                    (pvars->unk_30) = moby_play_sound_us(2, 4, moby);
                                }
                                (D_L01_001DD2F8_003444B0) = (f32) ((D_L01_001DD2F8_003444B0) - 0.01f);
                            } else {
                                goto block_113;
                            }
                        } else {
block_113:
                            if ((zoom_input < 0.0f) && ((D_L01_001DD2F8_003444B0) < (pvars->unk_08))) {
                                temp_a0_5 = (pvars->unk_30);
                                if ((temp_a0_5 == -1) || (temp_a0_6 = (struct SoundSlot *)((temp_a0_5 << 7) + sound_slots_base_us), (temp_a0_6->owner != moby)) || ((temp_a0_6->state) == 0)) {
                                    (pvars->unk_30) = moby_play_sound_us(3, 4, moby);
                                }
                                (D_L01_001DD2F8_003444B0) = (f32) ((D_L01_001DD2F8_003444B0) + 0.01f);
                            } else {
                                temp_a1 = (pvars->unk_30);
                                if (temp_a1 != -1) {
                                    temp_a0_7 = (struct SoundSlot *)((temp_a1 << 7) + sound_slots_base_us);
                                    if (((temp_a0_7->owner) == moby) && ((temp_a0_7->state) != 0)) {
                                        sound_stop_us(temp_a1);
                                    }
                                }
                                (pvars->unk_30) = -1;
                            }
                        }
                        temp_f1 = (D_L01_001DD2F8_003444B0);
                        if ((pvars->unk_08) < temp_f1) {
                            (D_L01_001DD2F8_003444B0) = (pvars->unk_08);
                        } else if (temp_f1 < D_L01_001E1A7C_003444B0[1]) {
                            (D_L01_001DD2F8_003444B0) = D_L01_001E1A7C_003444B0[1];
                        }
                        camera_fov_set_us(0, 0, 3, (D_L01_001DD2F8_003444B0), 0.02f, 0.2f, 0.0f);
                        zoom_scaled_distances_set(0);
                    } else {
                        if ((pvars->unk_00) != 0) {
                            temp_f1_2 = (pvars->unk_08);
                            (D_L01_001DD2F8_003444B0) = (f32) (temp_f1_2 + ((D_L01_001E1A7C_003444B0[1] - temp_f1_2) * 0.25f));
                            camera_fov_set_us(0, 0, 3, temp_f1_2, 0.005f, 0.2f, 0.0f);
                            (pvars->unk_00) = 0;
                            D_L01_001D7B88_003444B0 = 0xE0;
                            zoom_scaled_distances_set(1);
                        }
                        temp_a1_2 = (pvars->unk_30);
                        if (temp_a1_2 != -1) {
                            temp_a0_8 = (struct SoundSlot *)((temp_a1_2 << 7) + sound_slots_base_us);
                            if (((temp_a0_8->owner) == moby) && ((temp_a0_8->state) != 0)) {
                                sound_stop_us(temp_a1_2);
                            }
                        }
                        (pvars->unk_30) = -1;
                    }
                    temp_f1_3 = D_L01_001E1A7C_003444B0[1];
                    var_s0_2 = 1;
                    temp_f3 = ((*(f32 *)&D_L01_001DD2F8_003444B0) - temp_f1_3) / ((pvars->unk_08) - temp_f1_3);
                    temp_v1_6 = hero_us.state;
                    ((SmallMissileDrawView *)&D_L01_001DF728_003444B0)->unk_00 = (f32) ((((*(f32 *)&D_L01_001DD2E8_003444B0) - 0.03f) * temp_f3) + 0.03f);
                    (((SmallMissileDrawView *)&D_L01_001DF730_003444B0)->unk_00) = (f32) ((((*(f32 *)&D_L01_001DD2EC_003444B0) - 0.4f) * temp_f3) + 0.4f);
                    ((SmallMissileDrawView *)&D_L01_001DF720_003444B0)->unk_00 = (f32) ((((*(f32 *)&D_L01_001DD2F4_003444B0) - DEG_TO_RAD(0.6f)) * temp_f3) + DEG_TO_RAD(0.6f));
                    if (((temp_v1_6 == 1) || (temp_v1_6 == 0x1D)) && (hero_us.look_cam_ready != 0)) {
                        if (timer_tick_us(&hero_us.aim_fire_delay) == 0) {
                            var_s0_2 = 0;
                        }
                    } else {
                        hero_us.aim_fire_delay = 0x28;
                    }
                    if ((hero_us.no_firing == 0) && ((hero_pad_us->pressed) & hero_us.item_slots[0].fire_button) && (var_s0_2 != 0)) {
                        if (ammo_use(-1, 1) != 0) {
                            hero_fire_anim_us(-1);
                            (pvars->rumble) = rumble_start(D_L01_002B2970_003444B0, 0);
                            (pvars->timer_2) = 2;
                            (moby->state) = 2U;
                            moby_anim_blend_us(moby, 2, 0, 0);
                        } else {
                            moby_play_sound_us(1, 0, moby);
                        }
                        if (!((hero_pad_us->held) & hero_us.item_slots[0].fire_button) || (ammo_get(-1) == 0) || (hero_us.firing == 0)) {
                            rumble = (pvars->rumble);
                            if (rumble >= 0) {
                                rumble_stop(rumble, 0);
                                (pvars->rumble) = -1;
                            }
                        }
                    }
                    break;
                case 2:                             /* switch 2 */
                    temp_v0_9 = (s32)hero_us.lockon_target;
                    if (temp_v0_9 != 0) {
                        *(s32 *)&hero_us.aimed_target = temp_v0_9;
                    }
                    if ((timer_tick_short_us(&pvars->timer_2) != 0) || ((pvars->unk_00) != 0)) {
                        moby_play_sound_us(0, 0, moby);
                        flux_rifle_shot_us(moby);
                        pvars->timer_4 = 1.0f / ((struct WeaponRow *)((u8 *)D_L01_002C5640_003444B0 + item_weapon_rows_us[0x6F] * 0xF0))->shots_per_second;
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
                    if (timer_tick_us(&pvars->timer_14) != 0) {
                        slot = (pvars->unk_10);
                        if (slot >= 0) {
                            light_remove(slot);
                        }
                        (pvars->unk_10) = -1;
                    } else {
                        if ((pvars->unk_10) == -1) {
                            (pvars->unk_10) = light_add(10.0f, 0.0f, &moby->position, 0xFF0000FF);
                        }
                        if ((pvars->unk_10) >= 0) {
                            if (hero_us.gun_points_up == 1) {
                                moby_point_position_us((s32)moby, 1, &sp10);
                                vec_set_length_us(&sp20, &moby->matrix[1], -1.5f);
                            } else {
                                moby_point_position_us((s32)moby, 1, &sp10);
                                vec_set_length_us(&sp20, &hero_us.aim_matrix[3], 1.5f);
                            }
                            vec_add_ab(D_L01_001F1BD0_003444B0 + ((pvars->unk_10) << 5), &sp10, &sp20);
                            {
                                u8 *eb = D_L01_001F1BD0_003444B0 - 0x10;
                                ((FluxScopeUpdateDataEntry *)eb)[pvars->unk_10].unk_1C = 10.0f;
                                temp_f0_2 = (f32) (pvars->timer_14) / 30.0f;
                                ((FluxScopeUpdateDataEntry *)eb)[pvars->unk_10].unk_00 = temp_f0_2;
                                ((FluxScopeUpdateDataEntry *)eb)[pvars->unk_10].unk_04 = temp_f0_2 * 0.7f;
                                ix = (pvars->unk_10);
                                ((FluxScopeUpdateDataEntry *)eb)[ix].unk_08 = 0;
                            }
                        }
                    }
                }
    }
}
/* localdecomp:end func_L01_003444B0 */
