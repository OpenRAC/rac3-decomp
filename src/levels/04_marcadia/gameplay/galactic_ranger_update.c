#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "pvars/marcadia.h"
#include "vu0.h"
#include "structs/marcadia_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad21[16];
    u8 unk_31;
    u8 pad32[2];
    u16 unk_34;
} M3C7568;

/* localdecomp:start func_L04_003DE410 */
#include "vu0.h"
extern s32 game_mode_current;
extern s32 level_current;
extern u8 zero_vector[8];
extern s32 frame_counter;
extern void galactic_ranger_take_damage(u8 *);
extern void moby_sounds_stop(u8 *, s32);
extern void class_sounds_stop(s32, u8 *);
extern s32 game_mode_in_cutscene(void);
extern void moby_set_state(M3C7568 *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern void controller_set_action_done(u8 *, s32);
extern void controller_retire(u8 *, s32);
extern void galactic_ranger_torso_follow(struct Moby *, int, int, int, float);
extern void galactic_ranger_fire(u8 *);
extern void galactic_ranger_hover(u8 *, struct ClassL04_003de410Vars *);
extern void galactic_ranger_jets_draw(u8 *);
extern void galactic_ranger_jet_smoke_update(u8 *, struct ClassL04_003de410Vars *);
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
extern s32 explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_play_sound(s32, s32, u8 *);
extern s32 enemy_knockback_update(void *, void *);


/* Marcadia's build of the Galactic Ranger's update (the legs; the torso is at pvar +0x550).
   Hides both during cutscenes, then runs the state the ranger's owner has ordered: standing,
   walking, running, turning, shooting, falling, the hover flights with their jets, throwing a
   Nitro charge, being knocked back and exploding. */
void galactic_ranger_update_l04(u8 *moby) {
    vu0_v4 vector;
    vu0_v4 launch_point;
    vu0_v4 to_target;
    vu0_v4 joint[4];
    struct ClassL04_003de410Vars *pvars;
    u8 *walker_vars;
    u8 *aim_walker_vars;
    u8 *throw_walker_vars;
    struct GalacticRangerUpdateL04ClassData *class_data;
    f32 *p;
    f32 sc;
    f32 up;
    s32 must_turn;
    s32 knockback;
    s32 new_sequence;
    f32 f9;
    f32 f10;
    f32 f11;
    f32 f14;
    f32 f15;
    f32 f16;
    f32 anim_speed;
    f32 puff_size;
    f32 yaw;

    galactic_ranger_take_damage(moby);
    pvars = ((struct Moby *)moby)->pvar;
    if (game_mode_current == 2 && ((struct Moby *)moby)->state != 3) {
        ((struct Moby *)moby)->collision = 0;
        ((struct Moby *)moby)->mode_flags = (((struct Moby *)moby)->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (pvars->owner != 0) {
            ((struct GalacticRangerUpdateL04Record3 *)pvars->owner)->unk_34 |= 0x41;
            ((struct GalacticRangerUpdateL04Record3 *)pvars->owner)->unk_34 &= 0xEFFF;
            ((struct GalacticRangerUpdateL04Record3 *)pvars->owner)->unk_98 = 0;
            moby_sounds_stop((u8 *)pvars->owner, 1);
            class_sounds_stop(1, (u8 *)pvars->owner);
        }
        return;
    }
    if (game_mode_in_cutscene() == 0 && ((struct Moby *)moby)->state != 3) {
        class_data = (struct GalacticRangerUpdateL04ClassData *)((struct Moby *)moby)->pclass;
        ((struct Moby *)moby)->mode_flags &= ~0x41;
        ((struct Moby *)moby)->mode_flags |= class_data->mode_flags & 0x1000;
        ((struct Moby *)moby)->collision = class_data->collision;
        if (pvars->owner != 0) {
            ((struct GalacticRangerUpdateL04Record3 *)pvars->owner)->unk_34 &= ~0x41;
            ((struct GalacticRangerUpdateL04Record3 *)pvars->owner)->unk_34 |= ((struct GalacticRangerUpdateL04Record2 *)((struct GalacticRangerUpdateL04Record3 *)pvars->owner)->unk_24)->unk_44 & 0x1000;
            ((struct GalacticRangerUpdateL04Record3 *)pvars->owner)->unk_98 = ((struct GalacticRangerUpdateL04Record2 *)((struct GalacticRangerUpdateL04Record3 *)pvars->owner)->unk_24)->unk_10;
        }
    }
    switch (((struct Moby *)moby)->state) {
    case 0:
        ((struct Moby *)moby)->collision = 0;
        ((struct Moby *)moby)->mode_flags = (((struct Moby *)moby)->mode_flags | 0x43) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_set_state((M3C7568 *)moby, 1, -1);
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
            galactic_ranger_torso_follow((struct Moby *)moby, 0, 0, pvars->ticks, rand_range(0.75f, 1.0f));
        }
        if (pvars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            if (pvars->unk_559 != 0) {
                galactic_ranger_torso_follow((struct Moby *)moby, 0, 0, pvars->ticks, rand_range(0.75f, 1.0f));
            } else {
                galactic_ranger_torso_follow((struct Moby *)moby, 1, 0, pvars->ticks, rand_range(0.75f, 1.0f));
            }
        }
        if (pvars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 5, 0, pvars->ticks, 1.0f);
        }
        if (pvars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0xA, 0, pvars->ticks, 1.0f);
        }
        if (pvars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 4, 0, pvars->ticks, 1.0f);
        }
        if (pvars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            walker_set_params(moby, 0.0028000001f, 0.050000004f, 0.020106195f, 2.0106194f);
            galactic_ranger_torso_follow((struct Moby *)moby, 6, 0, pvars->ticks, 1.0f);
        }
        f9 = pvars->walker_speed / pvars->max_speed;
        if (f9 < 0.7f) {
            f9 = 0.7f;
        }
        ((struct Moby *)moby)->anim_speed = pvars->owner->anim_speed = f9 * 1.1f;
        if (pvars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            walker_set_params(moby, 0.0096f, 0.15f, 0.020106195f, 2.0106194f);
            galactic_ranger_torso_follow((struct Moby *)moby, 7, 0, pvars->ticks, 1.0f);
        }
        f10 = pvars->walker_speed / pvars->max_speed;
        if (f10 < 0.7f) {
            f10 = 0.7f;
        }
        ((struct Moby *)moby)->anim_speed = pvars->owner->anim_speed = f10 * 0.9f;
        if (pvars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
            galactic_ranger_torso_follow((struct Moby *)moby, 6, 0, pvars->ticks, 1.0f);
        }
        walker_vars = ((struct GalacticRangerUpdateL04Record *)((struct Moby *)moby)->parent)->unk_68;
        if (pvars->unk_558 == 0) {
            walker_step_in_place(moby);
        }
        angle_approach(moby + 0xF8, fast_atan2(pvars->unk_4A0.x - ((struct Moby *)moby)->position.x, pvars->unk_4A0.y - ((struct Moby *)moby)->position.y), walker_vars + 0x74, pvars->slew, pvars->accel, pvars->top, 0);
        f11 = (((GalacticRangerUpdateWalkerVars *)walker_vars)->unk_74 / pvars->top) * 6.0f;
        pvars->owner->anim_speed = f11;
        ((struct Moby *)moby)->anim_speed = f11;
        if (pvars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 2, 1, pvars->ticks, 1.0f);
        }
        if (pvars->unk_558 == 0) {
            walker_step_in_place(moby);
        }
        if (anim_frame_reached(pvars->owner, 0.0f) != 0) {
            galactic_ranger_fire(moby);
        }
        if (((struct Moby *)moby)->anim_flags & 2) {
            ((struct Moby *)moby)->anim_speed = rand_range_signed(0.0f, 0.25f) + 1.0f;
        }
        if (pvars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
            pvars->rotation_z = ((struct Moby *)moby)->rotation.z;
            pvars->target_z = 0.0f;
        }
        must_turn = 0;
        new_sequence = 0;
        controller_set_action_done(((struct Moby *)moby)->parent, 0);
        aim_walker_vars = ((struct GalacticRangerUpdateL04Record *)((struct Moby *)moby)->parent)->unk_68;
        if (pvars->unk_558 == 0) {
            walker_step_in_place(moby);
        }
        pvars->target_z = angle_sub(fast_atan2(pvars->unk_4A0.x - ((struct Moby *)moby)->position.x, pvars->unk_4A0.y - ((struct Moby *)moby)->position.y), pvars->rotation_z);
        if (angle_between(fast_atan2(pvars->unk_4A0.x - ((struct Moby *)moby)->position.x, pvars->unk_4A0.y - ((struct Moby *)moby)->position.y), pvars->rotation_z) > 1.0471976f) {
            must_turn = 1;
        }
        if (must_turn != 0) {
            pvars->layer = angle_sub(fast_atan2(pvars->unk_4A0.x - ((struct Moby *)moby)->position.x, pvars->unk_4A0.y - ((struct Moby *)moby)->position.y), ((struct Moby *)moby)->rotation.z);
            if ((pvars->owner->anim_flags & 2) && pvars->owner->cur_seq != 0) {
                moby_anim_blend(pvars->owner, 0, 0, pvars->ticks);
            }
            pvars->owner->anim_speed = 1.0f;
        } else {
            pvars->layer = pvars->target_z;
            if (pvars->owner->cur_seq != 2 || anim_frame_reached(pvars->owner, 6.0f) != 0) {
                moby_anim_blend(pvars->owner, 2, 0, pvars->ticks);
                new_sequence = 1;
            }
            pvars->owner->anim_speed = 0.5f;
        }
        if (must_turn != 0) {
            if (((struct Moby *)moby)->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, pvars->ticks);
            }
            if (angle_between(((struct Moby *)moby)->rotation.z, fast_atan2(pvars->unk_4A0.x - ((struct Moby *)moby)->position.x, pvars->unk_4A0.y - ((struct Moby *)moby)->position.y)) > 0.08726646f) {
                angle_approach(moby + 0xF8, fast_atan2(pvars->unk_4A0.x - ((struct Moby *)moby)->position.x, pvars->unk_4A0.y - ((struct Moby *)moby)->position.y), aim_walker_vars + 0x74, pvars->slew, pvars->accel, pvars->top, 0);
            } else {
                pvars->rotation_z = ((struct Moby *)moby)->rotation.z;
            }
            f14 = (((GalacticRangerUpdateWalkerVars *)aim_walker_vars)->unk_74 / pvars->top) * 6.0f;
        } else {
            if (((struct Moby *)moby)->cur_seq != 2 || anim_frame_reached(moby, 6.0f) != 0) {
                moby_anim_blend(moby, 2, pvars->owner->cur_key, pvars->ticks);
                new_sequence = 1;
            }
            f14 = pvars->owner->anim_speed;
        }
        ((struct Moby *)moby)->anim_speed = f14;
        if (must_turn == 0 && anim_frame_reached(pvars->owner, 0.0f) != 0) {
            galactic_ranger_fire(moby);
        }
        if (((struct Moby *)moby)->cur_seq != 2 && (((struct Moby *)moby)->anim_flags & 2)) {
            ((struct Moby *)moby)->anim_speed = rand_range_signed(0.0f, 0.25f) + 1.0f;
        }
        if (pvars->report != 0 && (((struct Moby *)moby)->cur_seq != 2 || new_sequence != 0)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
            galactic_ranger_torso_follow((struct Moby *)moby, 9, 0, pvars->ticks, 1.0f);
            vec_scale(&pvars->walker_velocity.x, moby + 0xC0, (level_current == 1 && ((struct GalacticRangerUpdateL04Record *)((struct Moby *)moby)->parent)->unk_B2 == 0x1A) ? 0.24000001f : 0.16000001f);
            pvars->walker_velocity.z = (level_current == 1 && ((struct GalacticRangerUpdateL04Record *)((struct Moby *)moby)->parent)->unk_B2 == 0x1A) ? 0.66f : 0.6f;
            pvars->ground_material = -1;
            qzero(&pvars->ground_normal);
            pvars->unk_220 = 0;
            pvars->ground_moby = 0;
            pvars->walker_count = 0;
        }
        f15 = pvars->walker_velocity.z - 0.012f;
        pvars->walker_velocity.z = f15;
        pvars->walker_velocity.x *= 0.99f;
        pvars->walker_velocity.y *= 0.99f;
        if (f15 < -0.8000001f) {
            pvars->walker_velocity.z = -0.8000001f;
        }
        if (((struct Moby *)moby)->position.z < ((GalacticRangerUpdateL04RecordUnk68 *)((struct GalacticRangerUpdateL04Record *)((struct GalacticRangerUpdateL04Record *)((struct Moby *)moby)->parent)->unk_B8)->unk_68)->unk_88) {
            moby_set_state((M3C7568 *)moby, 0x1C, -1);
        }
        if (walker_jump_step(moby, 10.0f, 17.0f, 22.0f) != 0) {
            ((struct Moby *)moby)->anim_speed = 1.0f;
            if (pvars->unk_558 == 0) {
                walker_step_in_place(moby);
            }
            if (pvars->report != 0) {
                controller_set_action_done(((struct Moby *)moby)->parent, 1);
            }
        }
        break;
    case 16:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            pvars->unk_484 += rand_range(-0.08726646f, 0.08726646f);
            pvars->walker_velocity.x = fast_cos(pvars->unk_484) * 0.20000002f;
            f16 = fast_sin(pvars->unk_484) * 0.20000002f;
            pvars->unk_220 = 0;
            pvars->ground_moby = 0;
            qzero(&pvars->ground_normal);
            pvars->walker_count = 0;
            pvars->walker_velocity.y = f16;
            pvars->walker_velocity.z = 0.16000001f;
            pvars->ground_material = -1;
            galactic_ranger_torso_follow((struct Moby *)moby, 0xE, 2, pvars->ticks, 1.0f);
        }
        galactic_ranger_hover(moby, pvars);
        if (pvars->report != 0 && anim_frame_reached(moby, 10.0f) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0xF, 0, pvars->ticks, 1.0f);
        }
        galactic_ranger_hover(moby, pvars);
        if (pvars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 18:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            pvars->unk_554 = 0;
            galactic_ranger_torso_follow((struct Moby *)moby, 0x10, 0, pvars->ticks, rand_range(0.5f, 0.6f));
        }
        galactic_ranger_hover(moby, pvars);
        if (moby_anim_frame_number(moby) > 8.0f) {
            draw_callback_add(galactic_ranger_jets_draw, moby);
            pvars->unk_554 += 1;
        }
        galactic_ranger_jet_smoke_update(moby, pvars);
        if (pvars->report != 0 && anim_frame_reached(moby, 16.0f) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0x11, 0, pvars->ticks, 1.0f);
        }
        galactic_ranger_hover(moby, pvars);
        draw_callback_add(galactic_ranger_jets_draw, moby);
        galactic_ranger_jet_smoke_update(moby, pvars);
        break;
    case 20:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            pvars->unk_554 = 0;
            pvars->walker_flags &= ~1;
            galactic_ranger_torso_follow((struct Moby *)moby, 0x12, 0, pvars->ticks, 1.0f);
        }
        if (pvars->unk_558 == 0) {
            walker_step_in_place(moby);
        }
        draw_callback_add(galactic_ranger_jets_draw, moby);
        pvars->unk_554 += 1;
        galactic_ranger_jet_smoke_update(moby, pvars);
        if (pvars->report != 0 && anim_frame_reached(moby, 11.0f) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 21:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0xB, 0, pvars->ticks, 1.0f);
        }
        if (pvars->report != 0 && anim_frame_reached(moby, 7.0f) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 22:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0xC, 0, pvars->ticks, 1.0f);
        }
        if (pvars->report != 0 && (((struct Moby *)moby)->anim_flags & 2)) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 23:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0xD, 0, pvars->ticks, 1.0f);
        }
        if (pvars->report != 0 && anim_frame_reached(moby, 7.0f) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 24:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            if (((struct Moby *)moby)->class_byte == 0) {
                walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
                galactic_ranger_torso_follow((struct Moby *)moby, 6, 0, pvars->ticks, 1.0f);
            } else {
                galactic_ranger_torso_follow((struct Moby *)moby, 3, 0, pvars->ticks, 1.0f);
            }
        }
        if (((struct Moby *)moby)->class_byte == 0) {
            throw_walker_vars = ((struct GalacticRangerUpdateL04Record *)((struct Moby *)moby)->parent)->unk_68;
            if (pvars->unk_558 == 0) {
                walker_step_in_place(moby);
            }
            angle_approach(moby + 0xF8, fast_atan2(pvars->unk_4A0.x - ((struct Moby *)moby)->position.x, pvars->unk_4A0.y - ((struct Moby *)moby)->position.y), throw_walker_vars + 0x74, pvars->slew, pvars->accel, pvars->top, 0);
            anim_speed = (((GalacticRangerUpdateWalkerVars *)throw_walker_vars)->unk_74 / pvars->top) * 6.0f;
            pvars->owner->anim_speed = anim_speed;
            ((struct Moby *)moby)->anim_speed = anim_speed;
            if (angle_between(((struct Moby *)moby)->rotation.z, fast_atan2(pvars->unk_4A0.x - ((struct Moby *)moby)->position.x, pvars->unk_4A0.y - ((struct Moby *)moby)->position.y)) <= 0.034906585f) {
                ((struct Moby *)moby)->class_byte = 1;
                moby_set_state((M3C7568 *)moby, 0x18, -1);
            }
        } else {
            if (anim_frame_reached(moby, 15.0f) != 0) {
                moby_point_position((u8 *)pvars->owner, 1, &launch_point.x);
                vec_sub_ba(&to_target, &pvars->unk_4A0, moby + 0x10);
                vec_set_length(&vector, &to_target, 0.36f);
                vector.z = ballistic_launch_vz(&launch_point, &pvars->unk_4A0, 0, 0.36f, -0.0044f);
                nitro_charge_spawn(&launch_point, &vector, 0, 0, 1);
            }
            if (((struct Moby *)moby)->anim_flags & 2) {
                controller_set_action_done(((struct Moby *)moby)->parent, 1);
            }
        }
        break;
    case 25:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow((struct Moby *)moby, 0x13, 0, pvars->ticks, 1.0f);
            pvars->unk_55C = frame_counter + rand_int(0xC, 0x19);
        } else {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        if (pvars->unk_55C < frame_counter) {
            moby_joint_matrix(pvars->owner, 0, joint);
            vec_scale(&vector.x, &joint[1], 0.2f);
            vec_add_ab(&vector, &vector, &joint[3]);
            puff_size = rand_range(0.15f, 0.3f);
            explosion_spawn(&vector, puff_size, 0, rand_int(0, 1), 2, 0, (random_next() & 2) >> 1, 2, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430, 0x7FFFA060, 0x280000FF, 0x3064FF, 0);
            pvars->unk_55C = frame_counter + rand_int(5, 0x15);
        }
        break;
    case 26:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            galactic_ranger_torso_follow(moby, 0x14, 0, pvars->ticks, 1.0f);
        } else {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        *(vu0_q *)&((struct Moby *)moby)->position = *(vu0_q *)&((struct Moby *)moby)->parent->position;
        *(vu0_q *)&((struct Moby *)moby)->rotation = *(vu0_q *)&((struct Moby *)moby)->parent->rotation;
        break;
    case 27:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(((struct Moby *)moby)->parent, 0);
            if (pvars->owner != 0) {
                moby_anim_blend(pvars->owner, ((struct Moby *)moby)->cur_seq, ((struct Moby *)moby)->cur_key, pvars->ticks);
            }
        }
        knockback = enemy_knockback_update(moby, &pvars->reaction);
        if ((knockback & 1) || pvars->unk_30 <= 0.0f) {
            moby_set_state((M3C7568 *)moby, 0x1C, -1);
        } else if (knockback & 2) {
            controller_set_action_done(((struct Moby *)moby)->parent, 1);
        }
        break;
    case 28:
        crate_debris_spawn(moby, 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        crate_debris_spawn((u8 *)pvars->owner, 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_play_sound(5, 0, (u8 *)pvars->owner);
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
/* localdecomp:end func_L04_003DE410 */
