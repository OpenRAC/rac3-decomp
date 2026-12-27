#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/movie/hide_in_cutscene_update.h"
#include "pvars/shared_movie.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/shared_movie_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/gameplay_types.h"
#include "structs/movie_types.h"
#include "structs/cuboid.h"
#include "structs/particle.h"

typedef struct {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ s32 moby_index;
    /* 0x64 */ s32 cuboid_index;
} GalacticRangerThrowSettings;
typedef struct {
    /* 0x000 */ u8 pad[0x47C];
    /* 0x47C */ s32 blend_ticks;
    /* 0x480 */ u8 pad480[0x10];
    /* 0x490 */ u8 report;
    /* 0x491 */ u8 locked;
    /* 0x492 */ u8 pad492[0x4A0 - 0x492];
    /* 0x4A0 */ vu0_q target;
} GalacticRangerOrderVars;
typedef struct M_3CC220 M_3CC220;
typedef struct {
    u8 pad0[0xB0];
    u8 unk_B0[0xC4 - 0xB0];
    M_3CC220 *tgt;
    u8 padC8[0xD4 - 0xC8];
    f32 unk_D4;
} V_3CC220;
struct M_3CC220 {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0x68 - 0x36];
    V_3CC220 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 oclass;
};


typedef struct {
    u8 pad0[0x491];
    u8 locked;
    u8 pad492[0x550 - 0x492];
    u8 *torso;
} GalacticRangerTeleportVars;

/* localdecomp:start func_L01_003C8DE8 */

extern s32 game_mode_in_cutscene(void);
extern void moby_set_state(struct Moby *, s32, s32);

