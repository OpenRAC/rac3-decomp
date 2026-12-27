#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/gameplay/drop_ahead_check.h"
#include "pvars/florana.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"
#include "structs/stream.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L02_0034C9F0 */
typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
} GroundProbeSegment;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 raycast_down_height_front(void *, s32, f32, void *);
extern s32 collision_hit_material(void);

/*
 * Looks for a drop just ahead of the moby: returns 0 when the ground 1 unit along its yaw is not
 * lower than it by more than the pvar limit. Otherwise returns 1 if there is ground to land on 3.5
 * units ahead (storing its height), and 2 if there is not.
 */
s32 drop_ahead_check(struct Moby *moby) {
    struct DropAheadVars *pvars;
    vu0_v4 probe, ahead;
    GroundProbeSegment ground_segment;
    f32 ground_z;

    probe = moby->position;
    pvars = moby->pvar;
    ahead.x = fast_cos(moby->rotation.z);
    ahead.y = fast_sin(moby->rotation.z);
    ahead.z = 0.0f;
    vec_add_ab(&probe, &probe, &ahead);
    ground_z = raycast_down_height_front(&probe, 0x20, 2.0f, 0);
    if (!(ground_z < moby->position.z)) return 0;
    if (!(pvars->step_down < __builtin_fabsf(ground_z - moby->position.z))) return 0;
    ahead.x = fast_cos(moby->rotation.z) * 3.5f;
    ahead.y = fast_sin(moby->rotation.z) * 3.5f;
    ahead.z = 0.0f;
    vec_add_ab(&probe, &moby->position, &ahead);
    ground_z = raycast_down_height_front(&probe, 0, 1.0f, 0);
    if (moby->position.z - 5.0f < ground_z) {
        ground_segment.a = probe;
        ground_segment.b = probe;
        ground_segment.b.z = ground_z - 2.0f;
        if (collision_hit_material() != 0) goto hit;
    }
    return 2;
hit:
    pvars->ground_z = ground_z;
    return 1;
}
/* localdecomp:end func_L02_0034C9F0 */

/* localdecomp:start func_L02_0034CB58 */


typedef struct FloranaThrowerVarsLocal {
    u8 pad0[0x30];
    /* 0x030 */ f32 health;
    /* 0x034 */ s16 max_health;
    u8 pad36[0xE];
    /* 0x044 */ u8 attack_damage;
    u8 pad45[0x5F];
    /* 0x0A4 */ f32 stop_distance;
    u8 padA8[0x68];
    /* 0x110 */ vu0_v4 walker_velocity;
    /* 0x120 */ s32 unk_120;
    u8 pad124[0x3C];
    /* 0x160 */ u8 unk_160[0xC0];
    /* 0x220 */ vu0_v4 target_pos;
    /* 0x230 */ s32 target_moby;
    /* 0x234 */ s16 target_valid;
    u8 pad236[0x6E];
    /* 0x2A4 */ f32 unk_2A4;
    /* 0x2A8 */ f32 unk_2A8;
    u8 pad2AC[0x20];
    /* 0x2CC */ f32 unk_2CC;
    /* 0x2D0 */ s32 attack_timer;
    u8 pad2D4[0x2];
    /* 0x2D6 */ s16 react_delay;
    /* 0x2D8 */ s32 unk_2D8;
    u8 pad2DC[0xC];
    /* 0x2E8 */ s32 z_speed;
    /* 0x2EC */ struct Moby* projectile;
    /* 0x2F0 */ vu0_v4 jump_start_pos;
    /* 0x300 */ vu0_v4 unk_300;
    u8 pad310[0x60C];
    /* 0x91C */ s32 cuboid_index;
    /* 0x920 */ s32 phase;
    u8 pad924[0x4];
    /* 0x928 */ s32 last_health;
    /* 0x92C */ s32 moby_group;
    u8 pad930[0x4];
    /* 0x934 */ s32 cuboid_index2;
    u8 pad938[0x4];
    /* 0x93C */ s32 intro_cuboid;
    /* 0x940 */ u8 unk_940[0x68];
    /* 0x9A8 */ f32 unk_9A8;
    u8 pad9AC[0x14];
    /* 0x9C0 */ vu0_v4 unk_9C0;
    u8 pad9D0[0x4];
    /* 0x9D4 */ s32 timer;
    /* 0x9D8 */ s32 timer2;
    u8 pad9DC[0x60];
    /* 0xA3C */ s32 unk_A3C;
} FloranaThrowerVars;


typedef struct ThrowerProjectileVars {
    vu0_v4 unk_00;
    u8 pad10[4];
    f32 unk_14;
    u8 pad18[8];
    s32 unk_20;
    u8 pad24[0x30 - 0x24];
    vu0_v4 target_pos;
} ThrowerProjectileVars;


extern struct Hero hero;
extern u8 hero_position[];
extern vu0_v4 hero_pickup_point;
extern DropAheadCheckView D_002F3D10[];
extern u8 popup_seen_bits[];
extern s32 hero_max_health[];
extern u8 D_001426E5[];
extern u8 D_001426E6[];
extern u8 D_001426E7[];
extern u8 moby_kill_counts[];
extern s32 level_current_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_001D6690;
extern s32 game_mode_current_splitters;
extern s32 florana_thrower_hero_deaths;
extern s32 florana_thrower_hinted_deaths;
extern StreamState sound_stream_state;
extern s32 level_frame_count_m;
__asm__(".extern D_L02_001DE4C0_m, 16");
extern s32 level_frame_count;
__asm__(".extern D_001DE4C0_sda, 4");
extern s32 florana_thrower_held_item_frames;
__asm__(".extern D_L02_001DE5C4, 16");
extern s32 florana_thrower_held_item_frames_sda;
__asm__(".extern D_001DE5C4_sda, 4");
extern s32 florana_thrower_fight_death_base;
__asm__(".extern D_L02_001DCF78, 4");
extern f32 screen_fade_level;
extern f32 screen_fade_level_sda;
__asm__(".extern D_001DE2D0_sda, 4");
extern Cuboid *cuboids;
extern u8 fog_red;
__asm__(".extern D_L02_001DE364, 16");
extern u8 fog_green;
__asm__(".extern D_L02_001DE365, 16");
extern u8 fog_blue;
__asm__(".extern D_L02_001DE366, 16");
extern u8 fog_blue_sda;
__asm__(".extern D_001DE366_sda, 1");
extern u8 popup_queue[];
extern struct CameraTransform camera_transform_florana[];

extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void moby_joint_matrix(void *, s32, void *);
extern s32 ball_damage_pushed(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
extern s32 objectives_refresh_all();
extern s32 autosave_request(s32, s32);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void moby_remove(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 approach_float(f32 *, f32, f32);
extern s32 help_show(s32, s32);
extern void progress_flag_set(s32);
extern void hero_item_grant(s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 message_show(s32, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_substate_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 hero_camera_allowed(void);
extern void help_show_throttled(s32, s32);
extern s32 florana_thrower_pre_update(struct Moby *);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 vec_length(void *);
extern f32 vec_length_xy(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_killed(s32, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern void walker_step_facing_point(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void florana_thrower_die(struct Moby *);
extern void florana_thrower_post_update(struct Moby *);
extern void thrower_projectile_trail_draw(void);
extern void thrower_projectile_trail_record(void *);
extern void florana_thrower_projectile_trail_clear(void *);
extern void draw_callback2_add(void *, void *);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void florana_thrower_group_show(void *, s32);
extern s32 walker_move_by(void *, void *);
extern s32 walker_turn_towards(void *, f32);
extern f32 approach_eased(f32 *, f32, void *, f32, f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern s32 moby_group_count(s32, s32, s32);


/* Update of the armed enemy that throws a returning projectile, probably Florana's boss. It runs
   the script states in the sub-state byte (intro, popups, defeat rewards and the exit cutscene)
   and then the combat states: moving, blocking and countering the hero's attacks, throwing and
   catching the projectile, and changing phase at two thirds and one third health. */
void florana_thrower_update(struct Moby *moby) {
    s32 dead;
    FloranaThrowerVars *pvars;
    vu0_v4 a;
    vu0_v4 b;
    u8 *p;
    DropAheadCheckGlobalFlags *global_flags;
    u8 r, g, bl;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 f;

    pvars = (FloranaThrowerVars *)*(u8 **)&moby->pvar;
    if (florana_thrower_pre_update(moby)) {
        moby_remove(pvars->projectile);
        pvars->projectile = 0;
        moby_remove(moby);
        return;
    }
    if (pvars->health <= 0.0f) {
        hero.invulnerable_frames = 2;
    }
    global_flags = popup_seen_bits;
    if ((global_flags->unk_6C & 0x2000) && level_frame_count < 5) {
        moby_remove(pvars->projectile);
        pvars->projectile = 0;
        moby_remove(moby);
        return;
    }
    if (hero.item_slots[0].item == 9) {
        florana_thrower_held_item_frames++;
    } else {
        florana_thrower_held_item_frames_sda = 0;
    }
    if (moby->behavior == 2 && florana_thrower_held_item_frames >= 0x5DD) {
        help_show(0x13D7, 0x104);
        florana_thrower_held_item_frames = 0;
    }
    switch (moby->behavior) {
    case 0:
        if (moby_substate_entered(moby)) {
            pvars->react_delay = (rand_int(0, 30) * 5 + 2) / 6;
        }
        if (pvars->unk_2CC == 0.0f) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->projectile->mode_flags |= 0x41;
            pvars->projectile->mode_flags &= 0xEFFF;
            pvars->projectile->collision = 0;
            moby_sounds_stop(pvars->projectile, 1);
            if (!(vec_distance_xy(&moby->position, &hero.body_moby->position) < 10.0f) && !point_in_shape_group(&hero.pos, pvars->intro_cuboid)) {
            } else if (popup_queue_push(popup_queue, 0x6B)) {
                popup_queue_show_next(popup_queue);
                moby_set_state(moby, 3, 5);
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
                pvars->projectile->mode_flags |= 0x41;
                pvars->projectile->mode_flags &= 0xEFFF;
                pvars->projectile->collision = 0;
                moby_sounds_stop(pvars->projectile, 1);
            }
        }
        if (pvars->target_valid == 1 && timer_tick_short(&pvars->react_delay)) {
            moby_set_state(moby, 0x11, 2);
            if (moby->cur_seq != 0x10) {
                moby_anim_blend(moby, 0x10, 0, 8);
            }
            break;
        }
        if (pvars->unk_2D8 != 0) {
            if (timer_tick_short(&pvars->react_delay)) {
                moby_set_state(moby, 4, 1);
                pvars->unk_2D8 = 0;
                if (pvars->attack_timer < 250) {
                    pvars->attack_timer = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 4:
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (!game_mode_in_cutscene()) {
            a.z = 315.0f;
            a.x = 423.0f;
            a.y = 571.366f;
            b.z = 2.5307274f;
            b.x = 0.0f;
            b.y = 0.0f;
            hero_teleport(&a, &b, 0, 1);
            if (pvars->projectile) {
                moby_remove(pvars->projectile);
                pvars->projectile = 0;
            }
            D_001426E7[0] = 1;
            objectives_refresh_all();
            hero_item_grant(3);
            objectives_refresh_all();
            hero.pickup_reach = 2.125f;
            if (moby->uid & 1) {
                if (((moby_kill_counts[((s16)moby->uid >> 1) + (level_current_sda << 10)] >> 4) & 7) != 7) {
                    moby_kill_counts[((s16)moby->uid >> 1) + (level_current_sda << 10)] += 0x10;
                }
            } else {
                if ((moby_kill_counts[((s16)moby->uid >> 1) + (level_current_sda << 10)] & 7) != 7) {
                    moby_kill_counts[((s16)moby->uid >> 1) + (level_current_sda << 10)] += 1;
                }
            }
            progress_flag_set(moby->mission);
            game_mode_current_splitters = 3;
            D_001D6690 = -2;
            game_mode_push(6, 2, 1, 3, 0);
            moby_remove(moby);
            return;
        }
        break;
    case 5:
        if (!game_mode_in_cutscene()) {
            Cuboid *rec = (Cuboid *)((u8 *)cuboids + (pvars->cuboid_index2 << 7));
            r = fog_red;
            g = fog_green;
            bl = fog_blue;
            hero_teleport(&rec->position, &rec->angles, 0, 1);
            D_001426E5[0] = 1;
            fog_red = r;
            fog_green = g;
            fog_blue_sda = bl;
            objectives_refresh_all();
            message_show(0xC7A, -1, 0);
            if (pvars->projectile) {
                moby_remove(pvars->projectile);
                pvars->projectile = 0;
            }
            if (moby->uid & 1) {
                if (((moby_kill_counts[((s16)moby->uid >> 1) + (level_current_sda << 10)] >> 4) & 7) != 7) {
                    moby_kill_counts[((s16)moby->uid >> 1) + (level_current_sda << 10)] += 0x10;
                }
            } else {
                if ((moby_kill_counts[((s16)moby->uid >> 1) + (level_current_sda << 10)] & 7) != 7) {
                    moby_kill_counts[((s16)moby->uid >> 1) + (level_current_sda << 10)] += 1;
                }
            }
            progress_flag_set(moby->mission);
            moby_remove(moby);
            return;
        }
        break;
    case 1:
        if (pvars->target_valid == 1) {
            moby_set_state(moby, 0xD, 2);
        } else if (pvars->attack_timer == 0) {
            moby_set_state(moby, 3, 0);
        }
        break;
    case 2:
        joint_layer_drive(moby, pvars->unk_940, 3, 0.0432f, 0.43200004f);
        approach_float(&screen_fade_level, 0.0f, 0.060000002f);
        if (florana_thrower_fight_death_base == florana_thrower_hero_deaths && hero.health <= 0) {
            florana_thrower_hero_deaths = florana_thrower_fight_death_base + 1;
        }
        if (pvars->unk_A3C != 0 && sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
            pvars->unk_A3C = 0;
        }
        if (camera_transform_florana->unk_144 == 0) {
            camera_transform_florana->unk_144 = moby;
            camera_transform_florana->unk_148 = 0;
        }
        if (pvars->phase == 0) {
            if (pvars->health < (f32)pvars->max_health * 0.6666f) {
                if (moby->state != 15) {
                    if (moby->state != 16 && moby->state != 8 && moby->state != 5 && moby->state != 6 && moby->state != 9 && moby->state != 7) {
                        pvars->phase = 1;
                        moby_set_state(moby, 5, -1);
                        if (moby->cur_seq != 8) {
                            moby_anim_blend(moby, 8, 0, 8);
                        }
                    }
                }
            }
        }
        if (pvars->phase == 1) {
            if (pvars->health < (f32)pvars->max_health * 0.3333f) {
                if (moby->state != 15) {
                    if (moby->state != 16 && moby->state != 8 && moby->state != 5 && moby->state != 6 && moby->state != 9 && moby->state != 7) {
                        pvars->phase = 2;
                        moby_set_state(moby, 5, -1);
                        if (moby->cur_seq != 8) {
                            moby_anim_blend(moby, 8, 0, 8);
                        }
                    }
                }
            }
        }
        break;
    case 7:
        if (level_frame_count_m >= 11) {
            florana_thrower_fight_death_base = florana_thrower_hero_deaths;
            if (florana_thrower_hero_deaths == 1 && florana_thrower_hinted_deaths == 0) {
                if (!hero_camera_allowed()) {
                    help_show_throttled(0xB76, 0xBB8);
                    florana_thrower_hinted_deaths = florana_thrower_hero_deaths;
                }
            } else if (florana_thrower_hero_deaths - florana_thrower_hinted_deaths >= 2) {
                if (!hero_camera_allowed()) {
                    help_show_throttled(0xB76, 0xBB8);
                    florana_thrower_hinted_deaths = florana_thrower_hero_deaths;
                }
            }
        }
        if (pvars->target_valid == 1) {
            DropAheadCheckFl2 *fl2 = popup_seen_bits;
            if (!(fl2->unk_6C & 0x1000) && popup_queue_push(popup_queue, 0x6C)) {
                popup_queue_show_next(popup_queue);
                hero.health = hero_max_health[0];
                moby_set_state(moby, 3, 8);
                autosave_request(0, -1);
            } else {
                moby_set_state(moby, 3, 6);
            }
        }
        break;
    case 8:
        if (!game_mode_in_cutscene()) {
            {
                Cuboid *rec = (Cuboid *)((u8 *)cuboids + (pvars->cuboid_index2 << 7));
                hero_teleport(&rec->position, &rec->angles, 0, 1);
            }
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
            moby->collision = moby->pclass->collision;
            D_001426E6[0] = 1;
            objectives_refresh_all();
            moby_set_state(moby, 0x11, 2);
            if (moby->cur_seq != 0x10) {
                moby_anim_blend(moby, 0x10, 0, 8);
            }
        }
        break;
    case 6: {
        f32 one = 1.0f;
        approach_float(&screen_fade_level, one, 0.040000003f);
        if (screen_fade_level == one) {
            screen_fade_level = 1.5f;
        }
        if (one <= screen_fade_level) {
            {
                Cuboid *rec = (Cuboid *)((u8 *)cuboids + (pvars->cuboid_index2 << 7));
                hero_teleport(&rec->position, &rec->angles, 0, 1);
            }
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
            moby->collision = moby->pclass->collision;
            D_001426E6[0] = 1;
            objectives_refresh_all();
            moby_set_state(moby, 0x11, 2);
            if (moby->cur_seq != 0x10) {
                moby_anim_blend(moby, 0x10, 0, 8);
            }
        }
        break;
    }
    case 3: {
        s32 flags;
        f32 h;
        if (pvars->health <= 0.0f) {
            moby_substate_entered(moby);
            if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
                dead = 1;
            } else {
                dead = 2;
            }
        }
        if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
            pvars->unk_A3C = 0;
        }
        flags = enemy_knockback_update(moby, pvars->unk_160);
        h = raycast_down_height_front(&moby->position, 2, 0.5f, 0);
        if (moby->position.z != h) {
            moby->position.z = moby->position.z - 0.19600002f;
            if (moby->position.z < h) {
                moby->position.z = h;
            }
        }
        if (pvars->health <= 0.0f) {
            hero.pickup_reach = 50.0f;
        }
        if (pvars->health <= 0.0f && (moby->anim_flags & 2) && hero.health > 0 && hero.state != 0x6A && hero.state != 0x7D && hero.state != 0x7E) {
            if (popup_queue_push(popup_queue, 0x6D)) {
                popup_queue_push(popup_queue, 0x6E);
                popup_queue_show_next(popup_queue);
                moby_killed((s32)moby, 0, 3);
                moby_set_state(moby, 3, 4);
                moby->anim_speed = 0.0f;
            }
            florana_thrower_die(moby);
            return;
        }
        if (flags & 2) {
            if (0.0f < pvars->health) {
                moby_set_state(moby, 0x11, 2);
                if (moby->cur_seq != 0x10) {
                    moby_anim_blend(moby, 0x10, 0, 8);
                }
            }
        }
        break;
    }
    }
    /* Second switch: the per-frame behavior of each combat state. */
    switch (moby->state) {
    case 2:
        if (moby_state_entered(moby)) {
            walker_set_params(moby, 0.07000001f, 0.07000001f, 0.010053097f, 0.25132743f);
        }
        {
            f32 f = moby_anim_frame_number(moby);
            if (18.0f < f) {
                if (f < 28.0f) {
                    a = moby->matrix[0];
                    vec_set_length(&a, &a, 3.0f);
                    vec_add_ab(&a, &a, &moby->position);
                    walker_step_facing_point(moby, &a);
                }
            }
        }
        if (moby->anim_flags & 2) {
            moby->position = pvars->unk_300;
        }
        break;
    case 3: {
        f32 k1 = 0.02f;
        f32 k2 = 0.3f;
        f32 ang, pit;
        struct HeroPositionRecord *hp;
        s32 on = 0;
        if (moby->cur_seq == 12) {
            on = 1;
            hp = hero_position;
            if (vec_distance_xy(&moby->position, hp) < 8.0f) {
                struct Hero *hr = (struct Hero *)((u8 *)hp - 0x80);
                ang = angle_between(moby->rotation.z, fast_atan2(hr->pickup_point.x - moby->position.x, hr->pickup_point.y - moby->position.y));
                if (ang < 1.5707964f) {
                    if (0.01f < vec_length(&hp->unk_90)) {
                        pvars->timer = 100;
                    } else {
                        timer_tick(&pvars->timer);
                    }
                } else if (pvars->timer != 0) {
                    pvars->timer = 0;
                    pvars->unk_9C0 = hero_pickup_point;
                }
            } else if (pvars->timer != 0) {
                pvars->timer = 0;
                pvars->unk_9C0 = hero_pickup_point;
            }
            if (timer_tick(&pvars->timer2)) {
                pvars->timer2 = (s32)((rand_range(90.0f, 120.0f) * 5.0f + 2.0f) / 6.0f);
                ang = angle_add(moby->rotation.z, rand_range(-90.0f, 90.0f) * 0.017453292f);
                pit = rand_range(0.0f, 30.0f) * 0.017453292f;
                dir_from_angles(&pvars->unk_9C0, 6.0f, ang, pit);
                vec_add_ab(&pvars->unk_9C0, &pvars->unk_9C0, &moby->position);
            }
            if (pvars->timer != 0) {
                k1 = 0.04f;
                k2 = 0.3f;
                a = hero_pickup_point;
            } else {
                a = pvars->unk_9C0;
            }
        }
        if (on) {
            b = moby->position;
            b.z += 2.0f;
            vec_sub_ab(&c, &a, &b);
            ang = angle_sub(fast_atan2(c.x, c.y), moby->rotation.z);
            pit = -fast_atan2(vec_length_xy(&c), c.z);
            if (1.5707964f < ang) {
                ang = 1.5707964f;
            } else if (ang < -1.5707964f) {
                ang = -1.5707964f;
            }
            if (0.5235988f < pit) {
                pit = 0.5235988f;
            } else if (pit < -0.5235988f) {
                pit = -0.5235988f;
            }
            pvars->unk_2A4 = pit;
            pvars->unk_2A8 = ang * 0.6f;
            pvars->unk_9A8 = ang * 0.4f;
            joint_layer_drive(moby, pvars->unk_940, 3, k1 * 1.44f, k2 * 1.44f);
        }
        break;
    }
    case 5: {
        Cuboid *rec;
        if (moby_state_entered(moby)) {
            pvars->stop_distance = 0.1f;
            walker_set_params(moby, 0.0064000003f, 0.12000000476837158f, 0.010053097f, 0.25132743f);
        }
        rec = (Cuboid *)((u8 *)cuboids + (pvars->cuboid_index << 7));
        walker_step_facing_point(moby, &rec->position);
        if (vec_distance_xy(&moby->position, &rec->position) <= pvars->stop_distance) {
            pvars->stop_distance = 0.5f;
            florana_thrower_group_show(moby, pvars->phase);
            moby_set_state(moby, 6, -1);
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
            walker_set_params(moby, 0.0064000003f, 0.12000000476837158f, 0.030997047f, 0.94945914f);
        }
        break;
    }
    case 6:
        if (moby_state_entered(moby)) {
            pvars->jump_start_pos = moby->position;
        }
        if (moby->prev_seq == 2) {
            f32 d = moby_anim_frame_number(moby);
            a = moby->position;
            if (6.0f < d && d < 15.0f) {
                approach_eased(&a.z, pvars->jump_start_pos.z + 2.5f, &pvars->z_speed, 0.8333334f, 0.8333334f, 1.1111112f);
                vec_sub_ab(&b, &a, &moby->position);
                walker_move_by(moby, &b);
                walker_turn_towards(moby, ((Cuboid *)((u8 *)cuboids + (pvars->cuboid_index << 7)))->angles.z);
            }
            if (anim_frame_reached(moby, 22.0f)) {
                pvars->z_speed = 0;
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 5, 5);
                }
                moby_set_state(moby, 7, -1);
            }
        }
        break;
    case 7:
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 8, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 2);
            }
        }
        break;
    case 8:
        if (!moby_group_count(pvars->moby_group, -1, 0) || moby->state_time >= 0x12D) {
            moby_set_state(moby, 9, -1);
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 2);
            }
        }
        break;
    case 9:
        if (moby->prev_seq == 5) {
            f32 d = moby_anim_frame_number(moby);
            f32 t;
            vu0_v4 *pp = &moby->position;
            a = *pp;
            if (0.0f < d && d < 5.0f) {
                f32 *pz = &a.z;
                t = raycast_down_height_front(pp, 0, 0.5f, 0);
                approach_eased(pz, t, &pvars->z_speed, 0.125f, 0.25f, 0.5f);
                vec_sub_ab(&b, &a, &moby->position);
                walker_move_by(moby, &b);
            }
            if (moby->anim_flags & 2) {
                moby_set_state(moby, 0xD, -1);
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
            }
        }
        break;
    case 10:
        if (moby->prev_seq == 10) {
            f32 dist = moby_anim_frame_number(moby);
            a = moby->position;
            if (5.0f < dist && dist < 14.0f) {
                b = *(vu0_v4 *)&hero.body_moby->matrix[1];
                vec_set_length(&b, &b, 0.19444445f);
                vec_add_ba(&a, &a, &b);
                vec_set_length(&c, hero.body_moby->matrix, 0.13888889f);
                vec_add_ba(&a, &a, &c);
                vec_sub_ba(&d, &a, &moby->position);
                walker_move_by(moby, &d);
            }
            if (anim_frame_reached(moby, 16.0f)) {
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 8);
                }
                moby_set_state(moby, 0xE, -1);
            }
        }
        break;
    case 11:
        if (moby->prev_seq == 11) {
            f32 dist = moby_anim_frame_number(moby);
            a = moby->position;
            if (5.0f < dist && dist < 14.0f) {
                b = *(vu0_v4 *)&hero.body_moby->matrix[1];
                vec_set_length(&b, &b, -0.16666667f);
                vec_add_ba(&a, &a, &b);
                vec_set_length(&c, hero.body_moby->matrix, 0.13888889f);
                vec_add_ba(&a, &a, &c);
                vec_sub_ba(&d, &a, &moby->position);
                walker_move_by(moby, &d);
            }
            if (anim_frame_reached(moby, 15.0f)) {
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 8);
                }
                moby_set_state(moby, 0xE, -1);
            }
        }
        break;
    case 12:
        if (moby->prev_seq == 11) {
            f32 dist = moby_anim_frame_number(moby);
            a = moby->position;
            if (5.0f < dist && dist < 14.0f) {
                b = *(vu0_v4 *)&hero.body_moby->matrix[1];
                vec_set_length(&b, &b, -0.16666667f);
                vec_add_ba(&a, &a, &b);
                vec_set_length(&c, hero.body_moby->matrix, 0.13888889f);
                vec_add_ba(&a, &a, &c);
                vec_sub_ba(&d, &a, &moby->position);
                walker_move_by(moby, &d);
                walker_turn_towards(moby, fast_atan2(pvars->target_pos.x - moby->position.x, pvars->target_pos.y - moby->position.y));
            }
            if (anim_frame_reached(moby, 15.0f)) {
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 8);
                }
                moby_set_state(moby, 0xE, -1);
            }
        }
        break;
    case 20:
        if (moby_state_entered(moby)) {
            pvars->jump_start_pos = moby->position;
        }
        if (moby->prev_seq == 2) {
            f32 d = moby_anim_frame_number(moby);
            a = moby->position;
            if (6.0f < d && d < 15.0f) {
                approach_eased(&a.z, pvars->jump_start_pos.z + 2.5f, &pvars->z_speed, 0.8333334f, 0.8333334f, 1.1111112f);
                vec_sub_ab(&b, &a, &moby->position);
                walker_move_by(moby, &b);
            }
            if (anim_frame_reached(moby, 15.0f)) {
                pvars->z_speed = 0;
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 0);
                }
                moby_set_state(moby, 9, -1);
            }
        }
        break;
    case 13:
        if (moby_state_entered(moby)) {
            pvars->unk_120 = 0;
            qzero(&pvars->walker_velocity);
            walker_set_params(moby, 0.0064000003f, 0.12000000476837158f, 0.010053097f, 0.25132743f);
        }
        walker_step_facing_point(moby, &pvars->target_pos);
        if (vec_distance_xy(&moby->position, &pvars->target_pos) < 4.0f) {
            if (angle_between(moby->rotation.z, fast_atan2(pvars->target_pos.x - moby->position.x, pvars->target_pos.y - moby->position.y)) < 0.17453292f) {
                moby_set_state(moby, 0xF, -1);
                if (moby->cur_seq != 0xE) {
                    moby_anim_blend(moby, 0xE, 3, 5);
                }
            }
        }
        if (fabs_asm((f32)pvars->last_health - pvars->health) > 6.0f && pvars->phase != 0) {
            if (angle_between(moby->rotation.z, fast_atan2(pvars->target_pos.x - moby->position.x, pvars->target_pos.y - moby->position.y)) < 0.43633232f) {
                moby_set_state(moby, 0x11, -1);
                if (moby->cur_seq != 0x10) {
                    moby_anim_blend(moby, 0x10, 0, 5);
                }
            }
        }
        if (pvars->phase == 2) {
            if (vec_distance_xy(&moby->position, &pvars->target_pos) < 13.0f) {
                if (angle_between(moby->rotation.z, fast_atan2(pvars->target_pos.x - moby->position.x, pvars->target_pos.y - moby->position.y)) < 0.43633232f) {
                    moby_set_state(moby, 0x11, -1);
                    if (moby->cur_seq != 0x10) {
                        moby_anim_blend(moby, 0x10, 0, 5);
                    }
                }
            }
        }
        break;
    case 14:
        if (moby_state_entered(moby)) {
            qzero(&pvars->walker_velocity);
            pvars->unk_120 = 0;
            pvars->last_health = (s32)pvars->health;
            walker_set_params(moby, 0.0032000002f, 0.060000002f, 0.010053097f, 0.25132743f);
        }
        if (4.25f <= vec_distance_xy(&moby->position, &pvars->target_pos)) {
            walker_step_facing_point(moby, &pvars->target_pos);
        } else {
            walker_turn_towards(moby, fast_atan2(pvars->target_pos.x - moby->position.x, pvars->target_pos.y - moby->position.y));
        }
        if (vec_distance_xy(&moby->position, &pvars->target_pos) < 4.25f) {
            if (angle_between(moby->rotation.z, fast_atan2(pvars->target_pos.x - moby->position.x, pvars->target_pos.y - moby->position.y)) < 0.17453292f) {
                moby_set_state(moby, 0xF, -1);
                if (moby->cur_seq != 0xE) {
                    moby_anim_blend(moby, 0xE, 3, 5);
                }
            }
        }
        if (8.0f < vec_distance_xy(&moby->position, &pvars->target_pos)) {
            moby_set_state(moby, 0xD, -1);
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 8);
            }
        }
        if (3.0f < fabs_asm((f32)pvars->last_health - pvars->health)) {
            moby_set_state(moby, 0xD, -1);
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 5);
            }
        }
        if (moby->prev_state >= 0xA && moby->prev_state <= 0xC) {
            if (pvars->phase == 2) {
                if (hero.state != 0x13 || 4.5f < vec_distance_xy(&moby->position, &pvars->target_pos) ||
                    angle_between(hero.body_moby->rotation.z, fast_atan2(moby->position.x - hero.body_moby->position.x, moby->position.y - hero.body_moby->position.y)) < 0.43633232f) {
                    moby_set_state(moby, 0x11, -1);
                    if (moby->cur_seq != 0x10) {
                        moby_anim_blend(moby, 0x10, 0, 5);
                    }
                }
            }
        }
        if (pvars->phase != 0) {
            if (hero.state == 0x13) {
                if (vec_distance_xy(&moby->position, &pvars->target_pos) < 4.5f) {
                    if (angle_between(hero.body_moby->rotation.z, fast_atan2(moby->position.x - hero.body_moby->position.x, moby->position.y - hero.body_moby->position.y)) < 0.43633232f) {
                        DropAheadCheckView *e = &D_002F3D10[hero.attack_record];
                        if (e->unk_04 == 0 && moby->prev_state != 0xB) {
                            if (moby->cur_seq != 0xB) {
                                moby_anim_blend(moby, 0xB, 4, 2);
                            }
                            moby_set_state(moby, 0xB, -1);
                        } else if (e->unk_04 == 1 && hero.anim_frame < 13.0f) {
                            if (moby->cur_seq != 0xA) {
                                moby_anim_blend(moby, 0xA, 4, 2);
                            }
                            moby_set_state(moby, 0xA, -1);
                        } else if (e->unk_04 == 2 && hero.anim_frame < 8.0f) {
                            if (moby->cur_seq != 0xB) {
                                moby_anim_blend(moby, 0xB, 4, 2);
                            }
                            moby_set_state(moby, 0xC, -1);
                        }
                    }
                }
            }
            if ((hero.state == 0x14 && vec_distance_xy(&moby->position, &pvars->target_pos) < 4.5f) || hero.state == 0x15) {
                if (angle_between(hero.body_moby->rotation.z, fast_atan2(moby->position.x - hero.body_moby->position.x, moby->position.y - hero.body_moby->position.y)) < 0.43633232f) {
                    if (hero.state_timer >= 11) {
                        if (hero.state_timer < 30) {
                            if (moby->cur_seq != 0xB) {
                                moby_anim_blend(moby, 0xB, 4, 2);
                            }
                            moby_set_state(moby, 0xB, -1);
                        }
                    }
                }
            }
        }
        break;
    case 15: {
        f32 dist;
        if (moby_state_entered(moby)) {
            walker_set_params(moby, 0.060000002f, 0.060000002f, 0.010053097f, 0.25132743f);
        }
        dist = moby_anim_frame_number(moby);
        if (18.0f < dist && dist < 40.0f) {
            a = moby->matrix[0];
            vec_set_length(&a, &a, 3.0f);
            vec_add_ab(&a, &a, &moby->position);
            walker_step_facing_point(moby, &a);
        }
        if ((21.0f < dist && dist < 28.0f) || (42.0f < dist && dist < 50.0f)) {
            moby_joint_matrix(moby, 0, &a);
            ball_damage_pushed(moby, &d, 0.5f, 1, (f32)pvars->attack_damage, 2.5f, 0, 1, 0);
            f = a;
            vec_add_ab(&e, &f, &d);
            ball_damage_pushed(moby, &e, 0.5f, 1, (f32)pvars->attack_damage, 2.5f, 0, 1, 0);
        }
        if (pvars->phase != 0) {
            if (hero.state == 0x13 && (dist < 20.0f || moby->prev_seq != 0xE) &&
                vec_distance_xy(&moby->position, &hero.pos) < 4.5f &&
                angle_between(hero.body_moby->rotation.z, fast_atan2(moby->position.x - hero.body_moby->position.x, moby->position.y - hero.body_moby->position.y)) < 0.43633232f) {
                DropAheadCheckView *en = &D_002F3D10[hero.attack_record];
                if (en->unk_04 != 1 && en->unk_04 != 2) {
                    if (moby->cur_seq != 0xB) {
                        moby_anim_blend(moby, 0xB, 5, 2);
                    }
                    moby_set_state(moby, 0xB, -1);
                }
            } else if ((dist < 20.0f || moby->prev_seq != 0xE) &&
                       ((hero.state == 0x14 && vec_distance_xy(&moby->position, &pvars->target_pos) < 4.5f) || hero.state == 0x15)) {
                if (angle_between(hero.body_moby->rotation.z, fast_atan2(moby->position.x - hero.body_moby->position.x, moby->position.y - hero.body_moby->position.y)) < 0.43633232f) {
                    if (hero.state_timer >= 11) {
                        if (hero.state_timer < 30) {
                            if (moby->cur_seq != 0xB) {
                                moby_anim_blend(moby, 0xB, 4, 2);
                            }
                            moby_set_state(moby, 0xB, -1);
                        }
                    }
                }
            }
        }
        if (anim_frame_reached(moby, 50.0f)) {
            s32 r;
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            moby_set_state(moby, 0xE, -1);
            if (hero.attacker == moby || rand_below(3) == 0) {
                moby_set_state(moby, 0x15, -1);
                if (moby->cur_seq != 0xD) {
                    moby_anim_blend(moby, 0xD, 0, 8);
                }
            }
            if (hero.attacker == moby) {
                r = rand_below(6);
                if (sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) {
                    /* BUG: both branches do the same. */
                    if (r == 0) {
                        pvars->unk_A3C = 1;
                    } else {
                        pvars->unk_A3C = 1;
                    }
                }
            }
        }
        break;
    }
    case 16: {
        f32 dist;
        if (moby_state_entered(moby)) {
            walker_set_params(moby, 0.07000001f, 0.07000001f, 0.010053097f, 0.25132743f);
        }
        dist = moby_anim_frame_number(moby);
        if (18.0f < dist && dist < 28.0f) {
            a = moby->matrix[0];
            vec_set_length(&a, &a, 3.0f);
            vec_add_ab(&a, &a, &moby->position);
            walker_step_facing_point(moby, &a);
        }
        if (21.0f < dist && dist < 28.0f) {
            moby_joint_matrix(moby, 0, &a);
            ball_damage_pushed(moby, &d, 0.5f, 1, (f32)pvars->attack_damage, 2.0f, 0, 1, 0);
            f = a;
            vec_add_ab(&e, &f, &d);
            ball_damage_pushed(moby, &e, 0.5f, 1, (f32)pvars->attack_damage, 2.0f, 0, 1, 0);
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            moby_set_state(moby, 0xE, -1);
            if (hero.attacker == moby || rand_below(3) == 0) {
                moby_set_state(moby, 0x15, -1);
                if (moby->cur_seq != 0xD) {
                    moby_anim_blend(moby, 0xD, 0, 8);
                }
            }
        }
        break;
    }
    case 21:
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 0xE, -1);
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
        }
        if (pvars->phase != 0) {
            if (hero.state == 0x13) {
                if (vec_distance_xy(&moby->position, &pvars->target_pos) < 4.5f) {
                    if (angle_between(hero.body_moby->rotation.z, fast_atan2(moby->position.x - hero.body_moby->position.x, moby->position.y - hero.body_moby->position.y)) < 0.43633232f) {
                        DropAheadCheckView *e = &D_002F3D10[hero.attack_record];
                        if (e->unk_04 == 0 && moby->prev_state != 0xB) {
                            if (moby->cur_seq != 0xB) {
                                moby_anim_blend(moby, 0xB, 4, 2);
                            }
                            moby_set_state(moby, 0xB, -1);
                        } else if (e->unk_04 == 1 && hero.anim_frame < 13.0f) {
                            if (moby->cur_seq != 0xA) {
                                moby_anim_blend(moby, 0xA, 4, 2);
                            }
                            moby_set_state(moby, 0xA, -1);
                        } else if (e->unk_04 == 2 && hero.anim_frame < 8.0f) {
                            if (moby->cur_seq != 0xB) {
                                moby_anim_blend(moby, 0xB, 4, 2);
                            }
                            moby_set_state(moby, 0xC, -1);
                        }
                    }
                }
            }
            if ((hero.state == 0x14 && vec_distance_xy(&moby->position, &pvars->target_pos) < 4.5f) || hero.state == 0x15) {
                if (angle_between(hero.body_moby->rotation.z, fast_atan2(moby->position.x - hero.body_moby->position.x, moby->position.y - hero.body_moby->position.y)) < 0.43633232f) {
                    if (hero.state_timer >= 11) {
                        if (hero.state_timer < 30) {
                            if (moby->cur_seq != 0xB) {
                                moby_anim_blend(moby, 0xB, 4, 2);
                            }
                            moby_set_state(moby, 0xB, -1);
                        }
                    }
                }
            }
        }
        break;
    case 17:
        if (anim_frame_reached(moby, 16.0f)) {
            if (moby->prev_seq == 0x10) {
                ThrowerProjectileVars *ch = (ThrowerProjectileVars *)*(u8 **)&pvars->projectile->pvar;
                moby->class_byte = 1;
                pvars->projectile->state = 0;
                moby_joint_matrix(moby, 0, &a);
                ch->unk_14 = 0.06f;
                if (vec_distance_xy(&moby->position, &pvars->target_pos) < 6.0f) {
                    ch->unk_14 = 0.32f;
                }
                ch->unk_00 = a;
                ch->target_pos = pvars->target_pos;
                ch->unk_20 = pvars->target_moby;
                vec_set_length(ch, ch, -1.0f);
                vec_set_length(ch, ch, 0.70000005f);
                pvars->projectile->mode_flags &= 0xFFFD;
                pvars->projectile->mode_flags &= 0xFFFB;
            }
        }
        if (anim_frame_reached(moby, 23.0f)) {
            if (moby->cur_seq != 0x11) {
                moby_anim_blend(moby, 0x11, 0, 8);
            }
            moby_set_state(moby, 0x12, -1);
        }
        if (moby_state_entered(moby)) {
            if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
                dead = 1;
            } else {
                dead = 2;
            }
        }
        if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
            break;
        }
        break;
    case 18:
        if (moby->class_byte == 0) {
            moby_set_state(moby, 0x13, -1);
            if (moby->cur_seq != 0x12) {
                moby_anim_blend(moby, 0x12, 0, 2);
            }
            pvars->projectile->mode_flags |= 2;
        }
        break;
    case 19:
        thrower_projectile_trail_record(pvars->projectile);
        draw_callback2_add(thrower_projectile_trail_draw, pvars->projectile);
        moby_attach_to_joint(moby, (s32)pvars->projectile, 0, 0);
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 0xE, -1);
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 7);
            }
            florana_thrower_projectile_trail_clear(pvars->projectile);
        }
        break;
    }
    florana_thrower_post_update(moby);
}
/* localdecomp:end func_L02_0034CB58 */

