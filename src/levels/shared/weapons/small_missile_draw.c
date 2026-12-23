#include "common.h"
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
#include "vu0.h"
#include "structs/weapon.h"

typedef int s128_00341C10 __attribute__((mode(TI)));
typedef struct {
    u8 a;
    u8 b;
    u8 pad[238];
} WeaponLevelRow;
typedef struct {
    u8 pad0[16];
    u8 pos[20];
    s32 landing_found;
    s32 can_place;
    s32 surface;
} MiniturretGloveVars;
typedef struct {
    char pad0[0x20];
    unsigned char b32;
} Obj;
extern void moby_remove(Obj *);
typedef struct { u8 pad[0x1A]; s16 x1A; } V_347888;
typedef struct { u8 pad[0x68]; V_347888 *x68; } FluxShotMoby;

typedef struct {
    u8 pad0[0x170];
    f32 f170;
    u8 pad1[0x109C];
    s32 f1210;
    u8 pad2[0x13B0];
    s32 f25C4;
    u8 pad3[0x25];
    u8 b25ED;
    u8 pad4[0x2CE];
    s32 f28BC;
} MiniturretHeroFields;

LINKER_REMNANT("asm/levels", func_L01_00344C70);

/* localdecomp:start func_L01_00344C78 */
extern void small_missile_glow_draw(char *);

/* from rac2-decomp's func_L00_003CA650, renamed */
void small_missile_draw_callback(char *moby)
{
    /* Draw the glow only while the missile is flying (state 1). */
    if (*(unsigned char *)(moby + 0x20) == 1)
        small_missile_glow_draw(moby);
}
/* localdecomp:end func_L01_00344C78 */

/* localdecomp:start func_L01_00344CA8 */
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fx_glow_random_roll(u8 *a0, s32 a1, s32 a2);
extern void fx_arc_glow(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);

/* Draws a small missile's glow at a point 0.3 units behind it and an arc glow along its position
   history, in one of two colors picked by pvars+0x81. */
void small_missile_glow_draw(char *moby) {
    vu0_v4 tail;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 color;

    *(vu0_q *)&tail = 0;
    tail.x = -0.3f;
    tail.w = 1.0f;
    vec_rotate_by_matrix(&tail, &tail, moby + 0xC0);
    vec_add_ba(&tail, &tail, moby + 0x10);
    color = pvars[0x81] != 0 ? 0x803010 : 0x103080;
    fx_glow_random_roll((u8 *)&tail, color, 0);
    fx_arc_glow((u8 *)&tail, pvars + 0x10, color, 4, *(f32 *)(pvars + 0x64), 0.25f);
}
/* localdecomp:end func_L01_00344CA8 */

/* localdecomp:start func_L01_00344D68 */
extern u8 item_weapon_rows[];
extern u8 camera_setting[];
typedef struct {
    u8 p0[0x6F0];
    u8 f6F0;
    u8 p6F1[0x4E7];
    s32 fBD8;
    u8 pBDC[0x634];
    s32 f1210;
    u8 p1214[0x10];
    s32 f1224;
    u8 p1228[0x208];
    s32 f1430;
    u8 p1434[0x27C];
    s32 f16B0;
    u8 p16B4[0xF0C];
    void *f25C0;
    s32 f25C4;
    u8 p25C8[0x1D];
    u8 f25E5;
    u8 p25E6[0x3];
    u8 f25E9;
    u8 p25EA[0x3];
    u8 f25ED;
    u8 p25EE[0x286];
    s16 f2874;
    u8 p2876[0x46];
    s32 f28BC;
} GS_4BE0;
extern GS_4BE0 hero_00344D68;
typedef struct { u8 p0[0x144]; u16 f144; u8 p146[0xF2E]; u16 f1074; } GS_7E18;
extern GS_7E18 help_slots;
extern void *hero_pad_l01;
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
typedef struct { u8 p[8]; f32 f8; } TS8_344D68;
typedef struct { f32 f0; } TF_344D68;
typedef struct { u8 p[0x10]; s32 f10; } TI10_344D68;
extern f32 flux_scope_min_fov;
extern f32 D_L01_001E19FC[2];
extern u8 camera_transform[];
extern u8 camera_half_fov_tangent[];
extern struct WeaponRow weapon_table_l01_00344D68[];
extern void *coll_hit_moby[];

extern f32 *moby_damage_record(void *);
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
/* Updates the held Flux Rifle: runs the scope (zooming with the stick, looking for a target
   under the crosshair and showing its overlay), fires a shot when the button is pressed, times
   the reload and drives the muzzle light. */