/* Update of a moby that is hidden during cutscenes: state 0 is shown, state 1 hidden. */
void hide_in_cutscene_update(struct Moby *moby) {
    u8 state = moby->state;

    switch (state) {
    case 0:
        if (game_mode_in_cutscene() != 0) {
            moby->in_view = 0;
            moby->mode_flags |= 1;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (game_mode_in_cutscene() == 0) {
            moby->in_view = state;
            moby->mode_flags &= ~1;
            moby_set_state(moby, 0, -1);
        }
        break;
    }
}
/* localdecomp:end func_L01_003C8DE8 */

/* localdecomp:start func_L01_003C8E90 */
/* Returns 0x560, probably the size of the Galactic Ranger's pvar block. */
int galactic_ranger_vars_size(void) {
    return 1376;
}
/* localdecomp:end func_L01_003C8E90 */

/* localdecomp:start func_L01_003C8E98 */
#include "vu0.h"
extern s32 game_mode_current;
extern s32 level_current;
extern u8 zero_vector[8];
extern s32 frame_counter;
extern void galactic_ranger_take_damage(u8 *);
extern void moby_sounds_stop(u8 *, s32);
extern void class_sounds_stop(s32, u8 *);
extern s32 moby_state_entered(u8 *);
extern void controller_set_action_done(u8 *, s32);
extern void controller_retire(u8 *, s32);
extern void galactic_ranger_torso_follow(struct Moby *, int, int, int, float);
extern void galactic_ranger_fire(u8 *);
extern void galactic_ranger_hover(u8 *, struct GalacticRangerHoverVars *);
extern void galactic_ranger_jets_draw(u8 *);
extern void galactic_ranger_jets_smoke(u8 *, struct GalacticRangerOrderVars *);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void walker_set_params(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern void walker_step_in_place(u8 *);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 anim_frame_reached(void *, f32);
extern f32 rand_range_signed(f32, f32);
extern void moby_anim_blend(struct Moby *, int, int, int);
extern void vec_scale(f32 *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 walker_jump_step(void *, f32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void draw_callback_add(void *, void *);
extern void moby_point_position(u8 *, s32, f32 *);
extern void moby_joint_matrix(void *, s32, void *);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void nitro_charge_spawn(void *, void *, s32, s32, s32);
extern s32 random_next(void);
extern struct Moby *explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_play_sound(s32, s32, u8 *);
extern s32 enemy_knockback_update(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ f32 unk_74;
} HideInCutsceneUpdateWalker;

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ f32 unk_74;
} HideInCutsceneUpdateWalkerAim;

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ f32 unk_74;
} HideInCutsceneUpdateWalkerThrow;

typedef struct {
    /* 0x00 */ u8 pad_00[0x88];
    /* 0x88 */ f32 unk_88;
} GalacticRangerRecordUnk68;


/*
 * Update of the Galactic Ranger's legs, which carry the torso moby (pvars +0x550). Each state
 * plays a sequence on both: idling, walking, running, turning and shooting, jet-pack flight,
 * throwing a charge, knockback and death. When the byte at pvars +0x490 is set it reports back to
 * its owner as sequences progress.
 */
void galactic_ranger_update(u8 *moby) {
    vu0_v4 throw_velocity;
    vu0_v4 throw_from;
    vu0_v4 to_target;
    vu0_v4 mtx[4];
    struct GalacticRangerOrderVars *vars;
    u8 *walker;
    u8 *walker_aim;
    u8 *walker_throw;
    struct GalacticRangerClassData2 *class_data;
    f32 *p;
    f32 sc;
    f32 up;
    s32 turning;
    s32 knock;
    s32 started;
    f32 f9;
    f32 f10;
    f32 f11;
    f32 f14;
    f32 f15;
    f32 f16;
    f32 f24;
    f32 f25;
    f32 yaw;

    galactic_ranger_take_damage(moby);
    vars = ((struct Moby *)moby)->pvar;
    if (game_mode_current == 2 && ((struct Moby *)moby)->state != 3) {
        ((struct Moby *)moby)->collision = 0;
        ((struct Moby *)moby)->mode_flags = (((struct Moby *)moby)->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (vars->torso != 0) {
            ((struct GalacticRangerRecord3 *)vars->torso)->unk_34 |= 0x41;
            ((struct GalacticRangerRecord3 *)vars->torso)->unk_34 &= 0xEFFF;
            ((struct GalacticRangerRecord3 *)vars->torso)->unk_98 = 0;
            moby_sounds_stop((u8 *)vars->torso, 1);
            class_sounds_stop(1, (u8 *)vars->torso);
        }
        return;
    }
    if (game_mode_in_cutscene() == 0 && ((struct Moby *)moby)->state != 3) {
        class_data = (struct GalacticRangerClassData2 *)((struct Moby *)moby)->pclass;
        ((struct Moby *)moby)->mode_flags &= ~0x41;
        ((struct Moby *)moby)->mode_flags |= class_data->mode_flags & 0x1000;
        ((struct Moby *)moby)->collision = class_data->collision;
        if (vars->torso != 0) {
            ((struct GalacticRangerRecord3 *)vars->torso)->unk_34 &= ~0x41;
            ((struct GalacticRangerRecord3 *)vars->torso)->unk_34 |= ((struct GalacticRangerRecord2 *)((struct GalacticRangerRecord3 *)vars->torso)->unk_24)->unk_44 & 0x1000;
            ((struct GalacticRangerRecord3 *)vars->torso)->unk_98 = ((struct GalacticRangerRecord2 *)((struct GalacticRangerRecord3 *)vars->torso)->unk_24)->unk_10;
        }
    }
    switch (((struct Moby *)moby)->state) {
    case 0:
        ((struct Moby *)moby)->collision = 0;
        ((struct Moby *)moby)->mode_flags = (((struct Moby *)moby)->mode_flags | 0x43) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_set_state((struct Moby *)moby, 1, -1);
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0, 0, 0, 1.0f);
        }
        break;
    case 3:
        ((struct Moby *)moby)->collision = 0;
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0, 0, vars->blend_ticks, rand_range(0.75f, 1.0f));
        }
        if (vars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            if (vars->unk_559 != 0) {
                galactic_ranger_torso_follow((struct Moby *)moby, 0, 0, vars->blend_ticks, rand_range(0.75f, 1.0f));
            } else {
                galactic_ranger_torso_follow((struct Moby *)moby, 1, 0, vars->blend_ticks, rand_range(0.75f, 1.0f));
            }
        }
        if (vars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 5, 0, vars->blend_ticks, 1.0f);
        }
        if (vars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0xA, 0, vars->blend_ticks, 1.0f);
        }
        if (vars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 4, 0, vars->blend_ticks, 1.0f);
        }
        if (vars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            walker_set_params(moby, 0.0028000001f, 0.050000004f, 0.020106195f, 2.0106194f);
            galactic_ranger_torso_follow((struct Moby *)moby, 6, 0, vars->blend_ticks, 1.0f);
        }
        f9 = vars->walker_speed / vars->max_speed;
        if (f9 < 0.7f) {
            f9 = 0.7f;
        }
        ((struct Moby *)moby)->anim_speed = vars->torso->anim_speed = f9 * 1.1f;
        if (vars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            walker_set_params(moby, 0.0096f, 0.15f, 0.020106195f, 2.0106194f);
            galactic_ranger_torso_follow((struct Moby *)moby, 7, 0, vars->blend_ticks, 1.0f);
        }
        f10 = vars->walker_speed / vars->max_speed;
        if (f10 < 0.7f) {
            f10 = 0.7f;
        }
        ((struct Moby *)moby)->anim_speed = vars->torso->anim_speed = f10 * 0.9f;
        if (vars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
            galactic_ranger_torso_follow((struct Moby *)moby, 6, 0, vars->blend_ticks, 1.0f);
        }
        walker = ((struct GalacticRangerRecord *)((struct Moby *)moby)->parent)->unk_68;
        if (vars->unk_558 == 0) {
            walker_step_in_place(moby);
        }
        angle_approach(moby + 0xF8, fast_atan2(vars->unk_4A0.x - ((struct Moby *)moby)->position.x, vars->unk_4A0.y - ((struct Moby *)moby)->position.y), walker + 0x74, vars->slew, vars->accel, vars->top, 0);
        f11 = (((HideInCutsceneUpdateWalker *)walker)->unk_74 / vars->top) * 6.0f;
        vars->torso->anim_speed = f11;
        ((struct Moby *)moby)->anim_speed = f11;
        if (vars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 2, 1, vars->blend_ticks, 1.0f);
        }
        if (vars->unk_558 == 0) {
            walker_step_in_place(moby);
        }
        if (anim_frame_reached((u8 *)vars->torso, 0.0f) != 0) {
            galactic_ranger_fire(moby);
        }
        if (((struct Moby *)moby)->anim_flags & 2) {
            ((struct Moby *)moby)->anim_speed = rand_range_signed(0.0f, 0.25f) + 1.0f;
        }
        if (vars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
            vars->rotation_z = ((struct Moby *)moby)->rotation.z;
            vars->target_z = 0.0f;
        }
        turning = 0;
        started = 0;
        controller_set_action_done(((struct Moby *)moby)->parent, 0);
        walker_aim = ((struct GalacticRangerRecord *)((struct Moby *)moby)->parent)->unk_68;
        if (vars->unk_558 == 0) {
            walker_step_in_place(moby);
        }
        vars->target_z = angle_sub(fast_atan2(vars->unk_4A0.x - ((struct Moby *)moby)->position.x, vars->unk_4A0.y - ((struct Moby *)moby)->position.y), vars->rotation_z);
        if (angle_between(fast_atan2(vars->unk_4A0.x - ((struct Moby *)moby)->position.x, vars->unk_4A0.y - ((struct Moby *)moby)->position.y), vars->rotation_z) > 1.0471976f) {
            turning = 1;
        }
        if (turning != 0) {
            vars->layer.target.z = angle_sub(fast_atan2(vars->unk_4A0.x - ((struct Moby *)moby)->position.x, vars->unk_4A0.y - ((struct Moby *)moby)->position.y), ((struct Moby *)moby)->rotation.z);
            if (((u8)vars->torso->anim_flags & 2) && (u8)vars->torso->cur_seq != 0) {
                moby_anim_blend((u8 *)vars->torso, 0, 0, vars->blend_ticks);
            }
            vars->torso->anim_speed = 1.0f;
        } else {
            vars->layer.target.z = vars->target_z;
            if ((u8)vars->torso->cur_seq != 2 || anim_frame_reached((u8 *)vars->torso, 6.0f) != 0) {
                moby_anim_blend((u8 *)vars->torso, 2, 0, vars->blend_ticks);
                started = 1;
            }
            vars->torso->anim_speed = 0.5f;
        }
        if (turning != 0) {
            if (((struct Moby *)moby)->cur_seq != 6) {
                moby_anim_blend((struct Moby *)moby, 6, 0, vars->blend_ticks);
            }
            if (angle_between(((struct Moby *)moby)->rotation.z, fast_atan2(vars->unk_4A0.x - ((struct Moby *)moby)->position.x, vars->unk_4A0.y - ((struct Moby *)moby)->position.y)) > 0.08726646f) {
                angle_approach(moby + 0xF8, fast_atan2(vars->unk_4A0.x - ((struct Moby *)moby)->position.x, vars->unk_4A0.y - ((struct Moby *)moby)->position.y), walker_aim + 0x74, vars->slew, vars->accel, vars->top, 0);
            } else {
                vars->rotation_z = ((struct Moby *)moby)->rotation.z;
            }
            f14 = (((HideInCutsceneUpdateWalkerAim *)walker_aim)->unk_74 / vars->top) * 6.0f;
        } else {
            if (((struct Moby *)moby)->cur_seq != 2 || anim_frame_reached(moby, 6.0f) != 0) {
                moby_anim_blend((struct Moby *)moby, 2, (u8)vars->torso->cur_key, vars->blend_ticks);
                started = 1;
            }
            f14 = vars->torso->anim_speed;
        }
        ((struct Moby *)moby)->anim_speed = f14;
        if (turning == 0 && anim_frame_reached((u8 *)vars->torso, 0.0f) != 0) {
            galactic_ranger_fire(moby);
        }
        if (((struct Moby *)moby)->cur_seq != 2 && (((struct Moby *)moby)->anim_flags & 2)) {
            ((struct Moby *)moby)->anim_speed = rand_range_signed(0.0f, 0.25f) + 1.0f;
        }
        if (vars->report != 0 && (((struct Moby *)moby)->cur_seq != 2 || started != 0)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
            galactic_ranger_torso_follow((struct Moby *)moby, 9, 0, vars->blend_ticks, 1.0f);
            vec_scale(&vars->walker_velocity.x, moby + 0xC0, (level_current == 1 && ((struct GalacticRangerRecord *)((struct Moby *)moby)->parent)->unk_B2 == 0x1A) ? 0.24000001f : 0.16000001f);
            vars->walker_velocity.z = (level_current == 1 && ((struct GalacticRangerRecord *)((struct Moby *)moby)->parent)->unk_B2 == 0x1A) ? 0.66f : 0.6f;
            vars->ground_material = -1;
            qzero(&vars->ground_normal);
            vars->unk_220 = 0;
            vars->ground_moby = 0;
            vars->walker_count = 0;
        }
        f15 = vars->walker_velocity.z - 0.012f;
        vars->walker_velocity.z = f15;
        vars->walker_velocity.x *= 0.99f;
        vars->walker_velocity.y *= 0.99f;
        if (f15 < -0.8000001f) {
            vars->walker_velocity.z = -0.8000001f;
        }
        if (((struct Moby *)moby)->position.z < ((GalacticRangerRecordUnk68 *)((struct GalacticRangerRecord *)((struct GalacticRangerRecord *)((struct Moby *)moby)->parent)->unk_B8)->unk_68)->unk_88) {
            moby_set_state((struct Moby *)moby, 0x1C, -1);
        }
        if (walker_jump_step(moby, 10.0f, 17.0f, 22.0f) != 0) {
            ((struct Moby *)moby)->anim_speed = 1.0f;
            if (vars->unk_558 == 0) {
                walker_step_in_place(moby);
            }
            if (vars->report != 0) {
                controller_set_action_done(((struct Moby *)moby)->parent, 1);
            }
        }
        break;
    case 16:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            vars->unk_484 += rand_range(-0.08726646f, 0.08726646f);
            vars->walker_velocity.x = fast_cos(vars->unk_484) * 0.20000002f;
            f16 = fast_sin(vars->unk_484) * 0.20000002f;
            vars->unk_220 = 0;
            vars->ground_moby = 0;
            qzero(&vars->ground_normal);
            vars->walker_count = 0;
            vars->walker_velocity.y = f16;
            vars->walker_velocity.z = 0.16000001f;
            vars->ground_material = -1;
            galactic_ranger_torso_follow((struct Moby *)moby, 0xE, 2, vars->blend_ticks, 1.0f);
        }
        galactic_ranger_hover(moby, vars);
        if (vars->report != 0 && anim_frame_reached(moby, 10.0f) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0xF, 0, vars->blend_ticks, 1.0f);
        }
        galactic_ranger_hover(moby, vars);
        if (vars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 18:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            vars->unk_554 = 0;
            galactic_ranger_torso_follow((struct Moby *)moby, 0x10, 0, vars->blend_ticks, rand_range(0.5f, 0.6f));
        }
        galactic_ranger_hover(moby, vars);
        if (moby_anim_frame_number(moby) > 8.0f) {
            draw_callback_add(galactic_ranger_jets_draw, moby);
            vars->unk_554 += 1;
        }
        galactic_ranger_jets_smoke(moby, vars);
        if (vars->report != 0 && anim_frame_reached(moby, 16.0f) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0x11, 0, vars->blend_ticks, 1.0f);
        }
        galactic_ranger_hover(moby, vars);
        draw_callback_add(galactic_ranger_jets_draw, moby);
        galactic_ranger_jets_smoke(moby, vars);
        break;
    case 20:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            vars->unk_554 = 0;
            vars->walker_flags &= ~1;
            galactic_ranger_torso_follow((struct Moby *)moby, 0x12, 0, vars->blend_ticks, 1.0f);
        }
        if (vars->unk_558 == 0) {
            walker_step_in_place(moby);
        }
        draw_callback_add(galactic_ranger_jets_draw, moby);
        vars->unk_554 += 1;
        galactic_ranger_jets_smoke(moby, vars);
        if (vars->report != 0 && anim_frame_reached(moby, 11.0f) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 21:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0xB, 0, vars->blend_ticks, 1.0f);
        }
        if (vars->report != 0 && anim_frame_reached(moby, 7.0f) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 22:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0xC, 0, vars->blend_ticks, 1.0f);
        }
        if (vars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 23:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0xD, 0, vars->blend_ticks, 1.0f);
        }
        if (vars->report != 0 && anim_frame_reached(moby, 7.0f) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 24:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            if (((struct Moby *)moby)->class_byte == 0) {
                walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
                galactic_ranger_torso_follow((struct Moby *)moby, 6, 0, vars->blend_ticks, 1.0f);
            } else {
                galactic_ranger_torso_follow((struct Moby *)moby, 3, 0, vars->blend_ticks, 1.0f);
            }
        }
        if (((struct Moby *)moby)->class_byte == 0) {
            walker_throw = ((struct GalacticRangerRecord *)((struct Moby *)moby)->parent)->unk_68;
            if (vars->unk_558 == 0) {
                walker_step_in_place(moby);
            }
            angle_approach(moby + 0xF8, fast_atan2(vars->unk_4A0.x - ((struct Moby *)moby)->position.x, vars->unk_4A0.y - ((struct Moby *)moby)->position.y), walker_throw + 0x74, vars->slew, vars->accel, vars->top, 0);
            f24 = (((HideInCutsceneUpdateWalkerThrow *)walker_throw)->unk_74 / vars->top) * 6.0f;
            vars->torso->anim_speed = f24;
            ((struct Moby *)moby)->anim_speed = f24;
            if (angle_between(((struct Moby *)moby)->rotation.z, fast_atan2(vars->unk_4A0.x - ((struct Moby *)moby)->position.x, vars->unk_4A0.y - ((struct Moby *)moby)->position.y)) <= 0.034906585f) {
                ((struct Moby *)moby)->class_byte = 1;
                moby_set_state((struct Moby *)moby, 0x18, -1);
            }
        } else {
            if (anim_frame_reached(moby, 15.0f) != 0) {
                moby_point_position((u8 *)vars->torso, 1, &throw_from.x);
                vec_sub_ba(&to_target, &vars->unk_4A0, moby + 0x10);
                vec_set_length(&throw_velocity, &to_target, 0.36f);
                throw_velocity.z = ballistic_launch_vz(&throw_from, &vars->unk_4A0, 0, 0.36f, -0.0044f);
                nitro_charge_spawn(&throw_from, &throw_velocity, 0, 0, 1);
            }
            if (((struct Moby *)moby)->anim_flags & 2) {
                controller_set_action_done(((struct Moby *)moby)->parent, 1);
            }
        }
        break;
    case 25:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0x13, 0, vars->blend_ticks, 1.0f);
            vars->unk_55C = frame_counter + rand_int(0xC, 0x19);
        } else {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        if (vars->unk_55C < frame_counter) {
            moby_joint_matrix((u8 *)vars->torso, 0, mtx);
            vec_scale(&throw_velocity.x, &mtx[1], 0.2f);
            vec_add_ab(&throw_velocity, &throw_velocity, &mtx[3]);
            f25 = rand_range(0.15f, 0.3f);
            explosion_spawn(&throw_velocity, f25, 0, rand_int(0, 1), 2, 0, (random_next() & 2) >> 1, 2, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430, 0x7FFFA060, 0x280000FF, 0x3064FF, 0);
            vars->unk_55C = frame_counter + rand_int(5, 0x15);
        }
        break;
    case 26:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0x14, 0, vars->blend_ticks, 1.0f);
        } else {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        *(vu0_q *)&((struct Moby *)moby)->position = *(vu0_q *)&((struct Moby *)moby)->parent->position;
        *(vu0_q *)&((struct Moby *)moby)->rotation = *(vu0_q *)&((struct Moby *)moby)->parent->rotation;
        break;
    case 27:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            if (vars->torso != 0) {
                moby_anim_blend((u8 *)vars->torso, ((struct Moby *)moby)->cur_seq, ((struct Moby *)moby)->cur_key, vars->blend_ticks);
            }
        }
        knock = enemy_knockback_update(moby, &vars->reaction.pulse.timer);
        if ((knock & 1) || vars->damage.health <= 0.0f) {
            moby_set_state((struct Moby *)moby, 0x1C, -1);
        } else if (knock & 2) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 28:
        crate_debris_spawn(moby, 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        crate_debris_spawn((u8 *)vars->torso, 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_play_sound(5, 0, (u8 *)vars->torso);
        explosion_spawn(moby + 0x10, 1.0f, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        controller_retire(((struct Moby *)moby)->parent, 1);
        break;
    }
}
#undef U8
#undef U16
#undef S16
#undef S32
#undef F32
#undef PTR
#undef Q128
/* localdecomp:end func_L01_003C8E98 */

/* localdecomp:start func_L01_003CA630 */
extern s32 controller_spawn_actor(s32);
extern s32 galactic_ranger_init(struct Moby *, u8 *);

/* Gets a Galactic Ranger moby for a spawner (`controller_spawn_actor`), sets it up and returns it. */
s32 galactic_ranger_spawn(s32 spawner) {
    s32 moby = controller_spawn_actor(spawner);
    galactic_ranger_init((u8 *)moby, (u8 *)spawner);
    return moby;
}
/* localdecomp:end func_L01_003CA630 */

/* localdecomp:start func_L01_003CA670 */
extern void moby_remove(s32);
extern void joint_layer_reset(u8 *, u8 *);
extern void controller_release_actor(u8 *);

/* Retires a Galactic Ranger: removes its torso, resets its joint layer, sets state 1 and hands
   it back to its spawner (`controller_release_actor`). */
void galactic_ranger_retire(struct Moby *moby) {
    struct GalacticRangerOrderVars *vars = moby->pvar;
    if ((s32)vars->torso != 0) {
        moby_remove((s32)vars->torso);
        vars->torso = 0;
    }
    joint_layer_reset(moby, &vars->layer);
    ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 1, -1);
    controller_release_actor(moby);
}
/* localdecomp:end func_L01_003CA670 */

