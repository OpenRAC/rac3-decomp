#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_boss_wriggle_point.h"
#include "structs/shared_effects_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


extern u8 zero_vector_vidcomic_boss[8];
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);

/* localdecomp:start func_L31_0034BB58 */
#include "vu0.h"

__asm__(".extern D_L31_001DD218, 4");
__asm__(".extern D_L31_001DD224, 4");
__asm__(".extern D_L31_001DD220, 4");

extern f32 vidcomic_boss_segment_path_step;
extern f32 vidcomic_boss_wriggle_frequency;
extern f32 vidcomic_boss_wriggle_amplitude;
extern f32 vidcomic_boss_path_length;
extern vu0_v4 vidcomic_boss_wriggle_axis;
extern void vidcomic_boss_path_point_by_length(void *, vu0_v4 *, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Writes to out the point at fraction t of the boss's path, pushed sideways by a sine wave that
   varies with the distance along the path, so that the body wriggles. */
void vidcomic_boss_wriggle_point(void *moby, vu0_v4 *out, f32 t) {
    vu0_v4 sideways;
    vu0_v4 point;
    vu0_v4 ahead;
    vu0_v4 behind;
    vu0_v4 tangent;
    f32 ahead_t;
    f32 behind_t;
    f32 wave_offset;

    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    ahead_t = t + vidcomic_boss_segment_path_step;
    if (ahead_t > 1.0f) {
        ahead_t = 1.0f;
    }
    behind_t = t - vidcomic_boss_segment_path_step;
    if (behind_t < 0.0f) {
        behind_t = 0.0f;
    }
    vidcomic_boss_path_point_by_length(moby, &ahead, ahead_t);
    vidcomic_boss_path_point_by_length(moby, &point, t);
    vidcomic_boss_path_point_by_length(moby, &behind, behind_t);
    wave_offset = vidcomic_boss_wriggle_amplitude * fast_sin(angle_wrap_front(vidcomic_boss_path_length * 6.2831855f * vidcomic_boss_wriggle_frequency * t));
    vec_sub_ba(&tangent, &ahead, &behind);
    vec3_cross(&sideways, &tangent, &vidcomic_boss_wriggle_axis);
    vec_set_length(&sideways, &sideways, wave_offset);
    vec_add_ab(out, &point, &sideways);
}
/* localdecomp:end func_L31_0034BB58 */

/* localdecomp:start func_L31_0034BCA8 */
#include "vu0.h"


typedef struct {
    void *owner;
    u8 pad4[0x4];
    s32 unk_08;
} VidcomicBossDebrisList;


typedef struct {
    u8 pad0[0xD4];
    s32 timer;
    u8 padD8[0x158 - 0xD8];
    struct Moby *child;
} VidcomicBossDeathVars;


typedef struct {
    vu0_q colour;
    u8 pad10[0x30];
} VidcomicBossJointScaleRow;

__asm__(".extern D_L31_001DD250, 4");
__asm__(".extern D_L31_001DD1FC, 4");
extern s32 vidcomic_boss_death_frames;
extern f32 vidcomic_boss_death_shrink_joints;
extern void *vidcomic_boss_thrown_pieces[] __attribute__((section(".sdata")));
extern VidcomicBossJointScaleRow vidcomic_boss_joint_scales[];

/* Runs one frame of the boss's death: a position moving from joint 30 down to joint 0 as the
   timer runs out spawns explosions and throws off body pieces, and shrinks the joints near it
   through their joint layers. */
/* t is one temporary used twice: the integer part of pos in the then-block, then the loop divisor
 * read once before the loop. Retail keeps both values in $f1, one after the other, as one variable
 * does; with the divisor read inside the loop, cse merges the two cvt.s.w (2 rows). */
void vidcomic_boss_death_update(struct Moby *moby) {
    extern s32 explosion_spawn(vu0_v4 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                                 s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                 s32, s32);
    extern void vidcomic_throw_piece(struct Moby *, vu0_v4 *, s32);
    extern void moby_point_position(void *, s32, void *);
    extern void vec_scale(void *, void *, f32);
    VidcomicBossDeathVars *vars = moby->pvar;
    VidcomicBossDebrisList *pieces_vars = vars->child->pvar;
    vu0_v4 point;
    vu0_v4 next_point;
    vu0_v4 joint_scale;
    f32 progress;
    f32 joint_pos;
    f32 frac;
    f32 joint_f;
    f32 t;
    s32 piece;
    s32 joint;
    s32 i;

    progress = 1.0f - (f32)vars->timer / (f32)vidcomic_boss_death_frames;
    piece = progress / 0.0714286f;
    joint_pos = (1.0f - progress) * 30.0f;
    if ((pieces_vars != 0 && vidcomic_boss_thrown_pieces[piece] == 0) || (pieces_vars->owner == moby && pieces_vars->unk_08 == 0)) {
        joint = joint_pos;
        moby_point_position(moby, joint, &point);
        moby_point_position(moby, joint + 1, &next_point);
        t = cvtws_asm(joint_pos);
        joint_f = t;
        joint_f = cvtsw_asm(joint_f);
        if (joint_pos - joint_f != 0.0f) {
            t = cvtsw_asm(t);
            frac = joint_pos - t;
            vec_scale(&next_point, &next_point, frac);
            vec_scale(&point, &point, 1.0f - frac);
            vec_add_ab(&point, &point, &next_point);
        }
        explosion_spawn(&point, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                          1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        vidcomic_throw_piece(moby, &point, piece);
    }
    t = vidcomic_boss_death_shrink_joints;
    for (i = 0; i < 30; i++) {
        joint_f = i;
        if (joint_pos < joint_f) {
            vidcomic_boss_joint_scales[i].colour = *(vu0_q *)zero_vector_vidcomic_boss;
        } else {
            joint_f = fabs_asm(joint_f - joint_pos) / t;
            if (1.0f < joint_f) {
                joint_f = 1.0f;
            }
            joint_scale.x = joint_scale.y = joint_scale.z = joint_f;
            vidcomic_boss_joint_scales[i].colour = *(vu0_q *)&joint_scale;
        }
    }
}
/* localdecomp:end func_L31_0034BCA8 */

/* localdecomp:start func_L31_0034BF90 */
#include "vu0.h"

typedef struct {
    f32 pos[4];
    u8 pad10[0x10];
    u8 state;
    u8 pad21[0x3];
    VidcomicBossClass *cls;
    u8 pad28[0x4];
    f32 scale;
    u8 pad30[0x13];
    u8 cur_seq;
    u8 pad44[0x1C];
    u8 flags;
    u8 pad61[0x7];
    struct VidcomicBossVars *vars;
    u8 pad6C[0x3C];
    u8 hit;
    u8 padA9[0x17];
    u8 c0[0x30];
    u8 f0[0x10];
} VidcomicBossMoby;


typedef struct {
    u8 pad0[0x20];
    VidcomicBossMoby *moby;
    u8 pad24[0x8];
    f32 unk_2C;
} VidcomicBossHit;


typedef struct VidcomicBossVars {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    u8 pad36[0xE];
    u8 damage;
    u8 pad45[0x2B];
    u8 pulse[0x7];
    u8 unk_77;
    u8 pad78[0x60];
    s32 hit_cooldown;
    u8 padDC[0x34];
    u8 unk_110[0xC];
    s32 unk_11C;
    u8 pad120[0x20];
    u8 velocity[0x10];
    struct Moby *moby;
    s32 unk_154;
} VidcomicBossVars;


extern u8 hero_position[];
extern s32 vidcomic_boss_anim_blend_frames;
__asm__(".extern D_L31_001DD1B0, 4");
extern f32 vidcomic_boss_contact_radius;
__asm__(".extern D_L31_001DD214, 4");
extern s32 vidcomic_boss_hit_cooldown_frames;
__asm__(".extern D_L31_001DD258, 4");
extern f32 vidcomic_boss_bound_radius;
__asm__(".extern D_L31_001DD29C, 4");
extern vu0_v4 vidcomic_boss_center __attribute__((section(".sdata")));
extern f32 vidcomic_boss_meter_top_value;
extern f32 vidcomic_boss_meter_top_max;
extern f32 vidcomic_boss_meter_middle_value;
extern f32 vidcomic_boss_meter_middle_max;
extern f32 vidcomic_boss_meter_bottom_value;
extern f32 vidcomic_boss_meter_bottom_max;

extern VidcomicBossHit *damage_queue_get(void *, s32, s32);
extern void moby_colour_pulse_update(void *, void *);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_empty_update_15(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern int vidcomic_point_in_view(void *, float);
extern f32 vec_distance(void *, void *);
extern s32 timer_tick(void *);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void func_L31_00412DF0(void *);
extern s32 moby_set_state(void *, s32, s32);

/* Per-frame upkeep of the boss's body: takes damage from hits, plays a sound when the head
   leaves view near the hero, switches to the dying state once health is gone and both ends are
   in view, makes every joint damaging, updates the animation and health meter, and sets the
   bounding sphere around the body. */
void vidcomic_boss_body_update(VidcomicBossMoby *moby) {
    VidcomicBossVars *vars = moby->vars;
    VidcomicBossHit *hit;
    vu0_v4 head_pos;
    vu0_v4 tail_pos;
    vu0_v4 away;
    vu0_v4 joint_pos;
    s32 joint;
    u8 state;

    hit = damage_queue_get(moby, 0x10000, 0);
    moby_colour_pulse_update(moby, vars->pulse);
    if (hit != 0) {
        if (0.0f < hit->unk_2C && moby->state != 0x42 && hit->moby != 0) {
            s16 source_class = ((struct Moby *)hit->moby)->oclass;
            if ((source_class == 0x1363 || source_class == 0x1EF9 || source_class == 0x15C6) && vars->hit_cooldown == 0) {
                vars->health -= hit->unk_2C;
                if (!(vars->health <= 0.0f)) {
                    class_sound_play(2, 0, hit->moby ? (s32)hit->moby : (s32)moby, 0x165E);
                    vars->unk_77 = 0xFF;
                    moby_hit_flash_start_front(moby, vars->pulse);
                    vars->hit_cooldown = vidcomic_boss_hit_cooldown_frames;
                    moby_empty_update_15(moby, hit);
                    if (moby->cur_seq != 1) {
                        moby_anim_blend(moby, 1, 0, (vidcomic_boss_anim_blend_frames * 5 + 2) / 6);
                    }
                }
            }
        }
        moby->hit = 0xFF;
    }
    moby_point_position(moby, 0, &head_pos);
    if (vidcomic_point_in_view(&head_pos, 1.5f)) {
        vars->unk_11C = 1;
    } else {
        if (vars->unk_11C != 0) {
            struct HeroPositionRecord *ratchet = hero_position;
            if (vec_distance(&head_pos, ratchet) < 30.0f) {
                class_sound_play(6, 0, ratchet->owner, 0x165E);
            }
        }
        vars->unk_11C = 0;
    }
    moby_point_position(moby, 0x1E, &tail_pos);
    state = moby->state;
    if (state != 0x42 && state != 4 && state != 0xFE && state != 0xFD && vars->health <= 0.0f) {
        if (vidcomic_point_in_view(&head_pos, 1.5f) && vidcomic_point_in_view(&tail_pos, 1.5f)) {
            moby_set_state(moby, 4, -1);
        }
    }
    timer_tick(&vars->hit_cooldown);
    timer_tick(vars->unk_110);
    state = moby->state;
    if (state != 0x42 && state != 4 && state != 1 && state != 5 && state != 6 && state != 0xFD && state != 0xFE && vars->hit_cooldown == 0) {
        for (joint = 0; joint < 0x1F; joint++) {
            moby_point_position(moby, joint, &joint_pos);
            vec_sub_ba(&away, hero_position, &joint_pos);
            vec_set_length(&away, &away, 1.0f);
            vidcomic_ball_damage((s32)moby, (u8 *)&away, 1, -1, (s32)&joint_pos, 0, (f32)vars->damage,
                              vidcomic_boss_contact_radius * moby->scale / moby->cls->unk_24);
        }
    }
    if (vars->moby != 0) {
        if ((u8)(vars->moby->state + 3) < 2) {
            vars->moby = 0;
        } else {
            vidcomic_move_with_gravity(vars->moby, (u8 *)vars->moby + 0x10, vars->velocity, -0.0095f, 0.5f, 0.07f, 0.05f, 0.05f, 0.08f, 0.0f, 0);
        }
    }
    if (moby->flags & 2) {
        state = moby->state;
        if (state == 4 || state == 0x42) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, (vidcomic_boss_anim_blend_frames * 5 + 2) / 6);
            }
        } else if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, (vidcomic_boss_anim_blend_frames * 5 + 2) / 6);
        }
    }
    if (vars->unk_154 == 0 && (state = moby->state) != 0x42 && state != 4 && state != 0 && state != 5 && state != 6) {
        /* The health meter is split into three parts. */
        s32 third = vars->max_health / 3;
        vidcomic_boss_meter_top_max = third;
        vidcomic_boss_meter_middle_max = third;
        vidcomic_boss_meter_bottom_max = (f32)vars->max_health - vidcomic_boss_meter_top_max - vidcomic_boss_meter_middle_max;
        vidcomic_boss_meter_top_value = vars->health - vidcomic_boss_meter_top_max - vidcomic_boss_meter_bottom_max;
        if (vidcomic_boss_meter_top_value < 0.0f) {
            vidcomic_boss_meter_top_value = 0.0f;
        }
        vidcomic_boss_meter_middle_value = vars->health - vidcomic_boss_meter_bottom_max;
        if (vidcomic_boss_meter_middle_value > vidcomic_boss_meter_middle_max) {
            vidcomic_boss_meter_middle_value = vidcomic_boss_meter_middle_max;
        } else if (vidcomic_boss_meter_middle_value < 0.0f) {
            vidcomic_boss_meter_middle_value = 0.0f;
        }
        vidcomic_boss_meter_bottom_value = vars->health;
        if (vidcomic_boss_meter_bottom_value > vidcomic_boss_meter_bottom_max) {
            vidcomic_boss_meter_bottom_value = vidcomic_boss_meter_bottom_max;
        } else if (vidcomic_boss_meter_bottom_value < 0.0f) {
            vidcomic_boss_meter_bottom_value = 0.0f;
        }
    } else if (vars->unk_154 == 0) {
        vidcomic_boss_meter_top_max = 0.0f;
    }
    moby->pos[0] = vidcomic_boss_center.x * 1024.0f;
    moby->pos[1] = vidcomic_boss_center.y * 1024.0f;
    moby->pos[2] = vidcomic_boss_center.z * 1024.0f;
    moby->pos[3] = vidcomic_boss_bound_radius * 1024.0f;
    mat3_from_euler_vu0(moby->c0, moby->f0);
    func_L31_00412DF0(moby);
}
/* localdecomp:end func_L31_0034BF90 */

