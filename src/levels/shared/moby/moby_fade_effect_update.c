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

typedef struct S_351E18o {
    u8 pad0[0x10];
    s32 x10;
} S_351E18o;
typedef struct S_351E18m {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
    f32 x18;
    u8 pad1c[4];
    u8 x20;
    u8 pad21[3];
    S_351E18o *x24;
    u8 pad28[8];
    u8 x30;
    u8 x31;
    u8 pad32[2];
    u8 x34;
    u8 pad35[0x33];
    struct S_351E18v *x68;
    u8 pad6c[3];
    u8 x6F;
    u8 pad70[0x25];
    u8 x95;
    u8 pad96[2];
    s32 x98;
    u8 pad9c[0x16];
    s16 xB2;
} S_351E18m;
typedef struct S_351E18v {
    u8 pad0[0x30];
    f32 x30;
    u8 pad34[0x0A];
    u8 x3E;
    u8 pad3f[0x1F];
    u8 x5E;
    u8 x5F;
    u8 pad60[0x1E0];
    s32 x240;
    u8 pad244[0x8C];
    s32 x2D0;
    f32 x2D4;
    s32 x2D8;
    f32 x2DC;
    u8 pad2e0[0x30];
    u8 x310[0x30];
    unsigned long x340;
    u8 pad348[0x9C];
    s32 x3E4;
    u8 pad3e8[8];
    S_351E18m *x3F0[8];
    u8 pad410[0x1D4];
    s32 x5E4;
} S_351E18v;
typedef struct {
    u8 p0[0xAA];
    s16 h170;
} TyhrranoidKillTarget;
typedef struct {
    u8 p0[0x47];
    u8 b71;
    TyhrranoidKillTarget *target;
    u8 p4C[0x430];
    s32 w1148;
} TyhrranoidKilledVars;
typedef struct {
    u8 p0[0x68];
    TyhrranoidKilledVars *pVar;
} TyhrranoidKilledMoby;
typedef struct {
    u8 pad0[0x2E8];
    s32 x2E8;
    u8 pad2EC[0x2F8 - 0x2EC];
    s32 x2F8;
} TyhrranoidGroupVars;
typedef struct {
    u8 pad0[33];
    u8 x21;
    u8 pad22[104 - 34];
    TyhrranoidGroupVars *x68;
    u8 pad6C[170 - 108];
    s16 xAA;
} TyhrranoidGroupMember;
typedef struct {
    void (*f0)(u8 *);
    void (*f4)(u8 *);
} Class19E1Interface;

typedef struct { char pad[0x20]; unsigned char flag; char pad2[0x47]; char *p; } S;

/* localdecomp:start func_L01_003500C0 */
/* Does nothing. */
void func_L01_003500C0(void) {

}
/* localdecomp:end func_L01_003500C0 */

/* localdecomp:start func_L01_003500C8 */
#include "vu0.h"
typedef struct { f32 f[4]; } F4_3500C8;
typedef struct { f32 f[2]; } F2_3500C8;
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 p20[3]; u8 b23; u8 p24[0x10]; u16 h34; u8 p36[0x62]; s32 w98;
} FadeTargetMoby;
typedef struct {
    u8 p0[0x31]; u8 b31;
} M31_3500C8;
typedef struct {
    f32 fade; s32 color; FadeTargetMoby *target; u8 no_particles; u8 fade_out; s8 bE; u8 bF;
} MobyFadeEffectVars;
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
extern void moby_set_state(u8 *, s32, s32);
extern void moby_set_colour_packed(void *, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 approach_float(f32 *, f32, f32);
extern void moby_remove(u8 *);

/* Update of an effect that fades another moby in, or out when its mode byte is set. At the start
   it gives that moby its class's collision and can burst 30 drifting particles around it; when
   the fade ends it removes itself, after hiding the moby if it faded out. */
void moby_fade_effect_update(u8 *moby) {
    F4_3500C8 colors;
    F2_3500C8 sizes;
    F2_3500C8 radii;
    F4_3500C8 rise_speeds;
    vu0_v4 position;
    vu0_v4 velocity;
    MobyFadeEffectVars *pvars;
    f32 f20;
    f32 height;
    s32 color;
    s32 i;
    s32 idx;
    s32 o4;
    s32 o8;
    s32 j4;

    pvars = *(MobyFadeEffectVars **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        f20 = 0.1f;
        moby_play_sound(rand_below(2), 0, moby);
        pvars->target->h34 &= ~0x41;
        pvars->target->h34 |= *(u16 *)(*(u8 **)((u8 *)pvars->target + 0x24) + 0x44) & 0x1000;
        pvars->target->w98 = *(s32 *)(*(u8 **)((u8 *)pvars->target + 0x24) + 0x10);
        pvars->target->h34 |= 0x100;
        vec_set_length((u8 *)pvars->target + 0xC0, (u8 *)pvars->target + 0xC0, f20);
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
                vec_random_direction_length(&position, 0.0f, *(f32 *)((u8 *)&radii + o4) * (f32)pvars->bE);
                vec_add_ab(&position, &position, &pvars->target->pos);
                height = rand_range(0.0f, (f32)pvars->bE + (f32)pvars->bE);
                position.z = position.z + height;
                j4 = (idx * 2 + 1) * 4;
                color = colour_lerp(*(s32 *)((u8 *)&colors + o8), *(s32 *)((u8 *)&colors + j4), rand_range(0.0f, 1.0f));
                f20 = *(f32 *)((u8 *)&sizes + o4);
                f20 = f20 * (f32)pvars->bE;
                qzero(&velocity);
                velocity.z = rand_range(*(f32 *)((u8 *)&rise_speeds + o8), *(f32 *)((u8 *)&rise_speeds + j4)) * (f32)pvars->bE * 0.020000001f;
                particle_spawn_drift(&position, &velocity, color, 0x3C, f20, rand_below(0xFF) & 0xFF, 0, pvars->bF, 0);
            }
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        pvars->target->b23 = (s32)(pvars->fade * 127.0f);
        moby_set_colour_packed(pvars->target, colour_lerp(0xF0FF2000, pvars->color, pvars->fade));
        mat3_from_euler_vu0((u8 *)pvars->target + 0xC0, (u8 *)pvars->target + 0xF0);
        vec_set_length((u8 *)pvars->target + 0xC0, (u8 *)pvars->target + 0xC0, pvars->fade);
        vec_set_length((u8 *)pvars->target + 0xD0, (u8 *)pvars->target + 0xD0, pvars->fade);
        if (pvars->fade_out == 0) {
            approach_float(&pvars->fade, 1.0f, 0.040000003f);
            if (pvars->fade == 1.0f) {
                pvars->target->h34 &= ~0x100;
                pvars->target->h34 &= ~2;
                moby_set_colour_packed(pvars->target, pvars->color);
                moby_remove(moby);
            }
        } else {
            approach_float(&pvars->fade, 0.0f, 0.10000001f);
            if (pvars->fade == 0.0f) {
                pvars->target->h34 &= ~0x100;
                pvars->target->h34 &= ~2;
                moby_set_colour_packed(pvars->target, pvars->color);
                pvars->target->h34 |= 1;
                ((M31_3500C8 *)pvars->target)->b31 = 0;
                moby_remove(moby);
            }
        }
        break;
    }
}
/* localdecomp:end func_L01_003500C8 */

/* localdecomp:start func_L01_00350590 */
typedef struct {
    u8 pad0[0x68];
    u8 *p68;
} S_00350590;
typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[4];
    s32 w2C;
} Sm_00350590;
extern void func_L01_00350658(S *);
extern s32 moby_play_sound(s32, s32, void *);
__asm__(".extern D_L01_001DD49C, 4");
extern void *D_L01_001DD49C;
__asm__(".extern D_L01_001D6694, 4");
extern s32 game_mode_current;
__asm__(".extern D_L01_001DD4A8, 4");
extern s32 D_L01_001DD4A8;
__asm__(".extern D_L01_001DD4AC, 4");
extern s32 D_L01_001DD4AC;
extern u8 *hero_pad;
typedef struct {
    u8 pad0[0x1210];
    s32 w1210;
    u8 pad1214[0x25ED - 0x1214];
    u8 b25ED;
} Sh_00350590;
extern Sh_00350590 hero;

/* Initializes the moby on its first frame. While the object at D_L01_001DD49C exists and
   `game_mode_current` is clear, a new press of the hero's button mask (not R1, hero not busy,
   D_L01_001DD4A8 neither 1 nor 2) plays the moby's sound 3, sets D_L01_001DD4A8 to 1 and starts
   a count of 0x25 in D_L01_001DD4AC and in pvars +0x24. */