/* localdecomp:start func_L01_003CA6D8 */
extern f32 challenge_health_scale_alt;
extern u8 annihilation_alt_scale_flag[];
extern f32 challenge_health_scales[];
extern s32 challenge_mode_active(void);
extern void fill_words(void *, s32, s32);
extern void moby_follow_parent(void *, void *);
extern struct Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(void *);

/* Sets up a Galactic Ranger from its spawner: collision, tuning values, health (from the
   spawner's +0x7A, scaled in challenge mode, or 30), home position and angles, and the torso
   moby (class 0x19C1) if it has none, then sets state 2. Returns 0 without doing anything when
   the moby's state is already 2 or more. */
s32 galactic_ranger_init(struct Moby *moby, u8 *spawner) {
    struct GalacticRangerOrderVars *vars;
    GalacticRangerClassData *class_data;
    GalacticRangerSpawnerVars *spawner_vars;
    s32 spawn_health;
    s32 a;
    f32 health;
    u16 fl;
    s32 scaled_health;
    f32 k15;
    f32 k02;


    if (moby->state >= 2 || moby == 0) {
        return 0;
    }
    spawner_vars = ((struct Moby *)spawner)->pvar;
    fl = ((struct Moby *)moby)->mode_flags & 0xFFBC;
    class_data = ((struct Moby *)moby)->pclass;
    ((struct Moby *)moby)->mode_flags = fl;
    vars = ((struct Moby *)moby)->pvar;
    ((struct Moby *)moby)->mode_flags = fl | (class_data->unk_44 & 0x1000);
    ((struct Moby *)moby)->collision = class_data->collision;
    vars->reaction.flags = 0;
    vars->reaction.behavior = 0xFF;
    vars->reaction.light_hit_sequence = 8;
    vars->reaction.heavy_hit_sequence = 8;
    vars->reaction.probe_range = 0.5f;
    vars->reaction.no_flinch = 1;
    vars->reaction.light_hit_key = 0;
    vars->reaction.heavy_hit_key = 0;
    vars->reaction.death_key = 0;
    vars->reaction.state = 0x1B;
    vars->reaction.hit_acceleration = 0.010000001f;
    k15 = 0.15f;
    k02 = 0.020000001f;
    vars->reaction.death_sequence = 8;
    vars->reaction.probe_offset = 0.5f;
    vars->reaction.repel = k15;
    vars->reaction.hit_fall_acceleration = 0.014f;
    vars->reaction.hit_up_speed = k02;
    vars->reaction.damping = 0.00080000004f;
    vars->reaction.finish_frame = 0xFF;
    vars->reaction.death_stop_frame = 6;
    vars->reaction.death_end_frame = 0x10;
    vars->reaction.checks_ground = 1;
    vars->walker_radius = 0.4f;
    vars->clearance = 0.3f;
    vars->step_up = 2.2f;
    vars->step_down = 2.0f;
    vars->max_slope = 1.5707964f;
    vars->turn_limit = 3.1415927f;
    vars->gravity = 0.00392f;
    vars->stop_distance = 2.0f;
    if (level_current == 4) {
        a = *(s16 *)&((struct Moby *)moby)->uid;
        if (a == 0x20 || (u16)(((struct Moby *)moby)->uid - 0x22B) < 7 || a == 0x4ED) {
            vars->walker_radius = 0.78f;
        }
    }
    vars->damage.team = 1;
    vars->damage.aim_height = 0.5f;
    vars->damage.hit_sound = 0;
    vars->damage.suckable = 0;
    spawn_health = spawner_vars->spawn_health;
    if (spawn_health != -1) {
        health = (f32)spawn_health;
        if (challenge_mode_active() != 0) {
            scaled_health = (s32)(health * ((level_current == 7 && annihilation_alt_scale_flag[0] != 0) ? challenge_health_scale_alt : challenge_health_scales[level_current]));
        } else {
            scaled_health = (s32)health;
        }
        vars->damage.max_health = scaled_health;
    } else if (vars->damage.max_health == 0 || vars->damage.health <= 0.0f) {
        if (challenge_mode_active() != 0) {
            vars->damage.max_health = (s32)(((level_current == 7 && annihilation_alt_scale_flag[0] != 0) ? challenge_health_scale_alt : challenge_health_scales[level_current]) * 30.0f);
        } else {
            vars->damage.max_health = 0x1E;
        }
    }
    vars->damage.look_distance = 0x14;
    vars->damage.look_height = 0xE;
    vars->damage.health = (f32)vars->damage.max_health;
    vars->home_pos = ((struct Moby *)moby)->position;
    vars->home_rot = ((struct Moby *)moby)->rotation;
    fill_words(&vars->layer, 0, 0x80);
    if ((s32)vars->torso == 0) {
        struct Moby *p = moby_spawn(0x19C1, 0x80);
        *(s32 *)&vars->torso = (s32)p;
        moby_follow_parent(p, moby);
    }
    ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 2, -1);
    moby_update_bounds(moby);
    return 1;
}
/* localdecomp:end func_L01_003CA6D8 */

