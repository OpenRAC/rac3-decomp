#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/florana_records.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L02_0034BB78 */
typedef union Vec_34CB58 {
    struct { f32 x, y, z, w; };
    f32 radius[4];
} __attribute__((aligned(16))) Vec_34CB58;

typedef struct FloranaThrowerMoby FloranaThrowerMoby;

struct FloranaThrowerMoby {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ Vec_34CB58 pos;
    /* 0x020 */ u8 state;
    /* 0x021 */ u8 pad21[3];
    /* 0x024 */ u8 *pclass;
    /* 0x028 */ u8 pad28[0x34 - 0x28];
    /* 0x034 */ u16 mode_flags;
    /* 0x036 */ u8 pad36[0x42 - 0x36];
    /* 0x042 */ u8 prev_seq;
    /* 0x043 */ u8 cur_seq;
    /* 0x044 */ u8 pad44[4];
    /* 0x048 */ f32 anim_speed;
    /* 0x04C */ u8 pad4C[0x60 - 0x4C];
    /* 0x060 */ u8 anim_flags;
    /* 0x061 */ u8 pad61[0x68 - 0x61];
    /* 0x068 */ u8 *pv;
    /* 0x06C */ u8 pad6C[0x94 - 0x6C];
    /* 0x094 */ u8 prev_state;
    /* 0x095 */ u8 state2;
    /* 0x096 */ u16 state_time;
    /* 0x098 */ s32 collision;
    /* 0x09C */ u8 pad9C[0xB0 - 0x9C];
    /* 0x0B0 */ u8 flag;
    /* 0x0B1 */ u8 padB1;
    /* 0x0B2 */ u16 uid;
    /* 0x0B4 */ u8 padB4[0xBC - 0xB4];
    /* 0x0BC */ u8 class_byte;
    /* 0x0BD */ u8 padBD[3];
    /* 0x0C0 */ Vec_34CB58 unk_C0;
    /* 0x0D0 */ Vec_34CB58 unk_D0;
    /* 0x0E0 */ u8 padE0[0xF8 - 0xE0];
    /* 0x0F8 */ f32 angle;
};

typedef struct FloranaThrowerVars {
    u8 pad0[0x30];
    /* 0x030 */ f32 health;
    /* 0x034 */ s16 max_health;
    u8 pad36[0xE];
    /* 0x044 */ u8 damage;
    u8 pad45[0x5F];
    /* 0x0A4 */ f32 stop_distance;
    u8 padA8[0x68];
    /* 0x110 */ Vec_34CB58 unk_110;
    /* 0x120 */ s32 unk_120;
    u8 pad124[0x3C];
    /* 0x160 */ u8 unk_160[0xC0];
    /* 0x220 */ Vec_34CB58 unk_220;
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
    /* 0x2EC */ FloranaThrowerMoby* projectile;
    /* 0x2F0 */ Vec_34CB58 unk_2F0;
    /* 0x300 */ Vec_34CB58 unk_300;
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
    /* 0x9C0 */ Vec_34CB58 unk_9C0;
    u8 pad9D0[0x4];
    /* 0x9D4 */ s32 timer;
    /* 0x9D8 */ s32 timer2;
    u8 pad9DC[0x60];
    /* 0xA3C */ s32 unk_A3C;
} FloranaThrowerVars;


typedef struct FloranaCuboid {
    u8 pad0[0x30];
    Vec_34CB58 position;
    u8 pad40[0x30];
    Vec_34CB58 angles;
} FloranaCuboid;

typedef struct ThrowerProjectileVars {
    Vec_34CB58 unk_00;
    u8 pad10[4];
    f32 unk_14;
    u8 pad18[8];
    s32 unk_20;
    u8 pad24[0x30 - 0x24];
    Vec_34CB58 unk_30;
} ThrowerProjectileVars;


extern struct Hero hero_us;
extern u8 hero_position_us[];
extern Vec_34CB58 hero_pickup_point_us;
extern DropAheadCheckView D_L02_002F3D90[];
extern u8 popup_seen_bits_us[];
extern s32 hero_max_health_us[];
extern u8 D_001426E5[];
extern u8 D_001426E6[];
extern u8 D_001426E7[];
extern u8 moby_kill_counts_us[];
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_L02_001D6690;
extern s32 game_mode_current_splitters_us;
extern s32 florana_thrower_hero_deaths_us;
extern s32 florana_thrower_hinted_deaths_us;
extern StreamState sound_stream_state_us;
extern s32 D_L02_001DE540_m;
__asm__(".extern D_L02_001DE540_m, 16");
extern s32 D_L02_001DE540_sda;
__asm__(".extern D_L02_001DE540_sda, 4");
extern s32 florana_thrower_held_item_frames_us;
__asm__(".extern D_L02_001DE644, 16");
extern s32 D_L02_001DE644_sda;
__asm__(".extern D_L02_001DE644_sda, 4");
extern s32 florana_thrower_fight_death_base_us;
__asm__(".extern D_L02_001DCFB8, 4");
extern f32 screen_fade_level_florana_us;
extern f32 D_001DE2D0_sda;
__asm__(".extern D_001DE2D0_sda, 4");
extern FloranaCuboid *cuboids_florana_us;
extern u8 fog_red_florana_us;
__asm__(".extern D_L02_001DE3E4, 16");
extern u8 fog_green_florana_us;
__asm__(".extern D_L02_001DE3E5, 16");
extern u8 fog_blue_florana_us;
__asm__(".extern D_L02_001DE3E6, 16");
extern u8 D_L02_001DE3E6_sda;
__asm__(".extern D_L02_001DE3E6_sda, 1");
extern u8 popup_queue_florana_us[];
extern struct CameraTransform camera_transform_florana_us[];

extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern void moby_joint_matrix_us(void *, s32, void *);
extern s32 ball_damage_pushed(void *owner, f32 *start, f32 radius, s32 queryMode,
                             f32 distance, f32 scale, s32 first, s32 second, s32 mode);
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 popup_queue_push_us(void *, s32);
extern s32 popup_queue_show_next_us(void *);
extern s32 objectives_refresh_all_us(void);
extern s32 autosave_request_us(s32, s32);
extern s32 game_mode_push_us(s32, s32, s32, s32, u8 *);
extern void moby_remove_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 help_show(s32, s32);
extern void progress_flag_set(s32);
extern void hero_item_grant(s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void message_show(s32, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_substate_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 hero_camera_allowed(void);
extern void help_show_throttled_us(s32, s32);
extern s32 florana_thrower_pre_update_us(u8 *);
extern f32 rand_range_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 vec_length_us(void *);
extern f32 vec_length_xy_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 raycast_down_height_us(void *, s32, f32, void *);
extern void moby_killed_us(s32, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 walker_step_facing_point(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void florana_thrower_die(void *);
extern void florana_thrower_post_update(u8 *);
extern void thrower_projectile_trail_draw(FloranaThrowerMoby *);
extern void thrower_projectile_trail_record(void *);
extern void florana_thrower_projectile_trail_clear(void *);
extern void draw_callback2_add(void (*)(FloranaThrowerMoby *), FloranaThrowerMoby *);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void florana_thrower_group_show(void *, s32);
extern s32 walker_move_by(void *, void *);
extern s32 walker_turn_towards(void *, f32);
extern f32 approach_eased_us(f32 *, f32, void *, f32, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 moby_group_count(s32, s32, s32);


/* Update of the armed enemy that throws a returning projectile, probably Florana's boss. */
void florana_thrower_update_us(FloranaThrowerMoby *s) {
    s32 dead;
    FloranaThrowerVars *v;
    /* The bone transform fills all four rows. */
    struct { Vec_34CB58 a, b, c, d; } jointMatrix;
    u8 *p;
    DropAheadCheckGlobalFlags *fl;
    u8 r, g, bl;
    Vec_34CB58 e;
    Vec_34CB58 f;

    v = (FloranaThrowerVars *)s->pv;
    if (florana_thrower_pre_update_us((u8 *)s)) {
        moby_remove_us(v->projectile);
        v->projectile = 0;
        moby_remove_us(s);
        return;
    }
    if (v->health <= 0.0f) {
        hero_us.invulnerable_frames = 3;
    }
    fl = popup_seen_bits_us;
    if ((fl->unk_6C & 0x2000) && D_L02_001DE540_sda < 5) {
        moby_remove_us(v->projectile);
        v->projectile = 0;
        moby_remove_us(s);
        return;
    }
    if (hero_us.item_slots[0].item == 9) {
        florana_thrower_held_item_frames_us++;
    } else {
        D_L02_001DE644_sda = 0;
    }
    if (s->state2 == 2 && florana_thrower_held_item_frames_us >= 0x709) {
        help_show(0x13D7, 0x104);
        florana_thrower_held_item_frames_us = 0;
    }
    switch (s->state2) {
    case 0:
        if (moby_substate_entered(s)) {
            v->react_delay = rand_int_us(0, 30);
        }
        if (v->unk_2CC == 0.0f) {
            s->collision = 0;
            s->mode_flags = (s->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(s, 1);
            v->projectile->mode_flags |= 0x41;
            v->projectile->mode_flags &= 0xEFFF;
            v->projectile->collision = 0;
            moby_sounds_stop(v->projectile, 1);
            if (vec_distance_xy_us(&s->pos, &((struct FloranaThrowerMoby *)hero_us.body_moby)->pos) < 10.0f || point_in_shape_group(&hero_us.pos, v->intro_cuboid)) {
                if (popup_queue_push_us(popup_queue_florana_us, 0x6B)) {
                popup_queue_show_next_us(popup_queue_florana_us);
                moby_set_state(s, 3, 5);
                s->collision = 0;
                s->mode_flags = (s->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(s, 1);
                v->projectile->mode_flags |= 0x41;
                v->projectile->mode_flags &= 0xEFFF;
                v->projectile->collision = 0;
                moby_sounds_stop(v->projectile, 1);
            }
            } else {
            }
        }
        if (v->target_valid == 1 && timer_tick_short_us(&v->react_delay)) {
            moby_set_state(s, 0x11, 2);
            if (s->cur_seq != 0x10) {
                moby_anim_blend_us(s, 0x10, 0, 10);
            }
            break;
        }
        if (v->unk_2D8 != 0) {
            if (timer_tick_short_us(&v->react_delay)) {
                moby_set_state(s, 4, 1);
                v->unk_2D8 = 0;
                if (v->attack_timer < 300) {
                    v->attack_timer = rand_int_us(0x1E0, 0x258);
                }
            }
        }
        break;
    case 4:
        s->collision = 0;
        s->mode_flags = (s->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(s, 1);
        if (!game_mode_in_cutscene()) {
            jointMatrix.a.z = 315.0f;
            jointMatrix.a.x = 423.0f;
            jointMatrix.a.y = 571.366f;
            jointMatrix.b.z = DEG_TO_RAD(145.0f);
            jointMatrix.b.x = 0.0f;
            jointMatrix.b.y = 0.0f;
            hero_teleport(&jointMatrix.a, &jointMatrix.b, 0, 1);
            if (v->projectile) {
                moby_remove_us(v->projectile);
                v->projectile = 0;
            }
            D_001426E7[0] = 1;
            objectives_refresh_all_us();
            hero_item_grant(3);
            objectives_refresh_all_us();
            hero_us.pickup_reach = 2.125f;
            if (s->uid & 1) {
                if (((moby_kill_counts_us[((s16)s->uid >> 1) + (D_001D545C_sda << 10)] >> 4) & 7) != 7) {
                    moby_kill_counts_us[((s16)s->uid >> 1) + (D_001D545C_sda << 10)] += 0x10;
                }
            } else {
                if ((moby_kill_counts_us[((s16)s->uid >> 1) + (D_001D545C_sda << 10)] & 7) != 7) {
                    moby_kill_counts_us[((s16)s->uid >> 1) + (D_001D545C_sda << 10)] += 1;
                }
            }
            progress_flag_set(s->flag);
            game_mode_current_splitters_us = 3;
            D_L02_001D6690 = -2;
            game_mode_push_us(6, 2, 1, 3, 0);
            moby_remove_us(s);
            return;
        }
        break;
    case 5:
        if (!game_mode_in_cutscene()) {
            FloranaCuboid *rec = (FloranaCuboid *)((u8 *)cuboids_florana_us + (v->cuboid_index2 << 7));
            r = fog_red_florana_us;
            g = fog_green_florana_us;
            bl = fog_blue_florana_us;
            hero_teleport(&rec->position, &rec->angles, 0, 1);
            D_001426E5[0] = 1;
            fog_red_florana_us = r;
            fog_green_florana_us = g;
            D_L02_001DE3E6_sda = bl;
            objectives_refresh_all_us();
            message_show(0xC7A, -1, 0);
            if (v->projectile) {
                moby_remove_us(v->projectile);
                v->projectile = 0;
            }
            if (s->uid & 1) {
                if (((moby_kill_counts_us[((s16)s->uid >> 1) + (D_001D545C_sda << 10)] >> 4) & 7) != 7) {
                    moby_kill_counts_us[((s16)s->uid >> 1) + (D_001D545C_sda << 10)] += 0x10;
                }
            } else {
                if ((moby_kill_counts_us[((s16)s->uid >> 1) + (D_001D545C_sda << 10)] & 7) != 7) {
                    moby_kill_counts_us[((s16)s->uid >> 1) + (D_001D545C_sda << 10)] += 1;
                }
            }
            progress_flag_set(s->flag);
            moby_remove_us(s);
            return;
        }
        break;
    case 1:
        if (v->target_valid == 1) {
            moby_set_state(s, 0xD, 2);
        } else if (v->attack_timer == 0) {
            moby_set_state(s, 3, 0);
        }
        break;
    case 2:
        joint_layer_drive(s, v->unk_940, 3, 0.02999999933f, 0.3000000119f);
        approach_float_us(&screen_fade_level_florana_us, 0.0f, 0.05000000447f);
        if (florana_thrower_fight_death_base_us == florana_thrower_hero_deaths_us && hero_us.health <= 0) {
            florana_thrower_hero_deaths_us = florana_thrower_fight_death_base_us + 1;
        }
        if (v->unk_A3C != 0 && sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 0x1B58) {
            v->unk_A3C = 0;
        }
        if (camera_transform_florana_us->unk_144 == 0) {
            camera_transform_florana_us->unk_144 = s;
            camera_transform_florana_us->unk_148 = 0;
        }
        if (v->phase == 0) {
            if (v->health < (f32)v->max_health * 0.6666f) {
                if (s->state != 15) {
                    if (s->state != 16 && s->state != 8 && s->state != 5 && s->state != 6 && s->state != 9 && s->state != 7) {
                        v->phase = 1;
                        moby_set_state(s, 5, -1);
                        if (s->cur_seq != 8) {
                            moby_anim_blend_us(s, 8, 0, 10);
                        }
                    }
                }
            }
        }
        if (v->phase == 1) {
            if (v->health < (f32)v->max_health * 0.3333f) {
                if (s->state != 15) {
                    if (s->state != 16 && s->state != 8 && s->state != 5 && s->state != 6 && s->state != 9 && s->state != 7) {
                        v->phase = 2;
                        moby_set_state(s, 5, -1);
                        if (s->cur_seq != 8) {
                            moby_anim_blend_us(s, 8, 0, 10);
                        }
                    }
                }
            }
        }
        break;
    case 7:
        if (D_L02_001DE540_m >= 11) {
            florana_thrower_fight_death_base_us = florana_thrower_hero_deaths_us;
            if (florana_thrower_hero_deaths_us == 1 && florana_thrower_hinted_deaths_us == 0) {
                if (!hero_camera_allowed()) {
                    help_show_throttled_us(0xB76, 0xE10);
                    florana_thrower_hinted_deaths_us = florana_thrower_hero_deaths_us;
                }
            } else if (florana_thrower_hero_deaths_us - florana_thrower_hinted_deaths_us >= 2) {
                if (!hero_camera_allowed()) {
                    help_show_throttled_us(0xB76, 0xE10);
                    florana_thrower_hinted_deaths_us = florana_thrower_hero_deaths_us;
                }
            }
        }
        if (v->target_valid == 1) {
            DropAheadCheckFl2 *fl2 = popup_seen_bits_us;
            if (!(fl2->unk_6C & 0x1000) && popup_queue_push_us(popup_queue_florana_us, 0x6C)) {
                popup_queue_show_next_us(popup_queue_florana_us);
                hero_us.health = hero_max_health_us[0];
                moby_set_state(s, 3, 8);
                autosave_request_us(0, -1);
            } else {
                moby_set_state(s, 3, 6);
            }
        }
        break;
    case 8:
        if (!game_mode_in_cutscene()) {
            {
                FloranaCuboid *rec = (FloranaCuboid *)((u8 *)cuboids_florana_us + (v->cuboid_index2 << 7));
                hero_teleport(&rec->position, &rec->angles, 0, 1);
            }
            s->mode_flags &= 0xFFBE;
            s->mode_flags |= ((struct FloranaThrowerRecord *)s->pclass)->unk_44 & 0x1000;
            s->collision = ((struct FloranaThrowerRecord *)s->pclass)->unk_10;
            D_001426E6[0] = 1;
            objectives_refresh_all_us();
            moby_set_state(s, 0x11, 2);
            if (s->cur_seq != 0x10) {
                moby_anim_blend_us(s, 0x10, 0, 10);
            }
        }
        break;
    case 6: {
        f32 one = 1.0f;
        approach_float_us(&screen_fade_level_florana_us, one, 0.03333333507f);
        if (screen_fade_level_florana_us == one) {
            screen_fade_level_florana_us = 1.5f;
        }
        if (one <= screen_fade_level_florana_us) {
            {
                FloranaCuboid *rec = (FloranaCuboid *)((u8 *)cuboids_florana_us + (v->cuboid_index2 << 7));
                hero_teleport(&rec->position, &rec->angles, 0, 1);
            }
            s->mode_flags &= 0xFFBE;
            s->mode_flags |= ((struct FloranaThrowerRecord *)s->pclass)->unk_44 & 0x1000;
            s->collision = ((struct FloranaThrowerRecord *)s->pclass)->unk_10;
            D_001426E6[0] = 1;
            objectives_refresh_all_us();
            moby_set_state(s, 0x11, 2);
            if (s->cur_seq != 0x10) {
                moby_anim_blend_us(s, 0x10, 0, 10);
            }
        }
        break;
    }
    case 3: {
        s32 flags;
        f32 h;
        if (v->health <= 0.0f) {
            moby_substate_entered(s);
            if (sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 0x1B58) {
                dead = 1;
            } else {
                dead = 2;
            }
        }
        if (sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 0x1B58) {
            v->unk_A3C = 0;
        }
        flags = enemy_knockback_update(s, v->unk_160);
        h = raycast_down_height_us(&s->pos, 2, 0.5f, 0);
        if (s->pos.z != h) {
            s->pos.z = s->pos.z - 0.1633333415f;
            if (s->pos.z < h) {
                s->pos.z = h;
            }
        }
        if (v->health <= 0.0f) {
            hero_us.pickup_reach = 50.0f;
        }
        if (v->health <= 0.0f && (s->anim_flags & 2) && hero_us.health > 0 && hero_us.state != 0x6A && hero_us.state != 0x7D && hero_us.state != 0x7E) {
            if (popup_queue_push_us(popup_queue_florana_us, 0x6D)) {
                popup_queue_push_us(popup_queue_florana_us, 0x6E);
                popup_queue_show_next_us(popup_queue_florana_us);
                moby_killed_us((s32)s, 0, 3);
                moby_set_state(s, 3, 4);
                s->anim_speed = 0.0f;
            }
            florana_thrower_die(s);
            return;
        }
        if (flags & 2) {
            if (0.0f < v->health) {
                moby_set_state(s, 0x11, 2);
                if (s->cur_seq != 0x10) {
                    moby_anim_blend_us(s, 0x10, 0, 10);
                }
            }
        }
        break;
    }
    }
    switch (s->state) {
    case 2:
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.05833333731f, 0.05833333731f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        {
            f32 f = moby_anim_frame_number(s);
            if (18.0f < f) {
                if (f < 28.0f) {
                    jointMatrix.a = s->unk_C0;
                    vec_set_length_us(&jointMatrix.a, &jointMatrix.a, 3.0f);
                    vec_add_ab(&jointMatrix.a, &jointMatrix.a, &s->pos);
                    walker_step_facing_point(s, &jointMatrix.a);
                }
            }
        }
        if (s->anim_flags & 2) {
            s->pos = v->unk_300;
        }
        break;
    case 3: {
        f32 k1 = 0.02f;
        f32 k2 = 0.3f;
        f32 ang, pit;
        struct HeroPositionRecord *hp;
        s32 on = 0;
        if (s->cur_seq == 12) {
            on = 1;
            hp = hero_position_us;
            if (vec_distance_xy_us(&s->pos, hp) < 8.0f) {
                struct Hero *hr = (struct Hero *)((u8 *)hp - 0x80);
                ang = angle_between_us(s->angle, fast_atan2_us(hr->pickup_point.x - s->pos.x, hr->pickup_point.y - s->pos.y));
                if (ang < DEG_TO_RAD(90.0f)) {
                    if (0.01f < vec_length_us(&hp->unk_90)) {
                        v->timer = 120;
                    } else {
                        timer_tick_us(&v->timer);
                    }
                } else if (v->timer != 0) {
                    v->timer = 0;
                    v->unk_9C0 = hero_pickup_point_us;
                }
            } else if (v->timer != 0) {
                v->timer = 0;
                v->unk_9C0 = hero_pickup_point_us;
            }
            if (timer_tick_us(&v->timer2)) {
                v->timer2 = (s32)(rand_range_us(90.0f, 120.0f));
                ang = angle_add_us(s->angle, rand_range_us(-90.0f, 90.0f) * DEG_TO_RAD(1.0f));
                pit = rand_range_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
                dir_from_angles_us(&v->unk_9C0, 6.0f, ang, pit);
                vec_add_ab(&v->unk_9C0, &v->unk_9C0, &s->pos);
            }
            if (v->timer != 0) {
                k1 = 0.04f;
                k2 = 0.3f;
                jointMatrix.a = hero_pickup_point_us;
            } else {
                jointMatrix.a = v->unk_9C0;
            }
        }
        if (on) {
            jointMatrix.b = s->pos;
            jointMatrix.b.z += 2.0f;
            vec_sub_ab(&jointMatrix.c, &jointMatrix.a, &jointMatrix.b);
            ang = angle_sub_us(fast_atan2_us(jointMatrix.c.x, jointMatrix.c.y), s->angle);
            pit = -fast_atan2_us(vec_length_xy_us(&jointMatrix.c), jointMatrix.c.z);
            if (DEG_TO_RAD(90.0f) < ang) {
                ang = DEG_TO_RAD(90.0f);
            } else if (ang < -DEG_TO_RAD(90.0f)) {
                ang = -DEG_TO_RAD(90.0f);
            }
            if (DEG_TO_RAD(30.0f) < pit) {
                pit = DEG_TO_RAD(30.0f);
            } else if (pit < -DEG_TO_RAD(30.0f)) {
                pit = -DEG_TO_RAD(30.0f);
            }
            v->unk_2A4 = pit;
            v->unk_2A8 = ang * 0.6f;
            v->unk_9A8 = ang * 0.4f;
            joint_layer_drive(s, v->unk_940, 3, k1, k2);
        }
        break;
    }
    case 5: {
        FloranaCuboid *rec;
        if (moby_state_entered(s)) {
            v->stop_distance = 0.1f;
            walker_set_params(s, 0.004444444552f, 0.1000000089f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        rec = (FloranaCuboid *)((u8 *)cuboids_florana_us + (v->cuboid_index << 7));
        walker_step_facing_point(s, &rec->position);
        if (vec_distance_xy_us(&s->pos, &rec->position) <= v->stop_distance) {
            v->stop_distance = 0.5f;
            florana_thrower_group_show(s, v->phase);
            moby_set_state(s, 6, -1);
            if (s->cur_seq != 2) {
                moby_anim_blend_us(s, 2, 0, 10);
            }
            walker_set_params(s, 0.004444444552f, 0.1000000089f, DEG_TO_RAD(4440.0f) * NTSC_FRAME_TIME_SQUARED, DEG_TO_RAD(2720.0f) * NTSC_FRAME_TIME);
        }
        break;
    }
    case 6:
        if (moby_state_entered(s)) {
            v->unk_2F0 = s->pos;
        }
        if (s->prev_seq == 2) {
            f32 distance = moby_anim_frame_number(s);
            jointMatrix.a = s->pos;
            if (6.0f < distance && distance < 15.0f) {
                approach_eased_us(&jointMatrix.a.z, v->unk_2F0.z + 2.5f, &v->z_speed, 0.8333334f, 0.8333334f, 1.1111112f);
                vec_sub_ab(&jointMatrix.b, &jointMatrix.a, &s->pos);
                walker_move_by(s, &jointMatrix.b);
                walker_turn_towards(s, ((FloranaCuboid *)((u8 *)cuboids_florana_us + (v->cuboid_index << 7)))->angles.z);
            }
            if (anim_frame_reached_us(s, 22.0f)) {
                v->z_speed = 0;
                if (s->cur_seq != 4) {
                    moby_anim_blend_us(s, 4, 5, 6);
                }
                moby_set_state(s, 7, -1);
            }
        }
        break;
    case 7:
        if (s->anim_flags & 2) {
            moby_set_state(s, 8, -1);
            if (s->cur_seq != 3) {
                moby_anim_blend_us(s, 3, 0, 3);
            }
        }
        break;
    case 8:
        if (!moby_group_count(v->moby_group, -1, 0) || s->state_time >= 0x169) {
            moby_set_state(s, 9, -1);
            if (s->cur_seq != 5) {
                moby_anim_blend_us(s, 5, 0, 3);
            }
        }
        break;
    case 9:
        if (s->prev_seq == 5) {
            f32 distance = moby_anim_frame_number(s);
            f32 t;
            Vec_34CB58 *pp = &s->pos;
            jointMatrix.a = *pp;
            if (0.0f < distance && distance < 5.0f) {
                f32 *pz = &jointMatrix.a.z;
                t = raycast_down_height_us(pp, 0, 0.5f, 0);
                approach_eased_us(pz, t, &v->z_speed, 0.125f, 0.25f, 0.5f);
                vec_sub_ab(&jointMatrix.b, &jointMatrix.a, &s->pos);
                walker_move_by(s, &jointMatrix.b);
            }
            if (s->anim_flags & 2) {
                moby_set_state(s, 0xD, -1);
                if (s->cur_seq != 8) {
                    moby_anim_blend_us(s, 8, 0, 10);
                }
            }
        }
        break;
    case 10:
        if (s->prev_seq == 10) {
            f32 dist = moby_anim_frame_number(s);
            jointMatrix.a = s->pos;
            if (5.0f < dist && dist < 14.0f) {
                jointMatrix.b = ((struct FloranaThrowerMoby *)hero_us.body_moby)->unk_D0;
                vec_set_length_us(&jointMatrix.b, &jointMatrix.b, 0.19444445f);
                vec_add_ba(&jointMatrix.a, &jointMatrix.a, &jointMatrix.b);
                vec_set_length_us(&jointMatrix.c, &((struct FloranaThrowerMoby *)hero_us.body_moby)->unk_C0, 0.13888889f);
                vec_add_ba(&jointMatrix.a, &jointMatrix.a, &jointMatrix.c);
                vec_sub_ba(&jointMatrix.d, &jointMatrix.a, &s->pos);
                walker_move_by(s, &jointMatrix.d);
            }
            if (anim_frame_reached_us(s, 16.0f)) {
                if (s->cur_seq != 9) {
                    moby_anim_blend_us(s, 9, 0, 10);
                }
                moby_set_state(s, 0xE, -1);
            }
        }
        break;
    case 11:
        if (s->prev_seq == 11) {
            f32 dist = moby_anim_frame_number(s);
            jointMatrix.a = s->pos;
            if (5.0f < dist && dist < 14.0f) {
                jointMatrix.b = ((struct FloranaThrowerMoby *)hero_us.body_moby)->unk_D0;
                vec_set_length_us(&jointMatrix.b, &jointMatrix.b, -0.16666667f);
                vec_add_ba(&jointMatrix.a, &jointMatrix.a, &jointMatrix.b);
                vec_set_length_us(&jointMatrix.c, &((struct FloranaThrowerMoby *)hero_us.body_moby)->unk_C0, 0.13888889f);
                vec_add_ba(&jointMatrix.a, &jointMatrix.a, &jointMatrix.c);
                vec_sub_ba(&jointMatrix.d, &jointMatrix.a, &s->pos);
                walker_move_by(s, &jointMatrix.d);
            }
            if (anim_frame_reached_us(s, 15.0f)) {
                if (s->cur_seq != 9) {
                    moby_anim_blend_us(s, 9, 0, 10);
                }
                moby_set_state(s, 0xE, -1);
            }
        }
        break;
    case 12:
        if (s->prev_seq == 11) {
            f32 dist = moby_anim_frame_number(s);
            jointMatrix.a = s->pos;
            if (5.0f < dist && dist < 14.0f) {
                jointMatrix.b = ((struct FloranaThrowerMoby *)hero_us.body_moby)->unk_D0;
                vec_set_length_us(&jointMatrix.b, &jointMatrix.b, -0.16666667f);
                vec_add_ba(&jointMatrix.a, &jointMatrix.a, &jointMatrix.b);
                vec_set_length_us(&jointMatrix.c, &((struct FloranaThrowerMoby *)hero_us.body_moby)->unk_C0, 0.13888889f);
                vec_add_ba(&jointMatrix.a, &jointMatrix.a, &jointMatrix.c);
                vec_sub_ba(&jointMatrix.d, &jointMatrix.a, &s->pos);
                walker_move_by(s, &jointMatrix.d);
                walker_turn_towards(s, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y));
            }
            if (anim_frame_reached_us(s, 15.0f)) {
                if (s->cur_seq != 9) {
                    moby_anim_blend_us(s, 9, 0, 10);
                }
                moby_set_state(s, 0xE, -1);
            }
        }
        break;
    case 20:
        if (moby_state_entered(s)) {
            v->unk_2F0 = s->pos;
        }
        if (s->prev_seq == 2) {
            f32 distance = moby_anim_frame_number(s);
            jointMatrix.a = s->pos;
            if (6.0f < distance && distance < 15.0f) {
                approach_eased_us(&jointMatrix.a.z, v->unk_2F0.z + 2.5f, &v->z_speed, 0.8333334f, 0.8333334f, 1.1111112f);
                vec_sub_ab(&jointMatrix.b, &jointMatrix.a, &s->pos);
                walker_move_by(s, &jointMatrix.b);
            }
            if (anim_frame_reached_us(s, 15.0f)) {
                v->z_speed = 0;
                if (s->cur_seq != 5) {
                    moby_anim_blend_us(s, 5, 0, 0);
                }
                moby_set_state(s, 9, -1);
            }
        }
        break;
    case 13:
        if (moby_state_entered(s)) {
            v->unk_120 = 0;
            qzero(&v->unk_110);
            walker_set_params(s, 0.004444444552f, 0.1000000089f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        walker_step_facing_point(s, &v->unk_220);
        if (vec_distance_xy_us(&s->pos, &v->unk_220) < 4.0f) {
            if (angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y)) < DEG_TO_RAD(10.0f)) {
                moby_set_state(s, 0xF, -1);
                if (s->cur_seq != 0xE) {
                    moby_anim_blend_us(s, 0xE, 3, 6);
                }
            }
        }
        if (fabs_asm((f32)v->last_health - v->health) > 6.0f && v->phase != 0) {
            if (angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y)) < DEG_TO_RAD(25.0f)) {
                moby_set_state(s, 0x11, -1);
                if (s->cur_seq != 0x10) {
                    moby_anim_blend_us(s, 0x10, 0, 6);
                }
            }
        }
        if (v->phase == 2) {
            if (vec_distance_xy_us(&s->pos, &v->unk_220) < 13.0f) {
                if (angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y)) < DEG_TO_RAD(25.0f)) {
                    moby_set_state(s, 0x11, -1);
                    if (s->cur_seq != 0x10) {
                        moby_anim_blend_us(s, 0x10, 0, 6);
                    }
                }
            }
        }
        break;
    case 14:
        if (moby_state_entered(s)) {
            qzero(&v->unk_110);
            v->unk_120 = 0;
            v->last_health = (s32)v->health;
            walker_set_params(s, 0.002222222276f, 0.05000000447f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (4.25f <= vec_distance_xy_us(&s->pos, &v->unk_220)) {
            walker_step_facing_point(s, &v->unk_220);
        } else {
            walker_turn_towards(s, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y));
        }
        if (vec_distance_xy_us(&s->pos, &v->unk_220) < 4.25f) {
            if (angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y)) < DEG_TO_RAD(10.0f)) {
                moby_set_state(s, 0xF, -1);
                if (s->cur_seq != 0xE) {
                    moby_anim_blend_us(s, 0xE, 3, 6);
                }
            }
        }
        if (8.0f < vec_distance_xy_us(&s->pos, &v->unk_220)) {
            moby_set_state(s, 0xD, -1);
            if (s->cur_seq != 8) {
                moby_anim_blend_us(s, 8, 0, 10);
            }
        }
        if (3.0f < fabs_asm((f32)v->last_health - v->health)) {
            moby_set_state(s, 0xD, -1);
            if (s->cur_seq != 8) {
                moby_anim_blend_us(s, 8, 0, 6);
            }
        }
        if (s->prev_state >= 0xA && s->prev_state <= 0xC) {
            if (v->phase == 2) {
                if (hero_us.state != 0x13 || 4.5f < vec_distance_xy_us(&s->pos, &v->unk_220) ||
                    angle_between_us(((struct FloranaThrowerMoby *)hero_us.body_moby)->angle, fast_atan2_us(s->pos.x - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.x, s->pos.y - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.y)) < DEG_TO_RAD(25.0f)) {
                    moby_set_state(s, 0x11, -1);
                    if (s->cur_seq != 0x10) {
                        moby_anim_blend_us(s, 0x10, 0, 6);
                    }
                }
            }
        }
        if (v->phase != 0) {
            if (hero_us.state == 0x13) {
                if (vec_distance_xy_us(&s->pos, &v->unk_220) < 4.5f) {
                    if (angle_between_us(((struct FloranaThrowerMoby *)hero_us.body_moby)->angle, fast_atan2_us(s->pos.x - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.x, s->pos.y - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.y)) < DEG_TO_RAD(25.0f)) {
                        DropAheadCheckView *e = &D_L02_002F3D90[hero_us.attack_record];
                        if (e->unk_04 == 0 && s->prev_state != 0xB) {
                            if (s->cur_seq != 0xB) {
                                moby_anim_blend_us(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xB, -1);
                        } else if (e->unk_04 == 1 && hero_us.anim_frame < 13.0f) {
                            if (s->cur_seq != 0xA) {
                                moby_anim_blend_us(s, 0xA, 4, 3);
                            }
                            moby_set_state(s, 0xA, -1);
                        } else if (e->unk_04 == 2 && hero_us.anim_frame < 8.0f) {
                            if (s->cur_seq != 0xB) {
                                moby_anim_blend_us(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xC, -1);
                        }
                    }
                }
            }
            if ((hero_us.state == 0x14 && vec_distance_xy_us(&s->pos, &v->unk_220) < 4.5f) || hero_us.state == 0x15) {
                if (angle_between_us(((struct FloranaThrowerMoby *)hero_us.body_moby)->angle, fast_atan2_us(s->pos.x - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.x, s->pos.y - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.y)) < DEG_TO_RAD(25.0f)) {
                    if (hero_us.state_timer >= 11) {
                        if (hero_us.state_timer < 30) {
                            if (s->cur_seq != 0xB) {
                                moby_anim_blend_us(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xB, -1);
                        }
                    }
                }
            }
        }
        break;
    case 15: {
        f32 dist;
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.05000000447f, 0.05000000447f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        dist = moby_anim_frame_number(s);
        if (18.0f < dist && dist < 40.0f) {
            jointMatrix.a = s->unk_C0;
            vec_set_length_us(&jointMatrix.a, &jointMatrix.a, 3.0f);
            vec_add_ab(&jointMatrix.a, &jointMatrix.a, &s->pos);
            walker_step_facing_point(s, &jointMatrix.a);
        }
        if ((21.0f < dist && dist < 28.0f) || (42.0f < dist && dist < 50.0f)) {
            moby_joint_matrix_us(s, 0, &jointMatrix);
            ball_damage_pushed(s, jointMatrix.d.radius, 0.5f, 1, (f32)v->damage, 2.5f, 0, 1, 0);
            f = jointMatrix.a;
            vec_add_ab(&e, &f, &jointMatrix.d);
            ball_damage_pushed(s, e.radius, 0.5f, 1, (f32)v->damage, 2.5f, 0, 1, 0);
        }
        if (v->phase != 0) {
            if (hero_us.state == 0x13 && (dist < 20.0f || s->prev_seq != 0xE) &&
                vec_distance_xy_us(&s->pos, &hero_us.pos) < 4.5f &&
                angle_between_us(((struct FloranaThrowerMoby *)hero_us.body_moby)->angle, fast_atan2_us(s->pos.x - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.x, s->pos.y - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.y)) < DEG_TO_RAD(25.0f)) {
                DropAheadCheckView *en = &D_L02_002F3D90[hero_us.attack_record];
                if (en->unk_04 != 1 && en->unk_04 != 2) {
                    if (s->cur_seq != 0xB) {
                        moby_anim_blend_us(s, 0xB, 5, 2);
                    }
                    moby_set_state(s, 0xB, -1);
                }
            } else if ((dist < 20.0f || s->prev_seq != 0xE) &&
                       ((hero_us.state == 0x14 && vec_distance_xy_us(&s->pos, &v->unk_220) < 4.5f) || hero_us.state == 0x15)) {
                if (angle_between_us(((struct FloranaThrowerMoby *)hero_us.body_moby)->angle, fast_atan2_us(s->pos.x - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.x, s->pos.y - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.y)) < DEG_TO_RAD(25.0f)) {
                    if (hero_us.state_timer >= 11) {
                        if (hero_us.state_timer < 30) {
                            if (s->cur_seq != 0xB) {
                                moby_anim_blend_us(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xB, -1);
                        }
                    }
                }
            }
        }
        if (anim_frame_reached_us(s, 50.0f)) {
            s32 r;
            if (s->cur_seq != 9) {
                moby_anim_blend_us(s, 9, 0, 10);
            }
            moby_set_state(s, 0xE, -1);
            if ((struct FloranaThrowerMoby *)hero_us.attacker == s || rand_below_us(3) == 0) {
                moby_set_state(s, 0x15, -1);
                if (s->cur_seq != 0xD) {
                    moby_anim_blend_us(s, 0xD, 0, 10);
                }
            }
            if ((struct FloranaThrowerMoby *)hero_us.attacker == s) {
                r = rand_below_us(6);
                if (sound_stream_state_us.channels[1].handle == 0 && sound_stream_state_us.voice_request == -1 && sound_stream_state_us.channels[2].handle == 0) {
                    /* BUG: both branches do the same. */
                    if (r == 0) {
                        v->unk_A3C = 1;
                    } else {
                        v->unk_A3C = 1;
                    }
                }
            }
        }
        break;
    }
    case 16: {
        f32 dist;
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.05833333731f, 0.05833333731f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        dist = moby_anim_frame_number(s);
        if (18.0f < dist && dist < 28.0f) {
            jointMatrix.a = s->unk_C0;
            vec_set_length_us(&jointMatrix.a, &jointMatrix.a, 3.0f);
            vec_add_ab(&jointMatrix.a, &jointMatrix.a, &s->pos);
            walker_step_facing_point(s, &jointMatrix.a);
        }
        if (21.0f < dist && dist < 28.0f) {
            moby_joint_matrix_us(s, 0, &jointMatrix);
            ball_damage_pushed(s, jointMatrix.d.radius, 0.5f, 1, (f32)v->damage, 2.0f, 0, 1, 0);
            f = jointMatrix.a;
            vec_add_ab(&e, &f, &jointMatrix.d);
            ball_damage_pushed(s, e.radius, 0.5f, 1, (f32)v->damage, 2.0f, 0, 1, 0);
        }
        if (s->anim_flags & 2) {
            if (s->cur_seq != 9) {
                moby_anim_blend_us(s, 9, 0, 10);
            }
            moby_set_state(s, 0xE, -1);
            if ((struct FloranaThrowerMoby *)hero_us.attacker == s || rand_below_us(3) == 0) {
                moby_set_state(s, 0x15, -1);
                if (s->cur_seq != 0xD) {
                    moby_anim_blend_us(s, 0xD, 0, 10);
                }
            }
        }
        break;
    }
    case 21:
        if (s->anim_flags & 2) {
            moby_set_state(s, 0xE, -1);
            if (s->cur_seq != 9) {
                moby_anim_blend_us(s, 9, 0, 10);
            }
        }
        if (v->phase != 0) {
            if (hero_us.state == 0x13) {
                if (vec_distance_xy_us(&s->pos, &v->unk_220) < 4.5f) {
                    if (angle_between_us(((struct FloranaThrowerMoby *)hero_us.body_moby)->angle, fast_atan2_us(s->pos.x - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.x, s->pos.y - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.y)) < DEG_TO_RAD(25.0f)) {
                        DropAheadCheckView *e = &D_L02_002F3D90[hero_us.attack_record];
                        if (e->unk_04 == 0 && s->prev_state != 0xB) {
                            if (s->cur_seq != 0xB) {
                                moby_anim_blend_us(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xB, -1);
                        } else if (e->unk_04 == 1 && hero_us.anim_frame < 13.0f) {
                            if (s->cur_seq != 0xA) {
                                moby_anim_blend_us(s, 0xA, 4, 3);
                            }
                            moby_set_state(s, 0xA, -1);
                        } else if (e->unk_04 == 2 && hero_us.anim_frame < 8.0f) {
                            if (s->cur_seq != 0xB) {
                                moby_anim_blend_us(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xC, -1);
                        }
                    }
                }
            }
            if ((hero_us.state == 0x14 && vec_distance_xy_us(&s->pos, &v->unk_220) < 4.5f) || hero_us.state == 0x15) {
                if (angle_between_us(((struct FloranaThrowerMoby *)hero_us.body_moby)->angle, fast_atan2_us(s->pos.x - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.x, s->pos.y - ((struct FloranaThrowerMoby *)hero_us.body_moby)->pos.y)) < DEG_TO_RAD(25.0f)) {
                    if (hero_us.state_timer >= 11) {
                        if (hero_us.state_timer < 30) {
                            if (s->cur_seq != 0xB) {
                                moby_anim_blend_us(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xB, -1);
                        }
                    }
                }
            }
        }
        break;
    case 17:
        if (anim_frame_reached_us(s, 16.0f)) {
            if (s->prev_seq == 0x10) {
                ThrowerProjectileVars *ch = (ThrowerProjectileVars *)v->projectile->pv;
                s->class_byte = 1;
                v->projectile->state = 0;
                moby_joint_matrix_us(s, 0, &jointMatrix);
                ch->unk_14 = 0.06f;
                if (vec_distance_xy_us(&s->pos, &v->unk_220) < 6.0f) {
                    ch->unk_14 = 0.32f;
                }
                ch->unk_00 = jointMatrix.a;
                ch->unk_30 = v->unk_220;
                ch->unk_20 = v->target_moby;
                vec_set_length_us(ch, ch, -1.0f);
                vec_set_length_us(ch, ch, 0.5833333731f);
                v->projectile->mode_flags &= 0xFFFD;
                v->projectile->mode_flags &= 0xFFFB;
            }
        }
        if (anim_frame_reached_us(s, 23.0f)) {
            if (s->cur_seq != 0x11) {
                moby_anim_blend_us(s, 0x11, 0, 10);
            }
            moby_set_state(s, 0x12, -1);
        }
        if (moby_state_entered(s)) {
            if (sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 0x1B58) {
                dead = 1;
            } else {
                dead = 2;
            }
        }
        if (sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 0x1B58) {
            break;
        }
        break;
    case 18:
        if (s->class_byte == 0) {
            moby_set_state(s, 0x13, -1);
            if (s->cur_seq != 0x12) {
                moby_anim_blend_us(s, 0x12, 0, 2);
            }
            v->projectile->mode_flags |= 2;
        }
        break;
    case 19:
        thrower_projectile_trail_record(v->projectile);
        draw_callback2_add(thrower_projectile_trail_draw, v->projectile);
        moby_attach_to_joint(s, (s32)v->projectile, 0, 0);
        if (s->anim_flags & 2) {
            moby_set_state(s, 0xE, -1);
            if (s->cur_seq != 9) {
                moby_anim_blend_us(s, 9, 0, 8);
            }
            florana_thrower_projectile_trail_clear(v->projectile);
        }
        break;
    }
    florana_thrower_post_update((u8 *)s);
}
/* localdecomp:end func_L02_0034BB78 */
