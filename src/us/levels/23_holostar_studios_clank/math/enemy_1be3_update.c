#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/globals_system.h"
#include "structs/gameplay_types.h"
#include "structs/math_types.h"

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 pad34[0x160 - 0x34];
    /* 0x160 */ u8 hit_block[0xC0];
    /* 0x220 */ PathMeasureLengthsView unk_220;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 pad236[0x2C0 - 0x236];
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ u8 pad2C8[4];
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ u8 pad2D0[0x2E0 - 0x2D0];
    /* 0x2E0 */ s32 path_index;
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ s32 counter;
    /* 0x2EC */ f32 unk_2EC;
    /* 0x2F0 */ u8 pad2F0[0x300 - 0x2F0];
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ u8 pad308[0x320 - 0x308];
    /* 0x320 */ PathMeasureLengthsView pos;
    /* 0x330 */ PathMeasureLengthsView unk_330;
} Vars;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ PathMeasureLengthsView pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 pad21[3];
    /* 0x24 */ Enemy1be3Class *cls;
    /* 0x28 */ u8 pad28[0xC];
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 pad36[0xC];
    /* 0x42 */ u8 prev_seq;
    /* 0x43 */ u8 cur_seq;
    /* 0x44 */ u8 pad44[4];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 pad4C[0x14];
    /* 0x60 */ u8 anim_flags;
    /* 0x61 */ u8 pad61[7];
    /* 0x68 */ Vars *vars;
    /* 0x6C */ u8 pad6C[0x29];
    /* 0x95 */ u8 state2;
    /* 0x96 */ u8 pad96[2];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 pad9C[0x20];
    /* 0xBC */ u8 class_byte;
    /* 0xBD */ u8 padBD[0x3B];
    /* 0xF8 */ f32 angle;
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
extern struct PathTable *path_table_holostar_l23_us[];
extern s32 level_chunk_is_current_at(void *);
extern void moby_sounds_stop(void *, s32);
extern void enemy_1be3_sense(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern f32 moby_anim_frame_number(void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void enemy_1be3_stand(unsigned char *);
extern void enemy_1be3_jump_step(char *, float);
extern void enemy_1be3_attack_damage(u8 *);
extern void enemy_1be3_tick_timers(void *);
extern void enemy_1be3_die_us(u8 *);
extern void enemy_1be3_group_alert(u8 *);
extern s32 enemy_knockback_update(void *, void *);
extern f32 dist2_xy(void *, void *);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void enemy_1be3_move_us(void *, void *, int, float, float);

/* Main update of the class 0x1BE3 enemy: applies orders from its group, then runs its states:
   idle, wandering, keeping its distance, jumping, attacking, knockback and death. */
void enemy_1be3_update_us(Enemy1be3Moby *m)
{
    Vars *v;
    f32 a;
    f32 d;

    if (level_chunk_is_current_at(&m->pos) == 0)
        return;
    v = m->vars;
    if (game_mode_current_holostar_us == 2) {
        m->collision = 0;
        m->flags = (m->flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
    } else {
        m->flags &= 0xFFBE;
        m->flags |= m->cls->unk_44 & 0x1000;
        m->collision = m->cls->unk_10;
    }
    enemy_1be3_sense(m);
    switch (m->state2) {
    case 2:
        if (v->unk_234 == 1) {
            moby_set_state(m, 7, 4);
            enemy_1be3_group_alert(m);
        }
        break;
    case 3:
        if (moby_substate_entered(m) != 0)
            v->unk_2C4 = 600;
        if (v->unk_234 == 1) {
            moby_set_state(m, 7, 4);
            enemy_1be3_group_alert(m);
        }
        if (v->unk_2C4 <= 0)
            moby_set_state(m, 4, 2);
        break;
    case 4:
        if (v->unk_234 == 0)
            moby_set_state(m, 6, 3);
        break;
    case 5:
        if (moby_substate_entered(m) != 0)
            enemy_1be3_group_alert(m);
        break;
    }
    switch (m->state) {
    case 1:
        if (moby_state_entered(m) != 0) {
            m->collision = 0;
            m->flags = (m->flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0 || (m->cur_seq == 1 && (m->anim_flags & 2) && m->prev_seq == m->cur_seq)) {
            if (m->cur_seq != 0)
                moby_anim_blend_us(m, 0, rand_below_us(m->cls->unk_48[0x10]), 10);
            v->unk_2C0 = rand_int_us(0xB4, 0x168);
        }
        if (v->unk_2C0 == 0) {
            v->unk_2C0 = -1;
            if (m->cur_seq != 1)
                moby_anim_blend_us(m, 1, 0, 10);
        }
        if (v->unk_2E4 != 0)
            moby_set_state(m, 5, 2);
        enemy_1be3_stand(m);
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 3)
                moby_anim_blend_us(m, 3, rand_below_us(m->cls->unk_54[0x10]), 10);
            v->unk_2C0 = rand_int_us(0x168, 0x1E0);
            v->pos = m->pos;
        }
        if (v->unk_2C0 == 0) {
            v->unk_2C0 = -1;
            if (m->cur_seq != 1)
                moby_anim_blend_us(m, 1, 0, 10);
        }
        if (m->cur_seq == 1) {
            if ((m->anim_flags & 2) && m->prev_seq == m->cur_seq) {
                if (m->prev_seq != 3)
                    moby_anim_blend_us(m, 3, rand_below_us(m->cls->unk_54[0x10]), 10);
                v->unk_2C0 = rand_int_us(0x168, 0x1E0);
            }
            enemy_1be3_stand(m);
        } else {
            a = fast_atan2_us(v->pos.x - m->pos.x, v->pos.y - m->pos.y);
            enemy_1be3_move_us(m, &v->pos, 1, a, 0.0f);
            d = dist2_xy(&m->pos, &v->pos);
            if (d < enemy_1be3_arrive_radius_us * enemy_1be3_arrive_radius_us) {
                if (v->path_index >= 0) {
                    struct PathTable *t = path_table_holostar_l23_us[v->path_index];
                    v->pos = *(((PathMeasureLengthsView *)&t->pts) + v->counter);
                    v->counter++;
                    if (v->counter >= t->count)
                        v->counter = 0;
                } else {
                    a = rand_angle_us();
                    v->pos.x = fast_cos_us(a) * v->unk_2EC;
                    v->pos.y = fast_sin_us(a) * v->unk_2EC;
                    v->pos.z = 0.0f;
                    vec_add_ab(&v->pos, &v->pos, &v->unk_330);
                }
            }
        }
        break;
    case 6:
        if (moby_state_entered(m) != 0 || v->unk_2C0 <= 0) {
            if (m->cur_seq != 1)
                moby_anim_blend_us(m, 1, 0, 6);
        }
        if (m->cur_seq == 1) {
            if ((m->anim_flags & 2) && m->prev_seq == m->cur_seq) {
                if (m->prev_seq != 0)
                    moby_anim_blend_us(m, 0, rand_below_us(m->cls->unk_48[0x10]), 6);
                v->unk_2C0 = rand_int_us(0x3C, 0xB4);
            }
        }
        enemy_1be3_stand(m);
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 4)
                moby_anim_blend_us(m, 4, rand_below_us(m->cls->unk_58[0x10]), 6);
        }
        a = fast_atan2_us(m->pos.x - v->unk_220.x, m->pos.y - v->unk_220.y);
        v->pos.x = fast_cos_us(a) * enemy_1be3_keep_distance_us;
        v->pos.y = fast_sin_us(a) * enemy_1be3_keep_distance_us;
        v->pos.z = 0.0f;
        vec_add_ba(&v->pos, &v->pos, &v->unk_220);
        enemy_1be3_move_us(m, &v->pos, 2, 0.0f, 0.0f);
        d = dist2_xy(&m->pos, &v->pos);
        if (d < enemy_1be3_arrive_radius_us * enemy_1be3_arrive_radius_us)
            moby_set_state(m, 8, -1);
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            v->unk_2CC = 3;
            v->unk_300 = enemy_1be3_windup_frames_us;
            v->unk_304 = 0;
            if (m->cur_seq != 0)
                moby_anim_blend_us(m, 0, rand_below_us(m->cls->unk_48[0x10]), v->unk_300 >> 1);
        }
        if (v->unk_300 <= 0 && v->unk_2CC == 3) {
            v->unk_2CC = 1;
            if (m->cur_seq != 5)
                moby_anim_blend_us(m, 5, 0, 6);
        }
        if (m->cur_seq == 5 && m->prev_seq == m->cur_seq) {
            f32 f = moby_anim_frame_number(m);
            if (anim_frame_reached_us(m, 2.0f) != 0) {
                a = fast_atan2_us(m->pos.x - v->unk_220.x, m->pos.y - v->unk_220.y);
                v->pos.x = fast_cos_us(a) * enemy_1be3_leap_standoff_us;
                v->pos.y = fast_sin_us(a) * enemy_1be3_leap_standoff_us;
                v->pos.z = 0.0f;
                vec_add_ab(&v->pos, &v->pos, &v->unk_220);
                v->pos.z = raycast_down_height_us(&v->pos, 0, 0, 0.5f);
                if (fabs_asm(v->pos.z - m->pos.z) > 1.0f)
                    v->pos = m->pos;
            }
            if (2.0f <= f && f <= 9.0f)
                enemy_1be3_jump_step(m, (f - 2.0f) / 7.0f);
            else
                enemy_1be3_stand(m);
        } else {
            enemy_1be3_stand(m);
        }
        if (m->cur_seq == 5 && anim_frame_reached_us(m, 28.0f) != 0)
            moby_set_state(m, 9, -1);
        enemy_1be3_attack_damage(m);
        break;
    case 9:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 6)
                moby_anim_blend_us(m, 6, 0, 6);
            v->pos = m->pos;
            m->class_byte = 0;
        }
        if (anim_frame_reached_us(m, 35.0f) != 0) {
            a = angle_add_us(m->angle, 3.1415927f);
            v->pos.x = fast_cos_us(a) * 2.0f;
            v->pos.y = fast_sin_us(a) * 2.0f;
            v->pos.z = 0.0f;
            vec_add_ab(&v->pos, &v->pos, &m->pos);
            v->pos.z = raycast_down_height_us(&v->pos, 0, 0, 0.5f);
            if (fabs_asm(v->pos.z - m->pos.z) > 1.0f)
                v->pos = m->pos;
        }
        d = moby_anim_frame_number(m);
        if (35.0f <= d && d <= 49.0f)
            enemy_1be3_jump_step(m, (d - 35.0f) / 14.0f);
        else
            enemy_1be3_stand(m);
        if (anim_frame_reached_us(m, 56.0f) != 0) {
            if (v->unk_304 != 0)
                moby_set_state(m, 10, -1);
            else
                moby_set_state(m, 7, -1);
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0 && m->cur_seq != 2)
            moby_anim_blend_us(m, 2, 0, 6);
        if (m->prev_seq == m->cur_seq && (m->anim_flags & 2))
            moby_set_state(m, 7, -1);
        enemy_1be3_move_us(m, &m->pos, 0, fast_atan2_us(v->unk_220.x - m->pos.x, v->unk_220.y - m->pos.y), 0.0f);
        break;
    case 11: {
        s32 r = enemy_knockback_update(m, v->hit_block);
        if (v->unk_30 <= 0.0f || (r & 1) != 0) {
            moby_set_state(m, 12, 5);
        } else if ((r & 2) != 0) {
            if (m->state2 == 4)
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
