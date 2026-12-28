#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/system_types.h"

/* localdecomp:start func_L19_003D7AE8 */
extern void gravity_up(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void fx_beam(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);

/* Draw callback of the pad: two scrolling beams rising from it along the level's up direction. */
void teleport_pad_draw_beams(struct Moby *moby) {
    struct TeleportPadDrawBeamsVars *pvars = moby->pvar;
    vu0_v4 top;
    vu0_v4 base;
    f32 scroll;

    if (pvars == 0)
        return;
    scroll = pvars->scroll - 0.021f;
    pvars->scroll = scroll;
    if (scroll <= -8.0f)
        pvars->scroll = scroll + 8.0f;
    gravity_up(&moby->position, &top);
    vec_scale(&top, &top, 1.9f);
    vec_add_ba(&top, &moby->position, &top);
    base = moby->position;
    fx_beam(&base, &top, 0x1A, 1, 0.55f, 1.0f, pvars->scroll, 0x53FF7F40, 0x53FF7F40, 0xFF7F40, 0xFF7F40);
    gravity_up(&moby->position, &top);
    vec_scale(&top, &top, 2.5f);
    vec_add_ba(&top, &moby->position, &top);
    base = moby->position;
    fx_beam(&base, &top, 0x1A, 1, 0.65f, 1.0f, pvars->scroll, 0x53FF7F40, 0x53FF7F40, 0xFF7F40, 0xFF7F40);
}
/* localdecomp:end func_L19_003D7AE8 */

/* localdecomp:start func_L19_003D7C88 */
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ f32 angle;
    /* 0x2C */ f32 angle2;
} TeleportFanPvars;
__asm__(".extern D_L19_001DECE0, 4");
__asm__(".extern D_L19_001DECE4, 4");
__asm__(".extern D_L19_001DECE8, 4");
__asm__(".extern D_L19_001DECEC, 4");
__asm__(".extern D_L19_001DECF0, 4");
__asm__(".extern D_L19_001DECF4, 4");
extern f32 teleport_fan_height;
extern f32 teleport_fan_scale_y;
extern f32 teleport_fan_scale_x;
extern s32 D_L19_001DECEC;
extern s32 D_L19_001DECF0;
extern f32 teleport_fan_outer_scroll;
extern s32 teleport_fan_glow_level;
extern f32 teleport_fan_inner_scroll;
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void matrix_from_angles(void *, void *);
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);

/* Draws two counter-turning fans of strips around the pad, brighter the longer it has been
   active. */
void teleport_pad_draw_fans(struct Moby *moby) {
    vu0_v4 matrix[4];
    vu0_v4 pos;
    vu0_v4 up;
    vu0_v4 angles;
    vu0_v4 offset;
    TeleportFanPvars *pvars;

    pvars = moby->pvar;
    if (pvars == 0)
        return;
    pos = moby->position;
    pos.z = pos.z - 0.25f;
    up = moby->matrix[2];
    pvars->angle = angle_add(pvars->angle, DEG_TO_RAD(1.0f));
    angles.x = 0.0f;
    angles.y = -fast_atan2(vec_length_xy(&up), up.z) + -DEG_TO_RAD(90.0f);
    angles.z = pvars->angle;
    angles.w = 1.0f;
    matrix_from_angles(matrix, &angles);
    offset = moby->matrix[2];
    vec_scale(&offset, &offset, teleport_fan_height);
    vec_add_ab(&pos, &pos, &offset);
    matrix[3] = pos;
    vec_scale(&matrix[0], &matrix[0], teleport_fan_scale_x);
    vec_scale(&matrix[1], &matrix[1], teleport_fan_scale_y);
    vec_scale(&matrix[2], &matrix[2], teleport_fan_height);
    teleport_fan_inner_scroll = teleport_fan_inner_scroll + 0.05f;
    if (7.0f <= teleport_fan_inner_scroll)
        teleport_fan_inner_scroll = teleport_fan_inner_scroll - 7.0f;
    fx_ring_fan(matrix, D_L19_001DECEC, ((teleport_fan_glow_level * 3) << 24) | 0xFF8080, 5, 1, teleport_fan_inner_scroll);

    up = moby->matrix[2];
    pvars->angle2 = angle_add(pvars->angle2, -DEG_TO_RAD(0.75f));
    angles.x = 0.0f;
    angles.y = -fast_atan2(vec_length_xy(&up), up.z) + -DEG_TO_RAD(90.0f);
    angles.z = pvars->angle2;
    angles.w = 1.0f;
    matrix_from_angles(matrix, &angles);
    matrix[3] = pos;
    vec_scale(&matrix[0], &matrix[0], teleport_fan_scale_x * 1.25f);
    vec_scale(&matrix[1], &matrix[1], teleport_fan_scale_y * 1.25f);
    vec_scale(&matrix[2], &matrix[2], teleport_fan_height);
    teleport_fan_outer_scroll = teleport_fan_outer_scroll + 0.03f;
    if (7.0f <= teleport_fan_outer_scroll)
        teleport_fan_outer_scroll = teleport_fan_outer_scroll - 7.0f;
    fx_ring_fan(matrix, D_L19_001DECF0, ((teleport_fan_glow_level * 3) << 24) | 0xFF8080, 4, 1, teleport_fan_outer_scroll);
}
/* localdecomp:end func_L19_003D7C88 */

