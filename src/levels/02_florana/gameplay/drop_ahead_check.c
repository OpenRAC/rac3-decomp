#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/gameplay/drop_ahead_check.h"
#include "vu0.h"

/* localdecomp:start func_L02_0034C9F0 */
typedef struct { vu0_v4 a; vu0_v4 b; } GroundProbeSegment;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 raycast_down_height_front(void *, s32, f32, void *);
extern s32 collision_hit_material(void);

/* Looks for a drop just ahead of the moby: returns 0 when the ground 1 unit along its yaw is not
   lower than it by more than the pvar limit at +0x7C. Otherwise returns 1 if there is ground to
   land on 3.5 units ahead (storing its height at +0xA18), and 2 if there is not. */
s32 drop_ahead_check(u8 *moby) {
    u8 *pvars;
    vu0_v4 probe, ahead;
    GroundProbeSegment ground_segment;
    f32 ground_z;

    probe = *(vu0_v4 *)(moby + 0x10);
    pvars = *(u8 **)(moby + 0x68);
    ahead.x = fast_cos(*(f32 *)(moby + 0xF8));
    ahead.y = fast_sin(*(f32 *)(moby + 0xF8));
    ahead.z = 0.0f;
    vec_add_ab(&probe, &probe, &ahead);
    ground_z = raycast_down_height_front(&probe, 0x20, 2.0f, 0);
    if (!(ground_z < *(f32 *)(moby + 0x18))) return 0;
    if (!(*(f32 *)(pvars + 0x7C) < __builtin_fabsf(ground_z - *(f32 *)(moby + 0x18)))) return 0;
    ahead.x = fast_cos(*(f32 *)(moby + 0xF8)) * 3.5f;
    ahead.y = fast_sin(*(f32 *)(moby + 0xF8)) * 3.5f;
    ahead.z = 0.0f;
    vec_add_ab(&probe, moby + 0x10, &ahead);
    ground_z = raycast_down_height_front(&probe, 0, 1.0f, 0);
    if (*(f32 *)(moby + 0x18) - 5.0f < ground_z) {
        ground_segment.a = probe;
        ground_segment.b = probe;
        ground_segment.b.z = ground_z - 2.0f;
        if (collision_hit_material() != 0) goto hit;
    }
    return 2;
hit:
    *(f32 *)(pvars + 0xA18) = ground_z;
    return 1;
}
/* localdecomp:end func_L02_0034C9F0 */

/* localdecomp:start func_L02_0034CB58 */
typedef struct Vec_34CB58 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_34CB58;

typedef struct FloranaThrowerMoby FloranaThrowerMoby;

struct FloranaThrowerMoby {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ Vec_34CB58 pos;
    /* 0x020 */ u8 state;
    /* 0x021 */ u8 pad21[3];
    /* 0x024 */ u8 *moby_class;
    /* 0x028 */ u8 pad28[0x34 - 0x28];
    /* 0x034 */ u16 mode_flags;
    /* 0x036 */ u8 pad36[0x42 - 0x36];
    /* 0x042 */ u8 sequence;
    /* 0x043 */ u8 target_sequence;
    /* 0x044 */ u8 pad44[4];
    /* 0x048 */ f32 f048;
    /* 0x04C */ u8 pad4C[0x60 - 0x4C];
    /* 0x060 */ u8 b060;
    /* 0x061 */ u8 pad61[0x68 - 0x61];
    /* 0x068 */ u8 *pv;
    /* 0x06C */ u8 pad6C[0x94 - 0x6C];
    /* 0x094 */ u8 previous_state;
    /* 0x095 */ u8 sub_state;
    /* 0x096 */ u16 state_frames;
    /* 0x098 */ s32 collision;
    /* 0x09C */ u8 pad9C[0xB0 - 0x9C];
    /* 0x0B0 */ u8 bB0;
    /* 0x0B1 */ u8 padB1;
    /* 0x0B2 */ u16 hB2;
    /* 0x0B4 */ u8 padB4[0xBC - 0xB4];
    /* 0x0BC */ u8 bBC;
    /* 0x0BD */ u8 padBD[3];
    /* 0x0C0 */ Vec_34CB58 axis_forward;
    /* 0x0D0 */ Vec_34CB58 vD0;
    /* 0x0E0 */ u8 padE0[0xF8 - 0xE0];
    /* 0x0F8 */ f32 yaw;
};

typedef struct FloranaThrowerVars {
    u8 pad0[0x30];
    /* 0x030 */ f32 health;
    /* 0x034 */ s16 max_health;
    u8 pad36[0xE];
    /* 0x044 */ u8 attack_damage;
    u8 pad45[0x5F];
    /* 0x0A4 */ f32 f0A4;
    u8 padA8[0x68];
    /* 0x110 */ Vec_34CB58 v110;
    /* 0x120 */ s32 i120;
    u8 pad124[0x3C];
    /* 0x160 */ u8 x160[0xC0];
    /* 0x220 */ Vec_34CB58 target_pos;
    /* 0x230 */ s32 i230;
    /* 0x234 */ s16 h234;
    u8 pad236[0x6E];
    /* 0x2A4 */ f32 f2A4;
    /* 0x2A8 */ f32 f2A8;
    u8 pad2AC[0x20];
    /* 0x2CC */ f32 f2CC;
    /* 0x2D0 */ s32 attack_timer;
    u8 pad2D4[0x2];
    /* 0x2D6 */ s16 h2D6;
    /* 0x2D8 */ s32 i2D8;
    u8 pad2DC[0xC];
    /* 0x2E8 */ s32 i2E8;
    /* 0x2EC */ FloranaThrowerMoby* projectile;
    /* 0x2F0 */ Vec_34CB58 jump_start_pos;
    /* 0x300 */ Vec_34CB58 v300;
    u8 pad310[0x60C];
    /* 0x91C */ s32 i91C;
    /* 0x920 */ s32 phase;
    u8 pad924[0x4];
    /* 0x928 */ s32 last_health;
    /* 0x92C */ s32 i92C;
    u8 pad930[0x4];
    /* 0x934 */ s32 i934;
    u8 pad938[0x4];
    /* 0x93C */ s32 intro_cuboid;
    /* 0x940 */ u8 x940[0x68];
    /* 0x9A8 */ f32 f9A8;
    u8 pad9AC[0x14];
    /* 0x9C0 */ Vec_34CB58 v9C0;
    u8 pad9D0[0x4];
    /* 0x9D4 */ s32 i9D4;
    /* 0x9D8 */ s32 i9D8;
    u8 pad9DC[0x60];
    /* 0xA3C */ s32 iA3C;
} FloranaThrowerVars;