void func_L01_00350590(S_00350590 *moby) {
    Sm_00350590 *pvars;
    s32 pressed;

    pvars = moby->p68;
    func_L01_00350658((S *)moby);
    if (D_L01_001DD49C != 0) {
        if (game_mode_current == 0) {
            pressed = *(s32 *)(hero_pad + 0x1A4);
            if ((pressed & hero.w1210) != 0) {
                if (D_L01_001DD4A8 != 1) {
                    if (D_L01_001DD4A8 != 2) {
                        if (hero.b25ED == 0) {
                            if ((pressed & 8) == 0) {
                                pvars->w2C = 0;
                                moby_play_sound(3, 0, moby);
                                D_L01_001DD4A8 = 1;
                                D_L01_001DD4AC = 0x25;
                                pvars->w24 = 0x25;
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
void func_L01_00350658(S *moby)
{
    char *pvars = moby->p;
    if (moby->flag == 0) {
        moby->flag = 1;
        *(int *)(pvars + 0x24) = 0;
    }
}
/* localdecomp:end func_L01_00350658 */

LINKER_REMNANT("asm/levels", func_L01_00350678);

/* localdecomp:start func_L01_00350688 */
__asm__(".extern D_L01_001DD49C, 4");
extern void *D_L01_001DD49C;
extern f32 D_L01_001E1A10[] __attribute__((section(".sdata")));

/* Clears the pointer D_L01_001DD49C and the four floats at D_L01_001E1A10. */
void func_L01_00350688(void) {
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
extern void *D_L01_001DD49C;
extern void func_L01_003E4008_003506B8(void *p);

/* Removes the moby at D_L01_001DD49C through func_L01_003E4008 and clears the pointer. */
void func_L01_003506B8(void) {
    func_L01_003E4008_003506B8(D_L01_001DD49C);
    D_L01_001DD49C = 0;
}
/* localdecomp:end func_L01_003506B8 */

/* localdecomp:start func_L01_003506E0 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001DD570, 4");
__asm__(".extern D_L01_001DD578, 4");
__asm__(".extern D_L01_001DD598, 4");
extern s32 D_L01_001DD570;
extern s32 D_L01_001DD578;
extern s32 D_L01_001DD598;

/* Returns one of three data blocks by selector (0 to 2) and writes its length in bytes (4, 0x1C
   or 0xC) to size. Returns 0 and leaves size alone for any other selector. */
void *func_L01_003506E0(s32 a0, s32 selector, s32 *size) {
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
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } Hero_350750;
typedef union { u8 b[0x600]; s8 c[0x600]; s16 h[0x300]; u16 uh[0x300]; s32 i[0x180]; u32 u[0x180]; f32 f[0x180]; u8 *ptr[0x180]; u128_t q[0x60]; } Obj_350750;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_350750;

extern Hero_350750 hero_00350750;
extern u8 progress_flags[];
extern u8 annihilation_alt_scale_flag[];
extern u8 D_0014275C[];
extern s32 level_current;
extern s32 game_mode_current_00350750;
extern u8 zero_vector[8];
extern u8 camera_position[];
extern u8 *moby_array;
extern Obj_350750 *coll_hit_moby[];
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

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern f32 *moby_damage_record(void *);
extern s32 timer_tick_00350750(void *);
extern s32 timer_tick_short_00350750(void *);
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_remove_00350750(Obj_350750 *);
extern void moby_joint_matrix(Obj_350750 *, s32, void *);
extern void moby_anim_blend_00350750(Obj_350750 *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void approach_eased(void *, f32, f32, f32, f32, void *);
extern void moby_update_bounds_00350750(Obj_350750 *);
extern void death_list_add_00350750(Obj_350750 *, s32, void *);
extern s32 tyhrranoid_one_eyed_perceive_00350750(Obj_350750 *);
extern void tyhrranoid_one_eyed_killed_00350750(Obj_350750 *);
extern void tyhrranoid_one_eyed_end_frame_00350750(Obj_350750 *);
extern void tyhrranoid_one_eyed_remove_00350750(Obj_350750 *, s32);
extern void tyhrranoid_one_eyed_leap_00350750(Obj_350750 *, void *, f32);
extern s32 tyhrranoid_sees_guise_00350750(Obj_350750 *, void *);
extern s32 coll_sphere_push(void *, s32, Obj_350750 *, f32);
extern void teleport_fade_start(Obj_350750 *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 challenge_mode_active(void);
extern f32 moby_anim_frame_number(Obj_350750 *);
extern f32 rand_range_signed(f32, f32);
extern void moby_set_state_00350750(Obj_350750 *, s32, s32);
extern s32 moby_class_change(Obj_350750 *, s32, s32);
extern s32 ball_damage_pushed(Obj_350750 *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void ball_damage_pushed_at_joint(Obj_350750 *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void damage_queue_add(Obj_350750 *, Obj_350750 *, s32, void *, void *, f32);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern void initialize_moby_transform_history(Obj_350750 *, void *);
extern void moby_trail_add(void *, s32, s32, f32);
extern void update_moby_transform_history(void *, s32);
extern void clear_moby_transform_history(void *);
extern s32 enemy_knockback_update(Obj_350750 *, void *);
extern s32 moby_state_entered(Obj_350750 *);
extern s32 moby_substate_entered(Obj_350750 *);
extern void moby_set_triggered_00350750(Obj_350750 *, s32);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void nav_goal_update(Obj_350750 *, void *, s32, s32);
extern void nav_goal_set_moby(Obj_350750 *, void *, void *);
extern void nav_goal_set_point(Obj_350750 *, void *, void *);
extern u8 *path_node_nearest(Obj_350750 *, void *, s32, void *);
extern u8 *path_node_next(Obj_350750 *, void *, void *, void *, void *);
extern void walker_step_facing_point(Obj_350750 *, void *);
extern void walker_step(void *, void *, f32);
extern s32 walker_step_in_place(Obj_350750 *);
extern s32 walker_step_in_place_yaw(Obj_350750 *, f32);
extern s32 walker_move_by(Obj_350750 *, void *);
extern void walker_set_params_00350750(Obj_350750 *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(Obj_350750 *, s32);
extern void moby_sounds_stop_00350750(Obj_350750 *, s32);
extern void level_l01_sound_play(s32, s32, Obj_350750 *, s32);

/* Per-frame update of the One-Eyed Tyhrranoid (class 0x16BD): handles removal, hiding, its
   changes of class and damage, then runs its behavior and state switches (wander, follow,
   attack, leap, death). pvars +0x3A0 counts frames on which it barely moved. */
void tyhrranoid_one_eyed_update(Obj_350750 *moby) {
    V4_350750 previous_position, s20, s30, s40, s50, s60, s70, s80;
    Obj_350750 *pvars;

    pvars = (Obj_350750 *)moby->ptr[0x68 / 4];
    if (pvars->i[0x5D8 / 4] != 0 && (progress_flags[moby->b[0xB0] + level_current * 0x10] & 0x80) && moby->b[0x31] == 0) {
        moby_remove_00350750(moby);
        return;
    }
    if (pvars->i[0x5D0 / 4] != -1 && moby->b[0x95] != 7 && moby->b[0x20] != 0) {
        if (point_in_shape_group(camera_position, pvars->i[0x5D0 / 4]) == 0) {
            moby->i[0x98 / 4] = 0;
            moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & ~0x1000;
            moby_sounds_stop_00350750(moby, 1);
            return;
        } else {
            Obj_350750 *class_data = (Obj_350750 *)moby->ptr[0x24 / 4];
            moby->uh[0x34 / 2] &= 0xFFBE;
            moby->uh[0x34 / 2] |= class_data->uh[0x44 / 2] & 0x1000;
            moby->i[0x98 / 4] = class_data->i[0x10 / 4];
        }
    }
    if ((D_L01_001DD5A4 != 0 || D_0014275C[0] != 0) && pvars->i[0x5E0 / 4] == 0) {
        if (moby_class_change(moby, 0x1BA0, 0x16BD) != 0) {
            if (level_current == 0x10 || level_current == 4 || level_current == 9) {
                pvars->h[0x34 / 2] = 6;
                pvars->b[0x44] = 0x19;
                if (challenge_mode_active() != 0) {
                    pvars->h[0x34 / 2] = (f32)pvars->h[0x34 / 2] * (level_current == 7 && annihilation_alt_scale_flag[0] != 0 ? challenge_health_scale_alt : challenge_health_scales[level_current]);
                    pvars->b[0x44] = (f32)pvars->b[0x44] * (level_current == 7 && annihilation_alt_scale_flag[0] != 0 ? challenge_damage_scale_alt : challenge_damage_scales[level_current]);
                }
                pvars->b[0x45] = pvars->b[0x44];
                pvars->b[0x46] = pvars->b[0x44];
                pvars->f[0x30 / 4] = pvars->h[0x34 / 2];
            }
            moby->h[0xAA / 2] = 0x16BD;
            pvars->i[0x5E0 / 4] = 1;
            moby->uh[0x34 / 2] |= 0x1000;
            ((Obj_350750 *)moby->ptr[0x24 / 4])->b[0x46] = 5;
        }
    } else if ((level_current == 0xD || level_current == 0x10 || level_current == 0x1D || level_current == 0xC)
               && pvars->i[0x5EC / 4] == 0 && D_0014275C[0] == 0) {
        pvars->i[0x5EC / 4] = 1;
        moby_class_change(moby, 0x1ED8, 0x16BD);
        moby->h[0xAA / 2] = 0x16BD;
        moby->uh[0x34 / 2] |= 0x1000;
        ((Obj_350750 *)moby->ptr[0x24 / 4])->b[0x46] = 5;
    }
    if (moby->b[0x95] != 4 && pvars->f[0x30 / 4] <= 0.0f) {
        moby->i[0x98 / 4] = ((Obj_350750 *)moby->ptr[0x24 / 4])->i[0x10 / 4];
        moby_update_bounds_00350750(moby);
        *(u128_t *)&previous_position = *(u128_t *)zero_vector;
        damage_queue_add(moby, moby, 0x10000, &moby->q[1], zero_vector, 100.0f);
    }
    if (moby->b[0x20] != 0x13) {
        moby->f[0x2C / 4] = ((Obj_350750 *)moby->ptr[0x24 / 4])->f[0x24 / 4] * pvars->f[0x5D4 / 4];
    }
    if (tyhrranoid_one_eyed_perceive_00350750(moby) != 0) {
        tyhrranoid_one_eyed_remove_00350750(moby, 1);
        return;
    }
    *(u128_t *)&previous_position = moby->q[1];
    if (pvars->h[0x234 / 2] == 1 && ((Obj_350750 *)pvars->ptr[0x230 / 4])->h[0xAA / 2] == 0x173B) {
        pvars->h[0x234 / 2] = 0;
    }
    if (game_mode_current_00350750 == 2) {
        if ((moby->b[0x34] ^ 1) & 1) {
            moby->i[0x98 / 4] = 0;
            moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & ~0x1000;
            moby_sounds_stop_00350750(moby, 1);
            pvars->i[0x5E8 / 4] = 1;
        }
        return;
    }
    if (pvars->i[0x5E8 / 4] != 0) {
        Obj_350750 *class_data = (Obj_350750 *)moby->ptr[0x24 / 4];
        moby->uh[0x34 / 2] &= 0xFFBE;
        moby->uh[0x34 / 2] |= class_data->uh[0x44 / 2] & 0x1000;
        moby->i[0x98 / 4] = class_data->i[0x10 / 4];
        pvars->i[0x5E8 / 4] = 0;
    }

    switch (moby->b[0x95]) {
    case 0: {
        u8 *linked_moby = moby_array + (pvars->i[0x334 / 4] << 8);
        if (pvars->h[0x346 / 2] == 0 && pvars->i[0x2E8 / 4] != 0) {
            moby->i[0x98 / 4] = ((Obj_350750 *)moby->ptr[0x24 / 4])->i[0x10 / 4];
            tyhrranoid_one_eyed_leap_00350750(moby, &moby->q[1], pvars->f[0x350 / 4]);
        } else if (moby_is_triggered(linked_moby) != 0) {
            moby_set_state_00350750(moby, 4, 1);
            if (moby->b[0x43] != 3) {
                moby_anim_blend_00350750(moby, 3, rand_int(0, 0xA), 0);
            }
        }
        break;
    }
    case 1: {
        s32 found;

        if (moby_substate_entered(moby) != 0 && pvars->h[0x2E6 / 2] == 0) {
            pvars->h[0x2E6 / 2] = (rand_int(0, 0x28) * 5 + 2) / 6;
        }
        found = 0;
        if (pvars->i[0x3E0 / 4] == -1) {
            found = 1;
        } else {
            u8 *linked_moby = moby_array + (pvars->i[0x3E0 / 4] << 8);
            f32 *q = moby_damage_record(linked_moby);
            if (linked_moby == 0 || linked_moby[0x20] == 0xFE) {
                found = 1;
            } else if (linked_moby[0x20] == 0xFD) {
                found = 1;
            } else if (q != 0 && *q <= 0.0f) {
                found = 1;
            }
        }
        if (pvars->h[0x234 / 2] == 1 && timer_tick_short_00350750(&pvars->h[0x2E6 / 2]) != 0 && found) {
            if (moby->b[0x43] != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 8);
            }
            moby_set_state_00350750(moby, 8, 3);
            if (pvars->i[0x338 / 4] != -1) {
                moby_set_state_00350750(moby, 6, -1);
            }
        } else if (pvars->i[0x2E8 / 4] != 0 && timer_tick_short_00350750(&pvars->h[0x2E6 / 2]) != 0) {
            moby_set_state_00350750(moby, moby->b[0x20], 2);
            pvars->i[0x2E8 / 4] = 0;
            if (pvars->i[0x2E0 / 4] < 0xFA) {
                pvars->i[0x2E0 / 4] = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        if (tyhrranoid_sees_guise_00350750(moby, pvars->ptr[0x230 / 4]) != 0) {
            moby_set_state_00350750(moby, 0x15, 8);
        }
        break;
    }
    case 2:
        if (pvars->h[0x234 / 2] == 1) {
            if (moby->b[0x43] != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 8);
            }
            moby_set_state_00350750(moby, 8, 3);
        } else if (pvars->i[0x2E0 / 4] == 0) {
            moby_set_state_00350750(moby, moby->b[0x20], 1);
        }
        if (tyhrranoid_sees_guise_00350750(moby, pvars->ptr[0x230 / 4]) != 0) {
            moby_set_state_00350750(moby, 0x15, 8);
        }
        break;
    case 3:
        if (pvars->h[0x234 / 2] != 1 && moby_substate_entered(moby) == 0 && rand_below(0x1E) == 0) {
            moby_set_state_00350750(moby, 4, 2);
            if (moby->b[0x43] != 3) {
                moby_anim_blend_00350750(moby, 3, rand_below(3), (rand_int(8, 0xC) * 5 + 2) / 6);
            }
            pvars->i[0x2E0 / 4] = (rand_int(0x30C, 0x384) * 5 + 2) / 6;
        }
        break;
    case 4: {
        s32 r = enemy_knockback_update(moby, &pvars->b[0x160]);
        if (r & 1) {
            tyhrranoid_one_eyed_killed_00350750(moby);
            death_list_add_00350750(moby, 0, tyhrranoid_one_eyed_death_callback_00350750);
            return;
        }
        if (r & 2) {
            if (pvars->h[0x234 / 2] == 1) {
                if (moby->b[0x43] != 4) {
                    moby_anim_blend_00350750(moby, 4, 0, 8);
                }
                moby_set_state_00350750(moby, 8, 3);
            } else {
                if (moby->b[0x43] != 0) {
                    moby_anim_blend_00350750(moby, 0, 0, 8);
                }
                moby_set_state_00350750(moby, 7, 2);
                pvars->i[0x2E0 / 4] = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 7:
        if (pvars->h[0x346 / 2] != 0
            && ((pvars->i[0x334 / 4] != -1 && moby_is_triggered(moby_array + (pvars->i[0x334 / 4] << 8)) != 0 && timer_tick_short_00350750(&pvars->h[0x2E6 / 2]) != 0)
                || (pvars->h[0x234 / 2] == 1 && timer_tick_short_00350750(&pvars->h[0x2E6 / 2]) != 0))) {
            Obj_350750 *class_data;
            if (moby->b[0x43] != 0) {
                moby_anim_blend_00350750(moby, 0, rand_int(0, 0xA), 0);
            }
            moby_set_triggered_00350750(moby, 1);
            moby->f[0x18 / 4] = raycast_down_height_front(&moby->q[1], 0, 0, 0.5f);
            if (moby->b[0x95] == 9) {
                moby_set_state_00350750(moby, 0x18, -1);
            } else {
                moby_set_state_00350750(moby, 2, 1);
            }
            class_data = (Obj_350750 *)moby->ptr[0x24 / 4];
            moby->uh[0x34 / 2] &= 0xFFBE;
            moby->uh[0x34 / 2] |= class_data->uh[0x44 / 2] & 0x1000;
            moby->i[0x98 / 4] = class_data->i[0x10 / 4];
            moby->b[0x31] = 0;
            moby->uh[0x34 / 2] |= 1;
            teleport_fade_start(moby, &moby->q[1], &moby->b[0xF0], 0, 2, 3, 0x25, 0x25, 0x80FF40, 0x108F10);
        }
        break;
    case 8:
        if (pvars->h[0x234 / 2] == 1) {
            moby_set_state_00350750(moby, 2, 1);
        }
        break;
    }

    switch (moby->b[0x20]) {
    case 1:
        break;
    case 2:
        walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
        if ((moby->b[0x60] & 2) && pvars->i[0x340 / 4] == 0) {
            moby_set_state_00350750(moby, 4, -1);
            if (moby->b[0x43] != 3) {
                moby_anim_blend_00350750(moby, 3, 0, 8);
            }
        }
        break;
    case 3:
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 8);
            }
            moby_set_state_00350750(moby, 8, 3);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            f32 a = rand_angle();
            f32 r = rand_range(2.0f, 6.0f);
            qzero(&pvars->b[0x320]);
            pvars->f[0x320 / 4] = fast_cos(a) * r;
            pvars->f[0x324 / 4] = fast_sin(a) * r;
            vec_add_ab(&pvars->b[0x320], &pvars->b[0x320], &pvars->b[0x310]);
            if (pvars->i[0x33C / 4] != -1 && point_in_shape_group(&pvars->b[0x320], pvars->i[0x33C / 4]) == 0) {
                pvars->q[0x320 / 16] = pvars->q[0x310 / 16];
            }
            pvars->i[0x330 / 4] = rand_int(0x12C, 0x212);
            walker_set_params_00350750(moby, 0.00219999999f, 0.0300000012f, 0.00181514258f, 0.125663713f);
        }
        walker_step(moby, &pvars->b[0x320], moby->f[0xF8 / 4]);
        angle_approach(&moby->f[0xF8 / 4], fast_atan2(pvars->f[0x320 / 4] - moby->f[0x10 / 4], pvars->f[0x324 / 4] - moby->f[0x14 / 4]),
                          0.00181514258f, 0.00181514258f, 0.0349065885f, &pvars->b[0x30C], 0);
        if (vec_distance_xy(&moby->q[1], &pvars->b[0x320]) < 0.75f) {
            f32 a = rand_angle();
            f32 r = rand_range(2.0f, 6.0f);
            qzero(&pvars->b[0x320]);
            pvars->f[0x320 / 4] = fast_cos(a) * r;
            pvars->f[0x324 / 4] = fast_sin(a) * r;
            vec_add_ab(&pvars->b[0x320], &pvars->b[0x320], &pvars->b[0x310]);
            if (pvars->i[0x33C / 4] != -1 && point_in_shape_group(&pvars->b[0x320], pvars->i[0x33C / 4]) == 0) {
                pvars->q[0x320 / 16] = pvars->q[0x310 / 16];
            }
        }
        if (timer_tick_00350750(&pvars->b[0x330]) != 0) {
            if (moby->b[0x43] != rand_below(2) + 1) {
                moby_anim_blend_00350750(moby, rand_below(2) + 1, 0, 8);
            }
            moby_set_state_00350750(moby, 2, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            f32 a = angle_add(moby->f[0xF8 / 4], rand_range_signed(60.0f, 80.0f) * 0.0174532924f);
            f32 r = rand_range(3.0f, 4.0f);
            qzero(&pvars->b[0x2F0]);
            pvars->f[0x2F0 / 4] = fast_cos(a) * r;
            pvars->f[0x2F4 / 4] = fast_sin(a) * r;
            vec_add_ab(&pvars->b[0x2F0], &moby->q[1], &pvars->b[0x2F0]);
            walker_set_params_00350750(moby, 0.00219999999f, 0.0300000012f, 0.00181514258f, 0.125663713f);
        }
        walker_step(moby, &pvars->b[0x2F0], moby->f[0xF8 / 4]);
        angle_approach(&moby->f[0xF8 / 4], fast_atan2(pvars->f[0x2F0 / 4] - moby->f[0x10 / 4], pvars->f[0x2F4 / 4] - moby->f[0x14 / 4]),
                          0.00181514258f, 0.00181514258f, 0.0349065885f, &pvars->b[0x30C], 0);
        if (vec_distance_xy(&moby->q[1], &pvars->b[0x2F0]) < 0.75f) {
            f32 a = angle_add(moby->f[0xF8 / 4], rand_range_signed(60.0f, 80.0f) * 0.0174532924f);
            f32 r = rand_range(3.0f, 4.0f);
            qzero(&pvars->b[0x2F0]);
            pvars->f[0x2F0 / 4] = fast_cos(a) * r;
            pvars->f[0x2F4 / 4] = fast_sin(a) * r;
            vec_add_ab(&pvars->b[0x2F0], &moby->q[1], &pvars->b[0x2F0]);
        }
        if (pvars->h[0x234 / 2] == 1
            && (angle_between(moby->f[0xF8 / 4], fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 1.91986215f
                || hero_00350750.f[0x174 / 4] > 0.0300000012f)) {
            if (moby->b[0x43] != 4) {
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
        if (walker_follow_path_by_index(moby, pvars->i[0x338 / 4]) != 0 || vec_distance_xy(&moby->q[1], &pvars->b[0x220]) < 6.0f) {
            moby_set_state_00350750(moby, 8, -1);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            pvars->f[0x308 / 4] = rand_range_signed(0.0f, 15.0f) * 0.0174532924f;
            nav_goal_set_moby(moby, pvars->ptr[0x230 / 4], &pvars->b[0x360]);
            walker_set_params_00350750(moby, 0.00480000023f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        if (pvars->ptr[0x230 / 4] != pvars->ptr[0x3B0 / 4]) {
            nav_goal_set_moby(moby, pvars->ptr[0x230 / 4], &pvars->b[0x360]);
        }
        nav_goal_update(moby, &pvars->b[0x360], 0, 0);
        walker_step_facing_point(moby, &pvars->b[0x360]);
        if (pvars->f[0x120 / 4] < pvars->f[0x98 / 4] * 0.8f) {
            pvars->i[0x3A0 / 4]++;
        }
        *(u128_t *)&s20 = moby->q[1];
        s20.z += 0.600000024f;
        if (hero_00350750.i[0x25CC / 4] != 0x12 && vec_distance_xy(&moby->q[1], &pvars->b[0x220]) < 1.0f
            && angle_between(moby->f[0xF8 / 4], fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.436332315f) {
            moby_set_state_00350750(moby, 0xA, -1);
            if (moby->b[0x43] != 0xC) {
                moby_anim_blend_00350750(moby, 0xC, 0, 8);
            }
        }
        if (coll_sphere_push(&s20, 1, moby, 0.600000024f) != 0 && coll_hit_moby[0] != 0
            && coll_hit_moby[0] == (Obj_350750 *)pvars->ptr[0x230 / 4] && (u8 *)coll_hit_moby[0] != hero_00350750.ptr[0x25C0 / 4]) {
            moby_set_state_00350750(moby, 0xA, -1);
            if (moby->b[0x43] != 0xC) {
                moby_anim_blend_00350750(moby, 0xC, 0, 8);
            }
        }
        if (vec_distance_xy(&moby->q[1], &pvars->b[0x220]) < 2.5f) {
            pvars->f[0x308 / 4] = 0.0f;
        }
        if (fabs_asm(moby->f[0x18 / 4] - pvars->f[0x228 / 4]) > 4.0f && hero_00350750.i[0x360 / 4] != 0 && pvars->i[0x478 / 4] != 0) {
            if (moby->b[0x43] != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 8);
            }
            moby_set_state_00350750(moby, 0xF, -1);
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            u8 *n;
            pvars->i[0x474 / 4] = 0;
            pvars->i[0x470 / 4] = 0;
            n = path_node_nearest(moby, &pvars->b[0x410], pvars->i[0x3E8 / 4], &pvars->b[0x440]);
            pvars->ptr[0x3EC / 4] = n;
            *(u128_t *)&s20 = *(u128_t *)(n + 0x10);
            nav_goal_set_point(moby, &s20, &pvars->b[0x360]);
            walker_set_params_00350750(moby, 0.00480000023f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        if (pvars->i[0x474 / 4] == 0) {
            nav_goal_update(moby, &pvars->b[0x360], 0, 0);
            walker_step_facing_point(moby, &pvars->b[0x360]);
        } else {
            if (pvars->i[0x3A0 / 4] >= 9) {
                moby_set_state_00350750(moby, 8, -1);
                if (moby->b[0x43] != 4) {
                    moby_anim_blend_00350750(moby, 4, 0, 8);
                }
            }
            walker_step_facing_point(moby, pvars->ptr[0x3EC / 4] + 0x10);
        }
        if (vec_distance_xy(&moby->q[1], pvars->ptr[0x3EC / 4] + 0x10) <= 1.5f) {
            pvars->i[0x474 / 4] = 1;
            *(u128_t *)&s20 = pvars->q[0x220 / 16];
            pvars->ptr[0x3EC / 4] = path_node_next(moby, pvars->ptr[0x3EC / 4], &pvars->b[0x440], &pvars->b[0x470], &s20);
            if (pvars->ptr[0x3EC / 4] == 0) {
                moby_set_state_00350750(moby, 8, -1);
                if (moby->b[0x43] != 4) {
                    moby_anim_blend_00350750(moby, 4, 0, 8);
                }
            }
        }
        break;
    case 10: {
        f32 t = moby_anim_frame_number(moby);
        if (t > 6.0f && t < 10.0f && moby->b[0x42] == 0xC) {
            *(u128_t *)&s20 = moby->q[1];
            if (pvars->b[0x5F] != 0) {
                ball_damage_pushed_at_joint(moby, 0.5f, (f32)pvars->b[0x44], 0.75f, 1, 0x10000, 0, 1, 0);
            } else {
                ball_damage_pushed_at_joint(moby, 0.5f, (f32)pvars->b[0x44], 0.75f, 1, 1, 0, 1, 0);
            }
        }
        if (moby->b[0x60] & 2) {
            moby_set_state_00350750(moby, 0xC, -1);
            if (moby->b[0x43] != 6) {
                moby_anim_blend_00350750(moby, 6, 1, 3);
            }
        }
        break;
    }
    case 12:
        if (moby_state_entered(moby) != 0) {
            pvars->f[0x2F8 / 4] = moby->f[0x18 / 4];
        }
        if (moby->b[0x42] == 6) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 2.0f && t < 18.0f) {
                vec_set_length(&s40, &moby->b[0xC0], -0.0843750015f);
                vec_add_ba(&s20, &moby->q[1], &s40);
            }
            if (t > 2.0f && t < 12.0f) {
                approach_eased(&s20.z, pvars->f[0x2F8 / 4] + 1.0f, 0.1f, 0.2f, 0.1f, &pvars->b[0x300]);
            }
            if (t == 12.0f) {
                pvars->f[0x300 / 4] = 0.0f;
            }
            if (t > 12.0f && t < 18.0f) {
                approach_eased(&s20.z, raycast_down_height_front(&moby->q[1], 0, 0, 0.5f), 0.027777778f, 0.333333343f, 0.25f, &pvars->b[0x300]);
            }
            if (t > 2.0f && t < 18.0f) {
                vec_sub_ab(&s30, &s20, &moby->q[1]);
                walker_move_by(moby, &s30);
            } else {
                walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
            }
            if (moby->b[0x60] & 2) {
                if (rand_below(0xA) == 0) {
                    if (moby->b[0x43] != 9) {
                        moby_anim_blend_00350750(moby, 9, 0, 7);
                    }
                    moby_set_state_00350750(moby, 0xD, -1);
                } else {
                    moby_set_state_00350750(moby, 8, -1);
                    if (moby->b[0x43] != 4) {
                        moby_anim_blend_00350750(moby, 4, 0, 5);
                    }
                }
            }
        }
        break;
    case 13:
        walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
        if (moby->b[0x60] & 2) {
            moby_set_state_00350750(moby, 8, -1);
            if (moby->b[0x43] != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 5);
            }
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            pvars->h[0x2E6 / 2] = 0;
        }
        walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
        if (moby->b[0x42] == 1) {
            f32 a;
            moby_joint_matrix(moby, 0, &s50);
            a = fast_atan2(s70.x, s70.y);
            if (angle_between(a, fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.436332315f) {
                pvars->h[0x2E6 / 2] = moby->uh[0x96 / 2] + 5;
            }
            if ((pvars->h[0x2E6 / 2] != 0 && moby->uh[0x96 / 2] == pvars->h[0x2E6 / 2]) || hero_00350750.f[0x174 / 4] > 0.040000003f) {
                if (moby->b[0x43] != 4) {
                    moby_anim_blend_00350750(moby, 4, 0, 5);
                }
                moby_set_state_00350750(moby, 8, -1);
            }
        }
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 2) {
                moby_anim_blend_00350750(moby, 2, 0, 5);
            }
            moby_set_state_00350750(moby, 0xE, -1);
        }
        /* falls through: no break in the original */
    case 14:
        if (moby_state_entered(moby) != 0) {
            pvars->h[0x2E6 / 2] = 0;
        }
        walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
        if (moby->b[0x42] == 2) {
            f32 a;
            moby_joint_matrix(moby, 0, &s20);
            a = fast_atan2(s40.x, s40.y);
            if (angle_between(a, fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.436332315f) {
                pvars->h[0x2E6 / 2] = moby->uh[0x96 / 2] + 5;
            }
            if (pvars->h[0x234 / 2] == 1
                && ((pvars->h[0x2E6 / 2] != 0 && moby->uh[0x96 / 2] == pvars->h[0x2E6 / 2]) || hero_00350750.f[0x174 / 4] > 0.040000003f)) {
                if (moby->b[0x43] != 4) {
                    moby_anim_blend_00350750(moby, 4, 0, 5);
                }
                moby_set_state_00350750(moby, 8, -1);
            }
        }
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 3) {
                moby_anim_blend_00350750(moby, 3, 0, 3);
            }
            moby_set_state_00350750(moby, 5, -1);
        }
        break;
    case 21:
        if (moby_state_entered(moby) != 0 && moby->b[0x43] != 0) {
            moby_anim_blend_00350750(moby, 0, 0, 8);
        }
        walker_step_in_place_yaw(moby, fast_atan2(((Obj_350750 *)pvars->ptr[0x230 / 4])->f[0x10 / 4] - moby->f[0x10 / 4], ((Obj_350750 *)pvars->ptr[0x230 / 4])->f[0x14 / 4] - moby->f[0x14 / 4]));
        if (tyhrranoid_sees_guise_00350750(moby, pvars->ptr[0x230 / 4]) == 0) {
            moby_set_state_00350750(moby, 0x16, -1);
        }
        break;
    case 22: {
        Obj_350750 *t;
        if (moby->b[0x43] != 9) {
            moby_anim_blend_00350750(moby, 9, 0, 8);
        }
        t = (Obj_350750 *)pvars->ptr[0x230 / 4];
        walker_step_in_place_yaw(moby, fast_atan2(t->f[0x10 / 4] - moby->f[0x10 / 4], t->f[0x14 / 4] - moby->f[0x14 / 4]));
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 0) {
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
        Obj_350750 *o;
        if (moby_state_entered(moby) != 0) {
            pvars->i[0xA8 / 4] |= 0x400;
        }
        if (pvars->f[0x34C / 4] < 1.0f) {
            pvars->f[0x34C / 4] += tyhrranoid_leap_grow_rate;
            if (pvars->f[0x34C / 4] > 1.0f) {
                pvars->f[0x34C / 4] = 1.0f;
            }
            moby->f[0x2C / 4] = ((Obj_350750 *)moby->ptr[0x24 / 4])->f[0x24 / 4] * pvars->f[0x34C / 4] * pvars->f[0x5D4 / 4];
        }
        pvars->f[0x118 / 4] -= 0.00392000005f;
        pvars->f[0x110 / 4] *= 0.988000035f;
        pvars->f[0x114 / 4] *= 0.988000035f;
        if (pvars->f[0x118 / 4] < -0.540000021f) {
            pvars->f[0x118 / 4] = -0.540000021f;
        }
        if (pvars->ptr[0x348 / 4] != 0) {
            ((Obj_350750 *)pvars->ptr[0x348 / 4])->i[0x98 / 4] = 0;
        }
        walker_move_by(moby, &pvars->b[0x110]);
        if ((o = (Obj_350750 *)pvars->ptr[0x348 / 4]) != 0) {
            o->i[0x98 / 4] = ((Obj_350750 *)o->ptr[0x24 / 4])->i[0x10 / 4];
        }
        if (moby->f[0x18 / 4] - raycast_down_height_front(&moby->q[1], 0, 0, 0.5f) < 0.25f) {
            walker_step_in_place(moby);
            moby_set_state_00350750(moby, 0x14, -1);
        }
        break;
    }
    case 20:
        if (moby_state_entered(moby) != 0) {
            if (moby->b[0x43] != 5) {
                moby_anim_blend_00350750(moby, 5, 0, 8);
            }
            pvars->i[0xA8 / 4] &= ~0x400;
        }
        walker_step_in_place(moby);
        if (moby->b[0x60] & 2) {
            moby_set_state_00350750(moby, 8, 3);
            if (moby->b[0x43] != 4) {
                moby_anim_blend_00350750(moby, 4, rand_int(0, 0xA), 0);
            }
        }
        break;
    case 24: {
        f32 t;
        if (moby_state_entered(moby) != 0) {
            if (moby->b[0x43] != 4) {
                moby_anim_blend_00350750(moby, 4, 0, 5);
            }
            pvars->f[0x300 / 4] = 0.0800000057f;
        }
        pvars->f[0x300 / 4] += tyhrranoid_warp_fall_acceleration;
        t = 1.0f - (pvars->f[0x300 / 4] + 0.0800000057f) / 0.160000011f;
        *(u128_t *)&s30 = pvars->q[0x2F0 / 16];
        *(u128_t *)&s40 = pvars->q[0x320 / 16];
        math_lerp_vec4(&s20, &s30, &s40, t);
        s20.z = moby->f[0x18 / 4] + pvars->f[0x300 / 4];
        moby->f[0xF4 / 4] = t * 1.57079637f;
        vec_sub_ab(&s30, &s20, &moby->q[1]);
        walker_move_by(moby, &s30);
        if (t >= 1.0f) {
            moby_set_state_00350750(moby, 0x19, -1);
        }
        break;
    }
    case 25:
        if (moby_state_entered(moby) != 0) {
            moby->q[1] = pvars->q[0x320 / 16];
            moby->f[0xF4 / 4] = 1.57079637f;
            if (rand_below(0xA) == 0) {
                if (moby->b[0x43] != 9) {
                    moby_anim_blend_00350750(moby, 9, 0, 5);
                }
            } else if (moby->b[0x43] != 0xB) {
                moby_anim_blend_00350750(moby, 0xB, 0, 5);
            }
            pvars->f[0x328 / 4] = raycast_down_height_front(&pvars->b[0x320], 0, 0, 0.5f);
            initialize_moby_transform_history(moby, &pvars->b[0x480]);
            moby_trail_add(&pvars->b[0x480], 0x20, 1, D_L01_001DD4D4);
            moby_trail_add(&pvars->b[0x480], 0x18, 2, D_L01_001DD4D4);
            moby_trail_add(&pvars->b[0x480], 0x10, 3, D_L01_001DD4D4);
            moby_trail_add(&pvars->b[0x480], 8, 4, D_L01_001DD4D4);
            if (level_current == 0xD) {
                level_l01_sound_play(0x13, 0, moby, 0);
            }
        }
        pvars->f[0x300 / 4] += tyhrranoid_warp_fall_acceleration;
        if (pvars->f[0x300 / 4] < tyhrranoid_warp_fall_speed_limit) {
            pvars->f[0x300 / 4] = tyhrranoid_warp_fall_speed_limit;
        }
        qzero(&s20);
        s20.z = pvars->f[0x300 / 4];
        walker_move_by(moby, &s20);
        update_moby_transform_history(&pvars->b[0x480], D_L01_001DD4D8);
        s30.x = fast_cos(moby->f[0xF8 / 4]) * 0.5f;
        s30.y = fast_sin(moby->f[0xF8 / 4]) * 0.5f;
        s30.z = 0.0f;
        vec_add_ba(&s30, &s30, &moby->q[1]);
        if (ball_damage_pushed(moby, 0.5f, &s30, 0x2000001, 1.0f, 1.0f, 0, 1, 0) != 0
            && (u8 *)coll_hit_moby[0] == hero_00350750.ptr[0x25C0 / 4]) {
            hero_00350750.h[0x1DE / 2] = 0x32;
        }
        if (moby->f[0x18 / 4] <= pvars->f[0x328 / 4]) {
            moby_set_state_00350750(moby, 0x1A, -1);
        }
        break;
    case 26:
        if (moby_state_entered(moby) != 0) {
            clear_moby_transform_history(&pvars->b[0x480]);
            death_list_add_00350750(moby, 0, tyhrranoid_one_eyed_death_callback_00350750);
        }
        break;
    }
    vec_sub_ab(&s20, &previous_position, &moby->q[1]);
    /* Count up when it moved less than half of pvars +0x98 (probably its top speed), down
       otherwise. */
    if (vec_length(&s20) < pvars->f[0x98 / 4] * 0.5f) {
        pvars->i[0x3A0 / 4]++;
    } else {
        pvars->i[0x3A0 / 4]--;
    }
    tyhrranoid_one_eyed_end_frame_00350750(moby);
}
/* localdecomp:end func_L01_00350750 */

/* localdecomp:start func_L01_00352950 */
extern void tyhrranoid_one_eyed_death_callback_00352950(s32 a);
extern void tyhrranoid_alert_group(TyhrranoidGroupMember *o);
extern void tyhrranoid_one_eyed_killed(TyhrranoidKilledMoby *m);
extern s32 tyhrranoid_one_eyed_init(S_351E18m *m);
extern void moby_update_bounds(S_351E18m *m);
extern f32 vec_distance_squared(void *a, void *b);
extern void moby_ground_probe(S_351E18m *m);
extern void death_list_add(S_351E18m *m, s32 a, void *b);
extern void enemy_infection_update(S_351E18m *m, void *a, s32 b);
extern s32 enemy_take_hit_from_pvars(S_351E18m *m, s32 a, s32 b, s32 c);
extern void enemy_roster_add(S_351E18m *m, s32 a);
extern void enemy_find_target(S_351E18m *m, s32 a1, f32 f12, f32 f13, void *a2, s32 a3, s32 t0, s32 t1, f32 f14, s32 t2, s32 t3, s32 s0, s32 s8);
extern s32 level_current;
extern s32 frame_counter;
extern u8 camera_transform[];
/* Damage and awareness step run first in the One-Eyed Tyhrranoid's update. It initializes the
   moby, handles death, leaving the level bounds, infection and target search, and returns 1 when
   the rest of the update must be skipped. */
s32 tyhrranoid_one_eyed_perceive(S_351E18m *moby) {
    S_351E18v *pvars = moby->x68;
    s32 i;
    s32 j;

    if (moby->x20 == 0 && tyhrranoid_one_eyed_init(moby) != 0) {
        return 1;
    }
    if (pvars->x30 > 0.0f) {
        for (i = 0; i < 8; i++) {
            if (pvars->x3F0[i] != 0) {
                pvars->x3F0[i]->x98 = pvars->x3F0[i]->x24->x10;
                moby_update_bounds(pvars->x3F0[i]);
            }
        }
    }
    if ((moby->x34 ^ 1) & 1) {
        if (moby->x31 != 0 && vec_distance_squared(camera_transform, &moby->x10) < 576.0f) {
            moby_ground_probe(moby);
            moby->x6F = 22;
        }
    }
    if (pvars->x3E == 2) {
        ((void (*)(S_351E18m *moby))tyhrranoid_one_eyed_killed)(moby);
        return 1;
    }
    if (moby->x18 <= 79.0f && pvars->x240 != 0 && level_current == 1) {
        ((void (*)(S_351E18m *moby))tyhrranoid_one_eyed_killed)(moby);
        death_list_add(moby, 0, ((void (*)(void))tyhrranoid_one_eyed_death_callback_00352950));
        return 1;
    }
    if (moby->x10 < 2.0f || moby->x10 > 1021.0f || moby->x14 < 2.0f || moby->x14 > 1021.0f || moby->x18 < 2.0f || moby->x18 > 1021.0f) {
        return 1;
    }
    enemy_infection_update(moby, &pvars->x30, 0);
    if (enemy_take_hit_from_pvars(moby, 0, 0, 0) != 0) {
        for (j = 0; j < 8; j++) {
            if (pvars->x3F0[j] != 0) {
                pvars->x3F0[j]->x98 = 0;
                moby_update_bounds(pvars->x3F0[j]);
            }
        }
        ((void (*)(S_351E18m *moby))tyhrranoid_alert_group)(moby);
    }
    if (pvars->x5E != 0) {
        ((void (*)(S_351E18m *moby))tyhrranoid_one_eyed_killed)(moby);
        return 1;
    }
    if (((*(unsigned long *)&moby->x30 & 0x104100000000UL) != 0x4100000000UL || moby->x98 != 0) && pvars->x30 > 0.0f && moby->x95 != 0) {
        if (pvars->x5F != 0) {
            enemy_roster_add(moby, 5);
        } else if (level_current != 9 || (u8)(moby->x95 - 3) < 2) {
            enemy_roster_add(moby, 3);
        }
    }
    if ((moby->xB2 + 8) % 8 != frame_counter % 8) {
        return 0;
    }
    if (pvars->x5F != 0) {
        if (moby->x95 == 1) {
            enemy_find_target(moby, pvars->x2D0, pvars->x2D4, 10.0f, pvars->x310, 0, 0, 0, 1.0f, 3, 0, 0, 0);
        } else {
            enemy_find_target(moby, pvars->x2D8, pvars->x2DC, 10.0f, pvars->x310, 0, 0, 0, 1.0f, 3, 0, 0, 0);
        }
    } else if (moby->x95 == 1 || (moby->x95 == 7 && (pvars->x340 & 0xFFFFFFFF00000000UL))) {
        if (pvars->x3E4 != 0) {
            enemy_find_target(moby, pvars->x2D0, pvars->x2D4, 10.0f, pvars->x310, 0, 0, 0, 1.0f, 2, 0, 0, 0);
        } else {
            enemy_find_target(moby, pvars->x2D0, pvars->x2D4, 10.0f, pvars->x310, 0, 0, 0, 1.0f, 1, pvars->x5E4 != 0, 0, 0);
        }
    } else {
        if (pvars->x3E4 != 0) {
            enemy_find_target(moby, pvars->x2D8, pvars->x2DC, 10.0f, pvars->x310, 0, 0, 0, 1.0f, 2, 0, 0, 0);
        } else {
            enemy_find_target(moby, pvars->x2D8, pvars->x2DC, 10.0f, pvars->x310, 0, 0, 0, 1.0f, 1, pvars->x5E4 != 0, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00352950 */

/* localdecomp:start func_L01_00352E60 */
typedef int u128_00352E60 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x34];
    u16 x34;
    u8 pad36[0x62];
    s32 x98;
    u8 pad9C[0x0E];
    s16 xAA;
    u8 padAC[0x54];
} TyhrranoidHelperMoby;
extern s32 rand_int(s32, s32);
extern void path_node_collect(u8 *, u8 *, s32, u8 *);
extern f32 rand_range_signed(f32, f32);
extern void walker_set_params(u8 *, f32, f32, f32, f32);
extern Class19E1Interface *class_vtable_get_kind0(s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_sounds_stop(u8 *, s32);
extern s32 level_current;
extern u8 *moby_array;
extern u8 *moby_array_end;

typedef struct {
    u8 pad0[0x17C];
    f32 f17C, f180, f184, f188, f18C;
    u8 pad190[0x10];
    f32 f1A0;
    u8 pad1A4[5];
    u8 b1A9;
    s16 h1AA;
    u8 pad1AC[0x2C];
    u8 b1D8, b1D9, b1DA, b1DB;
} TyhrranoidMoveSettings;

/* First-frame setup of the One-Eyed Tyhrranoid: random scale and health, up to eight
   nearby-class mobys (classes 0x1BAF, 0x1BBE, 0x1E8D) hidden and remembered, movement and attack
   settings, and the starting state. Always returns 0. */
s32 tyhrranoid_one_eyed_init(S_351E18m *m) {
    u8 *moby = (u8 *)m;
    u8 *pvars = *(u8 **)(moby + 0x68);
    TyhrranoidMoveSettings *state = (TyhrranoidMoveSettings *)pvars;
    TyhrranoidHelperMoby *other;
    s32 helper_count;
    s32 k;
    f32 a, b, r;
    Class19E1Interface *t;
    u8 **helpers;
    u8 *nav_block;
    u8 *path_slot;
    if (rand_below(2)) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    moby[0x30] = 0x40;
    helper_count = 0;
    nav_block = pvars + 0x410;
    path_slot = pvars + 0x3E8;
    r = rand_range(1.25f, 1.5f);
    helpers = (u8 **)(pvars + 0x3F0);
    *(f32 *)(pvars + 0x5D4) = r;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * r;
    *(s16 *)(pvars + 0x5DC) = 0x19;
    *(s16 *)(pvars + 0x5DE) = 0;
    for (k = 7; k >= 0; k--) {
        helpers[k] = 0;
    }
    for (other = (TyhrranoidHelperMoby *)moby_array; (u8 *)other < moby_array_end; other++) {
        if (other->xAA == 0x1BAF || other->xAA == 0x1BBE || other->xAA == 0x1E8D) {
            helpers[helper_count] = (u8 *)other;
            other->x98 = 0;
            other->x34 = (other->x34 | 0x41) & 0xEFFF;
            moby_sounds_stop((u8 *)other, 1);
            helper_count++;
            if (helper_count >= 8) {
                break;
            }
        }
    }
    if (*(s32 *)(pvars + 0x240) != 0 && level_current == 1) {
        *(s32 *)(pvars + 0x478) = level_current;
    } else {
        *(s32 *)(pvars + 0x478) = 0;
    }
    *(s32 *)(pvars + 0x3E8) = 0;
    path_node_collect(moby, nav_block, 12, path_slot);
    *(u128_00352E60 *)(pvars + 0x2F0) = *(u128_00352E60 *)(moby + 0x10);
    *(u128_00352E60 *)(pvars + 0x310) = *(u128_00352E60 *)(moby + 0x10);
    *(f32 *)(pvars + 0x308) = rand_range_signed(0.0f, 15.0f) * 0.01745329238474369f;
    pvars[0x170] = 0x10;
    pvars[0x1A8] = 4;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    if (rand_below(2)) {
        pvars[0x176] = 7;
        pvars[0x1D3] = 0x11;
        pvars[0x1D2] = 0xB;
    } else {
        pvars[0x176] = 8;
        pvars[0x1D3] = 0x13;
        pvars[0x1D2] = 0xA;
    }
    state->f17C = 0.3f;
    state->f180 = 0.020000001415610313f;
    state->f184 = 0.010000000707805157f;
    state->f188 = 0.014000000432133675f;
    state->f18C = 0.000800000037997961f;
    state->b1DA = 4;
    state->b1DB = 0xFF;
    state->b1D8 = 0;
    state->b1D9 = 0;
    state->b1A9 = 1;
    state->f1A0 = m->x18 - 10.0f;
    if (level_current == 12) {
        state->h1AA = 0x280B;
    }
    b = 0.5f;
    a = 1.0f;
    *(f32 *)(pvars + 0x78) = b;
    *(f32 *)(pvars + 0x7C) = a;
    *(f32 *)(pvars + 0x70) = 0.4f;
    *(f32 *)(pvars + 0x74) = 0.25f;
    *(f32 *)(pvars + 0x80) = 1.3962633609771729f;
    *(f32 *)(pvars + 0xA0) = 0.3490658402442932f;
    *(f32 *)(pvars + 0x9C) = 0.002f;
    walker_set_params(moby, 0.004800000227987766f, 0.08000000566244125f, 0.005026548635214567f, 0.12566371262073517f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(f32 *)(pvars + 0x30) = a;
        *(s16 *)(pvars + 0x34) = 1;
    }
    *(f32 *)(pvars + 0x40) = b;
    pvars[0x38] = 0;
    pvars[0x39] = 1;
    pvars[0x3E] = 1;
    pvars[0x5E] = 0;
    pvars[0x5F] = 0;
    *(s32 *)(pvars + 0x2E0) = 0;
    *(s16 *)(pvars + 0x2E4) = 0;
    *(s16 *)(pvars + 0x2E6) = 0;
    *(s32 *)(pvars + 0x2E8) = 0;
    *(s32 *)(pvars + 0x330) = 0;
    if (*(s32 *)(pvars + 0x47C) != 0) {
        pvars[0x3F] = 0;
        pvars[0x64] = 0;
    }
    if (*(f32 *)(pvars + 0x2DC) < *(f32 *)(pvars + 0x2D4)) {
        *(f32 *)(pvars + 0x2DC) = *(f32 *)(pvars + 0x2D4) + *(f32 *)(pvars + 0x2D4);
    }
    if (*(s32 *)(pvars + 0x240) != 0) {
        moby[0x62] = 0;
    }
    if (level_current == 1) {
        s32 h = *(s16 *)(moby + 0xB2);
        if (h == 10) {
            moby[0x62] = 0;
        } else if (h == 12 || h == 14 || h == 16 || h == 0x255 || h == 0x256) {
            moby[0x62] = 0;
        }
    }
    if (*(s32 *)(pvars + 0x240) > 0) {
        t = class_vtable_get_kind0(0x19E1, 0x6C);
        *(s32 *)(pvars + 0x240) = -1;
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        pvars[0x24E] = 0x11;
        pvars[0x24F] = 5;
        t->f0(moby);
    } else if (*(s16 *)(pvars + 0x346) != 0 || *(s32 *)(pvars + 0x47C) != 0) {
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby_set_state(moby, 0x12, 7);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
        *(s16 *)(pvars + 0x2E6) = 0xF;
    } else if (*(s16 *)(pvars + 0x344) != 0) {
        moby_set_state(moby, 0x12, 7);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
    } else if (*(s32 *)(pvars + 0x334) != -1) {
        moby_set_state(moby, 1, 0);
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, rand_int(0, 10), 0);
        }
    } else {
        moby_set_state(moby, 4, 1);
        if (moby[0x43] != 3) {
            moby_anim_blend(moby, 3, rand_int(0, 10), 0);
        }
        if (*(s32 *)(pvars + 0x340) != 0) {
            s32 x = rand_int(0, 7);
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, x << 1, 0);
            }
            moby_set_state(moby, 2, -1);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00352E60 */

/* localdecomp:start func_L01_003534C0 */



extern s32 level_current;
extern s32 skill_point_kill_count;
extern s32 skill_point_15_kill_count;
extern s32 skill_point_21_kill_count;
extern void skill_point_award(s32 id);
extern void moby_killed(TyhrranoidKilledMoby *m, s32 a, s32 b);

/* Run when a One-Eyed Tyhrranoid dies: reports the kill for weapon experience (unless pvars
   +0x47C is set) and counts the kills that unlock skill points on levels 4, 12 and 18. */
void tyhrranoid_one_eyed_killed(TyhrranoidKilledMoby *moby) {
    TyhrranoidKilledVars *pvars = moby->pVar;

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
extern void moby_update_bounds(S_351E18m *m);
extern void timer_tick(void *);
extern void timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(u8 *, void *, s32, s32, f32);

/* End-of-frame housekeeping: ticks the two timers at pvars +0x2E0 and +0x2E4, clears the
   collision of the remembered helper mobys, advances the frame count at moby +0x96 and drives
   the joint layer at pvars +0x250. */
void tyhrranoid_one_eyed_end_frame(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    u8 **helpers;
    s32 i;

    timer_tick(pvars + 736);
    helpers = (u8 **)(pvars + 1008);
    timer_tick_short(pvars + 740);
    for (i = 0; i < 8; i++) {
        if (helpers[i] != 0) {
            *(s32 *)(helpers[i] + 152) = 0;
            ((void (*)(u8 *))moby_update_bounds)(helpers[i]);
        }
    }
    if (*(u16 *)(moby + 150) < 0xFFFF) {
        *(u16 *)(moby + 150) += 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 592, 2, 1, 2.5f);
}
/* localdecomp:end func_L01_003535F0 */

/* localdecomp:start func_L01_003536A0 */


extern u16 *moby_groups[];
extern u8 *moby_array;
extern s32 moby_group_total;

extern void moby_set_triggered(TyhrranoidGroupMember *, s32);

/* Alerts the moby's group: marks it triggered, then walks the group's moby list and sets the
   alert flag in the pvars of every member of its own class and of classes 0x16E4 and 0x16E5. */
void tyhrranoid_alert_group(TyhrranoidGroupMember *moby) {
    u16 *entry;
    TyhrranoidGroupMember *member;

    if (moby->x21 == 255) {
        return;
    }
    moby_set_triggered(moby, 1);
    entry = moby_groups[moby->x21];
    while (moby->x21 != 255 && moby->x21 <= moby_group_total && entry != 0
           && ((s16)entry[-1] >= 0 || entry == moby_groups[moby->x21])) {
        member = (TyhrranoidGroupMember *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        if (member->xAA == moby->xAA) {
            member->x68->x2E8 = 1;
        } else if (member->xAA == 5861) {
            member->x68->x2F8 = 1;
        } else if (member->xAA == 5860) {
            member->x68->x2F8 = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003536A0 */

/* localdecomp:start func_L01_003537A0 */

extern Class19E1Interface *class_vtable_get_kind0(s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_sounds_stop(u8 *, s32);
extern void moby_remove(u8 *);

/* Takes the One-Eyed Tyhrranoid out of play. With pvars +0x240 set it calls the class 0x19E1
   interface (and its second entry too when the flag argument is set); with pvars +0x47C set it
   only hides the moby in state 18; otherwise it removes it. */
void tyhrranoid_one_eyed_remove(u8 *moby, s32 second_call) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (*(s32 *)(pvars + 576) != 0) {
        Class19E1Interface *vtable = class_vtable_get_kind0(6625, 108);
        vtable->f0(moby);
        if (second_call != 0) {
            vtable->f4(moby);
        }
    } else if (*(s32 *)(pvars + 1148) != 0) {
        if (moby[67] != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby_set_state(moby, 18, 7);
        *(s32 *)(moby + 152) = 0;
        *(u16 *)(moby + 52) = (*(u16 *)(moby + 52) | 0x41) & 0xEFFF;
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
typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0xAA - 0x21];
    s16 xAA;
} TyhrranoidDormantMoby;
extern s32 moby_group_total_003538A0;
__asm__(".extern D_L01_001E0058_003538A0, 16");
extern u8 *moby_array_003538A0;
__asm__(".extern D_L01_001E001C_003538A0, 16");

/* Returns the first One-Eyed Tyhrranoid in state 18 (hidden) of moby group id, or 0 when there
   is none. */
TyhrranoidDormantMoby *tyhrranoid_one_eyed_find_dormant(s32 id) {
    u16 *entry;
    TyhrranoidDormantMoby *member;

    entry = moby_groups[id];
    if ((id & 0xFF) != 0xFF && id <= moby_group_total_003538A0 && entry != 0) {
        do {
            member = (TyhrranoidDormantMoby *)(moby_array_003538A0 + ((*entry & 0x7FFF) << 8));
            if (member == 0) {
                break;
            }
            if (member->xAA == 0x16BD && member->x20 == 0x12) {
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
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) W4_353970;
typedef struct { char p0[0x10]; s32 f10; char p1[0x10]; f32 f24; char p2[0x1c]; u16 f44; } TyhrranoidMobyClass;
typedef struct TyhrranoidLeapMoby { char p0[0x24]; TyhrranoidMobyClass *f24; char p28[4]; f32 f2c; char p30[4]; u16 f34; char p36[0x32]; struct TyhrranoidLeapVars *f68; char p6c[0x2c]; s32 f98; } TyhrranoidLeapMoby;
typedef struct { char p0[0x10]; W4_353970 f10; char p1[0xa0]; W4_353970 fC0; char p2[0x20]; W4_353970 fF0; } TyhrranoidLeapTransform;
typedef struct TyhrranoidLeapVars { char p0[0xF8]; s32 f0F8; s32 f0FC; s32 f100; char p1[0x14]; f32 f118; char p2[0x2C]; s32 f148; char p3[0x1FC]; s32 f348; f32 f34C; } TyhrranoidLeapVars;
extern f32 tyhrranoid_spawn_leap_start_scale; __asm__(".extern D_L01_001DD4C0, 4");
extern f32 tyhrranoid_spawn_leap_speed; __asm__(".extern D_L01_001DD4B0, 4");
extern f32 tyhrranoid_spawn_leap_rise_speed; __asm__(".extern D_L01_001DD4B4, 4");
extern void mat3_from_euler_vu0(void *a, void *b);
extern void vec_scale(f32 f, void *a, void *b);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_anim_cut(void *o, s32 a, s32 b);

/* Puts a One-Eyed Tyhrranoid at position facing yaw and sends it leaping out of source: it is
   shown small, given forward and upward speed, and put in state 19 with animation 9. */
void tyhrranoid_one_eyed_spawn_leap(TyhrranoidLeapMoby *moby, W4_353970 *position, s32 source, f32 yaw) {
    W4_353970 rotation;
    TyhrranoidLeapVars *pvars;
    qzero(&rotation);
    pvars = moby->f68;
    rotation.z = yaw;
    ((TyhrranoidLeapTransform *)moby)->f10 = *position;
    ((TyhrranoidLeapTransform *)moby)->fF0 = rotation;
    mat3_from_euler_vu0((char *)moby + 0xC0, &rotation);
    moby->f34 = (moby->f34 & 0xFFBE);
    moby->f34 |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
    pvars->f34C = tyhrranoid_spawn_leap_start_scale;
    moby->f2c = moby->f24->f24 * tyhrranoid_spawn_leap_start_scale * *(f32 *)((char *)pvars + 0x5D4);
    pvars->f348 = source;
    vec_scale(tyhrranoid_spawn_leap_speed, (char *)pvars + 0x110, (char *)moby + 0xC0);
    pvars->f118 = tyhrranoid_spawn_leap_rise_speed;
    pvars->f148 = -1;
    pvars->f100 = 0;
    pvars->f0F8 = 0;
    pvars->f0FC = 0;
    qzero((char *)pvars + 0xC0);
    moby_set_state(moby, 0x13, 6);
    moby_anim_cut(moby, 9, 0);
}
/* localdecomp:end func_L01_00353970 */

/* localdecomp:start func_L01_00353A78 */
/* Clears the moby pointer at pvars +0x348. */
void tyhrranoid_one_eyed_clear_leap_source(u8 *moby) {
    *(int *)(*(u8 **)(moby + 104) + 840) = 0;
}
/* localdecomp:end func_L01_00353A78 */

/* localdecomp:start func_L01_00353A88 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) W4_353A88;
typedef struct { char p0[0x10]; s32 f10; char p1[0x10]; f32 f24; char p2[0x1c]; u16 f44; } C_353A88;
typedef struct Q_353A88 { char p0[0x24]; C_353A88 *f24; char p28[4]; f32 f2c; char p30[4]; u16 f34; char p36[0x32]; struct P_353A88 *f68; char p6c[0x2c]; s32 f98; } Q_353A88;
typedef struct { char p0[0x10]; W4_353A88 f10; char p1[0xa0]; W4_353A88 fC0; char p2[0x20]; W4_353A88 fF0; } R_353A88;
typedef struct P_353A88 { char p0[0xF8]; s32 f0F8; s32 f0FC; f32 f100; char p1[0x14]; f32 f118; char p2[0x2C]; s32 f148; char p3[0x1FC]; s32 f348; f32 f34C; } P_353A88;
extern f32 tyhrranoid_leap_start_scale; __asm__(".extern D_L01_001DD4C8, 4");
extern f32 tyhrranoid_leap_speed; __asm__(".extern D_L01_001DD4B8, 4");
extern f32 tyhrranoid_leap_rise_speed; __asm__(".extern D_L01_001DD4BC, 4");
extern void mat3_from_euler_vu0(void *a, void *b);
extern void vec_scale(f32 f, void *a, void *b);
extern f32 rand_range_signed(f32, f32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_anim_cut(void *o, s32 a, s32 b);

/* Puts a One-Eyed Tyhrranoid at position facing yaw and starts a leap with a slightly random
   upward speed (state 19, animation 9). */
void tyhrranoid_one_eyed_leap(Q_353A88 *moby, W4_353A88 *position, f32 yaw) {
    W4_353A88 rotation;
    P_353A88 *pvars;
    f32 zero = 0.0f;
    qzero(&rotation);
    pvars = moby->f68;
    rotation.z = yaw;
    ((R_353A88 *)moby)->f10 = *position;
    ((R_353A88 *)moby)->fF0 = rotation;
    mat3_from_euler_vu0((char *)moby + 0xC0, &rotation);
    moby->f34 = (moby->f34 & 0xFFBE);
    moby->f34 |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
    pvars->f34C = tyhrranoid_leap_start_scale;
    moby->f2c = moby->f24->f24 * tyhrranoid_leap_start_scale * *(f32 *)((char *)pvars + 0x5D4);
    pvars->f348 = 0;
    vec_scale(tyhrranoid_leap_speed, (char *)pvars + 0x110, (char *)moby + 0xC0);
    pvars->f118 = tyhrranoid_leap_rise_speed + rand_range_signed(zero, 0.03f);
    pvars->f148 = -1;
    pvars->f100 = zero;
    pvars->f0F8 = 0;
    pvars->f0FC = 0;
    qzero((char *)pvars + 0xC0);
    moby_set_state((u8 *)moby, 0x13, 6);
    moby_anim_cut(moby, 9, 0);
}
/* localdecomp:end func_L01_00353A88 */

/* localdecomp:start func_L01_00353BA8 */
extern void moby_anim_blend(u8 *a0, s32 a1, s32 a2, s32 a3);
/* Copies the settings in the source's pvars (ranges, path and group indices, and more) into the
   moby's pvars, picks the flag at +0x344 or +0x346 from the moby at pvars +0x248, and restarts
   animation 0. */
void tyhrranoid_one_eyed_copy_settings(u8 *moby, u8 *source) {
    u8 *source_vars = *(u8 **)(source + 104);
    u8 *pvars = *(u8 **)(moby + 104);
    u8 *linked_vars = *(u8 **)(*(u8 **)(pvars + 584) + 104);
    s32 mode;
    *(s32 *)(pvars + 720) = *(s32 *)(source_vars + 0);
    if (*(f32 *)(source_vars + 4) > 0.0f) {
        *(f32 *)(pvars + 724) = *(f32 *)(source_vars + 4);
    }
    *(s32 *)(pvars + 728) = *(s32 *)(source_vars + 8);
    if (*(f32 *)(source_vars + 12) > 0.0f) {
        *(f32 *)(pvars + 732) = *(f32 *)(source_vars + 12);
    }
    *(s32 *)(pvars + 824) = *(s32 *)(source_vars + 16);
    *(s32 *)(pvars + 828) = *(s32 *)(source_vars + 24);
    *(s32 *)(pvars + 832) = *(s32 *)(source_vars + 28);
    *(s32 *)(pvars + 1508) = *(s32 *)(source_vars + 136);
    *(s16 *)(pvars + 838) = 0;
    *(s16 *)(pvars + 836) = 0;
    mode = *(s32 *)(linked_vars + 120);
    if (mode != 0) {
        if (mode == 2) {
            *(s16 *)(pvars + 838) = 1;
        } else {
            *(s16 *)(pvars + 836) = 1;
        }
    }
    if (moby[67] != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L01_00353BA8 */

/* localdecomp:start func_L01_00353C68 */
/* Returns 0.4. */
f32 func_L01_00353C68(void) {
    return 0.4f;
}
/* localdecomp:end func_L01_00353C68 */

/* localdecomp:start func_L01_00353C80 */
extern void tyhrranoid_one_eyed_remove_00353C80(u8 *a0, s32 a1);
extern void func_L01_00353C80(void *p);
extern void func_L01_00353C80(void *);

 
/* Removes the One-Eyed Tyhrranoid with `tyhrranoid_one_eyed_remove`, without the second interface call. */
void func_L01_00353C80(void *moby) {
    ((void (*)(void *, s32))tyhrranoid_one_eyed_remove_00353C80)(moby, 0);
}
/* localdecomp:end func_L01_00353C80 */

/* localdecomp:start func_L01_00353CA0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V353CA0;

extern s32 rand_int(s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_set_state_00353CA0(u8 *, s32, s32);
extern void teleport_fade_start_00353CA0(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);

/* Warps a One-Eyed Tyhrranoid to position: restores its collision and animation, drops it to the
   ground, enters state 24 or 2 and plays the warp effect. */
void tyhrranoid_one_eyed_warp_in(u8 *moby, V353CA0 *target) {
    u8 *class_data;
    V353CA0 *position = (V353CA0 *)(moby + 0x10);
    V353CA0 copy = *target;

    *position = copy;
    *(u16 *)(moby + 0x34) &= 0xFFBC;
    class_data = *(u8 **)(moby + 0x24);
    *(u16 *)(moby + 0x34) |= *(u16 *)(class_data + 0x44) & 0x1000;
    *(s32 *)(moby + 0x98) = *(s32 *)(class_data + 0x10);
    if (moby[0x43] != 0) {
        moby_anim_blend(moby, 0, rand_int(0, 10), 0);
    }
    *(f32 *)(moby + 0x18) = raycast_down_height_front(position, 0, 0, 0.5f);
    if (moby[0x95] == 9) {
        moby_set_state_00353CA0(moby, 0x18, -1);
    } else {
        moby_set_state_00353CA0(moby, 2, 1);
    }
    moby[0x31] = 0;
    *(u16 *)(moby + 0x34) |= 1;
    teleport_fade_start_00353CA0(moby, moby + 0x10, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0x80FF40, 0x108F10);
}
/* localdecomp:end func_L01_00353CA0 */

/* localdecomp:start func_L01_00353DC8 */
extern f32 vec_distance_squared(void *a, void *b);

/* Returns 1 when target is the Tyhrra-Guise (class 0x173B) within 5 units of the moby and
   playing animation 18. */
s32 tyhrranoid_sees_guise(u8 *moby, u8 *target) {
    s32 sees = 0;
    if (target != 0 && moby != 0 && *(s16 *)(target + 170) == 5947) {
        if (((f32 (*)(u8 *moby, u8 *target))vec_distance_squared)(target + 16, moby + 16) < 25.0f) {
            sees = target[67] == 18;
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
void *func_L01_00353E58(int a0, int selector, int *size) {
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
