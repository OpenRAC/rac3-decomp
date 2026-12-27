#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "names/variants/levels/shared/gameplay/gadgebot_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/enemy.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"

typedef struct {
    /* 0x000 */ u8 pad[0x330];
    /* 0x330 */ s32 ids[8];
} GadgebotSocketGroups;


typedef vu0_v4 t0v;

typedef struct {
    u8 pad0[0x350];
    s32 unk_350;
    u8 pad354[4];
    u8 *target;
    u8 pad35C[4];
    s32 command_cooldown;
} GadgebotCommandVars;

/* localdecomp:start func_L19_00331380 */
#include "vu0.h"


typedef struct {
    /* 0x000 */ u8  pad0[0x80];
    /* 0x080 */ struct HitReaction reaction;
    /* 0x140 */ struct WalkerRecord walker;
    /* 0x230 */ u8 unk_230[0x124];
    /* 0x354 */ struct Moby * pod;
    /* 0x358 */ struct Moby * target;
    /* 0x35C */ u8  pad35C[0x364 - 0x35C];
    /* 0x364 */ f32  angle;
    /* 0x368 */ u8  pad368[0x36C - 0x368];
    /* 0x36C */ u8  unk_36C[4];
    /* 0x370 */ s32  unk_370;
    /* 0x374 */ s32  unk_374;
    /* 0x378 */ s32  unk_378;
    /* 0x37C */ s32  unk_37C;
    /* 0x380 */ u8  pad380[0x384 - 0x380];
    /* 0x384 */ f32  unk_384;
    /* 0x388 */ f32  unk_388;
    /* 0x38C */ u8  vel[0x3A0 - 0x38C];
    /* 0x3A0 */ f32  unk_3A0;
    /* 0x3A4 */ u8  pad3A4[0x3C0 - 0x3A4];
    /* 0x3C0 */ vu0_v4  move_target;
} GadgebotVars;

