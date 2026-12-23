#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/variants/levels/shared/weapons/items_refill_ammo.h"

/* localdecomp:start func_L01_004596E8 */
extern u8 *moby_array_end;
extern u8 *moby_list_last;
extern void n60_bullet_remove(u8 *);
extern void n90_bullet_remove(u8 *);
extern void agent_remove(u8 *);
extern void miniturret_turret_expire(u8 *);
extern void megaturret_turret_expire(u8 *);
extern void holo_shield_fold(u8 *);
extern void qwack_duck_end(u8 *);
extern void qwack_duck_v4_explode(u8 *);
extern void qwack_duck_v5_explode(u8 *);
extern void storm_ball_end(u8 *);
extern void blade_disc_end(u8 *);
extern void infector_blob_remove(u8 *);
extern void func_L01_0038FCA8(u8 *);
extern void nitro_charge_dismiss(u8 *);
extern void nitro_blast_dismiss(u8 *);
extern void eruptor_blast_end(u8 *);
extern void suck_shot_burst(u8 *);
extern void agent_comet_destroy(u8 *);
extern void annihilator_missile_discard(u8 *);
extern void small_missile_expire(u8 *);
extern void coil_ball_end(u8 *);
extern void bouncer_canister_discard(u8 *);
extern void bouncer_bomblet_discard(u8 *);
extern void moby_remove(u8 *);
extern void nanotech_holder_dismiss(u8 *);

/* Calls the class-specific routine for every live moby that passes filter (all of them when
   filter is 0), and fallback for classes not listed; probably used to end or set off every
   active weapon device. */
void weapon_objects_end(s32 (*filter)(u8 *), void (*fallback)(u8 *))
{
    u8 *moby;
    s32 (*filter_fn)(u8 *) = filter;
    void (*fallback_fn)(u8 *) = fallback;

    for (moby = moby_array_end; moby < moby_list_last; moby += 256) {
        if (moby == 0) continue;
        if (moby[32] == 254) continue;
        if (moby[32] == 253) continue;
        if (filter != 0 && filter_fn(moby) == 0) continue;
        switch (*(s16 *)(moby + 170)) {
        case 6225:
            n60_bullet_remove(moby);
            break;
        case 6273:
            n90_bullet_remove(moby);
            break;
        case 6874:
            agent_remove(moby);
            break;
        case 4966:
            miniturret_turret_expire(moby);
            break;
        case 4967:
            megaturret_turret_expire(moby);
            break;
        case 6253:
            holo_shield_fold(moby);
            break;
        case 7107:
            qwack_duck_end(moby);
            break;
        case 6299:
            qwack_duck_v4_explode(moby);
            break;
        case 7486:
            qwack_duck_v5_explode(moby);
            break;
        case 2473:
            storm_ball_end(moby);
            break;
        case 6247:
            blade_disc_end(moby);
            break;
        case 7685:
            infector_blob_remove(moby);
            break;
        case 6282:
            func_L01_0038FCA8(moby);
            break;
        case 6234:
            nitro_charge_dismiss(moby);
            break;
        case 6232:
            nitro_blast_dismiss(moby);
            break;
        case 6280:
            eruptor_blast_end(moby);
            break;
        case 6258:
            suck_shot_burst(moby);
            break;
        case 6291:
            agent_comet_destroy(moby);
            break;
        case 6292:
            annihilator_missile_discard(moby);
            break;
        case 2690:
            small_missile_expire(moby);
            break;
        case 2715:
            coil_ball_end(moby);
            break;
        case 3684:
            bouncer_canister_discard(moby);
            break;
        case 3790:
        case 6295:
            bouncer_bomblet_discard(moby);
            break;
        case 3291:
            moby_remove(moby);
            break;
        case 806:
            if (*(u8 **)(moby + 184) == moby) nanotech_holder_dismiss(moby);
            break;
        default:
            if (fallback != 0) fallback_fn(moby);
            break;
        }
    }
}
/* localdecomp:end func_L01_004596E8 */

