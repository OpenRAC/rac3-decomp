#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/enemies/sprayer_enemy_update.h"
#include "pvars/starship_phoenix.h"
#include "structs/enemy.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/starship_phoenix_records.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"
#include "structs/particle.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ u8 unk_70[0xD4];
    /* 0x144 */ s16 target_status;
    /* 0x146 */ u8 pad146[0x250 - 0x146];
    /* 0x250 */ void *squad_moby;
    /* 0x254 */ u8 pad254[0x268 - 0x254];
    /* 0x268 */ s16 fade_frames;
    /* 0x26A */ u8 unk_26A[0x6];
    /* 0x270 */ u8 unk_270[0x90];
    /* 0x300 */ struct Moby *weapon;
    /* 0x304 */ u8 pad304[0x309 - 0x304];
    /* 0x309 */ u8 spray_frames;
    /* 0x30A */ s16 wait_frames;
    /* 0x30C */ f32 fade_step;
    /* 0x310 */ u8 spray_hit;
} SprayerVars;


typedef struct LungerUpdateVars LungerUpdateVars;
struct LungerUpdateVars {
    /* 0x000 */ u8 pad0[0x70];
    /* 0x070 */ struct HitReaction reaction;
    /* 0x130 */ struct TargetInfo target_info;
    /* 0x150 */ struct WalkerRecord walker;
    /* 0x240 */ u8 unk_240[0x10];
    /* 0x250 */ void *squad_moby;
    /* 0x254 */ u8 pad254[0x260 - 0x254];
    /* 0x260 */ f32 facing;
    /* 0x264 */ u8 pad264[0x268 - 0x264];
    /* 0x268 */ s16 fade_frames;
    /* 0x26A */ s16 queue_place;
    /* 0x26C */ u8 pad26C[0x270 - 0x26C];
    /* 0x270 */ u8 unk_270[0x80];
    /* 0x2F0 */ u8 unk_2F0[0x150];
    /* 0x440 */ u8 unk_440[0x10];
    /* 0x450 */ struct Moby *weapon;
    /* 0x454 */ u8 pad454[0x458 - 0x454];
    /* 0x458 */ s16 wait_frames;
    /* 0x45A */ u8 hit_hero;
    /* 0x45B */ u8 pad45B;
    /* 0x45C */ f32 fade_step;
};

/* localdecomp:start func_L03_0039E470 */
extern void sprayer_enemy_init(struct Moby *);
extern void sprayer_enemy_tick();
extern s32 moby_state_entered(void *);
extern s32 timer_tick_short(void *);
extern void sprayer_enemy_set_state(void *, s32);
extern void walker_step_in_place(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 enemy_l03_group_token_take(void *, void *);
extern s32 enemy_group_token_give_back(void *, void *);
extern s32 sprayer_enemy_spray(struct Moby *);
extern void sprayer_enemy_approach(struct Moby *, f32);
extern s32 rand_below(s32);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);

/* Update for an enemy with a held spray weapon. Runs its state machine: fades in, takes
   knockback, waits for its turn, sprays at the target, pauses and closes in. */
void sprayer_enemy_update(struct Moby *moby) {
    SprayerVars *pvars;
    sprayer_enemy_init(moby);
    sprayer_enemy_tick(moby);
    pvars = moby->pvar;
    switch (moby->state) {
    case 2:
        if (moby_state_entered(moby)) {
            pvars->fade_step = 1.0f / (f32)pvars->fade_frames;
        }
        moby->opacity = (s32)((1.0f - pvars->fade_step * (f32)pvars->fade_frames) * 128.0f);
        if (timer_tick_short(&pvars->fade_frames)) {
            moby->opacity = 0x80;
            sprayer_enemy_set_state(moby, 3);
        }
        if (pvars->weapon != 0) {
            pvars->weapon->opacity = moby->opacity;
        }
        break;
    case 3:
        walker_step_in_place(moby);
        sprayer_enemy_set_state(moby, 5);
    case 4:
        if (enemy_knockback_update(moby, pvars->unk_70) & 2) {
            sprayer_enemy_set_state(moby, 5);
        }
        break;
    case 5:
        walker_step_in_place(moby);
        if (timer_tick_short(&pvars->wait_frames)) {
            if (pvars->target_status == 1) {
                if (enemy_l03_group_token_take(pvars->squad_moby, moby) != 0) {
                    sprayer_enemy_set_state(moby, 6);
                } else {
                    sprayer_enemy_set_state(moby, 8);
                }
            }
        }
        break;
    case 6:
        if (pvars->weapon != 0) {
            if (pvars->spray_frames < 0xFF) pvars->spray_frames++;
            if (sprayer_enemy_spray(moby)) pvars->spray_hit = 1;
        }
        sprayer_enemy_approach(moby, 3.0f);
        if (pvars->spray_hit != 0 && pvars->spray_frames >= 0x19) {
            sprayer_enemy_set_state(moby, 7);
        }
        if (pvars->target_status != 1) {
            enemy_group_token_give_back(pvars->squad_moby, moby);
            sprayer_enemy_set_state(moby, 5);
        } else if (enemy_l03_group_token_take(pvars->squad_moby, moby) == 0) {
            sprayer_enemy_set_state(moby, 8);
        }
        break;
    case 7:
        sprayer_enemy_approach(moby, 3.0f);
        if (moby->anim_flags & 2) {
            pvars->wait_frames = rand_below(0x19) + 0x32;
            sprayer_enemy_set_state(moby, 6);
        }
        break;
    case 8:
        sprayer_enemy_approach(moby, 5.0f);
        if (pvars->target_status != 1) {
            sprayer_enemy_set_state(moby, 5);
        } else if (enemy_l03_group_token_take(pvars->squad_moby, moby) != 0) {
            sprayer_enemy_set_state(moby, 6);
        }
        break;
    case 1:
    default:
        break;
    }
    joint_layer_target_scale_by_flag(moby, pvars->unk_270, 2, 1, 1.5f);
}
/* localdecomp:end func_L03_0039E470 */