/* localdecomp:start func_L02_0034F710 */
extern s32 florana_thrower_init(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void enemy_group_alert_same_class(void *);
extern s32 enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern StreamState sound_stream_state_34F710;
__asm__(".extern D_001CCFD0_34F710, 16");

/* Shared start of frame for the enemy with the thrown projectile: initializes it on its first
   frame, keeps its attached mobys in place, takes hits (hits from classes 0x18BE and 0x184F are
   cut to three quarters), looks for a target and draws the health bar in sub-states 2 and 3.
   Returns 1 when the moby should be removed. */
s32 florana_thrower_pre_update(struct Moby *moby)
{
    struct FloranaThrowerVars *pvars;
    struct MobyHit *hit;
    s32 health;

    pvars = moby->pvar;
    if (moby->state == 0) {
        if (florana_thrower_init(moby) != 0) return 1;
    }
    if (pvars->part_938 != 0) moby_attach_to_joint(moby, pvars->part_938, 2, 0);
    if (pvars->damage.life_state == 2) {
        florana_thrower_die(moby);
        return 1;
    }
    if (pvars->part_2EC != 0 && moby->class_byte == 0) moby_attach_to_joint(moby, pvars->part_2EC, 0, 0);
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0 && *(u8 **)&((struct Moby *)hit)->state != 0) {
        s32 attacker_class = ((struct Moby *)*(u8 **)&((struct Moby *)hit)->state)->oclass;
        if (attacker_class == 0x18BE || attacker_class == 0x184F) {
            ((struct Moby *)hit)->scale *= 0.75f;
        }
    }
    if (pvars->unk_2CC > 0.0f) {
        if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0) != 0) {
            if (pvars->reaction.timer == 0) pvars->reaction.timer = 100;
            if (pvars->unk_A3C == 0 && sound_stream_state_34F710.channels[1].handle == 0 && sound_stream_state_34F710.voice_request == -1
                && sound_stream_state_34F710.channels[2].handle == 0 && pvars->damage.health > 0.0f) {
                rand_below(4);
                pvars->unk_A3C = 1;
            }
            enemy_group_alert_same_class(moby);
        }
    }
    enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
    if ((u8)(moby->behavior - 2) < 2) {
        health = (s32)pvars->damage.health;
        if (health < 0) health = 0;
        hud_l01_health_gauge_show(10, 0, (f32)health / (f32)pvars->damage.max_health);
    }
    return 0;
}
/* localdecomp:end func_L02_0034F710 */

