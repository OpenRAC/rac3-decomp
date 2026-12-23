#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L22_003B3228 (src/levels/shared/L22_003B3228.c). */
#include "common.h"

/* localdecomp:start func_L22_003B1A48 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B3228;
typedef struct { u8 pad0[0x10]; u8 b10; } GuiseTalkerSequence;
typedef struct { u8 pad0[0x48]; GuiseTalkerSequence *p48; u8 pad4C[8]; GuiseTalkerSequence *p54; GuiseTalkerSequence *p58; } GuiseTalkerClass;

typedef struct GuiseTalkerCuboid {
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
    struct GuiseTalkerVars *pv;
    u8 pad6C[0x28];
    u8 prev;
    u8 b95;
    u16 h96;
    u8 pad98[0x12];
    s16 hAA;
    u8 padAC[6];
    u16 hB2;
    u8 padB4[0xC];
    V4_003B3228 vel;
    u8 padD0[0x28];
    f32 fF8;
} __attribute__((aligned(16))) GuiseTalkerCuboid;

typedef struct GuiseTalkerVars {
    u8 pad0[0x3E];
    u8 b3E;
    u8 pad3F[0x20];
    u8 b5F;
    u8 pad60[0x1C0];
    V4_003B3228 v220;
    GuiseTalkerCuboid *m230;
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
    GuiseTalkerCuboid *m47C;
    s32 w480;
    s32 w484;
    u8 pad488[8];
    s32 w490;
    s32 w494;
    s32 w498;
    s32 w49C;
    s32 w4A0;
    s32 w4A4;
    s32 w4A8;
    s32 w4AC;
    s32 w4B0;
    s32 w4B4;
    s32 w4B8;
    s32 w4BC;
    s32 w4C0[8];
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
    s32 w4[16];
    s32 w44[16];
    s32 w84[16];
    s32 wC4;
    s32 wC8[16];
    s32 w108[16];
    s32 w148[16];
} GuiseTalkPhrase;
typedef struct { s32 v[16]; } GuiseTalkNoteArray;

typedef struct { u8 pad0[0x30]; V4_003B3228 v30; u8 pad40[0x40]; } R_003B3228;

typedef struct {
    u8 pad0[0x80];
    f32 x80;
    f32 y84;
    u8 pad88[0xEC];
    f32 f174;
    u8 pad178[0xA90];
    s32 wC08;
    u8 padC0C[0x19B4];
    GuiseTalkerCuboid *m25C0;
    s32 w25C4;
    u8 pad25C8[0x240];
    GuiseTalkerCuboid *m2808;
} GuiseTalkerHeroView;
extern GuiseTalkerHeroView hero_us;
extern V4_003B3228 hero_position_us;
typedef struct { u8 pad0[0x2AC]; u16 h2AC; u8 pad2AE[6]; s32 w2B4; } GuiseTalkerHelpSlots;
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
extern u8 *hero_pad_us;
extern GuiseTalkerCuboid *hero_moby;
extern s32 D_L22_001D6694_003B1A48;
extern u8 *D_L22_001DFD9C_003B1A48;
extern R_003B3228 *D_L22_001DFE80_003B1A48;
extern s32 D_L22_001E1FB8_003B1A48;
extern s32 D_L22_001E2080_003B1A48;
extern s32 D_L22_001E2084_003B1A48;
extern f32 D_L22_001E0F24_003B1A48;
extern s32 D_L22_001E0F20_003B1A48;

extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern s32 func_00388398(s32 *);
extern f32 func_00388800(void *, void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern void func_0039FE80(s32, s32, GuiseTalkerCuboid *);
extern void func_003BD9A0(GuiseTalkerCuboid *, s32, void *);
extern void func_003BE4F0(GuiseTalkerCuboid *, s32, s32, s32);
extern f32 func_003BE7F0(f32, void *, s32, s32);
extern void func_003BEB58(f32, void *, void *, void *);
extern void func_003BEC60(void *, f32, f32, f32, f32, void *);
extern void death_list_add(GuiseTalkerCuboid *, s32, void *);
extern void func_L03_00502C58_003B1A48(GuiseTalkerCuboid *);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void draw_callback2_add(void *, GuiseTalkerCuboid *);
extern f32 dist2_xy(void *, void *);
extern void help_show(s32, s32);
extern void func_L01_00418028(void);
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
extern void guise_talk_gui_update(GuiseTalkerCuboid *);
extern void guise_talk_gui_draw(GuiseTalkerCuboid *);
extern void help_box_set_y_offset(s32, s32);
extern void func_L01_004FC518_003B1A48(s32, s32);


void guise_talker_update(GuiseTalkerCuboid *m) {
    GuiseTalkerVars *p = m->pv;
    V4_003B3228 vv[7];
    s32 n;

    if (guise_talker_common_update((u8 *)m) != 0) {
        func_L03_00502C58_003B1A48(m);
        return;
    }
    if (level_current_us == 0x16 && p->w538 == 0) {
        moby_class_change(m, 0x1BA0, 0x1A4E);
        p->w538 = 1;
    }
    if (p->w460 == 0 && p->h234 == 1) {
        GuiseTalkerCuboid *o = hero_moby;
        if (o != 0 && (o->hAA == 0x173B || o->hAA == 0x1A4E)) {
            p->h234 = 0;
        }
    }
    switch (m->b95) {
    case 0:
        if (moby_is_triggered(D_L22_001DFD9C_003B1A48 + (p->w470 << 8)) != 0) {
            moby_set_state(m, 4, 1);
            if (m->anim2 != 0) {
                func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
            }
        }
        break;
    case 1:
        if (moby_substate_entered(m) != 0 && p->w458 == 0) {
            p->w458 = func_0037E208(0, 20);
        }
        if (p->h234 == 1 && func_00388398(&p->w458) != 0 && level_current_us != 0x16) {
            if (m->anim2 != 4) {
                func_003BE4F0(m, 4, func_0037E1D8(m->cls->p58->b10), 10);
            }
            moby_set_state(m, 8, 3);
            if (p->w474 != -1) {
                moby_set_state(m, 5, -1);
            }
        } else if (p->w45C != 0 && func_00388398(&p->w458) != 0) {
            moby_set_state(m, m->state, 2);
            p->w45C = 0;
            if (p->w450 < 0x12C) {
                p->w450 = func_0037E208(0x1E0, 0x258);
            }
        }
        {
            s32 ok = 1;
            if (p->w534 != -1 && level_current_us == 0x16) {
                if (*(s32 *)(*(u8 **)(D_L22_001DFD9C_003B1A48 + (p->w534 << 8) + 0x68) + 0x130) != 0) {
                    ok = 0;
                }
            }
            if (guise_talker_can_start(m, p->m230) != 0 && ok) {
                if (level_current_us == 0x16) {
                    func_L01_00418028();
                }
                moby_set_state(m, 0x12, 5);
            }
        }
        break;
    case 2:
        if (p->h234 == 1) {
            if (m->anim2 != 4) {
                func_003BE4F0(m, 4, func_0037E1D8(m->cls->p58->b10), 10);
            }
            moby_set_state(m, 8, 3);
        } else if (p->w450 == 0) {
            moby_set_state(m, m->state, 1);
        }
        if (guise_talker_can_start(m, p->m230) != 0) {
            if (level_current_us == 0x16) {
                func_L01_00418028();
            }
            moby_set_state(m, 0x12, 5);
        }
        break;
    case 3:
        if (p->h234 != 1 && moby_substate_entered(m) == 0) {
            moby_set_state(m, 0x10, 2);
            if (m->anim2 != 1) {
                func_003BE4F0(m, 1, 0, 10);
            }
            p->w450 = func_0037E208(0x30C, 0x384);
        }
        break;
    case 4:
        {
            s32 r = enemy_knockback_update(m, (u8 *)p + 0x160);
            if (r & 1) {
                func_L02_003A30F0_003B1A48(m);
                death_list_add(m, 0, func_L03_00502C58_003B1A48);
                return;
            }
            if (r & 2) {
                if (p->h234 == 1) {
                    moby_set_state(m, 8, 3);
                } else {
                    moby_set_state(m, 7, 2);
                    p->w450 = func_0037E208(0x244, 0x258);
                }
            }
        }
        break;
    case 5:
            {
            if (p->h234 == 1 || hero_us.m25C0 == 0
                || (hero_us.m25C0->hAA != 0x173B && hero_us.m25C0->hAA != 0x1A4E)
                || (hero_us.w25C4 == 0x52 && m->state >= 0x15)) {
                moby_set_state(m, 0x1D, -1);
            }
        }
        p->w39C = p->w388;
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        break;
    }
    switch (m->state) {
    case 4:
        if (moby_state_entered(m) != 0) {
            if (m->prev == 0x1D) {
                if (m->anim2 != 2) {
                    func_003BE4F0(m, 2, 0, 10);
                }
            } else if (m->anim2 != 0) {
                func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
            }
        }
        walker_step_in_place_yaw(m->fF8, m);
        if (m->anim == m->anim2 && (m->b60 & 2)) {
                {
                if (p->m230 != 0 && (hero_us.m25C0 == 0
                    || (hero_us.m25C0->hAA != 0x173B && hero_us.m25C0->hAA != 0x1A4E))) {
                    s32 x;
                    func_0037E1D8(2);
                    x = func_0037E1D8(2) ? 1 : 2;
                    func_003BE4F0(m, x, 0, func_0037E208(6, 12));
                } else if (m->anim2 != 0) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
                }
            }
        }
        break;
    case 2:
        if (moby_substate_entered(m) != 0) {
            p->f4E8 = m->pos.z;
        }
        if (m->anim == 5) {
            f32 t = moby_anim_frame_number(m);
            if (t > 2.0f && t < 10.0f) {
                func_00388830(&vv[2], &m->vel, 0.0f);
                vec_add_ba(&vv[0], &m->pos, &vv[2]);
            }
            if (t > 2.0f) {
                func_003BEC60(&vv[0].z, p->f4E8 + 1.2f, 0.112500004f, 0.1875f, 0.075f, &p->w440);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->pos);
                walker_move_by(m, &vv[1]);
                walker_turn_towards(func_00388A28(p->v220.x - m->pos.x, p->v220.y - m->pos.y), m);
            }
        }
        if (m->b60 & 2) {
            p->w440 = 0;
            moby_set_state(m, 3, -1);
            if (m->anim2 != 8) {
                func_003BE4F0(m, 8, 0, 0);
            }
        }
        break;
    case 3:
        {
            f32 t = moby_anim_frame_number(m);
            if (t < 22.0f) {
                func_00388830(&vv[2], &m->vel, 0.0f);
                vec_add_ba(&vv[0], &m->pos, &vv[2]);
            }
            if (t < 15.0f) {
                walker_turn_towards(func_00388A28(p->v220.x - m->pos.x, p->v220.y - m->pos.y), m);
                func_003BEC60(&vv[0].z, func_003BE7F0(0.5f, &m->pos, 0, 0), 0.060000002f, 0.50000006f, 0.060000002f, &p->w440);
            }
            if (t < 22.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->pos);
                walker_move_by(m, &vv[1]);
            }
            if (m->b60 & 2) {
                p->w440 = 0;
                moby_set_state(m, 8, -1);
                if (m->anim2 != 4) {
                    func_003BE4F0(m, 4, func_0037E1D8(m->cls->p58->b10), 8);
                }
            }
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            walker_set_params(0.002222222276f, 0.04166666791f, 0.00698131742f, 0.209439531f, m);
        }
        walker_set_params(0.002222222276f, 0.04166666791f, 0.00698131742f, 0.209439531f, m);
        if (walker_follow_path_by_index(m, p->w474) != 0 || func_00388800(&m->pos, &p->v220) < 6.0f) {
            moby_set_state(m, 8, -1);
        }
        break;
    case 8:
        {
            V4_003B3228 *tgt;
            if (moby_state_entered(m) != 0) {
                walker_set_params(0.002222222276f, 0.04166666791f, 0.00698131742f, 0.209439531f, m);
            }
            tgt = &p->v220;
            walker_step_weaving(p->f448, m, tgt);
            if (func_00388800(&m->pos, tgt) < 1.85f) {
                if (func_00389468(m->fF8, func_00388A28(p->v220.x - m->pos.x, p->v220.y - m->pos.y)) < 0.34906584f) {
                    moby_set_state(m, 0xA, -1);
                    if (m->anim2 != 5) {
                        func_003BE4F0(m, 5, 1, 4);
                    }
                }
            }
        }
        break;
    case 10:
        if (moby_substate_entered(m) != 0) {
            p->f4E8 = m->pos.z;
        }
        if (m->anim == 5) {
            f32 t = moby_anim_frame_number(m);
            if (t > 2.0f && t < 10.0f) {
                func_00388830(&vv[2], &m->vel, 0.09375f);
                vec_add_ba(&vv[0], &m->pos, &vv[2]);
            }
            if (t > 5.0f) {
                vv[2] = m->pos;
                if (p->b5F != 0) {
                    ball_damage_pushed_at_joint(0.5f, 1.0f, 0.75f, m, 1, 0x10000, 0, 1, 0);
                } else {
                    ball_damage_pushed_at_joint(0.5f, 1.0f, 0.75f, m, 1, 1, 0, 1, 0);
                }
                func_003BEC60(&vv[0].z, p->f4E8 + 0.6f, 0.112500004f, 0.1875f, 0.075f, &p->w440);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->pos);
                walker_move_by(m, &vv[1]);
            } else {
                walker_step_in_place_yaw(m->fF8, m);
            }
        } else {
            walker_step_in_place_yaw(m->fF8, m);
        }
        if (m->b60 & 2) {
            p->w440 = 0;
                {
                if (hero_us.m2808 == m) {
                    moby_set_state(m, 0xC, -1);
                    if (m->anim2 != 6) {
                        func_003BE4F0(m, 6, 0, 0);
                    }
                } else {
                    moby_set_state(m, 0xB, -1);
                    if (m->anim2 != 8) {
                        func_003BE4F0(m, 8, 0, 0);
                    }
                }
            }
        }
        break;
    case 11:
        {
            f32 t;
            if (moby_state_entered(m) != 0) {
                p->f444 = 0.083333336f;
            }
            t = moby_anim_frame_number(m);
            if (t > 15.0f) {
                p->f444 -= 0.004f;
            }
            if (t < 22.0f) {
                func_00388830(&vv[2], &m->vel, p->f444);
                vec_add_ba(&vv[0], &m->pos, &vv[2]);
            }
            if (t < 15.0f) {
                func_003BEC60(&vv[0].z, func_003BE7F0(0.5f, &m->pos, 0, 0), 0.060000002f, 0.50000006f, 0.060000002f, &p->w440);
            }
            if (t < 22.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->pos);
                walker_move_by(m, &vv[1]);
            } else {
                walker_step_in_place_yaw(m->fF8, m);
            }
            if (m->b60 & 2) {
                p->w440 = 0;
                moby_set_state(m, 0xD, -1);
                if (m->anim2 != 1) {
                    func_003BE4F0(m, 1, 8, 8);
                }
            }
        }
        break;
    case 12:
        {
            f32 t = moby_anim_frame_number(m);
            if (t < 7.0f) {
                func_00388830(&vv[2], &m->vel, 0.0f);
                vec_add_ba(&vv[0], &m->pos, &vv[2]);
            }
            if (t < 7.0f) {
                func_003BEC60(&vv[0].z, func_003BE7F0(0.5f, &m->pos, 0, 0), 0.028571429f, 0.12857144f, 0.057142857f, &p->w440);
            }
            if (t < 7.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->pos);
                walker_move_by(m, &vv[1]);
            } else {
                walker_step_in_place_yaw(m->fF8, m);
            }
            if (anim_frame_reached_us(10.0f, m) != 0) {
                p->w440 = 0;
                moby_set_state(m, 0xE, -1);
                if (m->anim2 != 7) {
                    func_003BE4F0(m, 7, 1, 4);
                }
            }
        }
        break;
    case 14:
        if (moby_state_entered(m) != 0) {
            p->f4E8 = m->pos.z;
        }
        if (m->anim == 7) {
            f32 t = moby_anim_frame_number(m);
            if (t > 2.0f) {
                if (t < 18.0f) {
                    func_00388830(&vv[2], &m->vel, -0.084375f);
                    vec_add_ba(&vv[0], &m->pos, &vv[2]);
                }
            }
            if (t > 2.0f && t < 12.0f) {
                func_003BEC60(&vv[0].z, p->f4E8 + 1.0f, 0.1f, 0.2f, 0.1f, &p->w440);
            }
            if (t == 12.0f) {
                p->w440 = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                func_003BEC60(&vv[0].z, func_003BE7F0(0.5f, &m->pos, 0, 0), 0.027777778f, 0.33333334f, 0.25f, &p->w440);
            }
            if (t > 2.0f && t < 18.0f) {
                vec_sub_ab(&vv[1], &vv[0], &m->pos);
                walker_move_by(m, &vv[1]);
            } else {
                walker_step_in_place_yaw(m->fF8, m);
            }
            if (m->b60 & 2) {
                if (func_0037E1D8(10) == 0) {
                    if (m->anim2 != 0xD) {
                        func_003BE4F0(m, 0xD, 0, 8);
                    }
                    moby_set_state(m, 0xF, -1);
                } else {
                    moby_set_state(m, 8, -1);
                    if (m->anim2 != 4) {
                        func_003BE4F0(m, 4, 0, 6);
                    }
                }
            }
        }
        break;
    case 15:
        walker_step_in_place_yaw(m->fF8, m);
        if (m->b60 & 2) {
            moby_set_state(m, 8, -1);
            if (m->anim2 != 4) {
                func_003BE4F0(m, 4, func_0037E1D8(m->cls->p58->b10), 6);
            }
        }
        break;
    case 13:
        if (moby_state_entered(m) != 0) {
            p->w458 = 0;
        }
        walker_step_in_place_yaw(m->fF8, m);
        if (m->anim == 1) {
            f32 f;
            func_003BD9A0(m, 0, &vv[3]);
            f = func_00388A28(vv[5].x, vv[5].y);
            if (func_00389468(f, func_00388A28(p->v220.x - m->pos.x, p->v220.y - m->pos.y)) < 0.43633232f) {
                p->w458 = m->h96 + 5;
            }
                {
                if ((p->w458 != 0 && m->h96 == p->w458) || hero_us.f174 > 0.03333333507f) {
                    if (m->anim2 != 4) {
                        func_003BE4F0(m, 4, func_0037E1D8(m->cls->p58->b10), 6);
                    }
                    moby_set_state(m, 8, -1);
                }
            }
        }
        if (m->b60 & 2) {
            if (m->anim2 != 2) {
                func_003BE4F0(m, 2, 0, 6);
            }
            moby_set_state(m, 0x10, -1);
        }
    case 16:
        if (moby_state_entered(m) != 0) {
            p->w458 = 0;
        }
        walker_step_in_place_yaw(m->fF8, m);
        if (m->anim == 2) {
            f32 f;
            func_003BD9A0(m, 0, &vv[0]);
            f = func_00388A28(vv[2].x, vv[2].y);
            if (func_00389468(f, func_00388A28(p->v220.x - m->pos.x, p->v220.y - m->pos.y)) < 0.43633232f) {
                p->w458 = m->h96 + 5;
            }
                {
                if (p->h234 == 1 && ((p->w458 != 0 && m->h96 == p->w458) || hero_us.f174 > 0.03333333507f)) {
                    if (m->anim2 != 4) {
                        func_003BE4F0(m, 4, func_0037E1D8(m->cls->p58->b10), 6);
                    }
                    moby_set_state(m, 8, -1);
                }
            }
        }
        if (m->b60 & 2) {
            if (m->anim2 != 0) {
                func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 8);
            }
            moby_set_state(m, 4, -1);
        }
        break;
    case 18:
        {
            f32 f;
            if (moby_state_entered(m) != 0) {
                p->w454 = func_0037E208(0x1E, 0x32);
            }
            f = func_00388A28(p->m230->pos.x - m->pos.x, p->m230->pos.y - m->pos.y);
            walker_step_in_place_yaw(func_00388A28(p->m230->pos.x - m->pos.x, p->m230->pos.y - m->pos.y), m);
            if (func_00389468(f, m->fF8 > 0.08726646f ? 1.0f : 0.0f) != 0.0f) {
                if (m->anim2 != 3) {
                    func_003BE4F0(m, 3, func_0037E1D8(m->cls->p54->b10), 10);
                }
            } else if (m->anim2 != 0) {
                func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
            }
            if (func_00388398(&p->w454) != 0) {
                moby_set_state(m, 0x13, -1);
            }
        }
        break;
    case 19:
        if (moby_state_entered(m) != 0) {
            if (m->anim2 != 0x17) {
                func_003BE4F0(m, 0x17, 0, 10);
            }
            m->f48 = func_0037E250(0.8f, 1.2f);
        }
        walker_step_in_place_yaw(func_00388A28(p->m230->pos.x - m->pos.x, p->m230->pos.y - m->pos.y), m);
        if (p->w4C0[0] > 0 && p->w4A0 == 0) {
            if (m->anim2 == 0x17 && m->anim == m->anim2 && (m->b60 & 2)) {
                func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 8);
                guise_talk_set_active(m, 1);
                moby_set_state(m, 0x14, -1);
            }
        } else if (m->anim2 == 0x17 && m->anim == m->anim2 && (m->b60 & 2)) {
            func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 8);
            moby_set_state(m, 4, 1);
        }
        break;
    case 20:
        {
            s32 cnt;
            u32 v;
            vv[0] = D_L22_001DFE80_003B1A48[p->w4B4].v30;
            cnt = 1;
            vv[1] = D_L22_001DFE80_003B1A48[p->w4B8].v30;
            if ((help_slots_us.w2B4 & (cnt << level_current_us)) == 0) {
                help_show(0xB96, 0x39);
            }
            {
                f32 off = D_L22_001E0F24_003B1A48 * -80.0f + 0.5f;
                f32 z = 0.0f;
                if (D_L22_001E0F20_003B1A48 != 0) {
                    off = off + z;
                } else {
                    off = off + z;
                }
                help_box_set_y_offset(off, 1);
            }
            if (moby_state_entered(m) != 0) {
                p->w4AC = 0;
                p->w4A4 = 0;
                break;
            }
            cnt = 0;
            if (m->anim2 == 0x17) {
                if (m->anim == m->anim2 && (m->b60 & 2)) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 8);
                }
            } else if (dist2_xy(&vv[0], &m->pos) < 0.1f) {
                R_003B3228 *r = D_L22_001DFE80_003B1A48;
                f32 f;
                vv[2] = r[p->w4B4].v30;
                vv[3] = r[p->w4B8].v30;
                vv[4] = r[p->w4BC].v30;
                f = func_00388A28(vv[3].x - vv[2].x, vv[3].y - vv[2].y);
                f = angle_lerp(f, func_00388A28(vv[4].x - vv[2].x, vv[4].y - vv[2].y), 0.25f);
                if (m->anim2 != 0) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 8);
                }
                walker_step_in_place_yaw(f, m);
                cnt = 1;
            } else {
                if (m->anim2 != 3) {
                    func_003BE4F0(m, 3, func_0037E1D8(m->cls->p54->b10), 8);
                }
                walker_step_facing_point(m, &vv[0]);
            }
                {
                if (hero_us.w25C4 == 0x58) {
                    cnt++;
                } else if (hero_move_to_status() == 2) {
                    func_L01_004FC518_003B1A48(0x58, 1);
                }
            }
            v = *(u32 *)(hero_pad_us + 0x1A0);
            if (v & 0x10) {
                help_slots_us.h2AC = 0xFFFF;
                func_L01_00418028();
                moby_set_state(m, 0x1D, -1);
            } else if ((v & 0x40) && cnt >= 2) {
                help_slots_us.h2AC = 0xFFFF;
                func_L01_00418028();
                p->w498 = 0;
                moby_set_state(m, 0x15, -1);
            }
        }
        break;
    case 21:
        {
            GuiseTalkPhrase *s = &D_L22_002BA430_003B1A48[p->w4C0[p->w498]];
            if (moby_state_entered(m) != 0) {
                vv[0] = D_L22_001DFE80_003B1A48[p->w4BC].v30;
                vv[3] = m->pos;
                vv[4] = hero_position_us;
                func_003BEB58(0.75f, &vv[2], &vv[3], &vv[4]);
                vv[2].z += 0.25f;
                qzero(&vv[1]);
                vv[1].y = -func_00388A28(func_00388800(&vv[0], &vv[2]), vv[2].z - vv[0].z);
                vv[1].z = func_00388A28(vv[2].x - vv[0].x, vv[2].y - vv[0].y);
                camera_scripted_set_position(0, &vv[0]);
                camera_scripted_set_angles(0, &vv[1]);
                p->w490 = 0;
                p->w49C = -120;
                p->w484 = 1;
                D_L22_001E2084_003B1A48 = -1;
                D_L22_001E1FB8_003B1A48 = -1;
                D_L22_001E2080_003B1A48 = -1;
                guise_talk_gui_update(m);
            }
            if (++p->w49C >= -30) {
                s32 r = guise_talk_read_button_us(m, p->m230);
                s32 nw = r;
                s32 k;
                if (r >= 0 && D_L22_001E2080_003B1A48 <= 0 && D_L22_001E1FB8_003B1A48 >= 0) {
                    if (p->w49C < D_L22_001E2000_003B1A48[D_L22_001E1FB8_003B1A48] + 10) {
                        s32 t = D_L22_001E2080_003B1A48;
                        nw = t;
                    }
                }
                if (nw != D_L22_001E2080_003B1A48) {
                    if (nw > 0) {
                        s32 i = D_L22_001E1FB8_003B1A48 + 1;
                        p->w480 = 1;
                        D_L22_001E1FC0_003B1A48[i] = p->w49C;
                        D_L22_001E2000_003B1A48[i] = p->w49C;
                        D_L22_001E2040_003B1A48[i] = nw;
                        D_L22_001E1FB8_003B1A48 = i;
                        if (s->w84[i] == 0) {
                            if (nw == s->w4[i]) {
                                func_0039FE80(D_L22_001DE568_003B1A48[nw - 1], 0, m);
                            }
                        }
                    } else if (s->w84[D_L22_001E1FB8_003B1A48] > 0) {
                        if (D_L22_001E2080_003B1A48 > 0) {
                            func_0039FE80(D_L22_001DE568_003B1A48[D_L22_001E2080_003B1A48 - 1], 0, m);
                        }
                    }
                    D_L22_001E2080_003B1A48 = nw;
                } else if (nw > 0 && s->w84[D_L22_001E1FB8_003B1A48] != 0) {
                    D_L22_001E2000_003B1A48[D_L22_001E1FB8_003B1A48] = p->w49C;
                }
                k = 0;
                if (s->w4[0] > 0) {
                    do {
                        if (D_L22_001E1FB8_003B1A48 < k) {
                            D_L22_001E2084_003B1A48 = (s->w44[k] < p->w49C - 10) ? k : D_L22_001E2084_003B1A48;
                        } else {
                            s32 c0 = D_L22_001E1FC0_003B1A48[k];
                            s32 t2 = D_L22_001E2000_003B1A48[k];
                            GuiseTalkNoteArray *w = (GuiseTalkNoteArray *)s->w44;
                            if (c0 + 10 < *(s32 *)((u8 *)s + 0x44 + k * 4)) {
                                D_L22_001E2084_003B1A48 = k;
                            }
                            if (t2 != p->w49C) {
                                if (t2 + 10 < s->w44[k] + s->w84[k]) {
                                    D_L22_001E2084_003B1A48 = k;
                                }
                            }
                            if (D_L22_001E2000_003B1A48[k] - 10 > w->v[k] + *(s32 *)((u8 *)s + 0x84 + k * 4)) {
                                D_L22_001E2084_003B1A48 = k;
                            }
                            if (D_L22_001E2040_003B1A48[k] != s->w4[k]) {
                                D_L22_001E2084_003B1A48 = k;
                            }
                        }
                        k++;
                    } while (s->w4[k] > 0);
                }
                if (D_L22_001E2084_003B1A48 >= 0) {
                    func_0039FE80(0x24, 0, m);
                    moby_set_state(m, 0x17, -1);
                } else if (D_L22_001E2080_003B1A48 == 0 && D_L22_001E1FB8_003B1A48 + 1 >= k) {
                    moby_set_state(m, 0x16, -1);
                }
            }
        }
        break;
    case 22:
        {
            GuiseTalkPhrase *s = &D_L22_002BA430_003B1A48[p->w4C0[p->w498]];
            u8 *v;
            if (moby_state_entered(m) != 0) {
                if (m->anim2 != 0) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
                }
                p->w4B0 = func_0037E1D8(2) + 1;
                p->w4AC = s->w0;
                guise_talk_gui_update(m);
            }
            if (m->h96 == 0x3C) {
                guise_talk_gui_update(m);
                if (p->w4B0 > 0) {
                    hero_anim_set(12.0f, func_0037E1D8(8) + 6, 0);
                    p->w4B0--;
                    m->h96 = func_0037E208(0, 0x1E);
                } else {
                    hero_anim_set(12.0f, 1, 0);
                }
            }
            v = hero_pad_us;
            p->w49C++;
            if ((*(u32 *)(v + 0x1A0) & 0x40) && !(*(u32 *)(v + 0x1AC) & 0x40)) {
                moby_set_state(m, 0x18, -1);
            }
        }
        break;
    case 25:
        {
            GuiseTalkPhrase *s = &D_L22_002BA430_003B1A48[p->w4C0[p->w498]];
            u8 *v;
            if (moby_state_entered(m) != 0) {
                hero_anim_set(12.0f, 1, 0);
                if (m->anim2 != 0) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
                }
                p->w4AC = s->wC4;
                guise_talk_gui_update(m);
            }
            v = hero_pad_us;
            if ((*(u32 *)(v + 0x1A0) & 0x40) && !(*(u32 *)(v + 0x1AC) & 0x40)) {
                moby_set_state(m, 0x1C, -1);
            }
        }
        break;
    case 23:
        {
            u8 *v;
            if (moby_state_entered(m) != 0) {
                p->w4B0 = func_0037E1D8(2) + 1;
                hero_anim_set(12.0f, func_0037E208(0, 3) + 0xE, 0);
                if (m->anim2 != 0) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
                }
                p->w4AC = func_0037E208(0, 8) + 0xA28;
                guise_talk_gui_update(m);
            } else {
                                if (((hero_us.wC08 & 2) && hero_us.m25C0->anim2 != 0) || ((m->b60 & 2) && m->anim2 != 0)) {
                    if (p->w4B0 >= 2) {
                        hero_anim_set(12.0f, func_0037E208(0, 3) + 0xE, 0);
                        p->w4B0--;
                    } else if (p->w4B0 == 1) {
                        hero_anim_set(12.0f, 1, 0);
                        if (m->anim2 != func_0037E208(0x13, 0x16)) {
                            func_003BE4F0(m, func_0037E208(0x13, 0x16), 0, 10);
                        }
                        p->w4B0--;
                    } else {
                        hero_anim_set(12.0f, 1, 0);
                        if (m->anim2 != 0) {
                            func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
                        }
                    }
                }
            }
            v = hero_pad_us;
            if ((*(u32 *)(v + 0x1A0) & 0x40) && !(*(u32 *)(v + 0x1AC) & 0x40)) {
                moby_set_state(m, 0x1A, -1);
            }
        }
        break;
    case 26:
        {
            u8 *v;
            if (moby_state_entered(m) != 0) {
                hero_anim_set(10.0f, 1, 0);
                if (m->anim2 != 0) {
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
                }
                p->w4AC = 0x15F3;
                guise_talk_gui_update(m);
                if ((p->w4A4 + 1) % 5 == 0 && p->w4C0[p->w498] < 4 && D_L22_002E79B0_003B1A48[0] == 0
                    && D_L22_002E79B0_003B1A48[9] == -1 && sound_stream_state_us[0x1B] == 0 && sound_stream_state_us[9] == D_L22_002E79B0_003B1A48[9]
                    && sound_stream_state_us[0x25] == 0) {
                    D_L22_002E79B0_003B1A48[9] = 0xB96;
                    D_L22_002E79B0_003B1A48[10] = 0x39;
                }
            }
            if ((*(u32 *)(hero_pad_us + 0x1A0) & 0x40) && !(*(u32 *)(hero_pad_us + 0x1AC) & 0x40)) {
                moby_set_state(m, 0x1B, -1);
            } else if ((*(u32 *)(hero_pad_us + 0x1A0) & 0x10) && !(*(u32 *)(hero_pad_us + 0x1AC) & 0x10)) {
                moby_set_state(m, 0x1D, -1);
            }
        }
        break;
    case 24:
        {
            GuiseTalkPhrase *s = &D_L22_002BA430_003B1A48[p->w4C0[p->w498]];
            s32 k;
            s32 t;
            s32 x;
            if (moby_state_entered(m) != 0) {
                hero_anim_set(12.0f, 1, 0);
                p->w4AC = s->wC4;
                vv[0] = D_L22_001DFE80_003B1A48[p->w4BC].v30;
                vv[3] = m->pos;
                vv[4] = hero_position_us;
                func_003BEB58(0.25f, &vv[2], &vv[3], &vv[4]);
                vv[2].z += 0.25f;
                qzero(&vv[1]);
                vv[1].y = -func_00388A28(func_00388800(&vv[0], &vv[2]), vv[2].z - vv[0].z);
                vv[1].z = func_00388A28(vv[2].x - vv[0].x, vv[2].y - vv[0].y);
                camera_scripted_set_position(0, &vv[0]);
                camera_scripted_set_angles(0, &vv[1]);
                p->w494 = 0;
                p->w49C = 0;
                guise_talk_gui_update(m);
            }
            k = 0;
            n = p->w49C + 1;
            p->w49C = n;
            {
                s32 dur = s->w148[p->w494];
                s32 val;
                s32 end;
                t = s->w108[p->w494];
                val = s->wC8[p->w494];
                end = t + dur;
                if (t <= n && n <= end) {
                    k = val;
                } else if (end < n) {
                    p->w494++;
                }
            }
            x = 0;
            if (k) {
                x = k + 10;
            }
            if (m->anim2 != x) {
                func_003BE4F0(m, x, 0, 0xC);
            }
            if (m->h96 >= 0x79 && (*(u32 *)(hero_pad_us + 0x1A0) & 0x40)) {
                moby_set_state(m, 0x1C, -1);
            }
        }
        break;
    case 27:
        if (moby_state_entered(m) != 0) {
            p->w4A4++;
            hero_anim_set(20.0f, 1, 0);
            guise_talk_gui_update(m);
        }
        if (p->w468 == 0 && p->w4A4 >= 5) {
            moby_set_state(m, 0x1D, -1);
        } else {
            moby_set_state(m, 0x15, -1);
        }
        break;
    case 28:
        if (moby_state_entered(m) != 0 && m->anim2 != 0) {
            func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 10);
        }
        hero_anim_set(20.0f, 1, 0);
        guise_talk_gui_update(m);
        p->w4A4 = 0;
        if (++p->w498 < 8 && p->w4C0[p->w498] > 0) {
            moby_set_state(m, 0x15, -1);
        } else {
            p->w4A0++;
            if (m->hB2 & 1) {
                u8 *q = &moby_kill_counts_us[((s16)m->hB2 >> 1) + (level_current_us << 10)];
                if (((*q >> 4) & 7) != 7) {
                    *q += 0x10;
                }
            } else {
                u8 *q = &moby_kill_counts_us[((s16)m->hB2 >> 1) + (level_current_us << 10)];
                if ((*q & 7) != 7) {
                    *q += 1;
                }
            }
            if (level_current_us == 0x16) {
                if (m->hB2 & 1) {
                    u8 *q = &moby_kill_counts_us[((s16)m->hB2 >> 1) + (level_current_us << 10)];
                    if (((*q >> 4) & 7) != 7) {
                        *q += 0x10;
                    }
                } else {
                    u8 *q = &moby_kill_counts_us[((s16)m->hB2 >> 1) + (level_current_us << 10)];
                    if ((*q & 7) != 7) {
                        *q += 1;
                    }
                }
            }
            p->b3E = 1;
            if (p->w4A8 >= 0) {
                moby_set_triggered(D_L22_001DFD9C_003B1A48 + (p->w4A8 << 8), 1);
            }
            moby_set_state(m, 0x1D, -1);
        }
        break;
    case 29:
        guise_talk_set_active(m, 0);
        break;
    case 6:
        if (moby_state_entered(m) != 0 && m->anim2 != 0) {
            func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 6);
        }
        if (fabs_asm(p->f528 - m->fF8) < 0.08726646f) {
            GuiseTalkPhrase *s = &D_L22_002BA430_003B1A48[p->w498];
            s32 k = 0;
            s32 t;
            s32 x;
            s32 fl;
            s32 st;
            n = p->w49C + 1;
            p->w49C = n;
            {
                s32 dur = s->w84[p->w494];
                s32 val;
                s32 end;
                t = s->w44[p->w494];
                val = s->w4[p->w494];
                end = t + dur;
                if (t <= n && n <= end) {
                    k = val;
                } else if (end < n) {
                    p->w494++;
                }
            }
            if (!(1 < (u32)(D_L22_001D6694_003B1A48 - 1))) {
                k = 0;
            }
            x = 0;
            if (k) {
                x = k + 10;
            }
            st = hero_us.w25C4;
            fl = 0;
            if (st != 0x58) {
                if (st != 0x74) {
                    fl = 1;
                }
            }
            if (m->anim2 != x) {
                moby_anim_blend_flags(m, x, 0, 0xC, fl ? 0 : 0x10);
            }
            if (s->w4[p->w494] < 0 || (p->m47C != 0 && p->m47C->b95 != 1)) {
                moby_set_state(m, 4, -1);
            }
        } else {
            walker_turn_towards(p->f528, m);
        }
        break;
    case 30:
        if (moby_state_entered(m) != 0 && m->anim2 != 3) {
            func_003BE4F0(m, 3, func_0037E1D8(m->cls->p54->b10), 10);
        }
        if (walker_step_facing_point(m, &p->v510) == 0x80) {
            moby_set_state(m, 0x1F, -1);
        }
        break;
    case 31:
        if (moby_state_entered(m) != 0 && m->anim2 != 3) {
            func_003BE4F0(m, 3, func_0037E1D8(m->cls->p54->b10), 10);
        }
        if (fabs_asm(p->f528 - m->fF8) < 0.08726646f) {
            moby_set_state(m, 0x21, -1);
        } else {
            walker_turn_towards(p->f528, m);
        }
        break;
    case 32:
        if (m->h96 >= 0x1E) {
            moby_set_triggered(m, 1);
            moby_set_state(m, 0x21, -1);
        }
        break;
    case 33:
        if (m->anim2 != 0) {
            func_003BE4F0(m, 0, func_0037E1D8(m->cls->p48->b10), 8);
        }
        walker_step_in_place(m);
        moby_set_state(m, 4, 1);
        break;
    }
    {
        GuiseTalkerHeroView *h = &hero_us;
        f32 f = func_00388A28(D_L22_001DFE80_003B1A48[p->w4B8].v30.x - m->pos.x, D_L22_001DFE80_003B1A48[p->w4B8].v30.y - m->pos.y);
        f32 g = func_00388A28(h->x80 - m->pos.x, h->y84 - m->pos.y);
        if ((u32)(m->b95 - 1) < 2 && p->w4C0[0] > 0 && p->w4A0 == 0 && h->m25C0 != 0
            && ((h->m25C0)->hAA == 0x173B || (h->m25C0)->hAA == 0x1A4E)) {
            if (func_00389468(g, f) < 2.0943952f && func_00388800(&m->pos, &(h->m25C0)->pos) < 5.0f) {
                draw_callback2_add(guise_talker_prompt_icon_draw, m);
            }
        }
        if (m->b95 == 5) {
            guise_talk_gui_draw(m);
        }
        guise_talker_frame_end(m);
    }
}
/* localdecomp:end func_L22_003B1A48 */