/* localdecomp:start func_L31_0034C5A0 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x120];
    vu0_v4 pos;
    f32 unk_130;
    f32 unk_134;
    s32 unk_138;
} VidcomicBossLayoutVars;


typedef struct {
    f32 m[4][4];
} VidcomicBossJointLayer;

typedef struct {
    u8 pad0[0x10];
    VidcomicBossJointLayer m[36];
} VidcomicBossJointLayers;

__asm__(".extern D_L31_001DD218, 4");
__asm__(".extern D_L31_001DD228, 4");
__asm__(".extern D_L31_001DD22C, 4");
__asm__(".extern D_L31_001DD230, 4");
__asm__(".extern D_L31_001DD234, 4");
__asm__(".extern D_L31_001DD238, 4");
__asm__(".extern D_L31_001DD23C, 4");
extern f32 D_L31_001DD228;
extern f32 D_L31_001DD22C;
extern f32 vidcomic_boss_joint32_swing_angle;
extern f32 vidcomic_boss_joint33_swing_angle;
extern s32 vidcomic_boss_joint32_swing_period;
extern s32 vidcomic_boss_joint33_swing_period;
extern s32 vidcomic_spawner_frame_counter __attribute__((section(".sdata")));
extern vu0_v4 vidcomic_boss_center_0034C5A0 __attribute__((section(".sdata")));
extern f32 vidcomic_boss_segment_distances[];
extern VidcomicBossJointLayer vidcomic_boss_joint_turns[];
extern VidcomicBossJointLayers vidcomic_boss_joint_layers;

extern void vidcomic_boss_wriggle_point(void *, vu0_v4 *, f32);
extern void vidcomic_boss_path_point_at_distance(struct Moby *, vu0_v4 *, vu0_v4 *, vu0_v4 *, f32, f32);
extern f32 vidcomic_boss_path_heading(vu0_v4 *, vu0_v4 *);
extern void quat_from_axis_rotation(void *, s32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 fast_cos(f32);

/* Lays the boss along its path with the head at fraction t: places 30 segments at fixed
   distances behind the head, sets each joint's turn relative to the one before, records where
   the body crosses either side edge, centers the bounding point on the segments and animates
   joint layers 32 to 35. */
