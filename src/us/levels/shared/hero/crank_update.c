#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

extern u8 *mp_player_table_us[8] __attribute__((section(".sdata")));
extern u8 scramble_table_us[];
extern void moby_set_state(void *, s32, s32);
extern void crank_event_send_progress(void *moby, s32 type, s32 val, f32 f);

/* localdecomp:start func_L40_0041B1B8 */
#include "vu0.h"


typedef struct {
    f32 progress;
    f32 unk_04;
    u8 pad8[4];
    s32 unk_0C;
    u8 pad10[4];
    u32 counter;
    f32 turned_angle;
    f32 crank_speed;
    u8 pad20[4];
    f32 fall_speed;
    u8 pad28[0x30 - 0x28];
    f32 turns_needed;
    s32 unk_34;
    u8 pad38[4];
    f32 position_z;
    vu0_v4 dir;
    s32 mp_player_index;
    f32 back_speed;
    f32 unk_58;
    s32 mp_player_index2;
} CrankVars;


extern vu0_v4 coll_line_hit_point_us;
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_xy_us(void *);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec4_transform_us(void *, void *, void *);
extern void matrix_from_angles_us(void *, void *);
extern void divide_vector_xyz(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void game_spring(f32 *, f32, f32, f32, f32, f32 *);
extern void StepAngleTowardTarget(void *, f32, f32, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern s32 moby_make_guber(void *, s32, s32);
extern s32 pickup_contents_event_pending(void *);
extern void crank_event_send_grab_us(void *, s32);
extern void crank_release_player(u8 *, s32);

static inline u32 Dec_0041B9F0(u8 *q) {
    CrankReleasePlayerProtectedValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = scramble_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

#define Out_0041B9F0(g) ({ \
    s16 r_; \
    if ((g)->h != 0 && (g)->h->unk_27B != 0) { \
        r_ = 0; \
        if ((Dec_0041B9F0(&(g)->unk_19E4) ^ 0x31) == 0) { \
            r_++; \
        } \
    } else { \
        r_ = 0; \
    } \
    r_; })

/* Update of a Siege node's capture crank (a wheel the player grips and turns; node_crank_poll
   reads its progress). State 0 snaps it to the ground. State 1 waits and, when a local player
   within 3, facing it, on the button and with no enemy within 4.5 uses it, sends
   crank_event_send_grab. States 3 and 4 (turning one way or the other) walk the player around the
   wheel from the stick, set its walk animation, add the angle turned to the progress (pVar +0x0 =
   angle turned / (turns needed, pVar +0x30, * 2 pi), clamped 0..1) and let go when the player
   moves away, hits the cancel button or the progress is held full too long. State 5 holds it at
   full. The player's own vtable +0x30 is called each frame. @param moby the crank */
void crank_update_us(struct Moby *m) {
    CrankVars *pv = m->pvar;
    CrankPlayer *g;

    if (pv == 0) {
        m->rotation.z = angle_add_us(m->rotation.z, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        return;
    }
    g = 0;
    if (pv->mp_player_index >= 0) {
        g = (CrankPlayer *)mp_player_table_us[pv->mp_player_index];
    }
    if (g != 0) {
        if ((Dec_0041B9F0(&g->unk_19E4) ^ 0x37) != 0) {
            crank_release_player((u8 *)m, 1);
            return;
        }
        if ((u8)Out_0041B9F0(g)) {
            crank_release_player((u8 *)m, 1);
            return;
        }
    }
    if (g != 0 && g->unk_1A14 != 0) {
        s32 a = pv->unk_58 * 10.0f;
        s32 b = pv->progress * 10.0f;
        if ((u32)(m->state - 3) < 2 && a != b) {
            ((void (*)(void *, s32, s32, s32, f32))crank_event_send_progress)(m, 0, 0, 250, pv->progress);
        }
    }
    pv->unk_58 = pv->progress;
    if (g == 0 && pv->mp_player_index >= 0) {
        pv->mp_player_index = -1;
        if ((u32)(m->state - 3) < 2) {
            moby_set_state(m, 1, -1);
        }
    }
    switch (m->state) {
    case 0:
        moby_make_guber(m, -1, 1);
        {
            vu0_v4 a;
            vu0_v4 b;
            a = m->position;
            b = m->position;
            a.z += 0.5f;
            b.z -= 0.5f;
            if (coll_line_us(&a, &b, 0x12, m, 0)) {
                m->position = coll_line_hit_point_us;
                m->position.z -= 0.3f;
            }
        }
        pv->position_z = m->position.z;
        m->position.z = pv->position_z;
        pv->unk_0C = 0;
        pv->unk_04 = pv->progress;
        moby_set_state(m, 1, -1);
        qzero(&pv->dir);
        pv->mp_player_index2 = -1;
        pv->mp_player_index = -1;
        break;
    case 1: {
        s32 i;
        if (m->position.z < pv->position_z) {
            m->position.z = m->position.z + 0.050000004f;
        }
        if (m->position.z > pv->position_z) {
            m->position.z = pv->position_z;
        }
        for (i = 0; i < 8; i++) {
            f32 ang;
            f32 dz;
            f32 dist;
            s32 pressed;
            g = (CrankPlayer *)mp_player_table_us[i];
            if (g == 0 || g->unk_1A14 == 0) {
                continue;
            }
            if ((Dec_0041B9F0(&g->unk_19E4) ^ 0x31) == 0 || g->seat_state != 0) {
                continue;
            }
            if ((Dec_0041B9F0(&g->unk_19E6) ^ 0x14) == 0 || g->unk_251C != 0) {
                continue;
            }
            ang = angle_between_us(g->angle_x, fast_atan2_us(m->position.x - g->pos.x, m->position.y - g->pos.y));
            dz = fabs_asm(g->pos.z - 0.3f - m->position.z);
            pressed = pad_pressed_within(0x80, 12, 0, g->unk_2534);
            dist = vec_distance_xy_us(&m->position, &g->pos);
            if (dist < 3.0f && g->unk_46A == 0) {
                if (ang < DEG_TO_RAD(110.0f) && dz < 0.2f && pv->counter >= 0x5B && g->unk_478 == 10 && g->unk_450 != 0 &&
                    pressed != 0 && m->position.z == pv->position_z) {
                    s32 ok = 1;
                    s32 j;
                    pv->back_speed = 0.0f;
                    for (j = 0; j < 8; j++) {
                        CrankPlayer *o = (CrankPlayer *)mp_player_table_us[j];
                        if (o == 0 || o == g || o->team == g->team) {
                            continue;
                        }
                        if ((Dec_0041B9F0(&o->unk_19E6) ^ 0x14) == 0) {
                            continue;
                        }
                        if (vec_distance_us(&m->position, &o->pos) < 4.5f) {
                            ok = 0;
                            break;
                        }
                    }
                    if (ok) {
                        if (pickup_contents_event_pending(m) == 0) {
                            crank_event_send_grab_us(m, i);
                        }
                        break;
                    }
                } else {
                    if (dist < 3.0f && ang < DEG_TO_RAD(110.0f) && dz < 0.2f) {
                    }
                    if (dist < 3.0f && ang < DEG_TO_RAD(110.0f)) {
                    }
                }
            }
        }
        if (pv->mp_player_index == -1) {
            pv->counter++;
        }
        break;
    }
    case 3: {
        if (g->unk_1A14 == 0) {
            if ((Dec_0041B9F0(&g->unk_19E4) ^ 0x37) != 0) {
                g->vt->fn34(g, 0x37, 1, 0, 1);
            }
        }
        {
            vu0_v4 dir;
            vu0_v4 step;
            f32 mat[16] __attribute__((aligned(16)));
            vu0_v4 fwd;
            vu0_v4 rot;
            f32 sp;
            f32 yaw;
            f32 ang;
            f32 z;
            f32 len;
            f32 d;
            f32 t;
            s32 k;

            g->w->mode_flags |= 0x8000;
            rot = (vu0_v4){0.0f, 0.0f, g->unk_23B8, 0.0f};
            qzero(&dir);
            if (g->unk_1A14 != 0) {
                rot.z = g->h->unk_18;
            }
            yaw = fast_atan2_us(m->position.x - g->pos.x, m->position.y - g->pos.y);
            if ((pad_pressed_within(0x80, 7, 0, g->unk_2534) && g->unk_2F0 >= 0x3D) ||
                vec_distance_xy_us(&m->position, &g->pos) >= 4.0f || (u8)Out_0041B9F0(g)) {
                if (g->unk_1A14 != 0) {
                    crank_release_player((u8 *)m, 1);
                    if (pv->unk_34 != 0 && pv->progress == 1.0f) {
                        moby_set_state(m, 5, -1);
                    } else {
                        moby_set_state(m, 1, -1);
                    }
                    return;
                }
            }
            if (pv->progress != 1.0f) {
                dir.x = -g->unk_110;
                dir.y = -g->unk_114;
            }
            len = vec_length_xy_us(&dir);
            if (1.0f < len) {
                divide_vector_xyz(&dir, &dir, len);
            }
            matrix_from_angles_us(mat, &rot);
            vec4_transform_us(&dir, &dir, mat);
            fwd.x = fast_cos_us(g->w->rotation.z);
            fwd.y = fast_sin_us(g->w->rotation.z);
            fwd.z = 0.0f;
            d = vec3_dot_us(&pv->dir, &dir) - pv->crank_speed;
            if (0.0015277779f < d) {
                d = 0.0015277779f;
            }
            if (d < -0.0015277779f) {
                d = -0.0015277779f;
            }
            pv->dir = dir;
            pv->crank_speed = pv->crank_speed + d;
            if (0.06166667f < pv->crank_speed) {
                pv->crank_speed = 0.06166667f;
            }
            if (pv->crank_speed < 0.0f) {
                pv->crank_speed = 0.0f;
            }
            if (fabs_asm(pv->crank_speed) < 0.00038194447f) {
                pv->crank_speed = 0.0f;
            }
            vec_set_length_us(&step, &fwd, pv->crank_speed);
            if (g->rail_transfer_frames & 2) {
                if (g->w->cur_seq == 0x33) {
                    hero_anim_set_mp(g, 0x2F, 0, 0, 7.0f);
                }
            }
            if (g->w->cur_seq != 0x33 && g->grind_pose == 0) {
                if (g->w->prev_seq == 0x30 && fabs_asm(pv->crank_speed) == 0.0f) {
                    hero_anim_set_mp(g, 0x2F, 0, 0, 14.0f);
                } else if (g->w->prev_seq == 0x2F) {
                    if (0.0f < pv->crank_speed && pv->progress != 1.0f) {
                        hero_anim_set_mp(g, 0x30, 0, 0, 14.0f);
                    }
                } else if (g->w->prev_seq == 0x30 && 0.037000004f < pv->crank_speed) {
                    hero_anim_set_mp(g, 0x31, 0, 0, 14.0f);
                } else if (g->w->prev_seq == 0x31 && pv->crank_speed < 0.024666669f) {
                    hero_anim_set_mp(g, 0x30, 0, 0, 16.0f);
                } else if (pv->progress == 1.0f) {
                    hero_anim_set_mp(g, 0x2F, 0, 0, 14.0f);
                }
            }
            z = g->pos.z;
            vec_add_ba(&g->pos, &g->pos, &step);
            ang = fast_atan2_us(m->position.x - g->pos.x, m->position.y - g->pos.y);
            step.x = fast_cos_us(ang) * -1.05f;
            step.y = fast_sin_us(ang) * -1.05f;
            step.z = 0.0f;
            {
                vu0_v4 tgt;
                vu0_v4 off;
                vec_add_ab(&tgt, &m->position, &step);
                vec_sub_ab(&off, &tgt, &g->pos);
                off.z = 0.0f;
                sp = -vec_length_xy_us(&off);
                game_spring(&sp, 0.0f, 0.015f, 0.3f, 0.116666675f, &pv->back_speed);
                vec_set_length_us(&off, &off, pv->back_speed);
                vec_add_ba(&g->pos, &g->pos, &off);
            }
            g->pos.z = z;
            g->unk_FD0 = angle_add_us(1.5707964f, ang);
            StepAngleTowardTarget(&g->angle_x, g->unk_FD0, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, 0);
            pv->fall_speed = pv->fall_speed + 0.0027222224f;
            g->pos.z = g->pos.z - (pv->fall_speed - 2.0f);
            {
                f32 fl = raycast_down_height_us(&g->pos, 0, 0, 0.5f);
                g->pos.z = g->pos.z - 2.0f;
                if (g->pos.z < fl) {
                    g->pos.z = fl;
                    pv->fall_speed = 0.0f;
                }
            }
            if (g->w->cur_seq != 0x33) {
                t = angle_add_us(-(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME), ang);
                StepAngleTowardTarget(&m->rotation.z, t, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, 0);
                if (DEG_TO_RAD(60.0f) < angle_sub_us(m->rotation.z, t)) {
                    m->rotation.z = angle_sub_us(m->rotation.z, DEG_TO_RAD(60.0f));
                } else if (angle_sub_us(m->rotation.z, t) < -DEG_TO_RAD(60.0f)) {
                    m->rotation.z = angle_add_us(m->rotation.z, DEG_TO_RAD(60.0f));
                }
            }
            pv->turned_angle = pv->turned_angle + angle_between_us(ang, yaw);
            pv->progress = pv->turned_angle / (pv->turns_needed * 6.2831855f);
            if (1.0f < pv->progress) {
                pv->progress = 1.0f;
            }
            if (pv->progress < 0.0f) {
                pv->progress = 0.0f;
            }
            if (g->unk_1A14 == 0) {
                if (pv->progress == 1.0f) {
                    pv->progress = 0.999f;
                } else if (pv->progress == 0.0f) {
                    pv->progress = 0.001f;
                }
            }
            g->vt->fn30(g);
            if (pv->progress == 1.0f) {
                pv->mp_player_index2 = pv->mp_player_index;
                m->state_time++;
                k = 0x78;
                if (pv->unk_34 == 0) {
                    k = 0;
                }
                if ((k + 0x3C) < m->state_time && g->unk_1A14 != 0) {
                    crank_release_player((u8 *)m, 1);
                    if (pv->unk_34 != 0) {
                        moby_set_state(m, 5, -1);
                    } else {
                        moby_set_state(m, 1, -1);
                    }
                }
            }
        }
        break;
    }
    case 4: {
        if (g->unk_1A14 == 0) {
            if ((Dec_0041B9F0(&g->unk_19E4) ^ 0x37) != 0) {
                g->vt->fn34(g, 0x37, 1, 0, 1);
            }
        }
        {
            f32 mat[16] __attribute__((aligned(16)));
            vu0_v4 dir;
            vu0_v4 step;
            vu0_v4 fwd;
            vu0_v4 rot;
            f32 sp;
            f32 yaw;
            f32 ang;
            f32 z;
            f32 len;
            f32 d;
            f32 t;
            s32 k;

            rot = (vu0_v4){0.0f, 0.0f, g->unk_23B8, 0.0f};
            qzero(&dir);
            if (g->unk_1A14 != 0) {
                rot.z = g->h->unk_18;
            }
            yaw = angle_add_us(fast_atan2_us(m->position.x - g->pos.x, m->position.y - g->pos.y), DEG_TO_RAD(180.0f));
            if ((pad_pressed_within(0x80, 7, 0, g->unk_2534) && g->unk_2F0 >= 0x3D) ||
                vec_distance_xy_us(&m->position, &g->pos) >= 4.0f || (u8)Out_0041B9F0(g)) {
                if (g->unk_1A14 != 0) {
                    crank_release_player((u8 *)m, 1);
                    moby_set_state(m, 1, -1);
                    return;
                }
            }
            if (0.0f < pv->progress) {
                dir.x = g->unk_110;
                dir.y = g->unk_114;
            }
            len = vec_length_xy_us(&dir);
            if (1.0f < len) {
                divide_vector_xyz(&dir, &dir, len);
            }
            matrix_from_angles_us(mat, &rot);
            vec4_transform_us(&dir, &dir, mat);
            fwd.x = fast_cos_us(g->w->rotation.z);
            fwd.y = fast_sin_us(g->w->rotation.z);
            fwd.z = 0.0f;
            d = vec3_dot_us(&pv->dir, &dir) - pv->crank_speed;
            if (0.0015277779f < d) {
                d = 0.0015277779f;
            }
            if (d < -0.0015277779f) {
                d = -0.0015277779f;
            }
            pv->dir = dir;
            pv->crank_speed = pv->crank_speed + d;
            if (0.06166667f < pv->crank_speed) {
                pv->crank_speed = 0.06166667f;
            }
            if (pv->crank_speed < 0.0f) {
                pv->crank_speed = 0.0f;
            }
            if (fabs_asm(pv->crank_speed) < 0.00038194447f) {
                pv->crank_speed = 0.0f;
            }
            vec_set_length_us(&step, &fwd, pv->crank_speed);
            if (g->rail_transfer_frames & 2) {
                if (g->w->cur_seq == 0x33) {
                    hero_anim_set_mp(g, 0x2F, 0, 0, 7.0f);
                }
            }
            if (g->w->cur_seq != 0x33 && g->grind_pose == 0) {
                if (g->w->prev_seq == 0x30 && fabs_asm(pv->crank_speed) == 0.0f) {
                    hero_anim_set_mp(g, 0x2F, 0, 0, 14.0f);
                } else if (g->w->prev_seq == 0x2F) {
                    if (0.0f < pv->crank_speed && 0.0f < pv->progress) {
                        hero_anim_set_mp(g, 0x30, 0, 0, 14.0f);
                    }
                } else if (g->w->prev_seq == 0x30 && 0.037000004f < pv->crank_speed) {
                    hero_anim_set_mp(g, 0x31, 0, 0, 14.0f);
                } else if (g->w->prev_seq == 0x31 && pv->crank_speed < 0.024666669f) {
                    hero_anim_set_mp(g, 0x30, 0, 0, 16.0f);
                } else if (pv->progress == 0.0f) {
                    hero_anim_set_mp(g, 0x2F, 0, 0, 14.0f);
                }
            }
            z = g->pos.z;
            vec_add_ba(&g->pos, &g->pos, &step);
            ang = angle_add_us(fast_atan2_us(m->position.x - g->pos.x, m->position.y - g->pos.y), DEG_TO_RAD(180.0f));
            step.x = fast_cos_us(ang) * 1.05f;
            step.y = fast_sin_us(ang) * 1.05f;
            step.z = 0.0f;
            {
                vu0_v4 tgt;
                vu0_v4 off;
                vec_add_ab(&tgt, &m->position, &step);
                vec_sub_ab(&off, &tgt, &g->pos);
                off.z = 0.0f;
                sp = -vec_length_xy_us(&off);
                game_spring(&sp, 0.0f, 0.015f, 0.3f, 0.116666675f, &pv->back_speed);
                vec_set_length_us(&off, &off, pv->back_speed);
                vec_add_ba(&g->pos, &g->pos, &off);
            }
            g->pos.z = z;
            g->unk_FD0 = angle_add_us(1.5707964f, ang);
            StepAngleTowardTarget(&g->angle_x, g->unk_FD0, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, 0);
            pv->fall_speed = pv->fall_speed + 0.0027222224f;
            g->pos.z = g->pos.z - (pv->fall_speed - 2.0f);
            {
                f32 fl = raycast_down_height_us(&g->pos, 0, 0, 0.5f);
                g->pos.z = g->pos.z - 2.0f;
                if (g->pos.z < fl) {
                    g->pos.z = fl;
                    pv->fall_speed = 0.0f;
                }
            }
            if (g->w->cur_seq != 0x33) {
                t = angle_add_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, ang);
                StepAngleTowardTarget(&m->rotation.z, t, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, 0);
                if (DEG_TO_RAD(60.0f) < angle_sub_us(m->rotation.z, t)) {
                    m->rotation.z = angle_sub_us(m->rotation.z, DEG_TO_RAD(60.0f));
                } else if (angle_sub_us(m->rotation.z, t) < -DEG_TO_RAD(60.0f)) {
                    m->rotation.z = angle_add_us(m->rotation.z, DEG_TO_RAD(60.0f));
                }
            }
            pv->turned_angle = pv->turned_angle - angle_between_us(ang, yaw);
            pv->progress = pv->turned_angle / (pv->turns_needed * 6.2831855f);
            if (1.0f < pv->progress) {
                pv->progress = 1.0f;
            }
            if (pv->progress < 0.0f) {
                pv->progress = 0.0f;
            }
            if (g->unk_1A14 == 0) {
                if (pv->progress == 1.0f) {
                    pv->progress = 0.999f;
                } else if (pv->progress == 0.0f) {
                    pv->progress = 0.001f;
                }
            }
            g->vt->fn30(g);
            if (pv->progress == 0.0f) {
                m->state_time++;
                k = 0x78;
                if (pv->unk_34 == 0) {
                    k = 0;
                }
                pv->mp_player_index2 = pv->mp_player_index;
                if (m->state_time >= (k + 0x3C) && g->unk_1A14 != 0) {
                    crank_release_player((u8 *)m, 1);
                    moby_set_state(m, 1, -1);
                }
            }
        }
        break;
    }
    case 5: {
        f32 lo = pv->position_z - 0.5f;
        if (lo < m->position.z) {
            m->position.z = m->position.z - 0.050000004f;
        }
        if (m->position.z < lo) {
            m->position.z = lo;
        }
        crank_release_player((u8 *)m, 0);
        break;
    }
    }
}
/* localdecomp:end func_L40_0041B1B8 */
