#include "common.h"

typedef struct {
    u8 pad0[0x20];
    void (*f20)(void *, s32, s32);
    u8 pad24[0x4C - 0x24];
    void (*f4C)(void *, s32, s32);
} VT_006AEF20;
typedef struct {
    u8 pad0[0x60];
    VT_006AEF20 *vt;
} OBJ_006AEF20;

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
extern LocalPlayersPressedData D_00225780[];
extern LocalPlayersPressedData *D_L39_00241170[4] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00241640, 16");
extern LocalPlayersSkinsData *D_L39_00241640;
__asm__(".extern D_L39_00241120, 16");
extern s32 *D_L39_00241120;
extern LocalPlayersSkinsData *D_001D5F30_sda;
extern LocalPlayersFlagsData D_001FC6B0_006AE3D8[];
extern void func_L39_006AE8F8_006AE3D8(LocalPlayersScreen *, s32, s32);
extern void func_001206F4(u8 *, u8 *);
extern void func_L39_0059A660(s32, s32);

/* mp_local_players_poll_pads: (screen) Process joins, departures and team, skin and profile
 * edits. Compact active players into match slots. */
void func_L39_006AE3D8(LocalPlayersScreen *screen) {
    s32 player;
    s32 port;
    s32 slot;
    s32 profileIndex;
    s32 entry;
    s32 matchSlot;
    s32 count = 0;

    for (player = 0; player < 4; player++) {
        if (screen->active[player]) {
            LocalPlayersPressedData *pad = &D_00225780[screen->padPorts[player]];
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
                    hasSkin18 = D_001FC6B0_006AE3D8[screen->profiles[player]].hasSkin18;
                    hasSkin21 = D_001FC6B0_006AE3D8[screen->profiles[player]].hasSkin21;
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
                    hasSkin18 = D_001FC6B0_006AE3D8[screen->profiles[player]].hasSkin18;
                    hasSkin21 = D_001FC6B0_006AE3D8[screen->profiles[player]].hasSkin21;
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
                if (D_L39_00241640->mode != 2 || D_L39_00241640->teamPlay != 0) {
                    screen->teams[player]--;
                    if (screen->teams[player] < 0) {
                        screen->teams[player] = screen->teamCount - 1;
                    }
                }
            } else if (pad->pressed & 8) {
                if (D_L39_00241640->mode != 2 || D_L39_00241640->teamPlay != 0) {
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
                func_L39_006AE8F8_006AE3D8(screen, 0, player);
            } else if (pad->pressed & 0x2000) {
                screen->profiles[player]++;
                if (screen->profiles[player] >= screen->profileCount) {
                    screen->profiles[player] = -1;
                }
                func_L39_006AE8F8_006AE3D8(screen, 0, player);
            }
        }
    }
    if (count < 4) {
        for (port = 0; port < 8; port++) {
            if (screen->playersByPort[port] < 0) {
                LocalPlayersPressedData *pad = &D_00225780[port];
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
            LocalPlayersSkinsData *network = D_001D5F30_sda;
            D_L39_00241170[profileIndex] = &D_00225780[screen->padPorts[entry]];
            network->skins[profileIndex] = screen->skins[entry];
            network->teams[profileIndex] = screen->teams[entry];
            func_001206F4(network->names[profileIndex], screen->names[entry]);
            if (screen->profiles[entry] >= 0) {
                func_L39_0059A660(screen->profiles[entry], entry);
            }
            profileIndex++;
        }
    }
    for (matchSlot = profileIndex; matchSlot < 8; matchSlot++) {
        if (matchSlot < 4) {
            D_L39_00241170[matchSlot] = 0;
        }
        D_L39_00241640->skins[matchSlot] = 0;
        D_L39_00241640->teams[matchSlot] = 0;
        D_L39_00241640->names[matchSlot][0] = 0;
    }
    *D_L39_00241120 = count;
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
extern LocalPlayersSkinData D_001FC6B0[];
extern u8 D_L39_00248BB0[];
extern LocalPlayersSuffixesRef D_L39_00248BB8;
extern u8 D_L39_00248BC8[];
extern u8 *func_00381FF0(s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern u32 func_00120884(u8 *);
extern void func_00120D28(u8 *, u8 *, s32);
extern s32 func_001205B0(u8 *, u8 *);

/* mp_local_players_load_profiles: (screen, all, player) Enumerate saved profiles or update one
 * player. Add a suffix when another local player uses the same name. */
void func_L39_006AE8F8(LocalPlayersScreen9 *screen, s32 all, s32 player) {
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
                func_00120048(screen->names[i], D_L39_00248BB0, func_00381FF0(0x1424), i + 1);
                screen->skins[i] = 0;
            }
        }
        for (j = 0; j < 8; j++) {
            /* Only occupied profile slots contribute a name to the selector. */
            if (D_001FC6B0[j].occupied) {
                profileIndex++;
            }
        }
        screen->profileCount = profileIndex + 1;
    }
    if (player != -1) {
        if (screen->profiles[player] == -1) {
            func_00120048(screen->names[player], D_L39_00248BB0, func_00381FF0(0x1424), player + 1);
            screen->skins[player] = 0;
        } else {
            for (profileSlot = 0; profileSlot < 8; profileSlot++) {
                if (D_001FC6B0[profileSlot].occupied) {
                    LocalPlayersSuffixesRef used = D_L39_00248BB8;
                    profileIndex++;
                    for (suffix = 3; suffix >= 0; suffix--) {
                        if (suffix > 0) {
                            if (func_00120884(D_001FC6B0[profileSlot].name) >= 14) {
                                func_00120D28(candidate, D_001FC6B0[profileSlot].name, 16);
                                func_00120048(candidate + 13, D_L39_00248BC8, suffix + 1);
                            } else {
                                func_00120048(candidate, D_L39_00248BB0, D_001FC6B0[profileSlot].name, suffix + 1);
                            }
                        } else {
                            func_00120D28(candidate, D_001FC6B0[profileSlot].name, 16);
                        }
                        candidate[15] = 0;
                        for (other = 0; other < 4; other++) {
                            if (func_001205B0(candidate, screen->names[other]) == 0) {
                                used.suffixes[suffix] = 0;
                                other = 4;
                            }
                        }
                    }
                    if (screen->active[player] && screen->profiles[player] == profileIndex) {
                        for (other = 0; other < 4; other++) {
                            if (used.suffixes[other]) {
                                if (other > 0) {
                                    if (func_00120884(D_001FC6B0[profileSlot].name) >= 14) {
                                        func_00120D28(screen->names[player], D_001FC6B0[profileSlot].name, 16);
                                        func_00120048(screen->names[player] + 13, D_L39_00248BC8, other + 1);
                                    } else {
                                        func_00120048(screen->names[player], D_L39_00248BB0, D_001FC6B0[profileSlot].name, other + 1);
                                    }
                                } else {
                                    func_00120D28(screen->names[player], D_001FC6B0[profileSlot].name, 16);
                                }
                                break;
                            }
                        }
                        screen->names[player][15] = 0;
                        screen->skins[player] = D_001FC6B0[profileSlot].skin;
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
extern s32 D_L39_004B14C0[];
extern u32 func_L39_0066C788(s32);

/* mp_local_players_refresh_rows: (page) Update names, skin captions and colors and hide unused
 * player rows. */
void func_L39_006AED18(void *page) {
    LocalPlayersActiveData *screen = page;
    s32 i;
    LocalPlayersWidget **items;
    u8 *enabled;
    LocalPlayersWidget *widget;

    if (D_L39_00241640 == 0) {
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
            widget->methods->setColor(items[8], func_L39_0066C788(screen->teams[i]));
            items[4]->methods->setColor(items[4], 0x8066CCFF);
            widget = items[12];
            widget->methods->setText(items[12], func_00381FF0(D_L39_004B14C0[screen->skins[i]]));
        } else {
            items[0]->methods->changeState(items[0], 1, 0);
            widget = items[0];
            widget->methods->setText(items[0], func_00381FF0(0xFF3));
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
void func_L39_006AEF20(u8 *screen) {
    OBJ_006AEF20 *widget = *(OBJ_006AEF20 **)(screen + 0x11C);
    widget->vt->f20(widget, 3, 0);
    widget = *(OBJ_006AEF20 **)(screen + 0x11C);
    widget->vt->f4C(widget, 0x40, 1);
}
/* localdecomp:end func_L39_006AEF20 */
