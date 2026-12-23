#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_local_players_poll_pads.h"

typedef struct {
    u8 pad0[0x20];
    void (*f20)(void *, s32, s32);
    u8 pad24[0x4C - 0x24];
    void (*f4C)(void *, s32, s32);
} MpStartWidgetMethods;
typedef struct {
    u8 pad0[0x60];
    MpStartWidgetMethods *vt;
} MpStartWidget;

/* localdecomp:start func_L39_006AE3D8 */
typedef struct {
    u8 pad0[0x1C4];
    s32 pressed;
    u8 pad1C8[0x558 - 0x1C8];
    u8 connected;
    u8 pad559[0x5C0 - 0x559];
} LocalPlayersPressedData;
typedef struct {
    u8 pad0[0x50];
    u8 flags : 6;
    u8 hasSkin18 : 1;
    u8 hasSkin21 : 1;
    u8 pad51[0x1F0 - 0x51];
} LocalPlayersFlagsData;
typedef struct {
    u8 names[8][16];
    u8 pad80[0x40];
    u16 skins[8];
    u16 teams[8];
    u8 padE0[0x180 - 0xE0];
    s32 mode;
    u8 pad184[0x19D - 0x184];
    s8 teamPlay;
} LocalPlayersSkinsData;
typedef struct {
    u8 pad0[0x2A8];
    s32 padPorts[4];
    s32 playersByPort[8];
    u8 active[4];
    u8 names[4][0x20];
    s32 skins[4];
    s32 teams[4];
    s32 profiles[4];
    s32 skinCount;
    s32 teamCount;
    s32 profileCount;
} LocalPlayersScreen;
extern LocalPlayersPressedData mp_controllers[];
extern LocalPlayersPressedData *mp_local_player_pads[4] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00241640, 16");
extern LocalPlayersSkinsData *mp_match_settings_ptr;
__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
extern LocalPlayersSkinsData *mp_match_settings_ptr_sda;
extern LocalPlayersFlagsData mp_player_profiles_006AE3D8[];
extern void mp_local_players_load_profiles_006AE3D8(LocalPlayersScreen *, s32, s32);
extern void mp_strcpy(u8 *, u8 *);
extern void mp_local_profile_assign(s32, s32);

/* mp_local_players_poll_pads: (screen) Process joins, departures and team, skin and profile
 * edits. Compact active players into match slots. */
void mp_local_players_poll_pads(LocalPlayersScreen *screen) {
    s32 player;
    s32 port;
    s32 slot;
    s32 profileIndex;
    s32 entry;
    s32 matchSlot;
    s32 count = 0;

    for (player = 0; player < 4; player++) {
        if (screen->active[player]) {
            LocalPlayersPressedData *pad = &mp_controllers[screen->padPorts[player]];
            count++;
            if ((pad->pressed & 0x10) || !pad->connected) {
                screen->active[player] = 0;
                count--;
                screen->playersByPort[screen->padPorts[player]] = -1;
                screen->padPorts[player] = -1;
            } else if (pad->pressed & 1) {
                s32 hasSkin21 = 0;
                s32 hasSkin18 = 0;
                if (screen->profiles[player] >= 0) {
                    hasSkin18 = mp_player_profiles_006AE3D8[screen->profiles[player]].hasSkin18;
                    hasSkin21 = mp_player_profiles_006AE3D8[screen->profiles[player]].hasSkin21;
                }
                screen->skins[player]--;
                /* Skins 18 and 21 require separate unlocks in the selected profile. */
                if (!hasSkin18 && screen->skins[player] == 0x12) {
                    screen->skins[player]--;
                }
                if (screen->skins[player] < 0) {
                    if (hasSkin21) {
                        screen->skins[player] = screen->skinCount - 1;
                    } else {
                        screen->skins[player] = screen->skinCount - 2;
                    }
                }
            } else if (pad->pressed & 2) {
                s32 hasSkin21 = 0;
                s32 hasSkin18 = 0;
                if (screen->profiles[player] >= 0) {
                    hasSkin18 = mp_player_profiles_006AE3D8[screen->profiles[player]].hasSkin18;
                    hasSkin21 = mp_player_profiles_006AE3D8[screen->profiles[player]].hasSkin21;
                }
                screen->skins[player]++;
                if (!hasSkin18 && screen->skins[player] == 0x12) {
                    screen->skins[player]++;
                }
                if (!hasSkin21 && screen->skins[player] == 0x15) {
                    screen->skins[player] = 0x16;
                }
                if (screen->skins[player] >= screen->skinCount) {
                    screen->skins[player] = 0;
                }
            } else if (pad->pressed & 4) {
                if (mp_match_settings_ptr->mode != 2 || mp_match_settings_ptr->teamPlay != 0) {
                    screen->teams[player]--;
                    if (screen->teams[player] < 0) {
                        screen->teams[player] = screen->teamCount - 1;
                    }
                }
            } else if (pad->pressed & 8) {
                if (mp_match_settings_ptr->mode != 2 || mp_match_settings_ptr->teamPlay != 0) {
                    screen->teams[player]++;
                    if (screen->teams[player] >= screen->teamCount) {
                        screen->teams[player] = 0;
                    }
                }
            } else if (pad->pressed & 0x8000) {
                screen->profiles[player]--;
                if (screen->profiles[player] < -1) {
                    screen->profiles[player] = screen->profileCount - 1;
                }
                mp_local_players_load_profiles_006AE3D8(screen, 0, player);
            } else if (pad->pressed & 0x2000) {
                screen->profiles[player]++;
                if (screen->profiles[player] >= screen->profileCount) {
                    screen->profiles[player] = -1;
                }
                mp_local_players_load_profiles_006AE3D8(screen, 0, player);
            }
        }
    }
    if (count < 4) {
        for (port = 0; port < 8; port++) {
            if (screen->playersByPort[port] < 0) {
                LocalPlayersPressedData *pad = &mp_controllers[port];
                if (pad->connected && (pad->pressed & 0x20)) {
                    for (slot = 0; slot < 4; slot++) {
                        if (!screen->active[slot]) {
                            break;
                        }
                    }
                    screen->active[slot] = 1;
                    screen->padPorts[slot] = port;
                    screen->playersByPort[port] = slot;
                    count++;
                }
            }
        }
    }
    profileIndex = 0;
    for (entry = 0; entry < 4; entry++) {
        if (screen->active[entry]) {
            LocalPlayersSkinsData *network = mp_match_settings_ptr_sda;
            mp_local_player_pads[profileIndex] = &mp_controllers[screen->padPorts[entry]];
            network->skins[profileIndex] = screen->skins[entry];
            network->teams[profileIndex] = screen->teams[entry];
            mp_strcpy(network->names[profileIndex], screen->names[entry]);
            if (screen->profiles[entry] >= 0) {
                mp_local_profile_assign(screen->profiles[entry], entry);
            }
            profileIndex++;
        }
    }
    for (matchSlot = profileIndex; matchSlot < 8; matchSlot++) {
        if (matchSlot < 4) {
            mp_local_player_pads[matchSlot] = 0;
        }
        mp_match_settings_ptr->skins[matchSlot] = 0;
        mp_match_settings_ptr->teams[matchSlot] = 0;
        mp_match_settings_ptr->names[matchSlot][0] = 0;
    }
    *mp_local_player_count = count;
}
/* localdecomp:end func_L39_006AE3D8 */