void vidcomic_boss_place_segments(struct Moby *moby, f32 t) {
    VidcomicBossLayoutVars *vars = moby->pvar;
    vu0_v4 previous_pos;
    vu0_v4 segment_pos;
    vu0_v4 blend;
    vu0_v4 segment_t;
    f32 previous_angle = 0.0f;
    f32 angle;
    f32 side;
    s32 i;
    f32 swing;

    qzero(&vidcomic_boss_center_0034C5A0);
    vars->unk_138 = 0;
    if (t > 1.0f - vidcomic_boss_segment_path_step * 0) {
        t = 1.0f - vidcomic_boss_segment_path_step * 0;
    } else if (t < vidcomic_boss_segment_path_step * 30) {
        t = vidcomic_boss_segment_path_step * 30;
    }
    vidcomic_boss_wriggle_point(moby, &previous_pos, t);
    moby->position = previous_pos;
    for (i = 0; i < 30; i++) {
        vidcomic_boss_path_point_at_distance(moby, &segment_pos, &segment_t, &previous_pos, t, vidcomic_boss_segment_distances[i]);
        vec_add_ab(&vidcomic_boss_center_0034C5A0, &vidcomic_boss_center_0034C5A0, &segment_pos);
        angle = vidcomic_boss_path_heading(&segment_pos, &previous_pos);
        quat_from_axis_rotation(&vidcomic_boss_joint_turns[i], 1, angle - previous_angle);
        side = (t - vars->unk_130) * (segment_t.x - vars->unk_130);
        if (side < 0.0f) {
            vars->unk_138 = 1;
            vec_scale(&blend, &segment_pos, fabs_asm((t - vars->unk_130) / (t - segment_t.x)));
            vec_scale(&vars->pos, &previous_pos, fabs_asm((segment_t.x - vars->unk_130) / (t - segment_t.x)));
            vec_add_ab(&vars->pos, &vars->pos, &blend);
        }
        side = (t - vars->unk_134) * (segment_t.x - vars->unk_134);
        if (side < 0.0f) {
            vars->unk_138 = 2;
            vec_scale(&blend, &segment_pos, fabs_asm((t - vars->unk_134) / (t - segment_t.x)));
            vec_scale(&vars->pos, &previous_pos, fabs_asm((segment_t.x - vars->unk_134) / (t - segment_t.x)));
            vec_add_ab(&vars->pos, &vars->pos, &blend);
        }
        previous_angle = angle;
        t = segment_t.x;
        previous_pos = segment_pos;
        if (t > 1.0f - vidcomic_boss_segment_path_step * i) {
            t = 1.0f - vidcomic_boss_segment_path_step * i;
        } else if (t < (30 - i) * vidcomic_boss_segment_path_step) {
            t = (30 - i) * vidcomic_boss_segment_path_step;
        }
    }
    vec_scale(&vidcomic_boss_center_0034C5A0, &vidcomic_boss_center_0034C5A0, 1.0f / 30.0f);
    vidcomic_boss_joint_layers.m[34].m[1][0] = vidcomic_boss_joint_layers.m[32].m[1][0] = D_L31_001DD228;
    vidcomic_boss_joint_layers.m[34].m[1][2] = vidcomic_boss_joint_layers.m[32].m[1][2] = D_L31_001DD22C;
    swing = vidcomic_boss_joint32_swing_angle * 0.5f * (fast_cos(angle_wrap_front(vidcomic_spawner_frame_counter * 6.2831855f / vidcomic_boss_joint32_swing_period)) + 1.0f);
    quat_from_axis_rotation(&vidcomic_boss_joint_layers.m[32], 1, swing);
    swing = vidcomic_boss_joint32_swing_angle * 0.5f * (fast_sin(angle_wrap_front(vidcomic_spawner_frame_counter * 6.2831855f / vidcomic_boss_joint32_swing_period)) + 1.0f);
    quat_from_axis_rotation(&vidcomic_boss_joint_layers.m[34], 1, -swing);
    swing = vidcomic_boss_joint33_swing_angle * 0.5f * (fast_cos(angle_wrap_front(vidcomic_spawner_frame_counter * 6.2831855f / vidcomic_boss_joint33_swing_period)) + 1.0f);
    quat_from_axis_rotation(&vidcomic_boss_joint_layers.m[33], 1, swing);
    swing = vidcomic_boss_joint33_swing_angle * 0.5f * (fast_sin(angle_wrap_front(vidcomic_spawner_frame_counter * 6.2831855f / vidcomic_boss_joint33_swing_period)) + 1.0f);
    quat_from_axis_rotation(&vidcomic_boss_joint_layers.m[35], 1, -swing);
}
/* localdecomp:end func_L31_0034C5A0 */

