#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_22.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/guise_talker_update.h"

/* localdecomp:start func_L22_003B3228 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B3228;
typedef struct { u8 pad0[0x10]; u8 b10; } GuiseTalkerSequence;
typedef struct { u8 pad0[0x48]; GuiseTalkerSequence *p48; u8 pad4C[8]; GuiseTalkerSequence *p54; GuiseTalkerSequence *p58; } GuiseTalkerClass;

typedef struct GuiseTalkerMoby {
    u8 pad0[0x10];
    V4_003B3228 pos;
    u8 state;
    u8 pad21[3];
    GuiseTalkerClass *cls;
    u8 pad28[0x1A];
    u8 anim;
    u8 anim2;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[7];
    struct GuiseTalkerVars *pvars;
    u8 pad6C[0x28];
    u8 prev;
    u8 b95;
    u16 state_frames;
    u8 pad98[0x12];
    s16 oclass;
    u8 padAC[6];
    u16 uid;
    u8 padB4[0xC];
    V4_003B3228 forward;
    u8 padD0[0x28];
    f32 yaw;
} __attribute__((aligned(16))) GuiseTalkerMoby;

typedef struct GuiseTalkerVars {
    u8 pad0[0x3E];
    u8 b3E;
    u8 pad3F[0x20];
    u8 b5F;
    u8 pad60[0x1C0];
    V4_003B3228 target_pos;
    GuiseTalkerMoby *target_moby;
    s16 h234;
    u8 pad236[0x152];
    s32 w388;
    u8 pad38C[0x10];
    s32 w39C;
    u8 pad3A0[0xA0];
    s32 w440;
    f32 f444;
    f32 f448;
    u8 pad44C[4];
    s32 w450;
    s32 w454;
    s32 w458;
    s32 w45C;
    s32 w460;
    u8 pad464[4];
    s32 w468;
    u8 pad46C[4];
    s32 w470;
    s32 w474;
    u8 pad478[4];
    GuiseTalkerMoby *m47C;
    s32 w480;
    s32 w484;
    u8 pad488[8];
    s32 w490;
    s32 w494;
    s32 phrase_index;
    s32 phrase_frame;
    s32 w4A0;
    s32 retry_count;
    s32 w4A8;
    s32 text_id;
    s32 w4B0;
    s32 w4B4;
    s32 w4B8;
    s32 w4BC;
    s32 phrase_ids[8];
    u8 pad4E0[8];
    f32 f4E8;
    u8 pad4EC[0x24];
    V4_003B3228 v510;
    u8 pad520[8];
    f32 f528;
    u8 pad52C[8];
    s32 w534;
    s32 w538;
} GuiseTalkerVars;

typedef struct {
    s32 w0;
    s32 buttons[16];
    s32 starts[16];
    s32 durations[16];
    s32 wC4;
    s32 wC8[16];
    s32 w108[16];
    s32 w148[16];
} GuiseTalkPhrase;
typedef struct { s32 v[16]; } GuiseTalkNoteArray;

typedef struct { u8 pad0[0x30]; V4_003B3228 v30; u8 pad40[0x40]; } GuiseTalkerCuboid;

typedef struct {
    u8 pad0[0x80];
    f32 x80;
    f32 y84;
    u8 pad88[0xEC];
    f32 f174;
    u8 pad178[0xA90];
    s32 wC08;
    u8 padC0C[0x19B4];
    GuiseTalkerMoby *m25C0;
    s32 w25C4;
    u8 pad25C8[0x240];
    GuiseTalkerMoby *m2808;
} GuiseTalkerHeroView;
extern GuiseTalkerHeroView hero_003B3228;
extern V4_003B3228 hero_position;
typedef struct { u8 pad0[0x2AC]; u16 h2AC; u8 pad2AE[6]; s32 w2B4; } GuiseTalkerHelpSlots;
extern GuiseTalkerHelpSlots help_slots;
extern u8 moby_kill_counts[];
extern s32 sound_stream_state[];
extern s32 help_state[];
extern GuiseTalkPhrase guise_talk_phrases[];
extern s32 guise_talk_input_starts[2];
extern s32 guise_talk_input_ends[2];
extern s32 guise_talk_input_buttons[2];
extern s32 guise_talk_button_sounds[2];
extern s32 level_current_003B3228;
__asm__(".extern D_001D545C_003B3228, 16");
extern u8 *hero_pad;
__asm__(".extern D_001D52FC_003B3228, 16");
extern GuiseTalkerMoby *hero_moby;
__asm__(".extern D_001A71A0_003B3228, 16");
extern s32 game_mode_current_splitters;
__asm__(".extern D_001D6694, 16");
extern u8 *moby_array;
__asm__(".extern D_L22_001DFD9C, 16");
extern GuiseTalkerCuboid *level_cuboids_mylon;
__asm__(".extern D_L22_001DFE80, 16");
extern s32 guise_talk_input_last;
__asm__(".extern D_L22_001E1FB8, 16");
extern s32 guise_talk_held_button;
__asm__(".extern D_L22_001E2080, 16");
extern s32 guise_talk_mistake_note;
__asm__(".extern D_L22_001E2084, 16");
extern f32 D_L22_001E0F24;
__asm__(".extern D_L22_001E0F24, 16");
extern s32 D_L22_001E0F20;
__asm__(".extern D_L22_001E0F20, 16");

extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 timer_tick(s32 *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_play_sound(s32, s32, GuiseTalkerMoby *);
extern void moby_joint_matrix(GuiseTalkerMoby *, s32, void *);
extern void moby_anim_blend(GuiseTalkerMoby *, s32, s32, s32);
extern f32 raycast_down_height_front(f32, void *, s32, s32);
extern void math_lerp_vec4(f32, void *, void *, void *);
extern void approach_eased(void *, f32, f32, f32, f32, void *);
extern void death_list_add(GuiseTalkerMoby *, s32, void *);
extern void put_draw_buffer_large_thunk(GuiseTalkerMoby *);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void draw_callback2_add(void *, GuiseTalkerMoby *);
extern f32 dist2_xy(void *, void *);
extern void help_show(s32, s32);
extern void help_reset(void);
extern f32 moby_anim_frame_number(GuiseTalkerMoby *);
extern void moby_anim_blend_flags(GuiseTalkerMoby *, s32, s32, s32, s32);
extern void moby_set_state(GuiseTalkerMoby *, s32, s32);
extern s32 moby_class_change(GuiseTalkerMoby *, s32, s32);
extern void ball_damage_pushed_at_joint(f32, f32, f32, GuiseTalkerMoby *, s32, s32, s32, s32, s32);
extern s32 anim_frame_reached(f32, GuiseTalkerMoby *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 enemy_knockback_update(GuiseTalkerMoby *, void *);
extern s32 moby_state_entered(GuiseTalkerMoby *);
extern s32 moby_substate_entered(GuiseTalkerMoby *);
extern void moby_set_triggered(void *, s32);
extern s32 moby_is_triggered(void *);
extern s32 walker_step_facing_point(GuiseTalkerMoby *, void *);
extern void walker_step_weaving(f32, GuiseTalkerMoby *, void *);
extern void walker_step_in_place(GuiseTalkerMoby *);
extern s32 walker_step_in_place_yaw(f32, GuiseTalkerMoby *);
extern void walker_move_by(GuiseTalkerMoby *, void *);
extern void walker_turn_towards(f32, GuiseTalkerMoby *);
extern void walker_set_params(f32, f32, f32, f32, GuiseTalkerMoby *);
extern s32 walker_follow_path_by_index(GuiseTalkerMoby *, s32);
extern void hero_anim_set(f32, s32, s32);
extern s32 hero_move_to_status(void);
extern void flying_enemy_report_killed_003B3228(GuiseTalkerMoby *);
extern f32 angle_lerp(f32, f32, f32);
extern s32 guise_talker_common_update(u8 *);
extern void guise_talker_frame_end(GuiseTalkerMoby *);
extern s32 guise_talker_can_start(GuiseTalkerMoby *, GuiseTalkerMoby *);
extern void guise_talk_set_active(GuiseTalkerMoby *, s32);
extern void guise_talker_prompt_icon_draw(void);
extern s32 guise_talk_read_button(GuiseTalkerMoby *, GuiseTalkerMoby *);
extern void guise_talk_gui_update(GuiseTalkerMoby *);
extern void guise_talk_gui_draw(GuiseTalkerMoby *);
extern void help_box_set_y_offset(s32, s32);
extern void hero_change_state(s32, s32);


/* Update function of a creature (probably a Tyhrranoid) that the disguised hero can talk to. It
   runs the creature's walking, jumping and attacking states and, from state 18 on, the
   conversation in which the player presses a timed sequence of buttons; finishing every phrase
   counts the creature in the level's kill table and fires its linked trigger. */
