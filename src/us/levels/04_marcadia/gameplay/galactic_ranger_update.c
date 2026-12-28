#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_movie.h"
#include "structs/moby.h"
#include "common.h"

typedef struct Moby Moby;
typedef struct CutsceneHiddenMoby CutsceneHiddenMoby;

/* localdecomp:start func_L01_003C7618 */
#include "vu0.h"
extern s32 game_mode_current_us;
extern s32 level_current_us;
extern u8 zero_vector_us_l01[8];
extern s32 D_L01_001DFBC0_003C7618;
extern void galactic_ranger_take_damage_us(struct Moby *);
extern void moby_sounds_stop(void *, s32);
extern void class_sounds_stop(s32, u8 *);
extern s32 game_mode_in_cutscene(void);
extern void moby_set_state(CutsceneHiddenMoby *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern void controller_set_action_done(u8 *, s32);
extern void controller_retire(u8 *, s32);
extern void galactic_ranger_torso_follow(Moby *, int, int, int, float);
extern void galactic_ranger_fire_us(struct Moby *);
extern void galactic_ranger_hover_us(struct Moby *, struct GalacticRangerOrderVars *);
extern void galactic_ranger_jets_draw_us(u8 *);
extern void func_L01_003CAF70_003C7618(struct Moby *, struct GalacticRangerOrderVars *);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void walker_set_params(struct Moby *a0, f32 a, f32 b, f32 c, f32 d);
extern void walker_step_in_place(struct Moby *);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern void moby_anim_blend_us(Moby *, int, int, int);
extern void vec_scale_us(f32 *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 walker_jump_step_us(void *, f32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void draw_callback_add(void *, void *);
extern void moby_point_position_us(u8 *, s32, f32 *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void moby_185a_spawn_us(void *, void *, s32, s32, s32);
extern s32 random_next_us(void);
extern s32 explosion_spawn_us(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_play_sound_us(s32, s32, u8 *);
extern s32 enemy_knockback_update(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ f32 unk_74;
} GalacticRangerUpdateC11;

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ f32 unk_74;
} GalacticRangerUpdateC14;

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ f32 unk_74;
} GalacticRangerUpdateC24;

typedef struct {
    /* 0x00 */ u8 pad_00[0x88];
    /* 0x88 */ f32 unk_88;
} GalacticRangerUpdateVars;


/* Update of the Galactic Ranger's legs, which carry the torso moby (pvars +0x550). Each state
   plays a sequence on both: idling, walking, running, turning and shooting, jet-pack flight,
   throwing a charge, knockback and death. */
void galactic_ranger_update_us(struct Moby *moby) {
    vu0_v4 sp90;
    vu0_v4 spA0;
    vu0_v4 spB0;
    vu0_v4 mtx[4];
    struct GalacticRangerOrderVars *v;
    u8 *c11;
    u8 *c14;
    u8 *c24;
    struct MobyClass *cls;
    f32 *p;
    f32 sc;
    f32 up;
    s32 turn;
    s32 hit;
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

    galactic_ranger_take_damage_us(moby);
    v = moby->pvar;
    if (game_mode_current_us == 2 && moby->state != 3) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (&v->torso->bsphere != 0) {
            v->torso->mode_flags |= 0x41;
            v->torso->mode_flags &= 0xEFFF;
            v->torso->collision = 0;
            moby_sounds_stop(&v->torso->bsphere, 1);
            class_sounds_stop(1, &v->torso->bsphere);
        }
        return;
    }
    if (game_mode_in_cutscene() == 0 && moby->state != 3) {
        cls = moby->pclass;
        moby->mode_flags &= ~0x41;
        moby->mode_flags |= cls->mode_flags & 0x1000;
        moby->collision = cls->collision;
        if (&v->torso->bsphere != 0) {
            v->torso->mode_flags &= ~0x41;
            v->torso->mode_flags |= v->torso->pclass->mode_flags & 0x1000;
            v->torso->collision = v->torso->pclass->collision;
        }
    }
    switch (moby->state) {
    case 0:
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x43) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_set_state((CutsceneHiddenMoby *)moby, 1, -1);
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 0, 0, 0, 1.0f);
        }
        break;
    case 3:
        moby->collision = 0;
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 0, 0, v->blend_ticks, rand_range_us(0.75f, 1.0f));
        }
        if (v->report != 0 && (moby->anim_flags & 2)) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            if (v->unk_559 != 0) {
                galactic_ranger_torso_follow((Moby *)moby, 0, 0, v->blend_ticks, rand_range_us(0.75f, 1.0f));
            } else {
                galactic_ranger_torso_follow((Moby *)moby, 1, 0, v->blend_ticks, rand_range_us(0.75f, 1.0f));
            }
        }
        if (v->report != 0 && (moby->anim_flags & 2)) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 5, 0, v->blend_ticks, 1.0f);
        }
        if (v->report != 0 && (moby->anim_flags & 2)) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xA, 0, v->blend_ticks, 1.0f);
        }
        if (v->report != 0 && (moby->anim_flags & 2)) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 4, 0, v->blend_ticks, 1.0f);
        }
        if (v->report != 0 && (moby->anim_flags & 2)) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            walker_set_params(moby, 0.00194444449f, 0.0416666679f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(5760.0f) * NTSC_FRAME_TIME);
            galactic_ranger_torso_follow((Moby *)moby, 6, 0, v->blend_ticks, 1.0f);
        }
        f9 = v->walker_speed / v->max_speed;
        if (f9 < 0.7f) {
            f9 = 0.7f;
        }
        moby->anim_speed = v->torso->anim_speed = f9 * 1.1f;
        if (v->report != 0 && (moby->anim_flags & 2)) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            walker_set_params(moby, 0.00666666683f, 0.125f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(5760.0f) * NTSC_FRAME_TIME);
            galactic_ranger_torso_follow((Moby *)moby, 7, 0, v->blend_ticks, 1.0f);
        }
        f10 = v->walker_speed / v->max_speed;
        if (f10 < 0.7f) {
            f10 = 0.7f;
        }
        moby->anim_speed = v->torso->anim_speed = f10 * 0.9f;
        if (v->report != 0 && (moby->anim_flags & 2)) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            walker_set_params(moby, 0.00666666683f, 0.125f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
            galactic_ranger_torso_follow((Moby *)moby, 6, 0, v->blend_ticks, 1.0f);
        }
        c11 = moby->parent->pvar;
        if (v->unk_558 == 0) {
            walker_step_in_place(moby);
        }
        angle_approach(&moby->rotation.z, fast_atan2_us(v->unk_4A0.x - moby->position.x, v->unk_4A0.y - moby->position.y), c11 + 0x74, v->slew, v->accel, v->top, 0);
        f11 = (((GalacticRangerUpdateC11 *)c11)->unk_74 / v->top) * 6.0f;
        v->torso->anim_speed = f11;
        moby->anim_speed = f11;
        if (v->report != 0 && (moby->anim_flags & 2)) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 2, 1, v->blend_ticks, 1.0f);
        }
        if (v->unk_558 == 0) {
            walker_step_in_place(moby);
        }
        if (anim_frame_reached_us(&v->torso->bsphere, 0.0f) != 0) {
            galactic_ranger_fire_us(moby);
        }
        if (moby->anim_flags & 2) {
            moby->anim_speed = rand_range_signed_us(0.0f, 0.25f) + 1.0f;
        }
        if (v->report != 0 && (moby->anim_flags & 2)) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00666666683f, 0.125f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
            v->rotation_z = moby->rotation.z;
            v->target_z = 0.0f;
        }
        turn = 0;
        started = 0;
        controller_set_action_done((u8 *)moby->parent, 0);
        c14 = moby->parent->pvar;
        if (v->unk_558 == 0) {
            walker_step_in_place(moby);
        }
        v->target_z = angle_sub_us(fast_atan2_us(v->unk_4A0.x - moby->position.x, v->unk_4A0.y - moby->position.y), v->rotation_z);
        if (angle_between_us(fast_atan2_us(v->unk_4A0.x - moby->position.x, v->unk_4A0.y - moby->position.y), v->rotation_z) > DEG_TO_RAD(60.0f)) {
            turn = 1;
        }
        if (turn != 0) {
            v->layer.target.z = angle_sub_us(fast_atan2_us(v->unk_4A0.x - moby->position.x, v->unk_4A0.y - moby->position.y), moby->rotation.z);
            if ((v->torso->anim_flags & 2) && v->torso->cur_seq != 0) {
                moby_anim_blend_us(&v->torso->bsphere, 0, 0, v->blend_ticks);
            }
            v->torso->anim_speed = 1.0f;
        } else {
            v->layer.target.z = v->target_z;
            if (v->torso->cur_seq != 2 || anim_frame_reached_us(&v->torso->bsphere, 6.0f) != 0) {
                moby_anim_blend_us(&v->torso->bsphere, 2, 0, v->blend_ticks);
                started = 1;
            }
            v->torso->anim_speed = 0.5f;
        }
        if (turn != 0) {
            if (moby->cur_seq != 6) {
                moby_anim_blend_us((Moby *)moby, 6, 0, v->blend_ticks);
            }
            if (angle_between_us(moby->rotation.z, fast_atan2_us(v->unk_4A0.x - moby->position.x, v->unk_4A0.y - moby->position.y)) > DEG_TO_RAD(5.0f)) {
                angle_approach(&moby->rotation.z, fast_atan2_us(v->unk_4A0.x - moby->position.x, v->unk_4A0.y - moby->position.y), c14 + 0x74, v->slew, v->accel, v->top, 0);
            } else {
                v->rotation_z = moby->rotation.z;
            }
            f14 = (((GalacticRangerUpdateC14 *)c14)->unk_74 / v->top) * 6.0f;
        } else {
            if (moby->cur_seq != 2 || anim_frame_reached_us(moby, 6.0f) != 0) {
                moby_anim_blend_us((Moby *)moby, 2, v->torso->cur_key, v->blend_ticks);
                started = 1;
            }
            f14 = v->torso->anim_speed;
        }
        moby->anim_speed = f14;
        if (turn == 0 && anim_frame_reached_us(&v->torso->bsphere, 0.0f) != 0) {
            galactic_ranger_fire_us(moby);
        }
        if (moby->cur_seq != 2 && (moby->anim_flags & 2)) {
            moby->anim_speed = rand_range_signed_us(0.0f, 0.25f) + 1.0f;
        }
        if (v->report != 0 && (moby->cur_seq != 2 || started != 0)) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            walker_set_params(moby, 0.00666666683f, 0.125f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
            galactic_ranger_torso_follow((Moby *)moby, 9, 0, v->blend_ticks, 1.0f);
            vec_scale_us(&v->walker_velocity.x, moby->matrix, (level_current_us == 1 && (s16)moby->parent->uid == 0x1A) ? 0.200000018f : 0.13333334f);
            v->walker_velocity.z = (level_current_us == 1 && (s16)moby->parent->uid == 0x1A) ? 0.550000012f : 0.5f;
            v->ground_material = -1;
            qzero(&v->ground_normal);
            v->unk_220 = 0;
            v->ground_moby = 0;
            v->walker_count = 0;
        }
        f15 = v->walker_velocity.z - 0.00833333377f;
        v->walker_velocity.z = f15;
        v->walker_velocity.x *= 0.99f;
        v->walker_velocity.y *= 0.99f;
        if (f15 < -0.666666687f) {
            v->walker_velocity.z = -0.666666687f;
        }
        if (moby->position.z < ((GalacticRangerUpdateVars *)moby->parent->parent->pvar)->unk_88) {
            moby_set_state((CutsceneHiddenMoby *)moby, 0x1C, -1);
        }
        if (walker_jump_step_us(moby, 10.0f, 17.0f, 22.0f) != 0) {
            moby->anim_speed = 1.0f;
            if (v->unk_558 == 0) {
                walker_step_in_place(moby);
            }
            if (v->report != 0) {
                controller_set_action_done((u8 *)moby->parent, 1);
            }
        }
        break;
    case 16:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            v->unk_484 += rand_range_us(-DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
            v->walker_velocity.x = fast_cos_us(v->unk_484) * 0.166666672f;
            f16 = fast_sin_us(v->unk_484) * 0.166666672f;
            v->unk_220 = 0;
            v->ground_moby = 0;
            qzero(&v->ground_normal);
            v->walker_count = 0;
            v->walker_velocity.y = f16;
            v->walker_velocity.z = 0.13333334f;
            v->ground_material = -1;
            galactic_ranger_torso_follow((Moby *)moby, 0xE, 2, v->blend_ticks, 1.0f);
        }
        galactic_ranger_hover_us(moby, v);
        if (v->report != 0 && anim_frame_reached_us(moby, 10.0f) != 0) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xF, 0, v->blend_ticks, 1.0f);
        }
        galactic_ranger_hover_us(moby, v);
        if (v->report != 0 && (moby->anim_flags & 2)) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 18:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            v->unk_554 = 0;
            galactic_ranger_torso_follow((Moby *)moby, 0x10, 0, v->blend_ticks, rand_range_us(0.5f, 0.6f));
        }
        galactic_ranger_hover_us(moby, v);
        if (moby_anim_frame_number(moby) > 8.0f) {
            draw_callback_add(galactic_ranger_jets_draw_us, moby);
            v->unk_554 += 1;
        }
        func_L01_003CAF70_003C7618(moby, v);
        if (v->report != 0 && anim_frame_reached_us(moby, 16.0f) != 0) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 0x11, 0, v->blend_ticks, 1.0f);
        }
        galactic_ranger_hover_us(moby, v);
        draw_callback_add(galactic_ranger_jets_draw_us, moby);
        func_L01_003CAF70_003C7618(moby, v);
        break;
    case 20:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            v->unk_554 = 0;
            v->walker_flags &= ~1;
            galactic_ranger_torso_follow((Moby *)moby, 0x12, 0, v->blend_ticks, 1.0f);
        }
        if (v->unk_558 == 0) {
            walker_step_in_place(moby);
        }
        draw_callback_add(galactic_ranger_jets_draw_us, moby);
        v->unk_554 += 1;
        func_L01_003CAF70_003C7618(moby, v);
        if (v->report != 0 && anim_frame_reached_us(moby, 11.0f) != 0) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 21:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xB, 0, v->blend_ticks, 1.0f);
        }
        if (v->report != 0 && anim_frame_reached_us(moby, 7.0f) != 0) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 22:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xC, 0, v->blend_ticks, 1.0f);
        }
        if (v->report != 0 && (moby->anim_flags & 2)) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 23:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xD, 0, v->blend_ticks, 1.0f);
        }
        if (v->report != 0 && anim_frame_reached_us(moby, 7.0f) != 0) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 24:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            if (moby->class_byte == 0) {
                walker_set_params(moby, 0.00666666683f, 0.125f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
                galactic_ranger_torso_follow((Moby *)moby, 6, 0, v->blend_ticks, 1.0f);
            } else {
                galactic_ranger_torso_follow((Moby *)moby, 3, 0, v->blend_ticks, 1.0f);
            }
        }
        if (moby->class_byte == 0) {
            c24 = moby->parent->pvar;
            if (v->unk_558 == 0) {
                walker_step_in_place(moby);
            }
            angle_approach(&moby->rotation.z, fast_atan2_us(v->unk_4A0.x - moby->position.x, v->unk_4A0.y - moby->position.y), c24 + 0x74, v->slew, v->accel, v->top, 0);
            f24 = (((GalacticRangerUpdateC24 *)c24)->unk_74 / v->top) * 6.0f;
            v->torso->anim_speed = f24;
            moby->anim_speed = f24;
            if (angle_between_us(moby->rotation.z, fast_atan2_us(v->unk_4A0.x - moby->position.x, v->unk_4A0.y - moby->position.y)) <= DEG_TO_RAD(2.0f)) {
                moby->class_byte = 1;
                moby_set_state((CutsceneHiddenMoby *)moby, 0x18, -1);
            }
        } else {
            if (anim_frame_reached_us(moby, 15.0f) != 0) {
                moby_point_position_us(&v->torso->bsphere, 1, &spA0.x);
                vec_sub_ba(&spB0, &v->unk_4A0, &moby->position);
                vec_set_length_us(&sp90, &spB0, 0.300000012f);
                sp90.z = ballistic_launch_vz(&spA0, &v->unk_4A0, 0, 0.300000012f, -0.00305555575f);
                moby_185a_spawn_us(&spA0, &sp90, 0, 0, 1);
            }
            if (moby->anim_flags & 2) {
                controller_set_action_done((u8 *)moby->parent, 1);
            }
        }
        break;
    case 25:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 0x13, 0, v->blend_ticks, 1.0f);
            v->unk_55C = D_L01_001DFBC0_003C7618 + rand_int_us(15, 30);
        } else {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        if (v->unk_55C < D_L01_001DFBC0_003C7618) {
            moby_joint_matrix_us(&v->torso->bsphere, 0, mtx);
            vec_scale_us(&sp90.x, &mtx[1], 0.2f);
            vec_add_ab(&sp90, &sp90, &mtx[3]);
            f25 = rand_range_us(0.15f, 0.3f);
            explosion_spawn_us(&sp90, f25, 0, rand_int_us(0, 1), 2, 0, (random_next_us() & 2) >> 1, 2, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430, 0x7FFFA060, 0x280000FF, 0x3064FF, 0);
            v->unk_55C = D_L01_001DFBC0_003C7618 + rand_int_us(6, 25);
        }
        break;
    case 26:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            galactic_ranger_torso_follow((Moby *)moby, 0x14, 0, v->blend_ticks, 1.0f);
        } else {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        moby->position = moby->parent->position;
        moby->rotation = moby->parent->rotation;
        break;
    case 27:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done((u8 *)moby->parent, 0);
            if ((u8 *)&v->torso->bsphere != 0) {
                moby_anim_blend_us(&v->torso->bsphere, moby->cur_seq, moby->cur_key, v->blend_ticks);
            }
        }
        hit = enemy_knockback_update(moby, &v->reaction.pulse.timer);
        if ((hit & 1) || v->damage.health <= 0.0f) {
            moby_set_state((CutsceneHiddenMoby *)moby, 0x1C, -1);
        } else if (hit & 2) {
            controller_set_action_done((u8 *)moby->parent, 1);
        }
        break;
    case 28:
        crate_debris_spawn_us(moby, 0xF, zero_vector_us_l01, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        crate_debris_spawn_us(&v->torso->bsphere, 0xF, zero_vector_us_l01, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_play_sound_us(5, 0, &v->torso->bsphere);
        explosion_spawn_us(&moby->position, 1.0f, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        controller_retire((u8 *)moby->parent, 1);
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
/* localdecomp:end func_L01_003C7618 */