/* localdecomp:start func_L31_0034CA18 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x120];
    vu0_v4 pos;
    u8 pad130[0x138 - 0x130];
    s32 unk_138;
    f32 unk_13C;
} VidcomicBossCrossingVars;


__asm__(".extern D_L31_001DD27C, 4");
__asm__(".extern D_L31_001DD28C, 4");
__asm__(".extern D_L31_001DD288, 4");
__asm__(".extern D_L31_001DD274, 4");
__asm__(".extern D_L31_001DD298, 4");
__asm__(".extern D_L31_001DD294, 4");
__asm__(".extern D_L31_001DD270, 4");
__asm__(".extern D_L31_001DD284, 4");
__asm__(".extern D_L31_001DD280, 4");
__asm__(".extern D_L31_001DD290, 4");
__asm__(".extern D_L31_001DD278, 4");
__asm__(".extern D_L31_001DD26C, 4");
__asm__(".extern D_L31_001DD264, 4");
extern s32 hero_moby[];
extern f32 vidcomic_boss_debris_per_frame;
extern f32 vidcomic_boss_debris_scale_min;
extern f32 vidcomic_boss_debris_scale_max;
extern f32 vidcomic_boss_debris_height_jitter;
extern f32 vidcomic_boss_debris_speed_min;
extern f32 vidcomic_boss_debris_speed_max;
extern f32 vidcomic_boss_debris_inset;
extern f32 vidcomic_boss_debris_radius_min_scale;
extern f32 vidcomic_boss_debris_radius_max_scale;
extern f32 vidcomic_boss_debris_max_spin;
extern s32 vidcomic_boss_debris_model_class;
extern f32 vidcomic_boss_debris_gravity;
extern s32 vidcomic_boss_debris_arm_delay;
extern f32 rand_range(f32, f32);
extern f32 lerp(f32, f32, f32);
/* the definition (L31_003ABC08.c) lists its ints first; ints and floats take registers apart, and
 * this interleaving gives retail's argument-move order */
