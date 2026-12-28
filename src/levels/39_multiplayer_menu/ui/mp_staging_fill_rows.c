#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_staging_fill_rows.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006C20B0 */
typedef struct StagingWidget StagingWidget;
typedef struct {
    char pad0[0x1C];
    void (*setState)(StagingWidget *, s32, s32);
    s32 (*changeState)(StagingWidget *, s32, s32);
    void (*setText)(StagingWidget *, void *);
    void (*setPosition)(StagingWidget *, f32, f32);
    char pad2C[0x24];
    s32 (*setColor)(StagingWidget *, s32);
} StagingWidgetMethods;
struct StagingWidget {
    char pad0[0x60];
    StagingWidgetMethods *methods;
};


__asm__(".extern D_L39_00241640, 16");
extern struct MpMatchSettings *mp_match_settings_ptr;
extern struct MpNetworkState mp_network_state_006C20B0 __attribute__((section(".data")));
extern u8 mp_staging_player_count_format[];
extern u8 mp_staging_empty_text[];
extern f32 mp_staging_columns[] __attribute__((section(".sdata")));
extern s32 mp_skin_text_ids[];
extern s32 mp_menu_frame_count_l39;

extern s32 mp_sprintf(u8 *, u8 *, ...);
extern s32 text_get(s32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(f32, u32, s32);
extern s32 voice_client_active(s32);
extern s32 mp_skill_icon_count(f32, f32);
extern void mp_menu_select_item(void *, s32, s32);
extern u32 team_color_rgba(s32);

typedef struct {
    char pad0[0x110];
    StagingWidget *items[0x50];
    char pad250[0x66];
    u8 firstUpdate;
    char pad2B7[0x11];
    u8 highlightLocal[2];
    char pad2CA[0x2E];
    s32 maxPlayers;
} StagingScreen;

/*
 * Compact occupied slots into rows with names, voice, skill, team and readiness. Append host
 * reservations and hide unused rows.
 */
void mp_staging_fill_rows(void *page) {
    StagingScreen *screen = page;
    u8 buffer[32];
    s32 i;
    s32 row;
    s32 j;
    s32 k;
    s32 localIndex;
    s32 isLocal;
    s32 skill;
    f32 iconOffset;
    f32 y;
    StagingWidget *item;

    if (mp_match_settings_ptr == 0) {
        return;
    }
    mp_sprintf(buffer, mp_staging_player_count_format, text_get(0x1332), mp_network_state_006C20B0.player_count, screen->maxPlayers);
    row = 0;
    localIndex = -1;
    item = screen->items[7];
    item->methods->setText(item, buffer);
    item = screen->items[0xD];
    item->methods->setState(item, 0, 0);
    item = screen->items[0xE];
    item->methods->setState(item, 0, 0);
    for (i = 0; i < 8; i++) {
        isLocal = mp_network_state_006C20B0.client == mp_match_settings_ptr->clients[i];
        localIndex += isLocal;
        if (mp_match_settings_ptr->clients[i] == -1) {
            continue;
        }
        screen->items[row + 0xF]->methods->setText(screen->items[row + 0xF], mp_match_settings_ptr->names[i]);
        screen->items[row + 0xF]->methods->changeState(screen->items[row + 0xF], (mp_network_state_006C20B0.host || isLocal) ? 3 : 1, 0);
        for (j = 0; j < 8; j++) {
            if (mp_match_settings_ptr->clients[i] == mp_match_settings_ptr->clients[j]) {
                break;
            }
        }
        if (i == j && (mp_match_settings_ptr->talking >> mp_match_settings_ptr->clients[i]) & 1) {
            screen->items[row + 0x37]->methods->changeState(screen->items[row + 0x37], 1, 0);
            if (voice_client_active(mp_match_settings_ptr->clients[i])) {
                screen->items[row + 0x37]->methods->setColor(screen->items[row + 0x37], 0x706EC8FF);
            } else {
                screen->items[row + 0x37]->methods->setColor(screen->items[row + 0x37], 0x386EC8FF);
            }
        } else {
            screen->items[row + 0x37]->methods->changeState(screen->items[row + 0x37], 0, 0);
        }
        screen->items[row + 0x47]->methods->changeState(screen->items[row + 0x47], 1, 0);
        screen->items[row + 0x3F]->methods->changeState(screen->items[row + 0x3F], 1, 0);
        screen->items[row + 0x4F]->methods->changeState(screen->items[row + 0x4F], 1, 0);
        screen->items[row + 0x57]->methods->changeState(screen->items[row + 0x57], mp_match_settings_ptr->slot_states[i] >= 6, 0);
        skill = mp_skill_icon_count(mp_match_settings_ptr->ratings[i], mp_match_settings_ptr->deviations[i]);
        if (skill & 1) {
            /* Shift by half a column to center an odd number of icons. */
            iconOffset = (mp_staging_columns[2] - mp_staging_columns[1]) * 0.5f;
        } else {
            iconOffset = 0.0f;
        }
        screen->items[row + 0x17]->methods->changeState(screen->items[row + 0x17], skill > 0, 0);
        screen->items[row + 0x1F]->methods->changeState(screen->items[row + 0x1F], skill >= 2, 0);
        screen->items[row + 0x27]->methods->changeState(screen->items[row + 0x27], skill >= 3, 0);
        screen->items[row + 0x2F]->methods->changeState(screen->items[row + 0x2F], skill >= 4, 0);
        y = ((f32)row + 1.0f - 4.0f) * 0.412f / 9.0f + 0.648f;
        screen->items[row + 0x17]->methods->setPosition(screen->items[row + 0x17], mp_staging_columns[1] + iconOffset, y);
        screen->items[row + 0x1F]->methods->setPosition(screen->items[row + 0x1F], mp_staging_columns[2] + iconOffset, y);
        screen->items[row + 0x27]->methods->setPosition(screen->items[row + 0x27], mp_staging_columns[3] + iconOffset, y);
        screen->items[row + 0x2F]->methods->setPosition(screen->items[row + 0x2F], mp_staging_columns[4] + iconOffset, y);
        if (isLocal) {
            screen->items[row + 0xF]->methods->setColor(screen->items[row + 0xF], colour_lerp(0.4f, 0x8066CCFF, 0x8000FF00));
            if (screen->firstUpdate) {
                mp_menu_select_item(screen, row + 0xF, 0);
                screen->firstUpdate = 0;
            }
            if (screen->highlightLocal[localIndex]) {
                f32 pulse = fast_sin((f32)(mp_menu_frame_count_l39 % 45) / 45.0f * 6.2831855f - 3.1415927f);
                s32 color = colour_lerp(pulse * 0.5f + 0.5f, 0x706EC8FF, -1);
                screen->items[localIndex + 0xD]->methods->setColor(screen->items[localIndex + 0xD], color);
                screen->items[localIndex + 0xD]->methods->setState(screen->items[localIndex + 0xD], 1, 0);
                screen->items[localIndex + 0xD]->methods->setPosition(screen->items[localIndex + 0xD], mp_staging_columns[9], y);
            }
        } else {
            screen->items[row + 0xF]->methods->setColor(screen->items[row + 0xF], 0x8066CCFF);
        }
        screen->items[row + 0x47]->methods->setColor(screen->items[row + 0x47], team_color_rgba(mp_match_settings_ptr->teams[i]));
        screen->items[row + 0x3F]->methods->setColor(screen->items[row + 0x3F], 0x8066CCFF);
        screen->items[row + 0x4F]->methods->setText(screen->items[row + 0x4F], (void *)text_get(mp_skin_text_ids[mp_match_settings_ptr->skins[i]]));
        row++;
    }
    /* Occupied slots come first. Only the host appends reserved places. */
    if (row >= 8) {
        return;
    }
    if (mp_network_state_006C20B0.host == 1) {
        for (k = 0; k < mp_network_state_006C20B0.reserved_a && row < 8; k++, row++) {
            screen->items[row + 0xF]->methods->changeState(screen->items[row + 0xF], 3, 0);
            screen->items[row + 0xF]->methods->setText(screen->items[row + 0xF], (void *)text_get(0x1668));
            screen->items[row + 0x37]->methods->changeState(screen->items[row + 0x37], 0, 0);
            screen->items[row + 0x47]->methods->changeState(screen->items[row + 0x47], 0, 0);
            screen->items[row + 0x3F]->methods->changeState(screen->items[row + 0x3F], 0, 0);
            screen->items[row + 0x4F]->methods->changeState(screen->items[row + 0x4F], 0, 0);
            screen->items[row + 0x57]->methods->changeState(screen->items[row + 0x57], 0, 0);
            screen->items[row + 0x17]->methods->changeState(screen->items[row + 0x17], 0, 0);
            screen->items[row + 0x1F]->methods->changeState(screen->items[row + 0x1F], 0, 0);
            screen->items[row + 0x27]->methods->changeState(screen->items[row + 0x27], 0, 0);
            screen->items[row + 0x2F]->methods->changeState(screen->items[row + 0x2F], 0, 0);
        }
        for (k = 0; k < mp_network_state_006C20B0.reserved_b && row < 8; k++, row++) {
            screen->items[row + 0xF]->methods->changeState(screen->items[row + 0xF], 3, 0);
            screen->items[row + 0xF]->methods->setText(screen->items[row + 0xF], (void *)text_get(0x1667));
            screen->items[row + 0x37]->methods->changeState(screen->items[row + 0x37], 0, 0);
            screen->items[row + 0x47]->methods->changeState(screen->items[row + 0x47], 0, 0);
            screen->items[row + 0x3F]->methods->changeState(screen->items[row + 0x3F], 0, 0);
            screen->items[row + 0x4F]->methods->changeState(screen->items[row + 0x4F], 0, 0);
            screen->items[row + 0x57]->methods->changeState(screen->items[row + 0x57], 0, 0);
            screen->items[row + 0x17]->methods->changeState(screen->items[row + 0x17], 0, 0);
            screen->items[row + 0x1F]->methods->changeState(screen->items[row + 0x1F], 0, 0);
            screen->items[row + 0x27]->methods->changeState(screen->items[row + 0x27], 0, 0);
            screen->items[row + 0x2F]->methods->changeState(screen->items[row + 0x2F], 0, 0);
        }
    }
    for (; row < 8; row++) {
        screen->items[row + 0xF]->methods->setText(screen->items[row + 0xF], mp_staging_empty_text);
        screen->items[row + 0xF]->methods->changeState(screen->items[row + 0xF], 0, 0);
        screen->items[row + 0x37]->methods->changeState(screen->items[row + 0x37], 0, 0);
        screen->items[row + 0x47]->methods->changeState(screen->items[row + 0x47], 0, 0);
        screen->items[row + 0x3F]->methods->changeState(screen->items[row + 0x3F], 0, 0);
        screen->items[row + 0x4F]->methods->changeState(screen->items[row + 0x4F], 0, 0);
        screen->items[row + 0x57]->methods->changeState(screen->items[row + 0x57], 0, 0);
        screen->items[row + 0x17]->methods->changeState(screen->items[row + 0x17], 0, 0);
        screen->items[row + 0x1F]->methods->changeState(screen->items[row + 0x1F], 0, 0);
        screen->items[row + 0x27]->methods->changeState(screen->items[row + 0x27], 0, 0);
        screen->items[row + 0x2F]->methods->changeState(screen->items[row + 0x2F], 0, 0);
    }
}
/* localdecomp:end func_L39_006C20B0 */

/* localdecomp:start func_L39_006C2C40 */
__asm__(".extern D_L39_00241640, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_sda;
extern s32 mp_footer_centre_element __attribute__((section(".data")));

extern struct MpNetworkState mp_network_state __attribute__((section(".data")));

typedef struct StagingWidget9 StagingWidget9;
typedef struct {
    void (*slots[32])(StagingWidget9 *, ...);
} StagingWidgetMethods8;
struct StagingWidget9 {
    char pad[0x60];
    StagingWidgetMethods8 *methods;
};

s32 gui_element_set_colour(s32, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);
extern s32 mp_staging_local_row(void *, s32);
extern s32 mp_staging_row_to_slot(void *, s32);


/*
 * Show the start countdown or the available host and player commands. Pulse the reminder after 200
 * idle frames.
 */
void mp_staging_update_actions(struct MpStagingScreen *screen) {
    u8 countdown[64];
    s32 row;
    s32 localSlot;
    s32 ready;

    if (mp_match_settings_ptr != 0 && mp_match_settings_ptr->slot_states[0] >= 7) {
        s32 seconds;
        StagingWidget9 *item;
        item = screen->item_124;
        item->methods->slots[7](item, 0, 0);
        item = screen->item_11C;
        item->methods->slots[7](item, 2, 0);
        item = screen->item_11C;
        item->methods->slots[19](item, 0x40, 0);
        seconds = (mp_match_settings_ptr->start_time - mp_network_state.time) / 1000 + 1;
        mp_sprintf(countdown, (u8 *)text_get(0x1876), seconds);
        item = screen->item_120;
        item->methods->slots[7](item, 1, 0);
        item = screen->item_120;
        item->methods->slots[16](item, 1);
        item = screen->item_120;
        item->methods->slots[19](item, 0x40, 1);
        item = screen->item_120;
        item->methods->slots[9](item, countdown);
    } else if (mp_network_state.host != 0) {
        StagingWidget9 *item;
        if (screen->unk_2A8 != 0) {
            item = screen->item_120;
            item->methods->slots[8](item, 3, 0);
            item = screen->item_120;
            item->methods->slots[19](item, 0x40, 1);
        } else {
            item = screen->item_120;
            item->methods->slots[8](item, 2, 0);
            item = screen->item_120;
            item->methods->slots[19](item, 0x40, 0);
        }
        item = screen->item_124;
        item->methods->slots[7](item, 0, 0);
    } else {
        StagingWidget9 *item;
        item = screen->item_124;
        item->methods->slots[7](item, 3, 0);
        item = screen->item_124;
        item->methods->slots[19](item, 0x40, 1);
        item = screen->item_120;
        item->methods->slots[7](item, 0, 0);
    }

    if (mp_network_state.player_count < screen->unk_2F8) {
        StagingWidget9 *item;
        item = screen->item_11C;
        item->methods->slots[8](item, 3, 0);
        item = screen->item_11C;
        item->methods->slots[19](item, 0x40, 1);
    } else {
        StagingWidget9 *item;
        item = screen->item_11C;
        item->methods->slots[8](item, 2, 0);
        item = screen->item_11C;
        item->methods->slots[19](item, 0x40, 0);
    }

    row = screen->unk_290 - 0xF;
    if ((u32)row < 0x28) {
        struct MpMatchSettings *settings;
        if (mp_network_state.host != 0 && (settings = mp_match_settings_ptr_sda) != 0 && settings->clients[row] == -1) {
            mp_menu_set_footer_left(screen, text_get(0x1669));
        } else {
            mp_menu_set_footer_left(screen, text_get(0x1254));
        }
    } else {
        mp_menu_set_footer_left(screen, text_get(MP_FOOTER_TEXT));
    }

    ready = 0;
    localSlot = mp_staging_local_row(screen, 0);
    if (localSlot >= 0) {
        struct MpMatchSettings *settings;
        s32 state;
        localSlot = mp_staging_row_to_slot(screen, localSlot);
        settings = mp_match_settings_ptr;
        state = 0;
        if (settings != 0 && localSlot >= 0) {
            state = settings->slot_states[localSlot] == 6;
        }
        ready = state;
    }

    mp_menu_footer_centre_set(screen, ready ? text_get(0x16D9) : text_get(0x1102), 0x706EC8FF, 1.0f, 1.0f);

    if (screen->unk_2BC > 0xC8 && !ready) {
        f32 pulse = fast_sin((f32)((screen->unk_2BC - 0xC8) % 45) / 45.0f * 6.2831855f - 3.1415927f);
        s32 color = colour_lerp(pulse * 0.5f + 0.5f, 0x706EC8FF, -1);
        gui_element_set_colour(mp_footer_centre_element, color);
    } else if (screen->unk_2BC == 0) {
        gui_element_set_colour(mp_footer_centre_element, 0x706EC8FF);
    }
}
/* localdecomp:end func_L39_006C2C40 */

/* localdecomp:start func_L39_006C30A0 */
extern u8 *mp_lobby_context;
__asm__(".extern D_L39_00240640, 16");
extern s32 mp_slot_update_channel;
__asm__(".extern D_L39_00241170, 16");
extern s32 mp_local_player_pads[] __attribute__((section(".sdata")));
extern u8 mp_controllers[];
extern struct MpMenuManager *mp_menu_manager;
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern s32 level_sound_play_now(s32, s32, s32);
extern void mp_menu_run_invite_screen(void *, void *, s32, s32);
extern void mp_staging_edit_player(struct MpStagingScreen *, s32, s32);
extern void mp_staging_request_slot_change(struct MpStagingScreen *, s32, s32);
extern s32 mp_staging_local_player(void *, s32, s32 *);
extern void mp_room_slot_update(void *, s32, void *, s32, s32, s32, void *);

/* the game-state block at `mp_network_state` */
typedef struct {
    s32 network;
    s32 connection;
    u8 pad8[0x160];
    u8 isHost;
    u8 pad169[0x640 - 0x169];
    s32 msg[8];     /* 0x640: pending message target per slot, -1 = none */
    s32 msgArg[8];  /* 0x660 */
    s32 hasNotice;
    s32 noticeState;
    u32 noticePlayer;
} StagingNetworkData;


/* Return the network state for the current match. */
static __inline__ StagingNetworkData *game_006C30A0(void) {
    return (StagingNetworkData *)&mp_network_state;
}

/*
 * Count ready slots for the host, service slot notices and check local controllers. Return 1 when
 * a change consumes the update, otherwise 0.
 */
s32 mp_staging_update_ready(struct MpStagingScreen *screen) {
    void *game = ((struct MpLobbyContext *)mp_lobby_context)->games;
    s32 i;
    s32 localIndex;
    s32 slot;
    struct MpStagingUpdateReadyController *pad;

    if (mp_match_settings_ptr == 0) {
        return 0;
    }
    if (game_006C30A0()->isHost != 0) {
            /* Slot zero belongs to the host. Other slots count only in state 6. */
            s32 readyCount = 1;
            s32 j;
            for (j = 1; j < 8; j++) {
                s32 *entry = &game_006C30A0()->msg[j];
                struct MpMatchSettings *settings;
                if (*entry != -1) {
                    StagingPlayerData update;
                    update.state = game_006C30A0()->msgArg[j];
                    update.player = 0;
                    update.flags = 0;
                    update.localIndex = 0;
                    dme_send_app(0x50, game_006C30A0()->connection, *entry, mp_slot_update_channel, 0x20, &update);
                    *entry = -1;
                }
                settings = mp_match_settings_ptr;
                if (settings->clients[j] != -1 && settings->slot_states[j] == 6) {
                    readyCount++;
                }
            }
            screen->unk_2A8 = readyCount == mp_match_settings_ptr->player_count;
    }
    if (screen->action != 0) {
        if (game_006C30A0()->hasNotice != 0) {
            if (game_006C30A0()->noticeState == 2) {
                switch (screen->action) {
                case 1:
                    mp_staging_edit_player(screen, mp_staging_local_row(screen, 0), 0);
                    break;
                case 3:
                    mp_staging_edit_player(screen, mp_staging_local_row(screen, 1), 1);
                    break;
                case 2:
                    mp_staging_edit_player(screen, mp_staging_local_row(screen, 1), 0);
                    break;
                case 4:
                    mp_menu_run_invite_screen(mp_menu_manager, mp_staging_empty_text, 3, screen->unk_2CC - 1 < 2);
                    break;
                case 5:
                    break;
                }
            }
            screen->action = 0;
            game_006C30A0()->hasNotice = 0;
        }
    } else {
        if (game_006C30A0()->hasNotice != 0 && game_006C30A0()->noticeState == 4) {
            u32 port = game_006C30A0()->noticePlayer;
            if (port < 2) {
                *((u8 *)screen + port + 0x2C8) = 1;
            }
            game_006C30A0()->hasNotice = 0;
        }
    }
    for (i = 0; i < 8; i++) {
        localIndex = -1;
        mp_staging_local_player(screen, i, &localIndex);
        slot = mp_staging_row_to_slot(screen, i);
        if (localIndex < 0 || slot < 0) {
            continue;
        }
        if (localIndex == 0) {
            if (mp_local_player_pads[0] == 0) {
                mp_local_player_pads[0] = (s32)mp_controllers;
            }
            pad = (struct MpStagingUpdateReadyController *)mp_local_player_pads[localIndex];
        } else {
            if (mp_local_player_pads[localIndex] != 0 && ((u8 *)mp_local_player_pads[localIndex])[0x558] == 0) {
                struct MpMatchSettings *settings = mp_match_settings_ptr;
                s16 *states = settings->slot_states;
                s16 *entry = &states[slot];
                if (*entry == 6) {
                    if (game_006C30A0()->isHost != 0) {
                        *entry = 0;
                        mp_room_slot_update(game, localIndex, settings->names[slot], settings->skins[slot], settings->teams[slot], 0, settings->clan_tags[slot]);
                    } else {
                        mp_staging_request_slot_change(screen, 5, localIndex);
                    }
                }
                mp_local_player_pads[localIndex] = 0;
            }
            if (mp_local_player_pads[localIndex] == 0) {
                s32 port;
                for (port = 0; port < 8; port++) {
                    struct MpStagingUpdateReadyController *controller = (struct MpStagingUpdateReadyController *)(mp_controllers + port * 0x5C0);
                    if ((controller->unk_558 != 0 && (controller->unk_1C4 & 0x20)) || (controller->unk_1C4 & 0x40)) {
                        s32 found = 0;
                        s32 j;
                        for (j = 0; j < 4; j++) {
                            if (mp_local_player_pads[j] == (s32)controller) {
                                found = 1;
                                break;
                            }
                        }
                        if (!found) {
                            mp_local_player_pads[localIndex] = (s32)(mp_controllers + port * 0x5C0);
                            break;
                        }
                    }
                }
            }
            pad = (struct MpStagingUpdateReadyController *)mp_local_player_pads[localIndex];
        }
        if (pad == 0) {
            continue;
        }
        if (pad->unk_1C4 & 0x20) {
            struct MpMatchSettings *settings;
            s16 *entry;
            s16 *states;
            level_sound_play_now(4, 0, 0);
            settings = mp_match_settings_ptr;
            states = settings->slot_states;
            entry = &states[slot];
            if (*entry == 6) {
                if (game_006C30A0()->isHost != 0) {
                    *entry = 0;
                    mp_room_slot_update(game, localIndex, settings->names[slot], settings->skins[slot], settings->teams[slot], 0, settings->clan_tags[slot]);
                } else {
                    mp_staging_request_slot_change(screen, 5, localIndex);
                }
            } else {
                *entry = 6;
                mp_room_slot_update(game, localIndex, settings->names[slot], settings->skins[slot], settings->teams[slot], 6, settings->clan_tags[slot]);
            }
        }
        if (localIndex > 0 && (pad->unk_1C4 & 0x40)) {
            struct MpMatchSettings *settings = mp_match_settings_ptr;
            s16 *states = settings->slot_states;
            s16 *entry = &states[slot];
            if (*entry != 6) {
                mp_staging_edit_player(screen, i, 0);
            } else if (game_006C30A0()->isHost != 0) {
                *entry = 0;
                mp_room_slot_update(game, localIndex, settings->names[slot], settings->skins[slot], settings->teams[slot], 0, settings->clan_tags[slot]);
                mp_staging_edit_player(screen, i, 0);
            } else {
                mp_staging_request_slot_change(screen, 2, localIndex);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006C30A0 */

/* localdecomp:start func_L39_006C3670 */
extern u8 mp_game_options_word[];
extern s32 mp_game_settings_extract_option(s32, s32);
extern void mp_game_settings_insert_option(s32, void *, s32);

/* As host, average the occupied slots' skill icons and preserve the upper flag in setting 3. */
void mp_staging_update_skill(void) {
    struct MpStagingUpdateSkillNetwork *network = (struct MpStagingUpdateSkillNetwork *)&mp_network_state;
    s32 sum;
    s32 players;
    s32 i;
    s32 upperRange;
    s32 average;
    if (network->unk_168 == 0 || mp_match_settings_ptr_sda == 0) {
        return;
    }
    sum = 0;
    players = 0;
    upperRange = mp_game_settings_extract_option(3, network->unk_5F4) >= 8;
    for (i = 0; i < 8; i++) {
        struct MpMatchSettings *settings = mp_match_settings_ptr_sda;
        if (settings->clients[i] != -1) {
            players++;
            sum += mp_skill_icon_count(settings->ratings[i], settings->deviations[i]);
        }
    }
    if (players > 0) {
        average = (f32)sum / (f32)players;
        mp_game_settings_insert_option(3, mp_game_options_word, upperRange ? average + 8 : average);
    }
}
/* localdecomp:end func_L39_006C3670 */

/* localdecomp:start func_L39_006C3778 */
extern u8 *mp_menu_manager_sda;
extern s32 *mp_local_player_count;
extern s32 mp_menu_message_box(void *, void *, s32, s32, s32, f32);
extern s32 mp_game_leave(void *);
extern void mp_city_set_channel(void *, s32);
extern void music_play_random_mp(s32, s32, s32);


/*
 * Optionally confirm departure and leave for the hub or city. Return 0 for cancellation or an
 * unforced failure, 1 on exit.
 */
s32 mp_staging_leave(void *screen, s32 force, s32 confirm, s32 messageId) {
    void *game = ((struct MpLobbyContext *)mp_lobby_context)->games;
    s32 channel;

    if (confirm != 0) {
        struct MpMenuManager *manager = mp_menu_manager;
        if (mp_menu_message_box(manager, mp_staging_empty_text, text_get(0x1643), 3, 0, 0.6f) != 1) {
            return 0;
        }
    }
    if (mp_game_leave(game) == 0 && force == 0) {
        return 0;
    }
    *mp_local_player_count = 1;
    if (messageId >= 0) {
        struct MpMenuManager *manager = mp_menu_manager_sda;
        mp_menu_message_box(manager, mp_staging_empty_text, text_get(messageId), 4, 0, 0.6f);
    }
    channel = *((MpLobbyContextData *)mp_lobby_context)->unk_4C;
    if (channel == -1) {
        mp_menu_manager->goto_id = 0x19;
    } else {
        mp_city_set_channel(((struct MpMenuManager *)mp_menu_manager_sda)->screens[31], channel);
        mp_menu_manager->goto_id = 0x1F;
    }
    music_play_random_mp(0, 0, 0x400);
    music_play_random_mp(0, 0, 0x400);
    return 1;
}
/* localdecomp:end func_L39_006C3778 */

/* localdecomp:start func_L39_006C38E0 */
extern s32 mp_local_profile_indices[] __attribute__((section(".sdata")));
extern struct MpPlayerProfiles mp_player_profiles[];
extern f32 mp_staging_side_column_x;
extern s32 mp_menu_run_team_skin_picker(void *, s32 *, s32 *, s32, s32, s32, s32, s32, f32, f32);

/*
 * Open the team and skin picker for a local row, respecting profile unlocks, and send the
 * resulting slot update.
 */
void mp_staging_edit_player(struct MpStagingScreen *screen, s32 row, s32 useLocalPad) {
    s32 localIndex;
    s32 newTeam;
    s32 newSkin;
    void *game;
    s32 matchSlot;
    s32 teamCount;
    s32 controller;
    s32 allowTeam;
    s32 player;
    struct MpPlayerProfiles *profile;
    s32 team;
    s32 skin;

    if (mp_match_settings_ptr == 0) {
        return;
    }
    game = ((struct MpLobbyContext *)mp_lobby_context)->games;
    matchSlot = mp_staging_row_to_slot(screen, row);
    mp_staging_local_player(screen, row, &localIndex);
    team = mp_match_settings_ptr->teams[matchSlot];
    skin = mp_match_settings_ptr->skins[matchSlot];
    player = localIndex;
    *((u8 *)screen + player + 0x2C8) = 0;
    newTeam = team;
    newSkin = skin;
    controller = 0;
    teamCount = 2;
    if (mp_match_settings_ptr->mode == 2) {
        teamCount = 8;
    }
    if (player > 0 && useLocalPad == 0) {
        controller = mp_local_player_pads[player];
    }
    profile = &mp_player_profiles[mp_local_profile_indices[localIndex]];
    allowTeam = screen->allow_team;
    if (screen->unk_2CC == 2) {
        allowTeam = 0;
    }
    mp_menu_run_team_skin_picker(mp_menu_manager, &newTeam, &newSkin, controller, teamCount, allowTeam, profile->unlocks >> 7, (profile->unlocks >> 6) & 1,
                      mp_staging_side_column_x, 0.6708889f);
    if (localIndex >= 0) {
        struct MpMatchSettings *settings = mp_match_settings_ptr;
        settings->teams[matchSlot] = newTeam;
        settings->skins[matchSlot] = newSkin;
        mp_room_slot_update(game, localIndex, settings->names[matchSlot], settings->skins[matchSlot], settings->teams[matchSlot], settings->slot_states[matchSlot], settings->clan_tags[matchSlot]);
    }
}
/* localdecomp:end func_L39_006C38E0 */

/* localdecomp:start func_L39_006C3AA8 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00249570, 16");
__asm__(".extern D_L39_00249550, 16");

typedef struct StagingWidgetMethods16 {
    u8 pad0[0x24];
    void (*setText)(void *, void *);
    u8 pad28[0xDC - 0x28];
    void (*setImage)(void *, s32);
} StagingWidgetMethods16;

typedef struct StagingWidget17 {
    u8 pad0[0x60];
    StagingWidgetMethods16 *methods;
} StagingWidget17;


extern u8 *mp_lobby_context_sda;
extern u8 mp_staging_notice_number_format[];
extern u8 mp_current_game_name[];
extern struct MpRecentPlayers mp_recent_players[];

extern s32 net_get_world_id(void);
extern struct MpStagingRefreshListing *mp_game_get_info(void *, s32);
extern void *mp_game_settings_create(void *object);
extern void mp_game_settings_unpack(void *, void *);
extern s32 mp_game_settings_get(s32 *a0, s32 a1);
extern void mp_game_settings_dispose(void *object, s32 flags);
extern void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
extern s32 mp_strlen(u8 *);
extern void text_from_utf8_n(u8 *, u8 *, s32);
extern void fast_mem_zero(void *, s32);
extern u8 *mp_strncpy(void *, void *, s32);
extern void mp_player_lookup_send_private(void *, s32, u8 *, s32);

/* Fetch and display the current game title, map and mode. Notify recent players about a rematch. */
void mp_staging_refresh_match(struct MpStagingRefreshScreen *screen) {
    s32 settings[0x1E0 / 4];
    struct MpStagingRefreshListing *listing;
    u8 *end;
    void *modeName;
    s32 mapNumber;
    s32 i;
    void *game;

    if ((screen->unk_2B5 || ((u8 *)screen)[0x2B4]) && mp_match_settings_ptr_sda != 0) {
        game = ((struct MpLobbyContext *)mp_lobby_context_sda)->games;
        listing = mp_game_get_info(game, net_get_world_id());
        if (listing != 0 && listing->unk_18 == 0) {
            mp_game_settings_create(settings);
            mp_game_settings_unpack(settings, listing);
            screen->unk_2B5 = 0;
            mp_menu_row_bars_set(screen, 1, mp_game_settings_get(settings, 1), 0x332299DE, 0.5f, 0.48677778f, 0.045777798f, 0.805f);
            screen->unk_2CC = mp_game_settings_get(settings, 0xC);
            screen->unk_2D0 = mp_game_settings_get(settings, 3);
            screen->unk_2D4 = mp_game_settings_get(settings, 0xF) * 5;
            screen->state = mp_game_settings_get(settings, 0x11);
            screen->unk_2E4 = mp_game_settings_get(settings, 0x13) == 0;
            screen->unk_2E5 = mp_game_settings_get(settings, 0x14) == 1;
            screen->unk_2E8 = mp_game_settings_get(settings, 0x15) * 5;
            screen->unk_2EC = mp_game_settings_get(settings, 0x17);
            screen->unk_2F0 = mp_game_settings_get(settings, 0x18);
            screen->unk_302 = mp_game_settings_get(settings, 0x19) == 1;
            screen->unk_300 = mp_game_settings_get(settings, 0x1A) == 1;
            screen->unk_301 = mp_game_settings_get(settings, 0x1B) == 1;
            screen->unk_303 = mp_game_settings_get(settings, 0x1C) == 1;
            screen->unk_2F4 = mp_game_settings_get(settings, 0x16) == 1;
            screen->unk_2D8 = mp_game_settings_get(settings, 4) == 0;
            screen->unk_2D9 = mp_game_settings_get(settings, 5) == 0;
            screen->unk_2DA = mp_game_settings_get(settings, 6) == 0;
            screen->unk_2DB = mp_game_settings_get(settings, 7) == 0;
            screen->unk_2DC = mp_game_settings_get(settings, 8) == 0;
            screen->unk_2DD = mp_game_settings_get(settings, 9) == 0;
            screen->unk_2DE = mp_game_settings_get(settings, 0xA) == 0;
            screen->unk_2DF = mp_game_settings_get(settings, 0xB) == 0;
            screen->unk_2F8 = mp_game_settings_get(settings, 1);
            mapNumber = mp_game_settings_get(settings, 0x10);
            {
                void *names[10] = {
                    (void *)text_get(0xBB1), (void *)text_get(0xBB2), (void *)text_get(0xDA),
                    (void *)text_get(0xBB4), (void *)text_get(0xD8), (void *)text_get(0xD4),
                    (void *)text_get(0x18C4), (void *)text_get(0x18C5), (void *)text_get(0x18C6),
                    (void *)text_get(0x18C7),
                };
                ((struct StagingWidget17 *)screen->unk_114)->methods->setText(screen->unk_114, names[(mapNumber - 1) % 10]);
                {
                    u8 text[0x20];

                    modeName = (void *)text_get(0x1328);
                    switch (screen->state) {
                    case 0:
                        modeName = (void *)text_get(0x1024);
                        break;
                    case 1:
                        modeName = (void *)text_get(0x10E2);
                        break;
                    case 2:
                        if (mp_match_settings_ptr_sda->options.team_play) {
                            modeName = (void *)text_get(0x162A);
                        } else {
                            modeName = (void *)text_get(0x1026);
                        }
                        break;
                    }
                    ((struct StagingWidget17 *)screen->unk_118)->methods->setText(screen->unk_118, modeName);
                    listing->unk_146 = 0;
                    end = &(&listing->unk_1C[280])[mp_strlen(&listing->unk_1C[280]) - 1];
                    while ((u8 *)&listing->unk_1C[280] < end && *end == ' ') {
                        end--;
                    }
                    end[1] = 0;
                    text_from_utf8_n(text, &listing->unk_1C[280], mp_strlen(&listing->unk_1C[280]));
                    ((struct StagingWidget17 *)screen->unk_110)->methods->setText(screen->unk_110, text);
                    fast_mem_zero(mp_current_game_name, 0x40);
                    mp_strncpy(mp_current_game_name, &listing->unk_1C[280], 0x11);
                    /* KEPT: the name is at 0xBE of the network state and this word at 0x604. The code reaches
                       the word from the name, so it was one struct. */
                    *(s32 *)(mp_current_game_name + 0x546) = listing->unk_180;
                    ((struct StagingWidget17 *)screen->unk_128)->methods->setImage(screen->unk_128, mapNumber + 0x24);
                    if (screen->unk_2B4) {
                        s32 worldId = net_get_world_id();
                        s32 field = listing->unk_188;
                        u8 message[0x50];

                        for (i = 0; i < 11; i++) {
                            if (mp_recent_players[i].unk_04 == 1) {
                                message[0] = 'N';
                                mp_sprintf(message + 1, mp_staging_notice_number_format, worldId);
                                mp_sprintf(message + 9, mp_staging_notice_number_format, field);
                                mp_player_lookup_send_private(((struct MpLobbyContext *)mp_lobby_context)->accounts, mp_recent_players[i].id, message, 1);
                            }
                        }
                        screen->unk_2B4 = 0;
                    }
                }
            }
            mp_game_settings_dispose(settings, 2);
        } else {
            ((struct StagingWidget17 *)screen->unk_110)->methods->setText(screen->unk_110, mp_staging_empty_text);
        }
    }
}
/* localdecomp:end func_L39_006C3AA8 */