LINKER_REMNANT("asm/levels", func_L01_00459AF0);

/* localdecomp:start func_L01_00459AF8 */
typedef struct {
    u8 f0;
    u8 upgrade_level;
    u8 pad2[130];
    u16 f84;
    u8 pad86[4];
    u16 max_ammo;
    u8 pad8C[100];
} __attribute__((aligned(16))) Ent_00456808;
extern Ent_00456808 weapon_table_l01[];
extern u8 item_owned[];
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
/* Refills the ammo of every owned item to the maximum of its current weapon-table row. */
void items_refill_ammo(void) {
    Ent_00456808 row;
    s32 item;
    for (item = 0; item < 156; item++) {
        row = weapon_table_l01[item];
        if (row.f0 != 0 && row.upgrade_level == 0) {
            if (item_owned[item] != 0) {
                row = weapon_table_l01[item_weapon_rows[item]];
                if (row.f84 != 0) {
                    item_ammo[item] = row.max_ammo;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00459AF8 */

/* localdecomp:start func_L01_00459BE8 */
extern s32 weapon_xp_tracked_mobys[2];
extern s32 weapon_xp_damage_tallies[];
/* Adds damage, in 1/32 units, to the per-item damage tally of moby when it is one of the two
   tracked targets; the tallies later share out weapon experience. */
void item_damage_tally_add(s32 moby, s32 item, f32 damage) {
    s32 slot;
    for (slot = 0; slot < 2; slot++) {
        if (weapon_xp_tracked_mobys[slot] == moby) {
            s32 *tally = (s32 *)((u8 *)weapon_xp_damage_tallies + item * 4 + slot * 0x270);
            *tally += (s32)(damage * 32.0f);
        }
    }
}
/* localdecomp:end func_L01_00459BE8 */

/* localdecomp:start func_L01_00459C50 */
typedef struct {
    u8 pad[186];
    u8 b186;
} SkillPointStoryFlags;

extern u8 skill_point_flags[1];
extern s32 D_L01_001D6790;
extern SkillPointStoryFlags story_flags;
extern void level_sound_play(s32, s32, s32);
extern void message_show(s32, s32, s32);
extern void objectives_refresh_all(void);

/* Awards skill point idx if it is new: marks it, plays a sound and shows a message; once all 30
   are held it shows a further message, one time only. */
void skill_point_award(s32 skill_point) {
    s32 i;

    if (skill_point_flags[skill_point] == 0) {
        skill_point_flags[skill_point] = 1;
        level_sound_play(1, 0, 0);
        message_show(1734, -1, 0);
        D_L01_001D6790 = 1;
        if (story_flags.b186 == 0) {
            for (i = 0; i < 30; i++) {
                if (skill_point_flags[i] == 0) {
                    return;
                }
            }
            message_show(4785, -1, 0);
            story_flags.b186 = 1;
            objectives_refresh_all();
        }
    }
}
/* localdecomp:end func_L01_00459C50 */

/* localdecomp:start func_L01_00459D18 */
extern Ent_00456808 weapon_table_l01[];
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    u8 in_use;
    u8 upgrade_level;
    u8 pad2[14];
    s128 rest[14];
} WeaponTableRowCopy;

extern u8 item_owned[];
extern u8 item_weapon_rows[];

/* Returns 1 when every owned weapon is at its top upgrade level (level 4 for item 151, 7 for the
   rest), else 0. */
s32 weapons_all_max_level(void) {
    WeaponTableRowCopy row;
    s32 item;

    for (item = 0; item < 156; item++) {
        row = ((WeaponTableRowCopy *)&weapon_table_l01)[item];
        if (row.in_use != 0 && row.upgrade_level == 0 && item_owned[item] != 0) {
            row = ((WeaponTableRowCopy *)&weapon_table_l01)[item_weapon_rows[item]];
            if (item == 151) {
                if (row.upgrade_level < 4) {
                    return 0;
                }
            } else if (row.upgrade_level < 7) {
                return 0;
            }
        }
    }
    return 1;
}
/* localdecomp:end func_L01_00459D18 */

LINKER_REMNANT("asm/levels", func_L01_00459E10);

/* localdecomp:start func_L01_00459EF0 */
extern s32 game_mode_requested;
extern s32 level_current_veldin;
extern s32 D_L01_001DFB90;
extern void func_L01_00415DC8_00459EF0(s32);

/* While the requested game mode is 3 or 4, passes D_L01_001DFB90 to func_L01_00415DC8, first
   forcing it to 2 on levels 18, 20, 26 and 29. */
void func_L01_00459EF0(void) {
    if ((u32)(game_mode_requested - 3) < 2) {
        switch (level_current_veldin) {
        case 11:
            break;
        case 18:
        case 20:
        case 26:
        case 29:
            D_L01_001DFB90 = 2;
            break;
        }
        func_L01_00415DC8_00459EF0(D_L01_001DFB90);
    }
}
/* localdecomp:end func_L01_00459EF0 */

/* localdecomp:start func_L01_00459F60 */
typedef struct {
    u8 pad0[0x5E];
    s16 h5E;
} PlayingSceneView;

/* The WAD table (as `clank_texture_load` reads it): the level entries of 0x14C bytes from 0x9250 */
typedef struct { s32 sector; s32 size; u8 pad8[0x14C - 0x8]; } LevelWadEntry;
typedef struct {
    u8 pad0[0x921C];
    s32 base;                  /* 0x921C */
    u8 pad9220[0x9250 - 0x9220];
    LevelWadEntry levels[1];    /* 0x9250 */
} LevelWadTable;
extern s32 game_mode_requested;
extern s32 game_mode_current;
extern s32 game_mode_previous_l01;
extern s32 level_exit_requested;
extern f32 scene_start_fade_level;
extern u8 pause_menu_popup_open;
extern s32 level_current;
extern s32 save_screen_flags;
extern s32 hero_health[];
extern u8 disc_toc[];
extern s16 ship_sequence_skip_request[];
extern s16 disc_read_state[];
extern s32 game_mode_apply_delay_frames;
extern s32 game_mode_requested_arg;
extern s32 game_mode_requested_arg2;
extern u8 *game_mode_done_flag_l01;
extern s32 D_L01_001D9730;
extern s32 D_L01_001D9928;
extern s32 ship_sequence_level19_popup_queued;
extern s32 ship_sequence_level5_popup_queued;
/* a one-element .sdata array: gcc then cannot tell its stores from `scene_start_fade_level`, and reloads
   `scene_start_fade_level` after the clamp as retail does */
extern f32 screen_fade_level[1] __attribute__((section(".sdata")));
extern s32 travel_destination_level;
extern s32 D_L01_001DFB54;
extern s32 dma_packet_buffer_size_veldin;
extern PlayingSceneView playing_scene;
extern f32 camera_half_fov_tangent[];
extern s32 D_L01_001EA94C[];

extern void held_item_mode_cleanup(void);
extern void pause_menu_close(void);
extern void overlay_screen_close(void);
extern void finish_movie_playback(void);
extern void scripted_scene_end(void);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void view_projection_setup(void);
extern void ship_sequence_hero_restore(void);
extern void vendor_shutdown(void);
extern void game_mode_handler_leave(void);
extern void upgrade_particles_free(void);
extern void func_L01_00423000_00459F60(void);
extern void game_mode_cooldown_start(s32);
extern s32 overlay_screen_type_get(void);
extern void pause_menu_open(s32);
extern void overlay_screen_open(s32, s32);
extern void queue_movie(s32);
extern void music_Pause(s32);
extern void disc_read_update(s32);
extern s32 movie_table_index(s32);
extern void packet_buffers_set_size(void);
extern void disc_read_start(s32, s32, s32);
extern void approach_float(void *, f32, f32);
extern void scripted_scene_start(s32);
extern void level_travel_start(s32);
extern s32 request_level_change();
extern void ship_disembark_sequence_start(void);
extern void ship_boarding_sequence_start(void);
extern void vendor_open(s32);
extern void game_mode_handler_enter(s32, s32);
extern void weapon_upgrade_setup(void);
extern void card_screen_open(s32);
extern void func_L01_00422FE0_00459F60(void);

/* game_mode_apply: leaves the old game mode (`game_mode_current`) for the one asked for (`game_mode_requested`). */
/* game_mode_apply */
void game_mode_apply(void) {
    s32 prev;
    s32 next;
    s32 stay;

    held_item_mode_cleanup();
    prev = game_mode_current;
    next = game_mode_requested;
    game_mode_previous_l01 = prev;
    if (next == -2) {
        return;
    }
    if (game_mode_apply_delay_frames > 0) {
        game_mode_apply_delay_frames = game_mode_apply_delay_frames - 1;
        return;
    }
    if (!((prev == 0 && (save_screen_flags & 1)) || (prev == 4 && next == 0))) {
        if (hero_health[0] == 0) {
            return;
        }
    }
    switch (game_mode_current) {
    case 3:
        if (game_mode_requested != 4 || game_mode_requested_arg == 8) {
            pause_menu_close();
        }
        break;
    case 4:
        overlay_screen_close();
        break;
    case 1:
        finish_movie_playback();
        camera_half_fov_tangent[0] = 0.62f;
        camera_fov_set(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        view_projection_setup();
        break;
    case 2:
        scripted_scene_end();
        camera_half_fov_tangent[0] = 0.62f;
        camera_fov_set(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        view_projection_setup();
        break;
    case 6:
        if (game_mode_requested_arg != 4) {
            ship_sequence_hero_restore();
        }
        break;
    case 5:
        vendor_shutdown();
        break;
    case 7:
        game_mode_handler_leave();
        break;
    case 8:
        upgrade_particles_free();
        break;
    case 9:
        func_L01_00423000_00459F60();
        break;
    case 0: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18:
        break;
    }
    stay = 0;
    game_mode_cooldown_start(10);
    switch (game_mode_requested) {
    case 3: {
        s32 k = game_mode_previous_l01;
        if (k != 4 || overlay_screen_type_get() == 8 || (game_mode_previous_l01 == k && overlay_screen_type_get() == 11) || pause_menu_popup_open != 0) {
            pause_menu_open(game_mode_requested_arg);
        }
        stay = 0;
    }
    case 0:
        stay = 0;
        break;
    case 4:
        overlay_screen_open(game_mode_requested_arg, game_mode_requested_arg2);
        break;
    case 1:
        stay = 0;
        queue_movie(game_mode_requested_arg2);
        break;
    case 2:
        if (game_mode_current - 1 >= 2U) {
            if (playing_scene.h5E == 0) {
                playing_scene.h5E = 1;
                if (screen_fade_level[0] > scene_start_fade_level) {
                    scene_start_fade_level = screen_fade_level[0];
                }
                music_Pause(0);
                disc_read_update(0);
                if (scene_start_fade_level < 0.25f) {
                    s32 idx = movie_table_index(game_mode_requested_arg);
                    if (((LevelWadTable *)disc_toc)->levels[idx].size > 0) {
                        if (disc_read_state[0] != 0) {
                            disc_read_update(1);
                        }
                        packet_buffers_set_size();
                        dma_packet_buffer_size_veldin -= 0x1000;
                        disc_read_start(D_L01_001EA94C[0] + dma_packet_buffer_size_veldin, ((LevelWadTable *)disc_toc)->levels[idx].sector + ((LevelWadTable *)disc_toc)->base, 1);
                    }
                }
            }
            approach_float(&scene_start_fade_level, 1.12f, 0.060000002f);
            screen_fade_level[0] = scene_start_fade_level;
            if (1.0f < scene_start_fade_level) {
                screen_fade_level[0] = 1.0f;
            }
            if (scene_start_fade_level >= 1.12f) {
                stay = 0;
                scene_start_fade_level = 1.0f;
                scripted_scene_start(game_mode_requested_arg);
            } else {
                stay = 1;
            }
        } else {
            scripted_scene_start(game_mode_requested_arg);
        }
        break;
    case 6:
        if (ship_sequence_level5_popup_queued != 0) {
            ship_sequence_skip_request[0] = 1;
            D_L01_001D9928 = 0;
            ship_sequence_level5_popup_queued = 0;
        }
        if (ship_sequence_level19_popup_queued != 0) {
            travel_destination_level = 6;
            level_travel_start(6);
            ship_sequence_level19_popup_queued = 0;
        } else if (game_mode_requested_arg == 5) {
            request_level_change(game_mode_requested_arg2, 1);
        } else if (game_mode_requested_arg == 6) {
            ship_disembark_sequence_start();
        } else if (game_mode_requested_arg == 3) {
            level_travel_start(level_current);
        } else {
            if (game_mode_previous_l01 == 3) {
                if (level_exit_requested != 0) {
                    level_exit_requested = 0;
                    game_mode_requested_arg2 = travel_destination_level;
                }
                level_travel_start(game_mode_requested_arg2);
            } else {
                ship_boarding_sequence_start();
            }
            D_L01_001DFB54 = 1;
        }
        break;
    case 5:
        vendor_open(game_mode_requested_arg);
        break;
    case 7:
        {
            s32 alt = D_L01_001D9730;
            s32 mode = game_mode_requested_arg;
            game_mode_handler_enter(mode ? mode : alt, game_mode_requested_arg2);
        }
        break;
    case 8:
        weapon_upgrade_setup();
        break;
    case 18:
        card_screen_open(game_mode_requested_arg);
        break;
    case 9:
        func_L01_00422FE0_00459F60();
        break;
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        break;
    }
    if (stay == 0) {
        if (game_mode_done_flag_l01 != 0) {
            *game_mode_done_flag_l01 = 1;
        }
        game_mode_current = game_mode_requested;
        game_mode_requested = -2;
        game_mode_done_flag_l01 = 0;
    }
}
/* localdecomp:end func_L01_00459F60 */

/* localdecomp:start func_L01_0045A520 */
extern s32 game_mode_cooldown_frames_0045A520;
__asm__(".extern D_L01_001D7DB8_0045A520, 4");
/* Returns whether the frame countdown `game_mode_cooldown_frames` is still running. */
s32 game_mode_cooldown_active(void) {
    return game_mode_cooldown_frames_0045A520 > 0;
}
/* localdecomp:end func_L01_0045A520 */

/* localdecomp:start func_L01_0045A530 */
extern s32 game_mode_cooldown_frames;

/* Starts the frame countdown `game_mode_cooldown_frames`; the argument is in 60 Hz frames and is converted to
   50 Hz frames, rounded. */
void game_mode_cooldown_start(s32 ntsc_frames) {
    game_mode_cooldown_frames = (s32) ((ntsc_frames * 5) + 2) / 6;
}
/* localdecomp:end func_L01_0045A530 */

/* localdecomp:start func_L01_0045A550 */
extern s32 game_mode_cooldown_frames;
__asm__(".extern D_L01_001D7DB8, 4");

/* Counts the frame countdown `game_mode_cooldown_frames` down by one, stopping at zero. */
void game_mode_cooldown_tick(void) {
    game_mode_cooldown_frames--;
    if (game_mode_cooldown_frames < 0) {
        game_mode_cooldown_frames = 0;
    }
}
/* localdecomp:end func_L01_0045A550 */

/* localdecomp:start func_L01_0045A570 */
extern s32 game_mode_apply_delay_frames;

/* Sets how many frames game_mode_apply waits before it acts on a requested game mode. */
void game_mode_set_apply_delay(s32 frames) {
    game_mode_apply_delay_frames = frames;
}
/* localdecomp:end func_L01_0045A570 */
