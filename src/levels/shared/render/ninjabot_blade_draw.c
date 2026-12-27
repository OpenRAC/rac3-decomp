#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/level_24.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l06_001dea4c.h"
#include "names/levels/single/d_l06_001dedd8.h"
#include "names/levels/single/d_l06_001e8458.h"
#include "names/levels/single/d_l06_0021b860.h"
#include "names/levels/single/d_l06_0021cb00.h"
#include "names/variants/levels/shared/render/ninjabot_blade_draw.h"
#include "structs/spline.h"
#include "pvars/shared_render.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_render_records.h"
#include "structs/render_types.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L06_0034A2B8 */
__asm__(".extern D_L24_001DD598, 4");
__asm__(".extern D_L24_001DD59C, 4");
__asm__(".extern D_L24_001DD5A0, 4");
__asm__(".extern D_L24_001DD5A4, 4");
__asm__(".extern D_L24_001DD5A8, 4");
__asm__(".extern D_L24_001DD5AC, 4");
__asm__(".extern D_L24_001DD5B0, 4");
__asm__(".extern D_L24_001DD5B4, 4");
extern u32 side_fighter_joint6_glow_color;
extern f32 side_fighter_joint6_glow_size;
extern f32 side_fighter_joint6_glow_offset;
extern u32 side_fighter_joint7_glow_color;
extern f32 side_fighter_joint7_glow_size;
extern f32 side_fighter_joint7_glow_offset;
extern u32 side_fighter_joint5_glow_color;
extern f32 side_fighter_joint5_glow_size;
extern void fx_beam(void *, void *, u32, s32, u32, u32, u32, u32, f32, f32, f32);
extern void fx_trail(void *, s32, void *, void *, s32, s32, f32, s32, s32, s32);
__asm__(".extern D_L06_001DD294, 4");
extern u32 ninjabot_beam_texture;
extern void moby_joint_matrix(void *, s32, void *);
__asm__(".extern D_L06_001DD298, 4");
extern s32 ninjabot_trail_capacity;
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
__asm__(".extern D_L24_001DF51C, 4");
extern u8 *moby_array_insomniac_museum;
extern void ninjabot_blade_draw(struct Moby *);

/* Draw callback for the Ninjabot's weapon effects: two camera-facing beams between pairs of the
   moby's points 0-3, each drawn wide and then narrow with a scrolling texture, and a ribbon
   trail through the places recorded in the pvars. */
void ninjabot_blade_draw(struct Moby *moby) {
    struct NinjabotBladeVars *pvars = moby->pvar;
    f32 first_beam_start[4];
    f32 second_beam_start[4];
    f32 first_beam_end[4];
    f32 second_beam_end[4];
    f32 joint_matrix[16];
    f32 offset[4];
    f32 scroll;
    u8 *trail_offsets;
    scroll = pvars->scroll - 0.1f;
    pvars->scroll = scroll;
    if (scroll <= -8.0f) {
        pvars->scroll = scroll + 8.0f;
    }
    moby_point_position(moby, 0, first_beam_start);
    moby_point_position(moby, 2, second_beam_start);
    moby_point_position(moby, 1, first_beam_end);
    moby_point_position(moby, 3, second_beam_end);
    trail_offsets = &pvars->unk_6C0;
    moby_joint_matrix(moby, 1, joint_matrix);
    *(vu0_q *)offset = *(vu0_q *)joint_matrix;
    vec_set_length(offset, offset, -2.25f);
    *(vu0_q *)&pvars->unk_6D0 = *(vu0_q *)offset;
    pvars->unk_6D0.w = 1.0f;
    *(vu0_q *)offset = *(vu0_q *)joint_matrix;
    vec_set_length(offset, offset, 0.45f);
    *(vu0_q *)&pvars->unk_6C0 = *(vu0_q *)offset;
    pvars->unk_6C0.w = 1.0f;
    fx_beam(first_beam_start, first_beam_end, ninjabot_beam_texture, 1, pvars->unk_8F0, pvars->unk_8F0, pvars->unk_8F0, pvars->unk_8F0, 0.08f, 0.75f, pvars->scroll);
    fx_beam(second_beam_start, second_beam_end, ninjabot_beam_texture, 1, pvars->unk_8F0, pvars->unk_8F0, pvars->unk_8F0, pvars->unk_8F0, 0.08f, 0.75f, pvars->scroll);
    fx_beam(first_beam_start, first_beam_end, ninjabot_beam_texture, 1, pvars->unk_8F4, pvars->unk_8F4, pvars->unk_8F4, pvars->unk_8F4, 0.035f, 0.75f, pvars->scroll);
    fx_beam(second_beam_start, second_beam_end, ninjabot_beam_texture, 1, pvars->unk_8F4, pvars->unk_8F4, pvars->unk_8F4, pvars->unk_8F4, 0.035f, 0.75f, pvars->scroll);
    fx_trail(trail_offsets, ninjabot_trail_capacity, pvars->unk_2C0, pvars->unk_4C0, pvars->unk_8DC, pvars->steps, pvars->color0, pvars->color1, pvars->tex, 5);
}
/* localdecomp:end func_L06_0034A2B8 */

/* localdecomp:start func_L06_0034A538 */
__asm__(".extern D_L24_001DD598, 4");
__asm__(".extern D_L24_001DD59C, 4");
__asm__(".extern D_L24_001DD5A0, 4");
__asm__(".extern D_L24_001DD5A4, 4");
__asm__(".extern D_L24_001DD5A8, 4");
__asm__(".extern D_L24_001DD5AC, 4");
__asm__(".extern D_L24_001DD5B0, 4");
__asm__(".extern D_L24_001DD5B4, 4");
__asm__(".extern D_L24_001DD590, 4");
extern u32 side_fighter_beam_texture;
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern void matrix_from_angles_xyz(void *, void *);
__asm__(".extern D_L06_001DD298, 4");
__asm__(".extern D_L24_001DF51C, 4");
extern void ninjabot_trail_record(void *);

/* Records the moby's point 1 into the ring of trail places in the pvars. When +0x8E8 is 2 or
   more it first adds an in-between place, turned halfway from the previous one about the moby's
   position, so that a fast swing draws as a curve. */
void ninjabot_trail_record(void *self) {
    struct Moby *moby = self;
    struct NinjabotTrailRecordVars *pvars = moby->pvar;
    f32 blade_point[4];
    f32 joint_matrix[16];
    s32 zero_angles[4];
    f32 new_offset[4];
    f32 last_offset[4];
    f32 mid_offset[4];
    s32 last_index;
    s32 capacity;
    s32 one_back;
    pvars->unk_900 = 0.0f;
    moby_point_position(moby, 1, blade_point);
    moby_joint_matrix(moby, 1, joint_matrix);
    if (pvars->unk_900 == 0.0f) {
        s32 capacity = ninjabot_trail_capacity;
        pvars->unk_8DC = (pvars->unk_8DC + 1) % capacity;
        if (pvars->unk_8EC < capacity) {
            pvars->unk_8EC = pvars->unk_8EC + 1;
        }
    }
    zero_angles[0] = 0;
    zero_angles[1] = 0;
    zero_angles[2] = 0;
    zero_angles[3] = 0;
    if (pvars->unk_8E8 >= 2) {
        capacity = ninjabot_trail_capacity;
        one_back = capacity - 1;
        last_index = (pvars->unk_8DC + one_back) % capacity;
        vec_sub_ab(new_offset, blade_point, &moby->position);
        vec_sub_ba(last_offset, (u8 *)&pvars->unk_00[704] + last_index * 16, &moby->position);
        dir_turn_towards(mid_offset, last_offset, new_offset, 0, 0.5f);
        matrix_from_angles_xyz((u8 *)&pvars->unk_00[1216] + pvars->unk_8DC * 16, zero_angles);
        vec_add_ba((u8 *)&pvars->unk_00[704] + pvars->unk_8DC * 16, mid_offset, &moby->position);
        pvars->unk_8DC = (pvars->unk_8DC + 1) % ninjabot_trail_capacity;
    }
    matrix_from_angles_xyz((u8 *)&pvars->unk_00[1216] + pvars->unk_8DC * 16, zero_angles);
    ((vu0_q *)&pvars->unk_00[704])[pvars->unk_8DC] = *(vu0_q *)blade_point;
}
/* localdecomp:end func_L06_0034A538 */

/* localdecomp:start func_L06_0034A6C8 */
extern s32 coll_line(void *, void *, s32, void *, s32);

/*
 * Tests for collision 3 units to either side of the moby (along its matrix axis), from 2 units
 * above its position. Returns 1 if the positive side is blocked, else 2 if the negative side is
 * blocked, else 0.
 */