void flux_scope_update(void *moby) {
    s32 ix;
    u8 *pp;
    vu0_v4 sp0;
    vu0_v4 light_position;
    vu0_v4 light_offset;
    s32 slot_existed;
    u8 *slot_data;
    u8 *cursor;
    f32 *target_health;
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
    s32 temp_v0_7;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 can_fire;
    s32 i;
    u8 level;
    u8 state;
    void *zoom_in_sound;
    void *zoom_out_sound;
    void *idle_sound;
    void *exit_sound;
    void *target;
    void *pvars;
    void *slot_offsets;
    void *target_class;
    void *pad;

    pvars = (*(void **)((u8 *)(moby) + (0x68)));
    if ((u8) weapon_table_l01_00344D68[item_weapon_rows[0x6F]].level >= 2U) {
        D_L01_001E19FC[1] = 0.17453292f;
    } else {
        D_L01_001E19FC[1] = 0.34906584f;
    }
    if (help_slots.f144 == 0) {
        if ((weapon_table_l01_00344D68[item_weapon_rows[0x6F]].level == 0) && (hero_00344D68.f16B0 == 0)) {
            help_queue_add(0xB78, 0x1B);
        }
    }
    if (help_slots.f1074 == 0) {
        if (weapon_table_l01_00344D68[item_weapon_rows[0x6F]].level == 0) {
            if (hero_00344D68.f16B0 > 0) {
                help_queue_add(0x186F, 0x15F);
            }
        }
    }
    level = weapon_table_l01_00344D68[item_weapon_rows[0x6F]].level;
    if (level == 1) {
        (*(s16 *)((u8 *)(moby) + (0x7C))) = (s16) level;
    } else if (level == 2) {
        (*(s16 *)((u8 *)(moby) + (0x7C))) = 3;
    } else if (level >= 3) {
        (*(s16 *)((u8 *)(moby) + (0x7C))) = 7;
    }
    if (((*(u8 *)((u8 *)(moby) + (0x42))) == (*(u8 *)((u8 *)(moby) + (0x43)))) && ((*(u8 *)((u8 *)(moby) + (0x60))) & 2)) {
        moby_anim_blend_flags(moby, 1, 0, 2, 0);
    }
    if (hero_00344D68.f1224 == 3) {
        if ((*(u8 *)((u8 *)(moby) + (0x20))) != 0) {
            ((TF_344D68 *)&D_L01_001DF6E8)->f0 = (f32) (*(f32 *)&D_L01_001DD2A8);
            ((TF_344D68 *)&D_L01_001DF6F0)->f0 = (f32) (*(f32 *)&D_L01_001DD2AC);
            ((TF_344D68 *)&D_L01_001DF6F8)->f0 = (f32) (*(f32 *)&D_L01_001DD2B0);
            (((TF_344D68 *)&D_L01_001DF6E0)->f0) = (f32) (*(f32 *)&D_L01_001DD2B4);
            camera_fov_set(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
            fired_light = (*(s32 *)((u8 *)(pvars) + (0x10)));
            if (fired_light >= 0) {
                light_remove(fired_light);
            }
            (*(s32 *)((u8 *)(pvars) + (0x10))) = -1;
            (*(s32 *)&D_L01_001D7B88) = 0xE0;
            zoom_scaled_distances_set(1);
        }
    } else if ((hero_00344D68.f25C4 == 0x74) || ((*(s32 *)&game_mode_current) != 0) || (game_mode_in_cutscene() != 0)) {
            if ((*(u8 *)((u8 *)(moby) + (0x20))) != 4) {
                (*(u8 *)((u8 *)(moby) + (0x20))) = 4U;
                dropped_light = (*(s32 *)((u8 *)(pvars) + (0x10)));
                if (dropped_light >= 0) {
                    light_remove(dropped_light);
                }
                ((TI10_344D68 *)pvars)->f10 = -1;
                ((TF_344D68 *)&D_L01_001DF6E8)->f0 = (*(f32 *)&D_L01_001DD2A8);
                ((TF_344D68 *)&D_L01_001DF6F0)->f0 = (f32) (*(f32 *)&D_L01_001DD2AC);
                ((TF_344D68 *)&D_L01_001DF6F8)->f0 = (f32) (*(f32 *)&D_L01_001DD2B0);
                (((TF_344D68 *)&D_L01_001DF6E0)->f0) = (f32) (*(f32 *)&D_L01_001DD2B4);
                camera_fov_set(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
                zoom_scaled_distances_set(1);
            }
    } else {
                if ((*(u8 *)((u8 *)(moby) + (0x20))) == 4) {
                    (*(u8 *)((u8 *)(moby) + (0x20))) = 0U;
                }
                sp0 = *(vu0_v4 *)((u8 *)moby + 0x10);
                temp_v1 = hero_00344D68.f25C4;
                if (((temp_v1 == 1) || (temp_v1 == 0x1D)) && (hero_00344D68.f25E5 != 0)) {
                    help_hold();
                    (*(u8 *)&flux_scope_help_held) = 1U;
                } else if ((*(u8 *)&flux_scope_help_held) != 0) {
                    help_release();
                    (*(u8 *)&flux_scope_help_held) = 0U;
                }
                temp_v1_2 = hero_00344D68.f25C4;
                if (((temp_v1_2 == 1) || (temp_v1_2 == 0x1D)) && (hero_00344D68.f25E5 != 0) && ((*(u8 *)((u8 *)(moby) + (0x20))) != 0)) {
                    (*(s8 *)((u8 *)(moby) + (0x31))) = 0;
                    (*(u16 *)((u8 *)(moby) + (0x34))) = (u16) ((*(u16 *)((u8 *)(moby) + (0x34))) | 1);
                    frame_draw_callback_add(flux_scope_draw_callback, moby);
                    *(s32 *)((u8 *)&frame_counter + 0x1F8) = 1;
                    if ((*(s32 *)&frame_counter & 4) && ((*(void **)((u8 *)(pvars) + (0x2C))) = 0, (*(s16 *)((u8 *)(pvars) + (0x28))) = 0, vec_set_length(&light_position, pp = (u8 *)camera_transform + 0x380, 128.0f), vec_add_ab(&light_position, &light_position, camera_transform), (coll_line(camera_transform, &light_position, 0x10, (s32)hero_00344D68.f25C0, 0) != 0))) {
                        target = coll_hit_moby[0];
                        if ((target != 0) && ((*(u8 *)((u8 *)(target) + (0x31))) != 0)) {
                            target_health = moby_damage_record(target);
                            if (moby_is_class_500_to_540(target) == 0) {
                                if ((target_health != 0) && (*target_health > 0.0f)) {
                                    target_class = (*(void **)((u8 *)(target) + (0x24)));
                                    if (target_class != 0) {
                                        if ((*(u8 *)((u8 *)(target_class) + (0x46))) == 5) {
                                            target_class_id = (*(s16 *)((u8 *)(target) + (0xAA)));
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
                                (*(s16 *)((u8 *)(pvars) + (0x28))) = 1;
                                (*(void **)((u8 *)(pvars) + (0x2C))) = target;
                            }
                        }
                    }
                    if ((hero_00344D68.f28BC == 0) && ((*(s16 *)((u8 *)(pvars) + (0x28))) != 0)) {
                        lock_frames = (*(u16 *)((u8 *)(pvars) + (0x2A))) + 1;
                        (*(u16 *)((u8 *)(pvars) + (0x2A))) = (u16) lock_frames;
                        if ((s16) lock_frames >= 0x1A) {
                            (*(u16 *)((u8 *)(pvars) + (0x2A))) = 0U;
                        }
                        if (((*(f32 *)((u8 *)(pvars) + (4))) <= 0.0f) && (ammo_get(-1) != 0) && ((s16) (*(u16 *)((u8 *)(pvars) + (0x2A))) >= 0xD)) {
                            reticle_marker_add(0, moby, 0x200000FF, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                        }
                    }
                } else {
                    *(s32 *)((u8 *)&frame_counter + 0x1F8) = 0;
                }
                state = (*(u8 *)((u8 *)(moby) + (0x20)));
                /* States: 0 set up, 1 ready (and scoped), 2 firing, 3 reloading; 4, set above,
                   means the rifle is put away for now. In pvars: +0x00 zoomed, +0x08 widest
                   field of view, +0x10 muzzle light, +0x14 its frames left, +0x18 data slot,
                   +0x1C rumble, +0x28/+0x2C target under the crosshair, +0x30 zoom sound. */
                switch (state) {                /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    (*(s16 *)((u8 *)(pvars) + (0))) = 0;
                    (*(f32 *)((u8 *)(pvars) + (4))) = 0.36666667f;
                    (*(u8 *)((u8 *)(moby) + (0x20))) = 3U;
                    default_fov = 2.0f * fast_atan2(1.0f, *(f32 *)camera_half_fov_tangent);
                    ((TS8_344D68 *)pvars)->f8 = default_fov;
                    (*(f32 *)&D_L01_001DD2A8) = (f32) ((TF_344D68 *)&D_L01_001DF6E8)->f0;
                    (*(f32 *)&D_L01_001DD2AC) = (f32) ((TF_344D68 *)&D_L01_001DF6F0)->f0;
                    (*(f32 *)&D_L01_001DD2B0) = (f32) ((TF_344D68 *)&D_L01_001DF6F8)->f0;
                    (*(f32 *)&flux_scope_fov) = (f32) (default_fov + ((flux_scope_min_fov - default_fov) * 0.25f));
                    (*(f32 *)&D_L01_001DD2B4) = (f32) ((TF_344D68 *)&D_L01_001DF6E0)->f0;
                    (*(s32 *)((u8 *)(pvars) + (0x14))) = 0;
                    (*(s16 *)((u8 *)(pvars) + (0x28))) = 0;
                    (*(u16 *)((u8 *)(pvars) + (0x2A))) = 0U;
                    (*(void **)((u8 *)(pvars) + (0x2C))) = 0;
                    (*(s32 *)((u8 *)(pvars) + (0x10))) = -1;
                    slot = AcquireEntitySlot(moby, 0, &slot_existed);
                    (*(s32 *)((u8 *)(pvars) + (0x18))) = slot;
                    if (slot_existed == 0) {
                        cursor = (u8 *)entity_slot_data((*(s16 *)((u8 *)(moby) + (0xAA))), slot);
                        (*(u8 **)((u8 *)(pvars) + (0x20))) = cursor;
                        slot_data = cursor;
                        slot_offsets = entity_slot_header((*(s16 *)((u8 *)(moby) + (0xAA))), (*(s32 *)((u8 *)(pvars) + (0x18))));
                        cursor = align_l01_up_16(slot_data + 0xC);
                        for (i = 0; i < 3; i++) {
                            ((u8 **)slot_data)[i] = cursor;
                            cursor += 0xF00;
                        }
                        cursor = align_l01_up_16(cursor);
                        (*(s32 *)((u8 *)(slot_offsets) + (0))) = (s32) (cursor - slot_data);
                        zero_qwords(cursor, 0x120);
                        cursor = align_l01_up_16(cursor + 0x120);
                        (*(s32 *)((u8 *)(slot_offsets) + (4))) = (s32) (cursor - slot_data);
                        zero_qwords(cursor, 0x1E00);
                    }
                    slot_index = (*(s32 *)((u8 *)(pvars) + (0x18)));
                    if (slot_index >= 0) {
                        func_L01_00348160_00344D68(slot_index);
                    }
                    break;
                case 1:                             /* switch 2 */
                    if (hero_00344D68.f25C4 != 1) {
                        goto block_90;
                    }
                    hero_change_state(0x1D, 1);
                    if (hero_00344D68.f25C4 != 1) {
block_90:
                        if (hero_00344D68.f25C4 == 0x1D) {
                            goto block_92;
                        }
                    } else {
block_92:
                        if (hero_00344D68.f25E5 != 0) {
                            if ((*(s16 *)((u8 *)(pvars) + (0))) == 0) {
                                (*(s32 *)&D_L01_001D7B88) = 0;
                            }
                            (*(s16 *)((u8 *)(pvars) + (0))) = 1;
                        }
                    }
                    temp_v0_7 = hero_00344D68.f1430;
                    if (temp_v0_7 != 0) {
                        hero_00344D68.fBD8 = temp_v0_7;
                    }
                    temp_v1_5 = hero_00344D68.f25C4;
                    if (((temp_v1_5 == 1) || (temp_v1_5 == 0x1D)) && (hero_00344D68.f25E5 != 0)) {
                        if (camera_setting[0] != 0) {
                            pad = hero_pad_l01;
                            zoom_input_other = (*(f32 *)((u8 *)(pad) + (0x10C)));
                            goto block_104;
                        }
                        pad = hero_pad_l01;
                        zoom_input = (*(f32 *)((u8 *)(pad) + (0x134)));
                        zoom_input_other = (*(f32 *)((u8 *)(pad) + (0x13C)));
                        if (zoom_input < zoom_input_other) {
block_104:
                            zoom_input = -zoom_input_other;
                        }
                        if (zoom_input > 0.0f) {
                            if ((*(f32 *)&flux_scope_fov) > D_L01_001E19FC[1]) {
                                zoom_in_sound_slot = (*(s32 *)((u8 *)(pvars) + (0x30)));
                                if ((zoom_in_sound_slot == -1) || (zoom_in_sound = (zoom_in_sound_slot << 7) + sound_slots_base, (*(void **)((u8 *)zoom_in_sound + 0xDC) != moby)) || ((*(u8 *)((u8 *)(zoom_in_sound) + (0xD0))) == 0)) {
                                    (*(s32 *)((u8 *)(pvars) + (0x30))) = moby_play_sound_00344D68(2, 4, moby);
                                }
                                (*(f32 *)&flux_scope_fov) = (f32) ((*(f32 *)&flux_scope_fov) - 0.01f);
                            } else {
                                goto block_113;
                            }
                        } else {
block_113:
                            if ((zoom_input < 0.0f) && ((*(f32 *)&flux_scope_fov) < (*(f32 *)((u8 *)(pvars) + (8))))) {
                                zoom_out_sound_slot = (*(s32 *)((u8 *)(pvars) + (0x30)));
                                if ((zoom_out_sound_slot == -1) || (zoom_out_sound = (zoom_out_sound_slot << 7) + sound_slots_base, (*(void **)((u8 *)zoom_out_sound + 0xDC) != moby)) || ((*(u8 *)((u8 *)(zoom_out_sound) + (0xD0))) == 0)) {
                                    (*(s32 *)((u8 *)(pvars) + (0x30))) = moby_play_sound_00344D68(3, 4, moby);
                                }
                                (*(f32 *)&flux_scope_fov) = (f32) ((*(f32 *)&flux_scope_fov) + 0.01f);
                            } else {
                                idle_sound_slot = (*(s32 *)((u8 *)(pvars) + (0x30)));
                                if (idle_sound_slot != -1) {
                                    idle_sound = (idle_sound_slot << 7) + sound_slots_base;
                                    if (((*(void **)((u8 *)idle_sound + 0xDC)) == moby) && ((*(u8 *)((u8 *)(idle_sound) + (0xD0))) != 0)) {
                                        sound_stop(idle_sound_slot);
                                    }
                                }
                                (*(s32 *)((u8 *)(pvars) + (0x30))) = -1;
                            }
                        }
                        fov = (*(f32 *)&flux_scope_fov);
                        if ((*(f32 *)((u8 *)(pvars) + (8))) < fov) {
                            (*(f32 *)&flux_scope_fov) = (*(f32 *)((u8 *)(pvars) + (8)));
                        } else if (fov < D_L01_001E19FC[1]) {
                            (*(f32 *)&flux_scope_fov) = D_L01_001E19FC[1];
                        }
                        camera_fov_set(0, 0, 3, (*(f32 *)&flux_scope_fov), 0.02f, 0.2f, 0.0f);
                        zoom_scaled_distances_set(0);
                    } else {
                        if ((*(s16 *)((u8 *)(pvars) + (0))) != 0) {
                            full_fov = (*(f32 *)((u8 *)(pvars) + (8)));
                            (*(f32 *)&flux_scope_fov) = (f32) (full_fov + ((D_L01_001E19FC[1] - full_fov) * 0.25f));
                            camera_fov_set(0, 0, 3, full_fov, 0.005f, 0.2f, 0.0f);
                            (*(s16 *)((u8 *)(pvars) + (0))) = 0;
                            *(s32 *)&D_L01_001D7B88 = 0xE0;
                            zoom_scaled_distances_set(1);
                        }
                        exit_sound_slot = (*(s32 *)((u8 *)(pvars) + (0x30)));
                        if (exit_sound_slot != -1) {
                            exit_sound = (exit_sound_slot << 7) + sound_slots_base;
                            if (((*(void **)((u8 *)exit_sound + 0xDC)) == moby) && ((*(u8 *)((u8 *)(exit_sound) + (0xD0))) != 0)) {
                                sound_stop(exit_sound_slot);
                            }
                        }
                        (*(s32 *)((u8 *)(pvars) + (0x30))) = -1;
                    }
                    min_fov = D_L01_001E19FC[1];
                    can_fire = 1;
                    zoom_blend = ((*(f32 *)&flux_scope_fov) - min_fov) / ((*(f32 *)((u8 *)(pvars) + (8))) - min_fov);
                    temp_v1_6 = hero_00344D68.f25C4;
                    ((TF_344D68 *)&D_L01_001DF6E8)->f0 = (f32) ((((*(f32 *)&D_L01_001DD2A8) - 0.03f) * zoom_blend) + 0.03f);
                    (((TF_344D68 *)&D_L01_001DF6F0)->f0) = (f32) ((((*(f32 *)&D_L01_001DD2AC) - 0.4f) * zoom_blend) + 0.4f);
                    ((TF_344D68 *)&D_L01_001DF6E0)->f0 = (f32) ((((*(f32 *)&D_L01_001DD2B4) - 0.010471975f) * zoom_blend) + 0.010471975f);
                    if (((temp_v1_6 == 1) || (temp_v1_6 == 0x1D)) && (hero_00344D68.f25E5 != 0)) {
                        if (timer_tick((void *)&hero_00344D68.f28BC) == 0) {
                            can_fire = 0;
                        }
                    } else {
                        hero_00344D68.f28BC = 0x21;
                    }
                    if ((hero_00344D68.f25ED == 0) && ((*(s32 *)((u8 *)(hero_pad_l01) + (0x1A4))) & hero_00344D68.f1210) && (can_fire != 0)) {
                        if (ammo_use(-1, 1) != 0) {
                            hero_fire_anim(-1);
                            (*(s32 *)((u8 *)(pvars) + (0x1C))) = rumble_start(flux_shot_rumble_pattern, 0);
                            (*(s16 *)((u8 *)(pvars) + (2))) = 2;
                            (*(u8 *)((u8 *)(moby) + (0x20))) = 2U;
                            moby_anim_blend(moby, 2, 0, 0);
                        } else {
                            moby_play_sound_00344D68(1, 0, moby);
                        }
                        if (!((*(s32 *)((u8 *)(hero_pad_l01) + (0x1A0))) & hero_00344D68.f1210) || (ammo_get(-1) == 0) || (hero_00344D68.f25E9 == 0)) {
                            rumble = (*(s32 *)((u8 *)(pvars) + (0x1C)));
                            if (rumble >= 0) {
                                rumble_stop(rumble, 0);
                                (*(s32 *)((u8 *)(pvars) + (0x1C))) = -1;
                            }
                        }
                    }
                    break;
                case 2:                             /* switch 2 */
                    temp_v0_9 = hero_00344D68.f1430;
                    if (temp_v0_9 != 0) {
                        hero_00344D68.fBD8 = temp_v0_9;
                    }
                    if ((timer_tick_short(pvars + 2) != 0) || ((*(s16 *)((u8 *)(pvars) + (0))) != 0)) {
                        moby_play_sound_00344D68(0, 0, moby);
                        flux_rifle_shot(moby);
                        *(f32 *)((u8 *)pvars + 4) = 1.0f / ((struct WeaponRow *)((u8 *)weapon_table_l01_00344D68 + item_weapon_rows[0x6F] * 0xF0))->shots_per_second;
                        (*(u8 *)((u8 *)(moby) + (0x20))) = 3U;
                    }
                    break;
                case 3:                             /* switch 2 */
                    if (timer_tick_seconds(pvars + 4) != 0) {
                        (*(u8 *)((u8 *)(moby) + (0x20))) = 1U;
                    }
                    break;
                }
                if ((*(s32 *)((u8 *)(pvars) + (0x14))) != 0) {
                    if (timer_tick(pvars + 0x14) != 0) {
                        expired_light = (*(s32 *)((u8 *)(pvars) + (0x10)));
                        if (expired_light >= 0) {
                            light_remove(expired_light);
                        }
                        (*(s32 *)((u8 *)(pvars) + (0x10))) = -1;
                    } else {
                        if ((*(s32 *)((u8 *)(pvars) + (0x10))) == -1) {
                            (*(s32 *)((u8 *)(pvars) + (0x10))) = light_add(10.0f, 0.0f, moby + 0x10, 0xFF0000FF);
                        }
                        if ((*(s32 *)((u8 *)(pvars) + (0x10))) >= 0) {
                            if (hero_00344D68.f2874 == 1) {
                                moby_point_position((s32)moby, 1, &light_position);
                                vec_set_length(&light_offset, moby + 0xD0, -1.5f);
                            } else {
                                moby_point_position((s32)moby, 1, &light_position);
                                vec_set_length(&light_offset, (void *)&hero_00344D68.f6F0, 1.5f);
                            }
                            vec_add_ab(light_slot_positions + ((*(s32 *)((u8 *)(pvars) + (0x10))) << 5), &light_position, &light_offset);
                            {
                                u8 *eb = light_slot_positions - 0x10;
                                *(f32 *)(eb + ((*(s32 *)((u8 *)(pvars) + (0x10))) << 5) + 0x1C) = 10.0f;
                                light_fade = (f32) (*(s32 *)((u8 *)(pvars) + (0x14))) / 25.0f;
                                *(f32 *)(eb + ((*(s32 *)((u8 *)(pvars) + (0x10))) << 5)) = light_fade;
                                *(f32 *)(eb + ((*(s32 *)((u8 *)(pvars) + (0x10))) << 5) + 4) = light_fade * 0.7f;
                                ix = (*(s32 *)((u8 *)(pvars) + (0x10)));
                                *(s32 *)(eb + (ix << 5) + 8) = 0;
                            }
                        }
                    }
                }
    }
}
/* localdecomp:end func_L01_00344D68 */

/* localdecomp:start func_L01_00345C08 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00345C08;
extern u8 item_weapon_rows[];
extern u8 hero[];
#define G_345C08 (*(GS_4BE0 *)&D_001A4BE0)
#define ROW_345C08 (*(struct WeaponRow *)((u8 *)D_L01_002C5600_00344D68 + D_001425C0[0x6F] * 0xF0))
extern u8 camera_matrix[];
extern u8 camera_transform[];
extern u8 gun_target_now[];
extern u8 zero_vector[] __attribute__((section(".sdata")));

extern s32 carry_platform;
/* Fires one Flux Rifle shot from the muzzle: aims it (scoped, locked on or along the gun),
   spawns the light, the damage ball, the shot moby and the level's muzzle flash; from the scope
   it spawns the hitscan beam instead of the flash. */
void flux_rifle_shot(void *moby_ptr) {
    u8 *self = moby_ptr;
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    extern s32 light_add(f32, f32, void *, s32);
    extern void aim_bend_to_point(void *, void *, f32, f32, f32);
    extern void aim_at_target(u8 *, void *, void *, f32);
    extern void ball_damage_pushed(u8 *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern u8 *flux_shot_spawn(u8 *, u8 *, s32, s32);
    extern void flux_scope_beam_spawn(u8 *, void *, void *, void *, s32, s32, s32, f32);
    extern void rand_direction(void *, f32, f32);
    extern s32 rand_int(s32, s32);
    extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
    extern u8 *particle_spawn_sparkle(void *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);
    extern u8 *particle_spawn_burst(u8 *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
    Vec_00345C08 muzzle, shot_velocity, aim_point, to_target, scratch;
    u8 *pvars = *(u8 **)(self + 0x68);
    u8 *velocity_ptr, *target, *shot;
    f32 speed, along_distance;
    s32 mode, ratchet_state, level;
    s32 flash_color, flash_color_2;

    speed = ROW_345C08.shot_speed * 0.020000001415610313f;
    if (G_345C08.f2874 == 1) {
        moby_point_position((s32)self, 1, &muzzle);
        vec_set_length(&shot_velocity, self + 0xD0, -speed);
    } else if (G_345C08.f16B0 != 0) {
        moby_point_position((s32)self, 1, &muzzle);
        vec_set_length(&shot_velocity, camera_matrix, speed);
    } else {
        moby_point_position((s32)self, 1, &muzzle);
        vec_set_length(&shot_velocity, &G_345C08.f6F0, speed);
    }
    velocity_ptr = (u8 *)&shot_velocity;
    mode = 0;
    *(s32 *)(pvars + 0x10) = light_add(10.0f, 0.0f, &muzzle, 0xFF0000FF);
    *(s32 *)(pvars + 0x14) = 0x19;
    ratchet_state = G_345C08.f25C4;
    if (ratchet_state == 1 || ratchet_state == 0x1D) {
        if (G_345C08.f25E5 != 0) {
            mode = 2;
            aim_bend_to_point(velocity_ptr, &muzzle, speed, 128.0f, 0.3490658402442932f);
            goto have_flag;
        }
    }
    if (G_345C08.fBD8 != 0) aim_at_target((u8 *)G_345C08.fBD8, &muzzle, velocity_ptr, speed);
have_flag:
    if (carry_platform != 0) {
        target = *(u8 **)(pvars + 0x2C);
        if ((target != 0 && G_345C08.f16B0 != 0) ||
            (G_345C08.fBD8 != 0 && G_345C08.f16B0 == 0)) {
            if (target != 0) aim_point = *(Vec_00345C08 *)(target + 0x10);
            else aim_point = *(Vec_00345C08 *)gun_target_now;
            vec_sub_ab(&to_target, &aim_point, &muzzle);
            vec_set_length(&scratch, velocity_ptr, 1.0f);
            along_distance = vec3_dot(&scratch, &to_target);
            vec_scale(velocity_ptr, &scratch, along_distance + 3.0f);
            mode = 2;
        }
    }
    vec_scale(&aim_point, self + 0xD0, -1.5f);
    vec_add_ab(&aim_point, &aim_point, self + 0x10);
    vec_scale(&to_target, self + 0xC0, 0.2750000059604645f);
    vec_add_ab(&aim_point, &aim_point, &to_target);
    ball_damage_pushed(self, &muzzle, 0x10000, 0, 1, 0, 1.5f, ROW_345C08.damage, 1.0f);
    shot = flux_shot_spawn((u8 *)&muzzle, velocity_ptr, *(s32 *)(pvars + 0x18), mode);
    if (shot != 0) *(u8 **)(shot + 0xB8) = self;

    ratchet_state = G_345C08.f25C4;
    if ((ratchet_state != 1 && ratchet_state != 0x1D) || G_345C08.f25E5 == 0) {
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
            if (G_345C08.f16B0 != 0 || ratchet_state == 0x1D) {
                struct WeaponRow *row = &ROW_345C08;
                flux_scope_beam_spawn(self, camera_transform, velocity_ptr, camera_transform + 0x380,
                                  (row->level >= 3) ? 0x110000 : 0x10000, 0, 1, row->damage);
            }
    }
}
/* localdecomp:end func_L01_00345C08 */

/* localdecomp:start func_L01_00346620 */
extern void moby_point_position(s32 a, s32 b, void *c);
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

/* flux_scope_draw: the Flux Rifle's scope over the screen: texture 0x46 as four mirrored
   quarter-screen quads into the frame's alpha, the shading quarter in its texture, then the
   frame drawn over the whole screen where that alpha allows (the lens). */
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
extern void moby_point_position(s32 a, s32 b, void *c);
extern s32 throw_landing_find(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern u8 hero[];
extern u8 *hero_pad;
extern void lob_velocity(void *a, void *b, s32 i, s32 j, f32 f0, f32 f1, f32 f2, f32 f3);
extern s32 timer_tick(void *p);
extern s32 ammo_use(s32 i, s32 n);
extern s32 ammo_get(s32 i);
extern void hero_fire_anim(s32 i);
extern void hero_fire_stop(void);
extern void moby_play_sound(s32, s32, void *);
extern u8 *miniturret_turret_spawn(void *a, void *b);
extern void miniturret_marker_draw(u8 *self);
extern void draw_callback_add_00346998(void *, u8 *);

/* Updates the Miniturret Glove: each step predicts the throw, throws a turret when fire is
   pressed (or plays the empty sound), and registers the landing marker's draw. */
void miniturret_update(u8 *self) {
    u8 origin[16];
    u8 velocity[16];
    u8 *pvars = *(u8 **)(self + 0x68);
    s32 ready;
    u8 *turret;

    moby_point_position((s32)self, 0, origin);
    lob_velocity(velocity, origin, 0, 0, 1.5f, 11.0f, 0.3f, 0.0044f);
    *(s32 *)(pvars + 0x24) = throw_landing_find(0.0044f, origin, velocity, pvars, pvars + 0x10, self, 0, (s32)(pvars + 0x2C));
    ready = 1;
    if ((*(MiniturretHeroFields *)&hero).f25C4 == 29) {
        if (!timer_tick(&(*(MiniturretHeroFields *)&hero).f28BC)) ready = 0;
    } else {
        (*(MiniturretHeroFields *)&hero).f28BC = 33;
    }
    /* States: 0 set up, 1 waiting for fire, 2 throw animation, 3 short pause before the next
       throw. */
    switch (self[0x20]) {
    case 0:
        self[0x20] = 1;
        *(s32 *)(pvars + 0x28) = 1;
        *(s32 *)(pvars + 0x24) = 0;
    case 1:
        if ((*(s32 *)(hero_pad + 0x1A4) & (*(MiniturretHeroFields *)&hero).f1210) &&
            !(*(MiniturretHeroFields *)&hero).b25ED && ready && *(s32 *)(pvars + 0x28) != 0) {
            if (ammo_use(-1, 1)) {
                hero_fire_anim(-1);
                self[0x20] = 2;
                *(s32 *)(pvars + 0x20) = 17;
            } else {
                moby_play_sound(2, 0, self);
            }
        } else if (!ammo_get(-1) &&
                   (*(s32 *)(hero_pad + 0x1A4) & (*(MiniturretHeroFields *)&hero).f1210)) {
            moby_play_sound(2, 0, self);
        }
        break;
    case 2:
        if (timer_tick(pvars + 0x20) || (*(MiniturretHeroFields *)&hero).f170 > 0.0f) {
            moby_play_sound(0, 0, self);
            turret = miniturret_turret_spawn(origin, velocity);
            *(u8 **)(turret + 0xB8) = self;
            hero_fire_stop();
            self[0x20] = 3;
            *(s32 *)(pvars + 0x20) = 8;
        }
        break;
    case 3:
        if (timer_tick(pvars + 0x20)) self[0x20] = 1;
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
void miniturret_marker_draw(u8 *moby) {
    MiniturretGloveVars *pvars = *(MiniturretGloveVars **)(moby + 104);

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
        ((void (*)(void *, void *, s32, s32, f32))landing_marker_draw)(pvars, pvars->pos, 0, 1, 1.0f);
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
extern u8 item_weapon_rows[];
extern s32 flux_sprite_texture;
extern u8 camera_position[];
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00346CC8;

/* Spawns a shot of the current weapon level (tier tables set per level) at a0 heading a1. */
u8 *flux_shot_spawn(u8 *a0, u8 *a1, s32 a2, s32 a3) {
    extern s32 entity_slot_is_held(s32, s32);
    extern u8 *moby_spawn(s32, s32);
    extern void carry_position_by_delta(void *, void *, void *);
    extern void gravity_direction(void *, void *, s32);
    extern void vec_scale(void *, void *, f32);
    extern void flux_shot_orient(u8 *, void *);
    extern void flux_trail_tube_add(u8 *);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern s32 flux_shot_hit(u8 *, void *);
    Vec_00346CC8 tmp, tmp2;
    Vec_00346CC8 *pos;
    u8 *o, *v;
    struct WeaponRow *row;
    s32 c, life, n;
    f32 f;

    if (a2 == -1) return 0;
    if (entity_slot_is_held(0xC04, a2) == 0) return 0;
    o = moby_spawn(0xCF7, 0x80);
    if (o != 0) {
        v = *(u8 **)(o + 0x68);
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
        *(s16 *)(o + 0x32) = o[0x30] = 0xFF;
        o[0x31] = 1;
        pos = (Vec_00346CC8 *)(o + 0x10);
        *pos = *(Vec_00346CC8 *)a0;
        o[0x20] = 0;
        carry_position_by_delta(v, a1, a0);
        row = &weapon_table_l01_00344D68[item_weapon_rows[0x6F]];
        f = row->shot_speed * 0.020000001415610313f;
        *(s16 *)(v + 0x1A) = a2;
        n = (s32)(128.0f / f);
        life = (n * 5 + 2) / 6;
        *(s32 *)(v + 0x10) = life;
        *(f32 *)(v + 0x14) = 1.0f / (f32)life;
        {
            char *p = entity_slot_data(0xC04, a2);
            *(s16 *)(v + 0x22) = (flux_trail_fade_frames * 5 + 2) / 6;
            *(char **)(v + 0x1C) = p;
        }
        *(s16 *)(v + 0x20) = 0;
        *(s32 *)(v + 0x28) = a3;
        *(f32 *)(v + 0x24) = 1.0f / (f32)*(s16 *)(v + 0x22);
        gravity_direction(pos, &tmp, 1);
        vec_scale(&tmp, &tmp, -1.0f);
        flux_shot_orient(o, &tmp);
        if ((u32)flux_next_trail_slot >= 4) flux_next_trail_slot = 0;
        {
            s32 next = (flux_next_trail_slot + 1) % 3;
            *(s16 *)(v + 0x18) = flux_next_trail_slot;
            flux_next_trail_slot = next;
        }
        flux_trail_tube_add(o);
        if (a3 == 1) {
            *(Vec_00346CC8 *)(v + 0x40) = *(Vec_00346CC8 *)camera_position;
            vec_set_length(v + 0x30, camera_position + 0x20, vec_length(a1));
        }
        if (a3 == 2) {
            *(Vec_00346CC8 *)&tmp2 = *(Vec_00346CC8 *)a0;
            vec_add_ab(pos, a0, a1);
            if (flux_shot_hit(o, &tmp2)) o[0x20] = a3;
        }
    }
    return o;
}
/* localdecomp:end func_L01_00346CC8 */

/* localdecomp:start func_L01_00347348 */
extern WeaponLevelRow weapon_table_l01[];
#include "vu0.h"
extern u8 flux_rifle_weapon_row[];
/* Updates a Flux Rifle shot: moves it, lays its trail, and ends it when it hits something, its
   lifetime runs out or it leaves the map. A spent shot (state 2) stays until its trail has
   faded. */
void flux_shot_update(u8 *moby) {
    extern s32 entity_slot_is_held(s32, s32);
    extern void flux_shot_effects_update(Obj *obj);
    extern void flux_shot_trail(u8 *shot, s128_00341C10 *pos);
    extern void flux_trail_sprite_add(u8 *, void *);
    extern s32 flux_shot_hit(u8 *, void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    vu0_v4 previous;
    vu0_v4 point;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 level = (flux_rifle_weapon_row[0] + weapon_table_l01)->b;
    s32 i;
    f32 map_limit;
    if (!entity_slot_is_held(0xC04, *(s16 *)(pvars + 0x1A))) {
        moby_remove((Obj *)moby);
        return;
    }
    if (moby[0x20] == 2) {
        vec_copy_unless_flag(moby + 0x10, moby + 0x10);
        flux_shot_effects_update((Obj *)moby);
        return;
    }
    if (*(s32 *)(pvars + 0x28) == 1) {
        *(vu0_q *)&previous = *(vu0_q *)(pvars + 0x40);
    } else {
        *(vu0_q *)&previous = *(vu0_q *)(moby + 0x10);
    }
    vec_add_ab(moby + 0x10, moby + 0x10, pvars);
    if (*(s32 *)(pvars + 0x28) == 1) vec_add_ab(pvars + 0x40, pvars + 0x40, pvars + 0x30);
    if (moby[0x20] == 0) moby[0x20] = 1;
    for (i = 0; i < 4; i++) {
        vec3_lerp(&point, &previous, moby + 0x10, i * 0.25f);
        flux_shot_trail(moby, (s128_00341C10 *)&point);
    }
    if (level >= 2) {
        flux_trail_sprite_add(moby, moby + 0x10);
        vec3_lerp(&point, &previous, moby + 0x10, 0.5f);
        flux_trail_sprite_add(moby, &point);
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
        *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
        *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
        if (*(f32 *)(moby + 0x10) < 5.0f) *(f32 *)(moby + 0x10) = 5.0f;
        if (*(f32 *)(moby + 0x14) < 5.0f) *(f32 *)(moby + 0x14) = 5.0f;
        if (*(f32 *)(moby + 0x18) < 5.0f) *(f32 *)(moby + 0x18) = 5.0f;
        map_limit = 1016.0f;
        if (map_limit < *(f32 *)(moby + 0x10)) *(f32 *)(moby + 0x10) = map_limit;
        if (map_limit < *(f32 *)(moby + 0x14)) *(f32 *)(moby + 0x14) = map_limit;
        if (map_limit < *(f32 *)(moby + 0x18)) *(f32 *)(moby + 0x18) = map_limit;
        moby[0x20] = 2;
    } else if (flux_shot_hit(moby, &previous) || timer_tick(pvars + 0x10)) {
        moby[0x20] = 2;
    } else {
        flux_shot_effects_update((Obj *)moby);
    }
}
/* localdecomp:end func_L01_00347348 */

/* localdecomp:start func_L01_00347640 */
extern void vec_set_length(void *out, void *in, f32 s);
extern void vec3_cross(void *dst, void *a, void *b);
/* Builds the moby's rotation rows from its velocity (the pvars' first vector) and an up vector:
   forward, side, then up again at right angles. */
void flux_shot_orient(u8 *moby, void *up) {
    f32 one = 1.0f;
    ((void (*)(f32 s, void *dst, void *src))vec_set_length)(one, moby + 192, *(void **)(moby + 104));
    vec3_cross(moby + 208, moby + 192, up);
    ((void (*)(f32 s, void *dst, void *src))vec_set_length)(one, moby + 208, moby + 208);
    vec3_cross(moby + 224, moby + 208, moby + 192);
}
/* localdecomp:end func_L01_00347640 */

/* localdecomp:start func_L01_003476D8 */
extern WeaponLevelRow weapon_table_l01[];
typedef struct {
    vu0_v4 dir;
    void *owner;
    s32 flags;
    u8 b18, b19;
    u16 classid;
    f32 damage;
    s32 mode;
} FluxDamageInfo;
typedef struct { u8 pad[0x6C]; f32 damage; u8 rest[0x80]; } Row_003476D8;
extern u8 flux_rifle_weapon_row[];
extern vu0_v4 coll_hit_point_l01[];
extern s32 hero_moby[];
/* Line-tests a Flux Rifle shot between its previous and current positions with the weapon row's
   damage; on a hit it runs the landing effects. Returns 1 if the shot should end (world hit or a
   damageable moby), 0 otherwise. */
s32 flux_shot_hit(u8 *moby, vu0_v4 *previous) {
    extern void vec_set_length(void *out, void *in, f32 s);
    extern s32 coll_line(void *, void *, s32, s32, void *);
    extern void flux_shot_landing(u8 *, void *);
    extern s32 moby_damageable(void *);
    FluxDamageInfo damage_info;
    vu0_v4 current, landing;
    vu0_v4 *impact;
    u8 *pvars = *(u8 **)(moby + 0x68);
    damage_info.owner = moby;
    damage_info.flags = 0x10000;
    damage_info.damage = ((Row_003476D8 *)weapon_table_l01)[flux_rifle_weapon_row[0]].damage;
    damage_info.mode = 1;
    *(vu0_q *)&damage_info.dir = *(vu0_q *)pvars;
    vec_set_length(&damage_info, &damage_info, 1.0f);
    damage_info.dir.w = 5627.925f;
    damage_info.classid = *(u16 *)(moby + 0xAA);
    damage_info.b18 = 1;
    damage_info.b19 = 1;
    if (*(s32 *)(pvars + 0x28) == 1) *(vu0_q *)&current = *(vu0_q *)(pvars + 0x40);
    else *(vu0_q *)&current = *(vu0_q *)(moby + 0x10);
    if (!coll_line(previous, &current, 0, hero_moby[0], &damage_info)) return 0;
    vec_sub_ba(&landing, previous, &current);
    vec_set_length(&landing, &landing, 0.25f);
    impact = coll_hit_point_l01;
    vec_add_ab(&landing, &landing, impact);
    flux_shot_landing(moby, &landing);
    if (*(void **)((u8 *)impact - 8) == 0 || moby_damageable(*(void **)((u8 *)impact - 8))) return 1;
    return 0;
}
/* localdecomp:end func_L01_003476D8 */

/* localdecomp:start func_L01_00347838 */
extern WeaponLevelRow weapon_table_l01_00347838[];
typedef struct { u8 pad[0x70]; f32 f70; u8 rest[0x7C]; } Row_00347838;
extern vu0_v4 camera_position_00347838;
extern f32 zero_vector_00347838;
extern u8 item_weapon_rows[];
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
void flux_shot_landing(u8 *moby, void *impact) {
    vu0_v4 point;
    vu0_v4 spark_velocity;
    FluxDamageInfo damage_info;
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 *pp;

    point = *(vu0_v4 *)impact;
    pp = &point;
    if ((item_weapon_rows[0x6F] + weapon_table_l01_00347838)->b != 0) {
        s32 i;
        u8 *ratchet;
        if ((item_weapon_rows[0x6F] + weapon_table_l01_00347838)->b > 2) {
            gravity_direction(pp, &spark_velocity, 1);
            blast_pieces_spawn(moby, &spark_velocity, pp, 0.0f, 0.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x1010001,
                              4.0f, 2.0f, 9.0f, 1.0f, 15.0f);
        }
        if ((item_weapon_rows[0x6F] + weapon_table_l01_00347838)->b == 1) {
            explosion_spawn(pp, 0, 40, 20, 30, 40, 0, 0, 0.2f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000,
                              0xFF8F00, 0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        }
        if ((item_weapon_rows[0x6F] + weapon_table_l01_00347838)->b == 2) {
            explosion_spawn(pp, 0, 40, 20, 30, 40, 0, 2, 0.3f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 0x10000, 0, 0x388EFF, 0xF7637F, 0xFF7F00, 0xFF2000,
                              0xFF8F00, 0x3064FF, 0x7FFFA060, 0x28FF007F, 0xFF647F, 0);
        }
        if ((item_weapon_rows[0x6F] + weapon_table_l01_00347838)->b == 3) {
            explosion_spawn(pp, 0, 40, 20, 30, 40, 50, 2, 0.4f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x110000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                              0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        if ((item_weapon_rows[0x6F] + weapon_table_l01_00347838)->b > 3) {
            explosion_spawn(pp, 0, 40, 20, 30, 40, 50, 2, 0.5f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x110000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                              0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        vec_sub_ba(&spark_velocity, &camera_position_00347838, moby + 0x10);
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
        damage_info.damage = ((Row_00347838 *)weapon_table_l01_00347838)[item_weapon_rows[0x6F]].f70;
        *(vu0_q *)&damage_info.dir = *(vu0_q *)pvars;
        vec_set_length(&damage_info, &damage_info, 1.0f);
        damage_info.dir.w = 5627.925f;
        damage_info.b18 = 3;
        damage_info.b19 = 2;
        damage_info.classid = *(u16 *)(moby + 0xAA);
        ratchet = hero;
        ball_damage(&point, 1, *(s32 *)(ratchet + 0x25C0), &damage_info, 2.0f);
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
extern void flux_shot_effects_draw(FluxShotMoby *o);

extern int flux_trail_step(Obj *);
extern int flux_trail_tube_update(Obj *);
extern int flux_trail_sprites_update(Obj *);
extern void draw_callback_add_00348168(void (*)(void), Obj *);

/* Steps the shot's three trail effects. While any is still alive it registers their draw
   callback; once all are gone and the shot is spent (state 2), it removes the moby. */
void flux_shot_effects_update(Obj *moby) {
    int trail_alive = flux_trail_step(moby);
    int sprites_alive = flux_trail_tube_update(moby);
    int extra_alive = flux_trail_sprites_update(moby);

    if (trail_alive == 0 && sprites_alive == 0 && extra_alive == 0) {
        if (moby->b32 == 2) {
            moby_remove(moby);
        }
    } else {
        draw_callback_add_00348168(((void (*)(void))flux_shot_effects_draw), moby);
    }
}
/* localdecomp:end func_L01_00348168 */

/* localdecomp:start func_L01_003481F8 */
extern s32 entity_slot_is_held(s32, s32);
extern void flux_trail_ribbon_draw(FluxShotMoby *);
extern void flux_trail_tubes_draw(FluxShotMoby *);
extern void flux_trail_sprites_draw(FluxShotMoby *);
/* Draw callback for a Flux Rifle shot's trail effects; removes the shot if its data slot is
   gone. */
void flux_shot_effects_draw(FluxShotMoby *moby) {
    if (entity_slot_is_held(3076, moby->x68->x1A) == 0) {
        ((void (*)(FluxShotMoby *))moby_remove)(moby);
    } else {
        flux_trail_ribbon_draw(moby);
        flux_trail_tubes_draw(moby);
        flux_trail_sprites_draw(moby);
    }
}
/* localdecomp:end func_L01_003481F8 */

/* localdecomp:start func_L01_00348258 */
typedef int s128_00348258 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    f32 angle;  /* 0x20 */
    f32 width;  /* 0x24 */
    f32 spin;   /* 0x28 */
    f32 drift;  /* 0x2C */
} FluxTrailPoint;
typedef struct {
    u8 pad0[0x18];
    s16 trail;  /* 0x18: its slot in the trail list */
    s16 id;     /* 0x1A */
    u8 pad1C[4];
    s16 points; /* 0x20: points laid so far */
} FluxShotVars;

__asm__(".extern D_L01_001DD314, 4");
__asm__(".extern D_L01_001DD318, 4");
__asm__(".extern D_L01_001DD31C, 4");
__asm__(".extern D_L01_001DD320, 4");
__asm__(".extern D_L01_001DD324, 4");
__asm__(".extern D_L01_001DD328, 4");
extern f32 flux_trail_spin_min;
extern f32 flux_trail_spin_max;
extern f32 flux_trail_angle_step;
extern f32 flux_trail_width;
extern f32 flux_trail_drift_min;
extern f32 flux_trail_drift_max;
extern char *entity_slot_data(s32, s32);
extern f32 angle_wrap(f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void flux_trail_point_offset(FluxTrailPoint *points, s32 count);

/* flux_shot_trail: a per-step call of the Flux Rifle shot that lays its trail: the next
   point of its list at pos, its angle from n x 40 degrees (`flux_trail_angle_step`), a spin of 1 to
   1 degree (`flux_trail_spin_min`, `flux_trail_spin_max`), width 0.3 (`flux_trail_width`) and a drift of
   0.01-0.5 either way (`flux_trail_drift_min`, `flux_trail_drift_max`) x 0.02. */
void flux_shot_trail(u8 *shot, s128_00348258 *pos)
{
    FluxShotVars *vars = *(FluxShotVars **)(shot + 0x68);
    u32 lists;
    FluxTrailPoint **list;
    s32 n;

    if (vars == 0) {
        return;
    }
    lists = (u32)entity_slot_data(0xC04, vars->id);
    if (lists == 0) {
        return;
    }
    n = vars->points;
    /* the shot's own list among them */
    list = (FluxTrailPoint **)(vars->trail * 4 + lists);
    *(s128_00348258 *)(*list)[n].pos = *pos;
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
extern f32 D_L01_001DD310;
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
    *(f32 *)(points[index].pad0 + 12) = D_L01_001DD310;
}
/* localdecomp:end func_L01_00348380 */

/* localdecomp:start func_L01_00348500 */
__asm__(".extern D_L01_001DD340, 4");
extern float flux_ribbon_u_offset;
__asm__(".extern D_L01_001DD344, 4");
extern float flux_trail_scroll_speed;

/* Spins every point of the shot's corkscrew trail and scrolls its texture. Returns 1 while the
   trail's timer (pvars+0x22) is still running. */
int flux_trail_step(Obj *shot)
{
    extern char *entity_slot_data(int, int);
    extern float angle_add(float, float);
    extern void flux_trail_point_offset(FluxTrailPoint *, s32);
    extern int timer_tick_short(char *);
    char *moby = (char *)shot;
    char *pvars;
    char *lists;
    char *points;
    char *point;
    int trail;
    int count;
    int i = 0;
    float scroll;

    pvars = *(char **)(moby + 0x68);
    lists = entity_slot_data(0xC04, *(short *)(pvars + 0x1A));
    trail = *(short *)(pvars + 0x18);
    points = *(char **)(lists + trail * 4);
    count = *(short *)(pvars + 0x20);
    if (count > 0) {
        point = points;
        do {
            *(float *)(point + 0x20) = angle_add(*(float *)(point + 0x20), *(float *)(point + 0x28));
            flux_trail_point_offset((FluxTrailPoint *)points, i);
            point += 0x30;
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
    return timer_tick_short(pvars + 0x22) == 0;
}
/* localdecomp:end func_L01_00348500 */