/* localdecomp:start func_L19_003D7F80 */
extern u8 zero_vector;
__asm__(".extern D_L19_001DECF8, 4");
__asm__(".extern D_L19_001DECFC, 4");
extern f32 thran_breakable_explosion_scale;
extern f32 thran_breakable_particle_spread;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);

/* When the moby takes a hit it plays its sound, throws debris and particles, sets off a small
   explosion and is removed. */
void thran_breakable_update(struct Moby *moby) {
    vu0_v4 point;
    vu0_v4 gravity;
    f32 inverse_scale;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x1F, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        inverse_scale = 1.0f / moby->pclass->scale;
        *(vu0_q *)&point = 0;
        vec_scale(&point, &point, inverse_scale);
        *(vu0_q *)&gravity = 0;
        gravity.z = -0.14000002f;
        moby_particle_spray(moby, &point, 0.1f, &gravity, 0x14, 0, 0.18f, thran_breakable_particle_spread * inverse_scale * moby->scale, 20.0f, 1.0f, 0);
        vec_scale(&point, &point, moby->scale);
        vec_rotate_by_matrix(&point, &point, moby->matrix);
        vec_add_ab(&point, &point, &moby->position);
        explosion_spawn(&point, 0, 0, 0, 0, 2, 5, 0, thran_breakable_explosion_scale * inverse_scale * moby->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L19_003D7F80 */

/* localdecomp:start func_L19_003D81D0 */
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void vec3_cross(void *, void *, void *);
extern void func_L19_004044B0(void *, void *, void *);

/*
 * Rebuilds the moby's matrix axes by turning the direction about its up axis by the yaw, in
 * degrees.
 */
void swivel_apply_yaw(struct Moby *moby) {
    f32 quaternion[4];
    f32 half_angle;

    half_angle = moby->rotation.w * 0.5f * (3.1415927f / 180.0f);
    vec_scale(quaternion, &moby->matrix[2], fast_sin(half_angle));
    quaternion[3] = fast_cos(half_angle);
    func_L19_004044B0(moby->matrix, &moby->rotation, quaternion);
    vec3_cross(&moby->matrix[1], &moby->matrix[2], moby->matrix);
    *(s32 *)&moby->matrix[0].w = 0;
    *(s32 *)&moby->matrix[1].w = 0;
}
/* localdecomp:end func_L19_003D81D0 */

/* localdecomp:start func_L19_003D8280 */
extern u8 sound_slots_thran[];
extern vu0_v4 hero_position_thran;
__asm__(".extern D_L19_001DED00, 4");
__asm__(".extern D_L19_001DED04, 4");
__asm__(".extern D_L19_001DED08, 4");
__asm__(".extern D_L19_001DED0C, 4");
__asm__(".extern D_L19_001DED10, 4");
__asm__(".extern D_L19_001DED14, 4");
__asm__(".extern D_L19_001DED18, 4");
extern f32 swivel_moby_explosion_scale;
extern f32 swivel_moby_particle_spread;
extern s32 swivel_moby_start_delay;
extern f32 swivel_moby_yaw_limit;
extern f32 swivel_moby_turn_speed;
extern f32 swivel_moby_notice_distance_squared;
extern f32 swivel_moby_lose_distance_squared;
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void sound_stop(s32);
extern void matrix_invert_rotation(void *, void *);
extern s32 float_within(f32, f32, f32);

/* Update of a swiveling moby: it sweeps left and right within a limit, and while the hero is
   near turns to face him as far as the limit allows, looping a sound whenever it turns. A hit
   destroys it with debris and an explosion. */
void swivel_tracker_update(struct Moby *moby) {
    vu0_v4 to_hero;
    vu0_v4 base;
    vu0_v4 side;
    vu0_v4 up;
    vu0_v4 local;
    f32 bearing, goal_yaw, old_yaw, hero_distance, inverse_scale, start_yaw;
    s32 *sound_slot;
    struct SoundSlot *sound_entry;

    sound_slot = (s32 *)&moby->anim_speed;
    vec_sub_ab(&to_hero, &hero_position_thran, &moby->position);
    switch (moby->state) {
    case 0:
        *(s32 *)&moby->anim_speed = -1;
        moby->mode_flags |= 0x100;
        moby->rotation = moby->matrix[0];
        start_yaw = rand_range(-swivel_moby_yaw_limit, swivel_moby_yaw_limit);
        moby->rotation.w = start_yaw;
        if (start_yaw < 0.0f)
            moby_set_state(moby, 2, -1);
        else
            moby_set_state(moby, 1, -1);
        break;
    case 1:
        if ((swivel_moby_start_delay * 5 + 2) / 6 < moby->state_time) {
            f32 limit, yaw;
            if (*sound_slot == -1 || (sound_entry = (struct SoundSlot *)(sound_slots_thran + (*sound_slot << 7)))->owner != moby || !sound_entry->state)
                *sound_slot = moby_play_sound(1, 4, moby);
            yaw = moby->rotation.w - (swivel_moby_turn_speed * 5.0f + 2.0f) / 6.0f;
            limit = -swivel_moby_yaw_limit;
            moby->rotation.w = yaw;
            if (yaw < limit) {
                if (*sound_slot != -1) {
                    sound_entry = (struct SoundSlot *)(sound_slots_thran + (*sound_slot << 7));
                    if (sound_entry->owner == moby && sound_entry->state)
                        sound_stop(*sound_slot);
                }
                *sound_slot = -1;
                moby->rotation.w = -swivel_moby_yaw_limit;
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        if ((swivel_moby_start_delay * 5 + 2) / 6 < moby->state_time) {
            f32 limit, yaw;
            if (*sound_slot == -1 || (sound_entry = (struct SoundSlot *)(sound_slots_thran + (*sound_slot << 7)))->owner != moby || !sound_entry->state)
                *sound_slot = moby_play_sound(1, 4, moby);
            limit = swivel_moby_yaw_limit;
            yaw = moby->rotation.w + (swivel_moby_turn_speed * 5.0f + 2.0f) / 6.0f;
            moby->rotation.w = yaw;
            if (limit < yaw) {
                if (*sound_slot != -1) {
                    sound_entry = (struct SoundSlot *)(sound_slots_thran + (*sound_slot << 7));
                    if (sound_entry->owner == moby && sound_entry->state)
                        sound_stop(*sound_slot);
                }
                *sound_slot = -1;
                moby->rotation.w = swivel_moby_yaw_limit;
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 3:
        if ((swivel_moby_start_delay * 5 + 2) / 6 < moby->state_time) {
            up = moby->matrix[2];
            base = moby->rotation;
            old_yaw = moby->rotation.w;
            vec3_cross(&side, &up, &base);
            matrix_invert_rotation(&base, &base);
            vec_rotate_by_matrix(&local, &to_hero, &base);
            local.z = 0.0f;
            vec_set_length(&local, &local, 1.0f);
            goal_yaw = 0.0f;
            if (local.x < goal_yaw) {
                if (local.y < goal_yaw)
                    goal_yaw = -swivel_moby_yaw_limit;
                else
                    goal_yaw = swivel_moby_yaw_limit;
            } else {
                bearing = local.y * 180.0f / 3.1415927f;
                if (bearing < -swivel_moby_yaw_limit)
                    goal_yaw = -swivel_moby_yaw_limit;
                else if (swivel_moby_yaw_limit < bearing)
                    goal_yaw = swivel_moby_yaw_limit;
                else
                    goal_yaw = bearing;
            }
            if (goal_yaw < moby->rotation.w) {
                moby->rotation.w -= (swivel_moby_turn_speed * 5.0f + 2.0f) / 6.0f;
                if (moby->rotation.w < goal_yaw)
                    moby->rotation.w = goal_yaw;
            } else {
                moby->rotation.w += (swivel_moby_turn_speed * 5.0f + 2.0f) / 6.0f;
                if (goal_yaw < moby->rotation.w)
                    moby->rotation.w = goal_yaw;
            }
            if (float_within(old_yaw, moby->rotation.w, 0.01f)) {
                if (*sound_slot != -1) {
                    sound_entry = (struct SoundSlot *)(sound_slots_thran + (*sound_slot << 7));
                    if (sound_entry->owner == moby && sound_entry->state)
                        sound_stop(*sound_slot);
                }
                *sound_slot = -1;
            } else {
                if (*sound_slot == -1 || (sound_entry = (struct SoundSlot *)(sound_slots_thran + (*sound_slot << 7)))->owner != moby || !sound_entry->state)
                    *sound_slot = moby_play_sound(1, 4, moby);
            }
        }
        break;
    default:
        break;
    }
    to_hero.z = 0.0f;
    hero_distance = vec3_dot(&to_hero, &to_hero);
    if (moby->state != 3) {
        if (hero_distance < swivel_moby_notice_distance_squared) {
            moby_set_state(moby, 3, -1);
            if (*sound_slot != -1) {
                sound_entry = (struct SoundSlot *)(sound_slots_thran + (*sound_slot << 7));
                if (sound_entry->owner == moby && sound_entry->state)
                    sound_stop(*sound_slot);
            }
            *sound_slot = -1;
        }
    } else {
        if (swivel_moby_lose_distance_squared < hero_distance) {
            if (*sound_slot != -1) {
                sound_entry = (struct SoundSlot *)(sound_slots_thran + (*sound_slot << 7));
                if (sound_entry->owner == moby && sound_entry->state)
                    sound_stop(*sound_slot);
            }
            *sound_slot = -1;
            if (0.0f < moby->rotation.w)
                moby_set_state(moby, 1, -1);
            else
                moby_set_state(moby, 2, -1);
        }
    }
    swivel_apply_yaw(moby);
    if (moby->state_time <= 0xFFFE)
        moby->state_time = moby->state_time + 1;
    if (damage_queue_get(moby, -1, 0) != 0) {
        if (*sound_slot != -1) {
            sound_entry = (sound_slots_thran + (*sound_slot << 7));
            if (sound_entry->owner == moby && sound_entry->state)
                sound_stop(*sound_slot);
        }
        *sound_slot = -1;
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x1F, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        inverse_scale = 1.0f / ((SwivelMobyClass *)moby->pclass)->scale;
        *(vu0_q *)&base = 0;
        base.x = 0.1f;
        base.z = 0.4f;
        vec_scale(&base, &base, inverse_scale);
        *(vu0_q *)&side = 0;
        side.z = -0.14000002f;
        moby_particle_spray(moby, &base, 0.1f, &side, 0x14, 0, 0.18f, swivel_moby_particle_spread * inverse_scale * moby->scale, 20.0f, 1.0f, 0);
        vec_scale(&base, &base, moby->scale);
        vec_rotate_by_matrix(&base, &base, &moby->matrix[0]);
        vec_add_ab(&base, &base, &moby->position);
        explosion_spawn(&base, 0, 0, 0, 0, 2, 5, 0, swivel_moby_explosion_scale * inverse_scale * moby->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L19_003D8280 */

/* localdecomp:start func_L19_003D8BC0 */
__asm__(".extern D_L19_001DED1C, 4");
__asm__(".extern D_L19_001DED20, 4");
extern f32 thran_remains_explosion_scale;
extern f32 thran_remains_particle_spread;
extern u8 *moby_spawn_at_moby(void *, s32, s32);

/* When the moby takes a hit it plays its sound, throws debris and particles, leaves a class
   0x1EEE moby behind, sets off a small explosion and is removed. */
void thran_breakable_remains_update(struct Moby *moby) {
    vu0_v4 point;
    vu0_v4 gravity;
    f32 inverse_scale;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0xF, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(moby, 0x1EEE, 0);
        inverse_scale = 1.0f / moby->pclass->scale;
        *(vu0_q *)&point = 0;
        point.z = 0.53f;
        vec_scale(&point, &point, inverse_scale);
        *(vu0_q *)&gravity = 0;
        gravity.z = 0.14000002f;
        moby_particle_spray(moby, &point, 0.1f, &gravity, 0x14, 0, 0.18f, thran_remains_particle_spread * inverse_scale * moby->scale, 20.0f, 1.0f, 0);
        vec_scale(&point, &point, moby->scale);
        vec_rotate_by_matrix(&point, &point, moby->matrix);
        vec_add_ab(&point, &point, &moby->position);
        explosion_spawn(&point, 0, 0, 0, 0, 2, 5, 0, thran_remains_explosion_scale * inverse_scale * moby->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L19_003D8BC0 */

/* localdecomp:start func_L19_003D8E30 */
extern s32 rand_int(s32, s32);

/* Sprays two bursts of particles from a point of the moby in random directions below its up
   axis, counts down pvars+4 and sets a new random delay of 90 to 180 ticks (at 60 a second) in
   pvars+0. */
void thran_particle_burst_spray(struct Moby *moby) {
    struct ThranParticleBurstSprayVars *pvars = moby->pvar;
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 random;
    f32 inverse_scale;
    f32 spread;
    s32 i;
    s32 count;

    inverse_scale = 1.0f / moby->pclass->scale;
    *(vu0_q *)&point = 0;
    point.z = 0.28f;
    spread = inverse_scale * moby->scale;
    vec_scale(&point, &point, inverse_scale);
    for (i = 0; i < 2; i++) {
        *(vu0_q *)&random = 0;
        random.x = rand_range(-1.0f, 1.0f);
        random.y = rand_range(-1.0f, 1.0f);
        random.z = rand_range(0.0f, 2.0f);
        velocity = random;
        vec_scale(&random, &moby->matrix[2], -1.0f);
        vec_add_ab(&velocity, &random, &velocity);
        vec_set_length(&velocity, &velocity, rand_range(1.5f, 3.0f) * 0.020000001f);
        count = rand_int(3, 6);
        moby_particle_spray(moby, &point, 0.0f, &velocity, count, (i & 1) ? 3 : 0, 0.040000003f, spread, 15.0f, 1.0f, 0);
    }
    pvars->unk_04 = pvars->unk_04 - 1;
    pvars->unk_00 = (rand_int(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L19_003D8E30 */
