#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0061BED0 */
__asm__(".extern D_L39_0024CE20, 32");
extern void *mp_player_objects[1];
typedef struct { u8 pad[0xE0]; s16 ids[8]; } MpMatchSettings;
extern MpMatchSettings *mp_match_settings_ptr;
__asm__(".extern D_L39_00241640, 16");

/* Returns the player record (`mp_player_objects`) of the n-th of the eight slots whose entry in the
   match settings' array at +0xE0 equals id, or 0 if there is none. The array probably holds each
   slot's client id. */
void *mp_player_find_by_client(s32 id, s32 nth) {
    s32 slot;

    if (mp_match_settings_ptr == 0) {
        return 0;
    }
    for (slot = 0; slot < 8; slot++) {
        if (mp_match_settings_ptr->ids[slot] == id) {
            if (nth == 0) {
                return mp_player_objects[slot];
            }
            nth--;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0061BED0 */

/* localdecomp:start func_L39_0061BF38 */
typedef struct {
    u8 pad0[0x4500];
} D_002FB100_t;
extern D_002FB100_t mp_local_heroes[];

/* Returns local player i's hero block (0x4500 bytes each). */
D_002FB100_t *hero_local_get(s32 player) {
    return &mp_local_heroes[player];
}
/* localdecomp:end func_L39_0061BF38 */

/* localdecomp:start func_L39_0061BF50 */
__asm__(".extern D_L39_0024CE20, 32");
extern void *mp_player_objects[1];
/* Returns the player record in slot i of `mp_player_objects`. */
void *mp_player_get(s32 slot) {
    return mp_player_objects[slot];
}
/* localdecomp:end func_L39_0061BF50 */

/* localdecomp:start func_L39_0061BF68 */
__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
extern D_002FB100_t mp_local_heroes[];

/* Returns the byte at +0x24C9 of the local hero a, or -1 if a is not one of the local players'
   hero blocks. */
s32 hero_local_index(D_002FB100_t *ratchet) {
    s32 i;

    for (i = 0; i < *mp_local_player_count; i++) {
        D_002FB100_t *candidate = &mp_local_heroes[i];
        if (ratchet == candidate) {
            return ((u8 *)candidate)[0x24C9];
        }
    }
    return -1;
}
/* localdecomp:end func_L39_0061BF68 */

/* localdecomp:start func_L39_0061BFB0 */
__asm__(".extern D_L39_0024CE20, 32");
typedef struct { s32 w0; } MpPlayer;

/* Returns the player record among the eight whose first word equals a, or 0 if none does. */
u8 *guber_find_player(u32 id) {
    s32 slot;

    for (slot = 0; slot < 8; slot++) {
        MpPlayer *player = mp_player_objects[slot];
        if (player != 0 && player->w0 == id) {
            return (u8 *)player;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0061BFB0 */

/* localdecomp:start func_L39_0061BFF8 */
extern u8 mp_player_settings[];
typedef struct { s32 f0; s32 f4; s32 f8; u8 pad[0x15C]; u8 b168; u8 b169; u8 pad2[2]; s32 f16C; } NetState;
extern NetState mp_network_state[];
void mp_class_interfaces_copy(void);
void guber_set_client_indices(s32, s32);
void hero_spawn_local_mp(s32);
void shot_event_pool_init(void);
void mp_moby_lists_gather(void);
s32 hud_gui_set_hook_mp(void *, void *, s32);
void mp_tuning_apply(void);
void mp_quick_select_draw(void);
s32 rocket_status_receive_mp(s32, s32, s32, u8 *);
extern s32 (*net_msg_slot_rocket_status)(s32, s32, s32, u8 *);
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_L39_002405F0, 16");
extern s32 *mp_local_player_count;

/* Initializes the multiplayer level's systems for a new round: resets the local players, clears
   the eight bytes at `mp_player_settings`+0xA4, gathers mobys, registers interface callbacks and installs
   the rocket status message handler. */
void mp_round_init(void) {
    s32 player;
    s32 slot;
    mp_class_interfaces_copy();
    guber_set_client_indices(mp_network_state->f8, mp_network_state->f16C);
    for (player = 0; player < *mp_local_player_count; player++) {
        hero_spawn_local_mp(player);
    }
    for (slot = 7; slot >= 0; slot--) {
        mp_player_settings[0xA4 + slot] = 0;
    }
    shot_event_pool_init();
    mp_moby_lists_gather();
    hud_gui_set_hook_mp(0, mp_quick_select_draw, 0);
    mp_network_state->b169 = 0;
    mp_tuning_apply();
    net_msg_slot_rocket_status = rocket_status_receive_mp;
}
/* localdecomp:end func_L39_0061BFF8 */

/* localdecomp:start func_L39_0061C0E0 */
extern D_002FB100_t *hero_local_get(s32 i);
extern void help_reset(void);

/* Sets the byte at +0x2518 of local player a0's hero to a1, which makes the screen fade in while
   set, and resets the help system when turning it on. */
void mp_screen_fade_set(int player, int enable) {
    ((char * (*)())hero_local_get)(player)[9496] = enable;
    if (enable) {
        help_reset();
    }
}
/* localdecomp:end func_L39_0061C0E0 */

/* localdecomp:start func_L39_0061C118 */
void net_set_player_attach(void *);
void net_set_player_detach(void *);
void mp_morph_list_clear();
void morph_creature_list_clear();
void morphed_player_list_clear();
void morphed_critter_list_clear();
void autoaim_table_clear();
void guber_pools_init();
void guber_event_pool_init();
void vehicle_system_init();
void net_msg_pools_init();
void guber_type7_channel_create();
void net_msg_handlers_register_mp();
extern s8 D_001A58C6[];
extern s32 D_001D5A50_sda;
extern s8 D_001DA700_sda;
extern u8 mp_player_attach_callback[];
extern u8 mp_player_detach_callback[];

/* Initializes the level's multiplayer state: installs the network player attach and detach
   callbacks and calls the init routines of the autoaim table, moby lists and other subsystems. */
void mp_level_init(void) {
    D_001A58C6[0] = 0;
    D_001D5A50_sda = 5;
    net_set_player_attach(mp_player_attach_callback);
    net_set_player_detach(mp_player_detach_callback);
    net_msg_handlers_register_mp();
    autoaim_table_clear();
    guber_pools_init();
    vehicle_system_init();
    net_msg_pools_init();
    D_001DA700_sda = 0;
    guber_event_pool_init();
    guber_type7_channel_create();
    mp_morph_list_clear();
    morph_creature_list_clear();
    morphed_player_list_clear();
    morphed_critter_list_clear();
}
/* localdecomp:end func_L39_0061C118 */

/* localdecomp:start func_L39_0061C1B0 */
extern s32 autoaim_targets[];

/* from rac4-decomp's func_L00_006A9690, renamed */
/* Clears the 256 entries of the autoaim target table `autoaim_targets`. */
void autoaim_table_clear(void) {
    s32 i;
    for (i = 0xFF; i >= 0; i--) {
        autoaim_targets[i] = 0;
    }
}
/* localdecomp:end func_L39_0061C1B0 */

/* localdecomp:start func_L39_0061C1E0 */
__asm__(".extern D_L39_0024BF60, 16");
extern u32 mp_level_moby_end;
extern s32 autoaim_targets[];

/* Stores a in the autoaim target table: at slot idx, or with idx -1 in the highest slot that is
   empty or already holds it. With idx -1 a value above `mp_level_moby_end` is ignored. */
void func_L39_0061C1E0(u32 target, s32 slot) {
    s32 i;

    if (mp_level_moby_end < target && slot == -1) {
        return;
    }
    if (slot == -1) {
        for (i = 0xFF; i >= 0; i--) {
            if (autoaim_targets[i] == 0 || autoaim_targets[i] == target) {
                autoaim_targets[i] = target;
                break;
            }
        }
    } else {
        autoaim_targets[slot] = target;
    }
}
/* localdecomp:end func_L39_0061C1E0 */

/* localdecomp:start func_L39_0061C258 */
extern s32 autoaim_targets[];

/* Removes a0 from the autoaim target table, clearing its first matching slot. */
void autoaim_table_remove(s32 target) {
    s32 i = 0;

    if (autoaim_targets[0] == target) {
        autoaim_targets[0] = 0;
        return;
    }
loop:
    i++;
    if (i >= 0x100)
        return;
    if (autoaim_targets[i] != target)
        goto loop;
    autoaim_targets[i] = 0;
}
/* localdecomp:end func_L39_0061C258 */

/* localdecomp:start func_L39_0061C2A8 */
/* from rac4-decomp's func_L41_005CDA90, renamed */
/* Counts down from 255 and does nothing else; an empty loop left over from a table that probably
   used to be cleared here. */
void func_L39_0061C2A8(void) {
    s32 i;
    i = 255;
    do {
        i -= 1;
    } while (i >= 0);
}
/* localdecomp:end func_L39_0061C2A8 */

/* localdecomp:start func_L39_0061C2D0 */
typedef struct { u8 pad0[0xAA]; s16 class_id; u8 pad1[0x100 - 0xAC]; } MpListedMoby;
__asm__(".extern D_L39_0024BF5C, 16");
__asm__(".extern D_L39_0024BF64, 16");
extern MpListedMoby *mp_moby_instances;
extern MpListedMoby *mp_moby_instances_last;
extern MpListedMoby *mp_hero_target_mobys[32];
extern MpListedMoby *D_L39_00264BE8[32];
extern MpListedMoby *D_L39_00264C68[32];
extern MpListedMoby *D_L39_00264CE8[32];

/* Clears four 32-entry moby lists, then puts every moby of class 0x19C4 in the moby table into
   the first one. */
void mp_moby_lists_gather(void) {
    s32 slot;
    s32 j;
    MpListedMoby *moby;
    for (j = 31; j >= 0; j--) {
        mp_hero_target_mobys[j] = 0;
    }
    for (j = 31; j >= 0; j--) {
        D_L39_00264BE8[j] = 0;
    }
    for (j = 31; j >= 0; j--) {
        D_L39_00264C68[j] = 0;
    }
    for (j = 31; j >= 0; j--) {
        D_L39_00264CE8[j] = 0;
    }
    for (moby = mp_moby_instances; moby < mp_moby_instances_last; moby++) {
        if (moby->class_id == 0x19C4) {
            for (slot = 0; slot < 32; slot++) {
                if (mp_hero_target_mobys[slot] == 0) {
                    mp_hero_target_mobys[slot] = moby;
                    break;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_0061C2D0 */

/* localdecomp:start func_L39_0061C400 */
typedef struct {
    u8 pad00[0x56C];
    s32 f56C;
    s32 f570;
    u8 pad01[0x5C0 - 0x574];
} Entry;
extern Entry mp_controllers[];
extern void net_msg_handlers_clear_mp(void);

/* from rac4-decomp's func_L00_006A98C0, renamed */
/* Removes the network player attach and detach callbacks, calls `net_msg_handlers_clear_mp` and zeroes the
   two words at +0x56C of all eight controllers. */
void mp_level_shutdown(void) {
    Entry *controller;
    s32 end;
    net_set_player_attach(0);
    net_set_player_detach(0);
    net_msg_handlers_clear_mp();
    controller = mp_controllers;
    end = (s32)controller + 0x2E00;
    do {
        controller->f56C = 0;
        controller->f570 = 0;
        controller++;
    } while ((s32)controller < end);
}
/* localdecomp:end func_L39_0061C400 */