s32 ninjabot_side_wall_check(struct Moby *moby) {
    vu0_v4 start;
    vu0_v4 end;

    *(vu0_q *)&start = *(vu0_q *)&moby->position;
    start.z += 2.0f;
    vec_set_length(&end, &moby->matrix[1], 3.0f);
    vec_add_ab(&end, &start, &end);
    if (coll_line(&start, &end, 0, moby, 0) != 0) {
        return 1;
    }
    vec_set_length(&end, &moby->matrix[1], -3.0f);
    vec_add_ab(&end, &start, &end);
    if (coll_line(&start, &end, 0, moby, 0) != 0) {
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L06_0034A6C8 */

/* localdecomp:start func_L06_0034A7A8 */
extern struct Hero hero;
extern LevelAreaList *level_areas;
extern Cuboid *level_cuboids_phoenix_attack;
extern s32 coll_hit_moby __attribute__((section(".data")));
extern vu0_q coll_hit_point_phoenix_attack;
extern void *map_path_table[];
extern f32 ninjabot_jump_height;
__asm__(".extern D_L06_001DD298, 4");
__asm__(".extern D_L06_001DD290, 4");
extern void ninjabot_post_update_0034A7A8(void *);
extern void timer_tick_short(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_remove(void *);
extern f32 moby_anim_frame_number(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern f32 approach_float(void *, f32, f32);
extern void approach_eased(void *, f32, void *, f32, f32, f32);
extern s32 level_chunk_is_current_at(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void nav_goal_set_moby(void *, void *, void *);
extern void walker_step_facing_point(void *, void *);
extern s32 walker_move_by(void *, void *);
extern s32 walker_turn_towards(void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern void walker_frame_move_to(void *, void *);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 ninjabot_side_wall_check(struct Moby *);
extern s32 ninjabot_pre_update(struct Moby *);
extern void ninjabot_die(struct Moby *, s32);
extern void ninjabot_throw(void *, void *, void *, void *, s32, s32, f32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 vec_move_towards(void *, void *, f32);
extern s32 anim_frame_reached(void *, f32);
extern s32 nav_goal_update(void *, void *, s32, s32);
#include "vu0.h"

typedef struct {
    /* 0x000 */ u8 pad_00[0x980];
    /* 0x980 */ vu0_q unk_980;
} NinjabotBladeDrawData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 *unk_40;
} NinjabotBladeDrawLevelAreas;


/*
 * Per-frame update of the Ninjabot. After the shared checks (which may remove it) it reacts to
 * hits, then picks the next state and animation from its AI mode, and runs the current state:
 * walking, jumping between points, attacking and throwing.
 */
void ninjabot_update(struct Moby *moby) {
    WalkerThrowerUpdateView sp90;
    WalkerThrowerUpdateView spA0;
    WalkerThrowerUpdateView spB0;
    WalkerThrowerUpdateView spC0;
    WalkerThrowerUpdateView spD0;
    WalkerThrowerUpdateView spE0;
    WalkerThrowerUpdateView spF0;
    WalkerThrowerUpdateView sp100;
    WalkerThrowerUpdateView sp110;
    f32 attack_frame;
    f32 drop_step_after_turn;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_13;
    f32 temp_f0_14;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 rise_frame;
    f32 rise_step;
    f32 rise_step_after_turn;
    f32 drop_frame;
    f32 drop_step;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f14_3;
    f32 wander_angle;
    f32 first_point_distance;
    f32 temp_f20_3;
    f32 wander_distance;
    f32 var_f0;
    f32 drop_speed;
    s32 *path;
    s32 temp_a0_10;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 dodge_side;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 trail_capacity;
    s32 temp_a1_4;
    s32 trail_slots;
    s32 temp_a3;
    s32 prev_trail_offset;
    s32 start_keyframe;
    s32 trail_offset;
    s32 damage_flags;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_10;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_a1_5;
    s32 var_a1_6;
    s32 var_a1_7;
    s32 var_a1_8;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_condition_bit;
    s32 var_condition_bit_2;
    s32 var_condition_bit_3;
    s32 var_condition_bit_4;
    s32 var_condition_bit_5;
    s32 var_condition_bit_6;
    s32 var_condition_bit_7;
    s32 var_condition_bit_8;
    s32 var_condition_bit_9;
    s32 var_s2;
    u8 temp_a0;
    u8 temp_v0_2;
    u8 temp_v1;
    u8 temp_v1_3;
    u8 temp_v1_4;
    u8 temp_v1_5;
    u8 sequence;
    void *temp_a1_2;
    void *target_moby;
    void *moby_position;
    void *cuboid_position;
    void *temp_s0_11;
    void *temp_s0_12;
    void *temp_s0_13;
    void *temp_s0_14;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *temp_s1_2;
    void *target_position;
    void *temp_s1_4;
    void *throw_target;
    void *temp_s1_6;
    void *temp_s1_7;
    void *temp_s3;
    void *temp_s4;
    NinjabotPvarsRecord *pvars;
    void *temp_s7_2;
    void *temp_v0_7;
    struct Moby *ratchet;
    struct Moby *temp_v0_9;
    void *temp_v1_6;
    void *var_a0_2;
    void *var_a0_3;
    void *goal;
    void *var_s0;
    void *var_s1;

    pvars = moby->pvar;
    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    if ((pvars->start_hidden != 0) && (moby->state == 0x25)) {
        return;
    }
    if ((ninjabot_pre_update((u8 *)moby) != 0) || (((NinjabotPvars *)pvars)->d[0x908/8] != 0)) {
        moby_remove(moby);
        return;
    }
    if ((pvars->damage.health > 0.0f) && (hero.health <= 0) && (moby->anim_flags & 2) && (moby->behavior != 4)) {
        if (moby->cur_seq != 0x12) {
            moby_anim_blend(moby, 0x12, 0, 8);
        }
        moby_set_state(moby, 0x18, 4);
        if ((void *)hero.attacker == moby) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
            moby_set_state(moby, 0x19, -1);
        }
    }
    if ((pvars->reaction.death_sequence == 0xFF) && (pvars->damage.health <= 0.0f)) {
        if ((moby->group != 0xFF) && (moby->class_byte == 0)) {
            alert_group_e81e0(moby->group, 0);
            moby->class_byte = 0;
        }
        ninjabot_die(((u8 *)moby), 0);
        explosion_spawn(&moby->position, 0, 0xA, 0xA, 0xA, 0xA, 0xF, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
        return;
    }
    damage_flags = (pvars->damage.infected != 0) ? 0x10001 : 1;
    /* First switch: choose the next state from the AI mode. */
    switch (moby->behavior) {
    case 0:
        if ((pvars->wait_group != -1) && (moby_group_count(pvars->wait_group, -1, 1) != 0)) {
            break;
        }
        if ((pvars->target_valid == 1) && (((s32 (*)(void *))timer_tick_short)(pvars->ninjabot_react_delay) != 0)) {
            moby_set_state(moby, 0xB, 2);
            if (moby->cur_seq != 0xB) {
                moby_anim_blend(moby, 0xB, 0, (s32)(((rand_range(6.0f, 12.0f) * 5.0f) + 2.0f) / 6.0f));
            }
            if ((pvars->unk_930 != 0) && (pvars->start_path_index == -1)) {
                moby_set_state(moby, 0xA, 2);
                if (moby->cur_seq != 0xE) {
                    moby_anim_blend(moby, 0xE, 0, 8);
                }
            }
            if (pvars->dodge_side != 0) {
                s32 r = ninjabot_side_wall_check((u8 *)moby);
                if (r == 1) {
                    if (moby->cur_seq != 4) {
                        moby_anim_blend(moby, 4, 0, 8);
                    }
                    moby_set_state(moby, 0x1D, 2);
                    pvars->dodge_side = 2;
                } else if (r == 2) {
                    if (moby->cur_seq != 3) {
                        moby_anim_blend(moby, 3, 0, 8);
                    }
                    moby_set_state(moby, 0x1E, 2);
                    pvars->dodge_side = 1;
                }
            }
            if (pvars->jump_cuboid_index != -1) {
                moby_set_state(moby, 0x11, 2);
                if (moby->cur_seq != 7) {
                    moby_anim_blend(moby, 7, 0, 8);
                }
            }
            {
            s32 n = pvars->area_index;
            if ((n != -1) && (level_areas->e[n].cnt != 0)) {
                moby_set_state(moby, 0xB, 2);
                if (moby->cur_seq != 0xB) {
                    moby_anim_blend(moby, 0xB, 0, (s32)(((rand_range(6.0f, 12.0f) * 5.0f) + 2.0f) / 6.0f));
                }
            }
            }
            if (pvars->unk_90C != 0) {
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x1F, 2);
            }
            if (pvars->unk_94C != 0) {
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x20, 2);
            }
        } else if ((pvars->ninjabot_alerted != 0) && (((s32 (*)(void *))timer_tick_short)(pvars->ninjabot_react_delay) != 0)) {
            if (moby->state == 2) {
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x20, 2);
            } else {
                moby_set_state(moby, 8, 1);
            }
            pvars->ninjabot_alerted = 0;
            if (pvars->ninjabot_give_up_timer < 0xFA) {
                pvars->ninjabot_give_up_timer = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->target_valid == 1) {
            moby_set_state(moby, 0xB, 2);
            if (moby->cur_seq != 0xB) {
                moby_anim_blend(moby, 0xB, 0, 8);
            }
            if (moby->state == 2) {
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x20, 2);
            }
        }
        break;
    case 2:
        if ((pvars->target_valid != 1) && (moby_substate_entered(moby) == 0) && (moby->state != 0x20)) {
            if (moby->cur_seq != 0x11) {
                moby_anim_blend(moby, 0x11, 0, 8);
            }
            moby_set_state(moby, 8, 1);
            pvars->ninjabot_give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        {
        s32 r = enemy_knockback_update(moby, &pvars->reaction.pulse.timer);
        if (r & 1) {
            if ((moby->group != 0xFF) && (moby->class_byte == 0)) {
                alert_group_e81e0(moby->group, 0);
                moby->class_byte = 0;
            }
            ninjabot_die(((u8 *)moby), 0);
            explosion_spawn(&moby->position, 0, 0xA, 0xA, 0xA, 0xA, 0xF, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove(moby);
            return;
        }
        if (r & 2) {
            if (pvars->target_valid == 1) {
                if (pvars->jump_cuboid_index != -1) {
                    moby_set_state(moby, 0x11, 2);
                    if (moby->cur_seq != 7) {
                        moby_anim_blend(moby, 7, 0, 7);
                    }
                } else {
                    moby_set_state(moby, 0xE, 2);
                    if (moby->cur_seq != 6) {
                        moby_anim_blend(moby, 6, 0, 7);
                    }
                }
            } else {
                if (moby->cur_seq != 0x11) {
                    moby_anim_blend(moby, 0x11, 0, 8);
                }
                moby_set_state(moby, 8, 1);
                pvars->ninjabot_give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        if ((pvars->reaction.death_sequence == 0xFF) && (pvars->damage.health <= 0.0f)) {
            if ((moby->group != 0xFF) && (moby->class_byte == 0)) {
                alert_group_e81e0(moby->group, 0);
                moby->class_byte = 0;
            }
            ninjabot_die(((u8 *)moby), 0);
            explosion_spawn(&moby->position, 0, 0xA, 0xA, 0xA, 0xA, 0xF, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove(moby);
            return;
        }
        }
        break;
    }
    /* Second switch: run the current state. */
    switch (moby->state) {
                        case 1:
                        case 2:
                            break;
                        case 3:                     /* switch 2 */
                            if (moby->anim_flags & 2) {
                                if (moby->cur_seq != 9) {
                                    moby_anim_blend(moby, 9, 0, 0);
                                }
                                moby_set_state(moby, 4, -1);
                            }
                            break;
                        case 4:                     /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                walker_set_params(moby, 0.0032000002f, 0.040000003f, 0.010053097f, 0.25132743f);
                                wander_angle = rand_angle();
                                wander_distance = rand_range(7.0f, 8.0f);
                                qzero(&pvars->wander_x);
                                pvars->wander_x = fast_cos(wander_angle) * wander_distance;
                                pvars->wander_y = fast_sin(wander_angle) * wander_distance;
                                vec_add_ab(&pvars->wander_x, pvars->pad_910, &pvars->wander_x);
                            }
                            vec_set_length(&sp90, moby->matrix, 3.0f);
                            vec_add_ab(&sp90, &sp90, &moby->position);
                            walker_step_facing_point(moby, &sp90);
                            walker_turn_towards(moby, fast_atan2(pvars->wander_x - moby->position.x, pvars->wander_y - moby->position.y));
                            if (vec_distance_xy(&moby->position, &pvars->wander_x) < 0.5f) {
                                moby_set_state(moby, 7, -1);
                                if (moby->cur_seq != 1) {
                                    moby_anim_blend(moby, 1, 1, 0xA);
                                }
                            }
                            break;
                        case 5:                     /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                moby_position = &moby->position;
                                walker_set_params(moby, 0.0032000002f, 0.040000003f, 0.0050265486f, 0.25132743f);
                                path = map_path_table[pvars->patrol_path_index];
                                first_point_distance = vec_distance_xy(moby_position, ((SplinePath *) path)->points);
                                if (vec_distance_xy(moby_position, (u8 *)path + (*path * 0x10)) < first_point_distance) {
                                    walker_set_path(moby, path, 0, *path - 1);
                                } else {
                                    walker_set_path(moby, path, *path - 1, 0);
                                }
                            }
                            if (walker_follow_path_by_index(moby, pvars->patrol_path_index) != 0) {
                                moby_set_state(moby, 7, -1);
                                if (moby->cur_seq != 1) {
                                    moby_anim_blend(moby, 1, 6, 3);
                                }
                            }
                            break;
                        case 6:                     /* switch 2 */
                            moby_state_entered(moby);
                            if ((anim_frame_reached(moby, 8.0f) != 0) && (moby->prev_seq == 0xA)) {
                                if (moby->cur_seq != 1) {
                                    moby_anim_blend(moby, 1, 6, 3);
                                }
                                moby_set_state(moby, 7, -1);
                                break;
                            }
                            break;
                        case 7:                     /* switch 2 */
                            if ((anim_frame_reached(moby, 61.0f) != 0) && (moby->prev_seq == 1)) {
                                if (moby->cur_seq != 6) {
                                    moby_anim_blend(moby, 6, 0, 0xA);
                                }
                                moby_set_state(moby, 4, -1);
                                if (pvars->patrol_path_index != -1) {
                                    moby_set_state(moby, 5, -1);
                                    if (moby->cur_seq != 6) {
                                        moby_anim_blend(moby, 6, 0, 0xA);
                                    }
                                }
                            }
                            break;
                        case 8:                     /* switch 2 */
                            if (moby->anim_flags & 2) {
                                if (moby->cur_seq != 6) {
                                    moby_anim_blend(moby, 6, 0, 5);
                                }
                                moby_set_state(moby, 4, -1);
                                break;
                            }
                            break;
                        case 36:                    /* switch 2 */
                            if (moby->prev_seq == 0x1B) {
                                attack_frame = moby_anim_frame_number(moby);
                                if ((attack_frame > 8.0f) && (attack_frame < 24.0f)) {
                                    f32 d = vec_distance_xy(&moby->position, &pvars->unk_220);
                                    vec_set_length(&spB0, moby->matrix, (d - 1.25f) * 0.0625f);
                                    vec_add_ba(&sp90, &moby->position, &spB0);
                                    if (attack_frame < 20.0f) {
                                        walker_turn_towards(moby, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y));
                                    }
                                }
                                if (attack_frame > 16.0f) {
                                    moby_point_position(moby, 0, &spB0);
                                    moby_point_position(moby, 1, &spC0);
                                    trail_capacity = ninjabot_trail_capacity;
                                    prev_trail_offset = ((pvars->trail_index - 2 + trail_capacity) % trail_capacity) * 0x10;
                                    vec_sub_ab(&spD0, ((u8 *)pvars) + 0x2C0 + pvars->trail_index * 0x10, ((u8 *)pvars) + 0x2C0 + prev_trail_offset);
                                    vec_set_length(&spD0, &spD0, 1.1f);
                                    spD0.f[2] = 1.0f;
                                    spD0.f[3] = 5627.925f;
                                    damage_info_fill(&spE0, moby, damage_flags, (f32) pvars->damage.damage, &spD0);
                                    spF0.c[9] = 1;
                                    spF0.uh[5] = *(u16 *)&moby->oclass;
                                    spF0.c[8] = 0;
                                    ((s32 (*)(void *, void *, s32, void *, void *))coll_line)(&spB0, &spC0, 9, moby, &spE0);
                                    ((s32 (*)(void *, void *, s32, void *, void *))coll_line)(&spB0, ((u8 *)pvars) + 0x2C0 + prev_trail_offset, 9, moby, &spE0);
                                }
                                if ((attack_frame > 8.0f) && (attack_frame < 16.0f)) {
                                    approach_eased(&sp90.f[2], raycast_down_height_front(&moby->position, 0, 0, 0.5f) + 3.5f, &pvars->z_speed, 1.09375f, 0.175f, 0.74375004f);
                                }
                                if (attack_frame == 16.0f) {
                                    pvars->z_speed = 0;
                                }
                                if ((attack_frame > 16.0f) && (attack_frame < 24.0f)) {
                                    approach_eased(&sp90.f[2], raycast_down_height_front(&moby->position, 0, 0, 0.5f), &pvars->z_speed, 0.036458332f, 0.21875f, 0.65625f);
                                }
                                if ((attack_frame > 8.0f) && (attack_frame < 24.0f)) {
                                    vec_sub_ab(&spA0, &sp90, &moby->position);
                                    walker_move_by(moby, &spA0);
                                }
                                if ((anim_frame_reached(moby, 28.0f) != 0) && (hero.health > 0)) {
                                    if ((moby->group != 0xFF) && (pvars->damage.infected == 0)) {
                                        alert_group_e81e0((s32) moby->group, 0);
                                        moby->class_byte = 0U;
                                    }
                                    if (rand_below(2) != 0) {
                                        if (moby->cur_seq != 4) {
                                            moby_anim_blend(moby, 4, 0, 6);
                                        }
                                        moby_set_state(moby, 0x1B, -1);
                                    } else {
                                        if (moby->cur_seq != 3) {
                                            moby_anim_blend(moby, 3, 0, 6);
                                        }
                                        moby_set_state(moby, 0x1C, -1);
                                    }
                                    break;
                                }
                            }
                            break;
                        case 26:                    /* switch 2 */
                            if (moby->prev_seq == 5) {
                                f32 t = moby_anim_frame_number(moby);
                                if ((t > 8.0f) && (t < 24.0f)) {
                                    vec_set_length(&spB0, moby->matrix, -0.09375f);
                                    vec_add_ba(&sp90, &moby->position, &spB0);
                                    walker_turn_towards(moby, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y));
                                }
                                if ((t > 8.0f) && (t < 16.0f)) {
                                    approach_eased(&sp90.f[2], raycast_down_height_front(&moby->position, 0, 0, 0.5f) + ninjabot_jump_height, &pvars->z_speed, (ninjabot_jump_height * 0.125f) / 1.05f, (ninjabot_jump_height * 0.125f) / 2.1f, ninjabot_jump_height * 0.125f);
                                }
                                if (t == 16.0f) {
                                    pvars->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 24.0f)) {
                                    f32 h = 0.5f;
                                    approach_eased(&sp90.f[2], raycast_down_height_front(&moby->position, 0, 0, h), &pvars->z_speed, (ninjabot_jump_height * 0.125f) / 12.0f, (ninjabot_jump_height * 0.125f) * h, ninjabot_jump_height * 0.125f);
                                }
                                if ((t > 8.0f) && (t < 24.0f)) {
                                    vec_sub_ab(&spA0, &sp90, &moby->position);
                                    walker_move_by(moby, &spA0);
                                }
                                if (anim_frame_reached(moby, 34.0f) != 0) {
                                    if (moby->cur_seq != 0x1B) {
                                        moby_anim_blend(moby, 0x1B, 6, 4);
                                    }
                                    moby_set_state(moby, 0x24, -1);
                                }
                            }
                            break;
                        case 27:                    /* switch 2 */
                            if (moby->prev_seq == 4) {
                                f32 t = moby_anim_frame_number(moby);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_set_length(&spB0, &moby->matrix[1], 0.1125f);
                                    vec_add_ba(&sp90, &moby->position, &spB0);
                                    walker_turn_towards(moby, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y));
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    approach_eased(&sp90.f[2], raycast_down_height_front(&moby->position, 0, 0, 0.5f) + 2.0f, &pvars->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pvars->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    approach_eased(&sp90.f[2], raycast_down_height_front(&moby->position, 0, 0, 0.5f), &pvars->z_speed, 0.023809524f, 0.14285715f, 0.2857143f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ab(&spA0, &sp90, &moby->position);
                                    walker_move_by(moby, &spA0);
                                }
                                if (anim_frame_reached(moby, 36.0f) != 0) {
                                    if (moby->cur_seq != 0x10) {
                                        moby_anim_blend(moby, 0x10, 0, 6);
                                    }
                                    moby_set_state(moby, 0x17, -1);
                                    if ((vec_distance_xy(&moby->position, &pvars->unk_220) <= 4.2f) && (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.43633232f)) {
                                        if (moby->cur_seq != 0xF) {
                                            moby_anim_blend(moby, 0xF, 0xA, 5);
                                        }
                                        moby_set_state(moby, 0x12, -1);
                                    }
                                }
                            }
                            break;
                        case 28:                    /* switch 2 */
                            if (moby->prev_seq == 3) {
                                f32 t = moby_anim_frame_number(moby);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_set_length(&spB0, &moby->matrix[1], -0.1125f);
                                    vec_add_ba(&sp90, &moby->position, &spB0);
                                    walker_turn_towards(moby, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y));
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    approach_eased(&sp90.f[2], raycast_down_height_front(&moby->position, 0, 0, 0.5f) + 2.0f, &pvars->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pvars->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    approach_eased(&sp90.f[2], raycast_down_height_front(&moby->position, 0, 0, 0.5f), &pvars->z_speed, 0.023809524f, 0.14285715f, 0.2857143f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ab(&spA0, &sp90, &moby->position);
                                    walker_move_by(moby, &spA0);
                                }
                                if (anim_frame_reached(moby, 36.0f) != 0) {
                                    if (moby->cur_seq != 0x10) {
                                        moby_anim_blend(moby, 0x10, 0, 6);
                                    }
                                    moby_set_state(moby, 0x17, -1);
                                    if ((vec_distance_xy(&moby->position, &pvars->unk_220) <= 4.2f) && (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.43633232f)) {
                                        if (moby->cur_seq != 0xF) {
                                            moby_anim_blend(moby, 0xF, 0xA, 5);
                                        }
                                        moby_set_state(moby, 0x12, -1);
                                    }
                                }
                            }
                            break;
                        case 31:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                ((vu0_v4 *) pvars)[146].w = (f32) moby->rotation.z;
                                pvars->jump_start_z = (f32) moby->position.z;
                            }
                            if (moby->prev_seq == 5) {
                                sp90.q = *(vu0_q *)&moby->position;
                                spA0.q = *(vu0_q *)&moby->position;
                                spA0.f[2] -= 1.0f;
                                sp90.f[2] += 15.0f;
                                if (coll_line(&spA0, &sp90, 0, moby, 0) != 0) {
                                    sp90.q = coll_hit_point_phoenix_attack;
                                }
                                rise_frame = moby_anim_frame_number(moby);
                                if ((rise_frame > 8.0f) && (rise_frame < 24.0f)) {
                                    spB0.q = *(vu0_q *)&moby->position;
                                }
                                if ((rise_frame > 8.0f) && (rise_frame < 16.0f)) {
                                    rise_step = ninjabot_jump_height * 0.125f;
                                    approach_eased(&spB0.f[2], sp90.f[2], &pvars->z_speed, rise_step / 1.05f, rise_step / 2.1f, rise_step * 1.3f);
                                }
                                if (rise_frame == 16.0f) {
                                    pvars->z_speed = 0;
                                    moby->rotation.z = angle_add(moby->rotation.z, 3.1415927f);
                                }
                                if ((rise_frame > 16.0f) && (rise_frame < 24.0f)) {
                                    rise_step_after_turn = ninjabot_jump_height * 0.125f;
                                    approach_eased(&spB0.f[2], sp90.f[2], &pvars->z_speed, rise_step_after_turn / 1.05f, rise_step_after_turn / 2.1f, rise_step_after_turn * 1.3f);
                                }
                                if (rise_frame > 8.0f) {
                                    if (rise_frame < 24.0f) {
                                        approach_float(&moby->rotation.y, 3.1415927f, 0.16755162f);
                                    }
                                }
                                if ((rise_frame > 24.0f) && (pvars->unk_930 == 0)) {
                                    pvars->trail_count = (s32) (pvars->trail_count + 1);
                                }
                                if ((rise_frame > 8.0f) && (rise_frame < 24.0f)) {
                                    vec_sub_ba(&spC0, &spB0, &moby->position);
                                    vec_add_ab(&moby->position, &moby->position, &spC0);
                                }
                                if (anim_frame_reached(moby, 35.0f) != 0) {
                                    if (moby->cur_seq != 8) {
                                        moby_anim_blend(moby, 8, 3, 6);
                                    }
                                    moby_set_state(moby, 0x26, -1);
                                    if ((pvars->unk_94C != 0) && (pvars->target_valid != 1)) {
                                        moby_set_state(moby, 2, 0);
                                        if (moby->cur_seq != 0) {
                                            moby_anim_blend(moby, 0, 0, 8);
                                        }
                                    }
                                }
                            }
                            break;
                        case 32:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                ((vu0_v4 *) pvars)[146].w = (f32) moby->rotation.z;
                                pvars->jump_start_z = (f32) moby->position.z;
                            }
                            if (moby->prev_seq == 5) {
                                drop_speed = ninjabot_jump_height;
                                                                if (fabs_asm(pvars->jump_start_z - raycast_down_height_front((&moby->position), 0, 0, 0.1f)) > 16.0f) {
                                    drop_speed = 6.0f;
                                }
                                sp90.q = *(vu0_q *)&moby->position;
                                spA0.q = *(vu0_q *)&moby->position;
                                spA0.f[2] += 1.0f;
                                sp90.f[2] -= 5.0f;
                                if (coll_line(&spA0, &sp90, 2, moby, 0) != 0) {
                                    sp90.q = coll_hit_point_phoenix_attack;
                                }
                                drop_frame = moby_anim_frame_number(moby);
                                if ((drop_frame > 8.0f) && (drop_frame < 24.0f)) {
                                    spB0.q = *(vu0_q *)&moby->position;
                                }
                                if ((drop_frame > 8.0f) && (drop_frame < 16.0f)) {
                                    drop_step = drop_speed * 0.125f;
                                    approach_eased(&spB0.f[2], sp90.f[2], &pvars->z_speed, drop_step / 1.05f, drop_step / 2.1f, drop_step * 1.4f);
                                }
                                if (drop_frame == 16.0f) {
                                    pvars->z_speed = 0;
                                    moby->rotation.z = angle_add(moby->rotation.z, 3.1415927f);
                                }
                                if ((drop_frame > 16.0f) && (drop_frame < 24.0f)) {
                                    walker_turn_towards(moby, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y));
                                    drop_step_after_turn = drop_speed * 0.125f;
                                    approach_eased(&spB0.f[2], sp90.f[2], &pvars->z_speed, drop_step_after_turn / 1.05f, drop_step_after_turn / 2.1f, drop_step_after_turn * 1.4f);
                                }
                                if (drop_frame > 8.0f) {
                                    if (drop_frame < 24.0f) {
                                        approach_float(&moby->rotation.y, 0.0f, 0.16755162f);
                                    }
                                }
                                if ((drop_frame > 24.0f) && (pvars->unk_930 == 0)) {
                                    pvars->trail_count = (s32) (pvars->trail_count + 1);
                                }
                                if ((drop_frame > 8.0f) && (drop_frame < 24.0f)) {
                                    vec_sub_ab(&spC0, &spB0, &moby->position);
                                    walker_move_by(moby, &spC0);
                                }
                                if (anim_frame_reached(moby, 35.0f) != 0) {
                                    if (moby->cur_seq != 0xF) {
                                        moby_anim_blend(moby, 0xF, 0xA, 7);
                                    }
                                    moby_set_state(moby, 0x12, -1);
                                    if (vec_distance_xy((&moby->position), (&pvars->unk_220)) > 3.0f) {
                                        if (moby->cur_seq != 0x1B) {
                                            moby_anim_blend(moby, 0x1B, 6, 4);
                                        }
                                        moby_set_state(moby, 0x24, -1);
                                    }
                                    if (vec_distance_xy((&moby->position), (&pvars->unk_220)) > 6.0f) {
                                        moby_set_state(moby, 0xB, 2);
                                        if (moby->cur_seq != 0xB) {
                                            moby_anim_blend(moby, 0xB, 0, 8);
                                        }
                                    }
                                }
                            }
                            break;
                        case 29:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                pvars->unk_920 = *(vu0_q *)&moby->matrix[1].x;
                            }
                            if (moby->prev_seq == 4) {
                                f32 t = moby_anim_frame_number(moby);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    f32 k = 0.1125f;
                                    spA0.q = *(vu0_q *)&moby->position;
                                    vec_set_length(&spB0, &pvars->unk_920, 3.0f);
                                    vec_add_ba(&spB0, &moby->position, &spB0);
                                    if (coll_line(&moby->position, &spB0, 0, moby, 0) != 0) {
                                        spB0.q = coll_hit_point_phoenix_attack;
                                    } else {
                                        spB0.q = *(vu0_q *)&moby->position;
                                    }
                                    vec_move_towards(&spA0, &spB0, k + k);
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    approach_eased(&spA0.f[2], pvars->jump_start_z + 2.0f + 2.0f, &pvars->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pvars->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    approach_eased(&spA0.f[2], pvars->jump_start_z + 2.0f + 2.0f, &pvars->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    approach_float(&moby->rotation, 1.5707964f, 0.08377581f);
                                }
                                if ((t > 23.0f) && (pvars->unk_930 == 0)) {
                                    pvars->trail_count++;
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ba(&sp90, &spA0, &moby->position);
                                    vec_add_ab(&moby->position, &moby->position, &sp90);
                                }
                                if (anim_frame_reached(moby, 35.0f) != 0) {
                                    if (moby->cur_seq != 8) {
                                        moby_anim_blend(moby, 8, 3, 6);
                                    }
                                    moby_set_state(moby, 0x26, -1);
                                }
                            }
                            break;
                        case 33:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                pvars->unk_920 = *(vu0_q *)&moby->matrix[2].x;
                            }
                            if (moby->prev_seq == 4) {
                                f32 t = moby_anim_frame_number(moby);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    WalkerThrowerUpdateView *a = &sp90;
                                    WalkerThrowerUpdateView *b = &spB0;
                                    u8 *p = &moby->position;
                                    a->q = *(vu0_q *)p;
                                    vec_set_length(b, &pvars->unk_920, 3.0f);
                                    vec_add_ba(b, p, b);
                                    if (coll_line(p, b, 0, moby, 0) != 0) {
                                        b->q = coll_hit_point_phoenix_attack;
                                    }
                                    vec_move_towards(a, b, 0.225f);
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    approach_eased(&sp90.f[2], pvars->jump_start_z + 2.0f, &pvars->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pvars->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    approach_eased(&sp90.f[2], pvars->jump_start_z, &pvars->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    approach_float(&moby->rotation, 0.0f, 0.08377581f);
                                }
                                if ((t > 23.0f) && (pvars->unk_930 == 0)) {
                                    pvars->trail_count++;
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ab(&spA0, &sp90, &moby->position);
                                    walker_move_by(moby, &spA0);
                                }
                                if (anim_frame_reached(moby, 35.0f) != 0) {
                                    moby_set_state(moby, 0xB, 2);
                                    if (moby->cur_seq != 0xB) {
                                        moby_anim_blend(moby, 0xB, 0, 8);
                                    }
                                    if (pvars->unk_930 != 0) {
                                        moby_set_state(moby, 0xA, -1);
                                        if (moby->cur_seq != 0xE) {
                                            moby_anim_blend(moby, 0xE, 0, 8);
                                        }
                                    }
                                }
                            }
                            break;
                        case 30:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                pvars->unk_920 = *(vu0_q *)&moby->matrix[1].x;
                            }
                            if (moby->prev_seq == 3) {
                                f32 t = moby_anim_frame_number(moby);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    f32 k = 0.1125f;
                                    sp90.q = *(vu0_q *)&moby->position;
                                    vec_set_length(&spB0, &pvars->unk_920, -3.0f);
                                    vec_add_ba(&spB0, &moby->position, &spB0);
                                    if (coll_line(&moby->position, &spB0, 0, moby, 0) != 0) {
                                        spB0.q = coll_hit_point_phoenix_attack;
                                    } else {
                                        spB0.q = *(vu0_q *)&moby->position;
                                    }
                                    vec_move_towards(&sp90, &spB0, k + k);
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    approach_eased(&sp90.f[2], pvars->jump_start_z + 2.0f + 2.0f, &pvars->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pvars->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    approach_eased(&sp90.f[2], pvars->jump_start_z + 2.0f + 2.0f, &pvars->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    approach_float(&moby->rotation, -1.5707964f, 0.08377581f);
                                }
                                if ((t > 23.0f) && (pvars->unk_930 == 0)) {
                                    pvars->trail_count++;
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vu0_q a, b, c, d, e, f, g;
                                    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(((struct NinjabotRecord *)((u8 *)moby))->unk_10));
                                    __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)&sp90));
                                    __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(b), "j"(a));
                                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&spA0) : "j"(c));
                                    __asm__("lqc2 %0, %1" : "=j"(d) : "m"(((struct NinjabotRecord *)((u8 *)moby))->unk_10));
                                    __asm__("lqc2 %0, %1" : "=j"(e) : "m"(*(vu0_v4 *)&spA0));
                                    __asm__("vadd.xyz %0, %1, %2" : "=j"(g) : "j"(e), "j"(d));
                                    __asm__("sqc2 %1, %0" : "=m"(((struct NinjabotRecord *)((u8 *)moby))->unk_10) : "j"(g));
                                }
                                if (anim_frame_reached(moby, 35.0f) != 0) {
                                    if (moby->cur_seq != 8) {
                                        moby_anim_blend(moby, 8, 3, 6);
                                    }
                                    moby_set_state(moby, 0x26, -1);
                                }
                            }
                            break;
                        case 34:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                pvars->unk_920 = *(vu0_q *)&moby->matrix[2].x;
                            }
                            if (moby->prev_seq == 3) {
                                f32 t = moby_anim_frame_number(moby);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    WalkerThrowerUpdateView *a = &sp90;
                                    WalkerThrowerUpdateView *b = &spB0;
                                    u8 *p = &moby->position;
                                    a->q = *(vu0_q *)p;
                                    vec_set_length(b, &pvars->unk_920, 3.0f);
                                    vec_add_ba(b, p, b);
                                    if (coll_line(p, b, 0, moby, 0) != 0) {
                                        b->q = coll_hit_point_phoenix_attack;
                                    }
                                    vec_move_towards(a, b, 0.225f);
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    approach_eased(&sp90.f[2], pvars->jump_start_z + 2.0f, &pvars->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pvars->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    approach_eased(&sp90.f[2], pvars->jump_start_z, &pvars->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    approach_float(&moby->rotation, 0.0f, 0.08377581f);
                                }
                                if ((t > 23.0f) && (pvars->unk_930 == 0)) {
                                    pvars->trail_count++;
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ab(&spA0, &sp90, &moby->position);
                                    walker_move_by(moby, &spA0);
                                }
                                if (anim_frame_reached(moby, 35.0f) != 0) {
                                    moby_set_state(moby, 0xB, 2);
                                    if (moby->cur_seq != 0xB) {
                                        moby_anim_blend(moby, 0xB, 0, 8);
                                    }
                                    if (pvars->unk_930 != 0) {
                                        moby_set_state(moby, 0xA, -1);
                                        if (moby->cur_seq != 0xE) {
                                            moby_anim_blend(moby, 0xE, 0, 8);
                                        }
                                    }
                                }
                            }
                            break;
                        case 38:                    /* switch 2 */
                            if (moby->anim_flags & 2) {
                                if (moby->cur_seq != 9) {
                                    moby_anim_blend(moby, 9, 0, 5);
                                }
                                moby_set_state(moby, 0x27, -1);
                                break;
                            }
                            break;
                        case 39:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                walker_set_params(moby, 0.0048f, 0.080000006f, 0.010053097f, 0.25132743f);
                                pvars->walker.flags = (s32) (pvars->walker.flags | 4);
                                pvars->walker.step_up = 0.7f;
                                pvars->walker.step_down = 0.7f;
                                moby->mode_flags = (u16) (moby->mode_flags | 0x100);
                                pvars->walker.max_slope = 12.566371f;
                                pvars->walker.flags = (s32) (pvars->walker.flags | 1);
                            }
                            vec_set_length(&sp90, moby->matrix, 7.0f);
                            vec_add_ba(&sp90, &moby->position, &sp90);
                            walker_frame_move_to(moby, &pvars->unk_220);
                            if ((vec_distance_xy(&moby->position, &pvars->unk_220) < 13.0f) && (pvars->unk_90C == 0)) {
                                if (moby->cur_seq != 0xA) {
                                    moby_anim_blend(moby, 0xA, 2, 2);
                                }
                                moby_set_state(moby, 0x28, -1);
                            }
                            if (pvars->unk_90C != 0) {
                                if (vec_distance_xy(&moby->position, &pvars->unk_220) < 2.5f) {
                                    if (moby->cur_seq != 0xA) {
                                        moby_anim_blend(moby, 0xA, 2, 2);
                                    }
                                    moby_set_state(moby, 0x28, -1);
                                    break;
                                }
                            }
                            break;
                        case 40:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                moby->mode_flags = (u16) (moby->mode_flags & 0xFEFF);
                                pvars->walker.clearance = 0.5f;
                                pvars->walker.radius = 0.7f;
                                pvars->walker.step_up = 0.5f;
                                pvars->walker.step_down = 1.0f;
                                pvars->walker.max_slope = 0.7853982f;
                                pvars->walker.turn_limit = 0.34906584f;
                                pvars->walker.gravity = 0.00392f;
                                pvars->walker.flags &= ~4;
                                pvars->walker.flags &= ~1;
                            }
                            if ((anim_frame_reached(moby, 8.0f) != 0) && (moby->prev_seq == 0xA)) {
                                if (moby->cur_seq != 0) {
                                    moby_anim_blend(moby, 0, 0, 8);
                                }
                                moby_set_state(moby, 0x23, -1);
                                if (pvars->unk_90C != 0) {
                                    sp90.q = *(vu0_q *)&moby->position;
                                    spA0.q = *(vu0_q *)&moby->position;
                                    spA0.f[2] += 1.0f;
                                    sp90.f[2] -= 5.0f;
                                    if (coll_line(&spA0, &sp90, 0, moby, 0) != 0) {
                                        if (coll_hit_moby == 0) {
                                            moby_set_state(moby, 0x20, -1);
                                            if (moby->cur_seq != 5) {
                                                moby_anim_blend(moby, 5, 5, 3);
                                            }
                                        }
                                    } else {
                                        moby_set_state(moby, 0x20, -1);
                                        if (moby->cur_seq != 5) {
                                            moby_anim_blend(moby, 5, 5, 3);
                                        }
                                    }
                                }
                                dodge_side = pvars->dodge_side;
                                if (dodge_side == 1) {
                                    moby_set_state(moby, 0x21, -1);
                                    if (moby->cur_seq != 4) {
                                        moby_anim_blend(moby, 4, 0, 5);
                                    }
                                } else if (dodge_side == 2) {
                                    moby_set_state(moby, 0x22, -1);
                                    if (moby->cur_seq != 3) {
                                        moby_anim_blend(moby, 3, 0, 5);
                                    }
                                }
                            }
                            break;
                        case 35:                    /* switch 2 */
                            sp90.q = *(vu0_q *)&moby->position;
                            spA0.q = *(vu0_q *)&moby->position;
                            spA0.f[2] += 1.0f;
                            sp90.f[2] -= 5.0f;
                            if (coll_line(&spA0, &sp90, 0, moby, 0) != 0) {
                                if (coll_hit_moby == 0) {
                                    moby_set_state(moby, 0x20, -1);
                                    if (moby->cur_seq != 5) {
                                        moby_anim_blend(moby, 5, 5, 3);
                                    }
                                }
                            } else {
                                moby_set_state(moby, 0x20, -1);
                                if (moby->cur_seq != 5) {
                                    moby_anim_blend(moby, 5, 5, 3);
                                }
                            }
                            break;
                        case 10:                    /* switch 2 */
                            if ((moby_anim_frame_number(moby) > 12.0f) && (moby->prev_seq == 0xE)) {
                                pvars->trail_count = (s32) (pvars->trail_count + 1);
                            }
                            if ((anim_frame_reached(moby, 25.0f) != 0) && (moby->prev_seq == 0xE)) {
                                pvars->trail_count = (s32) (pvars->trail_count + 1);
                                moby_set_state(moby, 0xB, -1);
                                if (moby->cur_seq != 0xB) {
                                    moby_anim_blend(moby, 0xB, 0, 5);
                                }
                            }
                            break;
                        case 11:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                walker_set_params(moby, 0.0072000003f, 0.16000001f, 0.010053097f, 0.25132743f);
                                pvars->walker.stop_distance = 2.5f;
                            }
                            if (moby->anim_flags & 2) {
                                moby_set_state(moby, 0xC, -1);
                                if (moby->cur_seq != 0xC) {
                                    start_keyframe = rand_below(3);
                                    moby_anim_blend(moby, 0xC, start_keyframe, (s32) ((rand_below(4) * 5) + 2) / 6);
                                }
                                temp_v1_2 = pvars->start_path_index;
                                if (temp_v1_2 != -1) {
                                    moby_set_state(moby, 0x10, -1);
                                    break;
                                }
                                temp_a0_5 = pvars->area_index;
                                if ((temp_a0_5 != temp_v1_2) && (level_areas->e[temp_a0_5].cnt != 0)) {
                                    moby_set_state(moby, 0x16, -1);
                                    break;
                                }
                            }
                            break;
                        case 12:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                if ((moby->group != 0xFF) && (pvars->damage.infected == 0)) {
                                    alert_group_e81e0(moby->group, 1);
                                    moby->class_byte = 0;
                                }
                                nav_goal_set_moby(moby, pvars->target_moby, &pvars->ninjabot_nav_goal.waypoint.x);
                            }
                            nav_goal_update(moby, &pvars->ninjabot_nav_goal.waypoint.x, 0, 0);
                            walker_step_facing_point(moby, &pvars->ninjabot_nav_goal.waypoint.x);
                            if (pvars->target_moby != *(void **)&pvars->ninjabot_nav_goal.goal_moby) {
                                nav_goal_set_moby(moby, pvars->target_moby, &pvars->ninjabot_nav_goal.waypoint.x);
                            }
                            if (vec_distance_xy(&pvars->ninjabot_nav_goal.waypoint.x, &pvars->unk_220) < 1.0f) {
                                pvars->walker.stop_distance = 2.5f;
                            } else {
                                pvars->walker.stop_distance = 0.5f;
                            }
                            if (((vec_distance_xy(&moby->position, &pvars->unk_220) < 3.5f) && (anim_frame_reached(moby, 14.0f) != 0)) || (moby->class_byte != 0)) {
                                pvars->walker.stop_distance = 1.5f;
                                moby_set_state(moby, 0xD, -1);
                                if (moby->cur_seq != 0xD) {
                                    moby_anim_blend(moby, 0xD, 0, 4);
                                }
                            }
                            break;
                        case 13:                    /* switch 2 */
                            if (pvars->unk_930 == 0) {
                                pvars->trail_count = (s32) (pvars->trail_count + 1);
                            }
                            if ((anim_frame_reached(moby, 3.0f) != 0) && (moby->prev_seq == 0xD)) {
                                if (moby->cur_seq != 0x1C) {
                                    moby_anim_blend(moby, 0x1C, 0, 5);
                                }
                                moby_set_state(moby, 0x14, -1);
                                if ((pvars->unk_930 != 0) && (pvars->trail_count == 0)) {
                                    moby_set_state(moby, 0xA, 2);
                                    if (moby->cur_seq != 0xE) {
                                        moby_anim_blend(moby, 0xE, 0, 8);
                                    }
                                }
                                if (moby->class_byte != 0) {
                                    if (moby->cur_seq != 0) {
                                        moby_anim_blend(moby, 0, 0, 7);
                                    }
                                    moby_set_state(moby, 9, -1);
                                }
                                temp_a0_6 = pvars->area_index;
                                if ((temp_a0_6 != -1) && (level_areas->e[temp_a0_6].cnt != 0)) {
                                    moby_set_state(moby, 0x15, -1);
                                    if (moby->cur_seq != 0x14) {
                                        moby_anim_blend(moby, 0x14, 0, 0xC);
                                    }
                                }
                            }
                            break;
                        case 9:                     /* switch 2 */
                            if (moby->class_byte == 0) {
                                moby_set_state(moby, 0xB, -1);
                                if (moby->cur_seq != 0xB) {
                                    moby_anim_blend(moby, 0xB, 0, 5);
                                }
                            }
                            if (moby->prev_seq == 0) {
                                if (rand_below(3) == 0) {
                                    if (moby->cur_seq != 0x10) {
                                        moby_anim_blend(moby, 0x10, 0, 7);
                                    }
                                } else if (rand_below(2) != 0) {
                                    if (moby->cur_seq != 0x11) {
                                        moby_anim_blend(moby, 0x11, 0, 7);
                                    }
                                } else if (moby->cur_seq != 0xE) {
                                    moby_anim_blend(moby, 0xE, 0, 8);
                                }
                            }
                            if ((moby->prev_seq == 0xE) && (moby->anim_flags & 2)) {
                                if (rand_below(2) == 0) {
                                    if (moby->cur_seq != 0x10) {
                                        moby_anim_blend(moby, 0x10, 0, 7);
                                    }
                                } else if (moby->cur_seq != 0x11) {
                                    moby_anim_blend(moby, 0x11, 0, 7);
                                }
                            }
                            if ((moby->prev_seq == 0x10) && (moby->anim_flags & 2)) {
                                if (rand_below(2) == 0) {
                                    if (moby->cur_seq != 0xE) {
                                        moby_anim_blend(moby, 0xE, 0, 7);
                                    }
                                } else if (moby->cur_seq != 0x11) {
                                    moby_anim_blend(moby, 0x11, 0, 7);
                                }
                            }
                            if ((moby->prev_seq == 0x11) && (moby->anim_flags & 2)) {
                                rand_below(2);
                                if (moby->cur_seq != 0x10) {
                                    moby_anim_blend(moby, 0x10, 0, 7);
                                }
                            }
                            break;
                        case 14:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                walker_set_params(moby, 0.0032000002f, 0.040000003f, 0.010053097f, 0.25132743f);
                                pvars->walker.stop_distance = 2.5f;
                            }
                            walker_step_facing_point(moby, &pvars->unk_220);
                            if (vec_distance_xy((&moby->position), (&pvars->unk_220)) <= 2.5f) {
                                if (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.43633232f) {
                                    if (moby->cur_seq != 0x1C) {
                                        moby_anim_blend(moby, 0x1C, 4, 5);
                                    }
                                    moby_set_state(moby, 0x14, -1);
                                }
                            }
                            if ((vec_distance_xy((&moby->position), (&pvars->unk_220)) > 6.0f) || ((u16) moby->state_time >= 0xFBU)) {
                                moby_set_state(moby, 0xB, 2);
                                if (moby->cur_seq != 0xB) {
                                    moby_anim_blend(moby, 0xB, 0, 8);
                                }
                            }
                            if (moby->class_byte != 0) {
                                moby_set_state(moby, 9, -1);
                                if (moby->cur_seq != 0) {
                                    moby_anim_blend(moby, 0, 0, 8);
                                }
                            }
                            break;
                        case 16:                    /* switch 2 */
                            if (pvars->unk_970 != 0) {
                                if (moby_state_entered(moby) != 0) {
                                    if (moby->cur_seq != 6) {
                                        moby_anim_blend(moby, 6, 0, 7);
                                    }
                                    walker_set_params(moby, 0.0032000002f, 0.040000003f, 0.010053097f, 0.25132743f);
                                    pvars->walker.stop_distance = 2.5f;
                                }
                                if (walker_follow_path_by_index(moby, pvars->start_path_index) == 0) {
                                    break;
                                }
                                if (pvars->unk_930 == 0) {
                                    pvars->start_path_index = -1;
                                    moby_set_state(moby, 0xE, -1);
                                    if (moby->cur_seq != 6) {
                                        moby_anim_blend(moby, 6, 0, 7);
                                    }
                                }
                                if (pvars->unk_930 != 0) {
                                    pvars->start_path_index = -1;
                                    moby_set_state(moby, 0xA, 2);
                                    if (moby->cur_seq != 0xE) {
                                        moby_anim_blend(moby, 0xE, 0, 8);
                                    }
                                }
                                if (vec_distance_xy(&moby->position, &pvars->unk_220) < 3.5f) {
                                    pvars->start_path_index = -1;
                                    pvars->walker.stop_distance = 1.5f;
                                    if (moby->cur_seq != 0x1C) {
                                        moby_anim_blend(moby, 0x1C, 0, 5);
                                    }
                                    moby_set_state(moby, 0x14, -1);
                                    break;
                                }
                                {
                                s32 n = pvars->area_index;
                                if ((n != -1) && (level_areas->e[n].cnt != 0)) {
                                    moby_set_state(moby, 0x16, -1);
                                }
                                }
                            } else {
                                if (walker_follow_path_by_index(moby, pvars->start_path_index) != 0) {
                                    if (pvars->unk_930 == 0) {
                                        pvars->start_path_index = -1;
                                        moby_set_state(moby, 0xC, -1);
                                    }
                                    if ((pvars->unk_930 != 0) && (anim_frame_reached(moby, 14.0f) != 0)) {
                                        pvars->start_path_index = -1;
                                        moby_set_state(moby, 0xD, -1);
                                        if (moby->cur_seq != 0xD) {
                                            moby_anim_blend(moby, 0xD, 0, 4);
                                        }
                                    }
                                    {
                                    s32 n = pvars->area_index;
                                    if ((n != -1) && (level_areas->e[n].cnt != 0)) {
                                        moby_set_state(moby, 0x16, -1);
                                    }
                                    }
                                }
                                if ((vec_distance_xy(&moby->position, &pvars->unk_220) < 3.5f) && (anim_frame_reached(moby, 14.0f) != 0)) {
                                    pvars->start_path_index = -1;
                                    pvars->walker.stop_distance = 1.5f;
                                    moby_set_state(moby, 0xD, -1);
                                    if (moby->cur_seq != 0xD) {
                                        moby_anim_blend(moby, 0xD, 0, 4);
                                    }
                                }
                            }
                            break;
                        case 15:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                walker_set_params(moby, 0.0048f, 0.080000006f, 0.010053097f, 0.25132743f);
                                pvars->walker.stop_distance = 2.5f;
                                nav_goal_set_moby(moby, pvars->target_moby, (&pvars->ninjabot_nav_goal.waypoint.x));
                            }
                            nav_goal_update(moby, (&pvars->ninjabot_nav_goal.waypoint.x), 0, 0);
                            walker_step_facing_point(moby, (&pvars->ninjabot_nav_goal.waypoint.x));
                            target_moby = pvars->target_moby;
                            if (target_moby != pvars->ninjabot_nav_goal.goal_moby) {
                                nav_goal_set_moby(moby, target_moby, (&pvars->ninjabot_nav_goal.waypoint.x));
                            }
                            target_position = &pvars->unk_220;
                            if ((vec_distance_xy((&moby->position), target_position) <= 2.5f) && (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.43633232f)) {
                                if (moby->cur_seq != 0xF) {
                                    moby_anim_blend(moby, 0xF, 0, 5);
                                }
                                moby_set_state(moby, 0x12, -1);
                            }
                            if (vec_distance_xy((&moby->position), target_position) > 8.0f) {
                                moby_set_state(moby, 0xB, 2);
                                if (moby->cur_seq != 0xB) {
                                    moby_anim_blend(moby, 0xB, 0, 8);
                                }
                            }
                            if (moby->class_byte != 0) {
                                moby_set_state(moby, 9, -1);
                                if (moby->cur_seq != 0) {
                                    moby_anim_blend(moby, 0, 0, 8);
                                }
                            }
                            break;
                        case 17:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                walker_set_params(moby, 0.0048f, 0.080000006f, 0.010053097f, 0.25132743f);
                            }
                            cuboid_position = (u8 *)&*(vu0_q *)&level_cuboids_phoenix_attack[pvars->jump_cuboid_index].position;
                            goal = cuboid_position;
                            if (vec_distance_xy(&moby->position, cuboid_position) <= 1.0f) {
                                if (!(angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.43633232f)) {
                                    ratchet = pvars->target_moby;
                                    walker_turn_towards(moby, fast_atan2(ratchet->position.x - moby->position.x, ratchet->position.y - moby->position.y));
                                } else {
                                    moby_set_state(moby, 0x15, -1);
                                    if (moby->cur_seq != 0x14) {
                                        moby_anim_blend(moby, 0x14, 0, 0xC);
                                    }
                                }
                            } else {
                                walker_step_facing_point(moby, goal);
                            }
                            break;
                        case 22:                    /* switch 2 */
                            if (moby_state_entered(moby) != 0) {
                                s32 n;
                                walker_set_params(moby, 0.0072000003f, 0.16000001f, 0.010053097f, 0.25132743f);
                                n = pvars->area_index;
                                if ((n != -1) && (level_areas->e[n].cnt != 0)) {
                                    s32 k;
                                    *(vu0_q *)&((NinjabotBladeDrawData *)((u8 *)pvars))->unk_980 = *(vu0_q *)&((Cuboid *)((u8 *)level_cuboids_phoenix_attack + (*((NinjabotBladeDrawLevelAreas *)((u8 *)level_areas + n * 0x30))->unk_40 << 7)))->position;
                                    for (k = 0; k < level_areas->e[pvars->area_index].cnt; k++) {
                                        Cuboid *e = &level_cuboids_phoenix_attack[level_areas->e[pvars->area_index].list[k]];
                                        f32 d = vec_distance_xy(&*(vu0_q *)&e->position, &pvars->unk_220);
                                        if (((vec_distance_xy(&pvars->area_point, &pvars->unk_220) < d) || (vec_distance_xy(&moby->position, &pvars->area_point) < 2.0f)) && (vec_distance_xy(&moby->position, &*(vu0_q *)&e->position) > 2.0f)) {
                                            pvars->area_point = *(vu0_q *)&e->position;
                                        }
                                    }
                                }
                                pvars->walker.stop_distance = 0.5f;
                            }
                            if (vec_distance_xy(&moby->position, &pvars->area_point) < 1.0f) {
                                walker_turn_towards(moby, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y));
                                if (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.27925268f) {
                                    moby_set_state(moby, 0xD, -1);
                                    if (moby->cur_seq != 0xD) {
                                        moby_anim_blend(moby, 0xD, 0, 4);
                                    }
                                }
                            } else {
                                walker_step_facing_point(moby, &pvars->area_point);
                            }
                            break;
                        case 18:                    /* switch 2 */
                            moby_point_position(moby, 0, &sp90);
                            moby_point_position(moby, 1, &spA0);
                            trail_slots = ninjabot_trail_capacity;
                            trail_offset = ((pvars->trail_index - 2 + trail_slots) % trail_slots) * 0x10;
                            vec_sub_ab(&spB0, ((u8 *)pvars) + 0x2C0 + pvars->trail_index * 0x10, ((u8 *)pvars) + 0x2C0 + trail_offset);
                            vec_set_length(&spB0, &spB0, 2.5f);
                            spB0.f[2] = 1.0f;
                            spB0.f[3] = 5627.925f;
                            damage_info_fill(&spC0, moby, damage_flags, (f32) pvars->damage.damage, &spB0);
                            spD0.c[9] = 1;
                            spD0.uh[5] = *(u16 *)&moby->oclass;
                            spD0.c[8] = 0;
                            ((s32 (*)(void *, void *, s32, void *, void *))coll_line)(&sp90, &spA0, 9, moby, &spC0);
                            {
                            vu0_q a, b, c, d, e;
                            __asm__("lqc2 %0, %1" : "=j"(a) : "m"(((struct NinjabotRecord *)((u8 *)moby))->unk_10));
                            __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)(((u8 *)pvars) + 0x2C0 + trail_offset)));
                            __asm__("lqc2 %0, %1" : "=j"(c) : "m"(((struct NinjabotRecord *)((u8 *)moby))->unk_10));
                            __asm__("vsub.xyz %0, %1, %2" : "=j"(d) : "j"(b), "j"(a));
                            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&sp110) : "j"(d));
                            __asm__("lqc2 %0, %1" : "=j"(e) : "m"(*(vu0_v4 *)&spA0));
                            __asm__("vsub.xyz %0, %1, %2" : "=j"(e) : "j"(e), "j"(c));
                            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&spF0) : "j"(e));
                            }
                            dir_turn_towards(&sp100, &sp110, &spF0, 0, 0.2f);
                            vec_add_ab(&sp100, &sp100, &moby->position);
                            ((s32 (*)(void *, void *, s32, void *, void *))coll_line)(&sp90, &sp100, 9, moby, &spC0);
                            dir_turn_towards(&sp100, &sp110, &spF0, 0, 0.4f);
                            vec_add_ab(&sp100, &sp100, &moby->position);
                            ((s32 (*)(void *, void *, s32, void *, void *))coll_line)(&sp90, &sp100, 9, moby, &spC0);
                            dir_turn_towards(&sp100, &sp110, &spF0, 0, 0.6f);
                            vec_add_ab(&sp100, &sp100, &moby->position);
                            ((s32 (*)(void *, void *, s32, void *, void *))coll_line)(&sp90, &sp100, 9, moby, &spC0);
                            dir_turn_towards(&sp100, &sp110, &spF0, 0, 0.8f);
                            vec_add_ab(&sp100, &sp100, &moby->position);
                            ((s32 (*)(void *, void *, s32, void *, void *))coll_line)(&sp90, &sp100, 9, moby, &spC0);
                            ((s32 (*)(void *, void *, s32, void *, void *))coll_line)(&sp90, ((u8 *)pvars) + (trail_offset + 0x2C0), 9, moby, &spC0);
                            if ((anim_frame_reached(moby, 30.0f) != 0) && (moby->prev_seq == 0xF) && (hero.health > 0)) {
                                if (rand_below(4) == 0) {
                                    if (rand_below(2) != 0) {
                                        if (moby->cur_seq != 0x11) {
                                            moby_anim_blend(moby, 0x11, 0xD, 7);
                                        }
                                    } else if (moby->cur_seq != 0x10) {
                                        moby_anim_blend(moby, 0x10, 0xA, 8);
                                    }
                                    moby_set_state(moby, 0x17, -1);
                                    if ((void *)hero.attacker == moby) {
                                        if (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.61086524f) {
                                            moby_set_state(moby, 0x15, -1);
                                            if (moby->cur_seq != 0x14) {
                                                moby_anim_blend(moby, 0x14, 0, 0xC);
                                            }
                                        }
                                    }
                                }
                                if ((void *)hero.attacker != moby) {
                                    if ((vec_distance_xy(&moby->position, &pvars->unk_220) <= 2.5f) && (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.43633232f)) {
                                        if (moby->cur_seq != 0x13) {
                                            moby_anim_blend(moby, 0x13, 0xA, 5);
                                        }
                                        moby_set_state(moby, 0x13, -1);
                                        break;
                                    }
                                }
                            } else if (moby->anim_flags & 2) {
                                if ((vec_distance_xy(&moby->position, &pvars->unk_220) <= 2.5f) && (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.43633232f)) {
                                    if (moby->cur_seq != 0x13) {
                                        moby_anim_blend(moby, 0x13, 8, 7);
                                    }
                                    moby_set_state(moby, 0x13, -1);
                                    break;
                                }
                                if (moby->cur_seq != 6) {
                                    moby_anim_blend(moby, 6, 0, 8);
                                }
                                moby_set_state(moby, 0xE, -1);
                                if (rand_below(5) == 0) {
                                    if (moby->cur_seq != 0x1B) {
                                        moby_anim_blend(moby, 0x1B, 6, 4);
                                    }
                                    moby_set_state(moby, 0x24, -1);
                                }
                                if (((void *)hero.attacker == moby) && (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.61086524f)) {
                                    moby_set_state(moby, 0x15, -1);
                                    if (moby->cur_seq != 0x14) {
                                        moby_anim_blend(moby, 0x14, 0, 0xC);
                                    }
                                }
                            }
                            break;
                        case 20:                    /* switch 2 */
                            if ((anim_frame_reached(moby, 30.0f) != 0) && (moby->prev_seq == 0x1C) && (hero.health > 0)) {
                                if (((void *)hero.attacker != moby) && (vec_distance_xy(&moby->position, &pvars->unk_220) <= 2.5f) && (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.43633232f)) {
                                    moby_set_state(moby, 0x13, -1);
                                    if (moby->cur_seq != 0x13) {
                                        moby_anim_blend(moby, 0x13, 8, 5);
                                    }
                                } else {
                                    if (moby->cur_seq != 0x1B) {
                                        moby_anim_blend(moby, 0x1B, 0, 0xC);
                                    }
                                    moby_set_state(moby, 0x24, -1);
                                }
                            }
                            if ((moby_anim_frame_number(moby) > 12.0f) && (moby->prev_seq == 0x1C)) {
                                ball_damage_pushed_at_joint(moby, 8, 0.25f, damage_flags, (f32) pvars->damage.damage2, 2.5f, 0, 1, 0);
                                ball_damage_pushed_at_joint(moby, 9, 0.45f, damage_flags, (f32) pvars->damage.damage2, 2.5f, 0, 1, 0);
                                ball_damage_pushed_at_joint(moby, 7, 0.75f, damage_flags, (f32) pvars->damage.damage2, 2.5f, 0, 1, 0);
                            }
                            break;
                        case 19:                    /* switch 2 */
                            if (moby->prev_seq != moby->cur_seq) {
                                temp_v0_9 = pvars->target_moby;
                                walker_turn_towards(moby, fast_atan2(temp_v0_9->position.x - moby->position.x, temp_v0_9->position.y - moby->position.y));
                            }
                            if (moby_anim_frame_number(moby) < 20.0f) {
                                ball_damage_pushed_at_joint(moby, 4, 0.3f, damage_flags, (f32) pvars->damage.damage3, 2.0f, 0, 1, 0);
                            }
                            if ((anim_frame_reached(moby, 25.0f) != 0) && (moby->prev_seq == 0x13) && (hero.health > 0)) {
                                if ((void *)hero.attacker != moby) {
                                    moby_set_state(moby, 0x1A, -1);
                                    if (moby->cur_seq != 5) {
                                        moby_anim_blend(moby, 5, 5, 3);
                                    }
                                    break;
                                }
                                if (moby->cur_seq != 0x1B) {
                                    moby_anim_blend(moby, 0x1B, 0, 0xC);
                                }
                                moby_set_state(moby, 0x24, -1);
                                break;
                            }
                            break;
                        case 21:                    /* switch 2 */
                            if ((anim_frame_reached(moby, 15.5f) != 0) && (moby->prev_seq == 0x14)) {
                                moby_point_position(moby, 4, &spA0);
                                vec_sub_ab(&sp90, &pvars->unk_220, &spA0);
                                vec_set_length(&sp90, &sp90, 0.50000006f);
                                if (pvars->damage.infected != 0) {
                                    vec_set_length(&sp90, &sp90, 1.0000001f);
                                }
                                ninjabot_throw(moby, &sp90, &spA0, &moby->rotation, 1, 0, (f32) pvars->damage.damage3);
                            }
                            if (anim_frame_reached(moby, 26.0f) != 0) {
                                if (moby->prev_seq == 0x14) {
                                    throw_target = &pvars->unk_220;
                                    if (vec_distance_xy((&moby->position), throw_target) > 6.0f) {
                                        moby_set_state(moby, 0xB, 2);
                                        if (moby->cur_seq != 0xB) {
                                            moby_anim_blend(moby, 0xB, 0, 5);
                                        }
                                    } else {
                                        if (moby->cur_seq != 6) {
                                            moby_anim_blend(moby, 6, 0, 8);
                                        }
                                        moby_set_state(moby, 0xE, -1);
                                    }
                                    if (vec_distance_xy((&moby->position), throw_target) < 8.0f) {
                                        if (moby->cur_seq != 0x1B) {
                                            moby_anim_blend(moby, 0x1B, 0, 0xC);
                                        }
                                        moby_set_state(moby, 0x24, -1);
                                    }
                                    if (pvars->jump_cuboid_index != -1) {
                                        moby_set_state(moby, 0x11, -1);
                                        if (moby->cur_seq != 7) {
                                            moby_anim_blend(moby, 7, 0, 5);
                                        }
                                    }
                                    temp_a0_10 = pvars->area_index;
                                    if ((temp_a0_10 != -1) && (level_areas->e[temp_a0_10].cnt != 0)) {
                                        moby_set_state(moby, 0xB, 2);
                                        if (moby->cur_seq != 0xB) {
                                            moby_anim_blend(moby, 0xB, 0, (s32) (((rand_range(6.0f, 12.0f) * 5.0f) + 2.0f) / 6.0f));
                                        }
                                    }
                                }
                            }
                            break;
                        case 23:                    /* switch 2 */
                            sequence = moby->prev_seq;
                            if (sequence == 0x10) {
                                if (moby->anim_flags & 2) {
                                    if (moby->cur_seq != 6) {
                                        moby_anim_blend(moby, 6, 0, 7);
                                    }
                                    moby_set_state(moby, 0xE, -1);
                                    if ((vec_distance_xy((&moby->position), (&pvars->unk_220)) <= 2.5f) && (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.43633232f)) {
                                        if (moby->cur_seq != 0x13) {
                                            moby_anim_blend(moby, 0x13, 8, 7);
                                        }
                                        moby_set_state(moby, 0x13, -1);
                                    }
                                    if (vec_distance_xy((&moby->position), (&pvars->unk_220)) > 6.0f) {
                                        if (moby->cur_seq != 7) {
                                            moby_anim_blend(moby, 7, 0, 7);
                                        }
                                        moby_set_state(moby, 0xF, -1);
                                        break;
                                    }
                                }
                            } else if (sequence == 0x11) {
                                if (anim_frame_reached(moby, 38.0f) != 0) {
                                    if (moby->cur_seq != 6) {
                                        moby_anim_blend(moby, 6, 0, 7);
                                    }
                                    moby_set_state(moby, 0xE, -1);
                                    if ((vec_distance_xy((&moby->position), (&pvars->unk_220)) <= 2.5f) && (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.43633232f)) {
                                        if (moby->cur_seq != 0xF) {
                                            moby_anim_blend(moby, 0xF, 0xA, 5);
                                        }
                                        moby_set_state(moby, 0x12, -1);
                                    }
                                    if (vec_distance_xy((&moby->position), (&pvars->unk_220)) > 6.0f) {
                                        if (moby->cur_seq != 7) {
                                            moby_anim_blend(moby, 7, 0, 7);
                                        }
                                        moby_set_state(moby, 0xF, -1);
                                        break;
                                    }
                                }
                            } else {
                                if (moby->anim_flags & 2) {
                                    if (moby->cur_seq != 6) {
                                        moby_anim_blend(moby, 6, 0, 7);
                                    }
                                    moby_set_state(moby, 0xE, -1);
                                    if ((vec_distance_xy(&moby->position, &pvars->unk_220) <= 2.5f) && (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.43633232f)) {
                                        if (moby->cur_seq != 0xF) {
                                            moby_anim_blend(moby, 0xF, 0xA, 5);
                                        }
                                        moby_set_state(moby, 0x12, -1);
                                        break;
                                    }
                                }
                            }
                            break;
                        case 24:                    /* switch 2 */
                            if ((anim_frame_reached(moby, 27.0f) != 0) && (moby->prev_seq == 0x12)) {
                                pvars->trail_count = 0;
                                if (moby->cur_seq != 0) {
                                    moby_anim_blend(moby, 0, 0, 7);
                                }
                                moby_set_state(moby, 0x19, -1);
                                break;
                            }
                            break;
                        case 25:                    /* switch 2 */
                            walker_turn_towards(moby, fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
                            break;
    }
    ninjabot_post_update_0034A7A8(moby);
}
/* localdecomp:end func_L06_0034A7A8 */