/* localdecomp:start func_L01_003CAA80 */
extern u8 camera_transform[];
extern s32 enemy_take_hit(u8 *, u8 *, s32, s32, s32);
extern void moby_attach_to_joint(u8 *, u8 *, s32, s32);
extern f32 vec_distance_squared(u8 *, u8 *);
extern void moby_ground_probe(u8 *);
extern void joint_layer_drive(u8 *, u8 *, s32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x94];
    /* 0x94 */ u8 unk_94;
} HideInCutsceneUpdateOwnerVars;


/* Per-frame damage handling for the Galactic Ranger: takes hits (or, while its owner's owner has
   pvar +0x94 set, discards them), keeps the torso attached, probes the ground under legs and
   torso when they are drawn and within 24 units of `camera_transform`, and drives its joint layer.
   Does nothing in state 0. */
void galactic_ranger_take_damage(u8 *moby) {
    HideInCutsceneUpdateOwnerVars *owner_vars = 0;
    u8 *vars;
    if (((struct Moby *)moby)->state != 0) {
        struct Moby *owner_owner = *(u8 **)&((struct Moby *)(((struct Moby *)moby)->parent))->parent;
        vars = ((struct Moby *)moby)->pvar;
        if (owner_owner != 0) {
            owner_vars = owner_owner->pvar;
        }
        if (owner_vars == 0 || owner_vars->unk_94 == 0) {
            if (enemy_take_hit(moby, vars + 0xD0, 0, 1, 0) != 0) {
                ((struct GalacticRangerOrderVars *)vars)->damage.hit_delay = 0x4B;
            }
        } else {
            ((struct Moby *)moby)->hit = 0xFF;
        }
        if (((struct GalacticRangerOrderVars *)vars)->torso != 0) {
            ((struct GalacticRangerTakeDamageRecord *)((struct GalacticRangerOrderVars *)vars)->torso)->light = ((struct Moby *)moby)->light;
            moby_attach_to_joint(moby, ((struct GalacticRangerOrderVars *)vars)->torso, 0, 0);
            if (((struct GalacticRangerTakeDamageRecord *)((struct GalacticRangerOrderVars *)vars)->torso)->unk_31 != 0 && vec_distance_squared(camera_transform, *(u8 **)&((struct GalacticRangerOrderVars *)vars)->torso + 0x10) < 576.0f) {
                moby_ground_probe(((struct GalacticRangerOrderVars *)vars)->torso);
                ((struct GalacticRangerTakeDamageRecord *)((struct GalacticRangerOrderVars *)vars)->torso)->unk_6F = 0x16;
            }
        }
        if (((struct Moby *)moby)->in_view != 0 && vec_distance_squared(camera_transform, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            ((struct Moby *)moby)->shadow_range = 0x16;
        }
        joint_layer_drive(moby, vars + 0x4D0, 0, 0.0432f, 0.43200004f);
    }
}
/* localdecomp:end func_L01_003CAA80 */

/* localdecomp:start func_L01_003CABE8 */


/* Blends the legs to a sequence at the given speed, and the torso with them, unless the legs
   already play it. */
void galactic_ranger_torso_follow(struct Moby *m, int anim, int keyframe, int ticks, float speed) {
    struct GalacticRangerOrderVars *vars = m->pvar;

    if (m->prev_seq != anim) {
        moby_anim_blend(m, anim, keyframe, ticks);
        m->anim_speed = speed;
        if (vars->torso != 0) {
            moby_anim_blend(vars->torso, anim, keyframe, ticks);
            vars->torso->anim_speed = speed;
        }
    }
}
/* localdecomp:end func_L01_003CABE8 */

/* localdecomp:start func_L01_003CAC78 */
#include "vu0.h"
extern void moby_point_position_003CAC78(s32, s32, void *);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern void galactic_ranger_shot_spawn(void *, void *, void *, u32, u32, u32, u32, f32, f32);
extern void particle_spawn_ember(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);

/* Fires from the torso at the point in pvars +0x4A0, limited to 25 degrees either side of the
   facing, and spawns a muzzle spark. A random draw against the owner's pvar +0x84 picks an
   accurate shot or one at a point jittered by up to 0.2 on each axis. */
void galactic_ranger_fire(u8 *moby) {
    vu0_v4 muzzle, target, aim;
    struct ClassL01_003cac78Vars *vars;
    struct GalacticRangerFireOwnerVars *owner_vars;
    f32 r;

    vars = ((struct Moby *)moby)->pvar;
    owner_vars = ((struct GalacticRangerFireRecord *)((struct GalacticRangerFireRecord *)((struct Moby *)moby)->parent)->unk_B8)->owner_vars;
    target = vars->unk_4A0;
    moby_point_position_003CAC78(vars->unk_550, 0, &muzzle);
    r = rand_range(0.0f, 1.0f);
    if (r <= owner_vars->unk_84) {
        f32 ang, h;
        vec_sub_ab(&aim, &target, &muzzle);
        ang = angle_sub(fast_atan2(aim.x, aim.y), angle_add(vars->unk_518, ((struct Moby *)moby)->rotation.z));
        h = fast_atan2(vec_length_xy(&aim), aim.z);
        if (0.4363323152065277f < ang) {
            ang = 0.4363323152065277f;
        } else if (ang < -0.4363323152065277f) {
            ang = -0.4363323152065277f;
        }
        dir_from_angles(&aim, 1.0f, angle_add(angle_add(vars->unk_518, ((struct Moby *)moby)->rotation.z), ang), h);
        galactic_ranger_shot_spawn(moby, &muzzle, &aim, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, owner_vars->damage, 0.6499999761581421f);
    } else {
        f32 ang, h;
        target.x += rand_range_signed(0.0f, 0.2f);
        target.y += rand_range_signed(0.0f, 0.2f);
        target.z += rand_range_signed(0.0f, 0.2f);
        vec_sub_ab(&aim, &target, &muzzle);
        ang = angle_sub(fast_atan2(aim.x, aim.y), angle_add(vars->unk_518, ((struct Moby *)moby)->rotation.z));
        h = fast_atan2(vec_length_xy(&aim), aim.z);
        if (0.4363323152065277f < ang) {
            ang = 0.4363323152065277f;
        } else if (ang < -0.4363323152065277f) {
            ang = -0.4363323152065277f;
        }
        dir_from_angles(&aim, 1.0f, angle_add(angle_add(vars->unk_518, ((struct Moby *)moby)->rotation.z), ang), h);
        galactic_ranger_shot_spawn(moby, &muzzle, &aim, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 0.0f, 0.6499999761581421f);
    }
    particle_spawn_ember(&muzzle, zero_vector, 0x11, 0x50, 0xFF1010, 0, rand_range(8.0f, 10.0f) * 0.25f * 210000.0f, 600.0f, 0.949999988079071f, 0.0f, 0.0f);
}
/* localdecomp:end func_L01_003CAC78 */

/* localdecomp:start func_L01_003CB000 */
extern void moby_change_state(u8 *, s32, s32);

/*
 * Orders state 4: sequence 0 at a random speed. Stores report (pvars +0x490) and blend_ticks and
 * returns 1 if the state changed; does nothing and returns 0 once the ranger is locked.
 */
s32 galactic_ranger_order_idle(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 4, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB000 */

/* localdecomp:start func_L01_003CB060 */

/*
 * Orders state 5: sequence 0 or 1, by pvars +0x559, at a random speed. Stores report (pvars
 * +0x490) and blend_ticks and returns 1 if the state changed; does nothing and returns 0 once the
 * ranger is locked.
 */
s32 galactic_ranger_order_idle_variant(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 5, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB060 */

/* localdecomp:start func_L01_003CB0C0 */

/*
 * Orders state 6: plays sequence 5. Stores report (pvars +0x490) and blend_ticks and returns 1 if
 * the state changed; does nothing and returns 0 once the ranger is locked.
 */
s32 galactic_ranger_order_play_seq_5(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 6, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB0C0 */

/* localdecomp:start func_L01_003CB120 */

/*
 * Orders state 7: plays sequence 10. Stores report (pvars +0x490) and blend_ticks and returns 1 if
 * the state changed; does nothing and returns 0 once the ranger is locked.
 */
s32 galactic_ranger_order_play_seq_10(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 7, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB120 */

/* localdecomp:start func_L01_003CB180 */

/*
 * Orders state 8: plays sequence 4. Stores report (pvars +0x490) and blend_ticks and returns 1 if
 * the state changed; does nothing and returns 0 once the ranger is locked.
 */
s32 galactic_ranger_order_play_seq_4(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 8, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB180 */

/* localdecomp:start func_L01_003CB1E0 */

/*
 * Orders state 9: walking (the slower walker settings, sequence 6). Stores report (pvars +0x490)
 * and blend_ticks and returns 1 if the state changed; does nothing and returns 0 once the ranger
 * is locked.
 */
s32 galactic_ranger_order_walk(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 9, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB1E0 */

/* localdecomp:start func_L01_003CB240 */

/*
 * Orders state 10: running (the faster walker settings, sequence 7). Stores report (pvars +0x490)
 * and blend_ticks and returns 1 if the state changed; does nothing and returns 0 once the ranger
 * is locked.
 */
s32 galactic_ranger_order_run(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 10, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB240 */

/* localdecomp:start func_L01_003CB2A0 */

/*
 * Orders state 11: turns on the spot towards the target point. Stores report (pvars +0x490) and
 * blend_ticks and returns 1 if the state changed; does nothing and returns 0 once the ranger is
 * locked.
 */
s32 galactic_ranger_order_turn(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 11, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB2A0 */

/* localdecomp:start func_L01_003CB300 */

/*
 * Orders state 12: shoots in place (sequence 2). Stores report (pvars +0x490) and blend_ticks and
 * returns 1 if the state changed; does nothing and returns 0 once the ranger is locked.
 */
s32 galactic_ranger_order_shoot(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 12, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB300 */

/* localdecomp:start func_L01_003CB360 */

/*
 * Orders state 14: turns to the target point and shoots. Stores report (pvars +0x490) and
 * blend_ticks and returns 1 if the state changed; does nothing and returns 0 once the ranger is
 * locked.
 */
s32 galactic_ranger_order_aim_and_shoot(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 14, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB360 */

/* localdecomp:start func_L01_003CB3C0 */

/*
 * Orders state 15: falling under gravity with a drifting start velocity; it dies if it drops below
 * the height its owner gives. Stores report (pvars +0x490) and blend_ticks and returns 1 if the
 * state changed; does nothing and returns 0 once the ranger is locked.
 */
s32 galactic_ranger_order_fall(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 15, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB3C0 */

/* localdecomp:start func_L01_003CB420 */

/*
 * Orders state 16: drifts off in a random direction (sequence 14). Stores report (pvars +0x490)
 * and blend_ticks and returns 1 if the state changed; does nothing and returns 0 once the ranger
 * is locked.
 */
s32 galactic_ranger_order_take_off(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 16, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB420 */

/* localdecomp:start func_L01_003CB480 */

/*
 * Orders state 17: hover flight with sequence 15. Stores report (pvars +0x490) and blend_ticks and
 * returns 1 if the state changed; does nothing and returns 0 once the ranger is locked.
 */
s32 galactic_ranger_order_hover(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 17, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB480 */

/* localdecomp:start func_L01_003CB4E0 */

/*
 * Orders state 18: hover flight with jet flames (sequence 16). Stores report (pvars +0x490) and
 * blend_ticks and returns 1 if the state changed; does nothing and returns 0 once the ranger is
 * locked.
 */
s32 galactic_ranger_order_ignite_jets(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 18, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB4E0 */

/* localdecomp:start func_L01_003CB540 */

/*
 * Orders state 19: hover flight with jet flames (sequence 17). Stores report (pvars +0x490) and
 * blend_ticks and returns 1 if the state changed; does nothing and returns 0 once the ranger is
 * locked.
 */
s32 galactic_ranger_order_jet_fly(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 19, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB540 */

/* localdecomp:start func_L01_003CB5A0 */

/*
 * Orders state 20: jet flames with sequence 18. Stores report (pvars +0x490) and blend_ticks and
 * returns 1 if the state changed; does nothing and returns 0 once the ranger is locked.
 */
s32 galactic_ranger_order_shut_down_jets(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 20, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB5A0 */

/* localdecomp:start func_L01_003CB600 */

/*
 * Orders state 21: plays sequence 11. Stores report (pvars +0x490) and blend_ticks and returns 1
 * if the state changed; does nothing and returns 0 once the ranger is locked.
 */
s32 galactic_ranger_order_play_seq_11(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 21, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB600 */

/* localdecomp:start func_L01_003CB660 */

/*
 * Orders state 22: plays sequence 12. Stores report (pvars +0x490) and blend_ticks and returns 1
 * if the state changed; does nothing and returns 0 once the ranger is locked.
 */
s32 galactic_ranger_order_play_seq_12(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 22, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB660 */

/* localdecomp:start func_L01_003CB6C0 */

/*
 * Orders state 23: plays sequence 13. Stores report (pvars +0x490) and blend_ticks and returns 1
 * if the state changed; does nothing and returns 0 once the ranger is locked.
 */
s32 galactic_ranger_order_play_seq_13(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    moby_change_state(moby, 23, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB6C0 */

/* localdecomp:start func_L01_003CB720 */
extern struct Moby *moby_array;
extern Cuboid *level_cuboids_l01;


/*
 * Orders state 24, a charge throw. The target point (pvars +0x4A0) comes from the moby or else the
 * cuboid that the owner's owner names at pvars +0x60 and +0x64. Stores report and blend_ticks;
 * returns 1 if the state changed, 0 once the ranger is locked.
 */
s32 galactic_ranger_order_throw(struct Moby *moby, s32 report, s32 blend_ticks) {
    GalacticRangerOrderVars *vars = moby->pvar;
    GalacticRangerThrowSettings *owner_vars = *(struct Moby **)&*(struct Moby **)&moby->parent->parent->pvar;
    u8 old_state = moby->state;

    if (vars->locked) {
        return 0;
    }
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    if (moby->state != 24) {
        if (owner_vars->moby_index != -1) {
            vars->target = *(vu0_q *)&((struct Moby *)((u8 *)moby_array + (owner_vars->moby_index << 8)))->position;
        } else if (owner_vars->cuboid_index != -1) {
            vars->target = *(vu0_q *)&((Cuboid *)((u8 *)level_cuboids_l01 + (owner_vars->cuboid_index << 7)))->position;
        }
        moby->class_byte = 0;
        ((void (*)(struct Moby *, s32, s32))moby_set_state)(moby, 24, -1);
    }
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB720 */

/* localdecomp:start func_L01_003CB7E0 */
/*
 * Orders state 25: sequence 19 with small explosions at random intervals. Stores report (pvars
 * +0x490) and blend_ticks and returns 1 if the state changed; does nothing and returns 0 once the
 * ranger is locked.
 */
s32 galactic_ranger_order_spark_explosions(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) return 0;
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 25, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB7E0 */

/* localdecomp:start func_L01_003CB840 */
/*
 * Orders state 26: sequence 20, keeping the position and angles of its owner. Stores report (pvars
 * +0x490) and blend_ticks and returns 1 if the state changed; does nothing and returns 0 once the
 * ranger is locked.
 */
s32 galactic_ranger_order_follow_owner(struct Moby *moby, s32 report, s32 blend_ticks) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    u8 old_state = moby->state;
    if (vars->unk_491 != 0) {
        return 0;
    }
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    ((void (*)(u8 *moby, s32 report, s32 blend_ticks))moby_set_state)(moby, 26, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L01_003CB840 */

/* localdecomp:start func_L01_003CB8A0 */
/* Returns whether the ranger is in state 27, the knockback state. */
s32 galactic_ranger_is_knocked_back(struct Moby *moby) {
    return moby->state == 27;
}
/* localdecomp:end func_L01_003CB8A0 */

/* localdecomp:start func_L01_003CB8B0 */
/* Returns 1 if the ranger is dead (state 28) or gone (null, or state 253 or 254). */
s32 galactic_ranger_is_dead(struct Moby *moby) {
    u8 state = moby->state;
    s32 dead = 0;
    if (state == 28 || moby == 0 || state == 254 || state == 253) {
        dead = 1;
    }
    return dead;
}
/* localdecomp:end func_L01_003CB8B0 */

/* localdecomp:start func_L01_003CB8E8 */
extern void teleport_fade_start(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);

/* Teleports the ranger in: starts the fade effect on the legs, and on the torso placed at the
   legs' point 0, each keeping the legs' angles. */
void galactic_ranger_teleport_in(u8 *moby) {
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    f32 torso_pos[4];

    teleport_fade_start(moby, moby + 0x10, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
    if (vars->torso != 0) {
        moby_point_position(moby, 0, torso_pos);
        teleport_fade_start((u8 *)vars->torso, (u8 *)torso_pos, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
    }
}
/* localdecomp:end func_L01_003CB8E8 */

/* localdecomp:start func_L01_003CB9B0 */

/* Teleports the ranger out: starts the vanishing fade effect on legs and torso, locks it against
   further orders and sets state 3. */
void galactic_ranger_teleport_out(struct Moby *moby) {
    GalacticRangerTeleportVars *vars = (GalacticRangerTeleportVars *)*(u8 **)&moby->pvar;

    teleport_fade_start((u8 *)moby, &moby->position, &moby->rotation, 1, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
    teleport_fade_start(vars->torso, vars->torso + 0x10, vars->torso + 0xF0, 1, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
    vars->locked = 1;
    ((void (*)(void *, s32, s32))moby_set_state)(moby, 3, -1);
}
/* localdecomp:end func_L01_003CB9B0 */

/* localdecomp:start func_L01_003CBA70 */

/* Hides the ranger and its torso: collision off, stops their sounds and sets the mode bits that
   keep them out of play. */
void galactic_ranger_hide(struct Moby *moby) {
    struct GalacticRangerOrderVars *vars;
    moby->collision = 0;
    moby->mode_flags |= 0x41;
    moby->mode_flags &= ~0x1000;
    vars = moby->pvar;
    moby_sounds_stop(moby, 1);
    moby->mode_flags |= 2;
    if (vars->torso != 0) {
        ((struct GalacticRangerHideRecord *)vars->torso)->unk_34 |= 0x41;
        ((struct GalacticRangerHideRecord *)vars->torso)->unk_34 &= ~0x1000;
        ((struct GalacticRangerHideRecord *)vars->torso)->unk_98 = 0;
        moby_sounds_stop(vars->torso, 1);
        ((struct GalacticRangerHideRecord *)vars->torso)->unk_34 |= 2;
    }
}
/* localdecomp:end func_L01_003CBA70 */

/* localdecomp:start func_L01_003CBB10 */
/* Returns the moby's pvar pointer. */
int galactic_ranger_get_vars(struct Moby *moby) {
    return (int)moby->pvar;
}
/* localdecomp:end func_L01_003CBB10 */

/* localdecomp:start func_L01_003CBB18 */
extern u8 galactic_ranger_interface[];

/* For kind 4, returns the ranger's table of functions at `galactic_ranger_interface` and writes 0x9C,
   probably its size; returns 0 for any other kind. */
u8 *galactic_ranger_get_interface(s32 a0, s32 kind, s32 *size) {
    if (kind == 4) {
        *size = 156;
        return galactic_ranger_interface;
    }
    return 0;
}
/* localdecomp:end func_L01_003CBB18 */

/* localdecomp:start func_L01_003CBB40 */
extern struct Hero hero;
extern void vec3_cross(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern void approach_eased_speed(f32 *, f32, f32, f32, f32);
extern f32 raycast_down_height_front(void *, s32, void *, f32);

/*
 * Flies the ranger one frame: steers its velocity (pvars +0x230) towards a point circling its home
 * position, limiting the turn and speed, sets the climb rate by state and the hero's height, moves
 * it and records the ground height.
 */
void galactic_ranger_hover(u8 *moby, struct GalacticRangerHoverVars *vars) {
    vu0_v4 goal;
    vu0_v4 to_goal;
    vu0_v4 goal_dir;
    vu0_v4 side;
    f32 x;
    f32 old_climb;
    f32 goal_distance;
    f32 height_gap;
    struct Hero *ratchet;

    goal.x = fast_cos(vars->unk_488) * vars->unk_48C;
    goal.y = fast_sin(vars->unk_488) * vars->unk_48C;
    goal.z = 0.0f;
    vec_add_ab(&goal, &goal, &vars->unk_4B0);
    old_climb = vars->unk_230.z;
    vec_sub_ab(&to_goal, &goal, moby + 0x10);
    vars->unk_230.z = 0.0f;
    to_goal.z = 0.0f;
    vec_set_length(&goal_dir, &to_goal, 1.0f);
    vec3_cross(&side, &goal_dir, moby + 0xE0);
    vec_set_length(&side, &side, 1.0f);
    x = vec3_dot(&side, &vars->unk_230);
    if (0.0014000001f < x) {
        x = 0.0014000001f;
    } else if (x < -0.0014000001f) {
        x = -0.0014000001f;
    }
    vec_set_length(&side, &side, x);
    vec_sub_ba(&vars->unk_230, &vars->unk_230, &side);
    goal_distance = vec_length_xy(&to_goal);
    x = vec_length_xy(&vars->unk_230);
    approach_eased_speed(&x, goal_distance, 0.0028000001f, 0.0016000001f, 0.120000005f);
    vec_set_length(&goal_dir, &to_goal, 0.0028000001f);
    vec_add_ab(&vars->unk_230, &vars->unk_230, &goal_dir);
    if (x < vec_length_xy(&vars->unk_230)) {
        vec_set_length(&vars->unk_230, &vars->unk_230, x);
    }
    if (moby[0x20] == 0x13) {
        vars->unk_230.z = old_climb + 0.040000003f;
        if (-0.10000001f < vars->unk_230.z)
            vars->unk_230.z = -0.10000001f;
    } else {
        vars->unk_230.z = old_climb;
        ratchet = &hero;
        if (ratchet->state == 0xB0 && (height_gap = fabs_asm(ratchet->pos.z - ((struct Moby *)moby)->position.z)) < 2.25f) {
            if (((struct Moby *)moby)->position.z < ratchet->pos.z) {
                vars->unk_230.z = old_climb - 0.020000001f;
                if (vars->unk_230.z < -0.26000002f)
                    vars->unk_230.z = -0.26000002f;
            } else {
                vars->unk_230.z = old_climb + 0.020000001f;
                if (-0.18f < vars->unk_230.z)
                    vars->unk_230.z = -0.18f;
            }
        } else if (ratchet->state == 0xB0 && 10.0f < height_gap) {
            if (((struct Moby *)moby)->position.z < ratchet->pos.z) {
                vars->unk_230.z = old_climb + 0.020000001f;
                if (-0.18f < vars->unk_230.z)
                    vars->unk_230.z = -0.18f;
            } else {
                vars->unk_230.z = old_climb - 0.020000001f;
                if (vars->unk_230.z < -0.26000002f)
                    vars->unk_230.z = -0.26000002f;
            }
        } else {
            vars->unk_230.z = vars->unk_230.z - 0.020000001f;
            if (vars->unk_230.z < -0.22000001f)
                vars->unk_230.z = -0.22000001f;
        }
    }
    vec_add_ba(moby + 0x10, moby + 0x10, &vars->unk_230);
    vars->ground_z = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
}
/* localdecomp:end func_L01_003CBB40 */

/* localdecomp:start func_L01_003CBEF0 */
extern void copy_memory_aligned(void *, void *, s32);
extern f32 rand_angle(void);
extern void matrix_from_angles(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_ring_fan(void *, s32, f32, s32, s32, s32);

/* Draw callback for the jet flames under the ranger's two points 1 and 2. In state 20 they
   shrink away over 6 frames (pvars +0x554); state 18 adds a second flame that grows and fades
   over 13. */
void galactic_ranger_jets_draw(u8 *moby) {
    vu0_v4 r;
    vu0_v4 a;
    vu0_v4 nozzle;
    vu0_v4 m1[4];
    vu0_v4 m2[4];
    vu0_v4 m3[4];
    struct GalacticRangerOrderVars *vars = ((struct Moby *)moby)->pvar;
    f32 t;
    f32 k0;
    f32 k1;
    s32 i;
    s32 colour;

    vec_scale((f32 *)&a, moby + 0xC0, -0.1f);
    a.z = a.z - 0.15f;
    qzero(&r);
    r.z = rand_angle();
    matrix_from_angles(m1, &r);
    copy_memory_aligned(m2, m1, 0x40);
    copy_memory_aligned(m3, m1, 0x40);
    if (moby[0x20] == 0x14) {
        if (vars->unk_554 >= 6)
            return;
        t = (f32)vars->unk_554 / 5.0f;
        k1 = 1.0f - t * 0.5f;
        k0 = 1.0f - t * 0.9f;
        vec_scale((f32 *)&m1[0], &m1[0], rand_range(0.9f, 1.1f) * 0.55f * k0);
        vec_scale((f32 *)&m1[1], &m1[1], rand_range(0.9f, 1.1f) * 0.55f * k0);
        vec_scale((f32 *)&m1[2], &m1[2], rand_range(0.8f, 1.2f) * 0.45f * k1);
        vec_scale((f32 *)&m2[0], &m2[0], rand_range(0.9f, 1.1f) * 0.3f * k0);
        vec_scale((f32 *)&m2[1], &m2[1], rand_range(0.9f, 1.1f) * 0.3f * k0);
        vec_scale((f32 *)&m2[2], &m2[2], rand_range(0.8f, 1.2f) * 0.9f * k1);
        vec_scale((f32 *)&m3[0], &m3[0], rand_range(0.9f, 1.1f) * 0.15f * k0);
        vec_scale((f32 *)&m3[1], &m3[1], rand_range(0.9f, 1.1f) * 0.15f * k0);
        vec_scale((f32 *)&m3[2], &m3[2], rand_range(0.8f, 1.2f) * k1);
    } else {
        vec_scale((f32 *)&m1[0], &m1[0], rand_range(0.9f, 1.1f) * 0.55f);
        vec_scale((f32 *)&m1[1], &m1[1], rand_range(0.9f, 1.1f) * 0.55f);
        vec_scale((f32 *)&m1[2], &m1[2], rand_range(0.8f, 1.2f) * 0.45f);
        vec_scale((f32 *)&m2[0], &m2[0], rand_range(0.9f, 1.1f) * 0.3f);
        vec_scale((f32 *)&m2[1], &m2[1], rand_range(0.9f, 1.1f) * 0.3f);
        vec_scale((f32 *)&m2[2], &m2[2], rand_range(0.8f, 1.2f) * 0.9f);
        vec_scale((f32 *)&m3[0], &m3[0], rand_range(0.9f, 1.1f) * 0.15f);
        vec_scale((f32 *)&m3[1], &m3[1], rand_range(0.9f, 1.1f) * 0.15f);
        vec_scale((f32 *)&m3[2], &m3[2], rand_range(0.8f, 1.2f));
    }
    for (i = 0; i < 2; i++) {
        moby_point_position(moby, i + 1, (f32 *)&nozzle);
        vec_sub_ab(&m1[3], &nozzle, &m1[2]);
        vec_add_ab(&m1[3], &m1[3], &a);
        fx_ring_fan(m1, 0x1E, 0.0f, 0x7F00307F, 5, 1);
        vec_sub_ab(&m2[3], &nozzle, &m2[2]);
        vec_add_ab(&m2[3], &m2[3], &a);
        fx_ring_fan(m2, 0x1E, 0.0f, 0x7F00607F, 5, 1);
        vec_sub_ab(&m3[3], &nozzle, &m3[2]);
        vec_add_ab(&m3[3], &m3[3], &a);
        fx_ring_fan(m3, 0x1E, 0.0f, 0x7F00307F, 6, 1);
    }
    if (moby[0x20] == 0x12) {
        if (vars->unk_554 >= 13)
            return;
        t = (f32)vars->unk_554 / 12.0f;
        k0 = t * -0.70000005f + 1.2f;
        k1 = t * 1.6f + 0.15f;
        vec_set_length(&m1[0], &m1[0], k0 * rand_range(0.95f, 1.05f));
        vec_set_length(&m1[1], &m1[1], k0 * rand_range(0.95f, 1.05f));
        vec_set_length(&m1[2], &m1[2], k1 * rand_range(0.95f, 1.05f));
        if (t < 0.8f)
            colour = 0x7F20307F;
        else
            colour = colour_lerp(0x7F20307F, 0x7F000000, (t - 0.8f) * 5.0f);
        for (i = 0; i < 2; i++) {
            moby_point_position(moby, i + 1, (f32 *)&nozzle);
            vec_sub_ab(&m1[3], &nozzle, &m1[2]);
            vec_add_ab(&m1[3], &m1[3], &a);
            fx_ring_fan(m1, 0x1E, 0.0f, colour, 4, 1);
        }
    }
}
/* localdecomp:end func_L01_003CBEF0 */

/* localdecomp:start func_L01_003CC610 */

extern struct ParticleTypeTextures particle_type_textures;
__asm__(".extern D_L01_00221098, 16");
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* If the ground is less than 12 below the position, spawns count smoke particles on it, fainter
   from 6 up: probably dust kicked up by a jet. */
void jet_ground_smoke_spawn(s32 a0, s32 a1, vu0_v4 *position, s32 count) {
    vu0_v4 probe;
    vu0_v4 ground_point;
    vu0_v4 velocity;
    vu0_v4 *pp;
    vu0_v4 *qq;
    f32 height;
    f32 r;
    f32 t;
    s32 strength;
    struct Particle *b;

    probe = *position;
    ground_point = *position;
    t = raycast_down_height_front(&probe, 0, 0, 0.5f);
    height = probe.z - t;
    ground_point.z = t;
    if (height > 0.0f && height < 12.0f) {
        r = (height - 6.0f) / 6.0f;
        if (r > 1.0f) {
            r = 1.0f;
        } else if (r < 0.0f) {
            r = 0.0f;
        }
        strength = 127 - (s32)(r * 127.0f);
        if (strength >= 15 && count > 0) {
            pp = &ground_point;
            qq = &velocity;
            do {
                velocity.x = fast_cos(rand_angle()) * 0.040000003f;
                velocity.y = fast_sin(rand_angle()) * 0.040000003f;
                velocity.z = 0.0060000005f;
                b = particle_spawn_flame(pp, qq, 0x32, 0x303234, rand_below(3), strength, 7, 0, 63000.004f, 105000.0f, 0.0f);
                if (b != 0) {
                    b->texture = *particle_type_textures.id;
                    b->blend = 0x48;
                }
                count--;
            } while (count != 0);
        }
    }
}
/* localdecomp:end func_L01_003CC610 */

/* localdecomp:start func_L01_003CC808 */

/* Every other frame (staggered by the moby's id), spawns ground smoke below each of the ranger's
   two jet points. */
void galactic_ranger_jets_smoke(u8 *moby, struct GalacticRangerOrderVars *vars) {
    vu0_v4 nozzle;
    vu0_v4 offset;
    s32 i;

    if (((*(s16 *)&((struct Moby *)moby)->uid + frame_counter) & 1) == 0) {
        vec_scale(&offset.x, moby + 0xC0, -0.1f);
        offset.z -= 0.15f;
        for (i = 0; i < 2; i++) {
            moby_point_position(moby, i + 1, (f32 *)&nozzle);
            vec_add_ab(&nozzle, &nozzle, &offset);
            jet_ground_smoke_spawn((s32)moby, (s32)vars, (vu0_v4 *)&nozzle, 1);
        }
    }
}
/* localdecomp:end func_L01_003CC808 */

LINKER_REMNANT("asm/levels", func_L01_003CC8D0);

/* localdecomp:start func_L01_003CC8D8 */
extern void moby_fade_move(u8 *, u8 *, u8 *, struct TeleportFadeVars *, u8 *, s32, s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 collision;
} HideInCutsceneUpdatePclass;


/*
 * Update of the teleport fade effect: steps moby_fade_move on its target. When the move is done it
 * restores the target's mode and collision; a vanish-only effect instead leaves the target hidden.
 * Either way it plays a sound and removes itself.
 */
void teleport_fade_update(struct Moby *effect) {
    struct TeleportFadeVars *vars = effect->pvar;
    if (vars->unk_30 != 0 && vars->phase == 1) {
        u8 *target = effect->parent;
        ((struct Moby *)target)->opacity = 0x80;
        ((struct Moby *)target)->mode_flags = (((struct Moby *)target)->mode_flags | 1) & 0xFFFD;
        moby_play_sound(1, 0, effect);
        moby_remove((s32)effect);
    } else if (vars->phase == 2) {
        u8 *target = effect->parent;
        ((struct Moby *)target)->mode_flags = (((struct Moby *)target)->mode_flags & 0xFFBC) | 0x1000;
        ((struct Moby *)target)->collision = ((HideInCutsceneUpdatePclass *)(*(u8 **)&((struct Moby *)target)->pclass))->collision;
        moby_play_sound(0, 0, effect);
        moby_remove((s32)effect);
    } else {
        moby_fade_move(effect->parent, vars->unk_2A, &vars->phase, vars, vars->rotation, vars->fade_out, vars->fade_in, vars->frames, vars->unk_20, vars->unk_24);
    }
}
/* localdecomp:end func_L01_003CC8D8 */
