#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d67b4.h"
#include "names/levels/single/d_l01_001d67c0.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/moby/moby_fade_effect_update.h"
#include "pvars/shared_moby.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"
#include "structs/pad.h"
#include "structs/moby_types.h"
#include "structs/enemies_types.h"
#include "structs/enemy.h"

typedef struct S_351E18m {
    u8 pad0[0x10];
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    u8 pad1c[4];
    u8 unk_20;
    u8 pad21[3];
    MobyFadeEffectUpdateView *unk_24;
    u8 pad28[8];
    u8 unk_30;
    u8 unk_31;
    u8 pad32[2];
    u8 unk_34;
    u8 pad35[0x33];
    struct S_351E18v *pvars;
    u8 pad6c[3];
    u8 unk_6F;
    u8 pad70[0x25];
    u8 unk_95;
    u8 pad96[2];
    s32 unk_98;
    u8 pad9c[0x16];
    s16 unk_B2;
} S_351E18m;
typedef struct S_351E18v {
    u8 pad0[0x30];
    f32 unk_30;
    u8 pad34[0x0A];
    u8 unk_3E;
    u8 pad3f[0x1F];
    u8 unk_5E;
    u8 unk_5F;
    u8 pad60[0x1E0];
    s32 unk_240;
    u8 pad244[0x8C];
    s32 zone;
    f32 position;
    s32 zone2;
    f32 position2;
    u8 pad2e0[0x30];
    u8 exclude_hero[0x30];
    unsigned long unk_340;
    u8 pad348[0x9C];
    s32 unk_3E4;
    u8 pad3e8[8];
    S_351E18m *unk_3F0[8];
    u8 pad410[0x1D4];
    s32 unk_5E4;
} S_351E18v;
typedef struct {
    u8 unk_00[0xAA];
    s16 h170;
} TyhrranoidKillTarget;
typedef struct {
    u8 unk_00[0x47];
    u8 b71;
    TyhrranoidKillTarget *target;
    u8 unk_4C[0x430];
    s32 w1148;
} TyhrranoidKilledVars;
typedef struct {
    u8 pad0[0x2E8];
    s32 unk_2E8;
    u8 pad2EC[0x2F8 - 0x2EC];
    s32 unk_2F8;
} TyhrranoidGroupVars;
typedef struct {
    u8 pad0[33];
    u8 moby_group_index;
    u8 pad22[104 - 34];
    TyhrranoidGroupVars *unk_68;
    u8 pad6C[170 - 108];
    s16 unk_AA;
} TyhrranoidGroupMember;

typedef struct {
    /* 0x00 */ char pad[0x20];
    /* 0x20 */ unsigned char flag;
    /* 0x21 */ char pad2[0x47];
    /* 0x68 */ char *pvars;
} S;

/* localdecomp:start func_L01_003500C0 */
/* Does nothing. */
void moby_empty_update_8(void) {

}
/* localdecomp:end func_L01_003500C0 */

