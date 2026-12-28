#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
#include "structs/hero.h"
#include "common.h"
#include "version.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L22_003B1A48 */
#define GUISE_CONFIRM(buttons) ASIA_OR((((buttons) & 0x20) || ((buttons) & 0x40)), ((buttons) & 0x40))
/* Circle confirms too in the Asian versions. The pad is read as an aligned record there. */
#ifdef VERSION_ASIA
typedef struct Pad GuisePad __attribute__((aligned(16)));
#else
typedef struct Pad GuisePad;
#endif
extern void help_box_set_text_scale(s32 frames, f32 scale); /* Asia only */
#include "structs/shared_gameplay_records.h"
#include "vu0.h"


typedef struct GuiseTalkerCuboid {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    GuiseTalkerClass *cls;
    u8 pad28[0x1A];
    u8 anim;
    u8 anim2;
    u8 pad44[4];
    f32 unk_48;
    u8 pad4C[0x14];
    u8 unk_60;
    u8 pad61[7];
    struct GuiseTalkerVars *pv;
    u8 pad6C[0x28];
    u8 prev;
    u8 state2;
    u16 unk_96;
    u8 pad98[0x12];
    s16 oclass;
    u8 padAC[6];
    u16 unk_B2;
    u8 padB4[0xC];
    vu0_v4 vel;
    u8 padD0[0x28];
    f32 moby;
} __attribute__((aligned(16))) GuiseTalkerCuboid;

typedef struct GuiseTalkerVars {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct WalkerRecord walker;
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 target_pos;
    /* 0x230 */ GuiseTalkerCuboid *target_moby;
    /* 0x234 */ s16 target_valid;
    /* 0x236 */ u8 pad236[0x152];
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ u8 pad38C[0x10];
    /* 0x39C */ s32 unk_39C;
    /* 0x3A0 */ u8 pad3A0[0xA0];
    /* 0x440 */ s32 max_speed;
    /* 0x444 */ f32 unk_444;
    /* 0x448 */ f32 unk_448;
    /* 0x44C */ u8 pad44C[4];
    /* 0x450 */ s32 give_up_timer;
    /* 0x454 */ s32 timer;
    /* 0x458 */ s32 timer2;
    /* 0x45C */ s32 unk_45C;
    /* 0x460 */ s32 unk_460;
    /* 0x464 */ u8 pad464[4];
    /* 0x468 */ s32 unk_468;
    /* 0x46C */ u8 pad46C[4];
    /* 0x470 */ s32 moby_index;
    /* 0x474 */ s32 path_index;
    /* 0x478 */ u8 pad478[4];
    /* 0x47C */ GuiseTalkerCuboid *unk_47C;
    /* 0x480 */ s32 unk_480;
    /* 0x484 */ s32 unk_484;
    /* 0x488 */ u8 pad488[8];
    /* 0x490 */ s32 unk_490;
    /* 0x494 */ s32 unk_494;
    /* 0x498 */ s32 phrase_index;
    /* 0x49C */ s32 phrase_frame;
    /* 0x4A0 */ s32 unk_4A0;
    /* 0x4A4 */ s32 retry_count;
    /* 0x4A8 */ s32 unk_4A8;
    /* 0x4AC */ s32 text_id;
    /* 0x4B0 */ s32 unk_4B0;
    /* 0x4B4 */ s32 cuboid_index;
    /* 0x4B8 */ s32 unk_4B8;
    /* 0x4BC */ s32 unk_4BC;
    /* 0x4C0 */ s32 phrase_ids[8];
    /* 0x4E0 */ u8 pad4E0[8];
    /* 0x4E8 */ f32 pos_z;
    /* 0x4EC */ u8 pad4EC[0x24];
    /* 0x510 */ vu0_v4 unk_510;
    /* 0x520 */ u8 pad520[8];
    /* 0x528 */ f32 unk_528;
    /* 0x52C */ u8 pad52C[8];
    /* 0x534 */ s32 unk_534;
    /* 0x538 */ s32 unk_538;
} GuiseTalkerVars;

typedef struct {
    s32 text_id;
    s32 buttons[16];
    s32 starts[16];
    s32 durations[16];
    s32 unk_C4;
    s32 unk_C8[16];
    s32 unk_108[16];
    s32 unk_148[16];
} GuiseTalkPhrase;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 pad40[0x40];
} R_003B3228;

extern struct Hero hero_us;
extern vu0_v4 hero_position_us;
extern GuiseTalkerHelpSlots help_slots_us;
extern u8 moby_kill_counts_us[];
extern s32 sound_stream_state_us[];
extern s32 D_L22_002E79B0_003B1A48[];
extern GuiseTalkPhrase D_L22_002BA430_003B1A48[];
extern s32 D_L22_001E1FC0_003B1A48[2];
extern s32 D_L22_001E2000_003B1A48[2];
extern s32 D_L22_001E2040_003B1A48[2];
extern s32 D_L22_001DE568_003B1A48[2];
extern s32 level_current_us;
extern struct Pad *hero_pad_us;
extern GuiseTalkerCuboid *hero_moby;
extern s32 D_L22_001D6694_003B1A48;
extern u8 *D_L22_001DFD9C_003B1A48;
extern R_003B3228 *D_L22_001DFE80_003B1A48;
extern s32 D_L22_001E1FB8_003B1A48;
extern s32 D_L22_001E2080_003B1A48;
extern s32 D_L22_001E2084_003B1A48;
extern f32 D_L22_001E0F24_003B1A48;
extern s32 D_L22_001E0F20_003B1A48;

extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 timer_tick_us(s32 *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_play_sound_us(s32, s32, GuiseTalkerCuboid *);
extern void moby_joint_matrix_us(GuiseTalkerCuboid *, s32, void *);
extern void moby_anim_blend_us(GuiseTalkerCuboid *, s32, s32, s32);
extern f32 raycast_down_height_us(f32, void *, s32, s32);
extern void math_lerp_vec4_us(f32, void *, void *, void *);
extern void approach_eased_us(void *, f32, f32, f32, f32, void *);
extern void death_list_add(GuiseTalkerCuboid *, s32, void *);
extern void func_L03_00502C58_003B1A48(GuiseTalkerCuboid *);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void draw_callback2_add(void *, GuiseTalkerCuboid *);
extern f32 dist2_xy(void *, void *);
extern void help_show(s32, s32);
extern void pending_moby_request_clear_us(void);
extern f32 moby_anim_frame_number(GuiseTalkerCuboid *);
extern void moby_anim_blend_flags(GuiseTalkerCuboid *, s32, s32, s32, s32);
extern void moby_set_state(GuiseTalkerCuboid *, s32, s32);
extern s32 moby_class_change(GuiseTalkerCuboid *, s32, s32);
extern void ball_damage_pushed_at_joint(f32, f32, f32, GuiseTalkerCuboid *, s32, s32, s32, s32, s32);
extern s32 anim_frame_reached_us(f32, GuiseTalkerCuboid *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 enemy_knockback_update(GuiseTalkerCuboid *, void *);
extern s32 moby_state_entered(GuiseTalkerCuboid *);
extern s32 moby_substate_entered(GuiseTalkerCuboid *);
extern void moby_set_triggered(void *, s32);
extern s32 moby_is_triggered(void *);
extern s32 walker_step_facing_point(GuiseTalkerCuboid *, void *);
extern void walker_step_weaving(f32, GuiseTalkerCuboid *, void *);
extern void walker_step_in_place(GuiseTalkerCuboid *);
extern s32 walker_step_in_place_yaw(f32, GuiseTalkerCuboid *);
extern void walker_move_by(GuiseTalkerCuboid *, void *);
extern void walker_turn_towards(f32, GuiseTalkerCuboid *);
extern void walker_set_params(f32, f32, f32, f32, GuiseTalkerCuboid *);
extern s32 walker_follow_path_by_index(GuiseTalkerCuboid *, s32);
extern void hero_anim_set(f32, s32, s32);
extern s32 hero_move_to_status(void);
extern void func_L02_003A30F0_003B1A48(GuiseTalkerCuboid *);
extern f32 angle_lerp(f32, f32, f32);
extern s32 guise_talker_common_update(u8 *);
extern void guise_talker_frame_end(GuiseTalkerCuboid *);
extern s32 guise_talker_can_start(GuiseTalkerCuboid *, GuiseTalkerCuboid *);
extern void guise_talk_set_active(GuiseTalkerCuboid *, s32);
extern void guise_talker_prompt_icon_draw(void);
extern s32 guise_talk_read_button_us(GuiseTalkerCuboid *, GuiseTalkerCuboid *);
extern void guise_talk_gui_update_us(GuiseTalkerCuboid *);
extern void guise_talk_gui_draw_us(GuiseTalkerCuboid *);
extern void help_box_set_y_offset(s32, s32);
extern void func_L01_004FC518_003B1A48(s32, s32);


/* Update function of a creature (probably a Tyhrranoid) that the disguised hero can talk to. It
   runs the creature's walking, jumping and attacking states and, from state 18 on, the
   conversation in which the player presses a timed sequence of buttons; finishing every phrase
   counts the creature in the level's kill table and fires its linked trigger. */
void guise_talker_update_us(struct Moby *m) {
    GuiseTalkerVars *p = m->pvar;
    vu0_v4 vv[7];
    s32 n;

    if (guise_talker_common_update((u8 *)m) != 0) {
        func_L03_00502C58_003B1A48(m);
        return;
    }
    if (level_current_us == 0x16 && p->unk_538 == 0) {
        moby_class_change(m, 0x1BA0, 0x1A4E);
        p->unk_538 = 1;
    }
    if (p->unk_460 == 0 && p->target_valid == 1) {
        GuiseTalkerCuboid *o = hero_moby;
        if (o != 0 && (o->oclass == 0x173B || o->oclass == 0x1A4E)) {
            p->target_valid = 0;
        }
    }
    switch (m->behavior) {
    case 0:
        if (moby_is_triggered(D_L22_001DFD9C_003B1A48 + (p->moby_index << 8)) != 0) {
            moby_set_state(m, 4, 1);
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 10);
            }
        }
        break;
    case 1:
        if (moby_substate_entered(m) != 0 && p->timer2 == 0) {
            p->timer2 = rand_int_us(0, 20);
        }
        if (p->target_valid == 1 && timer_tick_us(&p->timer2) != 0 && level_current_us != 0x16) {
            if (m->cur_seq != 4) {
                moby_anim_blend_us(m, 4, rand_below_us(m->pclass->sequences[4]->frame_count), 10);
            }
            moby_set_state(m, 8, 3);
            if (p->path_index != -1) {
                moby_set_state(m, 5, -1);
            }
        } else if (p->unk_45C != 0 && timer_tick_us(&p->timer2) != 0) {
            moby_set_state(m, m->state, 2);
            p->unk_45C = 0;
            if (p->give_up_timer < 0x12C) {
                p->give_up_timer = rand_int_us(0x1E0, 0x258);
            }
        }
        {
            s32 ok = 1;
            if (p->unk_534 != -1 && level_current_us == 0x16) {
                if (((GuiseTalkerUpdateMobyArray *)(*(u8 **)&((struct Moby *)(D_L22_001DFD9C_003B1A48 + (p->unk_534 << 8)))->pvar))->unk_130 != 0) {
                    ok = 0;
                }
            }
            if (guise_talker_can_start(m, p->target_moby) != 0 && ok) {
                if (level_current_us == 0x16) {
                    pending_moby_request_clear_us();
                }
                moby_set_state(m, 0x12, 5);
            }
        }
        break;
    case 2:
        if (p->target_valid == 1) {
            if (m->cur_seq != 4) {
                moby_anim_blend_us(m, 4, rand_below_us(m->pclass->sequences[4]->frame_count), 10);
            }
            moby_set_state(m, 8, 3);
        } else if (p->give_up_timer == 0) {
            moby_set_state(m, m->state, 1);
        }
        if (guise_talker_can_start(m, p->target_moby) != 0) {
            if (level_current_us == 0x16) {
                pending_moby_request_clear_us();
            }
            moby_set_state(m, 0x12, 5);
        }
        break;
    case 3:
        if (p->target_valid != 1 && moby_substate_entered(m) == 0) {
            moby_set_state(m, 0x10, 2);
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 10);
            }
            p->give_up_timer = rand_int_us(0x30C, 0x384);
        }
        break;
    case 4:
        {
            s32 r = enemy_knockback_update(m, &p->reaction.pulse.timer);
            if (r & 1) {
                func_L02_003A30F0_003B1A48(m);
                death_list_add(m, 0, func_L03_00502C58_003B1A48);
                return;
            }
            if (r & 2) {
                if (p->target_valid == 1) {
                    moby_set_state(m, 8, 3);
                } else {
                    moby_set_state(m, 7, 2);
                    p->give_up_timer = rand_int_us(0x244, 0x258);
                }
            }
        }
        break;
    case 5:
            {
            if (p->target_valid == 1 || hero_us.body_moby == 0
                || (((struct GuiseTalkerCuboid *)hero_us.body_moby)->oclass != 0x173B && ((struct GuiseTalkerCuboid *)hero_us.body_moby)->oclass != 0x1A4E)
                || (hero_us.state == 0x52 && m->state >= 0x15)) {
                moby_set_state(m, 0x1D, -1);
            }
        }
        p->unk_39C = p->unk_388;
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        break;
    }
    switch (m->state) {
    case 4:
        if (moby_state_entered(m) != 0) {
            if (m->prev_state == 0x1D) {
                if (m->cur_seq != 2) {
                    moby_anim_blend_us(m, 2, 0, 10);
                }
            } else if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 10);
            }
        }
        walker_step_in_place_yaw(m->rotation.z, m);
        if (m->prev_seq == m->cur_seq && (m->anim_flags & 2)) {
                {
                if (p->target_moby != 0 && (hero_us.body_moby == 0
                    || (((struct GuiseTalkerCuboid *)hero_us.body_moby)->oclass != 0x173B && ((struct GuiseTalkerCuboid *)hero_us.body_moby)->oclass != 0x1A4E))) {
                    s32 x;
                    rand_below_us(2);
                    x = rand_below_us(2) ? 1 : 2;
                    moby_anim_blend_us(m, x, 0, rand_int_us(6, 12));
                } else if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 10);
                }
            }
        }
        break;
    case 2:
        if (moby_substate_entered(m) != 0) {
            p->pos_z = m->position.z;
        }
        if (m->prev_seq == 5) {
            f32 t = moby_anim_frame_number(m);
            if (t > 2.0f && t < 10.0f) {
                vec_set_length_us(&vv[2], &m->matrix[0], 0.0f);
                vec_add_ba(&vv[0], &m->position, &vv[2]);
            }
            if (t > 2.0f) {
                approach_eased_us(&vv[0].z, p->pos_z + 1.2f, 0.112500004f, 0.1875f, 0.075f, &p->max_speed);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->position);
                walker_move_by(m, &vv[1]);
                walker_turn_towards(fast_atan2_us(p->target_pos.x - m->position.x, p->target_pos.y - m->position.y), m);
            }
        }
        if (m->anim_flags & 2) {
            p->max_speed = 0;
            moby_set_state(m, 3, -1);
            if (m->cur_seq != 8) {
                moby_anim_blend_us(m, 8, 0, 0);
            }
        }
        break;
    case 3:
        {
            f32 t = moby_anim_frame_number(m);
            if (t < 22.0f) {
                vec_set_length_us(&vv[2], &m->matrix[0], 0.0f);
                vec_add_ba(&vv[0], &m->position, &vv[2]);
            }
            if (t < 15.0f) {
                walker_turn_towards(fast_atan2_us(p->target_pos.x - m->position.x, p->target_pos.y - m->position.y), m);
                approach_eased_us(&vv[0].z, raycast_down_height_us(0.5f, &m->position, 0, 0), 0.060000002f, 0.50000006f, 0.060000002f, &p->max_speed);
            }
            if (t < 22.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->position);
                walker_move_by(m, &vv[1]);
            }
            if (m->anim_flags & 2) {
                p->max_speed = 0;
                moby_set_state(m, 8, -1);
                if (m->cur_seq != 4) {
                    moby_anim_blend_us(m, 4, rand_below_us(m->pclass->sequences[4]->frame_count), 8);
                }
            }
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            walker_set_params(0.002222222276f, 0.04166666791f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, m);
        }
        walker_set_params(0.002222222276f, 0.04166666791f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, m);
        if (walker_follow_path_by_index(m, p->path_index) != 0 || vec_distance_xy_us(&m->position, &p->target_pos) < 6.0f) {
            moby_set_state(m, 8, -1);
        }
        break;
    case 8:
        {
            vu0_v4 *tgt;
            if (moby_state_entered(m) != 0) {
                walker_set_params(0.002222222276f, 0.04166666791f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, m);
            }
            tgt = &p->target_pos;
            walker_step_weaving(p->unk_448, m, tgt);
            if (vec_distance_xy_us(&m->position, tgt) < 1.85f) {
                if (angle_between_us(m->rotation.z, fast_atan2_us(p->target_pos.x - m->position.x, p->target_pos.y - m->position.y)) < DEG_TO_RAD(20.0f)) {
                    moby_set_state(m, 0xA, -1);
                    if (m->cur_seq != 5) {
                        moby_anim_blend_us(m, 5, 1, 4);
                    }
                }
            }
        }
        break;
    case 10:
        if (moby_substate_entered(m) != 0) {
            p->pos_z = m->position.z;
        }
        if (m->prev_seq == 5) {
            f32 t = moby_anim_frame_number(m);
            if (t > 2.0f && t < 10.0f) {
                vec_set_length_us(&vv[2], &m->matrix[0], 0.09375f);
                vec_add_ba(&vv[0], &m->position, &vv[2]);
            }
            if (t > 5.0f) {
                vv[2] = m->position;
                if (p->damage.infected != 0) {
                    ball_damage_pushed_at_joint(0.5f, 1.0f, 0.75f, m, 1, 0x10000, 0, 1, 0);
                } else {
                    ball_damage_pushed_at_joint(0.5f, 1.0f, 0.75f, m, 1, 1, 0, 1, 0);
                }
                approach_eased_us(&vv[0].z, p->pos_z + 0.6f, 0.112500004f, 0.1875f, 0.075f, &p->max_speed);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->position);
                walker_move_by(m, &vv[1]);
            } else {
                walker_step_in_place_yaw(m->rotation.z, m);
            }
        } else {
            walker_step_in_place_yaw(m->rotation.z, m);
        }
        if (m->anim_flags & 2) {
            p->max_speed = 0;
                {
                if (hero_us.attacker == m) {
                    moby_set_state(m, 0xC, -1);
                    if (m->cur_seq != 6) {
                        moby_anim_blend_us(m, 6, 0, 0);
                    }
                } else {
                    moby_set_state(m, 0xB, -1);
                    if (m->cur_seq != 8) {
                        moby_anim_blend_us(m, 8, 0, 0);
                    }
                }
            }
        }
        break;
    case 11:
        {
            f32 t;
            if (moby_state_entered(m) != 0) {
                p->unk_444 = 0.083333336f;
            }
            t = moby_anim_frame_number(m);
            if (t > 15.0f) {
                p->unk_444 -= 0.004f;
            }
            if (t < 22.0f) {
                vec_set_length_us(&vv[2], &m->matrix[0], p->unk_444);
                vec_add_ba(&vv[0], &m->position, &vv[2]);
            }
            if (t < 15.0f) {
                approach_eased_us(&vv[0].z, raycast_down_height_us(0.5f, &m->position, 0, 0), 0.060000002f, 0.50000006f, 0.060000002f, &p->max_speed);
            }
            if (t < 22.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->position);
                walker_move_by(m, &vv[1]);
            } else {
                walker_step_in_place_yaw(m->rotation.z, m);
            }
            if (m->anim_flags & 2) {
                p->max_speed = 0;
                moby_set_state(m, 0xD, -1);
                if (m->cur_seq != 1) {
                    moby_anim_blend_us(m, 1, 8, 8);
                }
            }
        }
        break;
    case 12:
        {
            f32 t = moby_anim_frame_number(m);
            if (t < 7.0f) {
                vec_set_length_us(&vv[2], &m->matrix[0], 0.0f);
                vec_add_ba(&vv[0], &m->position, &vv[2]);
            }
            if (t < 7.0f) {
                approach_eased_us(&vv[0].z, raycast_down_height_us(0.5f, &m->position, 0, 0), (12.0f / 60.0f / 7.0f), (DEG_TO_RAD(441.996f) * NTSC_FRAME_TIME), (24.0f / 60.0f / 7.0f), &p->max_speed);
            }
            if (t < 7.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->position);
                walker_move_by(m, &vv[1]);
            } else {
                walker_step_in_place_yaw(m->rotation.z, m);
            }
            if (anim_frame_reached_us(10.0f, m) != 0) {
                p->max_speed = 0;
                moby_set_state(m, 0xE, -1);
                if (m->cur_seq != 7) {
                    moby_anim_blend_us(m, 7, 1, 4);
                }
            }
        }
        break;
    case 14:
        if (moby_state_entered(m) != 0) {
            p->pos_z = m->position.z;
        }
        if (m->prev_seq == 7) {
            f32 t = moby_anim_frame_number(m);
            if (t > 2.0f) {
                if (t < 18.0f) {
                    vec_set_length_us(&vv[2], &m->matrix[0], -0.084375f);
                    vec_add_ba(&vv[0], &m->position, &vv[2]);
                }
            }
            if (t > 2.0f && t < 12.0f) {
                approach_eased_us(&vv[0].z, p->pos_z + 1.0f, 0.1f, 0.2f, 0.1f, &p->max_speed);
            }
            if (t == 12.0f) {
                p->max_speed = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                approach_eased_us(&vv[0].z, raycast_down_height_us(0.5f, &m->position, 0, 0), (100.0f / 60.0f / 60.0f), 0.33333334f, 0.25f, &p->max_speed);
            }
            if (t > 2.0f && t < 18.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->position);
                walker_move_by(m, &vv[1]);
            } else {
                walker_step_in_place_yaw(m->rotation.z, m);
            }
            if (m->anim_flags & 2) {
                if (rand_below_us(10) == 0) {
                    if (m->cur_seq != 0xD) {
                        moby_anim_blend_us(m, 0xD, 0, 8);
                    }
                    moby_set_state(m, 0xF, -1);
                } else {
                    moby_set_state(m, 8, -1);
                    if (m->cur_seq != 4) {
                        moby_anim_blend_us(m, 4, 0, 6);
                    }
                }
            }
        }
        break;
    case 15:
        walker_step_in_place_yaw(m->rotation.z, m);
        if (m->anim_flags & 2) {
            moby_set_state(m, 8, -1);
            if (m->cur_seq != 4) {
                moby_anim_blend_us(m, 4, rand_below_us(m->pclass->sequences[4]->frame_count), 6);
            }
        }
        break;
    case 13:
        if (moby_state_entered(m) != 0) {
            p->timer2 = 0;
        }
        walker_step_in_place_yaw(m->rotation.z, m);
        if (m->prev_seq == 1) {
            f32 f;
            moby_joint_matrix_us(m, 0, &vv[3]);
            f = fast_atan2_us(vv[5].x, vv[5].y);
            if (angle_between_us(f, fast_atan2_us(p->target_pos.x - m->position.x, p->target_pos.y - m->position.y)) < DEG_TO_RAD(25.0f)) {
                p->timer2 = m->state_time + 5;
            }
                {
                if ((p->timer2 != 0 && m->state_time == p->timer2) || hero_us.speed_own_b > 0.03333333507f) {
                    if (m->cur_seq != 4) {
                        moby_anim_blend_us(m, 4, rand_below_us(m->pclass->sequences[4]->frame_count), 6);
                    }
                    moby_set_state(m, 8, -1);
                }
            }
        }
        if (m->anim_flags & 2) {
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 6);
            }
            moby_set_state(m, 0x10, -1);
        }
    case 16:
        if (moby_state_entered(m) != 0) {
            p->timer2 = 0;
        }
        walker_step_in_place_yaw(m->rotation.z, m);
        if (m->prev_seq == 2) {
            f32 f;
            moby_joint_matrix_us(m, 0, &vv[0]);
            f = fast_atan2_us(vv[2].x, vv[2].y);
            if (angle_between_us(f, fast_atan2_us(p->target_pos.x - m->position.x, p->target_pos.y - m->position.y)) < DEG_TO_RAD(25.0f)) {
                p->timer2 = m->state_time + 5;
            }
                {
                if (p->target_valid == 1 && ((p->timer2 != 0 && m->state_time == p->timer2) || hero_us.speed_own_b > 0.03333333507f)) {
                    if (m->cur_seq != 4) {
                        moby_anim_blend_us(m, 4, rand_below_us(m->pclass->sequences[4]->frame_count), 6);
                    }
                    moby_set_state(m, 8, -1);
                }
            }
        }
        if (m->anim_flags & 2) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 8);
            }
            moby_set_state(m, 4, -1);
        }
        break;
    case 18:
        {
            f32 f;
            if (moby_state_entered(m) != 0) {
                p->timer = rand_int_us(0x1E, 0x32);
            }
            f = fast_atan2_us(p->target_moby->pos.x - m->position.x, p->target_moby->pos.y - m->position.y);
            walker_step_in_place_yaw(fast_atan2_us(p->target_moby->pos.x - m->position.x, p->target_moby->pos.y - m->position.y), m);
            if (angle_between_us(f, m->rotation.z > DEG_TO_RAD(5.0f) ? 1.0f : 0.0f) != 0.0f) {
                if (m->cur_seq != 3) {
                    moby_anim_blend_us(m, 3, rand_below_us(m->pclass->sequences[3]->frame_count), 10);
                }
            } else if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 10);
            }
            if (timer_tick_us(&p->timer) != 0) {
                moby_set_state(m, 0x13, -1);
            }
        }
        break;
    case 19:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 0x17) {
                moby_anim_blend_us(m, 0x17, 0, 10);
            }
            m->anim_speed = rand_range_us(0.8f, 1.2f);
        }
        walker_step_in_place_yaw(fast_atan2_us(p->target_moby->pos.x - m->position.x, p->target_moby->pos.y - m->position.y), m);
        if (p->phrase_ids[0] > 0 && p->unk_4A0 == 0) {
            if (m->cur_seq == 0x17 && m->prev_seq == m->cur_seq && (m->anim_flags & 2)) {
                moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 8);
                guise_talk_set_active(m, 1);
                moby_set_state(m, 0x14, -1);
            }
        } else if (m->cur_seq == 0x17 && m->prev_seq == m->cur_seq && (m->anim_flags & 2)) {
            moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 8);
            moby_set_state(m, 4, 1);
        }
        break;
    case 20:
        {
            s32 cnt;
            u32 v;
            vv[0] = D_L22_001DFE80_003B1A48[p->cuboid_index].unk_30;
            cnt = 1;
            vv[1] = D_L22_001DFE80_003B1A48[p->unk_4B8].unk_30;
            if ((help_slots_us.unk_2B4 & (cnt << level_current_us)) == 0) {
                help_show(0xB96, 0x39);
            }
            {
                f32 off = D_L22_001E0F24_003B1A48 * ASIA_OR(-140.0f, -80.0f) + 0.5f;
                f32 z = 0.0f;
                /* BUG: both branches do the same. */
                if (D_L22_001E0F20_003B1A48 != 0) {
                    off = off + z;
                } else {
                    off = off + z;
                }
                help_box_set_y_offset(off, ASIA_OR(18000, 1));
#ifdef VERSION_ASIA
                help_box_set_text_scale(18000, 0.7f);
#endif
            }
            if (moby_state_entered(m) != 0) {
                p->text_id = 0;
                p->retry_count = 0;
                break;
            }
            cnt = 0;
            if (m->cur_seq == 0x17) {
                if (m->prev_seq == m->cur_seq && (m->anim_flags & 2)) {
                    moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 8);
                }
            } else if (dist2_xy(&vv[0], &m->position) < 0.1f) {
                R_003B3228 *r = D_L22_001DFE80_003B1A48;
                f32 f;
                vv[2] = r[p->cuboid_index].unk_30;
                vv[3] = r[p->unk_4B8].unk_30;
                vv[4] = r[p->unk_4BC].unk_30;
                f = fast_atan2_us(vv[3].x - vv[2].x, vv[3].y - vv[2].y);
                f = angle_lerp(f, fast_atan2_us(vv[4].x - vv[2].x, vv[4].y - vv[2].y), 0.25f);
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 8);
                }
                walker_step_in_place_yaw(f, m);
                cnt = 1;
            } else {
                if (m->cur_seq != 3) {
                    moby_anim_blend_us(m, 3, rand_below_us(m->pclass->sequences[3]->frame_count), 8);
                }
                walker_step_facing_point(m, &vv[0]);
            }
                {
                if (hero_us.state == 0x58) {
                    cnt++;
                } else if (hero_move_to_status() == 2) {
                    func_L01_004FC518_003B1A48(0x58, 1);
                }
            }
            v = hero_pad_us->held;
            if (ASIA_OR(hero_pad_us->held, v) & 0x10) {
                help_slots_us.unk_2AC = 0xFFFF;
                pending_moby_request_clear_us();
                moby_set_state(m, 0x1D, -1);
            } else if (GUISE_CONFIRM(ASIA_OR(((GuisePad *)hero_pad_us)->held, v)) && cnt >= 2) {
                help_slots_us.unk_2AC = 0xFFFF;
                pending_moby_request_clear_us();
                p->phrase_index = 0;
                moby_set_state(m, 0x15, -1);
            }
        }
        break;
    case 21:
        {
            GuiseTalkPhrase *s = &D_L22_002BA430_003B1A48[p->phrase_ids[p->phrase_index]];
            if (moby_state_entered(m) != 0) {
                vv[0] = D_L22_001DFE80_003B1A48[p->unk_4BC].unk_30;
                vv[3] = m->position;
                vv[4] = hero_position_us;
                math_lerp_vec4_us(0.75f, &vv[2], &vv[3], &vv[4]);
                vv[2].z += 0.25f;
                qzero(&vv[1]);
                vv[1].y = -fast_atan2_us(vec_distance_xy_us(&vv[0], &vv[2]), vv[2].z - vv[0].z);
                vv[1].z = fast_atan2_us(vv[2].x - vv[0].x, vv[2].y - vv[0].y);
                camera_scripted_set_position(0, &vv[0]);
                camera_scripted_set_angles(0, &vv[1]);
                p->unk_490 = 0;
                p->phrase_frame = -120;
                p->unk_484 = 1;
                D_L22_001E2084_003B1A48 = -1;
                D_L22_001E1FB8_003B1A48 = -1;
                D_L22_001E2080_003B1A48 = -1;
                guise_talk_gui_update_us(m);
            }
            if (++p->phrase_frame >= -30) {
                s32 r = guise_talk_read_button_us(m, p->target_moby);
                s32 nw = r;
                s32 k;
                if (r >= 0 && D_L22_001E2080_003B1A48 <= 0 && D_L22_001E1FB8_003B1A48 >= 0) {
                    if (p->phrase_frame < D_L22_001E2000_003B1A48[D_L22_001E1FB8_003B1A48] + 10) {
                        s32 t = D_L22_001E2080_003B1A48;
                        nw = t;
                    }
                }
                if (nw != D_L22_001E2080_003B1A48) {
                    if (nw > 0) {
                        s32 i = D_L22_001E1FB8_003B1A48 + 1;
                        p->unk_480 = 1;
                        D_L22_001E1FC0_003B1A48[i] = p->phrase_frame;
                        D_L22_001E2000_003B1A48[i] = p->phrase_frame;
                        D_L22_001E2040_003B1A48[i] = nw;
                        D_L22_001E1FB8_003B1A48 = i;
                        if (s->durations[i] == 0) {
                            if (nw == s->buttons[i]) {
                                moby_play_sound_us(D_L22_001DE568_003B1A48[nw - 1], 0, m);
                            }
                        }
                    } else if (s->durations[D_L22_001E1FB8_003B1A48] > 0) {
                        if (D_L22_001E2080_003B1A48 > 0) {
                            moby_play_sound_us(D_L22_001DE568_003B1A48[D_L22_001E2080_003B1A48 - 1], 0, m);
                        }
                    }
                    D_L22_001E2080_003B1A48 = nw;
                } else if (nw > 0 && s->durations[D_L22_001E1FB8_003B1A48] != 0) {
                    D_L22_001E2000_003B1A48[D_L22_001E1FB8_003B1A48] = p->phrase_frame;
                }
                k = 0;
                if (s->buttons[0] > 0) {
                    do {
                        if (D_L22_001E1FB8_003B1A48 < k) {
                            D_L22_001E2084_003B1A48 = (s->starts[k] < p->phrase_frame - 10) ? k : D_L22_001E2084_003B1A48;
                        } else {
                            s32 c0 = D_L22_001E1FC0_003B1A48[k];
                            s32 t2 = D_L22_001E2000_003B1A48[k];
                            GuiseTalkNoteArray *w = (GuiseTalkNoteArray *)s->starts;
                            if (c0 + 10 < ((s32 *)s)[k + 17]) {
                                D_L22_001E2084_003B1A48 = k;
                            }
                            if (t2 != p->phrase_frame) {
                                if (t2 + 10 < s->starts[k] + s->durations[k]) {
                                    D_L22_001E2084_003B1A48 = k;
                                }
                            }
                            if (D_L22_001E2000_003B1A48[k] - 10 > w->v[k] + ((s32 *)s)[k + 33]) {
                                D_L22_001E2084_003B1A48 = k;
                            }
                            if (D_L22_001E2040_003B1A48[k] != s->buttons[k]) {
                                D_L22_001E2084_003B1A48 = k;
                            }
                        }
                        k++;
                    } while (s->buttons[k] > 0);
                }
                if (D_L22_001E2084_003B1A48 >= 0) {
                    moby_play_sound_us(0x24, 0, m);
                    moby_set_state(m, 0x17, -1);
                } else if (D_L22_001E2080_003B1A48 == 0 && D_L22_001E1FB8_003B1A48 + 1 >= k) {
                    moby_set_state(m, 0x16, -1);
                }
            }
        }
        break;
    case 22:
        {
            GuiseTalkPhrase *s = &D_L22_002BA430_003B1A48[p->phrase_ids[p->phrase_index]];
            GuisePad *v;
            if (moby_state_entered(m) != 0) {
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 10);
                }
                p->unk_4B0 = rand_below_us(2) + 1;
                p->text_id = s->text_id;
                guise_talk_gui_update_us(m);
            }
            if (m->state_time == 0x3C) {
                guise_talk_gui_update_us(m);
                if (p->unk_4B0 > 0) {
                    hero_anim_set(12.0f, rand_below_us(8) + 6, 0);
                    p->unk_4B0--;
                    m->state_time = rand_int_us(0, 0x1E);
                } else {
                    hero_anim_set(12.0f, 1, 0);
                }
            }
            v = (GuisePad *)hero_pad_us;
            p->phrase_frame++;
            if (GUISE_CONFIRM(v->held) && !GUISE_CONFIRM(v->previous_held)) {
                moby_set_state(m, 0x18, -1);
            }
        }
        break;
    case 25:
        {
            GuiseTalkPhrase *s = &D_L22_002BA430_003B1A48[p->phrase_ids[p->phrase_index]];
            GuisePad *v;
            if (moby_state_entered(m) != 0) {
                hero_anim_set(12.0f, 1, 0);
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 10);
                }
                p->text_id = s->unk_C4;
                guise_talk_gui_update_us(m);
            }
            v = (GuisePad *)hero_pad_us;
            if (GUISE_CONFIRM(v->held) && !GUISE_CONFIRM(v->previous_held)) {
                moby_set_state(m, 0x1C, -1);
            }
        }
        break;
    case 23:
        {
            GuisePad *v;
            if (moby_state_entered(m) != 0) {
                p->unk_4B0 = rand_below_us(2) + 1;
                hero_anim_set(12.0f, rand_int_us(0, 3) + 0xE, 0);
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 10);
                }
                p->text_id = rand_int_us(0, 8) + 0xA28;
                guise_talk_gui_update_us(m);
            } else {
                                if (((hero_us.anim_flags & 2) && ((struct GuiseTalkerCuboid *)hero_us.body_moby)->anim2 != 0) || ((m->anim_flags & 2) && m->cur_seq != 0)) {
                    if (p->unk_4B0 >= 2) {
                        hero_anim_set(12.0f, rand_int_us(0, 3) + 0xE, 0);
                        p->unk_4B0--;
                    } else if (p->unk_4B0 == 1) {
                        hero_anim_set(12.0f, 1, 0);
                        if (m->cur_seq != rand_int_us(0x13, 0x16)) {
                            moby_anim_blend_us(m, rand_int_us(0x13, 0x16), 0, 10);
                        }
                        p->unk_4B0--;
                    } else {
                        hero_anim_set(12.0f, 1, 0);
                        if (m->cur_seq != 0) {
                            moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 10);
                        }
                    }
                }
            }
            v = (GuisePad *)hero_pad_us;
            if (GUISE_CONFIRM(v->held) && !GUISE_CONFIRM(v->previous_held)) {
                moby_set_state(m, 0x1A, -1);
            }
        }
        break;
    case 26:
        {
            u8 *v;
            if (moby_state_entered(m) != 0) {
                hero_anim_set(10.0f, 1, 0);
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 10);
                }
                p->text_id = 0x15F3;
                guise_talk_gui_update_us(m);
                if ((p->retry_count + 1) % 5 == 0 && p->phrase_ids[p->phrase_index] < 4
#ifdef VERSION_ASIA
                    ) {
                if (
#else
                    &&
#endif
                    D_L22_002E79B0_003B1A48[0] == 0
                    && D_L22_002E79B0_003B1A48[9] == -1 && sound_stream_state_us[0x1B] == 0 && sound_stream_state_us[9] == D_L22_002E79B0_003B1A48[9]
                    && sound_stream_state_us[0x25] == 0) {
                    D_L22_002E79B0_003B1A48[9] = 0xB96;
                    D_L22_002E79B0_003B1A48[10] = 0x39;
                }
#ifdef VERSION_ASIA
                {
                    f32 off = D_L22_001E0F24_003B1A48 * -140.0f + 0.5f;
                    f32 z = 0.0f;
                    if (D_L22_001E0F20_003B1A48 == 1) {
                        off = off + z;
                    } else {
                        off = off + z;
                    }
                    help_box_set_y_offset(off, 18000);
                    help_box_set_text_scale(18000, 0.7f);
                }
                }