/* localdecomp:start func_L03_0039E748 */
extern void sprayer_enemy_activate();
extern void sprayer_enemy_reset(struct Moby *);
extern void func_00449540(void *, f32, f32, f32, f32);
/* On the moby's first frame (state 0), fills in the enemy's pvars: walker settings, activate and
   reset callbacks and movement limits. */
void sprayer_enemy_init(struct Moby *moby) {
    struct SprayerEnemyVars *pvars;
    if (moby->state == 0) {
        pvars = moby->pvar;
        pvars->reaction.behavior = 0xFF;
        pvars->unk_39 = 0;
        pvars->unk_23C = 0;
        pvars->unk_26D = 0;
        pvars->reaction.state = 4;
        pvars->reaction.light_hit_sequence = 3;
        pvars->reaction.heavy_hit_sequence = 3;
        pvars->reaction.light_hit_key = 5;
        pvars->reaction.heavy_hit_key = 5;
        pvars->reaction.repel = 0.150000006f;
        pvars->reaction.finish_frame = 0xFF;
        pvars->reaction.death_sequence = 0xFF;
        pvars->reaction.hit_speed = 0.300000012f;
        pvars->reaction.hit_up_speed = 0.0200000014f;
        pvars->reaction.hit_acceleration = 0.0100000007f;
        pvars->reaction.hit_fall_acceleration = 0.0140000004f;
        pvars->reaction.damping = 0.000800000038f;
        pvars->look_distance = 0x14;
        pvars->look_height = 0xE;
        pvars->aim_height = 1.0f;
        pvars->max_slope = 1.57079637f;
        pvars->turn_limit = 0.244346097f;
        pvars->gravity = 0.196000025f;
        pvars->reaction.probe_range = 0.5f;
        pvars->reaction.probe_offset = 0.5f;
        pvars->walker_radius = 0.5f;
        pvars->clearance = 0.5f;
        pvars->step_up = 0.5f;
        pvars->step_down = 0.5f;
        pvars->stop_distance = 0.5f;
        pvars->unk_254 = sprayer_enemy_activate;
        pvars->unk_258 = sprayer_enemy_reset;
        func_00449540(moby, 0.00120000006f, 0.0600000024f, 0.00125663716f, 0.0628318563f);
        pvars->walker_flags |= 0x10;
        sprayer_enemy_reset(moby);
        pvars->weapon = 0;
    }
}
/* localdecomp:end func_L03_0039E748 */

/* localdecomp:start func_L03_0039E8F0 */
void draw_callback2_add(void *, void *);
void enemy_take_hit(void *, void *, s32, s32, s32);
void challenge_enemy_death_burst(void *, s32, s32);
void challenge_enemy_kill(void *);
void moby_play_sound(s32, s32, void *);
void challenge_enemy_think(void *);
void moby_point_position(void *, s32, void *);
void moby_joint_matrix(void *, s32, void *);
void copy_matrix_rows3(void *, void *);
void vec_set_length(void *, void *, f32);
void moby_update_bounds(void *);
f32 fast_atan2(f32, f32);
f32 angle_sub(f32, f32);
void joint_layer_drive(void *, void *, s32, f32, f32);
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);
void sprayer_enemy_draw_ring(struct Moby *);
extern u8 game_camera_position[];
/* Per-frame housekeeping for the sprayer: draws the ground ring while pvars+0x228 is 1, takes
   hits and dies when health runs out, keeps the weapon on the hand joint, turns the upper body
   towards the target and probes the ground. */