/* localdecomp:start func_L06_0034F670 */
extern s32 ninjabot_init(struct Moby *);
extern void draw_callback2_add(void *, void *);

extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void ninjabot_alert_group(struct Moby *);
extern s32 point_in_shape_group(void *, s32);
extern u8 hero_position[];
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* The Ninjabot's checks before its state code: initializes it in state 0, keeps the weapon trail
   going, takes hits, handles death and infection, and registers it as an enemy that looks for a
   target. Returns 1 when the moby is finished with and the update should remove it. */
s32 ninjabot_pre_update(struct Moby *moby)
{
    struct NinjabotVars *pvars = moby->pvar;

    if (moby->state == 0 && ninjabot_init(moby) != 0) {
        return 1;
    }
    if (pvars->unk_8E8 != 0) {
        draw_callback2_add(ninjabot_blade_draw, moby);
        ninjabot_trail_record(moby);
    }
    if (pvars->damage.life_state == 2) {
        goto die;
    }
    if (moby->state == 2 || moby->state == 0x1F || moby->state == 0x20) {
        if (enemy_take_hit(moby, &pvars->reaction.pulse.timer, 0, 0, 1) != 0) {
            if (moby->group != 0xFF && moby->class_byte == 0 && pvars->damage.infected == 0) {
                alert_group_e81e0(moby->group, 0);
                moby->class_byte = 0;
            }
            ninjabot_alert_group(moby);
        }
    } else {
        f32 old_health = pvars->damage.health;
        if (enemy_take_hit(moby, &pvars->reaction.pulse.timer, 0, 0, 0) != 0) {
            pvars->unk_944 = -1;
            ninjabot_alert_group(moby);
        }
        if (pvars->damage.health < old_health) {
            pvars->unk_8D8 = 1;
            ninjabot_alert_group(moby);
        }
    }
    if (pvars->damage.swallowed != 0) {
die:
        if (moby->group != 0xFF && moby->class_byte == 0) {
            alert_group_e81e0(moby->group, 0);
            moby->class_byte = 0;
        }
        ninjabot_die(moby, 0);
        return 1;
    }
    if (moby->behavior == 2) {
        if (pvars->unk_95C != -1 || pvars->unk_974 != -1) {
            s32 shape_id = pvars->shape_id;
            if (shape_id != -1 && moby->state != 0x11 && moby->state != 0x16 && point_in_shape_group(hero_position, shape_id) != 0) {
                pvars->unk_974 = -1;
                pvars->unk_95C = -1;
            }
        }
    }
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.infected != 0) {
        moby->class_byte = 0;
        enemy_roster_add(moby, 5);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_8C0, pvars->position_8C4, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, pvars->zone_8C8, pvars->position_8CC, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_8C0, pvars->position_8C4, 0, 0, 0, 0, 1, pvars->unk_990 != 0, 10.0f, 1.0f, 0, pvars->unk_994 != 0);
        } else {
            enemy_find_target(moby, pvars->zone_8C8, pvars->position_8CC, 0, 0, 0, 0, 1, pvars->unk_990 != 0, 10.0f, 1.0f, 0, pvars->unk_994 != 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L06_0034F670 */

/* localdecomp:start func_L06_0034F9B8 */
extern void moby_set_variant_colors(void *);
extern void moby_sounds_stop(void *, s32);
/* Sets up a new Ninjabot: remembers its start position, fills in its hit reaction and movement
   settings, gives it 20 health if none is set, picks at random one of three values for +0x176
   (255 makes it blow up as soon as its health runs out), and chooses the starting state from the
   flags in its pvars. Returns 0. */
s32 ninjabot_init(struct Moby *moby) {
    struct NinjabotVars *pvars = moby->pvar;
    { vu0_q t = *(vu0_q *)&moby->position;
      *(vu0_q *)&pvars->unk_910 = t;
      pvars->reaction.state = 41; }
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.behavior = 3;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.light_hit_sequence = 22;
    pvars->reaction.heavy_hit_sequence = 24;
    pvars->reaction.death_sequence = 26;
    if (!rand_below(3)) pvars->reaction.death_sequence = 25;
    else if (!rand_below(2)) pvars->reaction.death_sequence = 255;
    if (pvars->reaction.death_sequence == 25) {
        pvars->reaction.death_end_frame = 12; pvars->reaction.death_stop_frame = 7;
        pvars->reaction.hit_speed = 1.1f;
        pvars->reaction.hit_up_speed = 0.26000002f;
        pvars->reaction.hit_acceleration = 0.26000002f;
        pvars->reaction.hit_fall_acceleration = 0.26000002f;
    }
    pvars->walker.boundary_path = pvars->unk_97C;
    pvars->reaction.no_flinch = 1; pvars->reaction.checks_ground = 1;
    pvars->walker.radius = 0.65f; pvars->walker.clearance = 0.2f;
    pvars->walker.step_up = 0.5f; pvars->walker.step_down = 1.5f;
    pvars->walker.max_slope = 1.5184364f; pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.0039200000f;
    walker_set_params(moby, 0.0072000003f, 0.16000001f, 0.010053097f, 0.25132743f);
    pvars->damage.look_distance = 20; pvars->damage.look_height = 14;
    if (!pvars->damage.max_health) { pvars->damage.max_health = 20; pvars->damage.health = 20.0f; }
    pvars->damage.life_state = 1; pvars->damage.hit_sound = 0; pvars->damage.suckable = 0; pvars->damage.aim_height = 1.0f;
    moby_set_variant_colors(moby);
    pvars->unk_934 = -1;
    moby_set_state(moby, 1, 0);
    if (moby->cur_seq) moby_anim_blend(moby, 0, 0, 0);
    if (pvars->unk_94C) {
        moby_set_state(moby, 31, -1);
        if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 3);
    }
    if (pvars->unk_954) {
        if (moby->cur_seq != 6) moby_anim_blend(moby, 6, 0, 5);
        moby_set_state(moby, 4, -1);
    }
    if (pvars->unk_950 != -1) {
        moby_set_state(moby, 5, -1);
        if (moby->cur_seq != 6) moby_anim_blend(moby, 6, 0, 8);
    }
    if (pvars->unk_958) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_set_state(moby, 37, 5);
    }
    return 0;
}
/* localdecomp:end func_L06_0034F9B8 */