#endif
            }
            if (GUISE_CONFIRM(((GuisePad *)hero_pad_us)->held) && !GUISE_CONFIRM(((GuisePad *)hero_pad_us)->previous_held)) {
                moby_set_state(m, 0x1B, -1);
            } else if ((hero_pad_us->held & 0x10) && !(hero_pad_us->previous_held & 0x10)) {
                moby_set_state(m, 0x1D, -1);
            }
        }
        break;
    case 24:
        {
            GuiseTalkPhrase *s = &D_L22_002BA430_003B1A48[p->phrase_ids[p->phrase_index]];
            s32 k;
            s32 t;
            s32 x;
            if (moby_state_entered(m) != 0) {
                hero_anim_set(12.0f, 1, 0);
                p->text_id = s->unk_C4;
                vv[0] = D_L22_001DFE80_003B1A48[p->unk_4BC].unk_30;
                vv[3] = m->position;
                vv[4] = hero_position_us;
                math_lerp_vec4_us(0.25f, &vv[2], &vv[3], &vv[4]);
                vv[2].z += 0.25f;
                qzero(&vv[1]);
                vv[1].y = -fast_atan2_us(vec_distance_xy_us(&vv[0], &vv[2]), vv[2].z - vv[0].z);
                vv[1].z = fast_atan2_us(vv[2].x - vv[0].x, vv[2].y - vv[0].y);
                camera_scripted_set_position(0, &vv[0]);
                camera_scripted_set_angles(0, &vv[1]);
                p->unk_494 = 0;
                p->phrase_frame = 0;
                guise_talk_gui_update_us(m);
            }
            k = 0;
            n = p->phrase_frame + 1;
            p->phrase_frame = n;
            {
                s32 dur = s->unk_148[p->unk_494];
                s32 val;
                s32 end;
                t = s->unk_108[p->unk_494];
                val = s->unk_C8[p->unk_494];
                end = t + dur;
                if (t <= n && n <= end) {
                    k = val;
                } else if (end < n) {
                    p->unk_494++;
                }
            }
            x = 0;
            if (k) {
                x = k + 10;
            }
            if (m->cur_seq != x) {
                moby_anim_blend_us(m, x, 0, 0xC);
            }
            if (m->state_time >= 0x79 && GUISE_CONFIRM(((GuisePad *)hero_pad_us)->held)) {
                moby_set_state(m, 0x1C, -1);
            }
        }
        break;
    case 27:
        if (moby_state_entered(m) != 0) {
            p->retry_count++;
            hero_anim_set(20.0f, 1, 0);
            guise_talk_gui_update_us(m);
        }
        if (p->unk_468 == 0 && p->retry_count >= 5) {
            moby_set_state(m, 0x1D, -1);
        } else {
            moby_set_state(m, 0x15, -1);
        }
        break;
    case 28:
        if (moby_state_entered(m) != 0 && m->cur_seq != 0) {
            moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 10);
        }
        hero_anim_set(20.0f, 1, 0);
        guise_talk_gui_update_us(m);
        p->retry_count = 0;
        if (++p->phrase_index < 8 && p->phrase_ids[p->phrase_index] > 0) {
            moby_set_state(m, 0x15, -1);
        } else {
            p->unk_4A0++;
            if (m->uid & 1) {
                u8 *q = &moby_kill_counts_us[((s16)m->uid >> 1) + (level_current_us << 10)];
                if (((*q >> 4) & 7) != 7) {
                    *q += 0x10;
                }
            } else {
                u8 *q = &moby_kill_counts_us[((s16)m->uid >> 1) + (level_current_us << 10)];
                if ((*q & 7) != 7) {
                    *q += 1;
                }
            }
            if (level_current_us == 0x16) {
                if (m->uid & 1) {
                    u8 *q = &moby_kill_counts_us[((s16)m->uid >> 1) + (level_current_us << 10)];
                    if (((*q >> 4) & 7) != 7) {
                        *q += 0x10;
                    }
                } else {
                    u8 *q = &moby_kill_counts_us[((s16)m->uid >> 1) + (level_current_us << 10)];
                    if ((*q & 7) != 7) {
                        *q += 1;
                    }
                }
            }
            p->damage.life_state = 1;
            if (p->unk_4A8 >= 0) {
                moby_set_triggered(D_L22_001DFD9C_003B1A48 + (p->unk_4A8 << 8), 1);
            }
            moby_set_state(m, 0x1D, -1);
        }
        break;
    case 29:
        guise_talk_set_active(m, 0);
        break;
    case 6:
        if (moby_state_entered(m) != 0 && m->cur_seq != 0) {
            moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 6);
        }
        if (fabs_asm(p->unk_528 - m->rotation.z) < DEG_TO_RAD(5.0f)) {
            GuiseTalkPhrase *s = &D_L22_002BA430_003B1A48[p->phrase_index];
            s32 k = 0;
            s32 t;
            s32 x;
            s32 fl;
            s32 st;
            n = p->phrase_frame + 1;
            p->phrase_frame = n;
            {
                s32 dur = s->durations[p->unk_494];
                s32 val;
                s32 end;
                t = s->starts[p->unk_494];
                val = s->buttons[p->unk_494];
                end = t + dur;
                if (t <= n && n <= end) {
                    k = val;
                } else if (end < n) {
                    p->unk_494++;
                }
            }
            if (!(1 < (u32)(D_L22_001D6694_003B1A48 - 1))) {
                k = 0;
            }
            x = 0;
            if (k) {
                x = k + 10;
            }
            st = hero_us.state;
            fl = 0;
            if (st != 0x58) {
                if (st != 0x74) {
                    fl = 1;
                }
            }
            if (m->cur_seq != x) {
                moby_anim_blend_flags(m, x, 0, 0xC, fl ? 0 : 0x10);
            }
            if (s->buttons[p->unk_494] < 0 || (p->unk_47C != 0 && p->unk_47C->state2 != 1)) {
                moby_set_state(m, 4, -1);
            }
        } else {
            walker_turn_towards(p->unk_528, m);
        }
        break;
    case 30:
        if (moby_state_entered(m) != 0 && m->cur_seq != 3) {
            moby_anim_blend_us(m, 3, rand_below_us(m->pclass->sequences[3]->frame_count), 10);
        }
        if (walker_step_facing_point(m, &p->unk_510) == 0x80) {
            moby_set_state(m, 0x1F, -1);
        }
        break;
    case 31:
        if (moby_state_entered(m) != 0 && m->cur_seq != 3) {
            moby_anim_blend_us(m, 3, rand_below_us(m->pclass->sequences[3]->frame_count), 10);
        }
        if (fabs_asm(p->unk_528 - m->rotation.z) < DEG_TO_RAD(5.0f)) {
            moby_set_state(m, 0x21, -1);
        } else {
            walker_turn_towards(p->unk_528, m);
        }
        break;
    case 32:
        if (m->state_time >= 0x1E) {
            moby_set_triggered(m, 1);
            moby_set_state(m, 0x21, -1);
        }
        break;
    case 33:
        if (m->cur_seq != 0) {
            moby_anim_blend_us(m, 0, rand_below_us(m->pclass->sequences[0]->frame_count), 8);
        }
        walker_step_in_place(m);
        moby_set_state(m, 4, 1);
        break;
    }
    {
        struct Hero *h = &hero_us;
        f32 f = fast_atan2_us(D_L22_001DFE80_003B1A48[p->unk_4B8].unk_30.x - m->position.x, D_L22_001DFE80_003B1A48[p->unk_4B8].unk_30.y - m->position.y);
        f32 g = fast_atan2_us(h->pos.x - m->position.x, h->pos.y - m->position.y);
        if ((u32)(m->behavior - 1) < 2 && p->phrase_ids[0] > 0 && p->unk_4A0 == 0 && *(struct GuiseTalkerCuboid **)&h->body_moby != 0
            && ((*(struct GuiseTalkerCuboid **)&h->body_moby)->oclass == 0x173B || (*(struct GuiseTalkerCuboid **)&h->body_moby)->oclass == 0x1A4E)) {
            if (angle_between_us(g, f) < DEG_TO_RAD(120.0f) && vec_distance_xy_us(&m->position, &(*(struct GuiseTalkerCuboid **)&h->body_moby)->pos) < 5.0f) {
                draw_callback2_add(guise_talker_prompt_icon_draw, m);
            }
        }
        if (m->behavior == 5) {
            guise_talk_gui_draw_us(m);
        }
        guise_talker_frame_end(m);
    }
}
/* localdecomp:end func_L22_003B1A48 */
