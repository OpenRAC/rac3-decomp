#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { u8 pad0[0x44]; u16 x44; u8 pad46[2]; u8 *x48; u8 pad4C[8]; u8 *x54; u8 *x58; } Enemy1be3Class;
typedef struct { s32 count; u8 pad4[0xC]; V4 pts[1]; } Enemy1be3Waypoints;
typedef struct {
    u8 pad0[0x30]; f32 x30; u8 pad34[0x160 - 0x34]; u8 a160[0xC0];
    V4 v220; s32 w230; s16 h234; u8 pad236[0x2C0 - 0x236];
    s32 x2C0; s32 x2C4; u8 pad2C8[4]; s32 x2CC; u8 pad2D0[0x2E0 - 0x2D0];
    s32 x2E0; s32 x2E4; s32 x2E8; f32 x2EC; u8 pad2F0[0x300 - 0x2F0];
    s32 x300; s32 x304; u8 pad308[0x320 - 0x308];
    V4 x320; V4 x330;
} Vars_3B57B8;
typedef struct {
    u8 pad0[0x10]; V4 pos; u8 b20; u8 pad21[3]; Enemy1be3Class *cls; u8 pad28[0xC]; u16 flags;
    u8 pad36[0xC]; u8 b42; u8 b43; u8 pad44[4]; s32 x48; u8 pad4C[0x14]; u8 b60; u8 pad61[7];
    Vars_3B57B8 *vars; u8 pad6C[0x29]; u8 b95; u8 pad96[2]; s32 x98; u8 pad9C[0x20]; u8 bBC;
    u8 padBD[0x3B]; f32 fF8;
} Enemy1be3Moby;

/* localdecomp:start func_L23_003B3EB0 */
#include "vu0.h"