/* localdecomp:start func_L02_0034F958 */
extern void moby_follow_parent(s32, void *);
extern void florana_thrower_groups_hide(void *);
extern s32 moby_spawn(s32, s32);
extern struct MobySpentByUid moby_spent_by_uid_florana;
__asm__(".extern D_L02_00234840, 16");
__asm__(".extern D_001BBE90, 16");
extern s32 level_current;

/* Sets up the enemy's pvars (health, hit reaction, walker limits), spawns its class 0x1743
   projectile on joint 0 and hides it if its pvars ask for a delayed entrance. Returns 1 if it
   was already defeated, so the caller removes it. */
s32 florana_thrower_init(void *self)
{
    struct Moby *moby = self;
    struct FloranaThrowerVars *pvars;
    s32 kill_byte;
    s32 uid;
    s32 one;

    pvars = moby->pvar;
    pvars->position = moby->position;
    pvars->unk_920 = 0;
    moby->update_dist = 0xFF;
    if (pvars->part_938 != 0) {
        moby_follow_parent(pvars->part_938, moby);
        ((struct Moby *)pvars->part_938)->draw_dist = moby->draw_dist;
    }
    pvars->reaction.finish_frame = 0xFF;
    pvars->reaction.behavior = 3;
    pvars->reaction.death_sequence = 0;
    pvars->reaction.light_hit_key = 0;
    pvars->reaction.heavy_hit_key = 0;
    pvars->reaction.death_key = 0;
    pvars->reaction.light_hit_sequence = 1;
    pvars->reaction.heavy_hit_sequence = 1;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.no_flinch = 1;
    one = 1;
    pvars->reaction.unk_B8 = one;
    pvars->unk_74 = 0;
    pvars->reaction.light_hit_share = 0.01f;
    pvars->reaction.collision_id = pvars->collision_id;
    pvars->walker_radius = 1.5f;
    pvars->reaction.state = 0x17;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->step_up = 0.5f;
    pvars->step_down = 1.0f;
    pvars->max_slope = 1.4835298f;
    pvars->turn_limit = 0.34906584f;
    pvars->gravity = 0.00392f;
    walker_set_params(moby, 0.0032000002f, 0.060000002f, 0.010053097f, 0.25132743f);
    pvars->collision_id2 = pvars->collision_id;
    florana_thrower_groups_hide(moby);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 100;
        pvars->damage.health = 100.0f;
    }
    pvars->damage.hit_sound = one;
    pvars->damage.life_state = 3;
    pvars->damage.suckable = 0;
    pvars->damage.aim_height = 2.0f;
    pvars->part_2EC = moby_spawn(0x1743, 0x80);
    moby_follow_parent(pvars->part_2EC, moby);
    ((struct Moby *)pvars->part_2EC)->parent = moby;
    moby_attach_to_joint(moby, pvars->part_2EC, 0, 0);
    moby_set_state(moby, 3, 0);
    if (moby->cur_seq != 0xC) moby_anim_blend(moby, 0xC, 0, 0);
    if (pvars->zone != -1) {
        moby_set_state(moby, 0x16, 7);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    uid = moby->uid;
    if (moby_spent_by_uid_florana.bits[(s16)uid] == 0) {
        kill_byte = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)];
        if (uid & 1) {
            if (((kill_byte >> 4) & 7) == 0) return 0;
        } else {
            if ((kill_byte & 7) == 0) goto fail;
        }
    }
    return 1;