typedef struct FloranaThrowerHero {
    /* 0x0000 */ u8 pad0[0x80];
    /* 0x0080 */ Vec_34CB58 position;
    /* 0x0090 */ u8 pad90[0xE0 - 0x90];
    /* 0x00E0 */ f32 fE0;
    /* 0x00E4 */ f32 fE4;
    /* 0x00E8 */ u8 padE8[0x1B8 - 0xE8];
    /* 0x01B8 */ s32 state_timer;
    /* 0x01BC */ u8 pad1BC[0x1DC - 0x1BC];
    /* 0x01DC */ s16 h1DC;
    /* 0x01DE */ u8 pad1DE[0xBDC - 0x1DE];
    /* 0x0BDC */ s16 hBDC;
    /* 0x0BDE */ u8 padBDE[0xC18 - 0xBDE];
    /* 0x0C18 */ f32 fC18;
    /* 0x0C1C */ u8 padC1C[0x1228 - 0xC1C];
    /* 0x1228 */ s32 held;
    /* 0x122C */ u8 pad122C[0x25C0 - 0x122C];
    /* 0x25C0 */ FloranaThrowerMoby *moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 pad25C8[0x2808 - 0x25C8];
    /* 0x2808 */ FloranaThrowerMoby *m2808;
    /* 0x280C */ u8 pad280C[0x2824 - 0x280C];
    /* 0x2824 */ f32 pickup;
    /* 0x2828 */ u8 pad2828[0x2850 - 0x2828];
    /* 0x2850 */ s32 health;
} FloranaThrowerHero;

typedef struct Ent_34CB58 {
    u8 pad0[4];
    s32 i4;
    u8 pad8[0x2C - 8];
} Ent_34CB58;

typedef struct FloranaCuboid {
    u8 pad0[0x30];
    Vec_34CB58 v30;
    u8 pad40[0x30];
    Vec_34CB58 v70;
} FloranaCuboid;

typedef struct ThrowerProjectileVars {
    Vec_34CB58 v00;
    u8 pad10[4];
    f32 f14;
    u8 pad18[8];
    s32 i20;
    u8 pad24[0x30 - 0x24];
    Vec_34CB58 v30;
} ThrowerProjectileVars;

typedef struct Cell_34CB58 {
    u8 pad0[0x144];
    FloranaThrowerMoby *m144;
    FloranaThrowerMoby *m148;
} Cell_34CB58;

typedef struct SoundStreamState {
    u8 pad0[0x24];
    s32 i24;
    u8 pad28[0x6C - 0x28];
    s32 i6C;
    u8 pad70[6];
    s16 h76;
    u8 pad78[0x94 - 0x78];
    s32 i94;
    s16 h98;
    u8 pad9A[4];
    s16 h9E;
} SoundStreamState;