void sprayer_enemy_tick(struct Moby *moby) {
    SprayerTickVars *pvars;
    char joint_matrix[0x40];
    f32 scale;
    f32 aim_angle;
    pvars = moby->pvar;
    if (moby->state == 1) return;
    if (pvars->walker.ground_material == 1) {
        draw_callback2_add(sprayer_enemy_draw_ring, moby);
        if (pvars->timer < 15) pvars->timer++;
    } else if (pvars->timer != 0) {
        draw_callback2_add(sprayer_enemy_draw_ring, moby);
        pvars->timer--;
    }
    enemy_take_hit(moby, &pvars->reaction.pulse.timer, 0, 0, 0);
    if (pvars->damage.health <= 0.0f) {
        challenge_enemy_death_burst(moby, 15, 2);
        challenge_enemy_kill(moby);
        moby_play_sound(6, 0, moby);
        return;
    }
    if (pvars->damage.swallowed != 0 || pvars->damage.sucked_in != 0 || pvars->damage.life_state == 2) {
        challenge_enemy_kill(moby);
        return;
    }
    challenge_enemy_think(moby);
    if (pvars->unk_300 != 0) {
        scale = 1.0f;
        moby_point_position(moby, 0, pvars->unk_300 + 0x10);
        moby_joint_matrix(moby, 0, joint_matrix);
        copy_matrix_rows3(pvars->unk_300 + 0xC0, joint_matrix);
        vec_set_length(pvars->unk_300 + 0xC0, pvars->unk_300 + 0xC0, scale);
        vec_set_length(pvars->unk_300 + 0xD0, pvars->unk_300 + 0xD0, scale);
        vec_set_length(pvars->unk_300 + 0xE0, pvars->unk_300 + 0xE0, scale);
        moby_update_bounds(pvars->unk_300);
    }
    if (moby->state >= 6) {
        aim_angle = angle_sub(fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y), moby->rotation.z);
        pvars->aim_angle = aim_angle;
        if (aim_angle > 1.04719758f) pvars->aim_angle = 1.04719758f; else if (aim_angle < -1.04719758f) pvars->aim_angle = -1.04719758f;
    }
    joint_layer_drive(moby, pvars->layer, 1, 0.0432000011f, 0.432000041f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(game_camera_position, &moby->position.x) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 22;
        }
    }
}
/* localdecomp:end func_L03_0039E8F0 */

/* localdecomp:start func_L03_0039EB90 */
void moby_remove(s32);
void challenge_enemy_retire(void *);
void sprayer_enemy_set_state(void *, s32);

/* Reset callback for the sprayer: removes its weapon moby, resets the shared enemy state and
   goes to state 1. */
void sprayer_enemy_reset(struct Moby *moby) {
    s32 weapon;
    struct SprayerEnemyVars *pvars;

    pvars = moby->pvar;
    weapon = pvars->weapon;
    pvars->unk_308 = 0;
    if (weapon != 0) {
        moby_remove(weapon);
        pvars->weapon = 0;
    }
    challenge_enemy_retire(moby);
    sprayer_enemy_set_state(moby, 1);
}
/* localdecomp:end func_L03_0039EB90 */

/* localdecomp:start func_L03_0039EBE8 */
void *moby_spawn(s32, s32);
void moby_update_bounds(void *);
void moby_lights_from_hero(u8 *);
s32 class_sound_play(s32, s32, s32, s32);
void challenge_enemy_revive(void *);
void sprayer_enemy_set_state(void *, s32);

/* Activate callback for the sprayer: spawns its weapon (class 0x18F9) as an attached moby, plays
   a spawn sound and goes to state 2 (fade in). */
void sprayer_enemy_activate(struct Moby *moby) {
    struct SprayerEnemyActivateVars *pvars;
    struct Moby *weapon;
    void *weapon_moby;

    pvars = moby->pvar;
    weapon = moby_spawn(0x18F9, 0x80);
    pvars->weapon = weapon;
    if (weapon != 0) {
        weapon->mode_flags = (u16) ((weapon->mode_flags) | 0x100);
        ((struct Moby *)pvars->weapon)->draw_dist = (u16) (moby->draw_dist);
        ((struct Moby *)pvars->weapon)->in_view = (u8) (moby->in_view);
        ((struct Moby *)pvars->weapon)->update_dist = 0;
        weapon_moby = pvars->weapon;
        pvars->weapon_moby = weapon_moby;
        moby_lights_from_hero(weapon_moby);
        moby_update_bounds((pvars->weapon));
    }
    pvars->unk_30A = 0;
    class_sound_play(4, 4, moby, 0x197A);
    challenge_enemy_revive(moby);
    sprayer_enemy_set_state(moby, 2);
}
/* localdecomp:end func_L03_0039EBE8 */

