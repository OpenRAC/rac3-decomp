#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L39_006B2120 */
typedef struct OnlineWidget OnlineWidget;
typedef struct {
    u8 pad0[0x78];
    s32 (*choiceCount)(OnlineWidget *);
    u8 pad7C[0x88 - 0x7C];
    void (*setSelection)(OnlineWidget *, s32);
    s32 (*getSelection)(OnlineWidget *);
} OnlineWidgetMethods;
struct OnlineWidget {
    u8 pad0[0x60];
    OnlineWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    OnlineWidget *items[(0x290 - 0x110) / 4];
    s32 focus;
    u8 pad294[0x2B0 - 0x294];
    s32 lastAction;
    u8 pad2B4[0x494 - 0x2B4];
    s32 buddyCount;
} OnlineScreen;
void func_L39_0068B2F8();

/* mp_online_navigate: (screen, event) Switch focus between the actions and buddy list and wrap
 * at their ends. Return 1 for handled movement or 0 to delegate. */
s32 func_L39_006B2120(OnlineScreen *screen, s32 event) {
    if (event == 3 || event == 4) {
        if (screen->focus == 10) {
            func_L39_0068B2F8(screen, screen->lastAction, 0);
            return 1;
        }
        if (screen->buddyCount > 0) {
            func_L39_0068B2F8(screen, 10, 0);
            return 1;
        }
    }
    if (event == 1 && screen->focus == 0) {
        func_L39_0068B2F8(screen, 6, 0);
        return 1;
    }
    if (event == 2 && screen->focus == 6) {
        func_L39_0068B2F8(screen, 0, 0);
        return 1;
    }
    if (screen->focus == 10) {
        if (event == 1 && screen->items[screen->focus]->methods->getSelection(screen->items[screen->focus]) == 0) {
            screen->items[screen->focus]->methods->setSelection(screen->items[screen->focus], screen->buddyCount - 1);
            return 1;
        }
        if (event == 2 && screen->items[screen->focus]->methods->getSelection(screen->items[screen->focus]) ==
                             screen->items[screen->focus]->methods->choiceCount(screen->items[screen->focus]) - 1) {
            screen->items[screen->focus]->methods->setSelection(screen->items[screen->focus], 0);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006B2120 */

/* localdecomp:start func_L39_006B22B0 */
typedef struct {
    u8 pad0[0x199];
    u8 pending;
} OnlinePendingData;
typedef struct {
    u8 pad0[0x4C];
    OnlinePendingData *channels;
} OnlineChannelsData;

__asm__(".extern D_L39_0024D760_006B22B0, 16");
extern OnlineChannelsData *D_L39_0024D760_006B22B0;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void func_00195410(void);
void func_L39_006DC148(s32, s32);
s32 func_L39_006DAFC8(OnlinePendingData *);
s32 func_L39_006DB948(OnlinePendingData *, s32, s32, s32, s32);
void func_L04_00523E58(OnlinePendingData *);

/* mp_online_choose_channel: (screen, unused, channelOut, cityId) Wait up to 15 seconds for a
 * pending list, then try twice to find an available channel in the city. Return success. */
s32 func_L39_006B22B0(s32 screen, s32 unused, s32 channelOut, s32 cityId) {
    s32 ok = 1;
    OnlinePendingData *channels = D_L39_0024D760_006B22B0->channels;
    s32 i;

    {
        s32 startTime = (s32)func_00130760(func_0012DCB0(), 0x24000);
        while (channels->pending != 0) {
            func_00195410();
            if ((s32)func_00130760(func_0012DCB0(), 0x24000) - startTime > 15000) {
                ok = 0;
                break;
            }
        }
    }
    if (ok) {
        ok = ((s32 (*)(OnlinePendingData *, s32))func_L39_006DC148)(channels, cityId);
    }
    /* Retry the channel list once if the first pass finds no room. */
    for (i = 2; i != 0; i--) {
        if (ok) {
            ok = func_L39_006DAFC8(channels);
            if (ok) {
                s32 startTime = (s32)func_00130760(func_0012DCB0(), 0x24000);
                while (channels->pending != 0) {
                    func_00195410();
                    if ((s32)func_00130760(func_0012DCB0(), 0x24000) - startTime > 15000) {
                        ok = 0;
                        break;
                    }
                }
                if (ok) {
                    ok = func_L39_006DB948(channels, cityId, channelOut, -1, 0);
                    if (ok) {
                        break;
                    }
                }
            }
        }
    }
    func_L04_00523E58(channels);
    return ok;
}
/* localdecomp:end func_L39_006B22B0 */

/* localdecomp:start func_L39_006B2450 */
__asm__(".extern D_L39_00247914, 16");
extern s32 *D_L39_00247914;
extern char *D_001DC204_sda;
void func_L39_006BD408(s32);

/* mp_online_prepare_city: (screen, channel, openNow) Prepare the city screen and optionally
 * request it as the next page. Return 1. */
s32 func_L39_006B2450(s32 screen, s32 channel, s32 openNow) {
    func_L39_006BD408(D_L39_00247914[0xE0 / 4]);
    if (openNow != 0) {
        *(s32 *)(D_001DC204_sda + 0x284) = 0x1F;
    }
    return 1;
}
/* localdecomp:end func_L39_006B2450 */


/* localdecomp:start func_L39_006B2498 */
typedef struct {
    u8 pad0[0x2A8];
    s32 searchTime;
    s32 searchState;
    s32 lastAction;
    s32 mode;
    u8 query[0x1E0];
} OnlineScreen6;

typedef struct {
    u8 pad0[0x1C];
    s32 id;
    u16 min;
    u8 pad22[2];
    u16 max;
    u8 pad26[6];
    s32 version;
    u8 pad30[0x10];
    s32 flags;
    s32 type;
    s32 mode;
} OnlineData;

typedef struct {
    s32 unused;
    s32 count;
    OnlineData **entries;
} OnlineGroup;

typedef struct {
    u8 pad0[0x18];
    s32 selected;
    u8 busy;
    u8 pad1D[0xF];
    OnlineGroup groups[1];
} OnlineBrowser;

typedef struct {
    u8 pad0[0x70];
    OnlineBrowser *browser;
} OnlineHub;

typedef struct {
    u8 pad0[0xC];
    s32 clients;
    u8 pad10[0x78];
    f32 first[4];
    f32 second[4];
} OnlineGame;

extern OnlineHub *D_L39_0024D760;
__asm__(".extern D_L39_0024D760, 16");
extern OnlineGame D_L39_001A5CD0;
extern u8 D_L39_00248EA0[];
__asm__(".extern D_L39_00247914, 16");
extern s32 *D_L39_00247914;
extern char *D_001DC204_sda;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);

/* mp_online_quick_play: (screen) Ask for a mode and search for a suitable game by skill. Return
 * nonzero while busy or when the picker is canceled. */
s32 func_L39_006B2498(OnlineScreen6 *screen) {
    extern char *func_00381FF0(s32);
    extern s32 func_L39_00687800(void *, char *, char **, s32, s32);
    extern void func_L39_006CC188(void *);
    extern void func_L39_006CC8F0(void *, s32, s32, s32);
    extern s32 func_L39_006DF598(f32, f32);
    extern s32 func_L39_006CC930(void *);
    extern s32 func_L39_006D5AB8(OnlineBrowser *);
    extern void *func_L39_006CC120(void *);
    extern void func_L39_006CC158(void *, s32);
    extern s32 func_L39_006CCA88(void *, OnlineData *, s32);
    extern s32 func_L39_006CC238(s32, s32);
    extern void func_L39_006CC648(void *, OnlineData *);
    extern s32 func_L39_006CC350(void *, s32);
    extern s32 func_L39_006872E8(void *, char *, u8 *, s32, s32, f32);
    OnlineBrowser *browser = D_L39_0024D760->browser;

    if (screen->searchState == 1) {
        if (browser->busy == 0) {
            char *choices[4] = { func_00381FF0(0xFBF), func_00381FF0(0x1024), func_00381FF0(0x10E2), func_00381FF0(0x1026) };
            char *menu = D_001DC204_sda;
            char *title = func_00381FF0(0xFEA);
            s32 choice = func_L39_00687800(menu, title, choices, 4, 0);

            if (choice < 0) {
                screen->searchState = 0;
                return 1;
            }
            screen->mode = 3;
            func_L39_006CC188(screen->query);
            func_L39_006CC8F0(screen->query, 12, 2, 0);
            if (choice == 1) {
                func_L39_006CC8F0(screen->query, 17, 2, 0);
                screen->mode = 0;
            } else if (choice == 2) {
                func_L39_006CC8F0(screen->query, 17, 2, 1);
                screen->mode = 2;
            } else if (choice == 3) {
                func_L39_006CC8F0(screen->query, 17, 2, 2);
                screen->mode = 1;
            }
            func_L39_006CC8F0(screen->query, 3, 0, func_L39_006DF598(D_L39_001A5CD0.first[screen->mode], D_L39_001A5CD0.second[screen->mode]) + 2);
            func_L39_006CC930(screen->query);
            func_L39_006D5AB8(browser);
            screen->searchTime = (s32)func_00130760(func_0012DCB0(), 0x24000);
            screen->searchState = 2;
        } else {
            if ((s32)func_00130760(func_0012DCB0(), 0x24000) - screen->searchTime > 15000) {
                screen->searchState = 0;
            }
        }
        if (screen->searchState == 0) {
            u8 query[0x1E0];

            func_L39_006CC120(query);
            func_L39_006CC930(query);
            func_L39_006CC158(query, 2);
        }
    }
    if (screen->searchState == 2) {
        if (browser->busy == 0) {
            OnlineGroup *group = 0;

            if (browser->selected >= 0) {
                group = &browser->groups[browser->selected];
            }
            if (group) {
                s32 best = -1;
                s32 i = 0;
                OnlineData *selected = 0;
                s32 skill;

                screen->searchState = 0;
                skill = func_L39_006DF598(D_L39_001A5CD0.first[screen->mode], D_L39_001A5CD0.second[screen->mode]);
                for (; i < group->count; i++) {
                    OnlineData *entry = group->entries[i];
                    s32 id = entry->id;
                    s32 flags = entry->flags;
                    u16 min = entry->min;
                    u16 max = entry->max;
                    s32 type = entry->type;

                    if (id >= 0 && flags == 0 && max >= min + D_L39_001A5CD0.clients && type == 1 &&
                        func_L39_006CCA88(screen->query, entry, 0)) {
                        s32 delta = abs_asm(func_L39_006CC238(3, entry->version) - skill);

                        if (best == -1 || delta < best) {
                            best = delta;
                            selected = entry;
                            if (best == 0) {
                                break;
                            }
                        }
                    }
                }
                if (selected) {
                    u8 query[0x1E0];
                    s32 id = selected->id;
                    s32 flags = selected->flags;
                    s32 value;
                    s32 mode;
                    u8 *screenValue;
                    s32 *menu;

                    func_L39_006CC120(query);
                    func_L39_006CC648(query, selected);
                    screenValue = (u8 *)D_L39_00247914[0xA4 / 4];
                    value = func_L39_006CC350(query, 2);
                    mode = selected->mode;
                    menu = D_L39_00247914;
                    *(s32 *)(screenValue + 0x2A8) = id;
                    *(s32 *)(screenValue + 0x2AC) = flags;
                    *(s32 *)(screenValue + 0x2B0) = value;
                    *(s32 *)(screenValue + 0x2B4) = mode;
                    menu[0x284 / 4] = 16;
                    screen->searchState = 2;
                    func_L39_006CC158(query, 2);
                } else {
                    s32 *menu = D_L39_00247914;
                    char *message = func_00381FF0(0x1766);

                    func_L39_006872E8(menu, message, D_L39_00248EA0, 4, 0, 0.6f);
                }
            } else {
                s32 *menu = D_L39_00247914;
                char *message = func_00381FF0(0x1766);

                func_L39_006872E8(menu, message, D_L39_00248EA0, 4, 0, 0.6f);
                screen->searchState = 0;
            }
        } else {
            if ((s32)func_00130760(func_0012DCB0(), 0x24000) - screen->searchTime > 15000) {
                screen->searchState = 0;
            }
        }
        if (screen->searchState == 0) {
            u8 query[0x1E0];

            func_L39_006CC120(query);
            func_L39_006CC930(query);
            func_L39_006CC158(query, 2);
        }
    }
    return screen->searchState != 0;
}
/* localdecomp:end func_L39_006B2498 */
