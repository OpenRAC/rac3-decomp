#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/variants/levels/04_marcadia/gameplay/galactic_ranger_solo_set_sequence.h"
#include "pvars/marcadia.h"
#include "structs/hero.h"
#include "structs/marcadia_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/weapon.h"

/* localdecomp:start func_L04_003CE760 */
extern void moby_anim_blend(void *, s32, s32, s32);

/* Blends the ranger's legs to a sequence, and the torso with them, unless the legs already play
   it. */
void galactic_ranger_solo_set_sequence(struct Moby *moby, s32 sequence, s32 keyframe, s32 ticks) {
    struct GalacticRangerSoloVars *pvars = moby->pvar;
    if (moby->cur_seq != sequence) {
        moby_anim_blend(moby, sequence, keyframe, ticks);
        moby_anim_blend(pvars->torso, sequence, keyframe, ticks);
    }
}
/* localdecomp:end func_L04_003CE760 */

/* localdecomp:start func_L04_003CE7C8 */
__asm__(".extern D_L04_001DFD9C, 4");
extern u8 *moby_array;
extern s32 frame_counter;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_marcadia[];
extern u8 hero_position[];
extern void moby_colour_pulse_update(void *, void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern f32 moby_hit_damage(void *, void *);
extern void moby_bangles_break_by_health(void *, void *, void *);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern void vec_scale(f32 *, void *, f32);
extern s32 galactic_ranger_solo_knockback_setup(void *, void *, void *, s32);
extern void moby_set_state(void *, s32, s32);

/* Takes a pending hit on an enemy: scales and applies the damage to its health, picks a reaction
   level (1 light to 3 heavy, 4 dead; 6 replaces 1 to 3 when force_heavy is set), and unless the
   reaction is suppressed applies the knockback and switches to the reaction state. Returns the
   level, or 0 for no reaction. */
s32 galactic_ranger_solo_take_damage(struct Moby *moby, struct GalacticRangerSoloReactArg *react, s32 force_heavy) {
    s32 level = 0;
    struct GalacticRangerSoloVars *pvars;
    struct GalacticRangerSoloDamageRecord *damage_record;
    u8 *bangles;
    struct MobyHit *queued_hit;
    f32 damage;
    f32 raw_damage;
    f32 heavy_damage;
    s32 repeat_frames;
    f32 push[4];

    if (!(moby->mode_flags & 0x20)) {
        return 0;
    }
    pvars = moby->pvar;
    damage_record = pvars->damage_record;
    bangles = pvars->bangles;
    if (react == 0) {
        return 0;
    }
    if (damage_record == 0) {
        return 0;
    }
    moby_colour_pulse_update(moby, react);
    raw_damage = 0.0f;
    queued_hit = damage_queue_get(moby, 1, 0);
    if (timer_tick_short(damage_record->unk_06) == 0) {
        queued_hit = 0;
    }
    if (queued_hit != 0) {
        raw_damage = queued_hit->damage;
        if (react->unk_A8 != 0.0f && queued_hit->attacker != 0
            && moby->oclass == queued_hit->attacker->oclass) {
            queued_hit->damage = raw_damage * react->unk_A8;
        }
        if (force_heavy != 0) {
            queued_hit->damage = queued_hit->damage * react->unk_AC;
        }
    }
    damage = moby_hit_damage(moby, queued_hit);
    moby->hit = 0xFF;
    damage_record->health = damage_record->health - damage;
    if (bangles != 0) {
        moby_bangles_break_by_health(moby, bangles, damage_record);
    }
    if (damage == 0.0f) {
        return 0;
    }
    react->unk_70 = -1;
    if (queued_hit != 0 && queued_hit->attacker != 0) {
        react->unk_70 = ((u8 *)queued_hit->attacker - moby_array) >> 8;
    }
    {
        s32 ix = damage_record->unk_17;
        f32 k = ((struct WeaponRow *)(item_weapon_rows[ix] * 0xF0 + (u8 *)weapon_table_marcadia))->shots_per_second;
        repeat_frames = 300;
        heavy_damage = (f32)(s16)damage_record->unk_04 * react->unk_58;
        if (heavy_damage <= damage * k) {
            repeat_frames = 90;
        }
    }
    if (react->unk_77 == 0 && (repeat_frames * 5 + 2) / 6 < abs_asm(frame_counter - react->frame_counter_marcadia) && damage < heavy_damage) {
        damage = heavy_damage;
    }
    if (damage_record->health <= 0.0f) {
        level = 4;
    } else if ((f32)(s16)damage_record->unk_04 * react->unk_5C <= damage) {
        level = 3;
    } else if ((f32)(s16)damage_record->unk_04 * react->unk_58 <= damage) {
        level = 2;
    } else if (damage != 0.0f && react->unk_77 == 0 && queued_hit != 0 && queued_hit->attacker != 0
               && queued_hit->attacker->oclass == 0x47) {
        level = 2;
    } else if (raw_damage != 0.0f) {
        level = 1;
    }
    if (force_heavy != 0 && (u32)(level - 1) <= 2) {
        level = 6;
    }
    if (level >= 2 && queued_hit != 0 && damage_record->unk_17 == 9) {
        f32 f = moby_vec_horizontal_length(moby, &queued_hit->momentum, 0);
        vec_sub_ab(&queued_hit->momentum, &moby->position, hero_position);
        moby_vec_set_horizontal_length(moby, &queued_hit->momentum, &queued_hit->momentum, 0, f);
    }
    if (level == 0) {
        return 0;
    }
    if (react->unk_38 & 3) {
        return 0;
    }
    if (moby->behavior == react->substate && level < 4) {
        if (react->unk_75 != 0) {
            return 0;
        }
        if (react->unk_1A < 2) {
            return 0;
        }
    }
    if (queued_hit != 0 && (queued_hit->pushed & 1)) {
        *(vu0_q *)push = *(vu0_q *)&queued_hit->momentum;
    } else {
        vec_scale(push, moby->matrix, -1.0f);
        push[2] = 1.0f;
        push[3] = 5627.925f;
    }
    if (galactic_ranger_solo_knockback_setup(moby, react, push, level) != 0) {
        react->frame_counter_marcadia = frame_counter;
        if (react->substate != 0xFF) {
            moby_set_state(moby, react->state, react->substate);
        } else {
            moby_set_state(moby, react->state, -1);
        }
        react->unk_1A = 0;
    }
    return level;
}
/* localdecomp:end func_L04_003CE7C8 */

/* localdecomp:start func_L04_003CEC40 */
__asm__(".extern D_L04_001D673C, 4");
extern s32 level_custom_gravity;
extern void moby_hit_flash_start_front(void *, void *);
extern f32 vec_moby_space_z(void *, void *, s32);
extern void gravity_direction(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec_pack_scaled_bytes(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern s32 steer_reaction_direction(void *, f32 *, f32 *, f32, f32, f32);
extern f32 vec_length_xy(void *);
extern void set_vector_length_xy(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);

/* Sets up the reaction to a hit of the given level: marks the enemy dead for levels 4 and 5,
   works out the knockback velocity from the hit's push (following the level's gravity where it
   is not straight down) and the reaction's timers. Returns 1 for any level but 1. */
s32 galactic_ranger_solo_knockback_setup(void *moby_arg, void *react_arg, void *push, s32 level) {
    struct Moby *moby = moby_arg;
    struct MobyKnockbackStartKnock *react = react_arg;
    f32 *push_dir = push;
    vu0_v4 up;
    vu0_v4 vertical;
    vu0_v4 back;
    f32 scale;
    f32 minimum;
    f32 f;
    f32 minus_one = -1.0f;
    f32 s24 = react->unk_24;
    f32 s28 = react->unk_28;
    f32 s1c = react->unk_1C;
    f32 s20 = react->unk_20;
    f32 s2c = react->scale;

    switch (level) {
    case 1:
    case 2:
    case 3:
    case 6:
    default:
        react->unk_07 = 0xFF;
        break;
    case 4:
        react->unk_07 = 0xFF;
        react->unk_38 |= 1;
        moby->collision = 0;
        moby->mode_flags &= 0xEFFF;
        break;
    case 5:
        react->unk_07 = 0xFF;
        react->unk_38 |= 2;
        moby->collision = 0;
        moby->mode_flags &= 0xEFFF;
        break;
    }
    moby_hit_flash_start_front(moby, react);
    if (level != 1) {
        if (level_custom_gravity != 0) {
            minimum = 1.0f;
            scale = vec_moby_space_z(moby, push_dir, 0);
            if (scale < minimum)
                scale = minimum;
            gravity_direction(&moby->position, &up, 0);
            vec_set_length(&back, push_dir, -1.0f);
            vec_pack_scaled_bytes(&back, &react->angle);
            f = vec3_dot(&up, push_dir);
            vec_set_length(&vertical, &up, f);
            vec_sub_ab(push_dir, push_dir, &vertical);
            if (vec_length(push_dir) < minimum)
                vec_set_length(push_dir, push_dir, minimum);
            vec_scale((f32 *)(&react->bsphere_class), push_dir, s1c);
            vec_set_length(&vertical, &up, -s20 * scale);
            vec_add_ab(&react->bsphere_class, &react->bsphere_class, &vertical);
        } else {
            scale = 1.0f;
            steer_reaction_direction(moby, push_dir, push_dir, 5.0f, DEG_TO_RAD(45.0f), 4.0f);
            if (vec_length_xy(push_dir) < scale)
                set_vector_length_xy(push_dir, push_dir, scale);
            if (push_dir[2] < scale)
                push_dir[2] = scale;
            react->bsphere_class.x = push_dir[0] * s1c;
            react->bsphere_class.y = push_dir[1] * s1c;
            react->bsphere_class.z = push_dir[2] * s20;
            react->angle = angle_add(fast_atan2(push_dir[0], push_dir[1]), 3.14159f);
        }
        if (react->unk_76 != 0 && level < 4) {
            react->anim_step = 0.0f;
            react->unk_50 = 0.0f;
            react->minus_one = -1.0f;
            react->minus_one2 = -1.0f;
        } else {
            react->minus_one = minus_one;
            react->minus_one2 = minus_one;
            react->anim_step = s24;
            react->unk_50 = s28;
            react->scale = s2c;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_003CEC40 */

/* localdecomp:start func_L04_003CEF60 */
extern struct Hero hero;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec3_cross(void *, void *, void *);
extern void approach_eased_speed(f32 *, f32, f32, f32, f32);
extern f32 raycast_down_height_front(void *, s32, void *, f32);

/*
 * Flies the ranger one frame: steers its velocity (pvars +0x110) towards a point circling its home
 * position with limited turn and speed, sets the climb rate by state and by the hero's height,
 * moves it and records the ground height below.
 */
void galactic_ranger_solo_hover(struct Moby *moby, struct GalacticRangerSoloVars *pvars) {
    vu0_v4 goal;
    vu0_v4 to_goal;
    vu0_v4 goal_dir;
    vu0_v4 side;
    f32 limit;
    f32 old_climb;
    f32 goal_distance;
    struct Hero *hero_data;

    goal.x = fast_cos(pvars->angle) * pvars->unk_31C;
    goal.y = fast_sin(pvars->angle) * pvars->unk_31C;
    goal.z = 0.0f;
    vec_add_ab(&goal, &goal, &pvars->position);
    old_climb = pvars->walker.velocity.z;
    vec_sub_ab(&to_goal, &goal, &moby->position);
    pvars->walker.velocity.z = 0.0f;
    to_goal.z = 0.0f;
    vec_set_length(&goal_dir, &to_goal, 1.0f);
    vec3_cross(&side, &goal_dir, &moby->matrix[2]);
    vec_set_length(&side, &side, 1.0f);
    limit = vec3_dot(&side, &pvars->walker.velocity);
    if (0.0016000001f < limit) {
        limit = 0.0016000001f;
    } else if (limit < -0.0016000001f) {
        limit = -0.0016000001f;
    }
    vec_set_length(&side, &side, limit);
    vec_sub_ba(&pvars->walker.velocity, &pvars->walker.velocity, &side);
    goal_distance = vec_length_xy(&to_goal);
    limit = vec_length_xy(&pvars->walker.velocity);
    approach_eased_speed(&limit, goal_distance, 0.0032000002f, 0.0016000001f, 0.14000001f);
    vec_set_length(&goal_dir, &to_goal, 0.0032000002f);
    vec_add_ab(&pvars->walker.velocity, &pvars->walker.velocity, &goal_dir);
    if (limit < vec_length_xy(&pvars->walker.velocity)) {
        vec_set_length(&pvars->walker.velocity, &pvars->walker.velocity, limit);
    }
    if (moby->state == 0x12) {
        pvars->walker.velocity.z = old_climb + 0.040000003f;
        if (-0.10000001f < pvars->walker.velocity.z)
            pvars->walker.velocity.z = -0.10000001f;
    } else {
        pvars->walker.velocity.z = old_climb;
        hero_data = &hero;
        if (hero_data->state == 0xB0 && fabs_asm(hero_data->pos.z - moby->position.z) < 2.25f) {
            if (moby->position.z < hero_data->pos.z) {
                pvars->walker.velocity.z = old_climb - 0.020000001f;
                if (pvars->walker.velocity.z < -0.26000002f)
                    pvars->walker.velocity.z = -0.26000002f;
            } else {
                pvars->walker.velocity.z = old_climb + 0.020000001f;
                if (-0.18f < pvars->walker.velocity.z)
                    pvars->walker.velocity.z = -0.18f;
            }
        } else {
            pvars->walker.velocity.z = pvars->walker.velocity.z - 0.020000001f;
            if (pvars->walker.velocity.z < -0.22000001f)
                pvars->walker.velocity.z = -0.22000001f;
        }
    }
    vec_add_ba(&moby->position, &moby->position, &pvars->walker.velocity);
    pvars->walker.ground_z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
}
/* localdecomp:end func_L04_003CEF60 */

/* localdecomp:start func_L04_003CF2B8 */
extern void copy_memory_aligned(void *, void *, s32);
extern f32 rand_angle(void);
extern void matrix_from_angles(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_ring_fan(void *, s32, f32, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern f32 rand_range(f32, f32);

/* Draw callback for the jet flames under the ranger's points 1 and 2. In state 0x13 they shrink
   away over 6 frames; in state 0x11 a second flame grows and fades over 13. */
void galactic_ranger_solo_jets_draw(struct Moby *moby) {
    vu0_v4 rotation;
    vu0_v4 drop;
    vu0_v4 nozzle;
    vu0_v4 outer[4];
    vu0_v4 middle[4];
    vu0_v4 inner[4];
    struct GalacticRangerSoloVars *pvars = moby->pvar;
    f32 t;
    f32 k0;
    f32 k1;
    s32 i;
    s32 color;

    vec_scale((f32 *)&drop, moby->matrix, -0.1f);
    drop.z = drop.z - 0.15f;
    qzero(&rotation);
    rotation.z = rand_angle();
    matrix_from_angles(outer, &rotation);
    copy_memory_aligned(middle, outer, 0x40);
    copy_memory_aligned(inner, outer, 0x40);
    if (moby->state == 0x13) {
        if (pvars->timer_2F4 >= 6)
            return;
        t = (f32)pvars->timer_2F4 / 5.0f;
        k1 = 1.0f - t * 0.5f;
        k0 = 1.0f - t * 0.9f;
        vec_scale((f32 *)&outer[0], &outer[0], rand_range(0.9f, 1.1f) * 0.55f * k0);
        vec_scale((f32 *)&outer[1], &outer[1], rand_range(0.9f, 1.1f) * 0.55f * k0);
        vec_scale((f32 *)&outer[2], &outer[2], rand_range(0.8f, 1.2f) * 0.45f * k1);
        vec_scale((f32 *)&middle[0], &middle[0], rand_range(0.9f, 1.1f) * 0.3f * k0);
        vec_scale((f32 *)&middle[1], &middle[1], rand_range(0.9f, 1.1f) * 0.3f * k0);
        vec_scale((f32 *)&middle[2], &middle[2], rand_range(0.8f, 1.2f) * 0.9f * k1);
        vec_scale((f32 *)&inner[0], &inner[0], rand_range(0.9f, 1.1f) * 0.15f * k0);
        vec_scale((f32 *)&inner[1], &inner[1], rand_range(0.9f, 1.1f) * 0.15f * k0);
        vec_scale((f32 *)&inner[2], &inner[2], rand_range(0.8f, 1.2f) * k1);
    } else {
        vec_scale((f32 *)&outer[0], &outer[0], rand_range(0.9f, 1.1f) * 0.55f);
        vec_scale((f32 *)&outer[1], &outer[1], rand_range(0.9f, 1.1f) * 0.55f);
        vec_scale((f32 *)&outer[2], &outer[2], rand_range(0.8f, 1.2f) * 0.45f);
        vec_scale((f32 *)&middle[0], &middle[0], rand_range(0.9f, 1.1f) * 0.3f);
        vec_scale((f32 *)&middle[1], &middle[1], rand_range(0.9f, 1.1f) * 0.3f);
        vec_scale((f32 *)&middle[2], &middle[2], rand_range(0.8f, 1.2f) * 0.9f);
        vec_scale((f32 *)&inner[0], &inner[0], rand_range(0.9f, 1.1f) * 0.15f);
        vec_scale((f32 *)&inner[1], &inner[1], rand_range(0.9f, 1.1f) * 0.15f);
        vec_scale((f32 *)&inner[2], &inner[2], rand_range(0.8f, 1.2f));
    }
    for (i = 0; i < 2; i++) {
        moby_point_position(moby, i + 1, &nozzle);
        vec_sub_ab(&outer[3], &nozzle, &outer[2]);
        vec_add_ab(&outer[3], &outer[3], &drop);
        fx_ring_fan(outer, 0x1E, 0.0f, 0x7F00307F, 5, 1);
        vec_sub_ab(&middle[3], &nozzle, &middle[2]);
        vec_add_ab(&middle[3], &middle[3], &drop);
        fx_ring_fan(middle, 0x1E, 0.0f, 0x7F00607F, 5, 1);
        vec_sub_ab(&inner[3], &nozzle, &inner[2]);
        vec_add_ab(&inner[3], &inner[3], &drop);
        fx_ring_fan(inner, 0x1E, 0.0f, 0x7F00307F, 6, 1);
    }
    if (moby->state == 0x11) {
        if (pvars->timer_2F4 >= 13)
            return;
        t = (f32)pvars->timer_2F4 / 12.0f;
        k0 = t * -0.70000005f + 1.2f;
        k1 = t * 1.6f + 0.15f;
        vec_set_length(&outer[0], &outer[0], k0 * rand_range(0.95f, 1.05f));
        vec_set_length(&outer[1], &outer[1], k0 * rand_range(0.95f, 1.05f));
        vec_set_length(&outer[2], &outer[2], k1 * rand_range(0.95f, 1.05f));
        if (t < 0.8f)
            color = 0x7F20307F;
        else
            color = colour_lerp(0x7F20307F, 0x7F000000, (t - 0.8f) * 5.0f);
        for (i = 0; i < 2; i++) {
            moby_point_position(moby, i + 1, &nozzle);
            vec_sub_ab(&outer[3], &nozzle, &outer[2]);
            vec_add_ab(&outer[3], &outer[3], &drop);
            fx_ring_fan(outer, 0x1E, 0.0f, color, 4, 1);
        }
    }
}
/* localdecomp:end func_L04_003CF2B8 */