/* localdecomp:start func_L03_0039ECA0 */
void moby_anim_blend(void *, s32, s32, s32);
void enemy_group_spread_angle(void *);
void moby_set_state(void *, s32, s32);

/* Enters a sprayer state: picks the animation and movement speeds that go with it, then stores
   the state. */
void sprayer_enemy_set_state(void *moby, s32 state) {
    struct Moby *moby_bytes = moby;
    struct SprayerEnemyMoveValues *move_values;
    struct SprayerEnemySlowValues *slow_values;
    struct SprayerEnemyL03Vars *pvars = moby_bytes->pvar;
    switch (state) {
    case 1:
    case 2:
        if (moby_bytes->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, 0);
            break;
        }
        break;
    case 3:
        moby_bytes->mode_flags |= 0x5000;
        break;
    case 4:
        break;
    case 5:
        if (moby_bytes->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 2);
            break;
        }
        break;
    case 6:
        move_values = (struct SprayerEnemyMoveValues *)&pvars->unk_00[336];
        move_values->unk_20 = 0.0012000001f;
        move_values->unk_28 = 0.060000002f;
        move_values->unk_24 = 0.0012000001f;
        pvars->unk_310 = 0;
        pvars->unk_309 = 0;
        enemy_group_spread_angle(moby);
        if (moby_bytes->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 2);
            break;
        }
        break;
    case 7:
        if (moby_bytes->cur_seq != 2) {
            moby_anim_blend(moby, 2, 0, 2);
            break;
        }
        break;
    case 8:
        slow_values = (struct SprayerEnemySlowValues *)&pvars->unk_00[336];
        slow_values->unk_20 = 0.00080000004f;
        slow_values->unk_28 = 0.040000003f;
        slow_values->unk_24 = 0.00080000004f;
        if (moby_bytes->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 3);
        }
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L03_0039ECA0 */

/* localdecomp:start func_L03_0039EE10 */
f32 fast_atan2(f32, f32);
f32 angle_sub(f32, f32);
f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
void vec_offset_by_angle_xy(f32 *, f32 *, f32, f32);
f32 challenge_enemy_steer_around(s32, void *, void *, f32);
void walker_step_weaving(void *, void *, f32);
void enemy_group_spread_angle(void *);

/* Walks the sprayer towards a point 'distance' units from the target along the angle at
   pvars+0x264, turning its yaw to face the target and staying near its squad moby. */
void sprayer_enemy_approach(struct Moby *moby, f32 distance) {
    struct SprayerEnemyApproachVars *pvars = moby->pvar;
    f32 angle;
    void *yaw;
    yaw = &moby->rotation.z;
    vec_offset_by_angle_xy(&pvars->heading.x, &pvars->target_info.position.x, pvars->angle2, distance);
    angle = fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y);
    angle_approach(yaw, pvars->rate, 0, angle, pvars->accel, pvars->top, pvars->mode);
    angle = angle_sub(pvars->angle, pvars->angle2);
    angle = challenge_enemy_steer_around(pvars->unk_250, moby, &pvars->heading, angle * 0.15f);
    walker_step_weaving(moby, &pvars->heading, angle);
    enemy_group_spread_angle(moby);
}
/* localdecomp:end func_L03_0039EE10 */

/* localdecomp:start func_L03_0039EEE8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_v4 r[4];
} SprayerJointMatrix;
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void sprayer_enemy_spray_particles(void *, void *, void *, f32);
extern s32 challenge_enemy_damage_flags(void *);
extern s32 challenge_enemy_damage_type(void *, s32);
extern s32 coll_line_damage(void *, void *, void *, s32, f32, f32, s32, s32, s32);
/* Sprays from the weapon's first joint: emits particles and traces a damaging line whose length
   grows over the first 8 frames. Returns whether the line hit. */
s32 sprayer_enemy_spray(struct Moby *moby) {
    struct SprayerEnemySprayVars *pvars = moby->pvar;
    SprayerJointMatrix joint_matrix;
    vu0_v4 reach_end;
    vu0_v4 nozzle;
    f32 full = 1.0f;
    f32 reach;
    vu0_v4 *start;
    s32 damage_flags;
    moby_joint_matrix(pvars->moby, 0, &joint_matrix);
    vec_set_length(&reach_end, &joint_matrix.r[1], -2.0f);
    reach = pvars->unk_309 * 0.125f;
    if (full < reach) reach = full;
    nozzle = joint_matrix.r[3];
    sprayer_enemy_spray_particles(moby, &nozzle, &reach_end, reach);
    vec_scale(&reach_end, &reach_end, reach);
    vec_add_ab(&reach_end, &joint_matrix.r[3], &reach_end);
    start = &joint_matrix.r[3];
    damage_flags = challenge_enemy_damage_flags(moby);
    return coll_line_damage(moby, start, &reach_end, damage_flags, (f32)pvars->damage, full, challenge_enemy_damage_type(moby, 5), 1, 0) != 0;
}
/* localdecomp:end func_L03_0039EEE8 */

