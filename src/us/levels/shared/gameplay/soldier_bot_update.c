#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_003560C8 (src/levels/shared/L05_00355DD8.c). */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad[0x3EC]; void *x3EC; u8 pad2[4]; s16 x3F4; } V_35EE8;
typedef struct { u8 pad[0x68]; V_35EE8 *x68; } O_35EE8;

typedef int u128_t __attribute__((mode(TI)));
typedef union { u128_t q; f32 f[4]; } Vec4;

/* localdecomp:start func_L05_00355090 */
typedef union Mo_60C8_ { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; union Pv_60C8_ *pv[0x40]; union Mo_60C8_ *mp[0x40]; u128_t q[0x10]; } Mo_60C8;
typedef union Pv_60C8_ { u8 b[0x420]; s8 c[0x420]; s16 h[0x210]; u16 uh[0x210]; s32 i[0x108]; u32 u[0x108]; f32 f[0x108]; void *p[0x108]; Mo_60C8 *mp[0x108]; u128_t q[0x42]; } Pv_60C8;
typedef struct { s32 n; s32 pad[3]; u128_t pt[1]; } MapPath;
typedef struct { u8 x0[2]; s16 n; u8 x4[0xC]; s32 *list; u8 x14[0x1C]; } MapArea;
typedef struct { u8 x0[0x30]; MapArea a[1]; } Zones_60C8;
typedef struct { u8 x0[0x30]; u128_t pos; u8 x40[0x40]; } MapCuboid;