extern s32 game_mode_current_holostar_us;
extern f32 enemy_1be3_arrive_radius_us;
__asm__(".extern D_L23_001DE4B8, 4");
extern f32 enemy_1be3_keep_distance_us;
__asm__(".extern D_L23_001DE4F0, 4");
extern s32 enemy_1be3_windup_frames_us;
__asm__(".extern D_L23_001DE4E4, 4");
extern f32 enemy_1be3_leap_standoff_us;
__asm__(".extern D_L23_001DE4E8, 4");
extern Enemy1be3Waypoints *path_table_holostar_l23_us[];
extern s32 level_chunk_is_current_at(void *);
extern void moby_sounds_stop(void *, s32);
extern void enemy_1be3_sense(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern f32 moby_anim_frame_number(void *);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void enemy_1be3_stand(unsigned char *);
extern void enemy_1be3_jump_step(char *, float);
extern void enemy_1be3_attack_damage(u8 *);
extern void enemy_1be3_tick_timers(void *);
extern void enemy_1be3_die_us(u8 *);
extern void enemy_1be3_group_alert(u8 *);
extern s32 enemy_knockback_update(void *, void *);
extern f32 dist2_xy(void *, void *);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 func_0037E2A8(void);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern void enemy_1be3_move_us(void *, void *, int, float, float);

void enemy_1be3_update(Enemy1be3Moby *m)
{
    Vars_3B57B8 *v;
    f32 a;
    f32 d;

    if (level_chunk_is_current_at(&m->pos) == 0)
        return;
    v = m->vars;
    if (game_mode_current_holostar_us == 2) {
        m->x98 = 0;
        m->flags = (m->flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
    } else {
        m->flags &= 0xFFBE;
        m->flags |= m->cls->x44 & 0x1000;
        m->x98 = *(s32 *)((u8 *)m->cls + 0x10);
    }
    enemy_1be3_sense(m);
    switch (m->b95) {
    case 2:
        if (v->h234 == 1) {
            moby_set_state(m, 7, 4);
            enemy_1be3_group_alert(m);
        }
        break;
    case 3:
        if (moby_substate_entered(m) != 0)
            v->x2C4 = 600;
        if (v->h234 == 1) {
            moby_set_state(m, 7, 4);
            enemy_1be3_group_alert(m);
        }
        if (v->x2C4 <= 0)
            moby_set_state(m, 4, 2);
        break;
    case 4:
        if (v->h234 == 0)
            moby_set_state(m, 6, 3);
        break;
    case 5:
        if (moby_substate_entered(m) != 0)
            enemy_1be3_group_alert(m);
        break;
    }
    switch (m->b20) {
    case 1:
        if (moby_state_entered(m) != 0) {
            m->x98 = 0;
            m->flags = (m->flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0 || (m->b43 == 1 && (m->b60 & 2) && m->b42 == m->b43)) {
            if (m->b43 != 0)
                func_003BE4F0(m, 0, func_0037E1D8(m->cls->x48[0x10]), 10);
            v->x2C0 = func_0037E208(0xB4, 0x168);
        }
        if (v->x2C0 == 0) {
            v->x2C0 = -1;
            if (m->b43 != 1)
                func_003BE4F0(m, 1, 0, 10);
        }
        if (v->x2E4 != 0)
            moby_set_state(m, 5, 2);
        enemy_1be3_stand(m);
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            if (m->b43 != 3)
                func_003BE4F0(m, 3, func_0037E1D8(m->cls->x54[0x10]), 10);
            v->x2C0 = func_0037E208(0x168, 0x1E0);
            v->x320 = m->pos;
        }
        if (v->x2C0 == 0) {
            v->x2C0 = -1;
            if (m->b43 != 1)
                func_003BE4F0(m, 1, 0, 10);
        }
        if (m->b43 == 1) {
            if ((m->b60 & 2) && m->b42 == m->b43) {
                if (m->b42 != 3)
                    func_003BE4F0(m, 3, func_0037E1D8(m->cls->x54[0x10]), 10);
                v->x2C0 = func_0037E208(0x168, 0x1E0);
            }
            enemy_1be3_stand(m);
        } else {
            a = func_00388A28(v->x320.x - m->pos.x, v->x320.y - m->pos.y);
            enemy_1be3_move_us(m, &v->x320, 1, a, 0.0f);
            d = dist2_xy(&m->pos, &v->x320);
            if (d < enemy_1be3_arrive_radius_us * enemy_1be3_arrive_radius_us) {
                if (v->x2E0 >= 0) {
                    Enemy1be3Waypoints *t = path_table_holostar_l23_us[v->x2E0];
                    v->x320 = *(t->pts + v->x2E8);
                    v->x2E8++;
                    if (v->x2E8 >= t->count)
                        v->x2E8 = 0;
                } else {
                    a = func_0037E2A8();
                    v->x320.x = func_00388960(a) * v->x2EC;
                    v->x320.y = func_00388978(a) * v->x2EC;
                    v->x320.z = 0.0f;
                    vec_add_ab(&v->x320, &v->x320, &v->x330);
                }
            }
        }
        break;
    case 6:
        if (moby_state_entered(m) != 0 || v->x2C0 <= 0) {
            if (m->b43 != 1)
                func_003BE4F0(m, 1, 0, 6);
        }
        if (m->b43 == 1) {
            if ((m->b60 & 2) && m->b42 == m->b43) {
                if (m->b42 != 0)
                    func_003BE4F0(m, 0, func_0037E1D8(m->cls->x48[0x10]), 6);
                v->x2C0 = func_0037E208(0x3C, 0xB4);
            }
        }
        enemy_1be3_stand(m);
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            if (m->b43 != 4)
                func_003BE4F0(m, 4, func_0037E1D8(m->cls->x58[0x10]), 6);
        }
        a = func_00388A28(m->pos.x - v->v220.x, m->pos.y - v->v220.y);
        v->x320.x = func_00388960(a) * enemy_1be3_keep_distance_us;
        v->x320.y = func_00388978(a) * enemy_1be3_keep_distance_us;
        v->x320.z = 0.0f;
        vec_add_ba(&v->x320, &v->x320, &v->v220);
        enemy_1be3_move_us(m, &v->x320, 2, 0.0f, 0.0f);
        d = dist2_xy(&m->pos, &v->x320);
        if (d < enemy_1be3_arrive_radius_us * enemy_1be3_arrive_radius_us)
            moby_set_state(m, 8, -1);
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            v->x2CC = 3;
            v->x300 = enemy_1be3_windup_frames_us;
            v->x304 = 0;
            if (m->b43 != 0)
                func_003BE4F0(m, 0, func_0037E1D8(m->cls->x48[0x10]), v->x300 >> 1);
        }
        if (v->x300 <= 0 && v->x2CC == 3) {
            v->x2CC = 1;
            if (m->b43 != 5)
                func_003BE4F0(m, 5, 0, 6);
        }
        if (m->b43 == 5 && m->b42 == m->b43) {
            f32 f = moby_anim_frame_number(m);
            if (anim_frame_reached_us(m, 2.0f) != 0) {
                a = func_00388A28(m->pos.x - v->v220.x, m->pos.y - v->v220.y);
                v->x320.x = func_00388960(a) * enemy_1be3_leap_standoff_us;
                v->x320.y = func_00388978(a) * enemy_1be3_leap_standoff_us;
                v->x320.z = 0.0f;
                vec_add_ab(&v->x320, &v->x320, &v->v220);
                v->x320.z = func_003BE7F0(&v->x320, 0, 0, 0.5f);
                if (fabs_asm(v->x320.z - m->pos.z) > 1.0f)
                    v->x320 = m->pos;
            }
            if (2.0f <= f && f <= 9.0f)
                enemy_1be3_jump_step(m, (f - 2.0f) / 7.0f);
            else
                enemy_1be3_stand(m);
        } else {
            enemy_1be3_stand(m);
        }
        if (m->b43 == 5 && anim_frame_reached_us(m, 28.0f) != 0)
            moby_set_state(m, 9, -1);
        enemy_1be3_attack_damage(m);
        break;
    case 9:
        if (moby_state_entered(m) != 0) {
            if (m->b43 != 6)
                func_003BE4F0(m, 6, 0, 6);
            v->x320 = m->pos;
            m->bBC = 0;
        }
        if (anim_frame_reached_us(m, 35.0f) != 0) {
            a = func_00389380(m->fF8, 3.1415927f);
            v->x320.x = func_00388960(a) * 2.0f;
            v->x320.y = func_00388978(a) * 2.0f;
            v->x320.z = 0.0f;
            vec_add_ab(&v->x320, &v->x320, &m->pos);
            v->x320.z = func_003BE7F0(&v->x320, 0, 0, 0.5f);
            if (fabs_asm(v->x320.z - m->pos.z) > 1.0f)
                v->x320 = m->pos;
        }
        d = moby_anim_frame_number(m);
        if (35.0f <= d && d <= 49.0f)
            enemy_1be3_jump_step(m, (d - 35.0f) / 14.0f);
        else
            enemy_1be3_stand(m);
        if (anim_frame_reached_us(m, 56.0f) != 0) {
            if (v->x304 != 0)
                moby_set_state(m, 10, -1);
            else
                moby_set_state(m, 7, -1);
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0 && m->b43 != 2)
            func_003BE4F0(m, 2, 0, 6);
        if (m->b42 == m->b43 && (m->b60 & 2))
            moby_set_state(m, 7, -1);
        enemy_1be3_move_us(m, &m->pos, 0, func_00388A28(v->v220.x - m->pos.x, v->v220.y - m->pos.y), 0.0f);
        break;
    case 11: {
        s32 r = enemy_knockback_update(m, v->a160);
        if (v->x30 <= 0.0f || (r & 1) != 0) {
            moby_set_state(m, 12, 5);
        } else if ((r & 2) != 0) {
            if (m->b95 == 4)
                moby_set_state(m, 8, -1);
            else
                moby_set_state(m, 6, 3);
        }
        break;
    }
    case 12:
        if (moby_state_entered(m) != 0)
            enemy_1be3_die_us(m);
        break;
    }
    enemy_1be3_tick_timers(m);
}
/* localdecomp:end func_L23_003B3EB0 */