/* localdecomp:start func_L03_0039F028 */
extern struct PhoenixParticleTextures phoenix_particle_textures;
__asm__(".extern D_L03_0021F298, 16");
extern f32 rand_range(f32, f32);
extern void vec_jitter(f32 *v, f32 r);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void particle_spawn_cold_splash(void *, void *, f32, s32, s32, s16, s32);

/* Emits the spray particles from 'src' along 'dir'; 'reach' (0 to 1) sets how many and how far.
   About one frame in 20 also adds a splash particle. */
void sprayer_enemy_spray_particles(void *moby, void *origin, void *direction, f32 reach) {
    vu0_v4 start;
    vu0_v4 aim;
    vu0_v4 pos;
    vu0_v4 offset;
    vu0_v4 velocity;
    int count;
    vu0_v4 *start_ptr = &start;
    vu0_v4 *aim_ptr = &aim;
    start = *(vu0_v4 *)origin;
    aim = *(vu0_v4 *)direction;
    count = (s32)(reach * 8.0f);
    {
        int j;
        for (j = 0; j < count; j++) {
            f32 dist = rand_range(0.0f, reach);
            s32 lifetime;
            f32 size;
            struct Particle *particle;
            vec_scale(&offset, aim_ptr, dist);
            vec_add_ba(&pos, start_ptr, &offset);
            vec_jitter(&pos.x, dist * 0.19f + 0.01f);
            *(vu0_q *)&velocity = 0;
            velocity.z = dist * 0.120000005f + 0.20000002f;
            lifetime = rand_int(4, 6);
            size = dist * 294000.0f + 126000.01f;
            particle = particle_spawn_ember(&pos, &velocity, lifetime, 0x7F, 0xFF4040, rand_below(2) != 0 ? 3 : -3, size, -size / (f32)lifetime, 1.0f, 0.0f, 0.0f);
            if (particle != 0) {
                particle->texture = phoenix_particle_textures.unk_16C[1];
            }
        }
    }
    if (rand_below(20) == 0) {
        f32 size;
        vec_set_length(&pos, aim_ptr, rand_range(0.060000002f, 0.16000001f));
        vec_jitter(&pos.x, 0.020000001f);
        size = rand_range(21000.0f, 63000.004f);
        particle_spawn_cold_splash(start_ptr, &pos, size, 0x80A02020, 0x20808080, rand_int(0x21, 0x32), 0);
    }
}
/* localdecomp:end func_L03_0039F028 */

/* localdecomp:start func_L03_0039F2C8 */
void mat4_scale_uniform(void *, float);
void fx_ring_fan(void *, int, int, int, int, float);

/* Draw callback: draws a ring on the ground under the moby, scrolling its texture each frame;
   opacity follows the 0-15 counter at pvars+0x308. */
void sprayer_enemy_draw_ring(struct Moby *moby) {
    struct SprayerEnemyDrawRingVars *pvars = moby->pvar;
    SprayerGroundRing ring;
    float scroll;
    scroll = pvars->scroll + 0.096f;
    pvars->scroll = scroll;
    if (1.0f < scroll) {
        pvars->scroll = scroll - 1.0f;
    }
    mat4_scale_uniform(&ring, 0.75f);
    ring.pos = moby->position;
    ring.unk_28 = -0.85f;
    ring.pos.z += 0.85f;
    fx_ring_fan(&ring, 0x28, ((int)(pvars->unk_308 / 15.0f * 255.0f) << 24) | 0xFF4040, 5, 1, pvars->scroll);
}
/* localdecomp:end func_L03_0039F2C8 */

/* localdecomp:start func_L03_0039F3C0 */
extern void lunger_enemy_init(struct Moby *);
extern void lunger_enemy_tick(struct Moby *s);
void lunger_enemy_set_state(void *, s32);
void lunger_enemy_approach(void *, f32);
s32 lunger_enemy_lunge_damage(void *);
f32 dist2_xy(void *, void *);
f32 fast_atan2(f32, f32);
s32 walker_step_in_place_yaw(void *, f32);
void enemy_group_attack_order_release(void *);
s32 enemy_group_attack_order_next(void *);
s32 challenge_enemy_may_attack(void *);
s32 anim_frame_reached(void *, f32);
void update_moby_transform_history(void *, s32);
s32 walker_step_facing_point(void *, void *);
void clear_moby_transform_history(void *);

/* Update for an enemy that lunges. Fades in, closes on the target, waits for its turn to attack,
   winds up, dashes forward and recovers. */