/* localdecomp:start func_L01_003500C8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ f32 f[4];
} F4_3500C8;
typedef struct {
    /* 0x00 */ f32 f[2];
} F2_3500C8;
typedef struct {
    /* 0x00 */ u8 unk_00[0x31];
    /* 0x31 */ u8 unk_31;
} M31;
typedef struct {
    /* 0x00 */ f32 fade;
    /* 0x04 */ s32 color;
    /* 0x08 */ struct Moby *target;
    /* 0x0C */ u8 no_particles;
    /* 0x0D */ u8 fade_out;
    /* 0x0E */ s8 unk_0E;
    /* 0x0F */ u8 unk_0F;
} MobyFadeEffectUpdateMobyFadeEffectVars;
extern F4_3500C8 fade_burst_colors;
extern F2_3500C8 fade_burst_sizes[];
extern F2_3500C8 fade_burst_radii[];
extern F4_3500C8 fade_burst_rise_speeds;
extern s32 rand_below(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 particle_spawn_drift(void *, void *, s32, s32, f32, s32, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_set_colour_packed(void *, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 approach_float(f32 *, f32, f32);
extern void moby_remove(struct Moby *);

/* Update of an effect that fades another moby in, or out when its mode byte is set. At the start
   it gives that moby its class's collision and can burst 30 drifting particles around it; when
   the fade ends it removes itself, after hiding the moby if it faded out. */
void moby_fade_effect_update(struct Moby *moby) {
    F4_3500C8 colors;
    F2_3500C8 sizes;
    F2_3500C8 radii;
    F4_3500C8 rise_speeds;
    vu0_v4 position;
    vu0_v4 velocity;
    MobyFadeEffectUpdateMobyFadeEffectVars *pvars;
    f32 f20;
    f32 height;
    s32 color;
    s32 i;
    s32 idx;
    s32 o4;
    s32 o8;
    s32 j4;

    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        f20 = 0.1f;
        moby_play_sound(rand_below(2), 0, moby);
        pvars->target->mode_flags &= ~0x41;
        pvars->target->mode_flags |= ((struct MobyFadeEffectRecord *)pvars->target->pclass)->unk_44 & 0x1000;
        pvars->target->collision = ((struct MobyFadeEffectRecord *)pvars->target->pclass)->collision;
        pvars->target->mode_flags |= 0x100;
        vec_set_length(pvars->target->matrix, pvars->target->matrix, f20);
        vec_set_length((u8 *)pvars->target + 0xD0, (u8 *)pvars->target + 0xD0, f20);
        colors = fade_burst_colors;
        sizes = fade_burst_sizes[0];
        radii = fade_burst_radii[0];
        rise_speeds = fade_burst_rise_speeds;
        if (pvars->fade_out != 0) {
            pvars->fade = 1.0f;
        } else {
            *(s32 *)&pvars->fade = 0;
        }
        if (pvars->no_particles == 0) {
            for (i = 0; i < 30; i++) {
                idx = i & 1;
                o4 = idx * 4;
                o8 = idx * 8;
                vec_random_direction_length(&position, 0.0f, *(f32 *)((u8 *)&radii + o4) * (f32)pvars->unk_0E);
                vec_add_ab(&position, &position, &pvars->target->position);
                height = rand_range(0.0f, (f32)pvars->unk_0E + (f32)pvars->unk_0E);
                position.z = position.z + height;
                j4 = (idx * 2 + 1) * 4;
                color = colour_lerp(*(s32 *)((u8 *)&colors + o8), *(s32 *)((u8 *)&colors + j4), rand_range(0.0f, 1.0f));
                f20 = *(f32 *)((u8 *)&sizes + o4);
                f20 = f20 * (f32)pvars->unk_0E;
                qzero(&velocity);
                velocity.z = rand_range(*(f32 *)((u8 *)&rise_speeds + o8), *(f32 *)((u8 *)&rise_speeds + j4)) * (f32)pvars->unk_0E * 0.020000001f;
                particle_spawn_drift(&position, &velocity, color, 0x3C, f20, rand_below(0xFF) & 0xFF, 0, pvars->unk_0F, 0);
            }
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        pvars->target->opacity = (s32)(pvars->fade * 127.0f);
        moby_set_colour_packed(pvars->target, colour_lerp(0xF0FF2000, pvars->color, pvars->fade));
        mat3_from_euler_vu0(pvars->target->matrix, &pvars->target->rotation);
        vec_set_length(pvars->target->matrix, pvars->target->matrix, pvars->fade);
        vec_set_length((u8 *)pvars->target + 0xD0, (u8 *)pvars->target + 0xD0, pvars->fade);
        if (pvars->fade_out == 0) {
            approach_float(&pvars->fade, 1.0f, 0.040000003f);
            if (pvars->fade == 1.0f) {
                pvars->target->mode_flags &= ~0x100;
                pvars->target->mode_flags &= ~2;
                moby_set_colour_packed(pvars->target, pvars->color);
                moby_remove(moby);
            }
        } else {
            approach_float(&pvars->fade, 0.0f, 0.10000001f);
            if (pvars->fade == 0.0f) {
                pvars->target->mode_flags &= ~0x100;
                pvars->target->mode_flags &= ~2;
                moby_set_colour_packed(pvars->target, pvars->color);
                pvars->target->mode_flags |= 1;
                ((M31 *)pvars->target)->unk_31 = 0;
                moby_remove(moby);
            }
        }
        break;
    }
}
/* localdecomp:end func_L01_003500C8 */

/* localdecomp:start func_L01_00350590 */
typedef struct {
    u8 pad0[0x24];
    s32 unk_24;
    u8 pad28[4];
    s32 unk_2C;
} Sm_00350590;
extern void fade_object_setup(struct Moby *);
__asm__(".extern D_L01_001DD49C, 4");
extern void *D_L01_001DD49C;
__asm__(".extern D_L01_001D6694, 4");
extern s32 game_mode_current;
__asm__(".extern D_L01_001DD4A8, 4");
extern s32 D_L01_001DD4A8;
__asm__(".extern D_L01_001DD4AC, 4");
extern s32 D_L01_001DD4AC;
extern struct Pad *hero_pad;
extern struct Hero hero;

typedef struct {
    /* 0x000 */ u8 pad_00[0x24];
    /* 0x024 */ int unk_24;
    /* 0x028 */ u8 pad_28[0x5AC];
    /* 0x5D4 */ f32 unk_5D4;
} MobyFadeEffectUpdatePvars;


/* Initializes the moby on its first frame. While the object at D_L01_001DD49C exists and
   `game_mode_current` is clear, a new press of the hero's button mask (not R1, hero not busy,
   D_L01_001DD4A8 neither 1 nor 2) plays the moby's sound 3, sets D_L01_001DD4A8 to 1 and starts
   a count of 0x25 in D_L01_001DD4AC and in pvars +0x24. */
void fade_object_button_update(struct Moby *moby) {
    Sm_00350590 *pvars;
    s32 pressed;

    pvars = moby->pvar;
    fade_object_setup((S *)moby);
    if (D_L01_001DD49C != 0) {
        if (game_mode_current == 0) {
            pressed = hero_pad->pressed;
            if ((pressed & hero.item_slots[0].fire_button) != 0) {
                if (D_L01_001DD4A8 != 1) {
                    if (D_L01_001DD4A8 != 2) {
                        if (hero.no_firing == 0) {
                            if ((pressed & 8) == 0) {
                                pvars->unk_2C = 0;
                                moby_play_sound(3, 0, moby);
                                D_L01_001DD4A8 = 1;
                                D_L01_001DD4AC = 0x25;
                                pvars->unk_24 = 0x25;
                            }
                        }
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00350590 */

LINKER_REMNANT("asm/levels", func_L01_00350650);

/* localdecomp:start func_L01_00350658 */
/* On a moby's first frame, moves it from state 0 to 1 and clears pvars +0x24. */
void fade_object_setup(struct Moby *moby)
{
    MobyFadeEffectUpdatePvars *pvars = moby->pvar;
    if (moby->state == 0) {
        moby->state = 1;
        pvars->unk_24 = 0;
    }
}
/* localdecomp:end func_L01_00350658 */

LINKER_REMNANT("asm/levels", func_L01_00350678);

/* localdecomp:start func_L01_00350688 */
__asm__(".extern D_L01_001DD49C, 4");
extern f32 D_L01_001E1A10[] __attribute__((section(".sdata")));

/* Clears the pointer D_L01_001DD49C and the four floats at D_L01_001E1A10. */
void fade_object_globals_clear(void) {
    f32 zero = 0.0f;
    D_L01_001DD49C = 0;
    D_L01_001E1A10[3] = zero;
    D_L01_001E1A10[2] = zero;
    D_L01_001E1A10[1] = zero;
    D_L01_001E1A10[0] = zero;
}
/* localdecomp:end func_L01_00350688 */

/* localdecomp:start func_L01_003506B8 */
__asm__(".extern D_L01_001DD49C, 4");
extern void moby_remove_forward(void *p);

/* Removes the moby at D_L01_001DD49C through `moby_remove_forward` and clears the pointer. */
void fade_object_remove(void) {
    moby_remove_forward(D_L01_001DD49C);
    D_L01_001DD49C = 0;
}
/* localdecomp:end func_L01_003506B8 */

/* localdecomp:start func_L01_003506E0 */
__asm__(".extern D_L01_001DD570, 4");
__asm__(".extern D_L01_001DD578, 4");
__asm__(".extern D_L01_001DD598, 4");
extern s32 D_L01_001DD570;
extern s32 D_L01_001DD578;
extern s32 D_L01_001DD598;

/*
 * Ps2EeAs only uses $gp for these if it knows they are small before the use. Returns one of three
 * data blocks by selector (0 to 2) and writes its length in bytes (4, 0x1C or 0xC) to size.
 * Returns 0 and leaves size alone for any other selector.
 */
void *fade_object_class_data_get(s32 a0, s32 selector, s32 *size) {
    switch (selector) {
    case 0:
        *size = 4;
        return &D_L01_001DD570;
    case 1:
        *size = 0x1C;
        return &D_L01_001DD578;
    case 2:
        *size = 0xC;
        return &D_L01_001DD598;
    default:
        return 0;
    }
}
/* localdecomp:end func_L01_003506E0 */

/* localdecomp:start func_L01_00350750 */
#include "vu0.h"

extern struct Hero hero_00350750;
extern u8 progress_flags[];
extern u8 annihilation_alt_scale_flag[];
extern u8 D_0014275C[];
extern s32 level_current;
extern s32 game_mode_current_00350750;
extern u8 zero_vector[8];
extern u8 camera_position[];
extern u8 *moby_array;
extern struct Moby *coll_hit_moby[];
extern f32 challenge_health_scales[];
extern f32 challenge_damage_scales[];
extern f32 challenge_health_scale_alt;
extern f32 challenge_damage_scale_alt;
extern s32 D_L01_001DD5A4;
__asm__(".extern D_L01_001DD5A4, 4");
extern f32 tyhrranoid_leap_grow_rate;
__asm__(".extern D_L01_001DD4C4, 4");
extern f32 tyhrranoid_warp_fall_speed_limit;
__asm__(".extern D_L01_001DD4CC, 4");
extern f32 tyhrranoid_warp_fall_acceleration;
__asm__(".extern D_L01_001DD4D0, 4");
extern f32 D_L01_001DD4D4;
__asm__(".extern D_L01_001DD4D4, 4");
extern s32 D_L01_001DD4D8;
__asm__(".extern D_L01_001DD4D8, 4");
extern void tyhrranoid_one_eyed_death_callback_00350750(s32);

extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 timer_tick_00350750(void *);
extern s32 timer_tick_short_00350750(void *);
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_remove_00350750(struct Moby *);
extern void moby_joint_matrix(struct Moby *, s32, void *);
extern void moby_anim_blend_00350750(struct Moby *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void approach_eased(void *, f32, f32, f32, f32, void *);
extern void moby_update_bounds_00350750(struct Moby *);
extern void death_list_add_00350750(struct Moby *, s32, void *);
extern s32 tyhrranoid_one_eyed_perceive_00350750(struct Moby *);
extern void tyhrranoid_one_eyed_killed_00350750(struct Moby *);
extern void tyhrranoid_one_eyed_end_frame_00350750(struct Moby *);
extern void tyhrranoid_one_eyed_remove_00350750(struct Moby *, s32);
extern void tyhrranoid_one_eyed_leap_00350750(struct Moby *, void *, f32);
extern s32 tyhrranoid_sees_guise_00350750(struct Moby *, void *);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern void teleport_fade_start(struct Moby *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 challenge_mode_active(void);
extern f32 moby_anim_frame_number(struct Moby *);
extern f32 rand_range_signed(f32, f32);
extern void moby_set_state_00350750(struct Moby *, s32, s32);
extern s32 moby_class_change(struct Moby *, s32, s32);
extern s32 ball_damage_pushed(struct Moby *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void ball_damage_pushed_at_joint(struct Moby *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void damage_queue_add(struct Moby *, struct Moby *, s32, void *, void *, f32);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern void initialize_moby_transform_history(struct Moby *, void *);
extern void moby_trail_add(void *, s32, s32, f32);
extern void update_moby_transform_history(void *, s32);
extern void clear_moby_transform_history(void *);
extern s32 enemy_knockback_update(struct Moby *, void *);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_substate_entered(struct Moby *);
extern void moby_set_triggered_00350750(struct Moby *, s32);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void nav_goal_update(struct Moby *, void *, s32, s32);
extern void nav_goal_set_moby(struct Moby *, void *, void *);
extern void nav_goal_set_point(struct Moby *, void *, void *);
extern u8 *path_node_nearest(struct Moby *, void *, s32, void *);
extern u8 *path_node_next(struct Moby *, void *, void *, void *, void *);
extern void walker_step_facing_point(struct Moby *, void *);
extern void walker_step(void *, void *, f32);
extern s32 walker_step_in_place(struct Moby *);
extern s32 walker_step_in_place_yaw(struct Moby *, f32);
extern s32 walker_move_by(struct Moby *, void *);
extern void walker_set_params_00350750(struct Moby *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(struct Moby *, s32);
extern void moby_sounds_stop_00350750(struct Moby *, s32);
extern void level_l01_sound_play(s32, s32, struct Moby *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} MobyFadeEffectUpdateData;


/* Per-frame update of the One-Eyed Tyhrranoid (class 0x16BD): handles removal, hiding, its
   changes of class and damage, then runs its behavior and state switches (wander, follow,
   attack, leap, death). pvars +0x3A0 counts frames on which it barely moved. */
void tyhrranoid_one_eyed_update(struct Moby *moby) {
    vu0_v4 previous_position, s20, s30, s40, s50, s60, s70, s80;
    struct TyhrranoidOneEyedVars *pvars;

    pvars = moby->pvar;
    if (pvars->unk_5D8 != 0 && (progress_flags[moby->mission + level_current * 0x10] & 0x80) && moby->in_view == 0) {
        moby_remove_00350750(moby);
        return;
    }
    if (pvars->area_index2 != -1 && moby->behavior != 7 && moby->state != 0) {
        if (point_in_shape_group(camera_position, pvars->area_index2) == 0) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop_00350750(moby, 1);
            return;
        } else {
            struct MobyClass *class_data = moby->pclass;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= class_data->mode_flags & 0x1000;
            moby->collision = class_data->collision;
        }
    }
    if ((D_L01_001DD5A4 != 0 || D_0014275C[0] != 0) && pvars->unk_5E0 == 0) {
        if (moby_class_change(moby, 0x1BA0, 0x16BD) != 0) {
            if (level_current == 0x10 || level_current == 4 || level_current == 9) {
                pvars->damage.max_health = 6;
                pvars->damage.damage = 0x19;
                if (challenge_mode_active() != 0) {
                    ((TwoEyedMobyView *)pvars)->h[0x34 / 2] = (f32)pvars->damage.max_health * (level_current == 7 && annihilation_alt_scale_flag[0] != 0 ? challenge_health_scale_alt : challenge_health_scales[level_current]);
                    pvars->damage.damage = (f32)pvars->damage.damage * (level_current == 7 && annihilation_alt_scale_flag[0] != 0 ? challenge_damage_scale_alt : challenge_damage_scales[level_current]);
                }
                pvars->damage.damage2 = pvars->damage.damage;
                pvars->damage.damage3 = pvars->damage.damage;
                pvars->damage.health = pvars->damage.max_health;
            }
            moby->oclass = 0x16BD;
            pvars->unk_5E0 = 1;
            moby->mode_flags |= 0x1000;
            moby->pclass->kind = 5;
        }
    } else if ((level_current == 0xD || level_current == 0x10 || level_current == 0x1D || level_current == 0xC)
               && pvars->unk_5EC == 0 && D_0014275C[0] == 0) {
        pvars->unk_5EC = 1;
        moby_class_change(moby, 0x1ED8, 0x16BD);
        moby->oclass = 0x16BD;
        moby->mode_flags |= 0x1000;
        moby->pclass->kind = 5;
    }
    if (moby->behavior != 4 && pvars->damage.health <= 0.0f) {
        moby->collision = moby->pclass->collision;
        moby_update_bounds_00350750(moby);
        *(vu0_q *)&previous_position = *(vu0_q *)zero_vector;
        damage_queue_add(moby, moby, 0x10000, &*(vu0_q *)&moby->position, zero_vector, 100.0f);
    }
    if (moby->state != 0x13) {
        moby->scale = moby->pclass->scale * pvars->unk_5D4;
    }
    if (tyhrranoid_one_eyed_perceive_00350750(moby) != 0) {
        tyhrranoid_one_eyed_remove_00350750(moby, 1);
        return;
    }
    *(vu0_q *)&previous_position = *(vu0_q *)&moby->position;
    if (pvars->target_info.valid == 1 && ((struct Moby *)pvars->target_info.target)->oclass == 0x173B) {
        pvars->target_info.valid = 0;
    }
    if (game_mode_current_00350750 == 2) {
        if ((*(u8 *)&moby->mode_flags ^ 1) & 1) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop_00350750(moby, 1);
            pvars->unk_5E8 = 1;
        }
        return;
    }
    if (pvars->unk_5E8 != 0) {
        struct MobyClass *class_data = moby->pclass;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= class_data->mode_flags & 0x1000;
        moby->collision = class_data->collision;
        pvars->unk_5E8 = 0;
    }

    switch (moby->behavior) {
    case 0: {
        struct Moby *linked_moby = moby_array + (pvars->moby_index << 8);
        if (pvars->unk_346 == 0 && pvars->unk_2E8 != 0) {
            moby->collision = moby->pclass->collision;
            tyhrranoid_one_eyed_leap_00350750(moby, &*(vu0_q *)&moby->position, pvars->unk_350);
        } else if (moby_is_triggered(linked_moby) != 0) {
            moby_set_state_00350750(moby, 4, 1);
            if (moby->cur_seq != 3) {
                moby_anim_blend_00350750(moby, 3, rand_int(0, 0xA), 0);
            }
        }
        break;
    }
    case 1: {
        s32 found;

        if (moby_substate_entered(moby) != 0 && pvars->react_delay == 0) {
            pvars->react_delay = (rand_int(0, 0x28) * 5 + 2) / 6;
        }
        found = 0;
        if (pvars->moby_index2 == -1) {
            found = 1;
        } else {
            struct Moby *linked_moby = moby_array + (pvars->moby_index2 << 8);
            struct DamageRecord *q = moby_damage_record(linked_moby);
            if (linked_moby == 0 || linked_moby->state == 0xFE) {
                found = 1;
            } else if (linked_moby->state == 0xFD) {
                found = 1;
            } else if (q != 0 && q->health <= 0.0f) {
                found = 1;
            }
        }
        if (pvars->target_info.valid == 1 && timer_tick_short_00350750(&pvars->react_delay) != 0 && found) {
            if (moby->cur_seq != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 8);
            }
            moby_set_state_00350750(moby, 8, 3);
            if (pvars->path_index != -1) {
                moby_set_state_00350750(moby, 6, -1);
            }
        } else if (pvars->unk_2E8 != 0 && timer_tick_short_00350750(&pvars->react_delay) != 0) {
            moby_set_state_00350750(moby, moby->state, 2);
            pvars->unk_2E8 = 0;
            if (pvars->timer_2E0 < 0xFA) {
                pvars->timer_2E0 = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        if (tyhrranoid_sees_guise_00350750(moby, pvars->target_info.target) != 0) {
            moby_set_state_00350750(moby, 0x15, 8);
        }
        break;
    }
    case 2:
        if (pvars->target_info.valid == 1) {
            if (moby->cur_seq != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 8);
            }
            moby_set_state_00350750(moby, 8, 3);
        } else if (pvars->timer_2E0 == 0) {
            moby_set_state_00350750(moby, moby->state, 1);
        }
        if (tyhrranoid_sees_guise_00350750(moby, pvars->target_info.target) != 0) {
            moby_set_state_00350750(moby, 0x15, 8);
        }
        break;
    case 3:
        if (pvars->target_info.valid != 1 && moby_substate_entered(moby) == 0 && rand_below(0x1E) == 0) {
            moby_set_state_00350750(moby, 4, 2);
            if (moby->cur_seq != 3) {
                moby_anim_blend_00350750(moby, 3, rand_below(3), (rand_int(8, 0xC) * 5 + 2) / 6);
            }
            pvars->timer_2E0 = (rand_int(0x30C, 0x384) * 5 + 2) / 6;
        }
        break;
    case 4: {
        s32 r = enemy_knockback_update(moby, &pvars->unk_124[60]);
        if (r & 1) {
            tyhrranoid_one_eyed_killed_00350750(moby);
            death_list_add_00350750(moby, 0, tyhrranoid_one_eyed_death_callback_00350750);
            return;
        }
        if (r & 2) {
            if (pvars->target_info.valid == 1) {
                if (moby->cur_seq != 4) {
                    moby_anim_blend_00350750(moby, 4, 0, 8);
                }
                moby_set_state_00350750(moby, 8, 3);
            } else {
                if (moby->cur_seq != 0) {
                    moby_anim_blend_00350750(moby, 0, 0, 8);
                }
                moby_set_state_00350750(moby, 7, 2);
                pvars->timer_2E0 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 7:
        if (pvars->unk_346 != 0
            && ((pvars->moby_index != -1 && moby_is_triggered(moby_array + (pvars->moby_index << 8)) != 0 && timer_tick_short_00350750(&pvars->react_delay) != 0)
                || (pvars->target_info.valid == 1 && timer_tick_short_00350750(&pvars->react_delay) != 0))) {
            struct MobyClass *class_data;
            if (moby->cur_seq != 0) {
                moby_anim_blend_00350750(moby, 0, rand_int(0, 0xA), 0);
            }
            moby_set_triggered_00350750(moby, 1);
            moby->position.z = raycast_down_height_front(&*(vu0_q *)&moby->position, 0, 0, 0.5f);
            if (moby->behavior == 9) {
                moby_set_state_00350750(moby, 0x18, -1);
            } else {
                moby_set_state_00350750(moby, 2, 1);
            }
            class_data = moby->pclass;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= class_data->mode_flags & 0x1000;
            moby->collision = class_data->collision;
            moby->in_view = 0;
            moby->mode_flags |= 1;
            teleport_fade_start(moby, &*(vu0_q *)&moby->position, &*(u8 *)&moby->rotation.x, 0, 2, 3, 0x25, 0x25, 0x80FF40, 0x108F10);
        }
        break;
    case 8:
        if (pvars->target_info.valid == 1) {
            moby_set_state_00350750(moby, 2, 1);
        }
        break;
    }

    switch (moby->state) {
    case 1:
        break;
    case 2:
        walker_step_in_place_yaw(moby, moby->rotation.z);
        if ((moby->anim_flags & 2) && pvars->unk_340 == 0) {
            moby_set_state_00350750(moby, 4, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend_00350750(moby, 3, 0, 8);
            }
        }
        break;
    case 3:
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 8);
            }
            moby_set_state_00350750(moby, 8, 3);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            f32 a = rand_angle();
            f32 r = rand_range(2.0f, 6.0f);
            qzero(&*(u8 *)&pvars->wander_point);
            pvars->wander_point.x = fast_cos(a) * r;
            pvars->wander_point.y = fast_sin(a) * r;
            vec_add_ab(&*(u8 *)&pvars->wander_point, &*(u8 *)&pvars->wander_point, &*(u8 *)&pvars->position2);
            if (pvars->area_index != -1 && point_in_shape_group(&*(u8 *)&pvars->wander_point, pvars->area_index) == 0) {
                *(vu0_q *)&pvars->wander_point = *(vu0_q *)&pvars->position2;
            }
            pvars->unk_330 = rand_int(0x12C, 0x212);
            walker_set_params_00350750(moby, 0.00219999999f, 0.0300000012f, 0.00181514258f, 0.125663713f);
        }
        walker_step(moby, &*(u8 *)&pvars->wander_point, moby->rotation.z);
        angle_approach(&moby->rotation.z, fast_atan2(pvars->wander_point.x - moby->position.x, pvars->wander_point.y - moby->position.y),
                          0.00181514258f, 0.00181514258f, 0.0349065885f, &pvars->unk_30C[0], 0);
        if (vec_distance_xy(&*(vu0_q *)&moby->position, &*(u8 *)&pvars->wander_point) < 0.75f) {
            f32 a = rand_angle();
            f32 r = rand_range(2.0f, 6.0f);
            qzero(&*(u8 *)&pvars->wander_point);
            pvars->wander_point.x = fast_cos(a) * r;
            pvars->wander_point.y = fast_sin(a) * r;
            vec_add_ab(&*(u8 *)&pvars->wander_point, &*(u8 *)&pvars->wander_point, &*(u8 *)&pvars->position2);
            if (pvars->area_index != -1 && point_in_shape_group(&*(u8 *)&pvars->wander_point, pvars->area_index) == 0) {
                *(vu0_q *)&pvars->wander_point = *(vu0_q *)&pvars->position2;
            }
        }
        if (timer_tick_00350750(&*(u8 *)&pvars->unk_330) != 0) {
            if (moby->cur_seq != rand_below(2) + 1) {
                moby_anim_blend_00350750(moby, rand_below(2) + 1, 0, 8);
            }
            moby_set_state_00350750(moby, 2, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            f32 a = angle_add(moby->rotation.z, rand_range_signed(60.0f, 80.0f) * 0.0174532924f);
            f32 r = rand_range(3.0f, 4.0f);
            qzero(&*(u8 *)&pvars->position);
            pvars->position.x = fast_cos(a) * r;
            pvars->position.y = fast_sin(a) * r;
            vec_add_ab(&*(u8 *)&pvars->position, &*(vu0_q *)&moby->position, &*(u8 *)&pvars->position);
            walker_set_params_00350750(moby, 0.00219999999f, 0.0300000012f, 0.00181514258f, 0.125663713f);
        }
        walker_step(moby, &*(u8 *)&pvars->position, moby->rotation.z);
        angle_approach(&moby->rotation.z, fast_atan2(pvars->position.x - moby->position.x, pvars->position.y - moby->position.y),
                          0.00181514258f, 0.00181514258f, 0.0349065885f, &pvars->unk_30C[0], 0);
        if (vec_distance_xy(&*(vu0_q *)&moby->position, &*(u8 *)&pvars->position) < 0.75f) {
            f32 a = angle_add(moby->rotation.z, rand_range_signed(60.0f, 80.0f) * 0.0174532924f);
            f32 r = rand_range(3.0f, 4.0f);
            qzero(&*(u8 *)&pvars->position);
            pvars->position.x = fast_cos(a) * r;
            pvars->position.y = fast_sin(a) * r;
            vec_add_ab(&*(u8 *)&pvars->position, &*(vu0_q *)&moby->position, &*(u8 *)&pvars->position);
        }
        if (pvars->target_info.valid == 1
            && (angle_between(moby->rotation.z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 1.91986215f
                || hero_00350750.speed_own_b > 0.0300000012f)) {
            if (moby->cur_seq != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 5);
            }
            moby_set_state_00350750(moby, 8, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            walker_set_params_00350750(moby, 0.00480000023f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        walker_set_params_00350750(moby, 0.00480000023f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        if (walker_follow_path_by_index(moby, pvars->path_index) != 0 || vec_distance_xy(&*(vu0_q *)&moby->position, &*(u8 *)&pvars->target_info.position.x) < 6.0f) {
            moby_set_state_00350750(moby, 8, -1);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_308 = rand_range_signed(0.0f, 15.0f) * 0.0174532924f;
            nav_goal_set_moby(moby, pvars->target_info.target, &pvars->unk_354[12]);
            walker_set_params_00350750(moby, 0.00480000023f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        if (pvars->target_info.target != pvars->unk_3B0) {
            nav_goal_set_moby(moby, pvars->target_info.target, &pvars->unk_354[12]);
        }
        nav_goal_update(moby, &pvars->unk_354[12], 0, 0);
        walker_step_facing_point(moby, &pvars->unk_354[12]);
        if (pvars->walker_speed < pvars->max_speed * 0.8f) {
            pvars->unk_3A0++;
        }
        *(vu0_q *)&s20 = *(vu0_q *)&moby->position;
        s20.z += 0.600000024f;
        if (hero_00350750.state_type != 0x12 && vec_distance_xy(&*(vu0_q *)&moby->position, &*(u8 *)&pvars->target_info.position.x) < 1.0f
            && angle_between(moby->rotation.z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.436332315f) {
            moby_set_state_00350750(moby, 0xA, -1);
            if (moby->cur_seq != 0xC) {
                moby_anim_blend_00350750(moby, 0xC, 0, 8);
            }
        }
        if (coll_sphere_push(&s20, 1, moby, 0.600000024f) != 0 && coll_hit_moby[0] != 0
            && coll_hit_moby[0] == (struct Moby *)pvars->target_info.target && (u8 *)coll_hit_moby[0] != (u8 *)hero_00350750.body_moby) {
            moby_set_state_00350750(moby, 0xA, -1);
            if (moby->cur_seq != 0xC) {
                moby_anim_blend_00350750(moby, 0xC, 0, 8);
            }
        }
        if (vec_distance_xy(&*(vu0_q *)&moby->position, &*(u8 *)&pvars->target_info.position.x) < 2.5f) {
            pvars->unk_308 = 0.0f;
        }
        if (fabs_asm(moby->position.z - pvars->target_info.position.z) > 4.0f && hero_00350750.ground_frames != 0 && pvars->unk_478 != 0) {
            if (moby->cur_seq != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 8);
            }
            moby_set_state_00350750(moby, 0xF, -1);
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            MobyFadeEffectUpdateData *n;
            pvars->unk_474 = 0;
            pvars->unk_470 = 0;
            n = path_node_nearest(moby, &pvars->unk_3F0[32], pvars->path_slot, &pvars->unk_3F0[80]);
            pvars->path_node = n;
            *(vu0_q *)&s20 = n->unk_10;
            nav_goal_set_point(moby, &s20, &pvars->unk_354[12]);
            walker_set_params_00350750(moby, 0.00480000023f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        if (pvars->unk_474 == 0) {
            nav_goal_update(moby, &pvars->unk_354[12], 0, 0);
            walker_step_facing_point(moby, &pvars->unk_354[12]);
        } else {
            if (pvars->unk_3A0 >= 9) {
                moby_set_state_00350750(moby, 8, -1);
                if (moby->cur_seq != 4) {
                    moby_anim_blend_00350750(moby, 4, 0, 8);
                }
            }
            walker_step_facing_point(moby, pvars->path_node + 0x10);
        }
        if (vec_distance_xy(&*(vu0_q *)&moby->position, pvars->path_node + 0x10) <= 1.5f) {
            pvars->unk_474 = 1;
            *(vu0_q *)&s20 = *(vu0_q *)&pvars->target_info.position.x;
            pvars->path_node = path_node_next(moby, pvars->path_node, &pvars->unk_3F0[80], &*(u8 *)&pvars->unk_470, &s20);
            if (pvars->path_node == 0) {
                moby_set_state_00350750(moby, 8, -1);
                if (moby->cur_seq != 4) {
                    moby_anim_blend_00350750(moby, 4, 0, 8);
                }
            }
        }
        break;
    case 10: {
        f32 t = moby_anim_frame_number(moby);
        if (t > 6.0f && t < 10.0f && moby->prev_seq == 0xC) {
            *(vu0_q *)&s20 = *(vu0_q *)&moby->position;
            if (pvars->damage.infected != 0) {
                ball_damage_pushed_at_joint(moby, 0.5f, (f32)pvars->damage.damage, 0.75f, 1, 0x10000, 0, 1, 0);
            } else {
                ball_damage_pushed_at_joint(moby, 0.5f, (f32)pvars->damage.damage, 0.75f, 1, 1, 0, 1, 0);
            }
        }
        if (moby->anim_flags & 2) {
            moby_set_state_00350750(moby, 0xC, -1);
            if (moby->cur_seq != 6) {
                moby_anim_blend_00350750(moby, 6, 1, 3);
            }
        }
        break;
    }
    case 12:
        if (moby_state_entered(moby) != 0) {
            pvars->position.z = moby->position.z;
        }
        if (moby->prev_seq == 6) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 2.0f && t < 18.0f) {
                vec_set_length(&s40, &*(u8 *)&moby->matrix[0].x, -0.0843750015f);
                vec_add_ba(&s20, &*(vu0_q *)&moby->position, &s40);
            }
            if (t > 2.0f && t < 12.0f) {
                approach_eased(&s20.z, pvars->position.z + 1.0f, 0.1f, 0.2f, 0.1f, &*(u8 *)&pvars->z_speed);
            }
            if (t == 12.0f) {
                pvars->z_speed = 0.0f;
            }
            if (t > 12.0f && t < 18.0f) {
                approach_eased(&s20.z, raycast_down_height_front(&*(vu0_q *)&moby->position, 0, 0, 0.5f), 0.027777778f, 0.333333343f, 0.25f, &*(u8 *)&pvars->z_speed);
            }
            if (t > 2.0f && t < 18.0f) {
                vec_sub_ab(&s30, &s20, &*(vu0_q *)&moby->position);
                walker_move_by(moby, &s30);
            } else {
                walker_step_in_place_yaw(moby, moby->rotation.z);
            }
            if (moby->anim_flags & 2) {
                if (rand_below(0xA) == 0) {
                    if (moby->cur_seq != 9) {
                        moby_anim_blend_00350750(moby, 9, 0, 7);
                    }
                    moby_set_state_00350750(moby, 0xD, -1);
                } else {
                    moby_set_state_00350750(moby, 8, -1);
                    if (moby->cur_seq != 4) {
                        moby_anim_blend_00350750(moby, 4, 0, 5);
                    }
                }
            }
        }
        break;
    case 13:
        walker_step_in_place_yaw(moby, moby->rotation.z);
        if (moby->anim_flags & 2) {
            moby_set_state_00350750(moby, 8, -1);
            if (moby->cur_seq != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 5);
            }
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            pvars->react_delay = 0;
        }
        walker_step_in_place_yaw(moby, moby->rotation.z);
        if (moby->prev_seq == 1) {
            f32 a;
            moby_joint_matrix(moby, 0, &s50);
            a = fast_atan2(s70.x, s70.y);
            if (angle_between(a, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.436332315f) {
                pvars->react_delay = moby->state_time + 5;
            }
            if ((pvars->react_delay != 0 && moby->state_time == pvars->react_delay) || hero_00350750.speed_own_b > 0.040000003f) {
                if (moby->cur_seq != 4) {
                    moby_anim_blend_00350750(moby, 4, 0, 5);
                }
                moby_set_state_00350750(moby, 8, -1);
            }
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 2) {
                moby_anim_blend_00350750(moby, 2, 0, 5);
            }
            moby_set_state_00350750(moby, 0xE, -1);
        }
        /* falls through: no break in the original */
    case 14:
        if (moby_state_entered(moby) != 0) {
            pvars->react_delay = 0;
        }
        walker_step_in_place_yaw(moby, moby->rotation.z);
        if (moby->prev_seq == 2) {
            f32 a;
            moby_joint_matrix(moby, 0, &s20);
            a = fast_atan2(s40.x, s40.y);
            if (angle_between(a, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.436332315f) {
                pvars->react_delay = moby->state_time + 5;
            }
            if (pvars->target_info.valid == 1
                && ((pvars->react_delay != 0 && moby->state_time == pvars->react_delay) || hero_00350750.speed_own_b > 0.040000003f)) {
                if (moby->cur_seq != 4) {
                    moby_anim_blend_00350750(moby, 4, 0, 5);
                }
                moby_set_state_00350750(moby, 8, -1);
            }
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 3) {
                moby_anim_blend_00350750(moby, 3, 0, 3);
            }
            moby_set_state_00350750(moby, 5, -1);
        }
        break;
    case 21:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 0) {
            moby_anim_blend_00350750(moby, 0, 0, 8);
        }
        walker_step_in_place_yaw(moby, fast_atan2(((struct Moby *)pvars->target_info.target)->position.x - moby->position.x, ((struct Moby *)pvars->target_info.target)->position.y - moby->position.y));
        if (tyhrranoid_sees_guise_00350750(moby, pvars->target_info.target) == 0) {
            moby_set_state_00350750(moby, 0x16, -1);
        }
        break;
    case 22: {
        struct Moby *t;
        if (moby->cur_seq != 9) {
            moby_anim_blend_00350750(moby, 9, 0, 8);
        }
        t = (struct Moby *)pvars->target_info.target;
        walker_step_in_place_yaw(moby, fast_atan2(t->position.x - moby->position.x, t->position.y - moby->position.y));
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0) {
                moby_anim_blend_00350750(moby, 0, 0, 5);
            }
            moby_set_state_00350750(moby, 0x17, -1);
        }
        break;
    }
    case 23:
        moby_set_state_00350750(moby, 2, 1);
        break;
    case 19: {
        struct Moby *o;
        if (moby_state_entered(moby) != 0) {
            pvars->walker_flags |= 0x400;
        }
        if (pvars->leap_progress < 1.0f) {
            pvars->leap_progress += tyhrranoid_leap_grow_rate;
            if (pvars->leap_progress > 1.0f) {
                pvars->leap_progress = 1.0f;
            }
            moby->scale = moby->pclass->scale * pvars->leap_progress * pvars->unk_5D4;
        }
        pvars->unk_118 -= 0.00392000005f;
        pvars->unk_110 *= 0.988000035f;
        pvars->unk_114 *= 0.988000035f;
        if (pvars->unk_118 < -0.540000021f) {
            pvars->unk_118 = -0.540000021f;
        }
        if (pvars->unk_348 != 0) {
            ((struct Moby *)pvars->unk_348)->collision = 0;
        }
        walker_move_by(moby, &*(u8 *)&pvars->unk_110);
        if ((o = (struct Moby *)pvars->unk_348) != 0) {
            o->collision = o->pclass->collision;
        }
        if (moby->position.z - raycast_down_height_front(&*(vu0_q *)&moby->position, 0, 0, 0.5f) < 0.25f) {
            walker_step_in_place(moby);
            moby_set_state_00350750(moby, 0x14, -1);
        }
        break;
    }
    case 20:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 5) {
                moby_anim_blend_00350750(moby, 5, 0, 8);
            }
            pvars->walker_flags &= ~0x400;
        }
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            moby_set_state_00350750(moby, 8, 3);
            if (moby->cur_seq != 4) {
                moby_anim_blend_00350750(moby, 4, rand_int(0, 0xA), 0);
            }
        }
        break;
    case 24: {
        f32 t;
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 5);
            }
            pvars->z_speed = 0.0800000057f;
        }
        pvars->z_speed += tyhrranoid_warp_fall_acceleration;
        t = 1.0f - (pvars->z_speed + 0.0800000057f) / 0.160000011f;
        *(vu0_q *)&s30 = *(vu0_q *)&pvars->position;
        *(vu0_q *)&s40 = *(vu0_q *)&pvars->wander_point;
        math_lerp_vec4(&s20, &s30, &s40, t);
        s20.z = moby->position.z + pvars->z_speed;
        moby->rotation.y = t * 1.57079637f;
        vec_sub_ab(&s30, &s20, &*(vu0_q *)&moby->position);
        walker_move_by(moby, &s30);
        if (t >= 1.0f) {
            moby_set_state_00350750(moby, 0x19, -1);
        }
        break;
    }
    case 25:
        if (moby_state_entered(moby) != 0) {
            *(vu0_q *)&moby->position.x = *(vu0_q *)&pvars->wander_point;
            moby->rotation.y = 1.57079637f;
            if (rand_below(0xA) == 0) {
                if (moby->cur_seq != 9) {
                    moby_anim_blend_00350750(moby, 9, 0, 5);
                }
            } else if (moby->cur_seq != 0xB) {
                moby_anim_blend_00350750(moby, 0xB, 0, 5);
            }
            pvars->wander_point.z = raycast_down_height_front(&*(u8 *)&pvars->wander_point, 0, 0, 0.5f);
            initialize_moby_transform_history(moby, &pvars->transform_history[0]);
            moby_trail_add(&pvars->transform_history[0], 0x20, 1, D_L01_001DD4D4);
            moby_trail_add(&pvars->transform_history[0], 0x18, 2, D_L01_001DD4D4);
            moby_trail_add(&pvars->transform_history[0], 0x10, 3, D_L01_001DD4D4);
            moby_trail_add(&pvars->transform_history[0], 8, 4, D_L01_001DD4D4);
            if (level_current == 0xD) {
                level_l01_sound_play(0x13, 0, moby, 0);
            }
        }
        ((TwoEyedMobyView *)pvars)->f[0x300 / 4] += tyhrranoid_warp_fall_acceleration;
        if (pvars->z_speed < tyhrranoid_warp_fall_speed_limit) {
            pvars->z_speed = tyhrranoid_warp_fall_speed_limit;
        }
        qzero(&s20);
        s20.z = pvars->z_speed;
        walker_move_by(moby, &s20);
        update_moby_transform_history(&pvars->transform_history[0], D_L01_001DD4D8);
        s30.x = fast_cos(moby->rotation.z) * 0.5f;
        s30.y = fast_sin(moby->rotation.z) * 0.5f;
        s30.z = 0.0f;
        vec_add_ba(&s30, &s30, &*(vu0_q *)&moby->position);
        if (ball_damage_pushed(moby, 0.5f, &s30, 0x2000001, 1.0f, 1.0f, 0, 1, 0) != 0
            && (u8 *)coll_hit_moby[0] == (u8 *)hero_00350750.body_moby) {
            hero_00350750.unk_1DE = 0x32;
        }
        if (moby->position.z <= pvars->wander_point.z) {
            moby_set_state_00350750(moby, 0x1A, -1);
        }
        break;
    case 26:
        if (moby_state_entered(moby) != 0) {
            clear_moby_transform_history(&pvars->transform_history[0]);
            death_list_add_00350750(moby, 0, tyhrranoid_one_eyed_death_callback_00350750);
        }
        break;
    }
    vec_sub_ab(&s20, &previous_position, &*(vu0_q *)&moby->position);
    /* Count up when it moved less than half of pvars +0x98 (probably its top speed), down
       otherwise. */
    if (vec_length(&s20) < pvars->max_speed * 0.5f) {
        pvars->unk_3A0++;
    } else {
        pvars->unk_3A0--;
    }
    tyhrranoid_one_eyed_end_frame_00350750(moby);
}
/* localdecomp:end func_L01_00350750 */

/* localdecomp:start func_L01_00352950 */
extern void tyhrranoid_one_eyed_death_callback_00352950(s32 a);
extern void tyhrranoid_alert_group(struct Moby *o);
extern void tyhrranoid_one_eyed_killed(struct Moby *m);
extern s32 tyhrranoid_one_eyed_init(S_351E18m *m);
extern void moby_update_bounds(S_351E18m *m);
extern f32 vec_distance_squared(void *a, void *b);
extern void moby_ground_probe(S_351E18m *m);
extern void death_list_add(S_351E18m *m, s32 a, void *b);
extern void enemy_infection_update(S_351E18m *m, void *a, s32 b);
extern s32 enemy_take_hit_from_pvars(S_351E18m *m, s32 a, s32 b, s32 c);
extern void enemy_roster_add(S_351E18m *m, s32 a);
extern void enemy_find_target(S_351E18m *m, s32 a1, f32 f12, f32 f13, void *a2, s32 a3, s32 t0, s32 t1, f32 f14, s32 t2, s32 t3, s32 s0, s32 s8);
extern s32 frame_counter;
extern u8 camera_transform[];
/* Damage and awareness step run first in the One-Eyed Tyhrranoid's update. It initializes the
   moby, handles death, leaving the level bounds, infection and target search, and returns 1 when
   the rest of the update must be skipped. */
s32 tyhrranoid_one_eyed_perceive(S_351E18m *moby) {
    S_351E18v *pvars = moby->pvars;
    s32 i;
    s32 j;

    if (moby->unk_20 == 0 && tyhrranoid_one_eyed_init(moby) != 0) {
        return 1;
    }
    if (pvars->unk_30 > 0.0f) {
        for (i = 0; i < 8; i++) {
            if (pvars->unk_3F0[i] != 0) {
                pvars->unk_3F0[i]->unk_98 = pvars->unk_3F0[i]->unk_24->unk_10;
                moby_update_bounds(pvars->unk_3F0[i]);
            }
        }
    }
    if ((moby->unk_34 ^ 1) & 1) {
        if (moby->unk_31 != 0 && vec_distance_squared(camera_transform, &moby->unk_10) < 576.0f) {
            moby_ground_probe(moby);
            moby->unk_6F = 22;
        }
    }
    if (pvars->unk_3E == 2) {
        ((void (*)(S_351E18m *moby))tyhrranoid_one_eyed_killed)(moby);
        return 1;
    }
    if (moby->unk_18 <= 79.0f && pvars->unk_240 != 0 && level_current == 1) {
        ((void (*)(S_351E18m *moby))tyhrranoid_one_eyed_killed)(moby);
        death_list_add(moby, 0, ((void (*)(void))tyhrranoid_one_eyed_death_callback_00352950));
        return 1;
    }
    if (moby->unk_10 < 2.0f || moby->unk_10 > 1021.0f || moby->unk_14 < 2.0f || moby->unk_14 > 1021.0f || moby->unk_18 < 2.0f || moby->unk_18 > 1021.0f) {
        return 1;
    }
    enemy_infection_update(moby, &pvars->unk_30, 0);
    if (enemy_take_hit_from_pvars(moby, 0, 0, 0) != 0) {
        for (j = 0; j < 8; j++) {
            if (pvars->unk_3F0[j] != 0) {
                pvars->unk_3F0[j]->unk_98 = 0;
                moby_update_bounds(pvars->unk_3F0[j]);
            }
        }
        ((void (*)(S_351E18m *moby))tyhrranoid_alert_group)(moby);
    }
    if (pvars->unk_5E != 0) {
        ((void (*)(S_351E18m *moby))tyhrranoid_one_eyed_killed)(moby);
        return 1;
    }
    if (((*(unsigned long *)&moby->unk_30 & 0x104100000000UL) != 0x4100000000UL || moby->unk_98 != 0) && pvars->unk_30 > 0.0f && moby->unk_95 != 0) {
        if (pvars->unk_5F != 0) {
            enemy_roster_add(moby, 5);
        } else if (level_current != 9 || (u8)(moby->unk_95 - 3) < 2) {
            enemy_roster_add(moby, 3);
        }
    }
    if ((moby->unk_B2 + 8) % 8 != frame_counter % 8) {
        return 0;
    }
    if (pvars->unk_5F != 0) {
        if (moby->unk_95 == 1) {
            enemy_find_target(moby, pvars->zone, pvars->position, 10.0f, pvars->exclude_hero, 0, 0, 0, 1.0f, 3, 0, 0, 0);
        } else {
            enemy_find_target(moby, pvars->zone2, pvars->position2, 10.0f, pvars->exclude_hero, 0, 0, 0, 1.0f, 3, 0, 0, 0);
        }
    } else if (moby->unk_95 == 1 || (moby->unk_95 == 7 && (pvars->unk_340 & 0xFFFFFFFF00000000UL))) {
        if (pvars->unk_3E4 != 0) {
            enemy_find_target(moby, pvars->zone, pvars->position, 10.0f, pvars->exclude_hero, 0, 0, 0, 1.0f, 2, 0, 0, 0);
        } else {
            enemy_find_target(moby, pvars->zone, pvars->position, 10.0f, pvars->exclude_hero, 0, 0, 0, 1.0f, 1, pvars->unk_5E4 != 0, 0, 0);
        }
    } else {
        if (pvars->unk_3E4 != 0) {
            enemy_find_target(moby, pvars->zone2, pvars->position2, 10.0f, pvars->exclude_hero, 0, 0, 0, 1.0f, 2, 0, 0, 0);
        } else {
            enemy_find_target(moby, pvars->zone2, pvars->position2, 10.0f, pvars->exclude_hero, 0, 0, 0, 1.0f, 1, pvars->unk_5E4 != 0, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00352950 */

/* localdecomp:start func_L01_00352E60 */
extern void path_node_collect(struct Moby *, u8 *, s32, u8 *);
extern void walker_set_params(struct Moby *, f32, f32, f32, f32);
extern Class19E1Interface *class_vtable_get_kind0(s32, s32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern u8 *moby_array_end;


/* First-frame setup of the One-Eyed Tyhrranoid: random scale and health, up to eight
   nearby-class mobys (classes 0x1BAF, 0x1BBE, 0x1E8D) hidden and remembered, movement and attack
   settings, and the starting state. Always returns 0. */
s32 tyhrranoid_one_eyed_init(S_351E18m *m) {
    struct Moby *moby = (struct Moby *)m;
    struct TyhrranoidOneEyedVars *pvars = moby->pvar;
    TyhrranoidMoveSettings *state = (TyhrranoidMoveSettings *)pvars;
    struct Moby *other;
    s32 helper_count;
    s32 k;
    f32 a, b, r;
    Class19E1Interface *t;
    u8 **helpers;
    u8 *nav_block;
    u8 *path_slot;
    if (rand_below(2)) {
        moby->mode_flags |= 0x8000;
    }
    moby->update_dist = 0x40;
    helper_count = 0;
    nav_block = &pvars->unk_3F0[0x20];
    path_slot = &pvars->path_slot;
    r = rand_range(1.25f, 1.5f);
    helpers = (u8 **)pvars->unk_3F0;
    pvars->unk_5D4 = r;
    moby->scale = moby->pclass->scale * r;
    pvars->unk_5DC = 0x19;
    pvars->unk_5DE = 0;
    for (k = 7; k >= 0; k--) {
        helpers[k] = 0;
    }
    for (other = (struct Moby *)moby_array; (u8 *)other < moby_array_end; other++) {
        if (other->oclass == 0x1BAF || other->oclass == 0x1BBE || other->oclass == 0x1E8D) {
            helpers[helper_count] = (u8 *)other;
            other->collision = 0;
            other->mode_flags = (other->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop((u8 *)other, 1);
            helper_count++;
            if (helper_count >= 8) {
                break;
            }
        }
    }
    if (pvars->map_path_index != 0 && level_current == 1) {
        pvars->unk_478 = level_current;
    } else {
        pvars->unk_478 = 0;
    }
    pvars->path_slot = 0;
    path_node_collect(moby, nav_block, 12, path_slot);
    *(vu0_q *)&pvars->position = *(vu0_q *)&moby->position;
    *(vu0_q *)&pvars->position2 = *(vu0_q *)&moby->position;
    pvars->unk_308 = rand_range_signed(0.0f, 15.0f) * 0.01745329238474369f;
    pvars->state = 0x10;
    pvars->behavior = 4;
    pvars->probe_range = 0.5f;
    pvars->probe_offset = 0.5f;
    pvars->repel = 0.15f;
    pvars->no_flinch = 1;
    if (rand_below(2)) {
        pvars->death_sequence = 7;
        pvars->death_end_frame = 0x11;
        pvars->death_stop_frame = 0xB;
    } else {
        pvars->death_sequence = 8;
        pvars->death_end_frame = 0x13;
        pvars->death_stop_frame = 0xA;
    }
    state->unk_17C = 0.3f;
    state->unk_180 = 0.020000001415610313f;
    state->unk_184 = 0.010000000707805157f;
    state->unk_188 = 0.014000000432133675f;
    state->unk_18C = 0.000800000037997961f;
    state->unk_1DA = 4;
    state->unk_1DB = 0xFF;
    state->unk_1D8 = 0;
    state->unk_1D9 = 0;
    state->unk_1A9 = 1;
    state->unk_1A0 = m->unk_18 - 10.0f;
    if (level_current == 12) {
        state->unk_1AA = 0x280B;
    }
    b = 0.5f;
    a = 1.0f;
    pvars->step_up = b;
    pvars->step_down = a;
    pvars->walker_radius = 0.4f;
    pvars->clearance = 0.25f;
    pvars->max_slope = 1.3962633609771729f;
    pvars->turn_limit = 0.3490658402442932f;
    pvars->gravity = 0.002f;
    walker_set_params(moby, 0.004800000227987766f, 0.08000000566244125f, 0.005026548635214567f, 0.12566371262073517f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.health = a;
        pvars->damage.max_health = 1;
    }
    pvars->damage.aim_height = b;
    pvars->damage.team = 0;
    pvars->damage.hit_sound = 1;
    pvars->damage.life_state = 1;
    pvars->damage.swallowed = 0;
    pvars->damage.infected = 0;
    pvars->timer_2E0 = 0;
    pvars->timer_2E4 = 0;
    pvars->react_delay = 0;
    pvars->unk_2E8 = 0;
    pvars->unk_330 = 0;
    if (pvars->unk_47C != 0) {
        pvars->damage.suckable = 0;
        pvars->damage.riftable = 0;
    }
    if (pvars->unk_2DC < pvars->unk_2D4) {
        pvars->unk_2DC = pvars->unk_2D4 + pvars->unk_2D4;
    }
    if (pvars->map_path_index != 0) {
        moby->lod_dist = 0;
    }
    if (level_current == 1) {
        s32 h = (s16)moby->uid;
        if (h == 10) {
            moby->lod_dist = 0;
        } else if (h == 12 || h == 14 || h == 16 || h == 0x255 || h == 0x256) {
            moby->lod_dist = 0;
        }
    }
    if (pvars->map_path_index > 0) {
        t = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->map_path_index = -1;
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        pvars->unk_24E = 0x11;
        pvars->unk_24F = 5;
        t->unk_00(moby);
    } else if (pvars->unk_346 != 0 || pvars->unk_47C != 0) {
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby_set_state(moby, 0x12, 7);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
        pvars->react_delay = 0xF;
    } else if (pvars->unk_344 != 0) {
        moby_set_state(moby, 0x12, 7);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
    } else if (pvars->moby_index != -1) {
        moby_set_state(moby, 1, 0);
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, rand_int(0, 10), 0);
        }
    } else {
        moby_set_state(moby, 4, 1);
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, rand_int(0, 10), 0);
        }
        if (pvars->unk_340 != 0) {
            s32 x = rand_int(0, 7);
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, x << 1, 0);
            }
            moby_set_state(moby, 2, -1);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00352E60 */

/* localdecomp:start func_L01_003534C0 */


extern s32 skill_point_kill_count;
extern s32 skill_point_15_kill_count;
extern s32 skill_point_21_kill_count;
extern void skill_point_award(s32 id);
extern void moby_killed(struct Moby *m, s32 a, s32 b);

/* Run when a One-Eyed Tyhrranoid dies: reports the kill for weapon experience (unless pvars
   +0x47C is set) and counts the kills that unlock skill points on levels 4, 12 and 18. */
void tyhrranoid_one_eyed_killed(struct Moby *moby) {
    TyhrranoidKilledVars *pvars = moby->pvar;

    if (pvars->w1148 == 0) {
        moby_killed(moby, 0, 3);
    }
    if (level_current == 4 && pvars->target != 0 &&
        (pvars->target->h170 == 6238 || pvars->target->h170 == 4545)) {
        if (++skill_point_kill_count >= 25) {
            skill_point_award(6);
        }
    } else if (level_current == 12 && pvars->target != 0 && pvars->b71 == 9) {
        if (++skill_point_15_kill_count >= 20) {
            skill_point_award(15);
        }
    } else if (level_current == 18 && pvars->target != 0 &&
               (pvars->target->h170 == 6238 || pvars->target->h170 == 4545)) {
        if (++skill_point_21_kill_count >= 20) {
            skill_point_award(21);
        }
    }
}
/* localdecomp:end func_L01_003534C0 */

/* localdecomp:start func_L01_003535F0 */
extern void timer_tick(void *);
extern void timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(struct Moby *, void *, s32, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x98];
    /* 0x98 */ s32 unk_98;
} MobyFadeEffectUpdateHelpers;


/* End-of-frame housekeeping: ticks the two timers at pvars +0x2E0 and +0x2E4, clears the
   collision of the remembered helper mobys, advances the frame count at moby +0x96 and drives
   the joint layer at pvars +0x250. */
void tyhrranoid_one_eyed_end_frame(struct Moby *moby) {
    struct TyhrranoidOneEyedVars *pvars = moby->pvar;
    u8 **helpers;
    s32 i;

    timer_tick(&pvars->timer_2E0);
    helpers = (u8 **)pvars->unk_3F0;
    timer_tick_short(&pvars->timer_2E4);
    for (i = 0; i < 8; i++) {
        if (helpers[i] != 0) {
            ((MobyFadeEffectUpdateHelpers *)helpers[i])->unk_98 = 0;
            ((void (*)(u8 *))moby_update_bounds)(helpers[i]);
        }
    }
    if (moby->state_time < 0xFFFF) {
        moby->state_time += 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer, 2, 1, 2.5f);
}
/* localdecomp:end func_L01_003535F0 */

/* localdecomp:start func_L01_003536A0 */


extern u16 *moby_groups[];
extern s32 moby_group_total;

extern void moby_set_triggered(TyhrranoidGroupMember *, s32);

/* Alerts the moby's group: marks it triggered, then walks the group's moby list and sets the
   alert flag in the pvars of every member of its own class and of classes 0x16E4 and 0x16E5. */
void tyhrranoid_alert_group(struct Moby *moby) {
    u16 *entry;
    TyhrranoidGroupMember *member;

    if (moby->group == 255) {
        return;
    }
    moby_set_triggered(moby, 1);
    entry = moby_groups[moby->group];
    while (moby->group != 255 && moby->group <= moby_group_total && entry != 0
           && ((s16)entry[-1] >= 0 || entry == moby_groups[moby->group])) {
        member = (TyhrranoidGroupMember *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        if (member->unk_AA == moby->oclass) {
            member->unk_68->unk_2E8 = 1;
        } else if (member->unk_AA == 5861) {
            member->unk_68->unk_2F8 = 1;
        } else if (member->unk_AA == 5860) {
            member->unk_68->unk_2F8 = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003536A0 */

/* localdecomp:start func_L01_003537A0 */


/* Takes the One-Eyed Tyhrranoid out of play. With pvars +0x240 set it calls the class 0x19E1
   interface (and its second entry too when the flag argument is set); with pvars +0x47C set it
   only hides the moby in state 18; otherwise it removes it. */
void tyhrranoid_one_eyed_remove(struct Moby *moby, s32 second_call) {
    struct TyhrranoidOneEyedVars *pvars = moby->pvar;
    if (pvars->map_path_index != 0) {
        Class19E1Interface *vtable = class_vtable_get_kind0(6625, 108);
        vtable->unk_00(moby);
        if (second_call != 0) {
            vtable->unk_04(moby);
        }
    } else if (pvars->unk_47C != 0) {
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby_set_state(moby, 18, 7);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003537A0 */

/* localdecomp:start func_L01_00353880 */
extern void tyhrranoid_one_eyed_remove_00353880(u8 *a0, s32 a1);
/* Death-list callback: removes the One-Eyed Tyhrranoid with `tyhrranoid_one_eyed_remove`, including the
   second interface call. */
void tyhrranoid_one_eyed_death_callback(s32 moby) {
    ((s32 * (*)())tyhrranoid_one_eyed_remove_00353880)(moby, 1);
}
/* localdecomp:end func_L01_00353880 */

/* localdecomp:start func_L01_003538A0 */
extern s32 moby_group_total_003538A0;
__asm__(".extern D_L01_001E0058_003538A0, 16");
extern u8 *moby_array_003538A0;
__asm__(".extern D_L01_001E001C_003538A0, 16");

/* Returns the first One-Eyed Tyhrranoid in state 18 (hidden) of moby group id, or 0 when there
   is none. */
struct Moby *tyhrranoid_one_eyed_find_dormant(s32 id) {
    u16 *entry;
    struct Moby *member;

    entry = moby_groups[id];
    if ((id & 0xFF) != 0xFF && id <= moby_group_total_003538A0 && entry != 0) {
        do {
            member = (struct Moby *)(moby_array_003538A0 + ((*entry & 0x7FFF) << 8));
            if (member == 0) {
                break;
            }
            if (member->oclass == 0x16BD && member->state == 0x12) {
                return member;
            }
            entry++;
            if ((id & 0xFF) == 0xFF || id > moby_group_total_003538A0 || entry == 0) {
                break;
            }
        } while ((s16)entry[-1] >= 0 || entry == moby_groups[id]);
    }
    return 0;
}
/* localdecomp:end func_L01_003538A0 */

/* localdecomp:start func_L01_00353970 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ char p1[0x10];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ char p2[0x1c];
    /* 0x44 */ u16 unk_44;
} MobyFadeEffectUpdateTyhrranoidMobyClass;
typedef struct TyhrranoidLeapVars {
    /* 0x00 */ u8 unk_00[0xC0];
    /* 0xC0 */ u8 unk_C0[0x38];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ char p1[0x14];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ char p2[0x2C];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ char p3[0x1FC];
    /* 0x348 */ s32 unk_348;
    /* 0x34C */ f32 unk_34C;
} TyhrranoidLeapVars;
extern f32 tyhrranoid_spawn_leap_start_scale; __asm__(".extern D_L01_001DD4C0, 4");
extern f32 tyhrranoid_spawn_leap_speed; __asm__(".extern D_L01_001DD4B0, 4");
extern f32 tyhrranoid_spawn_leap_rise_speed; __asm__(".extern D_L01_001DD4B4, 4");
extern void mat3_from_euler_vu0(void *a, void *b);
extern void vec_scale(f32 f, void *a, void *b);
extern void moby_anim_cut(void *o, s32 a, s32 b);

typedef struct {
    /* 0x000 */ u8 pad_00[0x348];
    /* 0x348 */ int unk_348;
} TyhrranoidOneEyedClearLeapSourceVarsView;


/* Puts a One-Eyed Tyhrranoid at position facing yaw and sends it leaping out of source: it is
   shown small, given forward and upward speed, and put in state 19 with animation 9. */
void tyhrranoid_one_eyed_spawn_leap(struct Moby *moby, vu0_v4 *position, s32 source, f32 yaw) {
    vu0_v4 rotation;
    TyhrranoidLeapVars *pvars;
    qzero(&rotation);
    pvars = moby->pvar;
    rotation.z = yaw;
    ((TyhrranoidLeapTransform *)moby)->unk_10 = *position;
    ((TyhrranoidLeapTransform *)moby)->rotation = rotation;
    mat3_from_euler_vu0(moby->matrix, &rotation);
    moby->mode_flags = (moby->mode_flags & 0xFFBE);
    moby->mode_flags |= ((MobyFadeEffectUpdateTyhrranoidMobyClass *)moby->pclass)->unk_44 & 0x1000;
    moby->collision = ((MobyFadeEffectUpdateTyhrranoidMobyClass *)moby->pclass)->collision;
    pvars->unk_34C = tyhrranoid_spawn_leap_start_scale;
    moby->scale = ((MobyFadeEffectUpdateTyhrranoidMobyClass *)moby->pclass)->unk_24 * tyhrranoid_spawn_leap_start_scale * ((MobyFadeEffectUpdatePvars *)pvars)->unk_5D4;
    pvars->unk_348 = source;
    vec_scale(tyhrranoid_spawn_leap_speed, (char *)pvars + 0x110, moby->matrix);
    pvars->unk_118 = tyhrranoid_spawn_leap_rise_speed;
    pvars->unk_148 = -1;
    pvars->unk_100 = 0;
    pvars->unk_F8 = 0;
    pvars->unk_FC = 0;
    qzero(pvars->unk_C0);
    moby_set_state(moby, 0x13, 6);
    moby_anim_cut(moby, 9, 0);
}
/* localdecomp:end func_L01_00353970 */

/* localdecomp:start func_L01_00353A78 */
/* Clears the moby pointer at pvars +0x348. */
void tyhrranoid_one_eyed_clear_leap_source(struct Moby *moby) {
    ((TyhrranoidOneEyedClearLeapSourceVarsView *)moby->pvar)->unk_348 = 0;
}
/* localdecomp:end func_L01_00353A78 */

/* localdecomp:start func_L01_00353A88 */
#include "vu0.h"
typedef struct P_353A88 {
    /* 0x00 */ u8 unk_00[0xC0];
    /* 0xC0 */ u8 unk_C0[0x38];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ char p1[0x14];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ char p2[0x2C];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ char p3[0x1FC];
    /* 0x348 */ s32 unk_348;
    /* 0x34C */ f32 unk_34C;
} P_353A88;
extern f32 tyhrranoid_leap_start_scale; __asm__(".extern D_L01_001DD4C8, 4");
extern f32 tyhrranoid_leap_speed; __asm__(".extern D_L01_001DD4B8, 4");
extern f32 tyhrranoid_leap_rise_speed; __asm__(".extern D_L01_001DD4BC, 4");

/* Puts a One-Eyed Tyhrranoid at position facing yaw and starts a leap with a slightly random
   upward speed (state 19, animation 9). */
void tyhrranoid_one_eyed_leap(struct Moby *moby, vu0_v4 *position, f32 yaw) {
    vu0_v4 rotation;
    P_353A88 *pvars;
    f32 zero = 0.0f;
    qzero(&rotation);
    pvars = moby->pvar;
    rotation.z = yaw;
    ((TyhrranoidLeapTransform *)moby)->unk_10 = *position;
    ((TyhrranoidLeapTransform *)moby)->rotation = rotation;
    mat3_from_euler_vu0(&moby->matrix[0], &rotation);
    moby->mode_flags = (moby->mode_flags & 0xFFBE);
    moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
    moby->collision = moby->pclass->collision;
    pvars->unk_34C = tyhrranoid_leap_start_scale;
    moby->scale = moby->pclass->scale * tyhrranoid_leap_start_scale * ((MobyFadeEffectUpdatePvars *)pvars)->unk_5D4;
    pvars->unk_348 = 0;
    vec_scale(tyhrranoid_leap_speed, (char *)pvars + 0x110, &moby->matrix[0]);
    pvars->unk_118 = tyhrranoid_leap_rise_speed + rand_range_signed(zero, 0.03f);
    pvars->unk_148 = -1;
    pvars->unk_100 = zero;
    pvars->unk_F8 = 0;
    pvars->unk_FC = 0;
    qzero(pvars->unk_C0);
    moby_set_state((u8 *)moby, 0x13, 6);
    moby_anim_cut(moby, 9, 0);
}
/* localdecomp:end func_L01_00353A88 */

/* localdecomp:start func_L01_00353BA8 */
extern void moby_anim_blend(struct Moby *a0, s32 a1, s32 a2, s32 a3);

typedef struct {
    /* 0x00 */ u8 pad_00[0x78];
    /* 0x78 */ s32 mode;
} MobyFadeEffectUpdateLinkedVars;

/*
 * Copies the settings in the source's pvars (ranges, path and group indices, and more) into the
 * moby's pvars, picks the flag or +0x346 from the moby at pvars +0x248, and restarts animation 0.
 */
void tyhrranoid_one_eyed_copy_settings(struct Moby *moby, struct Moby *source) {
    struct TyhrranoidOneEyedSourceVars *source_vars = source->pvar;
    struct TyhrranoidOneEyedVars *pvars = moby->pvar;
    MobyFadeEffectUpdateLinkedVars *linked_vars = ((struct Moby *)((struct TyhrranoidOneEyedVars *)pvars)->unk_248)->pvar;
    s32 mode;
    pvars->unk_2D0 = source_vars->unk_00;
    if (source_vars->unk_04 > 0.0f) {
        pvars->unk_2D4 = source_vars->unk_04;
    }
    pvars->unk_2D8 = source_vars->unk_08;
    if (source_vars->unk_0C > 0.0f) {
        pvars->unk_2DC = source_vars->unk_0C;
    }
    pvars->path_index = source_vars->unk_10;
    pvars->area_index = source_vars->unk_18;
    pvars->unk_340 = source_vars->unk_1C;
    pvars->unk_5E4 = source_vars->unk_88;
    pvars->unk_346 = 0;
    pvars->unk_344 = 0;
    mode = linked_vars->mode;
    if (mode != 0) {
        if (mode == 2) {
            pvars->unk_346 = 1;
        } else {
            pvars->unk_344 = 1;
        }
    }
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L01_00353BA8 */

/* localdecomp:start func_L01_00353C68 */
/* Returns 0.4. */
f32 tyhrranoid_one_eyed_class_value_get(void) {
    return 0.4f;
}
/* localdecomp:end func_L01_00353C68 */

/* localdecomp:start func_L01_00353C80 */
extern void tyhrranoid_one_eyed_remove_00353C80(u8 *a0, s32 a1);
extern void tyhrranoid_one_eyed_remove_quiet(void *p);
extern void tyhrranoid_one_eyed_remove_quiet(void *);

 
/* Removes the One-Eyed Tyhrranoid with `tyhrranoid_one_eyed_remove`, without the second interface call. */
void tyhrranoid_one_eyed_remove_quiet(void *moby) {
    ((void (*)(void *, s32))tyhrranoid_one_eyed_remove_00353C80)(moby, 0);
}
/* localdecomp:end func_L01_00353C80 */

/* localdecomp:start func_L01_00353CA0 */

extern void moby_set_state_00353CA0(struct Moby *, s32, s32);
extern void teleport_fade_start_00353CA0(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);

/* Warps a One-Eyed Tyhrranoid to position: restores its collision and animation, drops it to the
   ground, enters state 24 or 2 and plays the warp effect. */
void tyhrranoid_one_eyed_warp_in(struct Moby *moby, vu0_v4 *target) {
    struct MobyClass *class_data;
    vu0_v4 *position = (vu0_v4 *)&moby->position;
    vu0_v4 copy = *target;

    *position = copy;
    moby->mode_flags &= 0xFFBC;
    class_data = (struct MobyClass *)moby->pclass;
    moby->mode_flags |= class_data->mode_flags & 0x1000;
    moby->collision = class_data->collision;
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, rand_int(0, 10), 0);
    }
    moby->position.z = raycast_down_height_front(position, 0, 0, 0.5f);
    if (moby->behavior == 9) {
        moby_set_state_00353CA0(moby, 0x18, -1);
    } else {
        moby_set_state_00353CA0(moby, 2, 1);
    }
    moby->in_view = 0;
    moby->mode_flags |= 1;
    teleport_fade_start_00353CA0(moby, &moby->position, &moby->rotation, 0, 2, 3, 0x25, 0x25, 0x80FF40, 0x108F10);
}
/* localdecomp:end func_L01_00353CA0 */

/* localdecomp:start func_L01_00353DC8 */

/* Returns 1 when target is the Tyhrra-Guise (class 0x173B) within 5 units of the moby and
   playing animation 18. */
s32 tyhrranoid_sees_guise(struct Moby *moby, struct Moby *target) {
    s32 sees = 0;
    if (target != 0 && moby != 0 && target->oclass == 5947) {
        if (((f32 (*)(struct Moby *moby, struct Moby *target))vec_distance_squared)(&target->position, &moby->position) < 25.0f) {
            sees = target->cur_seq == 18;
        }
    }
    return sees;
}
/* localdecomp:end func_L01_00353DC8 */

LINKER_REMNANT("asm/levels", func_L01_00353E50);

/* localdecomp:start func_L01_00353E58 */
__asm__(".extern D_L01_001DD5F0, 8");
__asm__(".extern D_L01_001DD610, 8");
extern int D_L01_001DD5F0[2];
extern int D_L01_001DD610[2];

/* Returns one of two data blocks by selector and writes its length in bytes (0x1C for selector
   1, 0xC for 2) to size. Returns 0 for any other selector. */
void *tyhrranoid_one_eyed_class_data_get(int a0, int selector, int *size) {
    switch (selector) {
    case 1:
        *size = 0x1C;
        return D_L01_001DD5F0;
    case 2:
        *size = 0xC;
        return D_L01_001DD610;
    }
    return 0;
}
/* localdecomp:end func_L01_00353E58 */