void guise_talker_update(GuiseTalkerMoby *moby) {
    GuiseTalkerVars *pvars = moby->pvars;
    V4_003B3228 vecs[7];
    s32 frame;

    if (guise_talker_common_update((u8 *)moby) != 0) {
        put_draw_buffer_large_thunk(moby);
        return;
    }
    if (level_current_003B3228 == 0x16 && pvars->w538 == 0) {
        moby_class_change(moby, 0x1BA0, 0x1A4E);
        pvars->w538 = 1;
    }
    if (pvars->w460 == 0 && pvars->h234 == 1) {
        GuiseTalkerMoby *o = hero_moby;
        if (o != 0 && (o->oclass == 0x173B || o->oclass == 0x1A4E)) {
            pvars->h234 = 0;
        }
    }
    switch (moby->b95) {
    case 0:
        if (moby_is_triggered(moby_array + (pvars->w470 << 8)) != 0) {
            moby_set_state(moby, 4, 1);
            if (moby->anim2 != 0) {
                moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 8);
            }
        }
        break;
    case 1:
        if (moby_substate_entered(moby) != 0 && pvars->w458 == 0) {
            pvars->w458 = (rand_int(0, 20) * 5 + 2) / 6;
        }
        if (pvars->h234 == 1 && timer_tick(&pvars->w458) != 0 && level_current_003B3228 != 0x16) {
            if (moby->anim2 != 4) {
                moby_anim_blend(moby, 4, rand_below(moby->cls->p58->b10), 8);
            }
            moby_set_state(moby, 8, 3);
            if (pvars->w474 != -1) {
                moby_set_state(moby, 5, -1);
            }
        } else if (pvars->w45C != 0 && timer_tick(&pvars->w458) != 0) {
            moby_set_state(moby, moby->state, 2);
            pvars->w45C = 0;
            if (pvars->w450 < 0xFA) {
                pvars->w450 = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        {
            s32 may_talk = 1;
            if (pvars->w534 != -1 && level_current_003B3228 == 0x16) {
                if (*(s32 *)(*(u8 **)(moby_array + (pvars->w534 << 8) + 0x68) + 0x130) != 0) {
                    may_talk = 0;
                }
            }
            if (guise_talker_can_start(moby, pvars->target_moby) != 0 && may_talk) {
                if (level_current_003B3228 == 0x16) {
                    help_reset();
                }
                moby_set_state(moby, 0x12, 5);
            }
        }
        break;
    case 2:
        if (pvars->h234 == 1) {
            if (moby->anim2 != 4) {
                moby_anim_blend(moby, 4, rand_below(moby->cls->p58->b10), 8);
            }
            moby_set_state(moby, 8, 3);
        } else if (pvars->w450 == 0) {
            moby_set_state(moby, moby->state, 1);
        }
        if (guise_talker_can_start(moby, pvars->target_moby) != 0) {
            if (level_current_003B3228 == 0x16) {
                help_reset();
            }
            moby_set_state(moby, 0x12, 5);
        }
        break;
    case 3:
        if (pvars->h234 != 1 && moby_substate_entered(moby) == 0) {
            moby_set_state(moby, 0x10, 2);
            if (moby->anim2 != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            pvars->w450 = (rand_int(0x30C, 0x384) * 5 + 2) / 6;
        }
        break;
    case 4:
        {
            s32 r = enemy_knockback_update(moby, (u8 *)pvars + 0x160);
            if (r & 1) {
                flying_enemy_report_killed_003B3228(moby);
                death_list_add(moby, 0, put_draw_buffer_large_thunk);
                return;
            }
            if (r & 2) {
                if (pvars->h234 == 1) {
                    moby_set_state(moby, 8, 3);
                } else {
                    moby_set_state(moby, 7, 2);
                    pvars->w450 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 5:
            {
            if (pvars->h234 == 1 || hero_003B3228.m25C0 == 0
                || (hero_003B3228.m25C0->oclass != 0x173B && hero_003B3228.m25C0->oclass != 0x1A4E)
                || (hero_003B3228.w25C4 == 0x52 && moby->state >= 0x15)) {
                moby_set_state(moby, 0x1D, -1);
            }
        }
        pvars->w39C = pvars->w388;
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        break;
    }
    /* moby->state is the fine-grained behavior; the switch above handles what each whole state
       group (moby->b95) does every frame. Group 5 is the conversation. */
    switch (moby->state) {
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby->prev == 0x1D) {
                if (moby->anim2 != 2) {
                    moby_anim_blend(moby, 2, 0, 8);
                }
            } else if (moby->anim2 != 0) {
                moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 8);
            }
        }
        walker_step_in_place_yaw(moby->yaw, moby);
        if (moby->anim == moby->anim2 && (moby->b60 & 2)) {
                {
                if (pvars->target_moby != 0 && (hero_003B3228.m25C0 == 0
                    || (hero_003B3228.m25C0->oclass != 0x173B && hero_003B3228.m25C0->oclass != 0x1A4E))) {
                    s32 x;
                    rand_below(2);
                    x = rand_below(2) ? 1 : 2;
                    moby_anim_blend(moby, x, 0, (rand_int(6, 12) * 5 + 2) / 6);
                } else if (moby->anim2 != 0) {
                    moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 8);
                }
            }
        }
        break;
    case 2:
        if (moby_substate_entered(moby) != 0) {
            pvars->f4E8 = moby->pos.z;
        }
        if (moby->anim == 5) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 2.0f && t < 10.0f) {
                vec_set_length(&vecs[2], &moby->forward, 0.0f);
                vec_add_ba(&vecs[0], &moby->pos, &vecs[2]);
            }
            if (t > 2.0f) {
                approach_eased(&vecs[0].z, pvars->f4E8 + 1.2f, 0.112500004f, 0.1875f, 0.075f, &pvars->w440);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&vecs[1], &vecs[0], &moby->pos);
                walker_move_by(moby, &vecs[1]);
                walker_turn_towards(fast_atan2(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y), moby);
            }
        }
        if (moby->b60 & 2) {
            pvars->w440 = 0;
            moby_set_state(moby, 3, -1);
            if (moby->anim2 != 8) {
                moby_anim_blend(moby, 8, 0, 0);
            }
        }
        break;
    case 3:
        {
            f32 t = moby_anim_frame_number(moby);
            if (t < 22.0f) {
                vec_set_length(&vecs[2], &moby->forward, 0.0f);
                vec_add_ba(&vecs[0], &moby->pos, &vecs[2]);
            }
            if (t < 15.0f) {
                walker_turn_towards(fast_atan2(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y), moby);
                approach_eased(&vecs[0].z, raycast_down_height_front(0.5f, &moby->pos, 0, 0), 0.060000002f, 0.50000006f, 0.060000002f, &pvars->w440);
            }
            if (t < 22.0f) {
                vec_sub_ab(&vecs[1], &vecs[0], &moby->pos);
                walker_move_by(moby, &vecs[1]);
            }
            if (moby->b60 & 2) {
                pvars->w440 = 0;
                moby_set_state(moby, 8, -1);
                if (moby->anim2 != 4) {
                    moby_anim_blend(moby, 4, rand_below(moby->cls->p58->b10), 7);
                }
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(0.0032000002f, 0.050000004f, 0.010053097f, 0.25132743f, moby);
        }
        walker_set_params(0.0032000002f, 0.050000004f, 0.010053097f, 0.25132743f, moby);
        if (walker_follow_path_by_index(moby, pvars->w474) != 0 || vec_distance_xy(&moby->pos, &pvars->target_pos) < 6.0f) {
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        {
            V4_003B3228 *target_pos;
            if (moby_state_entered(moby) != 0) {
                walker_set_params(0.0032000002f, 0.050000004f, 0.010053097f, 0.25132743f, moby);
            }
            target_pos = &pvars->target_pos;
            walker_step_weaving(pvars->f448, moby, target_pos);
            if (vec_distance_xy(&moby->pos, target_pos) < 1.85f) {
                if (angle_between(moby->yaw, fast_atan2(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.34906584f) {
                    moby_set_state(moby, 0xA, -1);
                    if (moby->anim2 != 5) {
                        moby_anim_blend(moby, 5, 1, 3);
                    }
                }
            }
        }
        break;
    case 10:
        if (moby_substate_entered(moby) != 0) {
            pvars->f4E8 = moby->pos.z;
        }
        if (moby->anim == 5) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 2.0f && t < 10.0f) {
                vec_set_length(&vecs[2], &moby->forward, 0.09375f);
                vec_add_ba(&vecs[0], &moby->pos, &vecs[2]);
            }
            if (t > 5.0f) {
                vecs[2] = moby->pos;
                if (pvars->b5F != 0) {
                    ball_damage_pushed_at_joint(0.5f, 1.0f, 0.75f, moby, 1, 0x10000, 0, 1, 0);
                } else {
                    ball_damage_pushed_at_joint(0.5f, 1.0f, 0.75f, moby, 1, 1, 0, 1, 0);
                }
                approach_eased(&vecs[0].z, pvars->f4E8 + 0.6f, 0.112500004f, 0.1875f, 0.075f, &pvars->w440);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&vecs[1], &vecs[0], &moby->pos);
                walker_move_by(moby, &vecs[1]);
            } else {
                walker_step_in_place_yaw(moby->yaw, moby);
            }
        } else {
            walker_step_in_place_yaw(moby->yaw, moby);
        }
        if (moby->b60 & 2) {
            pvars->w440 = 0;
                {
                if (hero_003B3228.m2808 == moby) {
                    moby_set_state(moby, 0xC, -1);
                    if (moby->anim2 != 6) {
                        moby_anim_blend(moby, 6, 0, 0);
                    }
                } else {
                    moby_set_state(moby, 0xB, -1);
                    if (moby->anim2 != 8) {
                        moby_anim_blend(moby, 8, 0, 0);
                    }
                }
            }
        }
        break;
    case 11:
        {
            f32 t;
            if (moby_state_entered(moby) != 0) {
                pvars->f444 = 0.083333336f;
            }
            t = moby_anim_frame_number(moby);
            if (t > 15.0f) {
                pvars->f444 -= 0.004f;
            }
            if (t < 22.0f) {
                vec_set_length(&vecs[2], &moby->forward, pvars->f444);
                vec_add_ba(&vecs[0], &moby->pos, &vecs[2]);
            }
            if (t < 15.0f) {
                approach_eased(&vecs[0].z, raycast_down_height_front(0.5f, &moby->pos, 0, 0), 0.060000002f, 0.50000006f, 0.060000002f, &pvars->w440);
            }
            if (t < 22.0f) {
                vec_sub_ab(&vecs[1], &vecs[0], &moby->pos);
                walker_move_by(moby, &vecs[1]);
            } else {
                walker_step_in_place_yaw(moby->yaw, moby);
            }
            if (moby->b60 & 2) {
                pvars->w440 = 0;
                moby_set_state(moby, 0xD, -1);
                if (moby->anim2 != 1) {
                    moby_anim_blend(moby, 1, 8, 7);
                }
            }
        }
        break;
    case 12:
        {
            f32 t = moby_anim_frame_number(moby);
            if (t < 7.0f) {
                vec_set_length(&vecs[2], &moby->forward, 0.0f);
                vec_add_ba(&vecs[0], &moby->pos, &vecs[2]);
            }
            if (t < 7.0f) {
                approach_eased(&vecs[0].z, raycast_down_height_front(0.5f, &moby->pos, 0, 0), 0.028571429f, 0.12857144f, 0.057142857f, &pvars->w440);
            }
            if (t < 7.0f) {
                vec_sub_ab(&vecs[1], &vecs[0], &moby->pos);
                walker_move_by(moby, &vecs[1]);
            } else {
                walker_step_in_place_yaw(moby->yaw, moby);
            }
            if (anim_frame_reached(10.0f, moby) != 0) {
                pvars->w440 = 0;
                moby_set_state(moby, 0xE, -1);
                if (moby->anim2 != 7) {
                    moby_anim_blend(moby, 7, 1, 3);
                }
            }
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            pvars->f4E8 = moby->pos.z;
        }
        if (moby->anim == 7) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 2.0f) {
                if (t < 18.0f) {
                    vec_set_length(&vecs[2], &moby->forward, -0.084375f);
                    vec_add_ba(&vecs[0], &moby->pos, &vecs[2]);
                }
            }
            if (t > 2.0f && t < 12.0f) {
                approach_eased(&vecs[0].z, pvars->f4E8 + 1.0f, 0.1f, 0.2f, 0.1f, &pvars->w440);
            }
            if (t == 12.0f) {
                pvars->w440 = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                approach_eased(&vecs[0].z, raycast_down_height_front(0.5f, &moby->pos, 0, 0), 0.027777778f, 0.33333334f, 0.25f, &pvars->w440);
            }
            if (t > 2.0f && t < 18.0f) {
                vec_sub_ab(&vecs[1], &vecs[0], &moby->pos);
                walker_move_by(moby, &vecs[1]);
            } else {
                walker_step_in_place_yaw(moby->yaw, moby);
            }
            if (moby->b60 & 2) {
                if (rand_below(10) == 0) {
                    if (moby->anim2 != 0xD) {
                        moby_anim_blend(moby, 0xD, 0, 7);
                    }
                    moby_set_state(moby, 0xF, -1);
                } else {
                    moby_set_state(moby, 8, -1);
                    if (moby->anim2 != 4) {
                        moby_anim_blend(moby, 4, 0, 5);
                    }
                }
            }
        }
        break;
    case 15:
        walker_step_in_place_yaw(moby->yaw, moby);
        if (moby->b60 & 2) {
            moby_set_state(moby, 8, -1);
            if (moby->anim2 != 4) {
                moby_anim_blend(moby, 4, rand_below(moby->cls->p58->b10), 5);
            }
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            pvars->w458 = 0;
        }
        walker_step_in_place_yaw(moby->yaw, moby);
        if (moby->anim == 1) {
            f32 f;
            moby_joint_matrix(moby, 0, &vecs[3]);
            f = fast_atan2(vecs[5].x, vecs[5].y);
            if (angle_between(f, fast_atan2(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.43633232f) {
                pvars->w458 = moby->state_frames + 5;
            }
                {
                if ((pvars->w458 != 0 && moby->state_frames == pvars->w458) || hero_003B3228.f174 > 0.040000003f) {
                    if (moby->anim2 != 4) {
                        moby_anim_blend(moby, 4, rand_below(moby->cls->p58->b10), 5);
                    }
                    moby_set_state(moby, 8, -1);
                }
            }
        }
        if (moby->b60 & 2) {
            if (moby->anim2 != 2) {
                moby_anim_blend(moby, 2, 0, 5);
            }
            moby_set_state(moby, 0x10, -1);
        }
    /* Case 13 has no break and runs into this one. */
    case 16:
        if (moby_state_entered(moby) != 0) {
            pvars->w458 = 0;
        }
        walker_step_in_place_yaw(moby->yaw, moby);
        if (moby->anim == 2) {
            f32 f;
            moby_joint_matrix(moby, 0, &vecs[0]);
            f = fast_atan2(vecs[2].x, vecs[2].y);
            if (angle_between(f, fast_atan2(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.43633232f) {
                pvars->w458 = moby->state_frames + 5;
            }
                {
                if (pvars->h234 == 1 && ((pvars->w458 != 0 && moby->state_frames == pvars->w458) || hero_003B3228.f174 > 0.040000003f)) {
                    if (moby->anim2 != 4) {
                        moby_anim_blend(moby, 4, rand_below(moby->cls->p58->b10), 5);
                    }
                    moby_set_state(moby, 8, -1);
                }
            }
        }
        if (moby->b60 & 2) {
            if (moby->anim2 != 0) {
                moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 7);
            }
            moby_set_state(moby, 4, -1);
        }
        break;
    case 18:
        {
            f32 f;
            if (moby_state_entered(moby) != 0) {
                pvars->w454 = rand_int(0x19, 0x2A);
            }
            f = fast_atan2(pvars->target_moby->pos.x - moby->pos.x, pvars->target_moby->pos.y - moby->pos.y);
            walker_step_in_place_yaw(fast_atan2(pvars->target_moby->pos.x - moby->pos.x, pvars->target_moby->pos.y - moby->pos.y), moby);
            if (angle_between(f, moby->yaw > 0.08726646f ? 1.0f : 0.0f) != 0.0f) {
                if (moby->anim2 != 3) {
                    moby_anim_blend(moby, 3, rand_below(moby->cls->p54->b10), 8);
                }
            } else if (moby->anim2 != 0) {
                moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 8);
            }
            if (timer_tick(&pvars->w454) != 0) {
                moby_set_state(moby, 0x13, -1);
            }
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            if (moby->anim2 != 0x17) {
                moby_anim_blend(moby, 0x17, 0, 8);
            }
            moby->f48 = rand_range(0.8f, 1.2f);
        }
        walker_step_in_place_yaw(fast_atan2(pvars->target_moby->pos.x - moby->pos.x, pvars->target_moby->pos.y - moby->pos.y), moby);
        if (pvars->phrase_ids[0] > 0 && pvars->w4A0 == 0) {
            if (moby->anim2 == 0x17 && moby->anim == moby->anim2 && (moby->b60 & 2)) {
                moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 7);
                guise_talk_set_active(moby, 1);
                moby_set_state(moby, 0x14, -1);
            }
        } else if (moby->anim2 == 0x17 && moby->anim == moby->anim2 && (moby->b60 & 2)) {
            moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 7);
            moby_set_state(moby, 4, 1);
        }
        break;
    /* Waiting to start: the creature walks to the first cuboid of the meeting. Triangle leaves;
       cross starts once both sides are in place. */
    case 20:
        {
            s32 ready_count;
            u32 v;
            vecs[0] = level_cuboids_mylon[pvars->w4B4].v30;
            ready_count = 1;
            vecs[1] = level_cuboids_mylon[pvars->w4B8].v30;
            if ((help_slots.w2B4 & (ready_count << level_current_003B3228)) == 0) {
                help_show(0xB96, 0x39);
            }
            {
                f32 off = D_L22_001E0F24 * -80.0f + 0.5f;
                f32 z = 0.0f;
                if (D_L22_001E0F20 != 0) {
                    off = off + z;
                } else {
                    off = off + z;
                }
                help_box_set_y_offset(off, 1);
            }
            if (moby_state_entered(moby) != 0) {
                pvars->text_id = 0;
                pvars->retry_count = 0;
                break;
            }
            ready_count = 0;
            if (moby->anim2 == 0x17) {
                if (moby->anim == moby->anim2 && (moby->b60 & 2)) {
                    moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 7);
                }
            } else if (dist2_xy(&vecs[0], &moby->pos) < 0.1f) {
                GuiseTalkerCuboid *r = level_cuboids_mylon;
                f32 f;
                vecs[2] = r[pvars->w4B4].v30;
                vecs[3] = r[pvars->w4B8].v30;
                vecs[4] = r[pvars->w4BC].v30;
                f = fast_atan2(vecs[3].x - vecs[2].x, vecs[3].y - vecs[2].y);
                f = angle_lerp(f, fast_atan2(vecs[4].x - vecs[2].x, vecs[4].y - vecs[2].y), 0.25f);
                if (moby->anim2 != 0) {
                    moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 7);
                }
                walker_step_in_place_yaw(f, moby);
                ready_count = 1;
            } else {
                if (moby->anim2 != 3) {
                    moby_anim_blend(moby, 3, rand_below(moby->cls->p54->b10), 7);
                }
                walker_step_facing_point(moby, &vecs[0]);
            }
                {
                if (hero_003B3228.w25C4 == 0x58) {
                    ready_count++;
                } else if (hero_move_to_status() == 2) {
                    hero_change_state(0x58, 1);
                }
            }
            v = *(u32 *)(hero_pad + 0x1A0);
            if (v & 0x10) {
                help_slots.h2AC = 0xFFFF;
                help_reset();
                moby_set_state(moby, 0x1D, -1);
            } else if ((v & 0x40) && ready_count >= 2) {
                help_slots.h2AC = 0xFFFF;
                help_reset();
                pvars->phrase_index = 0;
                moby_set_state(moby, 0x15, -1);
            }
        }
        break;
    /* The player's turn: the buttons held are recorded note by note and compared with the
       phrase's pattern. */
    case 21:
        {
            GuiseTalkPhrase *s = &guise_talk_phrases[pvars->phrase_ids[pvars->phrase_index]];
            if (moby_state_entered(moby) != 0) {
                vecs[0] = level_cuboids_mylon[pvars->w4BC].v30;
                vecs[3] = moby->pos;
                vecs[4] = hero_position;
                math_lerp_vec4(0.75f, &vecs[2], &vecs[3], &vecs[4]);
                vecs[2].z += 0.25f;
                qzero(&vecs[1]);
                vecs[1].y = -fast_atan2(vec_distance_xy(&vecs[0], &vecs[2]), vecs[2].z - vecs[0].z);
                vecs[1].z = fast_atan2(vecs[2].x - vecs[0].x, vecs[2].y - vecs[0].y);
                camera_scripted_set_position(0, &vecs[0]);
                camera_scripted_set_angles(0, &vecs[1]);
                pvars->w490 = 0;
                pvars->phrase_frame = -100;
                pvars->w484 = 1;
                guise_talk_mistake_note = -1;
                guise_talk_input_last = -1;
                guise_talk_held_button = -1;
                guise_talk_gui_update(moby);
            }
            if (++pvars->phrase_frame >= -24) {
                s32 r = guise_talk_read_button(moby, pvars->target_moby);
                s32 nw = r;
                s32 k;
                if (r >= 0 && guise_talk_held_button <= 0 && guise_talk_input_last >= 0) {
                    if (pvars->phrase_frame < guise_talk_input_ends[guise_talk_input_last] + 8) {
                        s32 t = guise_talk_held_button;
                        nw = t;
                    }
                }
                if (nw != guise_talk_held_button) {
                    if (nw > 0) {
                        s32 i = guise_talk_input_last + 1;
                        pvars->w480 = 1;
                        guise_talk_input_starts[i] = pvars->phrase_frame;
                        guise_talk_input_ends[i] = pvars->phrase_frame;
                        guise_talk_input_buttons[i] = nw;
                        guise_talk_input_last = i;
                        if (s->durations[i] == 0) {
                            if (nw == s->buttons[i]) {
                                moby_play_sound(guise_talk_button_sounds[nw - 1], 0, moby);
                            }
                        }
                    } else if (s->durations[guise_talk_input_last] > 0) {
                        if (guise_talk_held_button > 0) {
                            moby_play_sound(guise_talk_button_sounds[guise_talk_held_button - 1], 0, moby);
                        }
                    }
                    guise_talk_held_button = nw;
                } else if (nw > 0 && s->durations[guise_talk_input_last] != 0) {
                    guise_talk_input_ends[guise_talk_input_last] = pvars->phrase_frame;
                }
                k = 0;
                if (s->buttons[0] > 0) {
                    do {
                        if (guise_talk_input_last < k) {
                            guise_talk_mistake_note = (s->starts[k] < pvars->phrase_frame - 10) ? k : guise_talk_mistake_note;
                        } else {
                            s32 c0 = guise_talk_input_starts[k];
                            s32 t2 = guise_talk_input_ends[k];
                            GuiseTalkNoteArray *w = (GuiseTalkNoteArray *)s->starts;
                            if (c0 + 10 < *(s32 *)((u8 *)s + 0x44 + k * 4)) {
                                guise_talk_mistake_note = k;
                            }
                            if (t2 != pvars->phrase_frame) {
                                if (t2 + 10 < s->starts[k] + s->durations[k]) {
                                    guise_talk_mistake_note = k;
                                }
                            }
                            if (guise_talk_input_ends[k] - 10 > w->v[k] + *(s32 *)((u8 *)s + 0x84 + k * 4)) {
                                guise_talk_mistake_note = k;
                            }
                            if (guise_talk_input_buttons[k] != s->buttons[k]) {
                                guise_talk_mistake_note = k;
                            }
                        }
                        k++;
                    } while (s->buttons[k] > 0);
                }
                if (guise_talk_mistake_note >= 0) {
                    moby_play_sound(0x24, 0, moby);
                    moby_set_state(moby, 0x17, -1);
                } else if (guise_talk_held_button == 0 && guise_talk_input_last + 1 >= k) {
                    moby_set_state(moby, 0x16, -1);
                }
            }
        }
        break;
    case 22:
        {
            GuiseTalkPhrase *s = &guise_talk_phrases[pvars->phrase_ids[pvars->phrase_index]];
            u8 *v;
            if (moby_state_entered(moby) != 0) {
                if (moby->anim2 != 0) {
                    moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 8);
                }
                pvars->w4B0 = rand_below(2) + 1;
                pvars->text_id = s->w0;
                guise_talk_gui_update(moby);
            }
            if (moby->state_frames == 0x32) {
                guise_talk_gui_update(moby);
                if (pvars->w4B0 > 0) {
                    hero_anim_set(10.0f, rand_below(8) + 6, 0);
                    pvars->w4B0--;
                    moby->state_frames = (rand_int(0, 0x1E) * 5 + 2) / 6;
                } else {
                    hero_anim_set(10.0f, 1, 0);
                }
            }
            v = hero_pad;
            pvars->phrase_frame++;
            if ((*(u32 *)(v + 0x1A0) & 0x40) && !(*(u32 *)(v + 0x1AC) & 0x40)) {
                moby_set_state(moby, 0x18, -1);
            }
        }
        break;
    case 25:
        {
            GuiseTalkPhrase *s = &guise_talk_phrases[pvars->phrase_ids[pvars->phrase_index]];
            u8 *v;
            if (moby_state_entered(moby) != 0) {
                hero_anim_set(10.0f, 1, 0);
                if (moby->anim2 != 0) {
                    moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 8);
                }
                pvars->text_id = s->wC4;
                guise_talk_gui_update(moby);
            }
            v = hero_pad;
            if ((*(u32 *)(v + 0x1A0) & 0x40) && !(*(u32 *)(v + 0x1AC) & 0x40)) {
                moby_set_state(moby, 0x1C, -1);
            }
        }
        break;
    case 23:
        {
            u8 *v;
            if (moby_state_entered(moby) != 0) {
                pvars->w4B0 = rand_below(2) + 1;
                hero_anim_set(10.0f, rand_int(0, 3) + 0xE, 0);
                if (moby->anim2 != 0) {
                    moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 8);
                }
                pvars->text_id = rand_int(0, 8) + 0xA28;
                guise_talk_gui_update(moby);
            } else {
                                if (((hero_003B3228.wC08 & 2) && hero_003B3228.m25C0->anim2 != 0) || ((moby->b60 & 2) && moby->anim2 != 0)) {
                    if (pvars->w4B0 >= 2) {
                        hero_anim_set(10.0f, rand_int(0, 3) + 0xE, 0);
                        pvars->w4B0--;
                    } else if (pvars->w4B0 == 1) {
                        hero_anim_set(10.0f, 1, 0);
                        if (moby->anim2 != rand_int(0x13, 0x16)) {
                            moby_anim_blend(moby, rand_int(0x13, 0x16), 0, 8);
                        }
                        pvars->w4B0--;
                    } else {
                        hero_anim_set(10.0f, 1, 0);
                        if (moby->anim2 != 0) {
                            moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 8);
                        }
                    }
                }
            }
            v = hero_pad;
            if ((*(u32 *)(v + 0x1A0) & 0x40) && !(*(u32 *)(v + 0x1AC) & 0x40)) {
                moby_set_state(moby, 0x1A, -1);
            }
        }
        break;
    case 26:
        {
            u8 *v;
            if (moby_state_entered(moby) != 0) {
                hero_anim_set(10.0f, 1, 0);
                if (moby->anim2 != 0) {
                    moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 8);
                }
                pvars->text_id = 0x15F3;
                guise_talk_gui_update(moby);
                if ((pvars->retry_count + 1) % 5 == 0 && pvars->phrase_ids[pvars->phrase_index] < 4 && help_state[0] == 0
                    && help_state[9] == -1 && sound_stream_state[0x1B] == 0 && sound_stream_state[9] == help_state[9]
                    && sound_stream_state[0x25] == 0) {
                    help_state[9] = 0xB96;
                    help_state[10] = 0x39;
                }
            }
            if ((*(u32 *)(hero_pad + 0x1A0) & 0x40) && !(*(u32 *)(hero_pad + 0x1AC) & 0x40)) {
                moby_set_state(moby, 0x1B, -1);
            } else if ((*(u32 *)(hero_pad + 0x1A0) & 0x10) && !(*(u32 *)(hero_pad + 0x1AC) & 0x10)) {
                moby_set_state(moby, 0x1D, -1);
            }
        }
        break;
    case 24:
        {
            GuiseTalkPhrase *s = &guise_talk_phrases[pvars->phrase_ids[pvars->phrase_index]];
            s32 k;
            s32 t;
            s32 x;
            if (moby_state_entered(moby) != 0) {
                hero_anim_set(10.0f, 1, 0);
                pvars->text_id = s->wC4;
                vecs[0] = level_cuboids_mylon[pvars->w4BC].v30;
                vecs[3] = moby->pos;
                vecs[4] = hero_position;
                math_lerp_vec4(0.25f, &vecs[2], &vecs[3], &vecs[4]);
                vecs[2].z += 0.25f;
                qzero(&vecs[1]);
                vecs[1].y = -fast_atan2(vec_distance_xy(&vecs[0], &vecs[2]), vecs[2].z - vecs[0].z);
                vecs[1].z = fast_atan2(vecs[2].x - vecs[0].x, vecs[2].y - vecs[0].y);
                camera_scripted_set_position(0, &vecs[0]);
                camera_scripted_set_angles(0, &vecs[1]);
                pvars->w494 = 0;
                pvars->phrase_frame = 0;
                guise_talk_gui_update(moby);
            }
            k = 0;
            frame = pvars->phrase_frame + 1;
            pvars->phrase_frame = frame;
            {
                s32 dur = s->w148[pvars->w494];
                s32 val;
                s32 end;
                t = s->w108[pvars->w494];
                val = s->wC8[pvars->w494];
                end = t + dur;
                if (t <= frame && frame <= end) {
                    k = val;
                } else if (end < frame) {
                    pvars->w494++;
                }
            }
            x = 0;
            if (k) {
                x = k + 10;
            }
            if (moby->anim2 != x) {
                moby_anim_blend(moby, x, 0, 0xA);
            }
            if (moby->state_frames >= 0x65 && (*(u32 *)(hero_pad + 0x1A0) & 0x40)) {
                moby_set_state(moby, 0x1C, -1);
            }
        }
        break;
    case 27:
        if (moby_state_entered(moby) != 0) {
            pvars->retry_count++;
            hero_anim_set(17.0f, 1, 0);
            guise_talk_gui_update(moby);
        }
        if (pvars->w468 == 0 && pvars->retry_count >= 5) {
            moby_set_state(moby, 0x1D, -1);
        } else {
            moby_set_state(moby, 0x15, -1);
        }
        break;
    /* A phrase is complete: go on to the next one, or end the conversation as won. */
    case 28:
        if (moby_state_entered(moby) != 0 && moby->anim2 != 0) {
            moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 8);
        }
        hero_anim_set(17.0f, 1, 0);
        guise_talk_gui_update(moby);
        pvars->retry_count = 0;
        if (++pvars->phrase_index < 8 && pvars->phrase_ids[pvars->phrase_index] > 0) {
            moby_set_state(moby, 0x15, -1);
        } else {
            pvars->w4A0++;
            if (moby->uid & 1) {
                u8 *kill_count = &moby_kill_counts[((s16)moby->uid >> 1) + (level_current_003B3228 << 10)];
                if (((*kill_count >> 4) & 7) != 7) {
                    *kill_count += 0x10;
                }
            } else {
                u8 *kill_count = &moby_kill_counts[((s16)moby->uid >> 1) + (level_current_003B3228 << 10)];
                if ((*kill_count & 7) != 7) {
                    *kill_count += 1;
                }
            }
            if (level_current_003B3228 == 0x16) {
                if (moby->uid & 1) {
                    u8 *kill_count = &moby_kill_counts[((s16)moby->uid >> 1) + (level_current_003B3228 << 10)];
                    if (((*kill_count >> 4) & 7) != 7) {
                        *kill_count += 0x10;
                    }
                } else {
                    u8 *kill_count = &moby_kill_counts[((s16)moby->uid >> 1) + (level_current_003B3228 << 10)];
                    if ((*kill_count & 7) != 7) {
                        *kill_count += 1;
                    }
                }
            }
            pvars->b3E = 1;
            if (pvars->w4A8 >= 0) {
                moby_set_triggered(moby_array + (pvars->w4A8 << 8), 1);
            }
            moby_set_state(moby, 0x1D, -1);
        }
        break;
    case 29:
        guise_talk_set_active(moby, 0);
        break;
    case 6:
        if (moby_state_entered(moby) != 0 && moby->anim2 != 0) {
            moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 5);
        }
        if (fabs_asm(pvars->f528 - moby->yaw) < 0.08726646f) {
            GuiseTalkPhrase *s = &guise_talk_phrases[pvars->phrase_index];
            s32 k = 0;
            s32 t;
            s32 x;
            s32 fl;
            s32 st;
            frame = pvars->phrase_frame + 1;
            pvars->phrase_frame = frame;
            {
                s32 dur = s->durations[pvars->w494];
                s32 val;
                s32 end;
                t = s->starts[pvars->w494];
                val = s->buttons[pvars->w494];
                end = t + dur;
                if (t <= frame && frame <= end) {
                    k = val;
                } else if (end < frame) {
                    pvars->w494++;
                }
            }
            if (!(1 < (u32)(game_mode_current_splitters - 1))) {
                k = 0;
            }
            x = 0;
            if (k) {
                x = k + 10;
            }
            st = hero_003B3228.w25C4;
            fl = 0;
            if (st != 0x58) {
                if (st != 0x74) {
                    fl = 1;
                }
            }
            if (moby->anim2 != x) {
                moby_anim_blend_flags(moby, x, 0, 0xA, fl ? 0 : 0x10);
            }
            if (s->buttons[pvars->w494] < 0 || (pvars->m47C != 0 && pvars->m47C->b95 != 1)) {
                moby_set_state(moby, 4, -1);
            }
        } else {
            walker_turn_towards(pvars->f528, moby);
        }
        break;
    case 30:
        if (moby_state_entered(moby) != 0 && moby->anim2 != 3) {
            moby_anim_blend(moby, 3, rand_below(moby->cls->p54->b10), 8);
        }
        if (walker_step_facing_point(moby, &pvars->v510) == 0x80) {
            moby_set_state(moby, 0x1F, -1);
        }
        break;
    case 31:
        if (moby_state_entered(moby) != 0 && moby->anim2 != 3) {
            moby_anim_blend(moby, 3, rand_below(moby->cls->p54->b10), 8);
        }
        if (fabs_asm(pvars->f528 - moby->yaw) < 0.08726646f) {
            moby_set_state(moby, 0x21, -1);
        } else {
            walker_turn_towards(pvars->f528, moby);
        }
        break;
    case 32:
        if (moby->state_frames >= 0x19) {
            moby_set_triggered(moby, 1);
            moby_set_state(moby, 0x21, -1);
        }
        break;
    case 33:
        if (moby->anim2 != 0) {
            moby_anim_blend(moby, 0, rand_below(moby->cls->p48->b10), 7);
        }
        walker_step_in_place(moby);
        moby_set_state(moby, 4, 1);
        break;
    }
    {
        GuiseTalkerHeroView *h = &hero_003B3228;
        f32 f = fast_atan2(level_cuboids_mylon[pvars->w4B8].v30.x - moby->pos.x, level_cuboids_mylon[pvars->w4B8].v30.y - moby->pos.y);
        f32 g = fast_atan2(h->x80 - moby->pos.x, h->y84 - moby->pos.y);
        if ((u32)(moby->b95 - 1) < 2 && pvars->phrase_ids[0] > 0 && pvars->w4A0 == 0 && h->m25C0 != 0
            && ((h->m25C0)->oclass == 0x173B || (h->m25C0)->oclass == 0x1A4E)) {
            if (angle_between(g, f) < 2.0943952f && vec_distance_xy(&moby->pos, &(h->m25C0)->pos) < 5.0f) {
                draw_callback2_add(guise_talker_prompt_icon_draw, moby);
            }
        }
        if (moby->b95 == 5) {
            guise_talk_gui_draw(moby);
        }
        guise_talker_frame_end(moby);
    }
}
/* localdecomp:end func_L22_003B3228 */