fail:
    return 0;
}
/* localdecomp:end func_L02_0034F958 */

/* localdecomp:start func_L02_0034FC40 */
void moby_killed(s32, s32, s32);
void death_list_add(s32, s32, s32);

/* Death of the enemy: reports the kill with at most 3 bolt coins and moves its projectile onto
   the dying list, clearing the reference. */
void florana_thrower_die(struct Moby *moby) {
    struct FloranaThrowerVars *pvars;

    pvars = moby->pvar;
    moby_killed((s32) moby, 0, 3);
    death_list_add((pvars->part_2EC), 0, 0);
    pvars->part_2EC = 0;
}
/* localdecomp:end func_L02_0034FC40 */

/* localdecomp:start func_L02_0034FC88 */
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void florana_thrower_head_aim(void *, s32);

/* Shared end of frame for the enemy: counts down two timers, counts frames in the state, drives
   a joint spring, probes the ground when it is within 24 units of the camera, and turns its head
   and torso toward the hero except in state 3. */
void florana_thrower_post_update(struct Moby *moby)
{
    struct FloranaThrowerHeadAimVars *pvars = moby->pvar;
    u16 frames;

    timer_tick(pvars->unk_2D0);
    timer_tick_short(pvars->unk_2D4);
    frames = moby->state_time;
    if (frames <= 0xFFFEu) {
        moby->state_time = frames + 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer2, 2, 1, 2.5f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_florana, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    if (moby->state != 3) {
        florana_thrower_head_aim(moby, 1);
    }
}
/* localdecomp:end func_L02_0034FC88 */