extern FloranaThrowerHero hero;
extern u8 hero_position[];
extern Vec_34CB58 hero_pickup_point;
extern Ent_34CB58 D_002F3D10[];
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
extern SoundStreamState sound_stream_state;
extern s32 level_frame_count[];
extern s32 level_frame_count_m;
__asm__(".extern D_L02_001DE4C0_m, 16");
extern s32 level_frame_count_sda;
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
extern FloranaCuboid *cuboids;
extern u8 fog_red;
__asm__(".extern D_L02_001DE364, 16");
extern u8 fog_green;
__asm__(".extern D_L02_001DE365, 16");
extern u8 fog_blue;
__asm__(".extern D_L02_001DE366, 16");
extern u8 fog_blue_sda;
__asm__(".extern D_001DE366_sda, 1");
extern u8 popup_queue[];
extern u8 camera_transform_florana[];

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
extern s32 florana_thrower_pre_update(u8 *);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 vec_length(void *);
extern f32 vec_length_xy(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 raycast_down_height_front(void *, s32, f32, void *);
extern void moby_killed(s32, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern void walker_step_facing_point(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void florana_thrower_die(void *);
extern void florana_thrower_post_update(u8 *);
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
void florana_thrower_update(FloranaThrowerMoby *moby) {
    s32 dead;
    FloranaThrowerVars *pvars;
    Vec_34CB58 a;
    Vec_34CB58 b;
    u8 *p;
    u8 *global_flags;
    u8 r, g, bl;
    Vec_34CB58 c;
    Vec_34CB58 d;
    Vec_34CB58 e;
    Vec_34CB58 f;

    pvars = (FloranaThrowerVars *)moby->pv;
    if (florana_thrower_pre_update((u8 *)moby)) {
        moby_remove(pvars->projectile);
        pvars->projectile = 0;
        moby_remove(moby);
        return;
    }
    if (pvars->health <= 0.0f) {
        hero.h1DC = 2;
    }
    global_flags = popup_seen_bits;
    if ((*(s32 *)(global_flags + 0x6C) & 0x2000) && level_frame_count_sda < 5) {
        moby_remove(pvars->projectile);
        pvars->projectile = 0;
        moby_remove(moby);
        return;
    }
    if (hero.held == 9) {
        florana_thrower_held_item_frames++;
    } else {
        florana_thrower_held_item_frames_sda = 0;
    }
    if (moby->sub_state == 2 && florana_thrower_held_item_frames >= 0x5DD) {
        help_show(0x13D7, 0x104);
        florana_thrower_held_item_frames = 0;
    }
    switch (moby->sub_state) {
    case 0:
        if (moby_substate_entered(moby)) {
            pvars->h2D6 = (rand_int(0, 30) * 5 + 2) / 6;
        }
        if (pvars->f2CC == 0.0f) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->projectile->mode_flags |= 0x41;
            pvars->projectile->mode_flags &= 0xEFFF;
            pvars->projectile->collision = 0;
            moby_sounds_stop(pvars->projectile, 1);
            if (!(vec_distance_xy(&moby->pos, &hero.moby->pos) < 10.0f) && !point_in_shape_group(&hero.position, pvars->intro_cuboid)) {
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
        if (pvars->h234 == 1 && timer_tick_short(&pvars->h2D6)) {
            moby_set_state(moby, 0x11, 2);
            if (moby->target_sequence != 0x10) {
                moby_anim_blend(moby, 0x10, 0, 8);
            }
            break;
        }
        if (pvars->i2D8 != 0) {
            if (timer_tick_short(&pvars->h2D6)) {
                moby_set_state(moby, 4, 1);
                pvars->i2D8 = 0;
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
            hero.pickup = 2.125f;
            if (moby->hB2 & 1) {
                if (((moby_kill_counts[((s16)moby->hB2 >> 1) + (level_current_sda << 10)] >> 4) & 7) != 7) {
                    moby_kill_counts[((s16)moby->hB2 >> 1) + (level_current_sda << 10)] += 0x10;
                }
            } else {
                if ((moby_kill_counts[((s16)moby->hB2 >> 1) + (level_current_sda << 10)] & 7) != 7) {
                    moby_kill_counts[((s16)moby->hB2 >> 1) + (level_current_sda << 10)] += 1;
                }
            }
            progress_flag_set(moby->bB0);
            game_mode_current_splitters = 3;
            D_001D6690 = -2;
            game_mode_push(6, 2, 1, 3, 0);
            moby_remove(moby);
            return;
        }
        break;
    case 5:
        if (!game_mode_in_cutscene()) {
            FloranaCuboid *rec = (FloranaCuboid *)((u8 *)cuboids + (pvars->i934 << 7));
            r = fog_red;
            g = fog_green;
            bl = fog_blue;
            hero_teleport(&rec->v30, &rec->v70, 0, 1);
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
            if (moby->hB2 & 1) {
                if (((moby_kill_counts[((s16)moby->hB2 >> 1) + (level_current_sda << 10)] >> 4) & 7) != 7) {
                    moby_kill_counts[((s16)moby->hB2 >> 1) + (level_current_sda << 10)] += 0x10;
                }
            } else {
                if ((moby_kill_counts[((s16)moby->hB2 >> 1) + (level_current_sda << 10)] & 7) != 7) {
                    moby_kill_counts[((s16)moby->hB2 >> 1) + (level_current_sda << 10)] += 1;
                }
            }
            progress_flag_set(moby->bB0);
            moby_remove(moby);
            return;
        }
        break;
    case 1:
        if (pvars->h234 == 1) {
            moby_set_state(moby, 0xD, 2);
        } else if (pvars->attack_timer == 0) {
            moby_set_state(moby, 3, 0);
        }
        break;
    case 2:
        joint_layer_drive(moby, pvars->x940, 3, 0.0432f, 0.43200004f);
        approach_float(&screen_fade_level, 0.0f, 0.060000002f);
        if (florana_thrower_fight_death_base == florana_thrower_hero_deaths && hero.health <= 0) {
            florana_thrower_hero_deaths = florana_thrower_fight_death_base + 1;
        }
        if (pvars->iA3C != 0 && sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
            pvars->iA3C = 0;
        }
        if (((Cell_34CB58 *)camera_transform_florana)->m144 == 0) {
            ((Cell_34CB58 *)camera_transform_florana)->m144 = moby;
            ((Cell_34CB58 *)camera_transform_florana)->m148 = 0;
        }
        if (pvars->phase == 0) {
            if (pvars->health < (f32)pvars->max_health * 0.6666f) {
                if (moby->state != 15) {
                    if (moby->state != 16 && moby->state != 8 && moby->state != 5 && moby->state != 6 && moby->state != 9 && moby->state != 7) {
                        pvars->phase = 1;
                        moby_set_state(moby, 5, -1);
                        if (moby->target_sequence != 8) {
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
                        if (moby->target_sequence != 8) {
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
        if (pvars->h234 == 1) {
            u8 *fl2 = popup_seen_bits;
            if (!(*(s32 *)(fl2 + 0x6C) & 0x1000) && popup_queue_push(popup_queue, 0x6C)) {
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
                FloranaCuboid *rec = (FloranaCuboid *)((u8 *)cuboids + (pvars->i934 << 7));
                hero_teleport(&rec->v30, &rec->v70, 0, 1);
            }
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= *(u16 *)(moby->moby_class + 0x44) & 0x1000;
            moby->collision = *(s32 *)(moby->moby_class + 0x10);
            D_001426E6[0] = 1;
            objectives_refresh_all();
            moby_set_state(moby, 0x11, 2);
            if (moby->target_sequence != 0x10) {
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
                FloranaCuboid *rec = (FloranaCuboid *)((u8 *)cuboids + (pvars->i934 << 7));
                hero_teleport(&rec->v30, &rec->v70, 0, 1);
            }
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= *(u16 *)(moby->moby_class + 0x44) & 0x1000;
            moby->collision = *(s32 *)(moby->moby_class + 0x10);
            D_001426E6[0] = 1;
            objectives_refresh_all();
            moby_set_state(moby, 0x11, 2);
            if (moby->target_sequence != 0x10) {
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
            if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
                dead = 1;
            } else {
                dead = 2;
            }
        }
        if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
            pvars->iA3C = 0;
        }
        flags = enemy_knockback_update(moby, pvars->x160);
        h = raycast_down_height_front(&moby->pos, 2, 0.5f, 0);
        if (moby->pos.z != h) {
            moby->pos.z = moby->pos.z - 0.19600002f;
            if (moby->pos.z < h) {
                moby->pos.z = h;
            }
        }
        if (pvars->health <= 0.0f) {
            hero.pickup = 50.0f;
        }
        if (pvars->health <= 0.0f && (moby->b060 & 2) && hero.health > 0 && hero.state != 0x6A && hero.state != 0x7D && hero.state != 0x7E) {
            if (popup_queue_push(popup_queue, 0x6D)) {
                popup_queue_push(popup_queue, 0x6E);
                popup_queue_show_next(popup_queue);
                moby_killed((s32)moby, 0, 3);
                moby_set_state(moby, 3, 4);
                moby->f048 = 0.0f;
            }
            florana_thrower_die(moby);
            return;
        }
        if (flags & 2) {
            if (0.0f < pvars->health) {
                moby_set_state(moby, 0x11, 2);
                if (moby->target_sequence != 0x10) {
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
                    a = moby->axis_forward;
                    vec_set_length(&a, &a, 3.0f);
                    vec_add_ab(&a, &a, &moby->pos);
                    walker_step_facing_point(moby, &a);
                }
            }
        }
        if (moby->b060 & 2) {
            moby->pos = pvars->v300;
        }
        break;
    case 3: {
        f32 k1 = 0.02f;
        f32 k2 = 0.3f;
        f32 ang, pit;
        u8 *hp;
        s32 on = 0;
        if (moby->target_sequence == 12) {
            on = 1;
            hp = hero_position;
            if (vec_distance_xy(&moby->pos, hp) < 8.0f) {
                FloranaThrowerHero *hr = (FloranaThrowerHero *)(hp - 0x80);
                ang = angle_between(moby->yaw, fast_atan2(hr->fE0 - moby->pos.x, hr->fE4 - moby->pos.y));
                if (ang < 1.5707964f) {
                    if (0.01f < vec_length(hp + 0x90)) {
                        pvars->i9D4 = 100;
                    } else {
                        timer_tick(&pvars->i9D4);
                    }
                } else if (pvars->i9D4 != 0) {
                    pvars->i9D4 = 0;
                    pvars->v9C0 = hero_pickup_point;
                }
            } else if (pvars->i9D4 != 0) {
                pvars->i9D4 = 0;
                pvars->v9C0 = hero_pickup_point;
            }
            if (timer_tick(&pvars->i9D8)) {
                pvars->i9D8 = (s32)((rand_range(90.0f, 120.0f) * 5.0f + 2.0f) / 6.0f);
                ang = angle_add(moby->yaw, rand_range(-90.0f, 90.0f) * 0.017453292f);
                pit = rand_range(0.0f, 30.0f) * 0.017453292f;
                dir_from_angles(&pvars->v9C0, 6.0f, ang, pit);
                vec_add_ab(&pvars->v9C0, &pvars->v9C0, &moby->pos);
            }
            if (pvars->i9D4 != 0) {
                k1 = 0.04f;
                k2 = 0.3f;
                a = hero_pickup_point;
            } else {
                a = pvars->v9C0;
            }
        }
        if (on) {
            b = moby->pos;
            b.z += 2.0f;
            vec_sub_ab(&c, &a, &b);
            ang = angle_sub(fast_atan2(c.x, c.y), moby->yaw);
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
            pvars->f2A4 = pit;
            pvars->f2A8 = ang * 0.6f;
            pvars->f9A8 = ang * 0.4f;
            joint_layer_drive(moby, pvars->x940, 3, k1 * 1.44f, k2 * 1.44f);
        }
        break;
    }
    case 5: {
        FloranaCuboid *rec;
        if (moby_state_entered(moby)) {
            pvars->f0A4 = 0.1f;
            walker_set_params(moby, 0.0064000003f, 0.12000000476837158f, 0.010053097f, 0.25132743f);
        }
        rec = (FloranaCuboid *)((u8 *)cuboids + (pvars->i91C << 7));
        walker_step_facing_point(moby, &rec->v30);
        if (vec_distance_xy(&moby->pos, &rec->v30) <= pvars->f0A4) {
            pvars->f0A4 = 0.5f;
            florana_thrower_group_show(moby, pvars->phase);
            moby_set_state(moby, 6, -1);
            if (moby->target_sequence != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
            walker_set_params(moby, 0.0064000003f, 0.12000000476837158f, 0.030997047f, 0.94945914f);
        }
        break;
    }
    case 6:
        if (moby_state_entered(moby)) {
            pvars->jump_start_pos = moby->pos;
        }
        if (moby->sequence == 2) {
            f32 d = moby_anim_frame_number(moby);
            a = moby->pos;
            if (6.0f < d && d < 15.0f) {
                approach_eased(&a.z, pvars->jump_start_pos.z + 2.5f, &pvars->i2E8, 0.8333334f, 0.8333334f, 1.1111112f);
                vec_sub_ab(&b, &a, &moby->pos);
                walker_move_by(moby, &b);
                walker_turn_towards(moby, ((FloranaCuboid *)((u8 *)cuboids + (pvars->i91C << 7)))->v70.z);
            }
            if (anim_frame_reached(moby, 22.0f)) {
                pvars->i2E8 = 0;
                if (moby->target_sequence != 4) {
                    moby_anim_blend(moby, 4, 5, 5);
                }
                moby_set_state(moby, 7, -1);
            }
        }
        break;
    case 7:
        if (moby->b060 & 2) {
            moby_set_state(moby, 8, -1);
            if (moby->target_sequence != 3) {
                moby_anim_blend(moby, 3, 0, 2);
            }
        }
        break;
    case 8:
        if (!moby_group_count(pvars->i92C, -1, 0) || moby->state_frames >= 0x12D) {
            moby_set_state(moby, 9, -1);
            if (moby->target_sequence != 5) {
                moby_anim_blend(moby, 5, 0, 2);
            }
        }
        break;
    case 9:
        if (moby->sequence == 5) {
            f32 d = moby_anim_frame_number(moby);
            f32 t;
            Vec_34CB58 *pp = &moby->pos;
            a = *pp;
            if (0.0f < d && d < 5.0f) {
                f32 *pz = &a.z;
                t = raycast_down_height_front(pp, 0, 0.5f, 0);
                approach_eased(pz, t, &pvars->i2E8, 0.125f, 0.25f, 0.5f);
                vec_sub_ab(&b, &a, &moby->pos);
                walker_move_by(moby, &b);
            }
            if (moby->b060 & 2) {
                moby_set_state(moby, 0xD, -1);
                if (moby->target_sequence != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
            }
        }
        break;
    case 10:
        if (moby->sequence == 10) {
            f32 dist = moby_anim_frame_number(moby);
            a = moby->pos;
            if (5.0f < dist && dist < 14.0f) {
                b = hero.moby->vD0;
                vec_set_length(&b, &b, 0.19444445f);
                vec_add_ba(&a, &a, &b);
                vec_set_length(&c, &hero.moby->axis_forward, 0.13888889f);
                vec_add_ba(&a, &a, &c);
                vec_sub_ba(&d, &a, &moby->pos);
                walker_move_by(moby, &d);
            }
            if (anim_frame_reached(moby, 16.0f)) {
                if (moby->target_sequence != 9) {
                    moby_anim_blend(moby, 9, 0, 8);
                }
                moby_set_state(moby, 0xE, -1);
            }
        }
        break;
    case 11:
        if (moby->sequence == 11) {
            f32 dist = moby_anim_frame_number(moby);
            a = moby->pos;
            if (5.0f < dist && dist < 14.0f) {
                b = hero.moby->vD0;
                vec_set_length(&b, &b, -0.16666667f);
                vec_add_ba(&a, &a, &b);
                vec_set_length(&c, &hero.moby->axis_forward, 0.13888889f);
                vec_add_ba(&a, &a, &c);
                vec_sub_ba(&d, &a, &moby->pos);
                walker_move_by(moby, &d);
            }
            if (anim_frame_reached(moby, 15.0f)) {
                if (moby->target_sequence != 9) {
                    moby_anim_blend(moby, 9, 0, 8);
                }
                moby_set_state(moby, 0xE, -1);
            }
        }
        break;
    case 12:
        if (moby->sequence == 11) {
            f32 dist = moby_anim_frame_number(moby);
            a = moby->pos;
            if (5.0f < dist && dist < 14.0f) {
                b = hero.moby->vD0;
                vec_set_length(&b, &b, -0.16666667f);
                vec_add_ba(&a, &a, &b);
                vec_set_length(&c, &hero.moby->axis_forward, 0.13888889f);
                vec_add_ba(&a, &a, &c);
                vec_sub_ba(&d, &a, &moby->pos);
                walker_move_by(moby, &d);
                walker_turn_towards(moby, fast_atan2(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y));
            }
            if (anim_frame_reached(moby, 15.0f)) {
                if (moby->target_sequence != 9) {
                    moby_anim_blend(moby, 9, 0, 8);
                }
                moby_set_state(moby, 0xE, -1);
            }
        }
        break;
    case 20:
        if (moby_state_entered(moby)) {
            pvars->jump_start_pos = moby->pos;
        }
        if (moby->sequence == 2) {
            f32 d = moby_anim_frame_number(moby);
            a = moby->pos;
            if (6.0f < d && d < 15.0f) {
                approach_eased(&a.z, pvars->jump_start_pos.z + 2.5f, &pvars->i2E8, 0.8333334f, 0.8333334f, 1.1111112f);
                vec_sub_ab(&b, &a, &moby->pos);
                walker_move_by(moby, &b);
            }
            if (anim_frame_reached(moby, 15.0f)) {
                pvars->i2E8 = 0;
                if (moby->target_sequence != 5) {
                    moby_anim_blend(moby, 5, 0, 0);
                }
                moby_set_state(moby, 9, -1);
            }
        }
        break;
    case 13:
        if (moby_state_entered(moby)) {
            pvars->i120 = 0;
            qzero(&pvars->v110);
            walker_set_params(moby, 0.0064000003f, 0.12000000476837158f, 0.010053097f, 0.25132743f);
        }
        walker_step_facing_point(moby, &pvars->target_pos);
        if (vec_distance_xy(&moby->pos, &pvars->target_pos) < 4.0f) {
            if (angle_between(moby->yaw, fast_atan2(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.17453292f) {
                moby_set_state(moby, 0xF, -1);
                if (moby->target_sequence != 0xE) {
                    moby_anim_blend(moby, 0xE, 3, 5);
                }
            }
        }
        if (fabs_asm((f32)pvars->last_health - pvars->health) > 6.0f && pvars->phase != 0) {
            if (angle_between(moby->yaw, fast_atan2(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.43633232f) {
                moby_set_state(moby, 0x11, -1);
                if (moby->target_sequence != 0x10) {
                    moby_anim_blend(moby, 0x10, 0, 5);
                }
            }
        }
        if (pvars->phase == 2) {
            if (vec_distance_xy(&moby->pos, &pvars->target_pos) < 13.0f) {
                if (angle_between(moby->yaw, fast_atan2(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.43633232f) {
                    moby_set_state(moby, 0x11, -1);
                    if (moby->target_sequence != 0x10) {
                        moby_anim_blend(moby, 0x10, 0, 5);
                    }
                }
            }
        }
        break;
    case 14:
        if (moby_state_entered(moby)) {
            qzero(&pvars->v110);
            pvars->i120 = 0;
            pvars->last_health = (s32)pvars->health;
            walker_set_params(moby, 0.0032000002f, 0.060000002f, 0.010053097f, 0.25132743f);
        }
        if (4.25f <= vec_distance_xy(&moby->pos, &pvars->target_pos)) {
            walker_step_facing_point(moby, &pvars->target_pos);
        } else {
            walker_turn_towards(moby, fast_atan2(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y));
        }
        if (vec_distance_xy(&moby->pos, &pvars->target_pos) < 4.25f) {
            if (angle_between(moby->yaw, fast_atan2(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.17453292f) {
                moby_set_state(moby, 0xF, -1);
                if (moby->target_sequence != 0xE) {
                    moby_anim_blend(moby, 0xE, 3, 5);
                }
            }
        }
        if (8.0f < vec_distance_xy(&moby->pos, &pvars->target_pos)) {
            moby_set_state(moby, 0xD, -1);
            if (moby->target_sequence != 8) {
                moby_anim_blend(moby, 8, 0, 8);
            }
        }
        if (3.0f < fabs_asm((f32)pvars->last_health - pvars->health)) {
            moby_set_state(moby, 0xD, -1);
            if (moby->target_sequence != 8) {
                moby_anim_blend(moby, 8, 0, 5);
            }
        }
        if (moby->previous_state >= 0xA && moby->previous_state <= 0xC) {
            if (pvars->phase == 2) {
                if (hero.state != 0x13 || 4.5f < vec_distance_xy(&moby->pos, &pvars->target_pos) ||
                    angle_between(hero.moby->yaw, fast_atan2(moby->pos.x - hero.moby->pos.x, moby->pos.y - hero.moby->pos.y)) < 0.43633232f) {
                    moby_set_state(moby, 0x11, -1);
                    if (moby->target_sequence != 0x10) {
                        moby_anim_blend(moby, 0x10, 0, 5);
                    }
                }
            }
        }
        if (pvars->phase != 0) {
            if (hero.state == 0x13) {
                if (vec_distance_xy(&moby->pos, &pvars->target_pos) < 4.5f) {
                    if (angle_between(hero.moby->yaw, fast_atan2(moby->pos.x - hero.moby->pos.x, moby->pos.y - hero.moby->pos.y)) < 0.43633232f) {
                        Ent_34CB58 *e = &D_002F3D10[hero.hBDC];
                        if (e->i4 == 0 && moby->previous_state != 0xB) {
                            if (moby->target_sequence != 0xB) {
                                moby_anim_blend(moby, 0xB, 4, 2);
                            }
                            moby_set_state(moby, 0xB, -1);
                        } else if (e->i4 == 1 && hero.fC18 < 13.0f) {
                            if (moby->target_sequence != 0xA) {
                                moby_anim_blend(moby, 0xA, 4, 2);
                            }
                            moby_set_state(moby, 0xA, -1);
                        } else if (e->i4 == 2 && hero.fC18 < 8.0f) {
                            if (moby->target_sequence != 0xB) {
                                moby_anim_blend(moby, 0xB, 4, 2);
                            }
                            moby_set_state(moby, 0xC, -1);
                        }
                    }
                }
            }
            if ((hero.state == 0x14 && vec_distance_xy(&moby->pos, &pvars->target_pos) < 4.5f) || hero.state == 0x15) {
                if (angle_between(hero.moby->yaw, fast_atan2(moby->pos.x - hero.moby->pos.x, moby->pos.y - hero.moby->pos.y)) < 0.43633232f) {
                    if (hero.state_timer >= 11) {
                        if (hero.state_timer < 30) {
                            if (moby->target_sequence != 0xB) {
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
            a = moby->axis_forward;
            vec_set_length(&a, &a, 3.0f);
            vec_add_ab(&a, &a, &moby->pos);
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
            if (hero.state == 0x13 && (dist < 20.0f || moby->sequence != 0xE) &&
                vec_distance_xy(&moby->pos, &hero.position) < 4.5f &&
                angle_between(hero.moby->yaw, fast_atan2(moby->pos.x - hero.moby->pos.x, moby->pos.y - hero.moby->pos.y)) < 0.43633232f) {
                Ent_34CB58 *en = &D_002F3D10[hero.hBDC];
                if (en->i4 != 1 && en->i4 != 2) {
                    if (moby->target_sequence != 0xB) {
                        moby_anim_blend(moby, 0xB, 5, 2);
                    }
                    moby_set_state(moby, 0xB, -1);
                }
            } else if ((dist < 20.0f || moby->sequence != 0xE) &&
                       ((hero.state == 0x14 && vec_distance_xy(&moby->pos, &pvars->target_pos) < 4.5f) || hero.state == 0x15)) {
                if (angle_between(hero.moby->yaw, fast_atan2(moby->pos.x - hero.moby->pos.x, moby->pos.y - hero.moby->pos.y)) < 0.43633232f) {
                    if (hero.state_timer >= 11) {
                        if (hero.state_timer < 30) {
                            if (moby->target_sequence != 0xB) {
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
            if (moby->target_sequence != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            moby_set_state(moby, 0xE, -1);
            if (hero.m2808 == moby || rand_below(3) == 0) {
                moby_set_state(moby, 0x15, -1);
                if (moby->target_sequence != 0xD) {
                    moby_anim_blend(moby, 0xD, 0, 8);
                }
            }
            if (hero.m2808 == moby) {
                r = rand_below(6);
                if (sound_stream_state.i6C == 0 && sound_stream_state.i24 == -1 && sound_stream_state.i94 == 0) {
                    if (r == 0) {
                        pvars->iA3C = 1;
                    } else {
                        pvars->iA3C = 1;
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
            a = moby->axis_forward;
            vec_set_length(&a, &a, 3.0f);
            vec_add_ab(&a, &a, &moby->pos);
            walker_step_facing_point(moby, &a);
        }
        if (21.0f < dist && dist < 28.0f) {
            moby_joint_matrix(moby, 0, &a);
            ball_damage_pushed(moby, &d, 0.5f, 1, (f32)pvars->attack_damage, 2.0f, 0, 1, 0);
            f = a;
            vec_add_ab(&e, &f, &d);
            ball_damage_pushed(moby, &e, 0.5f, 1, (f32)pvars->attack_damage, 2.0f, 0, 1, 0);
        }
        if (moby->b060 & 2) {
            if (moby->target_sequence != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            moby_set_state(moby, 0xE, -1);
            if (hero.m2808 == moby || rand_below(3) == 0) {
                moby_set_state(moby, 0x15, -1);
                if (moby->target_sequence != 0xD) {
                    moby_anim_blend(moby, 0xD, 0, 8);
                }
            }
        }
        break;
    }
    case 21:
        if (moby->b060 & 2) {
            moby_set_state(moby, 0xE, -1);
            if (moby->target_sequence != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
        }
        if (pvars->phase != 0) {
            if (hero.state == 0x13) {
                if (vec_distance_xy(&moby->pos, &pvars->target_pos) < 4.5f) {
                    if (angle_between(hero.moby->yaw, fast_atan2(moby->pos.x - hero.moby->pos.x, moby->pos.y - hero.moby->pos.y)) < 0.43633232f) {
                        Ent_34CB58 *e = &D_002F3D10[hero.hBDC];
                        if (e->i4 == 0 && moby->previous_state != 0xB) {
                            if (moby->target_sequence != 0xB) {
                                moby_anim_blend(moby, 0xB, 4, 2);
                            }
                            moby_set_state(moby, 0xB, -1);
                        } else if (e->i4 == 1 && hero.fC18 < 13.0f) {
                            if (moby->target_sequence != 0xA) {
                                moby_anim_blend(moby, 0xA, 4, 2);
                            }
                            moby_set_state(moby, 0xA, -1);
                        } else if (e->i4 == 2 && hero.fC18 < 8.0f) {
                            if (moby->target_sequence != 0xB) {
                                moby_anim_blend(moby, 0xB, 4, 2);
                            }
                            moby_set_state(moby, 0xC, -1);
                        }
                    }
                }
            }
            if ((hero.state == 0x14 && vec_distance_xy(&moby->pos, &pvars->target_pos) < 4.5f) || hero.state == 0x15) {
                if (angle_between(hero.moby->yaw, fast_atan2(moby->pos.x - hero.moby->pos.x, moby->pos.y - hero.moby->pos.y)) < 0.43633232f) {
                    if (hero.state_timer >= 11) {
                        if (hero.state_timer < 30) {
                            if (moby->target_sequence != 0xB) {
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
            if (moby->sequence == 0x10) {
                ThrowerProjectileVars *ch = (ThrowerProjectileVars *)pvars->projectile->pv;
                moby->bBC = 1;
                pvars->projectile->state = 0;
                moby_joint_matrix(moby, 0, &a);
                ch->f14 = 0.06f;
                if (vec_distance_xy(&moby->pos, &pvars->target_pos) < 6.0f) {
                    ch->f14 = 0.32f;
                }
                ch->v00 = a;
                ch->v30 = pvars->target_pos;
                ch->i20 = pvars->i230;
                vec_set_length(ch, ch, -1.0f);
                vec_set_length(ch, ch, 0.70000005f);
                pvars->projectile->mode_flags &= 0xFFFD;
                pvars->projectile->mode_flags &= 0xFFFB;
            }
        }
        if (anim_frame_reached(moby, 23.0f)) {
            if (moby->target_sequence != 0x11) {
                moby_anim_blend(moby, 0x11, 0, 8);
            }
            moby_set_state(moby, 0x12, -1);
        }
        if (moby_state_entered(moby)) {
            if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
                dead = 1;
            } else {
                dead = 2;
            }
        }
        if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
            break;
        }
        break;
    case 18:
        if (moby->bBC == 0) {
            moby_set_state(moby, 0x13, -1);
            if (moby->target_sequence != 0x12) {
                moby_anim_blend(moby, 0x12, 0, 2);
            }
            pvars->projectile->mode_flags |= 2;
        }
        break;
    case 19:
        thrower_projectile_trail_record(pvars->projectile);
        draw_callback2_add(thrower_projectile_trail_draw, pvars->projectile);
        moby_attach_to_joint(moby, (s32)pvars->projectile, 0, 0);
        if (moby->b060 & 2) {
            moby_set_state(moby, 0xE, -1);
            if (moby->target_sequence != 9) {
                moby_anim_blend(moby, 9, 0, 7);
            }
            florana_thrower_projectile_trail_clear(pvars->projectile);
        }
        break;
    }
    florana_thrower_post_update((u8 *)moby);
}
/* localdecomp:end func_L02_0034CB58 */

/* localdecomp:start func_L02_0034F710 */
typedef struct { u8 p0[0x24]; s32 f24; u8 p1[0x44]; s32 f6C; u8 p2[0x24]; s32 f94; } S_34F710;
extern s32 florana_thrower_init(void *);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void florana_thrower_die(void *);
extern s32 *damage_queue_get(void *, s32, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 rand_below(s32);
extern void enemy_group_alert_same_class(void *);
extern s32 enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern S_34F710 sound_stream_state_34F710;
__asm__(".extern D_001CCFD0_34F710, 16");

/* Shared start of frame for the enemy with the thrown projectile: initializes it on its first
   frame, keeps its attached mobys in place, takes hits (hits from classes 0x18BE and 0x184F are
   cut to three quarters), looks for a target and draws the health bar in sub-states 2 and 3.
   Returns 1 when the moby should be removed. */
s32 florana_thrower_pre_update(u8 *moby)
{
    u8 *pvars;
    s32 *hit;
    s32 health;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (florana_thrower_init(moby) != 0) return 1;
    }
    if (*(s32 *)(pvars + 0x938) != 0) moby_attach_to_joint(moby, *(s32 *)(pvars + 0x938), 2, 0);
    if (pvars[0x3E] == 2) {
        florana_thrower_die(moby);
        return 1;
    }
    if (*(s32 *)(pvars + 0x2EC) != 0 && moby[0xBC] == 0) moby_attach_to_joint(moby, *(s32 *)(pvars + 0x2EC), 0, 0);
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0 && *(u8 **)((u8 *)hit + 0x20) != 0) {
        s32 attacker_class = *(s16 *)(*(u8 **)((u8 *)hit + 0x20) + 0xAA);
        if (attacker_class == 0x18BE || attacker_class == 0x184F) {
            *(f32 *)((u8 *)hit + 0x2C) *= 0.75f;
        }
    }
    if (*(f32 *)(pvars + 0x2CC) > 0.0f) {
        if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
            if (*(s32 *)(pvars + 0x21C) == 0) *(s32 *)(pvars + 0x21C) = 100;
            if (*(s32 *)(pvars + 0xA3C) == 0 && sound_stream_state_34F710.f6C == 0 && sound_stream_state_34F710.f24 == -1
                && sound_stream_state_34F710.f94 == 0 && *(f32 *)(pvars + 0x30) > 0.0f) {
                rand_below(4);
                *(s32 *)(pvars + 0xA3C) = 1;
            }
            enemy_group_alert_same_class(moby);
        }
    }
    enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
    if ((u8)(moby[0x95] - 2) < 2) {
        health = (s32)*(f32 *)(pvars + 0x30);
        if (health < 0) health = 0;
        hud_l01_health_gauge_show(10, 0, (f32)health / (f32)*(s16 *)(pvars + 0x34));
    }
    return 0;
}
/* localdecomp:end func_L02_0034F710 */

/* localdecomp:start func_L02_0034F958 */
extern void moby_follow_parent(s32, void *);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void florana_thrower_groups_hide(void *);
extern s32 moby_spawn(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);
typedef struct { u8 pad[0x464]; u8 spent[1]; } UidSpentTable;
extern UidSpentTable moby_spent_by_uid_florana;
__asm__(".extern D_L02_00234840, 16");
__asm__(".extern D_001BBE90, 16");
extern s32 level_current;

/* Sets up the enemy's pvars (health, hit reaction, walker limits), spawns its class 0x1743
   projectile on joint 0 and hides it if its pvars ask for a delayed entrance. Returns 1 if it
   was already defeated, so the caller removes it. */
s32 florana_thrower_init(void *self)
{
    u8 *moby = self;
    u8 *pvars;
    s32 kill_byte;
    s32 uid;
    s32 one;

    pvars = *(u8 **)(moby + 0x68);
    *(vu0_q *)(pvars + 0x300) = *(vu0_q *)(moby + 0x10);
    *(s32 *)(pvars + 0x920) = 0;
    moby[0x30] = 0xFF;
    if (*(s32 *)(pvars + 0x938) != 0) {
        moby_follow_parent(*(s32 *)(pvars + 0x938), moby);
        *(u16 *)(*(u8 **)(pvars + 0x938) + 0x32) = *(u16 *)(moby + 0x32);
    }
    pvars[0x1DB] = 0xFF;
    pvars[0x1A8] = 3;
    pvars[0x176] = 0;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    pvars[0x171] = 1;
    pvars[0x172] = 1;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    one = 1;
    *(s32 *)(pvars + 0x218) = one;
    *(s32 *)(pvars + 0x74) = 0;
    *(f32 *)(pvars + 0x1B8) = 0.01f;
    *(s32 *)(pvars + 0x1DC) = *(s32 *)(pvars + 0x924);
    *(f32 *)(pvars + 0x70) = 1.5f;
    pvars[0x170] = 0x17;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 1.4835298f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    walker_set_params(moby, 0.0032000002f, 0.060000002f, 0.010053097f, 0.25132743f);
    *(s32 *)(pvars + 0xAC) = *(s32 *)(pvars + 0x924);
    florana_thrower_groups_hide(moby);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 100;
        *(f32 *)(pvars + 0x30) = 100.0f;
    }
    pvars[0x39] = one;
    pvars[0x3E] = 3;
    pvars[0x3F] = 0;
    *(f32 *)(pvars + 0x40) = 2.0f;
    *(s32 *)(pvars + 0x2EC) = moby_spawn(0x1743, 0x80);
    moby_follow_parent(*(s32 *)(pvars + 0x2EC), moby);
    *(u8 **)(*(u8 **)(pvars + 0x2EC) + 0xB8) = moby;
    moby_attach_to_joint(moby, *(s32 *)(pvars + 0x2EC), 0, 0);
    moby_set_state(moby, 3, 0);
    if (moby[0x43] != 0xC) moby_anim_blend(moby, 0xC, 0, 0);
    if (*(s32 *)(pvars + 0x2C0) != -1) {
        moby_set_state(moby, 0x16, 7);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    uid = *(u16 *)(moby + 0xB2);
    if (moby_spent_by_uid_florana.spent[(s16)uid] == 0) {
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
void florana_thrower_die(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    moby_killed((s32) moby, 0, 3);
    death_list_add((*(s32 *)((u8 *)pvars + 0x2EC)), 0, 0);
    *(s32 *)((u8 *)pvars + 0x2EC) = 0;
}
/* localdecomp:end func_L02_0034FC40 */

/* localdecomp:start func_L02_0034FC88 */
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void florana_thrower_head_aim(void *, s32);
extern u8 camera_transform_florana[];

/* Shared end of frame for the enemy: counts down two timers, counts frames in the state, drives
   a joint spring, probes the ground when it is within 24 units of the camera, and turns its head
   and torso toward the hero except in state 3. */
void florana_thrower_post_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 frames;

    timer_tick(pvars + 0x2D0);
    timer_tick_short(pvars + 0x2D4);
    frames = *(u16 *)(moby + 0x96);
    if (frames <= 0xFFFEu) {
        *(u16 *)(moby + 0x96) = frames + 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 0x240, 2, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_transform_florana, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
    if (moby[0x20] != 3) {
        florana_thrower_head_aim(moby, 1);
    }
}
/* localdecomp:end func_L02_0034FC88 */