void lunger_enemy_update(struct Moby *moby) {
    LungerUpdateVars *pvars;
    s32 walk_flags;
    s32 w;
    s32 n;
    s32 m;
    lunger_enemy_init(moby);
    lunger_enemy_tick(moby);
    pvars = moby->pvar;
    switch (moby->state) {
    case 1:
        break;
    case 2:
        if (moby_state_entered(moby)) {
            pvars->fade_step = 1.0f / pvars->fade_frames;
        }
        moby->opacity = (1.0f - pvars->fade_step * pvars->fade_frames) * 128.0f;
        if (timer_tick_short(&pvars->fade_frames)) {
            moby->opacity = 0x80;
            lunger_enemy_set_state(moby, 3);
        }
        if (pvars->weapon != 0) {
            pvars->weapon->opacity = moby->opacity;
        }
        break;
    case 3:
        walker_step_in_place(moby);
        lunger_enemy_set_state(moby, 5);
    case 4:
        if ((enemy_knockback_update(moby, &pvars->reaction.pulse.timer) & 2) == 0) {
            break;
        }
        goto L884;
    case 5:
        walker_step_in_place(moby);
        if (pvars->target_info.valid == 1) {
            if (enemy_l03_group_token_take(pvars->squad_moby, moby)) {
                if (dist2_xy(&moby->position.x, &pvars->target_info.position.x) < 36.0f) {
                    goto L650;
                }
                goto L660;
            }
            goto L6C8;
        }
        break;
    case 6:
        walker_step_in_place_yaw(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        if (moby->anim_flags & 2) {
            lunger_enemy_set_state(moby, 7);
        }
        break;
    case 7:
        lunger_enemy_approach(moby, 2.0f);
        if (pvars->target_info.valid == 1) {
            if (enemy_l03_group_token_take(pvars->squad_moby, moby)) {
                if (!(dist2_xy(&moby->position.x, &pvars->target_info.position.x) < 6.25f)) {
                    break;
                }
            }
        }
        lunger_enemy_set_state(moby, 8);
        break;
    case 8:
        if (!(moby->anim_flags & 2)) {
            break;
        }
        if (pvars->target_info.valid != 1) {
            goto L884;
        }
        if (enemy_l03_group_token_take(pvars->squad_moby, moby)) {
            if (!(dist2_xy(&moby->position.x, &pvars->target_info.position.x) < 36.0f)) {
                goto L660;
            }
            pvars->wait_frames = 0;
L650:
            lunger_enemy_set_state(moby, 9);
            break;
L660:
            lunger_enemy_set_state(moby, 6);
            break;
        }
        goto L6C8;
    case 9:
        lunger_enemy_approach(moby, 3.5f);
        if (pvars->target_info.valid != 1) {
            pvars->walker.flags &= ~0x10;
            enemy_group_attack_order_release(moby);
            goto L884;
        }
        if (enemy_l03_group_token_take(pvars->squad_moby, moby) == 0) {
            enemy_group_attack_order_release(moby);
L6C8:
            lunger_enemy_set_state(moby, 14);
            break;
        }
        if (timer_tick_short(&pvars->wait_frames)) {
            if (pvars->queue_place == -1) {
                pvars->queue_place = enemy_group_attack_order_next(moby);
            }
            if (challenge_enemy_may_attack(moby)) {
                pvars->walker.flags &= ~0x10;
                lunger_enemy_set_state(moby, 10);
            }
        }
        break;
    case 10:
        walker_step_in_place_yaw(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        if (anim_frame_reached(moby, 17.0f)) {
            class_sound_play(6, 0, moby, 0x197B);
        }
        if (moby->anim_flags & 2) {
            lunger_enemy_set_state(moby, 11);
        }
        break;
    case 11:
        update_moby_transform_history(pvars->unk_2F0, 0);
        walk_flags = walker_step_facing_point(moby, pvars->unk_440);
        pvars->facing = fast_atan2(moby->position.x - pvars->target_info.position.x, moby->position.y - pvars->target_info.position.y);
        if (!(walk_flags & 0x80)) {
            if (lunger_enemy_lunge_damage(moby) == 0) {
                break;
            }
        }
        pvars->walker.flags &= ~0x10;
        clear_moby_transform_history(pvars->unk_2F0);
        lunger_enemy_set_state(moby, 12);
        break;
    case 12:
        walker_step_in_place(moby);
        pvars->facing = fast_atan2(moby->position.x - pvars->target_info.position.x, moby->position.y - pvars->target_info.position.y);
        if (moby->anim_flags & 2) {
            pvars->wait_frames = rand_below(25) + 50;
            enemy_group_attack_order_release(moby);
            if (pvars->hit_hero) {
                lunger_enemy_set_state(moby, 13);
                break;
            }
L884:
            lunger_enemy_set_state(moby, 5);
        }
        break;
    case 13:
        lunger_enemy_approach(moby, 3.5f);
        if (moby->anim_flags & 2) {
            pvars->walker.flags &= ~0x10;
            lunger_enemy_set_state(moby, 5);
        }
        break;
    case 14:
        lunger_enemy_approach(moby, 5.0f);
        if (pvars->target_info.valid != 1) {
            pvars->walker.flags &= ~0x10;
            lunger_enemy_set_state(moby, 5);
            break;
        }
        if (enemy_l03_group_token_take(pvars->squad_moby, moby)) {
            pvars->walker.flags &= ~0x10;
            lunger_enemy_set_state(moby, 6);
        }
        break;
    }
    joint_layer_target_scale_by_flag(moby, pvars->unk_270, 1, 1, 1.5f);
}
/* localdecomp:end func_L03_0039F3C0 */

/* localdecomp:start func_L03_0039F960 */
void lunger_enemy_reset(struct Moby *);
void lunger_enemy_activate(struct Moby *);
void walker_set_params(struct Moby *a0, f32 a, f32 b, f32 c, f32 d);

/* On the moby's first frame (state 0), fills in the lunger's pvars: walker settings, activate
   and reset callbacks and movement limits. */
void lunger_enemy_init(struct Moby *moby) {
    struct LungerEnemyVars *pvars;
    if (moby->state == 0) {
        pvars = moby->pvar;
        pvars->reaction.state = 4;
        pvars->reaction.behavior = 255;
        pvars->reaction.light_hit_sequence = 9;
        pvars->reaction.light_hit_key = 5;
        pvars->reaction.heavy_hit_sequence = 9;
        pvars->reaction.finish_frame = 255;
        pvars->reaction.heavy_hit_key = 5;
        pvars->reaction.repel = 0.15f;
        pvars->reaction.death_sequence = 255;
        pvars->reaction.hit_speed = 0.3f;
        pvars->reaction.probe_range = 0.5f;
        pvars->reaction.hit_up_speed = 0.020000001f;
        pvars->reaction.hit_acceleration = 0.010000001f;
        pvars->reaction.hit_fall_acceleration = 0.014f;
        pvars->reaction.damping = 0.00080000004f;
        pvars->reaction.same_class_scale = 0.25f;
        pvars->look_distance = 20;
        pvars->reaction.probe_offset = 0.5f;
        pvars->walker_radius = 0.5f;
        pvars->look_height = 14;
        pvars->unk_39 = 0;
        pvars->aim_height = 1.0f;
        pvars->max_slope = 1.5707964f;
        pvars->unk_23C = 0;
        pvars->turn_limit = 0.2443461f;
        pvars->clearance = 0.5f;
        pvars->step_up = 0.5f;
        pvars->gravity = 0.19600002f;
        pvars->step_down = 0.5f;
        pvars->stop_distance = 0.5f;
        pvars->unk_254 = lunger_enemy_activate;
        pvars->unk_258 = lunger_enemy_reset;
        pvars->unk_26D = 2;
        walker_set_params(moby, 0.0012f, 0.060000002f, 0.0012566372f, 0.06283186f);
        pvars->unk_26A = -1;
        lunger_enemy_reset(moby);
        pvars->weapon = 0;
    }
}
/* localdecomp:end func_L03_0039F960 */

/* localdecomp:start func_L03_0039FB18 */
void draw_callback2_add(void *, void *);
s32 enemy_take_hit_0039FB18(void *, void *, s32, s32, s32);
void clear_moby_transform_history(void *);
void enemy_group_attack_order_release(void *);
void challenge_enemy_death_burst(void *, s32, s32);
void challenge_enemy_kill(void *);
void moby_play_sound(s32, s32, void *);
void challenge_enemy_think(void *);
void moby_point_position(void *, s32, void *);
void moby_joint_matrix(void *, s32, void *);
void copy_matrix_rows3(void *, void *);
void vec_set_length(void *, void *, f32);
void moby_update_bounds(void *);
f32 fast_atan2(f32, f32);
f32 angle_sub(f32, f32);
void joint_layer_drive(void *, void *, s32, f32, f32);
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);
void lunger_enemy_draw_ring(void *);
/* Per-frame housekeeping for the lunger: ground ring, hit reactions (a hit drops its trail and
   place in the attack queue), death, the held weapon, upper-body aim and ground probe. */
void lunger_enemy_tick(struct Moby *moby) {
    LungerTickVars *pvars;
    char joint_matrix[0x40];
    f32 scale;
    f32 aim_angle;
    pvars = moby->pvar;
    if (moby->state == 1) return;
    if (pvars->walker.ground_material == 1) {
        draw_callback2_add(lunger_enemy_draw_ring, moby);
        if (pvars->unk_45B < 15) pvars->unk_45B++;
    } else if (pvars->unk_45B != 0) {
        draw_callback2_add(lunger_enemy_draw_ring, moby);
        pvars->unk_45B--;
    }
    if (enemy_take_hit_0039FB18(moby, &pvars->reaction.pulse.timer, 0, 0, 0)) {
        clear_moby_transform_history(pvars->unk_2F0);
        enemy_group_attack_order_release(moby);
        pvars->walker.flags &= ~0x10;
    }
    if (pvars->damage.health <= 0.0f) {
        challenge_enemy_death_burst(moby, 7, 1);
        challenge_enemy_kill(moby);
        moby_play_sound(7, 0, moby);
        return;
    }
    if (pvars->damage.swallowed != 0 || pvars->damage.sucked_in != 0 || pvars->damage.life_state == 2) {
        challenge_enemy_kill(moby);
        return;
    }
    challenge_enemy_think(moby);
    if (pvars->unk_450 != 0) {
        scale = 1.0f;
        moby_point_position(moby, 0, pvars->unk_450 + 0x10);
        moby_joint_matrix(moby, 0, joint_matrix);
        copy_matrix_rows3(pvars->unk_450 + 0xC0, joint_matrix);
        vec_set_length(pvars->unk_450 + 0xC0, pvars->unk_450 + 0xC0, scale);
        vec_set_length(pvars->unk_450 + 0xD0, pvars->unk_450 + 0xD0, scale);
        vec_set_length(pvars->unk_450 + 0xE0, pvars->unk_450 + 0xE0, scale);
        moby_update_bounds(pvars->unk_450);
    }
    if (moby->state >= 6) {
        aim_angle = angle_sub(fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y), moby->rotation.z);
        pvars->unk_2D8 = aim_angle;
        if (aim_angle > 1.04719758f) pvars->unk_2D8 = 1.04719758f; else if (aim_angle < -1.04719758f) pvars->unk_2D8 = -1.04719758f;
    }
    joint_layer_drive(moby, pvars->unk_270, 1, 0.0432000011f, 0.432000041f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(game_camera_position, &moby->position.x) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 22;
        }
    }
}
/* localdecomp:end func_L03_0039FB18 */