extern struct Hero hero;
extern u8 hero_position_short[];
extern s32 level_current;
extern s32 D_001A80A8[];
extern s32 frame_counter;
extern s32 gadgebot_next_respawn_frame;
extern s32 coll_hit_moby[];
extern s32 level_chunk_is_current_at(void *);
extern void gadgebot_status_update(void *);
extern void help_show(s32, s32);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void gadgebot_idle(struct Moby *);
extern void gadgebot_set_move_target(struct Moby *, vu0_v4);
extern f32 dist2_xy(u8 *, u8 *);
extern void gadgebot_walk(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 timer_tick(void *);
extern void gadgebot_socket_front_point(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern int gadgebot_is_closest(struct Moby *, u8 *);
extern s32 gadgebot_socket_bots_needed(struct Moby *);
extern void gadgebot_socket_accept_bot(void *, void *);
extern void vec_to_moby_space(struct Moby *, float *, float *, int);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern u8 *gadgebot_find_enemy(struct Moby *);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 anim_frame_reached(void *, f32);
extern void ball_damage_pushed_at_joint(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 walker_step_in_place(void *);
extern void moby_get_end_points(u8 *, void *, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 vec_move_towards(f32, u8 *, u8 *);
extern s32 gadgebot_target_occupied(struct Moby *);
extern s32 moby_cuboid_has_point(struct Moby *, u8 *);
extern void gadgebot_dismount(struct Moby *);
extern void vec_clamp_length(void *, f32);
extern void gadgebot_side_point(void *, void *, void *);
extern void moby_point_position(void *, s32, void *);
extern void gadgebot_set_target_height(void *, f32);
extern void moby_front_point_2(void *, void *);
extern void moby_front_point(void *, void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern u8 *gadgebot_find_respawn();
extern s32 class_9bb_call_first_handler(void *, void *, void *, s32, s32);
extern void gadgebot_frame_end(struct Moby *);
extern void moby_env_transition_apply(void *);


/* Main update of a Gadgebot. It runs only while the hero is in one of the two bodies that
   command them (classes 0x57 and 0x18B2), handles the current command and state (following,
   waiting, fighting, filling sockets, riding, lifting, operating, being thrown, respawning),
   then does the common per-frame work. */
void gadgebot_update(struct Moby *moby) {
    GadgebotVars *pvars;

    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    pvars = moby->pvar;
    gadgebot_status_update(moby);
    {
        struct GadgebotRatchet *ratchet = (&hero);
        struct Moby *h = ratchet->body_moby;
        if (h->oclass != 0x57 && h->oclass != 0x18B2) {
            return;
        }
    }
    switch (moby->behavior) {
    case 0:
        break;
    case 1:
        if (level_current == 0x1B || level_current == 8) {
            s32 t = D_001A80A8[0];
            s32 k = 1 << level_current;
            if ((t & k) == 0) {
                help_show(0xB93, 0x36);
            }
        }
        if (moby_substate_entered(moby)) {
            walker_set_params(moby, 0.0024f, 0.060000002f, 0.0050265486f, 0.12566371f);
            pvars->walker.brake = 0.008f;
            pvars->walker.stop_distance = 0.5f;
        }
        break;
    case 2:
        if (moby_substate_entered(moby)) {
            walker_set_params(moby, 0.004f, 0.10000001f, 0.010053097f, 0.25132743f);
            pvars->walker.brake = 0.008f;
            pvars->walker.stop_distance = 0.0f;
        }
        break;
    case 3:
        if (moby_substate_entered(moby)) {
            walker_set_params(moby, 0.0024f, 0.060000002f, 0.010053097f, 0.25132743f);
            pvars->walker.brake = 0.008f;
            pvars->walker.stop_distance = 0.1f;
        }
        break;
    case 4:
        if (moby_substate_entered(moby)) {
            walker_set_params(moby, 0.0024f, 0.060000002f, 0.0050265486f, 0.12566371f);
            pvars->walker.brake = 0.0024f;
            pvars->walker.stop_distance = 0.4f;
        }
        break;
    case 5:
        if (moby_substate_entered(moby)) {
            walker_set_params(moby, 0.0024f, 0.060000002f, 0.0050265486f, 0.12566371f);
            pvars->walker.brake = 0.0024f;
            pvars->walker.stop_distance = 0.05f;
        }
        break;
    case 6:
        if (moby_substate_entered(moby)) {
            walker_set_params(moby, 0.0024f, 0.060000002f, 0.010053097f, 0.25132743f);
            pvars->walker.brake = 0.0072000003f;
            pvars->walker.stop_distance = 0.05f;
        }
        break;
    case 8: {
        s32 r = enemy_knockback_update(moby, &pvars->reaction.pulse.timer);
        if (r & 1) {
            moby_remove(moby);
            return;
        }
        if (r & 2) {
            moby_set_state(moby, 2, 0);
        }
        break;
    }
    }
    /* States: 1 in its pod, 2 and 4 idle near the hero, 3 following, 5 stepping aside, 6
       answering, 8 to 10 attacking, 11 and 12 entering a socket, 13 to 16 riding a mount, 17 to
       20 working a device, 21 falling, 23 destroyed until it respawns. */
    switch (moby->state) {
    case 1:
        if (pvars->pod != 0 && moby_is_triggered(pvars->pod)) {
            moby_set_state(moby, 4, 1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, rand_below(((GadgebotClass *)moby->pclass)->unk_48->unk_10), 0xC);
            }
            pvars->unk_370 = 2;
            pvars->walker.stop_distance = 0.5f;
            pvars->unk_374 = (rand_int(0x3C, 0x78) * 5 + 2) / 6;
            pvars->unk_378 = 0;
            pvars->unk_37C = 0;
        }
        gadgebot_idle(moby);
        break;
    case 4:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, rand_below(((GadgebotClass *)moby->pclass)->unk_48->unk_10), 0xC);
            }
            pvars->unk_370 = 2;
            pvars->walker.stop_distance = 0.5f;
            {
                struct GadgebotRatchet *ratchet = (&hero);
                pvars->target = ratchet->body_moby;
            }
        }
        {
            {
                vu0_v4 cam = *(vu0_v4 *)hero_position_short;
                gadgebot_set_move_target(moby, cam);
            }
        }
        if (dist2_xy((u8 *)&pvars->move_target, (u8 *)&moby->position) > 9.0f) {
            moby_set_state(moby, 3, -1);
            break;
        }
        gadgebot_idle(moby);
        break;
    case 3: {
        f32 d;
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, rand_below(((GadgebotClass *)moby->pclass)->unk_50->unk_10), 8);
            }
            pvars->walker.stop_distance = 0.5f;
            {
                struct GadgebotRatchet *ratchet = (&hero);
                pvars->target = ratchet->body_moby;
            }
        }
        {
            {
                vu0_v4 cam = *(vu0_v4 *)hero_position_short;
                gadgebot_set_move_target(moby, cam);
            }
        }
        gadgebot_walk(moby);
        d = dist2_xy(&pvars->move_target, (u8 *)&moby->position);
        if (d < 1.0f || (pvars->walker.blocked_frames >= 0x65 && d < 9.0f)) {
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    case 5:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 2) {
                moby_anim_blend((u8 *)moby, 2, rand_below(((GadgebotClass *)moby->pclass)->unk_50->unk_10), 0x11);
            }
            pvars->walker.stop_distance = 0.1f;
            pvars->move_target.x = fast_cos(pvars->angle);
            pvars->move_target.y = fast_sin(pvars->angle);
            pvars->move_target.z = 0.0f;
            vec_add_ab(&pvars->move_target, &pvars->move_target, &moby->position);
        }
        gadgebot_walk(moby);
        if (moby->state_time >= 0x1A) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            switch (moby->oclass) {
            case 0x93C:
            case 0x940:
                if (moby->cur_seq != 3) {
                    moby_anim_blend((u8 *)moby, 3, 0, 0x11);
                }
                break;
            case 0xA59:
                if (moby->cur_seq != 3) {
                    moby_anim_blend((u8 *)moby, 3, 0, 0x11);
                }
                break;
            }
        }
        {
            struct GadgebotRatchet *ratchet = (&hero);
            walker_turn_towards(moby, fast_atan2(ratchet->unk_80 - moby->position.x, ratchet->unk_84 - moby->position.y));
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            pvars->walker.stop_distance = 0.1f;
        }
        if (pvars->walker.stop_distance < vec_distance_xy(&moby->position, &pvars->move_target)) {
            if (moby->cur_seq != 2) {
                moby_anim_blend((u8 *)moby, 2, rand_below(((GadgebotClass *)moby->pclass)->unk_50->unk_10), 8);
            }
            gadgebot_walk(moby);
        } else {
            if (moby->cur_seq != 0) {
                moby_anim_blend((u8 *)moby, 0, rand_below(((GadgebotClass *)moby->pclass)->unk_48->unk_10), 0x11);
            }
        }
        if (timer_tick(pvars->unk_36C)) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 11: {
        {
            vu0_v4 v;
            f32 a;
            struct Moby *t;
            if (moby_state_entered(moby)) {
                if (moby->cur_seq != 2) {
                    moby_anim_blend((u8 *)moby, 2, rand_below(((GadgebotClass *)moby->pclass)->unk_50->unk_10), 8);
                }
            }
            gadgebot_socket_front_point(pvars->target, &v);
            t = pvars->target;
            a = angle_between(t->rotation.z, fast_atan2(moby->position.x - t->position.x, moby->position.y - t->position.y));
            if (fabs_asm(a) > 1.0471976f) {
                f32 d = vec_distance_xy(&pvars->target->position, &v);
                f32 h = a * 0.5f;
                pvars->move_target.x = fast_cos(angle_add(pvars->target->rotation.z, h)) * d;
                pvars->move_target.y = fast_sin(angle_add(pvars->target->rotation.z, h)) * d;
                pvars->move_target.z = 0.0f;
                vec_add_ba(&pvars->move_target, &pvars->move_target, &pvars->target->position);
            } else {
                pvars->move_target = v;
            }
            if ((frame_counter & 3) == (((s32)moby >> 8) & 3)) {
                if (gadgebot_is_closest(moby, &v)) {
                    pvars->walker.radius = 0.05f;
                } else {
                    pvars->walker.radius = 0.1f;
                }
            }
            gadgebot_walk(moby);
            if (!gadgebot_socket_bots_needed(pvars->target) || pvars->walker.blocked_frames >= 0x65) {
                pvars->walker.radius = 0.1f;
                moby_set_state(moby, 4, 1);
            } else if (dist2_xy(&moby->position, (u8 *)&v) <= pvars->walker.stop_distance * pvars->walker.stop_distance) {
                moby_set_state(moby, 0xC, -1);
            }
        }
        break;
    }
    case 12:
        if (moby_state_entered(moby)) {
            gadgebot_socket_accept_bot(pvars->target, moby);
            pvars->walker.turn_limit = 0.17453292f;
            pvars->walker.stop_distance = 0.0f;
            vec_to_moby_space(pvars->target, &pvars->walker.velocity, (float *)&pvars->walker.velocity, 0);
            pvars->walker.velocity.y = 0.0f;
            vec_rotate_by_matrix(&pvars->walker.velocity, &pvars->walker.velocity, pvars->target->matrix);
            pvars->walker.radius = 0.0f;
            pvars->walker.clearance = 0.0f;
        }
        pvars->move_target = pvars->target->position;
        gadgebot_walk(moby);
        if (vec_distance_xy(&moby->position, &pvars->target->position) < 0.1f) {
            moby_remove(moby);
            return;
        }
        break;
    case 8: {
        struct Moby *t;
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 3) {
                moby_anim_blend((u8 *)moby, 3, rand_below(((GadgebotClass *)moby->pclass)->unk_54->unk_10), 8);
            }
        }
        t = pvars->target;
        if (t == 0 || t->state == 0xFE || t->state == 0xFD || (frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            pvars->target = gadgebot_find_enemy(moby);
            if (pvars->target == 0) {
                moby_set_state(moby, 0xA, -1);
                break;
            }
        }
        pvars->move_target = pvars->target->position;
        gadgebot_walk(moby);
        if ((frame_counter & 3) == (((s32)moby >> 8) & 3)) {
            vu0_v4 a;
            vu0_v4 b;
            a = moby->position;
            a.z = a.z + 0.2f;
            vec_scale(&b, moby->matrix, 0.4f);
            vec_add_ab(&b, &b, &moby->position);
            b.z = b.z + 0.2f;
            if (coll_line(&a, &b, 0, moby, 0) && coll_hit_moby[0] == (s32)pvars->target) {
                moby_set_state(moby, 9, -1);
            }
        }
        break;
    }
    case 9:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 4) {
                moby_anim_blend((u8 *)moby, 4, 0, 8);
            }
        } else if (anim_frame_reached(moby, 14.0f)) {
            ball_damage_pushed_at_joint((u8 *)moby, 1, 0.4f, 0x10000, 4.0f, 1.0f, 0, 1, 0);
        } else if (moby->anim_flags & 2) {
            pvars->target = (struct Moby *)gadgebot_find_enemy((u8 *)moby);
            if (pvars->target != 0) {
                moby_set_state((u8 *)moby, 8, -1);
            } else {
                moby_set_state((u8 *)moby, 0xA, -1);
            }
        } else {
            walker_step_in_place(moby);
        }
        break;
    case 10:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 0) {
                moby_anim_blend((u8 *)moby, 0, rand_below(((GadgebotClass *)moby->pclass)->unk_48->unk_10), 0xC);
            }
        }
        if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            pvars->target = (struct Moby *)gadgebot_find_enemy((u8 *)moby);
        }
        gadgebot_idle((u8 *)moby);
        if (pvars->target != 0) {
            moby_set_state((u8 *)moby, 8, -1);
        } else if (moby->state_time >= 0xFB) {
            moby_set_state((u8 *)moby, 4, 1);
        }
        break;
    case 13: {
        {
            vu0_v4 a;
            vu0_v4 b;
            f32 d;
            if (moby_state_entered(moby)) {
                if (moby->cur_seq != 2) {
                    moby_anim_blend((u8 *)moby, 2, rand_below(((GadgebotClass *)moby->pclass)->unk_50->unk_10), 8);
                }
            }
            moby_get_end_points((u8 *)pvars->target, &a, &b);
            d = dist2_xy((u8 *)&moby->position, (u8 *)&a);
            if (d < dist2_xy((u8 *)&moby->position, (u8 *)&b)) {
                pvars->move_target = a;
            } else {
                pvars->move_target = b;
            }
            gadgebot_walk(moby);
            if (pvars->walker.status & 0x80) {
                moby_set_state((u8 *)moby, 0xE, -1);
            }
        }
        break;
    }
    case 14:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 4) {
                moby_anim_blend((u8 *)moby, 4, 0, 8);
            }
            moby->collision = 0;
            vec_sub_ab(&pvars->move_target, &pvars->move_target, &pvars->target->position);
            vec_to_moby_space((u8 *)pvars->target, (float *)&pvars->move_target, (float *)&pvars->move_target, 0);
            pvars->move_target.y = 0.0f;
            if (pvars->move_target.x < pvars->move_target.y) {
                pvars->move_target.x = -3.8f;
            } else {
                pvars->move_target.x = 3.8f;
            }
            vec_rotate_by_matrix(&pvars->move_target, &pvars->move_target, pvars->target->matrix);
            vec_add_ab(&pvars->move_target, &pvars->move_target, &pvars->target->position);
        }
        {
            struct Moby *t = pvars->target;
            walker_turn_towards(moby, fast_atan2(t->position.x - moby->position.x, t->position.y - moby->position.y));
        }
        if (moby_anim_frame_number(moby) > 11.0f) {
            vec_move_towards(0.16000001f, (u8 *)&moby->position, (u8 *)&pvars->move_target);
        }
        if (moby->anim_flags & 2) {
            moby_set_state((u8 *)moby, 0xF, -1);
            if (moby->cur_seq != 5) {
                moby_anim_blend((u8 *)moby, 5, 0, 5);
            }
            moby_set_triggered(pvars->target, 1);
        }
        break;
    case 15:
        if (moby_state_entered(moby)) {
            pvars->walker.ground_moby = 0;
        }
        if (dist2_xy(hero_position_short, (u8 *)&pvars->target->position) > 144.0f) {
            if (!gadgebot_target_occupied((u8 *)moby) && !moby_cuboid_has_point((u8 *)pvars->target, hero_position_short)) {
                gadgebot_dismount((u8 *)moby);
            }
        }
        break;
    case 16: {
        {
            vu0_v4 d;
            vec_sub_ba(&d, &pvars->move_target, &moby->position);
            vec_clamp_length(&d, 0.50000006f);
            vec_add_ab(&moby->position, &moby->position, &d);
            if (moby->prev_seq == moby->cur_seq) {
                moby->position = pvars->move_target;
                moby_set_state((u8 *)moby, 6, 1);
            }
        }
        break;
    }
    case 17:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 2) {
                moby_anim_blend((u8 *)moby, 2, rand_below(((GadgebotClass *)moby->pclass)->unk_50->unk_10), 8);
            }
        }
        gadgebot_side_point(pvars->target, &moby->position, &pvars->move_target);
        gadgebot_walk(moby);
        if (pvars->walker.status & 0x80) {
            moby_set_state((u8 *)moby, 0x12, -1);
            moby_set_triggered(pvars->target, 1);
        }
        break;
    case 18:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 4) {
                moby_anim_blend((u8 *)moby, 4, 0, 8);
            }
        }
        {
            struct Moby *t = pvars->target;
            walker_turn_towards(moby, fast_atan2(t->position.x - moby->position.x, t->position.y - moby->position.y));
        }
        if (moby->prev_seq == moby->cur_seq) {
            if (moby_anim_frame_number(moby) >= 10.0f) {
                vu0_v4 a;
                moby_point_position(moby, 2, &a);
                gadgebot_set_target_height(pvars->target, a.z - moby->position.z);
            }
            if (moby->anim_flags & 2) {
                moby_set_state((u8 *)moby, 6, 1);
                moby_set_triggered(pvars->target, 0);
            }
        }
        break;
    case 19:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 2) {
                moby_anim_blend((u8 *)moby, 2, rand_below(((GadgebotClass *)moby->pclass)->unk_50->unk_10), 8);
            }
        }
        switch (pvars->target->oclass) {
        case 0xB10:
            moby_front_point_2(pvars->target, &pvars->move_target);
            break;
        case 0xF4D:
            moby_front_point(pvars->target, &pvars->move_target);
            break;
        }
        gadgebot_walk(moby);
        if (pvars->walker.status & 0x80) {
            moby_set_state((u8 *)moby, 0x14, -1);
        }
        break;
    case 20:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 5) {
                moby_anim_blend((u8 *)moby, 5, 0, 8);
            }
        }
        {
            struct Moby *t = pvars->target;
            walker_turn_towards(moby, fast_atan2(t->position.x - moby->position.x, t->position.y - moby->position.y));
        }
        if (moby->anim_flags & 2) {
            moby_set_state((u8 *)moby, 6, 1);
        } else if (anim_frame_reached(moby, 20.0f)) {
            moby_set_triggered(pvars->target, 1);
        }
        break;
    case 21: {
        {
            vu0_v4 a;
            vu0_v4 b;
            vu0_v4 c;
            f32 h;
            vec_add_ba(&moby->position, &moby->position, &pvars->walker.velocity);
            qzero(&a);
            qzero(&b);
            switch (moby->oclass) {
            case 0x940:
                b.z = 0.8f;
                a.z = 0.8f;
                break;
            case 0x964:
                b.z = 0.3f;
                a.z = 0.3f;
                break;
            case 0x93C:
            default:
                b.z = 0.8f;
                a.z = 0.8f;
                break;
            }
            vec_rotate_by_matrix(&a, &a, moby->matrix);
            if (pvars->walker.velocity.z < 0.0f) {
                pvars->walker.velocity.z = pvars->walker.velocity.z - pvars->unk_388;
                if (0.0f < moby->rotation.y) {
                    approach_eased(&moby->rotation.y, pvars->vel, 0.0f, 0.010053097f, 0.010053097f, 0.50265485f);
                } else {
                    moby->rotation.y = angle_sub(moby->rotation.y, 0.50265485f);
                }
                if (moby->position.z < pvars->unk_3A0) {
                    f32 g = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
                    if (moby->position.z <= g) {
                        moby->position.z = g;
                        moby_set_state((u8 *)moby, 4, 1);
                    }
                }
            } else {
                pvars->walker.velocity.z = pvars->walker.velocity.z - pvars->unk_384;
                moby->rotation.y = angle_sub(moby->rotation.y, 0.50265485f);
            }
            mat3_from_euler_vu0(moby->matrix, &moby->rotation.x);
            vec_rotate_by_matrix(&b, &b, moby->matrix);
            vec_sub_ba(&c, &a, &b);
            vec_add_ab(&moby->position, &moby->position, &c);
        }
        break;
    }
    case 23:
        if ((frame_counter & 0x3F) == (((s32)moby >> 8) & 0x3F) && gadgebot_next_respawn_frame < frame_counter) {
            vu0_v4 a;
            vu0_v4 b;
            struct Moby *t = (struct Moby *)gadgebot_find_respawn(moby, &a, &b);
            if (t != 0) {
                moby->mode_flags &= 0xFFBE;
                moby->mode_flags |= ((GadgebotClass *)moby->pclass)->unk_44 & 0x1000;
                moby->collision = ((GadgebotClass *)moby->pclass)->collision;
                qzero(&pvars->walker.velocity);
                pvars->walker.ground_material = -1;
                gadgebot_next_respawn_frame = frame_counter + 0x32;
                if (t->oclass == 0x1BB2) {
                    moby_set_state((u8 *)moby, 1, 0);
                    moby_set_triggered(t, 0);
                    pvars->pod = t;
                    moby->position = t->position;
                    *(struct Moby **)t->pvar = moby;
                } else {
                    moby_set_state((u8 *)moby, 4, 1);
                    class_9bb_call_first_handler(moby, &a, &b, 0, 0);
                }
            }
        }
        break;
    }
    gadgebot_frame_end((u8 *)moby);
    moby_env_transition_apply(moby);
}
/* localdecomp:end func_L19_00331380 */

