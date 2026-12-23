#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_staging_input.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void mp_menu_destroy(void *, s32);
void mp_menu_slot_pop(void);
void mp_menu_close(void *);

/* localdecomp:start func_L39_006C1730 */
__asm__(".extern D_L39_00247914, 16");
__asm__(".extern D_L39_00241640, 16");
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_001DC204_sda, 4");

typedef struct StagingAccountIdData {
    u8 pad[0x1C];
    s32 accountId;
} StagingAccountIdData;

typedef struct StagingHeaderData {
    s32 header;
    s32 count;
    StagingAccountIdData **records;
} StagingHeaderData;

typedef struct StagingActiveData {
    u8 active;
    u8 pad1[3];
    s32 currentGroup;
    u8 pad8[0x20];
    StagingHeaderData items[1];
} StagingActiveData;

typedef struct StagingIgnoreListData {
    u8 pad[0x40];
    StagingActiveData *ignoreList;
} StagingIgnoreListData;

typedef struct StagingClientsData {
    char name[8][16];
    u8 pad80[0x60];
    s16 clients[8];
    s16 slotStates[8];
    u8 pad100[0x50];
    s32 accountIds[8];
    s32 matchField;
    s32 startTime;
} StagingClientsData;

typedef struct StagingOverlaysData {
    u8 pad0[0x110];
    s32 overlays[0x40];
    u8 pad210[0x64];
    s32 top;
} StagingOverlaysData;

typedef struct StagingClockData {
    u8 pad0[0x128];
    s32 clock;
    s32 matchState;
    s32 playerCount;
    s32 roomLimit;
    s32 reservedA;
    s32 reservedB;
    u8 pad140[0x28];
    u8 isHost;
    u8 hostChanged;
    u8 pad16A[0x182];
    s32 leaveFlag;
    u8 pad2F0[0x304];
    s32 options;
} StagingClockData;

typedef struct StagingWidgetMethods {
    u8 pad[0x30];
    void (*getPosition)(void *, s32 *, f32 *);
} StagingWidgetMethods;

typedef struct StagingWidget {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x58];
    StagingWidgetMethods *methods;
} StagingWidget;

typedef struct StagingScreen {
    u8 pad0[0x110];
    StagingWidget *items[0x37];
    u8 pad1EC[0xA4];
    s32 focus;
    u8 pad294[0x14];
    u8 canStart;
    u8 pad2A9[0xF];
    s32 pendingAction;
    s32 idleFrames;
    u8 pad2C0[0xC];
    s32 ruleSet;
    u8 pad2D0[4];
    s32 minutes;
    u8 weapons[8];
    s32 gameMode;
    u8 nodes;
    u8 teams;
    u8 pad2E6[2];
    s32 killLimit;
    s32 captures;
    s32 style;
    u8 pad2F4[0xC];
    u8 flag0;
    u8 flag1;
    u8 flag2;
    u8 flag3;
} StagingScreen;

extern StagingOverlaysData *mp_menu_manager;
extern StagingClientsData *mp_match_settings_ptr;
extern StagingIgnoreListData *mp_lobby_context;
extern StagingOverlaysData *mp_menu_manager_sda;
extern StagingClockData mp_network_state;
extern s32 net_client_index[];
extern u8 mp_staging_empty_text[];