/* localdecomp:start func_L03_0039FDE0 */
void moby_remove(s32);
void clear_moby_transform_history(void *);
void challenge_enemy_retire(void *);
void lunger_enemy_set_state(void *, s32);

/* Reset callback for the lunger: removes its weapon moby, clears the dash trail, resets the
   shared enemy state and goes to state 1. */
void lunger_enemy_reset(struct Moby *moby) {
    s32 weapon;
    struct LungerEnemyVars *pvars;

    pvars = moby->pvar;
    weapon = pvars->weapon;
    if (weapon != 0) {
        moby_remove(weapon);
        pvars->weapon = 0;
    }
    clear_moby_transform_history(pvars->unk_2F0);
    challenge_enemy_retire(moby);
    lunger_enemy_set_state(moby, 1);
}
/* localdecomp:end func_L03_0039FDE0 */

/* localdecomp:start func_L03_0039FE40 */
void *moby_spawn(s32, s32);
void moby_update_bounds(void *);
void moby_lights_from_hero(u8 *);
s32 class_sound_play(s32, s32, s32, s32);
void challenge_enemy_revive(void *);
void lunger_enemy_set_state(void *, s32);

/* Activate callback for the lunger: spawns its weapon (class 0x18FE) as an attached moby, plays
   a spawn sound and goes to state 2 (fade in). */
void lunger_enemy_activate(struct Moby *moby) {
    struct LungerEnemyActivateVars *pvars;
    struct Moby *weapon;
    void *weapon_moby;

    pvars = moby->pvar;
    weapon = moby_spawn(0x18FE, 0x80);
    pvars->weapon = weapon;
    if (weapon != 0) {
        weapon->mode_flags = (u16) ((weapon->mode_flags) | 0x100);
        ((struct Moby *)pvars->weapon)->draw_dist = (u16) (moby->draw_dist);
        ((struct Moby *)pvars->weapon)->in_view = (u8) (moby->in_view);
        ((struct Moby *)pvars->weapon)->update_dist = 0;
        weapon_moby = pvars->weapon;
        pvars->weapon_moby = weapon_moby;
        moby_lights_from_hero(weapon_moby);
        moby_update_bounds((pvars->weapon));
    }
    class_sound_play(4, 4, moby, 0x197B);
    challenge_enemy_revive(moby);
    lunger_enemy_set_state(moby, 2);
}
/* localdecomp:end func_L03_0039FE40 */