extern s32 D_L05_001DFC58_00355090;
extern void *D_L05_0021DB60_00355090[];
extern void func_003BE4F0(void *, s32, s32, s32);
extern void walker_frame_move_to(void *, void *);
extern s32 soldier_bot_is_flying(u8 *);
extern f32 soldier_bot_distance_to_point(u8 *, Vec4 *);
extern s32 soldier_bot_point_in_close_range(u8 *, Vec4 *);
extern s32 soldier_bot_can_fire(u8 *);
extern void soldier_bot_claim_fire_turn(u8 *);
extern void soldier_bot_release_fire_turn(u8 *);
extern void soldier_bot_anim_blend(void *, s32, s32, s32);
extern s32 soldier_bot_no_ally_in_line_of_fire(u8 *);
extern void soldier_bot_start_move_anim(O_35EE8 *);
extern s32 soldier_bot_update_common_us(u8 *);
extern void moby_sounds_stop(Mo_60C8 *, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void soldier_bot_destroy(u8 *, s32);
extern void func_003BD360(u8 *);
extern s32 moby_substate_entered(Mo_60C8 *);
extern s32 func_0037E208(s32, s32);
extern s32 func_003883C8_00355090(void *);
extern s32 func_00388398_00355090(void *);
extern s32 func_L01_00459F10_00355090(void *, void *);
extern s32 func_L05_00354DA0_00355090(u8 *, vu0_v4 *);
extern void moby_set_state(void *, s32, s32);
extern void teleport_fade_start(Mo_60C8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern s32 enemy_knockback_update(Mo_60C8 *, u8 *);
extern s32 moby_state_entered(Mo_60C8 *);
extern void walker_set_params(Mo_60C8 *, f32, f32, f32, f32);
extern void walker_set_path(Mo_60C8 *, MapPath *, s32, s32);
extern s32 map_path_start_by_index(Mo_60C8 *, s32);
extern s32 walker_follow_path_by_index(Mo_60C8 *, s32);
extern s32 walker_turn_towards_point(Mo_60C8 *, void *);
extern void walker_turn_towards_direction(Mo_60C8 *, void *);
extern s32 func_0037E1D8(s32);
extern f32 *func_0037E0B8(Mo_60C8 *);
extern s32 moby_group_count(s32, s32, s32);
extern s32 walker_jump_step(Mo_60C8 *, f32, f32, f32);
extern f32 moby_anim_frame_number(Mo_60C8 *);
extern void walker_step_in_place(Mo_60C8 *);
extern f32 func_00388800(void *, void *);
extern f32 func_003887C8(void *, void *);
extern s32 walker_step_facing_point(Mo_60C8 *, void *);
extern void walker_step(Mo_60C8 *, void *, f32);
extern f32 func_00389468(f32, f32);
extern void walker_turn_towards(Mo_60C8 *, f32);
extern f32 func_0037E250(f32, f32);
extern void nav_goal_set_moby(Mo_60C8 *, Mo_60C8 *, u8 *);
extern void nav_goal_update_us(Mo_60C8 *, u8 *, s32, s32);
extern void walker_step_weaving(Mo_60C8 *, u8 *, f32);
extern s32 soldier_bot_target_ahead(Mo_60C8 *);
extern s32 soldier_bot_path_clear_high(Mo_60C8 *);
extern s32 soldier_bot_path_clear_low(Mo_60C8 *);
extern s32 func_L05_00354AB0(void *);
extern void nav_goal_set_point(Mo_60C8 *, Vec4 *, u8 *);
extern f32 dist2_xy(void *, void *);
extern void soldier_bot_pick_move_mode(Mo_60C8 *);
extern f32 soldier_bot_point_distance(Mo_60C8 *, Vec4 *, Vec4 *);
extern void soldier_bot_fire_us(u8 *);
extern s32 moby_is_point_in_front(u8 *, void *);
extern s32 func_L05_00354B48(void *);
extern s32 camera_scripted_cond(Mo_60C8 *);
extern f32 soldier_bot_distance_to_moby(Mo_60C8 *, Mo_60C8 *);
extern void func_003BDA38(s32, s32, void *);
extern void func_003886E8(void *, void *, f32);
extern void ball_damage_pushed(Mo_60C8 *, f32, Vec4 *, s32, f32, f32, s32, s32, s32);
extern void soldier_bot_torso_place_us(void *);
extern void soldier_bot_frame_end(u8 *);

extern s32 D_L05_001D6694_00355090;
extern s32 level_current_us;
extern s32 D_L05_001DBC20_00355090;
extern s32 D_L05_001DF740_00355090;
extern u8 *D_L05_001DFC1C_00355090;
extern MapPath *D_L05_0021EE00_00355090[];
extern u8 *D_L05_001DF84C_00355090;
extern MapCuboid *D_L05_001DFD00_00355090;

void soldier_bot_update_us(Mo_60C8 *m) {
    Pv_60C8 *pv;
    s32 f;
    Vec4 sp10;
    Vec4 sp20;
    Vec4 sp30;
    Vec4 sp40;
    Vec4 sp50;
    Vec4 sp60;

    pv = m->pv[0x68/4];
    if ((pv->i[0x3A0/4] != 0) && ((m->b[0x34] ^ 1) & 1)) {
        m->i[0x98/4] = 0;
        m->uh[0x34/2] = (m->uh[0x34/2] | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
        if ((pv != 0) && (pv->mp[0x3EC/4] != 0)) {
            pv->mp[0x3EC/4]->uh[0x34/2] |= 0x41;
            pv->mp[0x3EC/4]->uh[0x34/2] &= 0xEFFF;
            pv->mp[0x3EC/4]->i[0x98/4] = 0;
            moby_sounds_stop(pv->mp[0x3EC/4], 1);
            pv->mp[0x3EC/4]->uh[0x34/2] |= 4;
            pv->mp[0x3EC/4]->uh[0x34/2] |= 2;
        }
    }
    if (soldier_bot_update_common_us(m->b) != 0) {
        return;
    }
    if (D_L05_001D6694_00355090 == 2) {
        if ((m->b[0x34] ^ 1) & 1) {
            m->i[0x98/4] = 0;
            m->uh[0x34/2] = (m->uh[0x34/2] | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            pv->mp[0x3EC/4]->uh[0x34/2] |= 0x41;
            pv->mp[0x3EC/4]->uh[0x34/2] &= 0xEFFF;
            pv->mp[0x3EC/4]->i[0x98/4] = 0;
            moby_sounds_stop(pv->mp[0x3EC/4], 1);
            pv->i[0x400/4] = 1;
        }
        return;
    }
    if (pv->i[0x400/4] != 0) {
        m->uh[0x34/2] &= 0xFFBE;
        m->uh[0x34/2] |= m->mp[0x24/4]->uh[0x44/2] & 0x1000;
        m->i[0x98/4] = m->mp[0x24/4]->i[0x10/4];
        pv->mp[0x3EC/4]->uh[0x34/2] &= 0xFFBE;
        pv->mp[0x3EC/4]->uh[0x34/2] |= pv->mp[0x3EC/4]->mp[0x24/4]->uh[0x44/2] & 0x1000;
        pv->mp[0x3EC/4]->i[0x98/4] = pv->mp[0x3EC/4]->mp[0x24/4]->i[0x10/4];
        pv->i[0x400/4] = 0;
    }
    if (pv->h[0x3DA/2] != 0) {
        m->uh[0x34/2] |= 0x100;
    }
    if (pv->f[0x30/4] <= 0.0f) {
        func_0039FE80(5, 0, m);
        soldier_bot_destroy(m->b, 0);
        func_003BD360(m->b);
        return;
    }
    if ((m->b[0x34] ^ 1) & 1) {
        D_L05_001DBC20_00355090 |= 1;
        if (m->i[0x98/4] == 0) {
            m->i[0x98/4] = m->mp[0x24/4]->i[0x10/4];
            m->uh[0x34/2] |= 0x1000;
        }
    }
    switch (m->b[0x95]) {
    case 0:
        if ((moby_substate_entered(m) != 0) && (pv->h[0x3D6/2] == 0)) {
            if (!((pv->i[0x3A0/4] != 0) && (pv->i[0x3C4/4] < 0))) {
                pv->h[0x3D6/2] = func_0037E208(0, 0x1E);
            }
            if (level_current_us != 0x11) {
                pv->i[0x3C4/4] = 0;
            }
        }
        if ((pv->h[0x234/2] == 1) && (func_003883C8_00355090(pv->b + 0x3D6) != 0)) {
            if (pv->i[0x3A0/4] != 0) {
                if (pv->i[0x3C4/4] >= 0) {
                    m->b[0x95] = 1;
                    break;
                }
                m->uh[0x34/2] &= 0xFFBE;
                m->uh[0x34/2] |= m->mp[0x24/4]->uh[0x44/2] & 0x1000;
                m->i[0x98/4] = m->mp[0x24/4]->i[0x10/4];
                pv->mp[0x3EC/4]->uh[0x34/2] &= 0xFFBE;
                pv->mp[0x3EC/4]->uh[0x34/2] |= pv->mp[0x3EC/4]->mp[0x24/4]->uh[0x44/2] & 0x1000;
                pv->mp[0x3EC/4]->i[0x98/4] = pv->mp[0x3EC/4]->mp[0x24/4]->i[0x10/4];
                pv->i[0x3A0/4] = 0;
            }
            pv->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFD;
            pv->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFB;
            moby_set_state(m, 0xA, 2);
        }
        break;
    case 1:
        if (pv->i[0x3A0/4] != 0) {
            if (func_00388398_00355090(pv->b + 0x3C4) != 0) {
                teleport_fade_start(m, m->b + 0x10, m->b + 0xF0, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                teleport_fade_start(pv->mp[0x3EC/4], pv->mp[0x3EC/4]->b + 0x10, pv->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                pv->i[0x3A0/4] = 0;
                moby_set_state(m, 0xA, 2);
            }
        } else if (pv->h[0x234/2] == 1) {
            moby_set_state(m, 0xA, 2);
        } else if (func_00388398_00355090(pv->b + 0x3D0) != 0) {
            moby_set_state(m, 1, 0);
        }
        break;
    case 2:
        if (moby_substate_entered(m) != 0) {
            pv->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFD;
            pv->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFB;
            pv->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFE;
            pv->mp[0x3EC/4]->uh[0x34/2] &= 0xFFBF;
            m->uh[0x34/2] &= 0xFFBA;
        } else if ((pv->h[0x234/2] != 1) && (pv->i[0x3E0/4] != 2)) {
            moby_set_state(m, 1, 1);
            soldier_bot_anim_blend(m, 8, 0, 10);
            pv->i[0x3D0/4] = func_0037E208(0x244, 0x258);
            soldier_bot_release_fire_turn(m->b);
        }
        break;
    case 3:
        if (moby_substate_entered(m) != 0) {
            soldier_bot_release_fire_turn(m->b);
            if ((m->b[0x42] == 0x10) || (m->b[0x43] == 0x10)) {
                m->f[0x48/4] = 2.0f;
                pv->mp[0x3EC/4]->f[0x48/4] = 2.0f;
            }
            func_0039FE80(7, 0, m);
        }
        {
            s32 r = enemy_knockback_update(m, pv->b + 0x160);
            if (pv->f[0x30/4] <= 0.0f) {
                soldier_bot_destroy(m->b, 0);
                func_0039FE80(5, 0, m);
                func_003BD360(m->b);
                return;
            }
            if (r & 2) {
                m->f[0x48/4] = 1.0f;
                pv->mp[0x3EC/4]->f[0x48/4] = 1.0f;
                moby_set_state(m, 0xA, 2);
                if ((soldier_bot_is_flying(m->b) == 0) && (soldier_bot_point_in_close_range(m->b, (Vec4 *)(pv->b + 0x220)) != 0)) {
                    moby_set_state(m, 0x10, -1);
                    soldier_bot_anim_blend(m, 0xF, 3, 3);
                }
            }
        }
        break;
    case 4:
    case 5:
        break;
    }
    switch (m->b[0x20]) {
    case 1:
        if (moby_state_entered(m) != 0) {
            u8 a;
            u8 b;
            pv->mp[0x3EC/4]->b[0x20] = 4;
            walker_set_params(m, 0.008333333768f, 0.04333333299f, 0.01454441063f, 0.14544411f);
            a = 0;
            b = 0;
            if ((pv->i[0x390/4] != -1) && (m->b[0x95] == 0)) {
                MapPath *p;
                f32 d;
                u8 c;
                if (pv->i[0x3FC/4] != 0) {
                    a = 0x13;
                    b = 2;
                    pv->i[0xA8/4] |= 0x414;
                } else {
                    a = 4;
                    b = 4;
                }
                p = D_L05_0021EE00_00355090[pv->i[0x390/4]];
                sp10.q = p->pt[0];
                d = soldier_bot_distance_to_point(m->b, &sp10);
                sp20.q = *(u128_t *)((u8 *)p + p->n * 16);
                {
                    s32 t = soldier_bot_distance_to_point(m->b, &sp20) < d;
                    c = t;
                }
                if (c) {
                    walker_set_path(m, p, 0, p->n - 1);
                } else {
                    walker_set_path(m, p, p->n - 1, 0);
                }
            } else {
                if (m->b[0x95] != 0) {
                    a = 2;
                    b = 2;
                }
                if (pv->i[0x3FC/4] != 0) {
                    b = 2;
                }
                if (m->b[0x42] == 9) {
                    b = 8;
                    a = 8;
                } else if (m->b[0x42] == 0xD) {
                    b = 0xC;
                    a = 0xC;
                } else if (pv->mp[0x3EC/4]->b[0x42] == 9) {
                    a = 8;
                    b = 8;
                } else if (((pv->mp[0x3EC/4]->b[0x42] == 8) || (pv->mp[0x3EC/4]->b[0x42] == 0xC)) && (m->b[0x42] != 0xFF)) {
                    b = pv->mp[0x3EC/4]->b[0x42];
                    a = m->b[0x42];
                }
                if (pv->i[0x3FC/4] != 0) {
                    pv->i[0xA8/4] |= 0x414;
                    a = 0x13;
                }
            }
            if ((b == 8) || (b == 0xC)) {
                pv->mp[0x3EC/4]->b[0x20] = 0;
            }
            if (m->b[0x43] != a) {
                func_003BE4F0(m, a, 0, 10);
            }
            if (pv->mp[0x3EC/4]->b[0x43] != b) {
                func_003BE4F0(pv->mp[0x3EC/4], b, 0, 10);
            }
        }
        if ((pv->i[0x390/4] != -1) && (m->b[0x95] == 0)) {
            s32 r;
            if (pv->h[0x3DA/2] != 0) {
                r = map_path_start_by_index(m, pv->i[0x390/4]);
            } else {
                r = walker_follow_path_by_index(m, pv->i[0x390/4]);
            }
            if (r != 0) {
                moby_set_state(m, 1, -1);
            } else if (soldier_bot_is_flying(m->b) != 0) {
                walker_turn_towards_point(m, &D_L05_0021EE00_00355090[pv->i[0x390/4]]->pt[pv->h[0x138/2]]);
            }
        } else if (func_0037E1D8(0x12C) == 0) {
            moby_set_state(m, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            pv->mp[0x3EC/4]->b[0x20] = 4;
            if (soldier_bot_is_flying(m->b) != 0) {
                func_003BE4F0(pv->mp[0x3EC/4], 3, 0, 15);
            } else if (m->b[0x95] == 0) {
                soldier_bot_anim_blend(m, 1, 0, 10);
            } else {
                soldier_bot_anim_blend(m, 3, 0, 10);
            }
        }
        if (pv->mp[0x3EC/4]->b[0x60] & 2) {
            moby_set_state(m, m->b[0x94], -1);
        }
        break;
    case 3:
        if ((pv->i[0x3A0/4] != 0) && ((m->b[0x34] ^ 1) & 1)) {
            m->i[0x98/4] = 0;
            m->uh[0x34/2] = (m->uh[0x34/2] | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            pv->mp[0x3EC/4]->uh[0x34/2] |= 0x41;
            pv->mp[0x3EC/4]->uh[0x34/2] &= 0xEFFF;
            pv->mp[0x3EC/4]->i[0x98/4] = 0;
            moby_sounds_stop(pv->mp[0x3EC/4], 1);
            pv->mp[0x3EC/4]->uh[0x34/2] |= 2;
            pv->mp[0x3EC/4]->uh[0x34/2] |= 4;
        }
        pv->mp[0x3EC/4]->b[0x20] = 0x10;
        if (D_L05_001DF740_00355090 >= 3) {
            Mo_60C8 *t = (Mo_60C8 *)(D_L05_001DFC1C_00355090 + pv->i[0x3A4/4] * 0x100);
            f32 *hp = func_0037E0B8(t);
            if ((t == 0) || (t->b[0x20] == 0xFE) || (t->b[0x20] == 0xFD) || ((hp != 0) && (*hp <= 0.0f))) {
                pv->q[0x350/16] = ((Mo_60C8 *)(D_L05_001DFC1C_00355090 + pv->i[0x3A4/4] * 0x100))->q[1];
                if (func_00388398_00355090(pv->b + 0x3C4) != 0) {
                    pv->i[0x3A0/4] = 0;
                    pv->i[0x3A4/4] = -1;
                    moby_set_state(m, 1, 0);
                    teleport_fade_start(m, m->b + 0x10, m->b + 0xF0, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                    teleport_fade_start(pv->mp[0x3EC/4], pv->mp[0x3EC/4]->b + 0x10, pv->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                    pv->mp[0x3EC/4]->uh[0x34/2] |= 2;
                    pv->mp[0x3EC/4]->uh[0x34/2] |= 4;
                }
            }
        }
        break;
    case 4:
        pv->mp[0x3EC/4]->b[0x20] = 0x10;
        if ((D_L05_001DF740_00355090 >= 3) && (moby_group_count(pv->i[0x3A8/4], -1, 1) == 0)) {
            if (func_00388398_00355090(pv->b + 0x3C4) != 0) {
                pv->i[0x3A0/4] = 0;
                moby_set_state(m, 1, 0);
                teleport_fade_start(m, m->b + 0x10, m->b + 0xF0, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                teleport_fade_start(pv->mp[0x3EC/4], pv->mp[0x3EC/4]->b + 0x10, pv->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                pv->mp[0x3EC/4]->uh[0x34/2] |= 2;
                pv->mp[0x3EC/4]->uh[0x34/2] |= 4;
            }
        }
        break;
    case 5:
        pv->mp[0x3EC/4]->b[0x20] = 0x10;
        if (moby_state_entered(m) != 0) {
            pv->i[0x3E4/4] = 0;
        }
        if (D_L05_001DF740_00355090 >= 3) {
            if (pv->i[0x3E4/4] == 0) {
                if (pv->i[0x39C/4] > 0) {
                    pv->i[0x3E4/4] = 1;
                    if (m->b[0x21] != 0xFF) {
                        s16 *q = ((s16 **)D_L05_0021DB60_00355090)[m->b[0x21]];
                        while ((m->b[0x21] != 0xFF) && (m->b[0x21] <= D_L05_001DFC58_00355090) && (q != 0)
                               && ((q[-1] >= 0) || (q == ((s16 **)D_L05_0021DB60_00355090)[m->b[0x21]]))) {
                            Mo_60C8 *e = (Mo_60C8 *)(D_L05_001DFC1C_00355090 + ((*q & 0x7FFF) << 8));
                            if (e == 0) {
                                break;
                            }
                            if ((e->h[0xAA/2] == 0x1625) && (e->pv[0x68/4] != 0)) {
                                e->pv[0x68/4]->i[0x39C/4]--;
                            }
                            q++;
                        }
                    }
                }
                if (pv->i[0x3E4/4] == 0) {
                    break;
                }
            }
            if (func_00388398_00355090(pv->b + 0x3C4) != 0) {
                pv->i[0x3A0/4] = 0;
                moby_set_state(m, 1, 0);
                teleport_fade_start(m, m->b + 0x10, m->b + 0xF0, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                teleport_fade_start(pv->mp[0x3EC/4], pv->mp[0x3EC/4]->b + 0x10, pv->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                pv->mp[0x3EC/4]->uh[0x34/2] |= 2;
                pv->mp[0x3EC/4]->uh[0x34/2] |= 4;
            }
        }
        break;
    case 7:
        pv->mp[0x3EC/4]->b[0x20] = 0x10;
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            pv->f[0x1B8/4] = 2.0f;
            pv->f[0x1BC/4] = 2.0f;
        }
        if (pv->f[0x3B0/4] < 1.0f) {
            pv->f[0x3B0/4] += 0.0150000006f;
            if (pv->f[0x3B0/4] > 1.0f) {
                pv->f[0x3B0/4] = 1.0f;
            }
            m->f[0x2C/4] = m->mp[0x24/4]->f[0x24/4] * pv->f[0x3B0/4];
            pv->mp[0x3EC/4]->f[0x2C/4] = pv->mp[0x3EC/4]->mp[0x24/4]->f[0x24/4] * pv->f[0x3B0/4];
        }
        if (pv->mp[0x3F0/4] != 0) {
            pv->mp[0x3F0/4]->i[0x98/4] = 0;
        }
        if ((walker_jump_step(m, 1.0f, 5.0f, 11.0f) != 0) || (moby_anim_frame_number(m) > 20.0f)) {
            m->f[0x48/4] = 1.0f;
            pv->mp[0x3EC/4]->f[0x48/4] = 1.0f;
            walker_step_in_place(m);
            pv->f[0x1BC/4] = 0.5f;
            pv->f[0x1B8/4] = 0.2f;
            if (pv->h[0x3BA/2] != 0) {
                moby_set_state(m, 9, 5);
                soldier_bot_anim_blend(m, 4, 0, 10);
            } else {
                moby_set_state(m, 1, 0);
                soldier_bot_anim_blend(m, 0, 0, 10);
            }
        } else if (pv->mp[0x3EC/4] != 0) {
            pv->mp[0x3EC/4]->f[0x48/4] = m->f[0x48/4];
        }
        if (pv->mp[0x3F0/4] != 0) {
            pv->mp[0x3F0/4]->i[0x98/4] = pv->mp[0x3F0/4]->mp[0x24/4]->i[0x10/4];
        }
        break;
    case 9:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.008333333768f, 0.04333333299f, 0.01454441063f, 0.14544411f);
        }
        if (func_00388800(m->b + 0x10, pv->b + 0x360) > 0.5f) {
            walker_step_facing_point(m, pv->b + 0x360);
        } else {
            walker_step(m, pv->b + 0x360, pv->f[0x3B4/4]);
        }
        if (pv->h[0x234/2] == 1) {
            moby_set_state(m, 0xA, 2);
        } else if (func_00388800(m->b + 0x10, pv->b + 0x360) <= pv->f[0xA4/4]) {
            if (pv->f[0xA0/4] < fabs_asm(func_00389468(m->f[0xF8/4], pv->f[0x3B4/4]))) {
                walker_turn_towards(m, pv->f[0x3B4/4]);
            } else {
                walker_set_params(m, 0.008333333768f, 0.125f, 0.01454441063f, 0.14544411f);
                moby_set_state(m, 1, 0);
                soldier_bot_anim_blend(m, 0, 0, 10);
            }
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            f32 a;
            m->b[0xBE] &= 0xFE;
            if (pv->h[0x3F4/2] != 0) {
                walker_set_params(m, 0.008333333768f, 0.04333333299f, 0.01454441063f, 0.14544411f);
            } else if (soldier_bot_is_flying(m->b) != 0) {
                walker_set_params(m, 0.008333333768f, 0.125f, 0.004848137032f, 0.14544411f);
            } else {
                walker_set_params(m, 0.008333333768f, 0.125f, 0.01454441063f, 0.14544411f);
            }
            pv->i[0x3E4/4] = 0;
            a = func_0037E250(5.0f, 10.0f) * 0.017453292f;
            if (func_0037E1D8(2) != 0) {
                a = -a;
            }
            pv->f[0x3E8/4] = a;
        }
        switch (pv->u[0x3E0/4]) {
        case 0:
            {
                if (moby_state_entered(m) != 0) {
                    pv->mp[0x3EC/4]->b[0x20] = 4;
                    soldier_bot_start_move_anim((O_35EE8 *)m);
                    nav_goal_set_moby(m, pv->mp[0x230/4], pv->b + 0x250);
                }
                if (pv->mp[0x230/4] != pv->mp[0x2A0/4]) {
                    nav_goal_set_moby(m, pv->mp[0x230/4], pv->b + 0x250);
                }
                nav_goal_update_us(m, pv->b + 0x250, 0, 0);
                walker_step_weaving(m, pv->b + 0x250, pv->f[0x3E8/4]);
                if ((soldier_bot_target_ahead(m) != 0) && (m->uh[0x96/2] >= 0x3D)
                    && ((m->uh[0x96/2] >= 0x79) || (func_0037E1D8(0x3C) == 0)) && (soldier_bot_path_clear_high(m) != 0)) {
                    if (soldier_bot_no_ally_in_line_of_fire(m->b) != 0) {
                        moby_set_state(m, 0xB, -1);
                    }
                }
            }
            break;
        case 1:
            if (moby_state_entered(m) != 0) {
                s16 s;
                pv->mp[0x3EC/4]->b[0x20] = 4;
                s = pv->h[0x3F4/2];
                pv->h[0x3F4/2] = 0;
                walker_set_params(m, 0.008333333768f, 0.125f, 0.01454441063f, 0.14544411f);
                soldier_bot_start_move_anim((O_35EE8 *)m);
                pv->h[0x3F4/2] = s;
                if (pv->h[0x3DA/2] == 0) {
                    nav_goal_set_moby(m, pv->mp[0x230/4], pv->b + 0x250);
                }
            }
            if (pv->h[0x3DA/2] != 0) {
                walker_frame_move_to(m, pv->mp[0x230/4]->b + 0x10);
            } else {
                u8 *r = pv->b + 0x250;
                if (pv->mp[0x230/4] != pv->mp[0x2A0/4]) {
                    nav_goal_set_moby(m, pv->mp[0x230/4], r);
                }
                nav_goal_update_us(m, r, 0, 0);
                walker_step_weaving(m, r, pv->f[0x3E8/4]);
            }
            break;
        case 4:
            sp10.q = pv->q[0x350/16];
            if (soldier_bot_distance_to_point(m->b, &sp10) < 0.75f) {
                pv->mp[0x3EC/4]->b[0x20] = 1;
                if ((soldier_bot_is_flying(m->b) == 0) && (soldier_bot_path_clear_low(m) == 0)) {
                    moby_set_state(m, 0xD, -1);
                } else {
                    moby_set_state(m, 0xB, -1);
                }
                if (soldier_bot_is_flying(m->b) == 0) {
                    m->i[0x48/4] = 0;
                }
                pv->mp[0x3EC/4]->i[0x48/4] = 0;
                pv->i[0x3DC/4] = 0;
            } else {
                s32 r;
                if (moby_state_entered(m) != 0) {
                    pv->mp[0x3EC/4]->b[0x20] = 4;
                    soldier_bot_start_move_anim((O_35EE8 *)m);
                    if (pv->h[0x3DA/2] == 0) {
                        sp20.q = pv->q[0x350/16];
                        nav_goal_set_point(m, &sp20, pv->b + 0x250);
                    }
                }
                if (pv->h[0x3DA/2] != 0) {
                    r = func_L01_00459F10_00355090(m, pv->b + 0x350);
                } else {
                    nav_goal_update_us(m, pv->b + 0x250, 0, 0);
                    r = walker_step_facing_point(m, pv->b + 0x250);
                    if (soldier_bot_is_flying(m->b) != 0) {
                        if (pv->i[0x3E4/4] != 0) {
                            walker_turn_towards_point(m, pv->b + 0x220);
                        } else if (dist2_xy(m->b + 0x10, pv->b + 0x350) < 25.0f) {
                            vec_sub_ab(&sp20, pv->b + 0x220, pv->b + 0x350);
                            walker_turn_towards_direction(m, &sp20);
                        } else {
                            walker_turn_towards_point(m, pv->b + 0x350);
                        }
                    }
                }
                if (r & 3) {
                    pv->i[0xF0/4]++;
                }
                if (pv->i[0xF0/4] > 0x3C) {
                    pv->q[0x350/16] = m->q[1];
                }
            }
            break;
        case 3:
            {
                s32 r;
                if (moby_state_entered(m) != 0) {
                    MapPath *p;
                    pv->mp[0x3EC/4]->b[0x20] = 4;
                    soldier_bot_start_move_anim((O_35EE8 *)m);
                    p = D_L05_0021EE00_00355090[pv->i[0x380/4]];
                    if (pv->h[0x3F6/2] != 0) {
                        f32 d;
                        u8 c;
                        sp10.q = p->pt[0];
                        d = soldier_bot_distance_to_point(m->b, &sp10);
                        sp20.q = *(u128_t *)((u8 *)p + p->n * 16);
                        {
                            s32 t = soldier_bot_distance_to_point(m->b, &sp20) < d;
                            c = t;
                        }
                        if (c) {
                            walker_set_path(m, D_L05_0021EE00_00355090[pv->i[0x380/4]], 0, p->n - 1);
                        } else {
                            walker_set_path(m, D_L05_0021EE00_00355090[pv->i[0x380/4]], p->n - 1, 0);
                        }
                        pv->h[0x3F6/2] = 0;
                    }
                }
                if (pv->h[0x3DA/2] != 0) {
                    r = map_path_start_by_index(m, pv->i[0x380/4]);
                } else {
                    r = walker_follow_path_by_index(m, pv->i[0x380/4]);
                }
                if (soldier_bot_is_flying(m->b) != 0) {
                    u8 *pf = pv->b + 0x70;
                    if (pv->i[0x3E4/4] != 0) {
                        walker_turn_towards_point(m, pv->b + 0x220);
                    } else if (dist2_xy(m->b + 0x10, &D_L05_0021EE00_00355090[pv->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]) < 25.0f) {
                        if (*(s16 *)(pf + 0xC8) > *(s16 *)(pf + 0xCA)) {
                            vec_sub_ab(&sp10, &D_L05_0021EE00_00355090[pv->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8) - 1], &D_L05_0021EE00_00355090[pv->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        } else if (*(s16 *)(pf + 0xCA) > *(s16 *)(pf + 0xC8)) {
                            vec_sub_ab(&sp10, &D_L05_0021EE00_00355090[pv->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8) + 1], &D_L05_0021EE00_00355090[pv->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        } else {
                            vec_sub_ab(&sp10, pv->b + 0x220, &D_L05_0021EE00_00355090[pv->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        }
                        walker_turn_towards_direction(m, &sp10);
                    } else {
                        walker_turn_towards_point(m, &D_L05_0021EE00_00355090[pv->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]);
                    }
                }
                if (r != 0) {
                    pv->i[0x3DC/4] = 0;
                    pv->h[0x3F6/2] = 1;
                    if (soldier_bot_path_clear_high(m) != 0) {
                        if ((soldier_bot_is_flying(m->b) == 0) && (soldier_bot_path_clear_low(m) == 0)) {
                            moby_set_state(m, 0xD, -1);
                        } else {
                            moby_set_state(m, 0xB, -1);
                        }
                    } else {
                        moby_set_state(m, 0xA, -1);
                    }
                }
            }
            break;
        case 2:
            {
                s32 r;
                if (moby_state_entered(m) != 0) {
                    MapPath *p;
                    pv->mp[0x3EC/4]->b[0x20] = 4;
                    if ((pv->i[0x3F8/4] != 0) && (soldier_bot_is_flying(m->b) == 0) && (pv->i[0x3FC/4] == 0)) {
                        moby_set_state(m, 0x11, -1);
                    } else {
                        soldier_bot_start_move_anim((O_35EE8 *)m);
                    }
                    p = D_L05_0021EE00_00355090[pv->i[0x384/4]];
                    if (soldier_bot_is_flying(m->b) != 0) {
                        walker_set_params(m, 0.008333333768f, pv->f[0x3BC/4] * 0.01666666754f, 0.004848137032f, 0.14544411f);
                    }
                    if (pv->h[0x3F6/2] != 0) {
                        f32 d;
                        u8 c;
                        sp10.q = p->pt[0];
                        d = soldier_bot_distance_to_point(m->b, &sp10);
                        sp20.q = *(u128_t *)((u8 *)p + p->n * 16);
                        {
                            s32 t = soldier_bot_distance_to_point(m->b, &sp20) < d;
                            c = t;
                        }
                        if (c) {
                            walker_set_path(m, D_L05_0021EE00_00355090[pv->i[0x384/4]], 0, p->n - 1);
                        } else {
                            walker_set_path(m, D_L05_0021EE00_00355090[pv->i[0x384/4]], p->n - 1, 0);
                        }
                        pv->h[0x3F6/2] = 0;
                    }
                }
                if (pv->h[0x3DA/2] != 0) {
                    r = map_path_start_by_index(m, pv->i[0x384/4]);
                } else {
                    r = walker_follow_path_by_index(m, pv->i[0x384/4]);
                }
                if (soldier_bot_is_flying(m->b) != 0) {
                    u8 *pf = pv->b + 0x70;
                    if (pv->i[0x3E4/4] != 0) {
                        walker_turn_towards_point(m, pv->b + 0x220);
                    } else if (dist2_xy(m->b + 0x10, &D_L05_0021EE00_00355090[pv->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]) < 25.0f) {
                        if (*(s16 *)(pf + 0xC8) > *(s16 *)(pf + 0xCA)) {
                            vec_sub_ab(&sp10, &D_L05_0021EE00_00355090[pv->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8) - 1], &D_L05_0021EE00_00355090[pv->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        } else if (*(s16 *)(pf + 0xCA) > *(s16 *)(pf + 0xC8)) {
                            vec_sub_ab(&sp10, &D_L05_0021EE00_00355090[pv->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8) + 1], &D_L05_0021EE00_00355090[pv->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        } else {
                            vec_sub_ab(&sp10, pv->b + 0x220, &D_L05_0021EE00_00355090[pv->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        }
                        walker_turn_towards_direction(m, &sp10);
                    } else {
                        walker_turn_towards_point(m, &D_L05_0021EE00_00355090[pv->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]);
                    }
                }
                if (r != 0) {
                    pv->h[0x3F6/2] = 1;
                    pv->i[0x384/4] = -1;
                    if (pv->h[0x40C/2] != 0) {
                        pv->h[0x3F4/2] = 0;
                    }
                    soldier_bot_pick_move_mode(m);
                    moby_set_state(m, 0xA, 2);
                    if ((pv->i[0x3F8/4] != 0) && (pv->i[0x3FC/4] == 0)) {
                        moby_set_state(m, 0x12, -1);
                    }
                }
            }
            break;
        case 5:
            if (moby_state_entered(m) != 0) {
                pv->mp[0x3EC/4]->b[0x20] = 4;
                soldier_bot_start_move_anim((O_35EE8 *)m);
                if (pv->i[0x38C/4] != -1) {
                    if ((((Zones_60C8 *)D_L05_001DF84C_00355090)->a[pv->i[0x38C/4]].n != 0) && (pv->h[0x3F6/2] != 0)) {
                        s32 k;
                        pv->h[0x3F6/2] = 0;
                        *(u128_t *)(pv->b + 0x350) = *(u128_t *)((u8 *)D_L05_001DFD00_00355090 + (**(s32 **)(D_L05_001DF84C_00355090 + pv->i[0x38C/4] * 0x30 + 0x40) << 7) + 0x30);
                        for (k = 0; k < ((Zones_60C8 *)D_L05_001DF84C_00355090)->a[pv->i[0x38C/4]].n; k++) {
                            MapCuboid *s = &D_L05_001DFD00_00355090[(*(s32 **)(D_L05_001DF84C_00355090 + pv->i[0x38C/4] * 0x30 + 0x40))[k]];
                            f32 d;
                            u8 c;
                            sp10.q = s->pos;
                            sp20.q = pv->q[0x220/16];
                            d = soldier_bot_point_distance(m, &sp10, &sp20);
                            sp30.q = pv->q[0x350/16];
                            sp40.q = *(u128_t *)(pv->b + 0x220);
                            {
                                s32 r = (soldier_bot_point_distance(m, &sp30, &sp40) < d)
                                    || (sp50.q = pv->q[0x350/16], soldier_bot_distance_to_point(m->b, &sp50) < 2.0f);
                                c = r;
                            }
                            if (c) {
                                sp60.q = s->pos;
                                if (soldier_bot_distance_to_point(m->b, &sp60) > 2.0f) {
                                    pv->q[0x350/16] = s->pos;
                                }
                            }
                        }
                    }
                }
            }
            if (soldier_bot_is_flying(m->b) != 0) {
                if (func_003887C8(m->b + 0x10, pv->b + 0x350) < 1.0f) {
                    pv->i[0x3DC/4] = 0;
                    pv->h[0x3F6/2] = 1;
                    if (soldier_bot_path_clear_high(m) != 0) {
                        moby_set_state(m, 0xB, -1);
                    } else {
                        moby_set_state(m, 0xA, -1);
                    }
                } else {
                    walker_step_facing_point(m, pv->b + 0x350);
                    if (soldier_bot_is_flying(m->b) != 0) {
                        if (pv->i[0x3E4/4] != 0) {
                            walker_turn_towards_point(m, pv->b + 0x220);
                        } else if (dist2_xy(m->b + 0x10, pv->b + 0x350) < 25.0f) {
                            vec_sub_ab(&sp10, pv->b + 0x220, pv->b + 0x350);
                            walker_turn_towards_direction(m, &sp10);
                        } else {
                            walker_turn_towards_point(m, pv->b + 0x350);
                        }
                    }
                }
            } else if (func_00388800(m->b + 0x10, pv->b + 0x350) < 1.0f) {
                pv->i[0x3DC/4] = 0;
                pv->h[0x3F6/2] = 1;
                if (soldier_bot_path_clear_high(m) != 0) {
                    if (soldier_bot_path_clear_low(m) == 0) {
                        moby_set_state(m, 0xD, -1);
                    } else {
                        moby_set_state(m, 0xB, -1);
                    }
                } else {
                    moby_set_state(m, 0xA, -1);
                }
            } else if (pv->h[0x3DA/2] != 0) {
                walker_frame_move_to(m, pv->b + 0x350);
            } else {
                walker_step_facing_point(m, pv->b + 0x350);
            }
            break;
        }
        if (pv->i[0x394/4] != 0) {
            if ((pv->mp[0x3EC/4]->b[0x60] & 2) && (pv->i[0x3E4/4] == 0) && (soldier_bot_target_ahead(m) != 0)) {
                if ((soldier_bot_can_fire(m->b) != 0) && (soldier_bot_path_clear_high(m) != 0)) {
                    pv->mp[0x3EC/4]->b[0x20] = 3;
                    soldier_bot_claim_fire_turn(m->b);
                    func_003BE4F0(pv->mp[0x3EC/4], 7, 0, 5);
                    pv->mp[0x3EC/4]->f[0x48/4] = 2.0f;
                    pv->i[0x3E4/4] = 1;
                    pv->i[0x3DC/4] = 0;
                }
            } else if ((pv->i[0x3E4/4] == 1) && (pv->mp[0x3EC/4]->b[0x60] & 2)) {
                {
                    pv->mp[0x3EC/4]->b[0x20] = 3;
                    func_003BE4F0(pv->mp[0x3EC/4], 8, 0, 0);
                    pv->mp[0x3EC/4]->f[0x48/4] = 2.0f;
                    pv->i[0x3E4/4] = 2;
                    soldier_bot_fire_us(m->b);
                }
            } else if ((pv->i[0x3E4/4] == 2) && (pv->mp[0x3EC/4]->b[0x60] & 2)) {
                {
                    pv->mp[0x3EC/4]->b[0x20] = 3;
                    pv->i[0x3DC/4]++;
                    if (pv->i[0x3DC/4] >= 3) {
                        pv->mp[0x3EC/4]->b[0x20] = 4;
                        pv->i[0x3DC/4] = 0;
                        if (soldier_bot_is_flying(m->b) != 0) {
                            func_003BE4F0(pv->mp[0x3EC/4], 2, 0, 15);
                        } else if (pv->h[0x3F4/2] != 0) {
                            func_003BE4F0(pv->mp[0x3EC/4], 5, 0, 15);
                        } else {
                            func_003BE4F0(pv->mp[0x3EC/4], 6, 0, 15);
                        }
                        pv->mp[0x3EC/4]->f[0x48/4] = 1.0f;
                        pv->i[0x3E4/4] = 3;
                    } else {
                        soldier_bot_fire_us(m->b);
                    }
                }
            } else if ((pv->i[0x3E4/4] == 3) && (pv->mp[0x3EC/4]->b[0x60] & 2)) {
                {
                    pv->i[0x3E4/4] = 0;
                    soldier_bot_release_fire_turn(m->b);
                }
            }
        }
        if ((soldier_bot_is_flying(m->b) == 0) && (soldier_bot_point_in_close_range(m->b, (Vec4 *)(pv->b + 0x220)) != 0)) {
            moby_set_state(m, 0x10, -1);
        }
        break;
    case 11:
        if (moby_state_entered(m) != 0) {
            if (soldier_bot_is_flying(m->b) != 0) {
                func_003BE4F0(pv->mp[0x3EC/4], 8, 0, 20);
            } else if ((pv->mp[0x3EC/4]->b[0x42] != 8) && (pv->mp[0x3EC/4]->b[0x42] != 0xC)
                       && (moby_is_point_in_front(m->b, pv->b + 0x220) == 0)) {
                if (func_L05_00354AB0(m) != 0) {
                    soldier_bot_anim_blend(m, 0xE, 0, 10);
                } else if (soldier_bot_path_clear_low(m) != 0) {
                    soldier_bot_anim_blend(m, 0xB, 0, 10);
                } else {
                    moby_set_state(m, 0xD, -1);
                    break;
                }
            } else {
                if (((soldier_bot_distance_to_moby(m, pv->mp[0x230/4]) < 8.0f) || (func_0037E1D8(2) != 0)) && (soldier_bot_path_clear_low(m) != 0)) {
                    if (func_L05_00354AB0(m) == 0) {
                        soldier_bot_anim_blend(m, 0xB, 0, 10);
                    } else {
                        if ((pv->mp[0x3EC/4]->b[0x42] != 8) && (pv->mp[0x3EC/4]->b[0x42] != 0xC)) {
                            func_003BE4F0(pv->mp[0x3EC/4], 7, 0, 10);
                        } else {
                            func_003BE4F0(pv->mp[0x3EC/4], 0xC, 0, 10);
                        }
                        func_003BE4F0(m, 0xC, 0, 10);
                    }
                } else if (func_L05_00354AB0(m) != 0) {
                    soldier_bot_anim_blend(m, 0xE, 0, 10);
                } else {
                    u8 c = pv->mp[0x3EC/4]->b[0x42];
                    if (c != 8) {
                        soldier_bot_anim_blend(m, 7, 0, 10);
                    } else {
                        func_003BE4F0(pv->mp[0x3EC/4], 8, 0, 10);
                        if (m->b[0x42] != c) {
                            func_003BE4F0(m, 7, 0, 10);
                        } else {
                            func_003BE4F0(m, 8, 0, 10);
                        }
                    }
                }
            }
        }
        if (soldier_bot_is_flying(m->b) != 0) {
            walker_turn_towards_point(m, pv->b + 0x220);
            pv->mp[0x3EC/4]->b[0x20] = 2;
        }
        if (func_L05_00354B48(m) != 0) {
            sp10.q = pv->q[0x220/16];
            func_L05_00354DA0_00355090(m->b, (vu0_v4 *)&sp10);
            pv->mp[0x3EC/4]->b[0x20] = 0;
        } else {
            camera_scripted_cond(m);
            pv->mp[0x3EC/4]->b[0x20] = 1;
        }
        if (soldier_bot_is_flying(m->b) != 0) {
            f = pv->mp[0x3EC/4]->b[0x60] & 2;
        } else {
            f = m->b[0x60] & 2;
        }
        if (f != 0) {
            if (func_L05_00354AB0(m) != 0) {
                soldier_bot_anim_blend(m, 0xC, 0, 0);
            } else {
                func_003BE4F0(pv->mp[0x3EC/4], 8, 0, 0);
                if (soldier_bot_is_flying(m->b) == 0) {
                    func_003BE4F0(m, 8, 0, 0);
                }
            }
            moby_set_state(m, 0xC, -1);
        }
        break;
    case 12:
        {
            pv->mp[0x3EC/4]->b[0x20] = 3;
            pv->i[0x3DC/4] = 0;
            if (soldier_bot_is_flying(m->b) != 0) {
                walker_turn_towards_point(m, pv->b + 0x220);
            }
            if (moby_is_point_in_front(m->b, pv->b + 0x220) == 0) {
                sp10.q = pv->q[0x220/16];
                func_L05_00354DA0_00355090(m->b, (vu0_v4 *)&sp10);
            } else {
                camera_scripted_cond(m);
            }
            if ((soldier_bot_is_flying(m->b) == 0) && (soldier_bot_point_in_close_range(m->b, (Vec4 *)(pv->b + 0x220)) != 0)) {
                moby_set_state(m, 0x10, -1);
                break;
            }
            if ((m->uh[0x96/2] >= 0x4C) && (soldier_bot_can_fire(m->b) != 0)) {
                moby_set_state(m, 0xE, -1);
                soldier_bot_claim_fire_turn(m->b);
                break;
            }
            if ((m->uh[0x96/2] < 0x12D) && (soldier_bot_target_ahead(m) != 0)) {
                break;
            }
            if (pv->i[0x3E0/4] == 4) {
                sp10.q = pv->q[0x350/16];
                if (0.75f < soldier_bot_distance_to_point(m->b, &sp10)) {
                    moby_set_state(m, 0xA, -1);
                } else {
                    moby_set_state(m, 0xB, -1);
                }
            } else {
                moby_set_state(m, 0xA, -1);
            }
            pv->h[0x3D8/2] = 0;
            soldier_bot_release_fire_turn(m->b);
        }
        break;
    case 13:
        if (moby_state_entered(m) != 0) {
            pv->mp[0x3EC/4]->b[0x20] = 4;
            if (func_L05_00354AB0(m) == 0) {
                pv->i[0x3E4/4] = 0;
                func_003BE4F0(m, 0xB, 0, 10);
                func_003BE4F0(pv->mp[0x3EC/4], 2, 0, 10);
            } else {
                pv->i[0x3E4/4] = 1;
                func_003BE4F0(m, 0xC, 0, 10);
                func_003BE4F0(pv->mp[0x3EC/4], 2, 0, 10);
            }
        }
        if ((func_L05_00354B48(m) != 0) || (moby_is_point_in_front(m->b, pv->b + 0x220) == 0)) {
            sp10.q = pv->q[0x220/16];
            func_L05_00354DA0_00355090(m->b, (vu0_v4 *)&sp10);
        } else {
            camera_scripted_cond(m);
        }
        if ((pv->i[0x3E4/4] == 0) && (m->b[0x60] & 2)) {
            pv->i[0x3E4/4] = 1;
            func_003BE4F0(m, 0xC, 0, 10);
            func_003BE4F0(pv->mp[0x3EC/4], 2, 0, 10);
        } else if ((pv->i[0x3E4/4] == 1) && (m->uh[0x96/2] >= 0x79)) {
            if ((pv->b[0x5F] != 0) || ((m->b[0xBC] == 0) && (soldier_bot_no_ally_in_line_of_fire(m->b) != 0))) {
                soldier_bot_claim_fire_turn(m->b);
                if ((soldier_bot_path_clear_low(m) != 0)
                    && ((func_00388800(m->b + 0x10, pv->mp[0x230/4]->b + 0x10) < 8.0f) || (func_0037E1D8(3) == 0))) {
                    func_003BE4F0(m, 0xC, 0, 10);
                    func_003BE4F0(pv->mp[0x3EC/4], 7, 0, 10);
                    pv->i[0x3E4/4] = 3;
                } else {
                    func_003BE4F0(m, 0xE, 0, 10);
                    func_003BE4F0(pv->mp[0x3EC/4], 7, 0, 10);
                    pv->i[0x3E4/4] = 3;
                }
            }
        } else if ((pv->i[0x3E4/4] == 2) && (m->b[0x60] & 2)) {
            {
                soldier_bot_anim_blend(m, 8, 0, 10);
                pv->i[0x3E4/4] = 3;
                m->f[0x48/4] = 1.0f;
                pv->mp[0x3EC/4]->f[0x48/4] = 1.0f;
            }
        } else if (pv->i[0x3E4/4] == 3) {
            if ((m->b[0x60] & 2) || (pv->mp[0x3EC/4]->b[0x60] & 2)) {
                if (func_L05_00354AB0(m) != 0) {
                    soldier_bot_anim_blend(m, 0xC, 0, 0);
                } else {
                    soldier_bot_anim_blend(m, 8, 0, 10);
                }
                moby_set_state(m, 0xC, -1);
            }
        }
        break;
    case 14:
        if (moby_state_entered(m) != 0) {
            pv->i[0x3DC/4]++;
            soldier_bot_fire_us(m->b);
            if (soldier_bot_is_flying(m->b) == 0) {
                if (func_L05_00354AB0(m) != 0) {
                    if (m->b[0x43] != 0xD) {
                        func_003BE4F0(m, 0xD, 0, 0);
                    }
                } else if (m->b[0x43] != 9) {
                    func_003BE4F0(m, 9, 0, 0);
                }
            }
            pv->mp[0x3EC/4]->f[0x48/4] = 12.0f;
            m->f[0x48/4] = 12.0f;
            if (pv->i[0x3DC/4] == 5) {
                func_003BE4F0(pv->mp[0x3EC/4], 9, 0, 0);
                pv->mp[0x3EC/4]->f[0x48/4] = m->f[0x48/4] = 1.0f;
            }
        }
        if (soldier_bot_is_flying(m->b) != 0) {
            walker_turn_towards_point(m, pv->b + 0x220);
            pv->mp[0x3EC/4]->b[0x20] = 0;
        } else {
            camera_scripted_cond(m);
        }
        if (soldier_bot_is_flying(m->b) != 0) {
            f = pv->mp[0x3EC/4]->b[0x60] & 2;
        } else {
            f = m->b[0x60] & 2;
        }
        if (f != 0) {
            if (pv->i[0x3DC/4] < 5) {
                moby_set_state(m, 0xE, -1);
                break;
            }
            soldier_bot_release_fire_turn(m->b);
            pv->i[0x3DC/4] = 0;
            pv->h[0x3D8/2] = 0;
            if (pv->i[0x3E0/4] == 4) {
                if (soldier_bot_is_flying(m->b) != 0) {
                    moby_set_state(m, 0xC, -1);
                    func_003BE4F0(pv->mp[0x3EC/4], 8, 0, 3);
                } else if (func_L05_00354AB0(m) != 0) {
                    moby_set_state(m, 0xC, -1);
                    soldier_bot_anim_blend(m, 0xC, 0, 3);
                    break;
                } else {
                    soldier_bot_anim_blend(m, 8, 0, 3);
                    if (soldier_bot_path_clear_low(m) == 0) {
                        moby_set_state(m, 0xD, -1);
                    } else {
                        moby_set_state(m, 0xC, -1);
                    }
                    break;
                }
            } else if (soldier_bot_is_flying(m->b) != 0) {
                func_003BE4F0(pv->mp[0x3EC/4], 2, 0, 20);
            } else if (func_L05_00354AB0(m) != 0) {
                soldier_bot_anim_blend(m, 0xE, 0, 0);
            } else {
                soldier_bot_anim_blend(m, 0xA, 0, 0);
            }
            moby_set_state(m, 0xF, -1);
        }
        break;
    case 15:
        if (soldier_bot_is_flying(m->b) != 0) {
            walker_turn_towards_point(m, pv->b + 0x220);
            pv->mp[0x3EC/4]->b[0x20] = 0;
        } else if (func_L05_00354B48(m) != 0) {
            sp10.q = pv->q[0x220/16];
            func_L05_00354DA0_00355090(m->b, (vu0_v4 *)&sp10);
        } else {
            camera_scripted_cond(m);
        }
        if (pv->mp[0x3EC/4]->b[0x60] & 2) {
            moby_set_state(m, 0xA, 2);
            if (soldier_bot_is_flying(m->b) == 0) {
                m->i[0x48/4] = 0;
            }
            pv->mp[0x3EC/4]->i[0x48/4] = 0;
        }
        break;
    case 16:
        if (moby_state_entered(m) != 0) {
            pv->mp[0x3EC/4]->b[0x20] = 0;
            walker_set_params(m, 0.008333333768f, 0.125f, 0.01454441063f, 0.14544411f);
            nav_goal_set_moby(m, pv->mp[0x230/4], pv->b + 0x250);
            pv->i[0x3E4/4] = 2;
            if ((m->b[0x42] != 0xF) && (m->b[0x43] != 0xF)) {
                soldier_bot_anim_blend(m, 0xF, 0, 3);
            }
            m->f[0x48/4] = 2.0f;
            pv->mp[0x3EC/4]->f[0x48/4] = 2.0f;
        }
        if (pv->i[0x3E4/4] == 0) {
            sp10.q = pv->q[0x220/16];
            func_L05_00354DA0_00355090(m->b, (vu0_v4 *)&sp10);
            if (m->b[0x60] & 2) {
                sp10.q = pv->q[0x220/16];
                if (soldier_bot_distance_to_point(m->b, &sp10) <= 2.5f) {
                    pv->i[0x3E4/4] = 2;
                    soldier_bot_anim_blend(m, 0xF, 0, 0);
                    m->f[0x48/4] = 2.0f;
                    pv->mp[0x3EC/4]->f[0x48/4] = 2.0f;
                } else {
                    pv->i[0x3E4/4] = 1;
                    soldier_bot_anim_blend(m, 6, 0, 0);
                }
            }
        } else if (pv->i[0x3E4/4] == 1) {
            if (pv->h[0x3DA/2] != 0) {
                walker_frame_move_to(m, pv->mp[0x230/4]->b + 0x10);
            } else {
                u8 *r = pv->b + 0x250;
                if (pv->mp[0x230/4] != pv->mp[0x2A0/4]) {
                    nav_goal_set_moby(m, pv->mp[0x230/4], r);
                }
                nav_goal_update_us(m, r, 0, 0);
                walker_step_facing_point(m, r);
            }
            sp10.q = pv->q[0x220/16];
            if (soldier_bot_distance_to_point(m->b, &sp10) <= 2.5f) {
                pv->i[0x3E4/4] = 2;
                soldier_bot_anim_blend(m, 0xF, 0, 0);
                m->f[0x48/4] = 2.0f;
                pv->mp[0x3EC/4]->f[0x48/4] = 2.0f;
            }
        } else if (pv->i[0x3E4/4] == 2) {
            f32 a = moby_anim_frame_number(m);
            sp10.q = pv->q[0x220/16];
            func_L05_00354DA0_00355090(m->b, (vu0_v4 *)&sp10);
            if ((a > 15.0f) && (a < 20.0f)) {
                func_003BDA38((s32)pv->mp[0x3EC/4], 0, &sp20);
                func_003BDA38((s32)pv->mp[0x3EC/4], 1, &sp10);
                vec_add_ab(&sp30, &sp10, &sp20);
                func_003886E8(&sp30, &sp30, 0.5f);
                ball_damage_pushed(m, 1.3f, &sp30, (pv->b[0x5F] != 0) ? 0x10001 : 1, (f32)pv->b[0x45], 1.5f, 0, 1, 0);
            }
            if (pv->mp[0x3EC/4]->b[0x60] & 2) {
                if (m->b[0x94] == 0xE) {
                    m->b[0x94] = 0xF;
                } else if (m->b[0x94] == 0xC) {
                    m->b[0x94] = 0xB;
                }
                moby_set_state(m, m->b[0x94], -1);
            }
        }
        break;
    case 17:
        if (moby_state_entered(m) != 0) {
            pv->mp[0x3EC/4]->b[0x20] = 4;
            func_003BE4F0(m, 0x12, 0, 10);
            func_003BE4F0(pv->mp[0x3EC/4], 2, 0, 10);
            pv->i[0xA8/4] |= 0x414;
        }
        camera_scripted_cond(m);
        if (m->b[0x60] & 2) {
            func_003BE4F0(m, 0x13, 0, 10);
            moby_set_state(m, m->b[0x94], -1);
        }
        break;
    case 18:
        if (moby_state_entered(m) != 0) {
            pv->mp[0x3EC/4]->b[0x20] = 4;
            func_003BE4F0(pv->mp[0x3EC/4], 2, 0, 10);
            pv->i[0xA8/4] &= ~0x414;
        }
        walker_step_in_place(m);
        if ((m->b[0x42] != 0x14) && (m->b[0x43] != 0x14)) {
            if ((m->f[0x18/4] - pv->f[0x100/4]) < 0.05f) {
                func_003BE4F0(m, 0x14, 0, 10);
            }
        } else if (m->b[0x60] & 2) {
            moby_set_state(m, m->b[0x94], -1);
            m->i[0x48/4] = 0;
            pv->mp[0x3EC/4]->i[0x48/4] = 0;
        }
        break;
    }
    if ((soldier_bot_is_flying(m->b) != 0) && (pv != 0) && (pv->mp[0x3EC/4] != 0)) {
        pv->mp[0x3EC/4]->b[0x20] &= 0xFE;
    }
    soldier_bot_torso_place_us(m);
    soldier_bot_frame_end(m->b);
}
/* localdecomp:end func_L05_00355090 */