/* localdecomp:start func_L39_006AE8F8 */
typedef struct {
    s32 skin;
    u8 pad4[0x1D - 4];
    u8 name[0xEC - 0x1D];
    u8 occupied;
    u8 padED[0x1F0 - 0xED];
} LocalPlayersSkinData;
typedef struct {
    s32 suffixes[4];
} LocalPlayersSuffixesRef;
typedef struct {
    u8 pad0[0x2D8];
    u8 active[4];
    u8 names[4][0x20];
    s32 skins[4];
    u8 pad36C[0x10];
    s32 profiles[4];
    u8 pad38C[8];
    s32 profileCount;
} LocalPlayersScreen9;
extern LocalPlayersSkinData mp_player_profiles[];
extern u8 mp_local_player_name_format[];
extern LocalPlayersSuffixesRef mp_local_name_free_suffixes;
extern u8 mp_local_name_suffix_format[];
extern u8 *text_get(s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern u32 mp_strlen(u8 *);
extern void mp_strncpy(u8 *, u8 *, s32);
extern s32 mp_strcmp(u8 *, u8 *);

/* mp_local_players_load_profiles: (screen, all, player) Enumerate saved profiles or update one
 * player. Add a suffix when another local player uses the same name. */
void mp_local_players_load_profiles(LocalPlayersScreen9 *screen, s32 all, s32 player) {
    u8 candidate[32];
    s32 profileIndex = -1;
    s32 i;
    s32 profileSlot;
    s32 suffix;
    s32 other;
    s32 j;

    if (all) {
        for (i = 0; i < 4; i++) {
            if (screen->active[i] && screen->profiles[i] == -1) {
                mp_sprintf(screen->names[i], mp_local_player_name_format, text_get(0x1424), i + 1);
                screen->skins[i] = 0;
            }
        }
        for (j = 0; j < 8; j++) {
            /* Only occupied profile slots contribute a name to the selector. */
            if (mp_player_profiles[j].occupied) {
                profileIndex++;
            }
        }
        screen->profileCount = profileIndex + 1;
    }
    if (player != -1) {
        if (screen->profiles[player] == -1) {
            mp_sprintf(screen->names[player], mp_local_player_name_format, text_get(0x1424), player + 1);
            screen->skins[player] = 0;
        } else {
            for (profileSlot = 0; profileSlot < 8; profileSlot++) {
                if (mp_player_profiles[profileSlot].occupied) {
                    LocalPlayersSuffixesRef used = mp_local_name_free_suffixes;
                    profileIndex++;
                    for (suffix = 3; suffix >= 0; suffix--) {
                        if (suffix > 0) {
                            if (mp_strlen(mp_player_profiles[profileSlot].name) >= 14) {
                                mp_strncpy(candidate, mp_player_profiles[profileSlot].name, 16);
                                mp_sprintf(candidate + 13, mp_local_name_suffix_format, suffix + 1);
                            } else {
                                mp_sprintf(candidate, mp_local_player_name_format, mp_player_profiles[profileSlot].name, suffix + 1);
                            }
                        } else {
                            mp_strncpy(candidate, mp_player_profiles[profileSlot].name, 16);
                        }
                        candidate[15] = 0;
                        for (other = 0; other < 4; other++) {
                            if (mp_strcmp(candidate, screen->names[other]) == 0) {
                                used.suffixes[suffix] = 0;
                                other = 4;
                            }
                        }
                    }
                    if (screen->active[player] && screen->profiles[player] == profileIndex) {
                        for (other = 0; other < 4; other++) {
                            if (used.suffixes[other]) {
                                if (other > 0) {
                                    if (mp_strlen(mp_player_profiles[profileSlot].name) >= 14) {
                                        mp_strncpy(screen->names[player], mp_player_profiles[profileSlot].name, 16);
                                        mp_sprintf(screen->names[player] + 13, mp_local_name_suffix_format, other + 1);
                                    } else {
                                        mp_sprintf(screen->names[player], mp_local_player_name_format, mp_player_profiles[profileSlot].name, other + 1);
                                    }
                                } else {
                                    mp_strncpy(screen->names[player], mp_player_profiles[profileSlot].name, 16);
                                }
                                break;
                            }
                        }
                        screen->names[player][15] = 0;
                        screen->skins[player] = mp_player_profiles[profileSlot].skin;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006AE8F8 */

/* localdecomp:start func_L39_006AED18 */
__asm__(".extern D_L39_00241640, 16");
typedef struct {
    u8 pad0[0x20];
    void (*changeState)(void *, s32, s32);
    void (*setText)(void *, void *);
    u8 pad28[0x50 - 0x28];
    void (*setColor)(void *, u32);
} LocalPlayersWidgetMethods;
typedef struct {
    u8 pad0[0x60];
    LocalPlayersWidgetMethods *methods;
} LocalPlayersWidget;
typedef struct {
    u8 pad0[0x130];
    LocalPlayersWidget *objs[4][4];
    u8 pad170[0x2D8 - 0x170];
    u8 active[4];
    u8 names[4][0x20];
    s32 skins[4];
    s32 teams[4];
} LocalPlayersActiveData;
extern s32 mp_skin_name_text_ids[];
extern u32 team_color_rgba(s32);

/* mp_local_players_refresh_rows: (page) Update names, skin captions and colors and hide unused
 * player rows. */
void mp_local_players_refresh_rows(void *page) {
    LocalPlayersActiveData *screen = page;
    s32 i;
    LocalPlayersWidget **items;
    u8 *enabled;
    LocalPlayersWidget *widget;

    if (mp_match_settings_ptr == 0) {
        return;
    }
    i = 0;
    enabled = screen->active;
    items = screen->objs[0];
    for (; i < 4; i++) {
        if (enabled[i] != 0) {
            items[0]->methods->setText(items[0], screen->names[i]);
            items[0]->methods->changeState(items[0], 1, 0);
            items[8]->methods->changeState(items[8], 1, 0);
            items[4]->methods->changeState(items[4], 1, 0);
            items[12]->methods->changeState(items[12], 1, 0);
            widget = items[8];
            widget->methods->setColor(items[8], team_color_rgba(screen->teams[i]));
            items[4]->methods->setColor(items[4], 0x8066CCFF);
            widget = items[12];
            widget->methods->setText(items[12], text_get(mp_skin_name_text_ids[screen->skins[i]]));
        } else {
            items[0]->methods->changeState(items[0], 1, 0);
            widget = items[0];
            widget->methods->setText(items[0], text_get(0xFF3));
            items[8]->methods->changeState(items[8], 0, 0);
            items[4]->methods->changeState(items[4], 0, 0);
            items[12]->methods->changeState(items[12], 0, 0);
        }
        items++;
    }
}
/* localdecomp:end func_L39_006AED18 */

/* localdecomp:start func_L39_006AEF20 */
/* mp_local_players_enable_start: (screen) Restore the Start widget to its normal selectable
 * state. */
void mp_local_players_enable_start(u8 *screen) {
    MpStartWidget *widget = *(MpStartWidget **)(screen + 0x11C);
    widget->vt->f20(widget, 3, 0);
    widget = *(MpStartWidget **)(screen + 0x11C);
    widget->vt->f4C(widget, 0x40, 1);
}
/* localdecomp:end func_L39_006AEF20 */