/* localdecomp:start func_L22_003B5EF8 */
#include "vu0.h"

typedef int Q_003B5EF8 __attribute__((mode(TI)));
typedef union {
    Q_003B5EF8 q;
    f32 f[4];
} GuiseTalkerVector;
typedef struct { u8 pad[0x464]; u8 spent[1]; } GuiseTalkerUidFlags;
typedef struct { GuiseTalkerVector r[4]; } GuiseTalkerMatrix;
typedef struct { u8 pad[0x4A0]; s32 n4A0; } P_003B5EF8;

extern s32 guise_talker_init(u8 *);
extern void moby_look_at_update(void *, void *, s32, s32, s32);
extern s32 enemy_infection_update(void *, void *, s32);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void guise_talker_walk_to(u8 *, GuiseTalkerVector *, s32, f32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void mat4_from_mat3(void *, void *);
extern void matrix_from_angles(void *, void *);
extern void mat4_multiply(void *, void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern s32 enemy_take_hit_from_pvars(void *, s32, s32, s32);
extern void moby_group_flag_same_class_mylon(u8 *);
extern void flying_enemy_report_killed(s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);

extern GuiseTalkerUidFlags guise_talker_spent_record;
extern u8 moby_kill_counts[];
typedef struct { u8 pad[0x80]; f32 x; f32 y; } GuiseTalkerHeroPosition;
extern GuiseTalkerHeroPosition hero;
extern s32 level_current;
extern s32 level_frame_count;
extern u8 *moby_array;
extern s32 coll_hit_moby[];
extern GuiseTalkerVector guise_talker_attachment_offset __attribute__((section(".sdata")));
__asm__(".extern D_L22_001DE460, 4");
extern GuiseTalkerVector guise_talker_attachment_angles __attribute__((section(".sdata")));
__asm__(".extern D_L22_001DE470, 4");

/* Per-frame housekeeping for the talking creature, run before its behavior: initializes it in
   state 0, handles damage, infection, death and linked mobys, and searches for a target once
   every eight frames. Returns 1 when the caller must stop (just initialized or destroyed). */
s32 guise_talker_common_update(u8 *moby) {
    u8 *pvars;
    u8 *marker;
    u16 uid;
    u16 id3;
    u16 id4;
    s32 b;
    s32 was_targeting;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0 && guise_talker_init(moby)) {
        return 1;
    }
    moby_look_at_update(moby, pvars + 0x240, 0, 4, moby[0x20] != 6);
    uid = *(u16 *)(moby + 0xB2);
    if (!guise_talker_spent_record.spent[(s16)uid]) {
        b = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)];
        if (!(((uid & 1) ? b >> 4 : b) & 7) && level_current != 22) {
            enemy_infection_update(moby, pvars + 0x30, 0);
        }
    }
    if (((P_003B5EF8 *)pvars)->n4A0 > 0 && *(s32 *)(pvars + 0x464) != -1 && moby[0x95] == 1
        && (level_frame_count & 0x1F) == (((s32)moby >> 8) & 0x1F)) {
        marker = moby_array + (*(s32 *)(pvars + 0x464) << 8);
        if (dist2_xy(moby + 0x10, marker + 0x10) > 0.1f) {
            GuiseTalkerVector v;
            v = *(GuiseTalkerVector *)(marker + 0x10);
            guise_talker_walk_to(moby, &v, 1, fast_atan2(hero.x - *(f32 *)(marker + 0x10),
                                                      hero.y - *(f32 *)(marker + 0x14)));
        }
        if (*(s32 *)(pvars + 0x530)) {
            u16 k = *(u16 *)(moby + 0xB2);
            if (k & 1) {
                u8 *c = &moby_kill_counts[((s16)k >> 1) + (level_current << 10)];
                if (((*c >> 4) & 7) != 7) {
                    *c += 0x10;
                }
            } else {
                u8 *c = &moby_kill_counts[((s16)k >> 1) + (level_current << 10)];
                if ((*c & 7) != 7) {
                    *c += 1;
                }
            }
        }
    }
    if (*(s32 *)(pvars + 0x530)) {
        uid = *(u16 *)(moby + 0xB2);
        if (guise_talker_spent_record.spent[(s16)uid]
            || (b = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)], ((uid & 1) ? b >> 4 : b) & 7)) {
            if (moby[0x95] == 1) {
                ((P_003B5EF8 *)pvars)->n4A0++;
                marker = moby_array + (*(s32 *)(pvars + 0x464) << 8);
                if (dist2_xy(moby + 0x10, marker + 0x10) > 0.1f) {
                    GuiseTalkerVector v;
                    v = *(GuiseTalkerVector *)(marker + 0x10);
                    guise_talker_walk_to(moby, &v, 1, fast_atan2(hero.x - *(f32 *)(marker + 0x10),
                                                              hero.y - *(f32 *)(marker + 0x14)));
                }
            }
        }
    }
    if (*(u8 **)(pvars + 0x48C)) {
        moby_attach_to_joint(moby, *(u8 **)(pvars + 0x48C), 3, 0);
        {
            GuiseTalkerVector v;
            GuiseTalkerMatrix joint_matrix;
            GuiseTalkerMatrix spin_matrix;

            vec_scale(&v, *(u8 **)(pvars + 0x48C) + 0xC0, guise_talker_attachment_offset.f[0]);
            vec_add_ba(*(u8 **)(pvars + 0x48C) + 0x10, *(u8 **)(pvars + 0x48C) + 0x10, &v);
            vec_scale(&v, *(u8 **)(pvars + 0x48C) + 0xD0, guise_talker_attachment_offset.f[1]);
            vec_add_ba(*(u8 **)(pvars + 0x48C) + 0x10, *(u8 **)(pvars + 0x48C) + 0x10, &v);
            vec_scale(&v, *(u8 **)(pvars + 0x48C) + 0xE0, guise_talker_attachment_offset.f[2]);
            vec_add_ba(*(u8 **)(pvars + 0x48C) + 0x10, *(u8 **)(pvars + 0x48C) + 0x10, &v);
            mat4_from_mat3(&joint_matrix, *(u8 **)(pvars + 0x48C) + 0xC0);
            matrix_from_angles(&spin_matrix, &guise_talker_attachment_angles);
            mat4_multiply(&joint_matrix, &joint_matrix, &spin_matrix);
            copy_matrix_rows3(*(u8 **)(pvars + 0x48C) + 0xC0, &joint_matrix);
        }
    }
    if (level_current != 22 || (*(s32 *)(pvars + 0x53C)
        && (guise_talker_spent_record.spent[(s16)(id3 = *(u16 *)(moby + 0xB2))]
            || (b = moby_kill_counts[((s16)id3 >> 1) + (level_current << 10)], ((id3 & 1) ? b >> 4 : b) & 7)))) {
        if (enemy_take_hit_from_pvars(moby, 0, 0, 0)) {
            moby_group_flag_same_class_mylon(moby);
        }
    }
    if (level_current == 22) {
        id4 = *(u16 *)(moby + 0xB2);
        if (!guise_talker_spent_record.spent[(s16)id4]) {
            b = moby_kill_counts[((s16)id4 >> 1) + (level_current << 10)];
            if (!(((id4 & 1) ? b >> 4 : b) & 7)) {
                moby[0xA8] = 0xFF;
            }
        }
    }
    if (pvars[0x3E] == 2 || pvars[0x5E] || pvars[0x60]) {
        flying_enemy_report_killed((s32)moby);
        return 1;
    }
    if (pvars[0x5F]) {
        enemy_roster_add(moby, 5);
    } else if (*(f32 *)(pvars + 0x30) > 0.0f) {
        enemy_roster_add(moby, 3);
    }
    if ((*(s16 *)(moby + 0xB2) + 8) % 8 != level_frame_count % 8) {
        return 0;
    }
    was_targeting = *(s16 *)(pvars + 0x234) == 1;
    if (pvars[0x5F]) {
        if (moby[0x95] == 1) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x430), (s32)(pvars + 0x4F0), 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x434), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x438), (s32)(pvars + 0x4F0), 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x43C), 10.0f, 1.0f);
        }
    } else {
        if (moby[0x95] == 1) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x430), (s32)(pvars + 0x4F0), 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x434), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x438), (s32)(pvars + 0x4F0), 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x43C), 10.0f, 1.0f);
        }
    }
    if (*(s16 *)(pvars + 0x234) == 1 && !was_targeting) {
        GuiseTalkerVector from;
        GuiseTalkerVector to;

        from = *(GuiseTalkerVector *)(moby + 0x10);
        from.f[2] += 1.0f;
        to = *(GuiseTalkerVector *)(pvars + 0x220);
        to.f[2] += 1.0f;
        if (coll_line(&from, &to, 0, moby, 0) && coll_hit_moby[0] != *(s32 *)(pvars + 0x230)) {
            *(s16 *)(pvars + 0x234) = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L22_003B5EF8 */