extern u8 *vidcomic_debris_spawn(vu0_q *, vu0_q *, s32, s32, f32, f32, s32, s32, f32, f32);

/* While the body is crossing a side edge of the arena, plays a sound and throws a lump of debris
   from the crossing point at intervals, sent inwards with a random height, speed, size and spin. */
void vidcomic_boss_breach_debris(struct Moby *moby) {
    VidcomicBossCrossingVars *vars = moby->pvar;
    vu0_v4 velocity;
    vu0_v4 pos;
    f32 scale;
    f32 radius;
    f32 spin;

    if (vars->unk_138 == 0) {
        return;
    }
    class_sound_play(1, 0, hero_moby[0], 0x165E);
    vars->unk_13C += vidcomic_boss_debris_per_frame;
    if (!(1.0f < vars->unk_13C)) {
        return;
    }
    scale = rand_range(vidcomic_boss_debris_scale_min, vidcomic_boss_debris_scale_max);
    vars->unk_13C -= 1.0f;
    pos = vars->pos;
    pos.z += rand_range(-vidcomic_boss_debris_height_jitter, vidcomic_boss_debris_height_jitter);
    qzero(&velocity);
    if (vars->unk_138 == 1) {
        velocity.x = rand_range(vidcomic_boss_debris_speed_min, vidcomic_boss_debris_speed_max);
        pos.x += vidcomic_boss_debris_inset;
    } else {
        velocity.x = -rand_range(vidcomic_boss_debris_speed_min, vidcomic_boss_debris_speed_max);
        pos.x -= vidcomic_boss_debris_inset;
    }
    radius = lerp(vidcomic_boss_debris_radius_min_scale, vidcomic_boss_debris_radius_max_scale,
                      (scale - vidcomic_boss_debris_scale_min) / (vidcomic_boss_debris_scale_max - vidcomic_boss_debris_scale_min));
    spin = rand_range(-vidcomic_boss_debris_max_spin, vidcomic_boss_debris_max_spin);
    vidcomic_debris_spawn((vu0_q *)&pos, (vu0_q *)&velocity, vidcomic_boss_debris_model_class, 0, scale, vidcomic_boss_debris_gravity, vidcomic_boss_debris_arm_delay, (s32)moby, radius, spin);
}
/* localdecomp:end func_L31_0034CA18 */