/* localdecomp:start func_L19_00332948 */
extern s32 frame_counter_00332948;
__asm__(".extern D_L19_001DF240_00332948, 4");
extern s32 gadgebot_last_destroy_frame, gadgebot_destroy_interval;
__asm__(".extern D_L19_001DCBD4, 4");
__asm__(".extern D_L19_001DCBD8, 4");
extern u8 game_cameras[];
extern u16 D_L19_001DF42A_00332948[4];
__asm__(".extern D_L19_001DF42A_00332948, 16");
extern u16 D_L19_001DF430_00332948[4];
__asm__(".extern D_L19_001DF430_00332948, 16");
extern void gadgebot_init(u8 *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(u8 *);
extern void gadgebot_list_add(u8 *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void gadgebot_apply_command(struct Moby *);

/* Per-frame checks for a Gadgebot: sets it up on its first frame, destroys it when it is hit or
   falls below its kill height, counts nearby bots by class, and then applies the hero's command. */
void gadgebot_status_update(void *moby_arg) {
    struct Moby *moby = (u8 *)moby_arg;
    struct GadgebotStatusVars *pvars = moby->pvar;
    struct MobyHit *hit;
    s32 frames_since_last;

    if (moby->state == 0) {
        gadgebot_init(moby);
    }
    if (moby->state != 0x17 && (*(unsigned long *)&moby->update_dist & 0x104100000000ul) == 0x4100000000ul && moby->collision == 0) {
        struct MobyClass *def = moby->pclass;
        u16 f = moby->mode_flags & 0xFFBE;
        moby->mode_flags = f;
        moby->mode_flags = f | (def->mode_flags & 0x1000);
        moby->collision = def->collision;
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(game_cameras, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    if (moby->state >= 2 && moby->behavior != 4 && moby->state != 1) {
        gadgebot_list_add(moby);
    }
    hit = damage_queue_get(moby, 1, 0);
    if (hit == 0 && !(moby->position.z <= pvars->unk_3BC)) {
        goto after;
    }
    if ((*(unsigned long *)&moby->update_dist & 0x104100000000ul) == 0x4100000000ul && moby->collision == 0) {
        goto after;
    }
    if (!(moby->position.z <= pvars->unk_3BC)) {
        struct Moby *other;
        if (hit == 0 || (other = hit->attacker) == 0 || other->oclass != 0x1A8E) {
            frames_since_last = abs_asm(gadgebot_last_destroy_frame - frame_counter_00332948);
            if (!(gadgebot_destroy_interval < frames_since_last)) {
                moby->hit = 0xFF;
                goto after;
            }
        }
    }
    gadgebot_last_destroy_frame = frame_counter_00332948;
    explosion_l04_spawn(&moby->position, 0, 5, 5, 5, 10, 20, 0, 1, 0, 0, 0, 0.25f, 20.0f);
    if (moby->oclass == 0x964) {
        crate_debris_spawn(moby, 15, pvars->base_velocity, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35,
                          1.0f, 1.0f, 0, 3);
    }
    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    moby_set_state(moby, 0x17, 0);
    moby->hit = 0xFF;
after:
    if (moby->behavior == 4) {
        D_L19_001DF42A_00332948[2]++;
    }
    if (!((*(unsigned long *)&moby->update_dist & 0x104100000000ul) == 0x4100000000ul && moby->collision == 0) && moby->state != 1) {
        if (vec_distance_xy(&moby->position, hero_position_short) < 16.0f) {
            D_L19_001DF42A_00332948[1]++;
            switch (moby->oclass) {
            case 0x940:
                D_L19_001DF42A_00332948[3]++;
                break;
            case 0x93C:
                D_L19_001DF430_00332948[1]++;
                break;
            case 0xA59:
                D_L19_001DF430_00332948[2]++;
                break;
            }
        }
    }
    gadgebot_apply_command((struct Moby *)moby);
}
/* localdecomp:end func_L19_00332948 */

/* localdecomp:start func_L19_00332D38 */
extern u8 *gadgebot_find_socket(struct Moby *);
extern struct Moby *gadgebot_find_mount(struct Moby *a0);
extern u8 *gadgebot_find_liftable(struct Moby *arg0);
extern u8 *gadgebot_find_device(struct Moby *a0);
extern s32 gadgebot_target_occupied(struct Moby *a0);
extern void gadgebot_dismount(struct Moby *obj);

/* Applies the command the hero is giving (hero +0x286C) to a Gadgebot that is free to take it,
   switching its state and, for the special kinds, finding the object to work on. */
void gadgebot_apply_command(struct Moby *moby) {
    GadgebotCommandVars *pvars;
    s32 command;
    f32 dist_sq;
    u8 *target;
    vu0_v4 from;
    vu0_v4 to;

    command = hero.clank_effect;
    pvars = moby->pvar;
    if (command == 0) {
        return;
    }
    if (moby->state == 0xC) {
        return;
    }
    if (moby->behavior == 7) {
        return;
    }
    if ((*(unsigned long *)&moby->update_dist & 0x104100000000ul) == 0x4100000000ul) {
        if (moby->collision == 0) {
            return;
        }
    }
    if (pvars->command_cooldown != 0) {
        return;
    }
    if (moby->behavior == 4 && command != 6) {
        return;
    }
    if (moby->behavior == 5 && command != 5) {
        return;
    }
    if (moby->state == 1) {
        if (pvars->unk_350 == 0) {
            return;
        }
        if (command != 1) {
            return;
        }
        dist_sq = dist2_xy(&hero.pos, &moby->position);
        if (dist_sq < 144.0f) {
            from = moby->position;
            to = *(vu0_v4 *)&hero.pos;
            from.z = from.z + 1.0f;
            to.z = to.z + 1.0f;
            if (coll_line(&from, &to, 0, moby, 0) == 0 || coll_hit_moby[0] == (s32)hero.body_moby) {
                moby_set_state(moby, 4, 1);
            }
        }
        return;
    }
    switch (command) {
    case 1:
        if (moby->behavior != 1) {
            moby_set_state(moby, 3, 1);
        } else if (moby->state != 3) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby->behavior != 2 && moby->oclass == 0x964) {
            moby_set_state(moby, 10, 2);
        }
        break;
    case 2:
        if (moby->behavior != 0) {
            moby_set_state(moby, 2, 0);
        }
        break;
    case 4:
        if (moby->oclass == 0x964) {
            pvars->command_cooldown = 25;
            if (moby->behavior != 3) {
                target = gadgebot_find_socket((u8 *)moby);
                pvars->target = target;
                if (target != 0) {
                    moby_set_state(moby, 11, 3);
                }
            }
        }
        break;
    case 6:
        if (moby->oclass == 0x940) {
            pvars->command_cooldown = 25;
            if (moby->behavior != 4) {
                target = gadgebot_find_mount((u8 *)moby);
                pvars->target = target;
                if (target != 0) {
                    moby_set_state(moby, 13, 4);
                }
            } else if (moby->state == 0xD) {
                moby_set_state(moby, 4, 1);
            } else if (moby->state == 0xF) {
                if (gadgebot_target_occupied((u8 *)moby) == 0) {
                    gadgebot_dismount((u8 *)moby);
                }
            }
        }
        break;
    case 5:
        if (moby->oclass == 0x93C) {
            pvars->command_cooldown = 25;
            if (moby->behavior != 5) {
                target = gadgebot_find_liftable((u8 *)moby);
                pvars->target = target;
                if (target != 0) {
                    moby_set_state(moby, 17, 5);
                }
            } else if (moby->state != 0x12) {
                moby_set_triggered(pvars->target, 0);
                pvars->target = 0;
                moby_set_state(moby, 4, 1);
            }
        }
        break;
    case 7:
        if (moby->oclass == 0xA59) {
            pvars->command_cooldown = 25;
            if (moby->behavior != 6) {
                target = gadgebot_find_device((u8 *)moby);
                pvars->target = target;
                if (target != 0) {
                    moby_set_state(moby, 19, 6);
                }
            } else if (moby->state != 0x14) {
                moby_set_triggered(pvars->target, 0);
                pvars->target = 0;
                moby_set_state(moby, 4, 1);
            }
        }
        break;
    case 8:
        if (moby->oclass == 0x964) {
            if (moby->behavior != 1) {
                moby_set_state(moby, 4, 1);
            }
        } else {
            moby_set_state(moby, 6, 1);
        }
        break;
    }
}
/* localdecomp:end func_L19_00332D38 */

/* localdecomp:start func_L19_00333160 */
#include "vu0.h"


extern s32 gadgebot_next_respawn_frame __attribute__((section(".sdata")));
extern s32 gadgebot_last_destroy_frame __attribute__((section(".sdata")));
extern s32 gadgebot_spawn_serial __attribute__((section(".sdata")));
__asm__(".extern D_L19_001DCBE0, 4");
__asm__(".extern D_L19_001DCBD4, 4");
__asm__(".extern D_L19_001DCBD0, 4");
extern void gadgebot_spawn_attachment(struct Moby *);
extern void vec_set_length(void *, void *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 unk_10;
} GadgebotUpdateAnimSpeed;


/* Sets up a Gadgebot: snaps it to the ground, spawns its attached moby, sets walker values and
   per-class speed and height, clears its pvars and puts it in state 1. */
void gadgebot_init(u8 *moby_arg) {
    struct Moby *moby = (struct Moby *)moby_arg;
    GadgebotInitVars *pvars = *(GadgebotInitVars **)&moby->pvar;
    vu0_v4 v;
    f32 height;

    if (rand_below(2)) {
        moby->mode_flags |= 0x8000;
    } else {
        moby->mode_flags &= 0x7FFF;
    }
    moby->armor_tint |= 1;
    gadgebot_next_respawn_frame = 0;
    gadgebot_last_destroy_frame = 0;
    moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
    if (pvars->unk_350 == 0) {
        gadgebot_spawn_attachment(moby_arg);
    }
    pvars->unk_30 = 1.0f;
    pvars->unk_34 = 1;
    pvars->unk_38 = 3;
    pvars->unk_174 = 0.5f;
    pvars->unk_140 = 0.1f;
    pvars->unk_144 = 0.1f;
    pvars->unk_148 = 0.5f;
    pvars->unk_14C = 0.5f;
    pvars->unk_150 = 1.5882496f;
    pvars->unk_170 = 0.5235988f;
    pvars->unk_188 = pvars->unk_230;
    pvars->unk_18C = pvars->unk_2B0;
    pvars->unk_16C = 0.008f;
    switch (moby->oclass) {
    case 0x93C:
        pvars->unk_140 = 0.42f;
        moby->position.z += 0.089f;
        break;
    case 0x940:
        pvars->unk_140 = 0.39f;
        moby->position.z += 0.089f;
        vec_set_length(&v, &moby->matrix[0], -0.2f);
        vec_add_ba(&moby->position, &v, &moby->position);
        break;
    case 0xA59:
        pvars->unk_140 = 0.42f;
        moby->position.z += 0.089f;
        break;
    default:
        pvars->unk_140 = 0.1f;
        moby->position.z += 0.089f;
        break;
    }
    pvars->unk_358[0] = 0;
    pvars->unk_358[1] = 0;
    pvars->unk_358[2] = 0;
    pvars->unk_358[3] = 0;
    pvars->unk_358[4] = 0;
    pvars->unk_358[5] = 0;
    pvars->unk_358[6] = 0;
    pvars->unk_358[7] = 0;
    pvars->unk_358[8] = 0;
    pvars->unk_358[9] = 0;
    pvars->unk_358[10] = 0;
    pvars->unk_358[11] = 0;
    pvars->unk_358[12] = 0;
    pvars->unk_358[13] = 0;
    pvars->unk_3A0 = 0;
    height = moby->position.z;
    pvars->height = height;
    pvars->unk_3A8 = -1;
    pvars->unk_3B0 = gadgebot_spawn_serial++;
    pvars->unk_3B4 = 0;
    if (pvars->unk_3BC <= -999.0f) {
        pvars->unk_3BC = height - 10.0f;
    }
    qzero(&pvars->unk_3C0);
    qzero(&pvars->unk_3D0);
    moby_set_state(moby_arg, 1, 0);
    if (moby->oclass == 0xA59) {
        if (moby->cur_seq != 6) {
            moby_anim_blend(moby_arg, 6, 0, 0);
        }
    } else if (moby->cur_seq != 0) {
        moby_anim_blend(moby_arg, 0, rand_below(((GadgebotUpdateAnimSpeed *)(*(u8 **)&moby->pclass->sequences[0]))->unk_10), 0);
    }
}
/* localdecomp:end func_L19_00333160 */

/* localdecomp:start func_L19_00333468 */
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern u16 D_L19_001DCBDC;
__asm__(".extern D_L19_001DCBDC, 2");

/* Spawns the moby that goes with a Gadgebot, according to its class: for class 0x964 a pod that
   points back at the bot (or class 0x972), for the others class 0xD75. */
void gadgebot_spawn_attachment(struct Moby *moby) {
    struct GadgebotSpawnAttachmentVars *pvars = moby->pvar;

    if (moby->oclass == 0x964) {
        if (pvars->unk_3B8 != 0) {
            pvars->child = moby_spawn(0x1BB2, 0x80);
            if ((u8 *)(void *)pvars->child != 0) {
                moby_follow_parent(pvars->child, moby);
                ((struct Moby *)pvars->child)->draw_dist = 0x30;
                **(u8 ***)&((struct Moby *)pvars->child)->pvar = moby;
            }
        } else {
            pvars->child = moby_spawn(0x972, 0x80);
            if ((u8 *)(void *)pvars->child != 0) {
                moby_follow_parent(pvars->child, moby);
                ((struct Moby *)pvars->child)->draw_dist = 0x30;
            }
        }
    } else {
        pvars->child = moby_spawn(0xD75, 0x80);
        if ((u8 *)(void *)pvars->child != 0) {
            moby_follow_parent(pvars->child, moby);
            ((struct Moby *)pvars->child)->bangles = D_L19_001DCBDC;
            ((struct Moby *)pvars->child)->draw_dist = 0x30;
            if (moby->oclass == 0x93C) {
                struct Moby *m = pvars->child;
                m->scale = m->pclass->scale * 1.2f;
            }
        }
    }
}
/* localdecomp:end func_L19_00333468 */

/* localdecomp:start func_L19_00333580 */


extern s32 point_in_cuboid(void *, s32, s32);
extern u16 *moby_groups[];
extern u8 *moby_array;
extern u8 *cuboids;
extern s32 moby_group_total __attribute__((section(".sdata")));


/* Sets where a Gadgebot should walk. Starts from the given point, then checks the redirect mobys
   of its group: if one's cuboids hold the point (and the bot), the target becomes that moby's
   waypoint when it is at about the bot's height. */
void gadgebot_set_move_target(struct Moby *moby, vu0_v4 point) {
    struct GadgebotSetMoveTargetVars *pvars;
    u16 *entry;
    s32 group;
    s32 start;
    struct Moby *redirect;
    struct GadgebotSetMoveRedirectVars *redirect_pvars;
    u8 *cuboid;

    pvars = moby->pvar;
    pvars->point = point;
    start = pvars->group;
    if (start < 0) {
        return;
    }
    for (entry = moby_groups[start];
         (group = pvars->group, (group & 0xFF) != 255) && moby_group_total >= group && entry != 0 &&
         ((s16)entry[-1] >= 0 || entry == moby_groups[group]);
         entry++) {
        redirect = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (redirect == 0) {
            return;
        }
        redirect_pvars = redirect->pvar;
        if (point_in_cuboid(&pvars->point, redirect_pvars->cuboid_index, 0) != 0) {
            if (redirect_pvars->cuboid_index2 < 0 || point_in_cuboid(&moby->position, redirect_pvars->cuboid_index2, 0) != 0) {
                cuboid = (u8 *)((redirect_pvars->unk_04 << 7) + (s32)cuboids);
                if (fabs_asm(((Cuboid *)cuboid)->position.z - moby->position.z) < 2.5f) {
                    *(vu0_q *)&pvars->point = *(vu0_q *)&((Cuboid *)cuboid)->position;
                    return;
                }
            }
        }
    }
}
/* localdecomp:end func_L19_00333580 */

/* localdecomp:start func_L19_003336E0 */
extern s32 waypoint_steer(struct Moby *, s32, vu0_v4 *, vu0_v4 *, s32 *, s32, s32);
extern s32 walker_step_facing_point(void *, void *);
extern void gadgebot_push_aside(struct Moby *a0, float a1);

/* Walks a Gadgebot one frame toward its move target, going round obstacles by way of waypoints,
   and pushes other bots out of the way when it bumps into something. */
void gadgebot_walk(void *moby_arg) {
    struct Moby *moby = moby_arg;
    struct GadgebotWalkVars2 *pvars = (struct GadgebotWalkVars2 *)moby->pvar;
    vu0_q target;
    struct Moby *bumped;
    u8 *tg;
    f32 heading;

    target = *(vu0_q *)&pvars->unk_3C0;
    waypoint_steer(moby, *(s32 *)&pvars->unk_3AC, (vu0_v4 *)&target, (vu0_v4 *)(pvars->unk_3D0), (s32 *)(&pvars->unk_35C[76]), *(s32 *)&pvars->unk_358, 0);
    walker_step_facing_point(moby, &target);
    if (pvars->walker.contact_moby == 0) {
        return;
    }
    bumped = pvars->walker.ground_moby;
    if (bumped != 0 && bumped->oclass == 0x97A) {
        heading = moby->rotation.z;
    } else {
        bumped = pvars->walker.contact_moby;
        heading = fast_atan2(bumped->position.x - moby->position.x, bumped->position.y - moby->position.y);
        {
            f32 turn = angle_sub(heading, moby->rotation.z);
            f32 side = 1.5707964f;
            if (turn < 0.0f) {
                side = -1.5707964f;
            }
            heading = angle_add(side, moby->rotation.z);
        }
    }
    gadgebot_push_aside(moby, heading);
}
/* localdecomp:end func_L19_003336E0 */

/* localdecomp:start func_L19_003337D8 */
#include "vu0.h"


extern struct AreaTable *area_table;


/* Chooses the point to walk to. When the line to the target is clear (or only the allowed moby
   is in the way) it is kept; otherwise the visible waypoint of the set nearest the target is
   taken. Returns 0 when no new point can be found and the target has not moved. */
s32 waypoint_steer(struct Moby *moby, s32 set_index, vu0_v4 *target, vu0_v4 *last_target, s32 *current_node, s32 ignore_moby, s32 skip_line_check) {
    struct AreaTablePaths *set;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 delta;
    f32 dist_sq;
    f32 node_dist_sq;
    f32 best_dist_sq;
    s32 best;
    s32 i;
    s32 id;
    u8 *node_pos;

    if (set_index < 0 || set_index >= area_table->count) {
        return 1;
    }
    set = &area_table->paths[set_index];
    from = moby->position;
    to = *target;
    from.z = from.z + 0.4f;
    to.z = to.z + 0.4f;
    dist_sq = dist2_xy((u8 *)&from, (u8 *)&to);
    vec_sub_ab(&delta, &to, &from);
    vec_scale(&delta, &delta, sqrt_asm(dist_sq));
    if (skip_line_check == 0) {
        if (coll_line(&from, &to, 2, moby, 0) == 0 || (coll_hit_moby[0] == ignore_moby && ignore_moby != 0)) {
            *current_node = -1;
            *last_target = *target;
            return 1;
        }
    }
    best = -1;
    best_dist_sq = dist_sq * 4.0f + 100.0f;
    for (i = 0; i < set->count; i++) {
        id = set->ids[i];
        node_pos = cuboids + (id << 7);
        if (id == *current_node) {
            continue;
        }
        if (point_in_cuboid(&from, id, 0) != 0) {
            *current_node = set->ids[i];
            continue;
        }
        node_pos += 0x30;
        node_dist_sq = dist2_xy((u8 *)&to, node_pos);
        if (best_dist_sq < node_dist_sq) {
            continue;
        }
        if (coll_line(&from, node_pos, 2, moby, 0) == 0) {
            best_dist_sq = node_dist_sq;
            best = i;
        }
    }
    if (best < 0) {
        if (dist2_xy((u8 *)target, (u8 *)last_target) > 0.25f) {
            *target = *last_target;
        } else {
            return 0;
        }
    } else {
        *target = ((Cuboid *)((set->ids[best] << 7) + (s32)cuboids))->position;
    }
    return 1;
}
/* localdecomp:end func_L19_003337D8 */

/* localdecomp:start func_L19_00333A80 */
#include "vu0.h"
extern void matrix_transpose_rotation(void *, void *);
extern f32 vec_length_xy(void *);
/* Turns a Gadgebot's head toward a point: computes yaw and pitch in the bot's own space, clamps
   and halves them, and writes them to both joint layers. */
void gadgebot_look_at(struct Moby *moby_arg, void *point) {
    struct Moby *moby = moby_arg;
    struct GadgebotLookVars *pvars;
    vu0_v4 offset;
    vu0_v4 inverse[4];
    f32 yaw;
    f32 pitch;
    if (moby->oclass == 0x93C && moby->cur_seq == 1) {
        return;
    }
    pvars = moby->pvar;
    vec_sub_ab(&offset, point, &moby->position);
    matrix_transpose_rotation(inverse, moby->matrix);
    vec_rotate_by_matrix(&offset, &offset, inverse);
    switch (moby->oclass) {
    case 0x964:
        offset.z -= 0.1f;
        break;
    case 0x93C:
    case 0x940:
    case 0xA59:
        offset.z -= 0.8f;
        break;
    }
    yaw = fast_atan2(offset.x, offset.y);
    if (yaw > 1.5707964f) {
        yaw = 1.5707964f;
    } else if (yaw < -1.5707964f) {
        yaw = -1.5707964f;
    }
    yaw *= 0.5f;
    pitch = -fast_atan2(vec_length_xy(&offset), offset.z);
    if (pitch > 0.7853982f) {
        pitch = 0.7853982f;
    } else if (pitch < -0.7853982f) {
        pitch = -0.7853982f;
    }
    pitch *= 0.5f;
    pvars->yaw_298 = yaw;
    pvars->yaw_318 = yaw;
    pvars->pitch_294 = pitch;
    pvars->pitch_314 = pitch;
}
/* localdecomp:end func_L19_00333A80 */

/* localdecomp:start func_L19_00333C60 */
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern void gadgebot_look_at(struct Moby *, void *);
extern s32 hero_pickup_point[];

/* Idle behavior: the Gadgebot steps in place and, when on screen, every so often chooses a
   random direction to look in or a spell of watching the point at hero +0xE0. */
void gadgebot_idle(struct Moby *moby) {
    struct GadgebotIdleVars *pvars = moby->pvar;

    walker_step_in_place(moby);
    if (moby->in_view == 0) {
        return;
    }
    if (timer_tick(&pvars->timer) != 0) {
        if (moby->behavior == 2) {
            pvars->yaw_378 = rand_range_signed(0.08726646f, 1.0471976f);
            pvars->pitch_37C = rand_range(-0.34906584f, 0.0f);
            pvars->timer = rand_int(25, 37);
            pvars->unk_380 = 0;
        } else if (rand_below(4) == 0) {
            pvars->unk_380 = 1;
            pvars->timer = rand_int(150, 250);
        } else {
            pvars->yaw_378 = rand_range_signed(0.08726646f, 0.34906584f);
            pvars->pitch_37C = rand_range(-0.2617994f, 0.08726646f);
            pvars->timer = rand_int(50, 100);
            pvars->unk_380 = 0;
        }
    }
    if (pvars->unk_380 != 0) {
        gadgebot_look_at(moby, hero_pickup_point);
    } else {
        f32 pitch = pvars->pitch_37C;
        f32 yaw = pvars->yaw_378;
        pvars->pitch_314 = pitch;
        pvars->yaw_318 = yaw;
        pvars->pitch_294 = pitch;
        pvars->yaw_298 = yaw;
    }
}
/* localdecomp:end func_L19_00333C60 */

/* localdecomp:start func_L19_00333DC0 */
/* modelled on `gadgebot_find_socket` in the same file */

/* Returns the nearest enemy moby (type 5) within 15 units and about the same height in the
   groups listed in the Gadgebot's pvars, or 0. */
u8 *gadgebot_find_enemy(struct Moby *moby) {
    GadgebotSocketGroups *pvars = moby->pvar;
    u16 *entry;
    struct Moby *other;
    u8 *best = 0;
    f32 best_dist_sq = 225.0f;
    f32 dist_sq;
    s32 i;

    for (i = 0; i < 8; i++) {
        for (entry = moby_groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->ids[i]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (other->state == 0xFE)
                continue;
            if (other->state == 0xFD)
                continue;
            if ((other->mode_flags & 0x1000) && other->pclass->kind == 5 &&
                fabs_asm(moby->position.z - other->position.z) < 1.5f) {
                dist_sq = dist2_xy(&moby->position, &other->position);
                if (dist_sq < best_dist_sq) {
                    best_dist_sq = dist_sq;
                    best = other;
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L19_00333DC0 */

/* localdecomp:start func_L19_00333FC0 */
extern void moby_colour_pulse_update(void *a, void *b);
extern s32 timer_tick(void *a);
extern void gadgebot_glow_update(void *a);
extern void joint_layer_drive(void *a, void *b, s32 c, f32 d, f32 e);
extern u8 cheat_big_clank;
__asm__(".extern D_001D5470, 16");

/* Common end-of-frame work for a Gadgebot: color pulse, state counter, glow, and the two joint
   layers. */
void gadgebot_frame_end(struct Moby *moby) {
    struct GadgebotFrameEndVars *pvars = moby->pvar;
    moby_colour_pulse_update(moby, &pvars->reaction);
    if (moby->state_time < 0xFFFF) {
        moby->state_time = moby->state_time + 1;
    }
    timer_tick(pvars->unk_360);
    gadgebot_glow_update(moby);
    if (cheat_big_clank != 0 && moby->state != 1) {
        pvars->layer_230.factor = 1.75f;
    }
    joint_layer_drive(moby, &pvars->layer_230, 1, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, &pvars->layer_2B0, 0, 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L19_00333FC0 */

/* localdecomp:start func_L19_003340A0 */
extern f32 gadgebot_idle_glow_pulse_speed;
__asm__(".extern D_L19_001DCC28, 4");
extern f32 gadgebot_command_glow_pulse_speed;
__asm__(".extern D_L19_001DCC2C, 4");
extern f32 gadgebot_follow_glow_pulse_speed;
__asm__(".extern D_L19_001DCC30, 4");
extern f32 gadgebot_mode8_glow_pulse_speed;
__asm__(".extern D_L19_001DCC34, 4");
extern s32 gadgebot_idle_glow_colours[2];
__asm__(".extern D_L19_001DCBE8, 8");
extern s32 gadgebot_follow_glow_colours[2];
__asm__(".extern D_L19_001DCBF0, 8");
extern s32 gadgebot_attack_glow_colours[2];
__asm__(".extern D_L19_001DCBF8, 8");
extern s32 gadgebot_device_glow_colours[2];
__asm__(".extern D_L19_001DCC00, 8");
extern s32 gadgebot_socket_glow_colours[2];
__asm__(".extern D_L19_001DCC10, 8");
extern s32 gadgebot_lift_glow_colours[2];
__asm__(".extern D_L19_001DCC18, 8");
extern s32 gadgebot_mount_glow_colours[2];
__asm__(".extern D_L19_001DCC20, 8");
extern s32 colour_lerp(s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void gadgebot_group_glow_draw(struct Moby *);

/* Pulses a visible Gadgebot's glow color, with colors and speed chosen by its command, and once
   a frame registers one glow draw for its whole group. */
void gadgebot_glow_update(void *moby_arg) {
    struct Moby *moby = moby_arg;
    struct GadgebotGlowVars *pvars = moby->pvar;
    GadgebotGlowColours colors;
    f32 speed;
    u16 *entry;
    struct Moby *other;

    if (moby->in_view == 0) {
        return;
    }
    switch (moby->behavior) {
    case 1:
    case 7:
        colors.a = gadgebot_follow_glow_colours[0];
        colors.b = gadgebot_follow_glow_colours[1];
        speed = gadgebot_follow_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 8:
        colors.a = gadgebot_attack_glow_colours[0];
        colors.b = gadgebot_attack_glow_colours[1];
        speed = gadgebot_mode8_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 2:
        colors.a = gadgebot_attack_glow_colours[0];
        colors.b = gadgebot_attack_glow_colours[1];
        speed = gadgebot_command_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 3:
        colors.a = gadgebot_socket_glow_colours[0];
        colors.b = gadgebot_socket_glow_colours[1];
        speed = gadgebot_command_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 4:
        colors.a = gadgebot_mount_glow_colours[0];
        colors.b = gadgebot_mount_glow_colours[1];
        speed = gadgebot_command_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 5:
        colors.a = gadgebot_lift_glow_colours[0];
        colors.b = gadgebot_lift_glow_colours[1];
        speed = gadgebot_command_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 6:
        colors.a = gadgebot_device_glow_colours[0];
        colors.b = gadgebot_device_glow_colours[1];
        speed = gadgebot_command_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 0:
    default:
        colors.a = gadgebot_idle_glow_colours[0];
        colors.b = gadgebot_idle_glow_colours[1];
        speed = gadgebot_idle_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    }
    pvars->angle = angle_add(pvars->angle, speed);
    moby->glow_color = colour_lerp(colors.a, colors.b, fast_sin(pvars->angle) * 0.5f + 0.5f);
    if (pvars->unk_368 != frame_counter) {
        for (entry = moby_groups[moby->group];
             moby->group != 0xFF && moby->group <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[moby->group]);
             entry++) {
            other = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
            if (other == 0)
                break;
            ((struct GadgebotGlowVars2 *)other->pvar)->unk_368 = frame_counter;
        }
        draw_callback2_add(gadgebot_group_glow_draw, moby);
    }
}
/* localdecomp:end func_L19_003340A0 */

/* localdecomp:start func_L19_003343A8 */
extern s32 gadgebot_glow_joints_964[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC38, 4");
extern s32 gadgebot_glow_joints_93c[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC50, 4");
extern s32 gadgebot_glow_joints_940[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC60, 4");
extern s32 gadgebot_glow_joints_default[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC70, 4");
extern vu0_v4 gadgebot_glow_offsets_93c[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC80, 4");
extern vu0_v4 gadgebot_glow_offsets_940[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCCB0, 4");
extern vu0_v4 gadgebot_glow_offsets_default[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCCE0, 4");
extern vu0_v4 gadgebot_glow_offsets_964[];
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_billboard_draw(void *, s32, f32, f32);

/* Draw callback: draws the glows of every live, on-screen Gadgebot in a group at the joints and
   offsets that go with its class. */
void gadgebot_group_glow_draw(struct Moby *moby) {
    u16 *entry;
    struct Moby *bot;
    s32 *joints;
    vu0_v4 *offsets;
    s32 glow_count;
    s32 i;
    f32 size;
    u8 joint_matrix[0x40];
    vu0_v4 point;

    for (entry = moby_groups[moby->group];
         moby->group != 0xFF && moby->group <= moby_group_total && entry != 0 &&
         ((s16)entry[-1] >= 0 || entry == moby_groups[moby->group]);
         entry++) {
        bot = moby_array + ((*entry & 0x7FFF) << 8);
        if (bot == 0)
            return;
        if (bot->in_view == 0)
            continue;
        if (bot->state == 0xFE)
            continue;
        if (bot->state == 0xFD)
            continue;
        switch (bot->oclass) {
        case 0x940:
            joints = gadgebot_glow_joints_940;
            offsets = gadgebot_glow_offsets_940;
            glow_count = 3;
            break;
        case 0x93C:
            joints = gadgebot_glow_joints_93c;
            offsets = gadgebot_glow_offsets_93c;
            glow_count = 3;
            break;
        case 0x964:
            joints = gadgebot_glow_joints_964;
            offsets = gadgebot_glow_offsets_964;
            glow_count = 5;
            break;
        default:
            joints = gadgebot_glow_joints_default;
            offsets = gadgebot_glow_offsets_default;
            glow_count = 3;
            break;
        }
        for (i = 0; i < glow_count; i++) {
            moby_joint_matrix(bot, joints[i], joint_matrix);
            point = offsets[i];
            size = point.w * bot->scale / bot->pclass->scale;
            point.w = 1.0f;
            vec4_transform(&point, &point, joint_matrix);
            fx_billboard_draw(&point, bot->glow_color, size, 0.08f);
        }
    }
}
/* localdecomp:end func_L19_003343A8 */

/* localdecomp:start func_L19_003345D0 */

/* Returns the nearest socket (class 0xEF9) within 15 units that is ready to take a Gadgebot, or
   0. */
u8 *gadgebot_find_socket(struct Moby *moby) {
    GadgebotSocketGroups *pvars = moby->pvar;
    u16 *entry;
    struct Moby *other;
    u8 *best = 0;
    f32 best_dist_sq = 225.0f;
    f32 dist_sq;
    s32 i;

    for (i = 0; i < 8; i++) {
        for (entry = moby_groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->ids[i]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (fabs_asm(moby->position.z - other->position.z) < 2.0f) {
                if (other->oclass == 0xEF9) {
                    if (gadgebot_socket_bots_needed(other)) {
                        dist_sq = dist2_xy(&moby->position, &other->position);
                        if (dist_sq < best_dist_sq) {
                            best_dist_sq = dist_sq;
                            best = other;
                        }
                    }
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L19_003345D0 */

/* localdecomp:start func_L19_003347B0 */


/* Returns the first class 0x97A moby in the listed groups whose cuboid holds the Gadgebot or the
   hero, or 0. */
struct Moby *gadgebot_find_mount(struct Moby *moby) {
    GadgebotSocketGroups *pvars = moby->pvar;
    u16 *entry;
    struct Moby *other;
    s32 i = 0;

    while (i < 8) {
        u16 **groups = moby_groups;
        for (entry = groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF &&
             pvars->ids[i] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == groups[pvars->ids[i]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (other->oclass == 0x97A) {
                if (moby_cuboid_has_point(other, &moby->position))
                    return other;
                if (moby_cuboid_has_point(other, hero_position_short))
                    return other;
            }
        }
        i++;
    }
    return 0;
}
/* localdecomp:end func_L19_003347B0 */

/* localdecomp:start func_L19_00334958 */
extern s32 arena_blade_enemy_is_inactive(void *);


/* Returns the nearest class 0xE87 or 0xE88 moby in state 1 within 14 units, or 0. */
u8 *gadgebot_find_liftable(struct Moby *moby) {
    GadgebotSocketGroups *pvars = moby->pvar;
    u16 *entry;
    struct Moby *other;
    u8 *best = 0;
    f32 best_dist_sq = 196.0f;
    f32 dist_sq;
    s32 i;

    for (i = 0; i < 8; i++) {
        for (entry = moby_groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->ids[i]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if ((u16)other->oclass == 0xE87 || (u16)other->oclass == 0xE88) {
                if (arena_blade_enemy_is_inactive(other)) {
                    dist_sq = dist2_xy(&moby->position, &other->position);
                    if (dist_sq < best_dist_sq) {
                        best_dist_sq = dist_sq;
                        best = other;
                    }
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L19_00334958 */

/* localdecomp:start func_L19_00334B10 */
extern s32 arena_hover_enemy_is_inactive(void *);


/* Returns the nearest class 0xB10 moby, or class 0xF4D moby in state 1, within 10 units, or 0. */
u8 *gadgebot_find_device(struct Moby *moby) {
    GadgebotSocketGroups *pvars = moby->pvar;
    u16 *entry;
    struct Moby *other;
    u8 *best = 0;
    f32 best_dist_sq = 100.0f;
    f32 dist_sq;
    s32 class_id;
    s32 i;

    for (i = 0; i < 8; i++) {
        for (entry = moby_groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->ids[i]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (other->state == 0xFE)
                continue;
            if (other->state == 0xFD)
                continue;
            class_id = other->oclass;
            if (class_id == 0xB10 || class_id == 0xF4D) {
                if (class_id == 0xF4D && arena_hover_enemy_is_inactive(other) == 0)
                    continue;
                dist_sq = dist2_xy(&moby->position, &other->position);
                if (dist_sq < best_dist_sq) {
                    best_dist_sq = dist_sq;
                    best = other;
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L19_00334B10 */

/* localdecomp:start func_L19_00334CF0 */
typedef struct {
    u8 pad[0x330];
    s32 ids[8];
    u8 pad350[4];
    u8 *target;
} GadgebotRespawnVars;
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);

/* Finds the nearest place to respawn a destroyed Gadgebot: its current one, a class 0x972 moby
   with a clear spot above it, or a class 0x1BB2 moby in state 3. Writes that moby's position (on
   the ground) and rotation, and returns it, or 0. */
u8 *gadgebot_find_respawn(struct Moby *moby, vu0_v4 *pos_out, vu0_v4 *rot_out) {
    GadgebotRespawnVars *pvars = moby->pvar;
    u16 *entry;
    struct Moby *other;
    struct Moby *best;
    f32 best_dist_sq;
    f32 dist_sq;
    s32 i;
    vu0_v4 above;

    if (pvars->target != 0) {
        best_dist_sq = vec_distance_squared(&moby->position, pvars->target + 0x10);
    } else {
        best_dist_sq = 1000000.0f;
    }
    best = (struct Moby *)pvars->target;
    for (i = 0; i < 8; i++) {
        for (entry = moby_groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->ids[i]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (other->oclass == 0x972) {
                dist_sq = vec_distance_squared(&moby->position, &other->position);
                if (dist_sq < best_dist_sq) {
                    above = *(vu0_v4 *)&other->position;
                    above.z += 1.0f;
                    if (coll_sphere_push(&above, 0, moby, 0.5f) == 0) {
                        best_dist_sq = dist_sq;
                        best = other;
                    }
                }
            } else if (other->oclass == 0x1BB2 && other->state == 3) {
                f32 pod_dist_sq = vec_distance_squared(&moby->position, &other->position);
                if (pod_dist_sq < best_dist_sq) {
                    best_dist_sq = pod_dist_sq;
                    best = other;
                }
            }
        }
    }
    if (best != 0) {
        *rot_out = best->rotation;
        *pos_out = best->position;
        pos_out->z = raycast_down_height_front(pos_out, 0, 0, 0.5f);
    }
    return (u8 *)best;
}
/* localdecomp:end func_L19_00334CF0 */

/* localdecomp:start func_L19_00334F80 */
#include "vu0.h"

/* Tells idle bots of the same group that stand just ahead of this one to step aside in the given
   heading (state 5). */
void gadgebot_push_aside(struct Moby *moby, float heading) {
    vu0_v4 offset;
    unsigned short *entry;
    struct Moby *other;
    struct GadgebotPushAsideVars *other_pvars;
    if (moby->group == 0xFF)
        return;
    for (entry = moby_groups[moby->group];
         moby->group != 0xFF && moby->group <= moby_group_total && entry != 0 &&
         ((entry != 0 && (short)entry[-1] >= 0) || entry == moby_groups[moby->group]);
         entry++) {
        other = moby_array + ((*entry & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other->state == 1)
            continue;
        if (other->behavior < 2) {
            vec_sub_ab(&offset, &other->position, &moby->position);
            vec_to_moby_space(moby, &offset.x, &offset.x, 0);
            if (offset.x > 0.0f && offset.x < 1.0f && fabs_asm(offset.y) < 0.7f && fabs_asm(offset.z) < 0.5f) {
                other_pvars = other->pvar;
                moby_set_state(other, 5, 1);
                other_pvars->heading = heading;
                other->state_time = 0;
            }
        }
    }
}
/* localdecomp:end func_L19_00334F80 */

/* localdecomp:start func_L19_00335130 */
extern s32 hero_ground_moby[];

/* Returns 1 if the hero, or any Gadgebot of the group, is standing on this bot's target moby. */
s32 gadgebot_target_occupied(struct Moby *moby) {
    struct GadgebotTargetOccupiedVars *pvars;
    u16 *entry;
    struct Moby *other;

    if (hero_ground_moby[0] == ((struct GadgebotGlowVars2 *)moby->pvar)->unk_358)
        return 1;
    pvars = moby->pvar;
    if (moby->group == 0xFF)
        return 0;
    for (entry = moby_groups[moby->group];
         moby->group != 0xFF && moby->group <= moby_group_total && entry != 0 &&
         ((entry != 0 && (s16)entry[-1] >= 0) || entry == moby_groups[moby->group]);
         entry++) {
        other = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (other == 0)
            break;
        if (((struct GadgebotGlowVars2 *)other->pvar)->unk_1C8 == pvars->unk_358)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L19_00335130 */

/* localdecomp:start func_L19_00335210 */

/* Returns 1 unless another Gadgebot of the group with the same target is closer to the point
   than this one. */
int gadgebot_is_closest(struct Moby *moby, u8 *point) {
    struct GadgebotIsClosestVars *pvars = moby->pvar;
    f32 dist_sq;
    u16 *entry;
    struct Moby *other;

    dist_sq = dist2_xy(&moby->position, point);
    for (entry = moby_groups[moby->group];
         moby->group != 0xFF && moby->group <= moby_group_total && entry != 0 &&
         ((entry != 0 && (s16)entry[-1] >= 0) || entry == moby_groups[moby->group]);
         entry++) {
        other = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (other == 0)
            return 1;
        if ((u8 *)other == moby)
            continue;
        if (((struct GadgebotGlowVars2 *)other->pvar)->unk_358 == pvars->unk_358 &&
            dist2_xy(&other->position, point) < dist_sq)
            return 0;
    }
    return 1;
}
/* localdecomp:end func_L19_00335210 */

/* localdecomp:start func_L19_00335330 */
extern void moby_pick_end_point(void *, void *, void *);
extern char hero_position[];


/* Takes a Gadgebot off what it is riding: picks an end point beside it and, if the way there is
   clear, clears the mount's triggered flag and hops down (state 16). */
void gadgebot_dismount(struct Moby *moby) {
    t0v exit_point;
    vu0_v4 probe;
    struct GadgebotDismountVars *pvars = moby->pvar;
    moby_pick_end_point(&pvars->moby->bsphere, hero_position, &exit_point);
    probe = exit_point;
    probe.z += pvars->walker_radius + pvars->clearance;
    if (coll_sphere_push(&probe, 0, moby, pvars->walker_radius) == 0) {
        *(vu0_v4 *)&pvars->exit_point = exit_point;
        moby_set_triggered(&pvars->moby->bsphere, 0);
        pvars->moby = 0;
        moby->collision = (((s32 *)moby->pclass))[4];
        moby_set_state(moby, 0x10, 4);
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0x11);
        }
    }
}
/* localdecomp:end func_L19_00335330 */
