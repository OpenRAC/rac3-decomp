#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L19_003309C0 */
#include "structs/shared_gameplay_records.h"
#include "vu0.h"


typedef struct {
    /* 0x000 */ u8  pad0[0x80];
    /* 0x080 */ struct HitReaction reaction;
    /* 0x140 */ struct WalkerRecord walker;
    /* 0x230 */ u8 unk_230[0x124];
    /* 0x354 */ struct Moby * moby;
    /* 0x358 */ struct Moby * moby2;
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
    /* 0x3C0 */ vu0_v4  position;
} GadgebotVars;

extern struct Hero hero_us;
extern u8 hero_position_us[];
extern s32 level_current_us;
extern s32 D_001A80A8[];
extern s32 D_L19_001DF240_003309C0;
extern s32 D_L19_001DCC20_003309C0;
extern s32 D_L19_001E8E58_00332360[];
extern s32 level_chunk_is_current_at(void *);
extern void gadgebot_status_update(void *);
extern void help_show(s32, s32);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove_us(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void moby_anim_blend_us(u8 *, s32, s32, s32);
extern void gadgebot_idle_us(u8 *);
extern void gadgebot_set_move_target(u8 *, vu0_v4);
extern f32 dist2_xy(u8 *, u8 *);
extern void gadgebot_walk(void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 timer_tick_us(void *);
extern void gadgebot_socket_front_point(void *, void *);
extern f32 angle_between_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern int gadgebot_is_closest(u8 *, u8 *);
extern s32 gadgebot_socket_bots_needed(u8 *);
extern void gadgebot_socket_accept_bot(void *, void *);
extern void vec_to_moby_space_us(u8 *, float *, float *, int);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern u8 *gadgebot_find_enemy(u8 *);
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern void ball_damage_pushed_at_joint(u8 *, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 walker_step_in_place(void *);
extern void moby_get_end_points(u8 *, void *, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 vec_move_towards(f32, u8 *, u8 *);
extern s32 gadgebot_target_occupied(u8 *);
extern s32 moby_cuboid_has_point(u8 *, u8 *);
extern void func_L19_00334958_003309C0(u8 *);
extern void vec_clamp_length_us(void *, f32);
extern void gadgebot_side_point(void *, void *, void *);
extern void moby_point_position_us(void *, s32, void *);
extern void gadgebot_set_target_height(void *, f32);
extern void moby_front_point_2(void *, void *);
extern void moby_front_point(void *, void *);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern u8 *gadgebot_find_respawn();
extern s32 class_9bb_call_first_handler(void *, void *, void *, s32, s32);
extern void gadgebot_frame_end_us(u8 *);
extern void moby_env_transition_apply(void *);


/* Main update of a Gadgebot. It runs only while the hero is in one of the two bodies that command
   them (classes 0x57 and 0x18B2), handles the current command and state (following, waiting,
   fighting, filling sockets, riding, lifting, operating, being thrown, respawning), then does the
   common per-frame work. */
void gadgebot_update_us(struct Moby *m) {
    GadgebotVars *pv;

    if (level_chunk_is_current_at(&m->position) == 0) {
        return;
    }
    pv = m->pvar;
    gadgebot_status_update(m);
    {
        struct Hero *hero = (&hero_us);
        struct Moby *h = hero->body_moby;
        if (h->oclass != 0x57 && h->oclass != 0x18B2) {
            return;
        }
    }
    switch (m->behavior) {
    case 0:
        break;
    case 1:
        if (level_current_us == 0x1B || level_current_us == 8) {
            s32 t = D_001A80A8[0];
            s32 k = 1 << level_current_us;
            if ((t & k) == 0) {
                help_show(0xB93, 0x36);
            }
        }
        if (moby_substate_entered(m)) {
            walker_set_params(m, 0.0016666667f, 0.050000004f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
            pv->walker.brake = 0.0055555557f;
            pv->walker.stop_distance = 0.5f;
        }
        break;
    case 2:
        if (moby_substate_entered(m)) {
            walker_set_params(m, 0.0027777778f, 0.083333336f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            pv->walker.brake = 0.0055555557f;
            pv->walker.stop_distance = 0.0f;
        }
        break;
    case 3:
        if (moby_substate_entered(m)) {
            walker_set_params(m, 0.0016666667f, 0.050000004f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            pv->walker.brake = 0.0055555557f;
            pv->walker.stop_distance = 0.1f;
        }
        break;
    case 4:
        if (moby_substate_entered(m)) {
            walker_set_params(m, 0.0016666667f, 0.050000004f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
            pv->walker.brake = 0.0016666667f;
            pv->walker.stop_distance = 0.4f;
        }
        break;
    case 5:
        if (moby_substate_entered(m)) {
            walker_set_params(m, 0.0016666667f, 0.050000004f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
            pv->walker.brake = 0.0016666667f;
            pv->walker.stop_distance = 0.05f;
        }
        break;
    case 6:
        if (moby_substate_entered(m)) {
            walker_set_params(m, 0.0016666667f, 0.050000004f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            pv->walker.brake = 0.005f;
            pv->walker.stop_distance = 0.05f;
        }
        break;
    case 8: {
        s32 r = enemy_knockback_update(m, &pv->reaction.pulse.timer);
        if (r & 1) {
            moby_remove_us(m);
            return;
        }
        if (r & 2) {
            moby_set_state(m, 2, 0);
        }
        break;
    }
    }
    switch (m->state) {
    case 1:
        if (pv->moby != 0 && moby_is_triggered(pv->moby)) {
            moby_set_state(m, 4, 1);
        }
        break;
    case 2:
        if (moby_state_entered(m)) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, rand_below_us(((GadgebotClass *)m->pclass)->unk_48->unk_10), 0xF);
            }
            pv->unk_370 = 2;
            pv->walker.stop_distance = 0.5f;
            pv->unk_374 = rand_int_us(0x3C, 0x78);
            pv->unk_378 = 0;
            pv->unk_37C = 0;
        }
        gadgebot_idle_us((u8 *)m);
        break;
    case 4:
        if (moby_state_entered(m)) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us((u8 *)m, 0, rand_below_us(((GadgebotClass *)m->pclass)->unk_48->unk_10), 0xF);
            }
            pv->unk_370 = 2;
            pv->walker.stop_distance = 0.5f;
            {
                struct Hero *hero = ((u8 *)&hero_us);
                pv->moby2 = (struct Moby *)hero->body_moby;
            }
        }
        {
            {
                vu0_v4 cam = *(vu0_v4 *)hero_position_us;
                gadgebot_set_move_target((u8 *)m, cam);
            }
        }
        if (dist2_xy((u8 *)&pv->position, (u8 *)&m->position) > 9.0f) {
            moby_set_state((u8 *)m, 3, -1);
            break;
        }
        gadgebot_idle_us((u8 *)m);
        break;
    case 3: {
        f32 d;
        if (moby_state_entered(m)) {
            if (m->cur_seq != 2) {
                moby_anim_blend_us((u8 *)m, 2, rand_below_us(((GadgebotClass *)m->pclass)->unk_50->unk_10), 0xA);
            }
            pv->walker.stop_distance = 0.5f;
            {
                struct Hero *hero = ((u8 *)&hero_us);
                pv->moby2 = (struct Moby *)hero->body_moby;
            }
        }
        {
            {
                vu0_v4 cam = *(vu0_v4 *)hero_position_us;
                gadgebot_set_move_target((u8 *)m, cam);
            }
        }
        gadgebot_walk(m);
        d = dist2_xy((u8 *)&pv->position, (u8 *)&m->position);
        if (d < 1.0f || (pv->walker.blocked_frames >= 0x79 && d < 9.0f)) {
            moby_set_state((u8 *)m, 4, -1);
        }
        break;
    }
    case 5:
        if (moby_state_entered(m)) {
            if (m->cur_seq != 2) {
                moby_anim_blend_us((u8 *)m, 2, rand_below_us(((GadgebotClass *)m->pclass)->unk_50->unk_10), 0x14);
            }
            pv->walker.stop_distance = 0.1f;
            pv->position.x = fast_cos_us(pv->angle);
            pv->position.y = fast_sin_us(pv->angle);
            pv->position.z = 0.0f;
            vec_add_ab(&pv->position, &pv->position, &m->position);
        }
        gadgebot_walk(m);
        if (m->state_time >= 0x1F) {
            moby_set_state((u8 *)m, 4, -1);
        }
        break;
    case 6:
        if (moby_state_entered(m)) {
            switch (m->oclass) {
            case 0x93C:
            case 0x940:
                if (m->cur_seq != 3) {
                    moby_anim_blend_us((u8 *)m, 3, 0, 0x14);
                }
                break;
            case 0xA59:
                if (m->cur_seq != 3) {
                    moby_anim_blend_us((u8 *)m, 3, 0, 0x14);
                }
                break;
            }
        }
        {
            struct Hero *hero = ((u8 *)&hero_us);
            walker_turn_towards(m, fast_atan2_us(hero->pos.x - m->position.x, hero->pos.y - m->position.y));
        }
        if (m->anim_flags & 2) {
            moby_set_state((u8 *)m, 4, -1);
        }
        break;
    case 7:
        if (moby_state_entered(m)) {
            pv->walker.stop_distance = 0.1f;
        }
        if (pv->walker.stop_distance < vec_distance_xy_us(&m->position, &pv->position)) {
            if (m->cur_seq != 2) {
                moby_anim_blend_us((u8 *)m, 2, rand_below_us(((GadgebotClass *)m->pclass)->unk_50->unk_10), 0xA);
            }
            gadgebot_walk(m);
        } else {
            if (m->cur_seq != 0) {
                moby_anim_blend_us((u8 *)m, 0, rand_below_us(((GadgebotClass *)m->pclass)->unk_48->unk_10), 0x14);
            }
        }
        if (timer_tick_us(pv->unk_36C)) {
            moby_set_state((u8 *)m, 4, -1);
        }
        break;
    case 11: {
        {
            vu0_v4 v;
            f32 a;
            struct Moby *t;
            if (moby_state_entered(m)) {
                if (m->cur_seq != 2) {
                    moby_anim_blend_us((u8 *)m, 2, rand_below_us(((GadgebotClass *)m->pclass)->unk_50->unk_10), 0xA);
                }
            }
            gadgebot_socket_front_point(pv->moby2, &v);
            t = pv->moby2;
            a = angle_between_us(t->rotation.z, fast_atan2_us(m->position.x - t->position.x, m->position.y - t->position.y));
            if (fabs_asm(a) > 1.0471976f) {
                f32 d = vec_distance_xy_us(&pv->moby2->position, &v);
                f32 h = a * 0.5f;
                pv->position.x = fast_cos_us(angle_add_us(pv->moby2->rotation.z, h)) * d;
                pv->position.y = fast_sin_us(angle_add_us(pv->moby2->rotation.z, h)) * d;
                pv->position.z = 0.0f;
                vec_add_ba(&pv->position, &pv->position, &pv->moby2->position);
            } else {
                pv->position = v;
            }
            if ((D_L19_001DF240_003309C0 & 3) == (((s32)m >> 8) & 3)) {
                if (gadgebot_is_closest((u8 *)m, (u8 *)&v)) {
                    pv->walker.radius = 0.05f;
                } else {
                    pv->walker.radius = 0.1f;
                }
            }
            gadgebot_walk(m);
            if (!gadgebot_socket_bots_needed((u8 *)pv->moby2) || pv->walker.blocked_frames >= 0x79) {
                pv->walker.radius = 0.1f;
                moby_set_state((u8 *)m, 4, 1);
            } else if (dist2_xy((u8 *)&m->position, (u8 *)&v) <= pv->walker.stop_distance * pv->walker.stop_distance) {
                moby_set_state((u8 *)m, 0xC, -1);
            }
        }
        break;
    }
    case 12:
        if (moby_state_entered(m)) {
            gadgebot_socket_accept_bot(pv->moby2, m);
            pv->walker.turn_limit = DEG_TO_RAD(10.0f);
            pv->walker.stop_distance = 0.0f;
            vec_to_moby_space_us((u8 *)pv->moby2, (float *)&pv->walker.velocity, (float *)&pv->walker.velocity, 0);
            pv->walker.velocity.y = 0.0f;
            vec_rotate_by_matrix_us(&pv->walker.velocity, &pv->walker.velocity, pv->moby2->matrix);
            pv->walker.radius = 0.0f;
            pv->walker.clearance = 0.0f;
        }
        pv->position = pv->moby2->position;
        gadgebot_walk(m);
        if (vec_distance_xy_us(&m->position, &pv->moby2->position) < 0.1f) {
            moby_remove_us(m);
            return;
        }
        break;
    case 8: {
        struct Moby *t;
        if (moby_state_entered(m)) {
            if (m->cur_seq != 3) {
                moby_anim_blend_us((u8 *)m, 3, rand_below_us(((GadgebotClass *)m->pclass)->unk_54->unk_10), 0xA);
            }
        }
        t = pv->moby2;
        if (t == 0 || t->state == 0xFE || t->state == 0xFD || (D_L19_001DF240_003309C0 & 7) == (((s32)m >> 8) & 7)) {
            pv->moby2 = (struct Moby *)gadgebot_find_enemy((u8 *)m);
            if (pv->moby2 == 0) {
                moby_set_state((u8 *)m, 0xA, -1);
                break;
            }
        }
        pv->position = pv->moby2->position;
        gadgebot_walk(m);
        if ((D_L19_001DF240_003309C0 & 3) == (((s32)m >> 8) & 3)) {
            vu0_v4 a;
            vu0_v4 b;
            a = m->position;
            a.z = a.z + 0.2f;
            vec_scale_us(&b, m->matrix, 0.4f);
            vec_add_ab(&b, &b, &m->position);
            b.z = b.z + 0.2f;
            if (coll_line_us(&a, &b, 0, m, 0) && D_L19_001E8E58_00332360[0] == (s32)pv->moby2) {
                moby_set_state((u8 *)m, 9, -1);
            }
        }
        break;
    }
    case 9:
        if (moby_state_entered(m)) {
            if (m->cur_seq != 4) {
                moby_anim_blend_us((u8 *)m, 4, 0, 0xA);
            }
        } else if (anim_frame_reached_us(m, 14.0f)) {
            ball_damage_pushed_at_joint((u8 *)m, 1, 0x10000, 0, 1, 0, 0.4f, 4.0f, 1.0f);
        } else if (m->anim_flags & 2) {
            pv->moby2 = (struct Moby *)gadgebot_find_enemy((u8 *)m);
            if (pv->moby2 != 0) {
                moby_set_state((u8 *)m, 8, -1);
            } else {
                moby_set_state((u8 *)m, 0xA, -1);
            }
        } else {
            walker_step_in_place(m);
        }
        break;
    case 10:
        if (moby_state_entered(m)) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us((u8 *)m, 0, rand_below_us(((GadgebotClass *)m->pclass)->unk_48->unk_10), 0xF);
            }
        }
        if ((D_L19_001DF240_003309C0 & 7) == (((s32)m >> 8) & 7)) {
            pv->moby2 = (struct Moby *)gadgebot_find_enemy((u8 *)m);
        }
        gadgebot_idle_us((u8 *)m);
        if (pv->moby2 != 0) {
            moby_set_state((u8 *)m, 8, -1);
        } else if (m->state_time >= 0x12D) {
            moby_set_state((u8 *)m, 4, 1);
        }
        break;
    case 13: {
        {
            vu0_v4 a;
            vu0_v4 b;
            f32 d;
            if (moby_state_entered(m)) {
                if (m->cur_seq != 2) {
                    moby_anim_blend_us((u8 *)m, 2, rand_below_us(((GadgebotClass *)m->pclass)->unk_50->unk_10), 0xA);
                }
            }
            moby_get_end_points((u8 *)pv->moby2, &a, &b);
            d = dist2_xy((u8 *)&m->position, (u8 *)&a);
            if (d < dist2_xy((u8 *)&m->position, (u8 *)&b)) {
                pv->position = a;
            } else {
                pv->position = b;
            }
            gadgebot_walk(m);
            if (pv->walker.status & 0x80) {
                moby_set_state((u8 *)m, 0xE, -1);
            }
        }
        break;
    }
    case 14:
        if (moby_state_entered(m)) {
            if (m->cur_seq != 4) {
                moby_anim_blend_us((u8 *)m, 4, 0, 0xA);
            }
            m->collision = 0;
            vec_sub_ab(&pv->position, &pv->position, &pv->moby2->position);
            vec_to_moby_space_us((u8 *)pv->moby2, (float *)&pv->position, (float *)&pv->position, 0);
            pv->position.y = 0.0f;
            if (pv->position.x < pv->position.y) {
                pv->position.x = -3.8f;
            } else {
                pv->position.x = 3.8f;
            }
            vec_rotate_by_matrix_us(&pv->position, &pv->position, pv->moby2->matrix);
            vec_add_ab(&pv->position, &pv->position, &pv->moby2->position);
        }
        {
            struct Moby *t = pv->moby2;
            walker_turn_towards(m, fast_atan2_us(t->position.x - m->position.x, t->position.y - m->position.y));
        }
        if (moby_anim_frame_number(m) > 11.0f) {
            vec_move_towards(0.13333334f, (u8 *)&m->position, (u8 *)&pv->position);
        }
        if (m->anim_flags & 2) {
            moby_set_state((u8 *)m, 0xF, -1);
            if (m->cur_seq != 5) {
                moby_anim_blend_us((u8 *)m, 5, 0, 5);
            }
            moby_set_triggered(pv->moby2, 1);
        }
        break;
    case 15:
        if (moby_state_entered(m)) {
            pv->walker.ground_moby = 0;
        }
        if (dist2_xy(hero_position_us, (u8 *)&pv->moby2->position) > 144.0f) {
            if (!gadgebot_target_occupied((u8 *)m) && !moby_cuboid_has_point((u8 *)pv->moby2, hero_position_us)) {
                func_L19_00334958_003309C0((u8 *)m);
            }
        }
        break;
    case 16: {
        {
            vu0_v4 d;
            vec_sub_ba(&d, &pv->position, &m->position);
            vec_clamp_length_us(&d, 0.4166667f);
            vec_add_ab(&m->position, &m->position, &d);
            if (m->prev_seq == m->cur_seq) {
                m->position = pv->position;
                moby_set_state((u8 *)m, 6, 1);
            }
        }
        break;
    }
    case 17:
        if (moby_state_entered(m)) {
            if (m->cur_seq != 2) {
                moby_anim_blend_us((u8 *)m, 2, rand_below_us(((GadgebotClass *)m->pclass)->unk_50->unk_10), 0xA);
            }
        }
        gadgebot_side_point(pv->moby2, &m->position, &pv->position);
        gadgebot_walk(m);
        if (pv->walker.status & 0x80) {
            moby_set_state((u8 *)m, 0x12, -1);
            moby_set_triggered(pv->moby2, 1);
        }
        break;
    case 18:
        if (moby_state_entered(m)) {
            if (m->cur_seq != 4) {
                moby_anim_blend_us((u8 *)m, 4, 0, 0xA);
            }
        }
        {
            struct Moby *t = pv->moby2;
            walker_turn_towards(m, fast_atan2_us(t->position.x - m->position.x, t->position.y - m->position.y));
        }
        if (m->prev_seq == m->cur_seq) {
            if (moby_anim_frame_number(m) >= 10.0f) {
                vu0_v4 a;
                moby_point_position_us(m, 2, &a);
                gadgebot_set_target_height(pv->moby2, a.z - m->position.z);
            }
            if (m->anim_flags & 2) {
                moby_set_state((u8 *)m, 6, 1);
                moby_set_triggered(pv->moby2, 0);
            }
        }
        break;
    case 19:
        if (moby_state_entered(m)) {
            if (m->cur_seq != 2) {
                moby_anim_blend_us((u8 *)m, 2, rand_below_us(((GadgebotClass *)m->pclass)->unk_50->unk_10), 0xA);
            }
        }
        switch (pv->moby2->oclass) {
        case 0xB10:
            moby_front_point_2(pv->moby2, &pv->position);
            break;
        case 0xF4D:
            moby_front_point(pv->moby2, &pv->position);
            break;
        }
        gadgebot_walk(m);
        if (pv->walker.status & 0x80) {
            moby_set_state((u8 *)m, 0x14, -1);
        }
        break;
    case 20:
        if (moby_state_entered(m)) {
            if (m->cur_seq != 5) {
                moby_anim_blend_us((u8 *)m, 5, 0, 0xA);
            }
        }
        {
            struct Moby *t = pv->moby2;
            walker_turn_towards(m, fast_atan2_us(t->position.x - m->position.x, t->position.y - m->position.y));
        }
        if (m->anim_flags & 2) {
            moby_set_state((u8 *)m, 6, 1);
        } else if (anim_frame_reached_us(m, 20.0f)) {
            moby_set_triggered(pv->moby2, 1);
        }
        break;
    case 21: {
        {
            vu0_v4 a;
            vu0_v4 b;
            vu0_v4 c;
            f32 h;
            vec_add_ba(&m->position, &m->position, &pv->walker.velocity);
            qzero(&a);
            qzero(&b);
            switch (m->oclass) {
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
            vec_rotate_by_matrix_us(&a, &a, m->matrix);
            if (pv->walker.velocity.z < 0.0f) {
                pv->walker.velocity.z = pv->walker.velocity.z - pv->unk_388;
                if (0.0f < m->rotation.y) {
                    approach_eased_us(&m->rotation.y, pv->vel, 0.0f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
                } else {
                    m->rotation.y = angle_sub_us(m->rotation.y, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
                }
                if (m->position.z < pv->unk_3A0) {
                    f32 g = raycast_down_height_us(&m->position, 0, 0, 0.5f);
                    if (m->position.z <= g) {
                        m->position.z = g;
                        moby_set_state((u8 *)m, 4, 1);
                    }
                }
            } else {
                pv->walker.velocity.z = pv->walker.velocity.z - pv->unk_384;
                m->rotation.y = angle_sub_us(m->rotation.y, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
            }
            mat3_from_euler_vu0_us(m->matrix, &m->rotation.x);
            vec_rotate_by_matrix_us(&b, &b, m->matrix);
            vec_sub_ba(&c, &a, &b);
            vec_add_ab(&m->position, &m->position, &c);
        }
        break;
    }
    case 23:
        if ((D_L19_001DF240_003309C0 & 0x3F) == (((s32)m >> 8) & 0x3F) && D_L19_001DCC20_003309C0 < D_L19_001DF240_003309C0) {
            vu0_v4 a;
            vu0_v4 b;
            struct Moby *t = (struct Moby *)gadgebot_find_respawn(m, &a, &b);
            if (t != 0) {
                m->mode_flags &= 0xFFBE;
                m->mode_flags |= ((GadgebotClass *)m->pclass)->unk_44 & 0x1000;
                m->collision = ((GadgebotClass *)m->pclass)->collision;
                qzero(&pv->walker.velocity);
                pv->walker.ground_material = -1;
                D_L19_001DCC20_003309C0 = D_L19_001DF240_003309C0 + 0x3C;
                if (t->oclass == 0x1BB2) {
                    moby_set_state((u8 *)m, 1, 0);
                    moby_set_triggered(t, 0);
                    pv->moby = t;
                    m->position = t->position;
                    *(struct Moby **)t->pvar = m;
                } else {
                    moby_set_state((u8 *)m, 4, 1);
                    class_9bb_call_first_handler(m, &a, &b, 0, 0);
                }
            }
        }
        break;
    }
    gadgebot_frame_end_us((u8 *)m);
    moby_env_transition_apply(m);
}
/* localdecomp:end func_L19_003309C0 */