/* localdecomp:start func_L06_0034FCC8 */
extern void moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_killed(void *, s32, s32);
extern u8 zero_vector_phoenix_attack;
extern s32 ninjabot_death_sound;
__asm__(".extern D_L06_001DD29C, 4");

/* Kills the Ninjabot: unless its pvars say otherwise, plays two sounds and throws debris, then
   reports the moby as killed. Does nothing when skip is nonzero. */
void ninjabot_die(struct Moby *moby, s32 skip) {
    if (skip == 0) {
        struct NinjabotVars *pvars = moby->pvar;
        if (pvars->damage.sucked_in == 0 && pvars->damage.swallowed == 0 && pvars->damage.life_state != 2) {
            moby_play_sound(ninjabot_death_sound, 0, moby);
            moby_play_sound(9, 0, moby);
            crate_debris_spawn(moby, 0x3FFF, &zero_vector_phoenix_attack, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        }
        moby_killed(moby, 0, 3);
    }
}
/* localdecomp:end func_L06_0034FCC8 */

/* localdecomp:start func_L06_0034FDA8 */

extern char camera_transform_megabot[];
extern void timer_tick(void *);
extern void joint_layer_target_scale_by_flag(struct Moby *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(struct Moby *);

/* End of the Ninjabot's frame: ticks two timers and the time-in-state counter, sets the scale of
   a joint layer and, when the moby is within 24 units of `camera_transform_megabot` (probably the camera)
   and +0x31 is set, probes the ground under it. */
void ninjabot_post_update(struct Moby *m) {
    char *pvars = m->pvar;

    timer_tick(pvars + 2256);
    timer_tick_short(pvars + 2260);
    if (m->state_time < 0xFFFF) {
        m->state_time++;
    }
    joint_layer_target_scale_by_flag(m, pvars + 576, 10, 1, 2.5f);
    if (m->in_view != 0 && vec_distance_squared(camera_transform_megabot, (u8 *)&m->position) < 576.0f) {
        moby_ground_probe(m);
        m->shadow_range = 22;
    }
}
/* localdecomp:end func_L06_0034FDA8 */

/* localdecomp:start func_L06_0034FE60 */
extern u16 *moby_groups[];
extern u8 *moby_array_starship_phoenix_under_attack;
__asm__(".extern D_L06_001DED9C, 16");
extern s32 moby_group_total;

/* Walks the moby's group and sets the flag at pvar +0x8D8 on every member of the same class, and
   pvar +0x3D8 on members of class 0x1625, so that the group reacts to one member being hit. */
void ninjabot_alert_group(struct Moby *moby) {
    u16 *entry;
    struct Moby *member;
    struct NinjabotAlertGroupVars *member_pvars;
    if (moby->group == 0xFF) return;
    entry = moby_groups[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_total && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups[moby->group])) {
        member = moby_array_starship_phoenix_under_attack + ((*entry & 0x7FFF) << 8);
        if (member == 0) break;
        if (member->oclass == moby->oclass) {
            member_pvars = member->pvar;
            if (member_pvars != 0) member_pvars->unk_8D8 = 1;
        }
        if (member->oclass == 0x1625) {
            member_pvars = member->pvar;
            if (member_pvars != 0) member_pvars->unk_3D8 = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L06_0034FE60 */