extern void mp_staging_fill_rows(void *);
extern s32 mp_staging_leave(void *, s32, s32, s32);
extern void mp_staging_refresh_match(void *);
extern void mp_staging_update_actions(void *);
extern void mp_staging_update_skill(void *);
extern s32 mp_staging_check_clan(void *);
extern s32 mp_staging_update_ready(void *);
extern void mp_staging_start_match(void *);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_staging_local_player(void *, s32, s32 *);
extern s32 mp_staging_row_to_slot(void *, s32);
extern void mp_staging_request_team_change(void *, s32);
extern s32 text_get(s32);
extern s32 mp_menu_two_choice_popup(void *, s32, s32, s32);
extern s32 mp_menu_message_box(void *, s32, s32, s32, s32, f32);
extern void mp_menu_run_invite_screen(void *, void *, s32, s32);
extern void mp_menu_select_item(void *, s32, s32);
extern void mp_staging_edit_player(void *, s32, s32);
extern void mp_staging_request_slot_change(void *, s32, s32);
extern s32 mp_staging_local_row(void *, s32);
extern s32 mp_game_settings_extract_option(s32, s32);
extern void mp_game_settings_insert_option(s32, void *, s32);
extern s32 mp_menu_input(void *, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_menu_run_ctf_options(void *, s32, s32, s32, u8, s32, s32, u8 *, u8, u8, u8, u8, s32);
extern void int_approach(s32 *, s32, s32);
extern void voice_set_client_muted(s32, s32);
extern s32 mp_sprintf(char *, char *, ...);
extern void net_set_world_status(s32);
extern void net_destroy_game_settings(void);


/* mp_staging_input: (screen, event) Update players, mute ignored accounts and process team,
 * invite, ready and host actions. Transition to the map at the scheduled time. Return 1 for a
 * handled event, 0 otherwise. */
s32 mp_staging_input(StagingScreen *screen, s32 event) {
    s32 overlay;
    StagingOverlaysData *menuStack;
    StagingOverlaysData *manager;
    StagingOverlaysData *dialog;
    StagingActiveData *ignoreList;
    StagingHeaderData *group;
    s32 i;
    s32 slot;
    s32 item;
    s32 localRow;
    s32 state;
    s32 skill;
    s32 request;
    s32 localSlot;
    s32 j;
    s32 clientId;
    s32 row;
    s32 slotIndex;
    s32 choice;
    s32 localIndex;
    s32 first;
    s32 last;
    s32 flags;
    s32 commandArrows;
    s32 offset;
    f32 highlightY;
    char notice[0x100];

    manager = mp_menu_manager;
    if (manager->top >= 0) {
        overlay = manager->overlays[manager->top];
    } else {
        overlay = 0;
    }
    if (overlay != 0) {
        mp_staging_fill_rows(screen);
        return 1;
    }
    /* A host change invalidates the current staging room. */
    if (mp_network_state.hostChanged != 0 || mp_network_state.leaveFlag != 0) {
        mp_staging_leave(screen, 1, 0, -1);
        mp_network_state.hostChanged = 0;
        return 1;
    }
    if (event != 0) {
        screen->idleFrames = 0;
    } else {
        screen->idleFrames = screen->idleFrames + 1;
    }
    mp_staging_refresh_match(screen);
    mp_staging_update_actions(screen);
    mp_staging_fill_rows(screen);
    mp_staging_update_skill(screen);
    if (mp_staging_check_clan(screen) != 0) {
        return 1;
    }
    if (mp_match_settings_ptr != 0) {
        if (mp_match_settings_ptr->slotStates[0] < 7 && mp_staging_update_ready(screen) != 0) {
            return 1;
        }
        if (mp_match_settings_ptr->slotStates[0] >= 7
            && (mp_network_state.clock + 0x1388 < mp_match_settings_ptr->startTime
                || (mp_match_settings_ptr->slotStates[0] >= 7 && mp_network_state.clock >= mp_match_settings_ptr->startTime))) {
            mp_staging_start_match(screen);
            return 1;
        }
        for (slot = 0; slot < 8; slot++) {
            if (mp_match_settings_ptr->clients[slot] == net_client_index[0] && mp_match_settings_ptr->slotStates[slot] == 5) {
                mp_staging_leave(screen, 1, 0, 0x1600);
                return 1;
            }
        }
    }
    ignoreList = mp_lobby_context->ignoreList;
    group = 0;
    if (ignoreList->active != 0 && ignoreList->currentGroup >= 0) {
        group = &ignoreList->items[ignoreList->currentGroup];
    }
    do {
        if (group != 0) {
            if (mp_match_settings_ptr != 0) {
                for (i = 0; i < 8; i++) {
                    clientId = mp_match_settings_ptr->clients[i];
                    if (clientId >= 0) {
                        voice_set_client_muted(clientId, 0);
                        do {
                            for (j = 0; j < group->count; j++) {
                                if (mp_match_settings_ptr->accountIds[i] == group->records[j]->accountId) {
                                    voice_set_client_muted(clientId, 1);
                                    break;
                                }
                            }
                        } while (0);
                    }
                }
            }
        }
    } while (0);
    if (mp_match_settings_ptr != 0) {
        if (mp_match_settings_ptr->slotStates[0] >= 7) {
            return 1;
        }
    }
    if (event == 7 && mp_match_settings_ptr != 0) {
        level_sound_play_now(4, 0, 0);
        row = screen->focus - 15;
        if ((u32)row < 0x28 && screen->pendingAction == 0) {
            mp_staging_local_player(screen, row, &localIndex);
            slotIndex = mp_staging_row_to_slot(screen, row);
            if (mp_network_state.isHost != 0 && slotIndex >= 0 && localIndex < 0) {
                menuStack = mp_menu_manager_sda;
                if (screen->gameMode == 2) {
                    if (screen->teams == 0) {
                        choice = 1;
                    } else {
                        menuStack = mp_menu_manager;
                        choice = mp_menu_two_choice_popup(menuStack, text_get(0x16CB), text_get(0x15FE), 0);
                    }
                } else {
                    choice = mp_menu_two_choice_popup(menuStack, text_get(0x16CB), text_get(0x15FE), 0);
                }
                if (choice == 0) {
                    mp_staging_request_team_change(screen, row);
                    dialog = mp_menu_manager;
                    mp_menu_message_box(dialog, text_get(0x1720), (s32)mp_staging_empty_text, 4, 0, 0.6f);
                    return 1;
                }
                if (choice == 1) {
                    mp_sprintf(notice, (char *)text_get(0x15FF), mp_match_settings_ptr->name[slotIndex]);
                    dialog = mp_menu_manager;
                    if (mp_menu_message_box(dialog, (s32)notice, text_get(0x1031), 3, 0, 0.6f) == 1) {
                        mp_match_settings_ptr->slotStates[slotIndex] = 5;
                    }
                }
                return 1;
            } else if (mp_network_state.isHost != 0 && slotIndex < 0) {
                if (row - mp_network_state.playerCount >= mp_network_state.reservedA) {
                    int_approach(&mp_network_state.reservedB, 0, 1);
                } else {
                    int_approach(&mp_network_state.reservedA, 0, 1);
                }
                if (row >= mp_network_state.playerCount + mp_network_state.reservedA + mp_network_state.reservedB) {
                    mp_menu_select_item(screen, screen->focus - 1, 0);
                }
            } else if (slotIndex >= 0 && localIndex >= 0 && mp_match_settings_ptr->slotStates[0] < 7) {
                if (mp_match_settings_ptr->slotStates[slotIndex] == 0) {
                    mp_staging_edit_player(screen, row, 1);
                    return 1;
                } else if (mp_match_settings_ptr->slotStates[slotIndex] == 6) {
                    if (mp_network_state.isHost != 0) {
                        mp_match_settings_ptr->slotStates[slotIndex] = 0;
                        mp_staging_edit_player(screen, row, 1);
                        return 1;
                    }
                    if (localIndex == 0) {
                        request = 1;
                    } else {
                        request = 3;
                    }
                    mp_staging_request_slot_change(screen, request, localIndex);
                }
                return 1;
            }
        }
        if (screen->focus == 3 && screen->pendingAction == 0) {
            localRow = mp_staging_local_row(screen, 0);
            if (localRow >= 0) {
                localSlot = mp_staging_row_to_slot(screen, localRow);
                if (mp_network_state.isHost != 0 && localSlot >= 0) {
                    mp_match_settings_ptr->slotStates[localSlot] = 0;
                }
                if (mp_match_settings_ptr->slotStates[localSlot] == 0 && localSlot >= 0) {
                    mp_menu_run_invite_screen(mp_menu_manager, mp_staging_empty_text, 3, (u32)(screen->ruleSet - 1) < 2);
                    return 1;
                } else {
                    mp_staging_request_slot_change(screen, 4, 0);
                    return 1;
                }
            }
        }
        if (screen->focus == 5) {
            StagingOverlaysData *stack = mp_menu_manager;
            mp_menu_run_ctf_options(stack, screen->gameMode, screen->minutes, screen->killLimit, screen->nodes, screen->captures, screen->style, screen->weapons,
                              screen->flag0, screen->flag1, screen->flag2, screen->flag3, screen->teams);
            return 1;
        }
        if (screen->focus == 4 && mp_network_state.isHost != 0) {
            if (screen->canStart == 0) {
                return 1;
            }
            skill = mp_game_settings_extract_option(3, mp_network_state.options);
            if (skill < 8) {
                mp_game_settings_insert_option(3, &mp_network_state.options, skill + 8);
            }
            mp_match_settings_ptr->slotStates[0] = 7;
            mp_match_settings_ptr->startTime = mp_network_state.clock + 0xFA0;
            net_set_world_status(2);
            net_destroy_game_settings();
            return 1;
        }
    }
    if (event == 8) {
        StagingOverlaysData *stack = mp_menu_manager;
        mp_menu_run_ctf_options(stack, screen->gameMode, screen->minutes, screen->killLimit, screen->nodes, screen->captures, screen->style, screen->weapons,
                          screen->flag0, screen->flag1, screen->flag2, screen->flag3, screen->teams);
        return 1;
    }
    if (event == 5) {
        level_sound_play_now(0x17, 0, 0);
        mp_staging_leave(screen, 0, 1, -1);
        return 1;
    }
    if (mp_menu_input(screen, event) != 0) {
        return 1;
    }
    if ((u32)(screen->focus - 15) < 0x28) {
        screen->items[screen->focus]->methods->getPosition(screen->items[screen->focus], &offset, &highlightY);
        first = -1;
        last = -1;
        for (item = 15; item < 0x37; item++) {
            if ((state = screen->items[item]->state) == 3 || state == 4 || state == 5) {
                if (first == -1) {
                    first = item;
                }
                last = item;
            }
        }
        flags = screen->focus != first;
        if (screen->focus != last) {
            flags |= 2;
        }
        mp_menu_highlight_set(screen, flags, 3, 3, 0.5f, highlightY, 0.805f, 0.035f, 0.041f, 1.0f);
    } else {
        screen->items[screen->focus]->methods->getPosition(screen->items[screen->focus], &offset, &highlightY);
        first = -1;
        last = -1;
        for (item = 3; item < 5; item++) {
            if ((state = screen->items[item]->state) == 3 || state == 4 || state == 5) {
                if (first == -1) {
                    first = item;
                }
                last = item;
            }
        }
        commandArrows = screen->focus != first;
        if (screen->focus != last) {
            commandArrows |= 2;
        }
        mp_menu_highlight_set(screen, commandArrows, 3, 3, 0.287f, highlightY, 0.38f, 0.035f, 0.041f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_006C1730 */
