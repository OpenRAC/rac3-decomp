#include "common.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void func_L39_006CC158(void *, s32);

/* declared by functions of L39_006BBB38.c, which this file was cut from */
extern u8 *D_L39_0024D760;
void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);
void func_L39_0068B2F8(void *, s32, s32);

/* localdecomp:start func_L39_006BBD80 */
/* the widgets' virtual methods, by the offset of their slot in the vtable */
typedef void (*VI_006BBD80)(void *, s32);
typedef void (*VII_006BBD80)(void *, s32, s32);
typedef void (*VS_006BBD80)(void *, char *);
typedef void (*VFF_006BBD80)(void *, f32, f32);
typedef void (*VPP_006BBD80)(void *, f32 *, f32 *);
typedef s32 (*GET_006BBD80)(void *);
typedef void (*VF_006BBD80)(void *, f32);

typedef struct CityWidget {
    u8 pad0[0x60];
    u8 *methods;
} CityWidget;

typedef struct CityScreen {
    u8 pad0[0x110];
    CityWidget *items[12];
    u8 pad140[0x150];
    s32 focus;          /* 0x290 */
    u8 pad294[0x14];
    s32 worldId;
    char title[0x44];    /* 0x2AC */
    s32 channelType;           /* 0x2F0 */
    s32 cityId;
    s32 channelIndex;
    s32 hasPrevious;
    s32 hasNext;
    s32 clanId;
    s32 opponentId;
    s32 challengeId;
    u8 pad310[0x4];
    u8 requestPlayers;
    u8 pad315[0xB];
    s32 count;          /* 0x320 */
    s32 ids[1];         /* 0x324, count entries */
    u8 pad328[0x7EDC];
    u8 requestGames;
    u8 pad8205[0x7];
    s32 gameCount;
    u8 *games[1];       /* 0x8210, one per list row */
    u8 pad8214[0x550];
    s32 selection;
} CityScreen;

__asm__(".extern D_L39_00249414, 4");
__asm__(".extern D_L39_00249418, 4");
__asm__(".extern D_L39_00249424, 4");
__asm__(".extern D_L39_0024942C, 4");
__asm__(".extern D_L39_00249430, 4");
__asm__(".extern D_L39_00249448, 4");
__asm__(".extern D_L39_0024944C, 4");
__asm__(".extern D_L39_00249450, 4");
extern f32 D_L39_00249414;
extern f32 D_L39_00249418;
extern f32 D_L39_00249424;
extern f32 D_L39_0024942C;
extern f32 D_L39_00249430;
extern f32 D_L39_00249448;
extern f32 D_L39_0024944C;
extern f32 D_L39_00249450;
__asm__(".extern D_L39_0024D760, 16");
extern u8 *D_L39_0024D760;
extern s32 *D_L39_00247914;
extern s32 D_L39_0024D158;
extern u32 D_L39_0024D15C[] __attribute__((section(".sdata")));
extern u8 D_001A5CD0[];
extern char D_L39_00249468[];
extern char D_L39_002494C8[];
extern char D_L39_002494D0[];
extern char D_L39_002494D8[];

extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_00195410(void);
extern s32 func_00120048(char *, char *, ...);
extern void *func_0011D534(void *, s32, s32);
extern s32 func_001205B0(char *, char *);
long func_L39_006BBBE0(void *);
void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);
void func_L39_0068B2F8(void *, s32, s32);
s32 func_L39_006BBC08(void *);
void func_L39_006BDCF0(void *);
void func_L39_006BDE00(void *);
void func_L39_006BE260(void *);
s32 func_L39_006DC3D0(void *, s32 *);
s32 func_L39_006DBD58(void *, s32, void *, void *);
void func_L39_006BD988(u8 *);
void func_L39_00689BD8(void *, char *);
s32 func_L39_006DB948(void *, s32, s32, s32, s32);
void func_L39_006BD408(void *, s32);
void func_L39_006BD788(void *);
s32 func_L39_00688340(s32, s32, s32);
s32 func_L39_0068AEF8(void *, s32);
void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
void func_L39_006B5288(void *, s32, s32);
u8 *func_L39_006DE380(void *, s32, s32);
void func_L39_0069B960(void *, s32, s32, s32, s32);
void func_L39_006A2138(void *, s32, s32);
s32 func_L39_006877B0(void *, s32);
s32 func_L39_00687450(void *, char *, char *, s32, s32, s32, s32);
s32 func_L39_006DA090(void *, char *);
void func_L39_0067F3B8(s32, char *);
s32 func_L39_006BDAB8(u8 *, s32, s32, s32);
s32 func_L39_006BDCC8(void);

/* mp_city_input: (page, event) Service the three live lists and channel changes. Route chat,
 * game selection, player details and the Create and Find commands. Return 1 for a handled
 * event, 0 otherwise. */
s32 func_L39_006BBD80(u8 *page, s32 event) {
    CityScreen *screen = (CityScreen *)page;
    char text[0x20];
    char entry[0x40];
    char message[0x70];
    s32 leaveStatus;
    s32 channel;
    s32 changeStatus;
    s32 newChannel;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 state;

    (*(VFF_006BBD80 *)(screen->items[11]->methods + 0x28))(screen->items[11], 0.885f, 0.173f);
    /* Wait for channel identification before polling the lists. */
    if (!func_L39_006BBBE0(screen)) {
        *(s32 *)((u8 *)D_L39_00247914 + 0x284) = 0x19;
        return 0;
    }
    if (!func_L39_006BBC08(screen)) {
        return 1;
    }
    func_L39_006BDCF0(screen);
    func_L39_006BDE00(screen);
    func_L39_006BE260(screen);

    if (screen->channelType != 0) {
        if (screen->channelType != 1) {
            (*(VII_006BBD80 *)(screen->items[5]->methods + 0x20))(screen->items[5], 0, 0);
            func_00120048(text, D_L39_002494C8, *(u8 **)(D_L39_0024D760 + 0x38) + 4);
        } else {
            u8 *channels = *(u8 **)(D_L39_0024D760 + 0x4C);
            (*(VII_006BBD80 *)(screen->items[5]->methods + 0x20))(screen->items[5], 3, 0);
            screen->channelIndex = func_L39_006DBD58(channels, screen->worldId, &screen->hasPrevious, &screen->hasNext);
            func_00120048(text, D_L39_002494D0, screen->title, screen->channelIndex + 1);
            func_L39_006BD988(page);
        }
        (*(VS_006BBD80 *)(screen->items[0]->methods + 0x24))(screen->items[0], text);
        (*(VI_006BBD80 *)(screen->items[0]->methods + 0x40))(screen->items[0], 2);
        func_L39_00689BD8(screen, screen->title);
    } else {
        if (func_L39_006DC3D0(*(u8 **)(D_L39_0024D760 + 0x4C), &leaveStatus)) {
            *(s32 *)((u8 *)D_L39_00247914 + 0x284) = 0x19;
        }
        return 1;
    }

    if (screen->focus == 0 && screen->channelType == 1 && screen->requestPlayers == 0 && screen->requestGames == 0) {
        channel = -1;
        (*(VII_006BBD80 *)(screen->items[1]->methods + 0x1C))(screen->items[1], screen->hasPrevious != 0, 0);
        (*(VII_006BBD80 *)(screen->items[2]->methods + 0x1C))(screen->items[2], screen->hasNext != 0, 0);
        if (screen->hasPrevious != 0 && event == 0xB) {
            u8 *browser = *(u8 **)(D_L39_0024D760 + 0x4C);
            u8 *games = *(u8 **)(D_L39_0024D760 + 0x70);
            s32 ok = 1;
            s32 start;

            browser[0x168] = 0;
            games[0x10] = 0;
            start = func_00130760(func_0012DCB0(), 0x24000);
            while (browser[0x199] && games[0x1C] && browser[0x15D]) {
                func_00195410();
                if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start >= 15001) {
                    ok = 0;
                    goto end1;
                }
            }
            end1:;
            if (ok) {
                if (func_L39_006DB948(browser, screen->cityId, (s32)&channel, screen->channelIndex, 0)) {
                    ((void (*)(void *, s32))func_L39_006BD408)(screen, channel);
                    func_L39_006BD788(screen);
                    *(s32 *)(D_001A5CD0 + 0x78) = channel;
                }
            }
            {
                s32 interval = 10000;
                u8 enabled = 1;
                browser[0x168] = enabled;
                *(s32 *)(browser + 0x16C) = interval;
                games[0x10] = enabled;
                *(s32 *)(games + 0x14) = interval;
            }
            return 1;
        }
        if (screen->hasNext != 0 && event == 0xC) {
            u8 *browser = *(u8 **)(D_L39_0024D760 + 0x4C);
            u8 *games = *(u8 **)(D_L39_0024D760 + 0x70);
            s32 ok = 1;
            s32 start;

            browser[0x168] = 0;
            games[0x10] = 0;
            start = func_00130760(func_0012DCB0(), 0x24000);
            while (browser[0x199] && games[0x1C] && browser[0x15D]) {
                func_00195410();
                if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start >= 15001) {
                    ok = 0;
                    goto end2;
                }
            }
            end2:;
            if (ok) {
                if (func_L39_006DB948(browser, screen->cityId, (s32)&channel, screen->channelIndex, 1)) {
                    ((void (*)(void *, s32))func_L39_006BD408)(screen, channel);
                    func_L39_006BD788(screen);
                    *(s32 *)(D_001A5CD0 + 0x78) = channel;
                }
            }
            {
                s32 interval = 10000;
                u8 enabled = 1;
                browser[0x168] = enabled;
                *(s32 *)(browser + 0x16C) = interval;
                games[0x10] = enabled;
                *(s32 *)(games + 0x14) = interval;
            }
            return 1;
        }
    } else {
        (*(VII_006BBD80 *)(screen->items[1]->methods + 0x20))(screen->items[1], 0, 0);
        (*(VII_006BBD80 *)(screen->items[2]->methods + 0x20))(screen->items[2], 0, 0);
    }

    if (event == 3 || event == 4) {
        state = screen->focus;
        if (state == 7) {
            if (screen->channelType != 2 && screen->channelType != 3) {
                func_L39_0068B2F8(screen, 0, 0);
            } else {
                func_L39_0068B2F8(screen, screen->selection, 0);
            }
        } else if (state == 9) {
            func_L39_0068B2F8(screen, screen->selection, 0);
        } else if (state == 0) {
            func_L39_0068B2F8(screen, 7, 0);
        } else if (state >= 4 && state <= 6) {
            screen->selection = state;
            func_L39_0068B2F8(screen, 9, 0);
        }
        func_L39_00688340(3, 0, 0);
        return 1;
    }

    if (screen->focus == 8) {
        if (event == 1 && (*(GET_006BBD80 *)(screen->items[8]->methods + 0x8C))(screen->items[8]) == 0) {
            return 1;
        }
        if (event == 2) {
            s32 selection = (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x8C))(screen->items[screen->focus]);
            if (selection == (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x78))(screen->items[screen->focus]) - 1) {
                return 1;
            }
        }
    }
    if (screen->focus == 10) {
        if (event == 1 && (*(GET_006BBD80 *)(screen->items[10]->methods + 0x8C))(screen->items[10]) == 0) {
            return 1;
        }
        if (event == 2) {
            s32 selection = (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x8C))(screen->items[screen->focus]);
            if (selection == (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x78))(screen->items[screen->focus]) - 1) {
                return 1;
            }
        }
    }

    if (event == 0xF) {
        s32 selection = (*(GET_006BBD80 *)(screen->items[3]->methods + 0x8C))(screen->items[3]);
        s32 rowCount = (*(GET_006BBD80 *)(screen->items[3]->methods + 0x78))(screen->items[3]);
        s32 pageValue = (*(GET_006BBD80 *)(screen->items[3]->methods + 0x74))(screen->items[3]);
        s32 last = rowCount - 1;
        s32 target = (selection / pageValue + 2) * pageValue - 1;
        (*(VI_006BBD80 *)(screen->items[3]->methods + 0x88))(screen->items[3], last < target ? last : target);
        return 1;
    }
    if (event == 0xE) {
        s32 selection = (*(GET_006BBD80 *)(screen->items[3]->methods + 0x8C))(screen->items[3]);
        s32 pageValue = (*(GET_006BBD80 *)(screen->items[3]->methods + 0x74))(screen->items[3]);
        s32 pageIndex = selection / pageValue;
        if (pageIndex == 0) {
            return 1;
        }
        (*(VI_006BBD80 *)(screen->items[3]->methods + 0x88))(screen->items[3], (pageIndex - 1) * pageValue);
        return 1;
    }
    if (event == 5) {
        state = screen->focus;
        if (state == 10) {
            func_L39_00688340(0x17, 0, 0);
            (*(VI_006BBD80 *)(screen->items[10]->methods + 0x80))(screen->items[10], 0);
            (*(VII_006BBD80 *)(screen->items[10]->methods + 0x20))(screen->items[10], 2, 0);
            func_L39_0068B2F8(screen, 9, 0);
            return 1;
        }
        if (state == 8) {
            func_L39_00688340(0x17, 0, 0);
            (*(VI_006BBD80 *)(screen->items[8]->methods + 0x80))(screen->items[8], 0);
            (*(VII_006BBD80 *)(screen->items[8]->methods + 0x20))(screen->items[8], 2, 0);
            func_L39_0068B2F8(screen, 7, 0);
            return 1;
        }
        if (screen->channelType == 2 || screen->channelType == 3) {
            if (*(u8 *)(*(u8 **)(D_L39_0024D760 + 0x38) + 0x34)) {
                *(s32 *)((u8 *)D_L39_00247914 + 0x284) = 9;
            } else {
                *(s32 *)((u8 *)D_L39_00247914 + 0x284) = 6;
            }
        } else {
            func_L39_00688340(0x17, 0, 0);
            if (func_L39_006DC3D0(*(u8 **)(D_L39_0024D760 + 0x4C), &changeStatus)) {
                *(s32 *)((u8 *)D_L39_00247914 + 0x284) = 0x19;
            }
            return 1;
        }
    }
    if (event == 7) {
        state = screen->focus;
        if (state == 9 && screen->count > 0) {
            func_L39_00688340(4, 0, 0);
            (*(VI_006BBD80 *)(screen->items[10]->methods + 0x80))(screen->items[10], 1);
            (*(VII_006BBD80 *)(screen->items[10]->methods + 0x20))(screen->items[10], 3, 0);
            func_L39_0068B2F8(screen, 10, 0);
            (*(VI_006BBD80 *)(screen->items[10]->methods + 0x84))(screen->items[10], 1);
            (*(VI_006BBD80 *)(screen->items[10]->methods + 0x88))(screen->items[10], 0);
            return 1;
        }
        if (state == 7 && screen->gameCount > 0) {
            func_L39_00688340(4, 0, 0);
            (*(VI_006BBD80 *)(screen->items[8]->methods + 0x80))(screen->items[8], 1);
            (*(VII_006BBD80 *)(screen->items[8]->methods + 0x20))(screen->items[8], 3, 0);
            (*(VI_006BBD80 *)(screen->items[10]->methods + 0x84))(screen->items[10], 1);
            func_L39_0068B2F8(screen, 8, 0);
            (*(VI_006BBD80 *)(screen->items[8]->methods + 0x88))(screen->items[8], 0);
            return 1;
        }
    }
    if (event == 1) {
        state = screen->focus;
        if (state == 7) {
            func_L39_00688340(3, 0, 0);
            func_L39_0068B2F8(screen, 9, 0);
            return 1;
        }
        if (state == 0) {
            func_L39_00688340(3, 0, 0);
            func_L39_0068B2F8(screen, 6, 0);
            return 1;
        }
        if (state == 4) {
            func_L39_00688340(3, 0, 0);
            if (screen->channelType != 2 && screen->channelType != 3) {
                func_L39_0068B2F8(screen, 0, 0);
            } else {
                func_L39_0068B2F8(screen, 6, 0);
            }
            return 1;
        }
        if (state == 9) {
            func_L39_00688340(3, 0, 0);
            func_L39_0068B2F8(screen, 7, 0);
            return 1;
        }
        if (state == 5) {
            func_L39_00688340(3, 0, 0);
            func_L39_0068B2F8(screen, 4, 0);
            return 1;
        }
        if (state == 6) {
            func_L39_00688340(3, 0, 0);
            if (screen->channelType != 1) {
                func_L39_0068B2F8(screen, 4, 0);
            } else {
                func_L39_0068B2F8(screen, 5, 0);
            }
            return 1;
        }
    }
    if (event == 2) {
        state = screen->focus;
        if (state == 7) {
            func_L39_00688340(3, 0, 0);
            func_L39_0068B2F8(screen, 9, 0);
            return 1;
        }
        if (state == 9) {
            func_L39_00688340(3, 0, 0);
            func_L39_0068B2F8(screen, 7, 0);
            return 1;
        }
        if (state == 6) {
            func_L39_00688340(3, 0, 0);
            if (screen->channelType != 2 && screen->channelType != 3) {
                func_L39_0068B2F8(screen, 0, 0);
            } else {
                func_L39_0068B2F8(screen, 4, 0);
            }
            return 1;
        }
        if (state == 0) {
            func_L39_00688340(3, 0, 0);
            func_L39_0068B2F8(screen, 4, 0);
            return 1;
        }
        if (state == 4) {
            func_L39_00688340(3, 0, 0);
            if (screen->channelType != 1) {
                func_L39_0068B2F8(screen, 6, 0);
            } else {
                func_L39_0068B2F8(screen, 5, 0);
            }
            return 1;
        }
        if (state == 5) {
            func_L39_00688340(3, 0, 0);
            func_L39_0068B2F8(screen, 6, 0);
            return 1;
        }
    }

    if (D_L39_0024D158 != 0) {
        s32 ok = 1;
        s32 i;

        for (i = 0; ok && i < D_L39_0024D158; i++) {
            switch (D_L39_0024D15C[i]) {
            case '/':
            case '\\':
            case '`':
            case '~':
                ok = 0;
                break;
            }
        }
        if (ok) {
            event = 7;
            screen->focus = 4;
        }
    }

    if (event == 7) {
        state = screen->focus;
        if (state == 3) {
            (*(VI_006BBD80 *)(screen->items[3]->methods + 0x14))(screen->items[3], 7);
        } else if (state == 10) {
            s32 selection;
            func_L39_00688340(4, 0, 0);
            selection = (*(GET_006BBD80 *)(screen->items[10]->methods + 0x8C))(screen->items[10]);
            if (selection >= 0 && selection < screen->count && screen->ids[selection] != -1) {
                func_L39_006B5288(*(void **)((u8 *)D_L39_00247914 + 0xD0), screen->ids[selection], 1);
                *(s32 *)((u8 *)D_L39_00247914 + 0x284) = 0x1B;
            }
            return 1;
        } else if (state == 8) {
            s32 selection;
            func_L39_00688340(4, 0, 0);
            selection = (*(GET_006BBD80 *)(screen->items[8]->methods + 0x8C))(screen->items[8]);
            if (selection >= 0) {
                if (screen->games[selection] != 0) {
                    s32 worldId = *(s32 *)(screen->games[selection] + 0x1C);
                    if (worldId >= 0) {
                        s32 currentChannel = **(s32 **)(D_L39_0024D760 + 0x4C);
                        s32 team = 0;
                        u8 *invite = func_L39_006DE380(*(void **)(D_L39_0024D760 + 0x54), 0, worldId);
                        u8 *context;
                        u8 *info;
                        s32 gameField;
                        if (invite != 0) {
                            team = *(s32 *)(invite + 0x24);
                        }
                        gameField = *(s32 *)(screen->games[selection] + 0x48);
                        context = (u8 *)D_L39_00247914;
                        info = *(u8 **)(context + 0xA4);
                        *(s32 *)(info + 0x2A8) = worldId;
                        *(s32 *)(info + 0x2AC) = team;
                        *(s32 *)(info + 0x2B0) = currentChannel;
                        *(s32 *)(info + 0x2B4) = gameField;
                        *(s32 *)(context + 0x284) = 0x10;
                    }
                }
            }
            return 1;
        } else if (state == 6) {
            void *menu;
            func_L39_00688340(4, 0, 0);
            menu = *(void **)((u8 *)D_L39_00247914 + 0x94);
            if (screen->channelType == 1) {
                func_L39_0069B960(menu, 1, -1, -1, -1);
            } else if (screen->channelType == 2) {
                func_L39_0069B960(menu, 2, -1, -1, -1);
            } else if (screen->channelType == 3) {
                func_L39_0069B960(menu, 3, screen->clanId, screen->opponentId, screen->challengeId);
            }
            *(s32 *)((u8 *)D_L39_00247914 + 0x284) = 0xC;
            return 1;
        } else if (state == 5) {
            void *menu;
            func_L39_00688340(4, 0, 0);
            menu = *(void **)((u8 *)D_L39_00247914 + 0xA0);
            if (screen->channelType == 1) {
                func_L39_006A2138(menu, 1, screen->cityId);
            } else if (screen->channelType == 2 || screen->channelType == 3) {
                func_L39_006A2138(menu, 2, **(s32 **)(D_L39_0024D760 + 0x38));
            }
            *(s32 *)((u8 *)D_L39_00247914 + 0x284) = 0xF;
            return 1;
        } else if (state == 0) {
            s32 mode;
            func_L39_00688340(4, 0, 0);
            mode = screen->channelType;
            if (mode == 1) {
                s32 room = func_L39_006877B0(D_L39_00247914, 1);
                if (room >= 0x28 && room < 0x64) {
                    u8 *context = D_001A5CD0;
                    if (room != *(s32 *)(context + 0x7C)) {
                        s32 ok;
                        newChannel = -1;
                        ok = func_L39_006BDAB8(page, (s32)D_L39_00249468, (s32)&newChannel, room);
                        if (ok == 1 && ((s32 (*)(void *, s32))func_L39_006BDCC8)(screen, newChannel) == 1) {
                            *(s32 *)(context + 0x7C) = room;
                            ((void (*)(void *, s32))func_L39_006BD408)(screen, newChannel);
                            func_L39_006BD788(screen);
                        }
                    }
                }
            }
            return 1;
        } else if (state == 4) {
            u8 *context;
            s32 ok;
            func_L39_00688340(4, 0, 0);
            context = D_001A5CD0;
            ok = 1;
            if ((f32)*(s32 *)(context + 0x2E0) > 50.0f) {
                switch (*(s32 *)(context + 0x2DC)) {
                case 2:
                case 13:
                case 35:
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                s32 length = 0;
                s32 i;

                func_0011D534(entry, 0, 0x40);
                for (i = 0; i < D_L39_0024D158; i++) {
                    u32 character = D_L39_0024D15C[i];
                    if (character != 8 && character != 0x1B && character != 9 && character != 10 && !(character & 0x80000000)
                        && (character >= 0x20 && character <= 0x100)) {
                        entry[length++] = D_L39_0024D15C[i];
                    }
                }
                entry[length] = 0;
                func_L39_00687450(D_L39_00247914, D_L39_00249468, entry, 0, 0x3E, 0, 0);
                if (func_001205B0(entry, D_L39_00249468)) {
                    func_00120048(message, D_L39_002494D8, *(u8 **)(D_L39_0024D760 + 0x30) + 4, entry);
                    if (func_L39_006DA090(*(u8 **)(D_L39_0024D760 + 0x4C), entry)) {
                        func_L39_0067F3B8(0, message);
                    }
                }
                return 1;
            }
        }
    }

    if (func_L39_0068AEF8(screen, event) == 1) {
        return 1;
    }

    state = screen->focus;
    if (state == 8 || state == 10) {
        f32 layout;
        s32 selection;
        s32 last;
        s32 arrow;

        (*(VPP_006BBD80 *)(screen->items[state]->methods + 0x9C))(screen->items[state], &x, &y);
        (*(VPP_006BBD80 *)(screen->items[screen->focus]->methods + 0xA0))(screen->items[screen->focus], &width, &height);
        if (screen->focus == 8) {
            layout = D_L39_00249450;
            y += -0.005f;
        } else {
            layout = D_L39_0024942C;
            y += -0.001f;
        }
        func_L39_00689F00(screen, 0, 3, 3, x + width * 0.5f, y, width * D_L39_00249424, height * 0.75f, layout, D_L39_00249430);
        arrow = 3;
        selection = (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x8C))(screen->items[screen->focus]);
        last = (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x78))(screen->items[screen->focus]) - 1;
        if (selection == 0) {
            arrow = 2;
            if (last == 0) {
                arrow = 0;
            }
        } else if (selection == (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x78))(screen->items[screen->focus]) - 1) {
            arrow = 1;
        }
        func_L39_0068A2D0(screen, arrow, 3, 3, x + width * 0.5f + 0.001f, y);
    } else if (state == 7 || state == 9) {
        (*(VPP_006BBD80 *)(screen->items[state]->methods + 0x30))(screen->items[state], &x, &y);
        (*(VPP_006BBD80 *)(screen->items[screen->focus]->methods + 0x34))(screen->items[screen->focus], &width, &height);
        func_L39_00689F00(screen, 0, 3, 3, x, y, width, height, D_L39_00249448, D_L39_0024944C);
        func_L39_0068A2D0(screen, 0, 1, 3, x + -0.005f, y);
    } else {
        s32 arrow;
        switch (state) {
        case 4:
            arrow = 2;
            break;
        case 5:
            arrow = 3;
            break;
        case 6:
            arrow = 1;
            break;
        default:
            arrow = 0;
            break;
        }
        (*(VPP_006BBD80 *)(screen->items[state]->methods + 0x30))(screen->items[state], &x, &y);
        (*(VPP_006BBD80 *)(screen->items[screen->focus]->methods + 0x34))(screen->items[screen->focus], &width, &height);
        func_L39_00689F00(screen, 0, 3, 3, x, y, width, height * 1.15f, D_L39_00249414, D_L39_00249418);
        func_L39_0068A2D0(screen, arrow, 3, 3, x, y);
    }
    (*(VFF_006BBD80 *)(screen->items[3]->methods + 0x28))(screen->items[3], 0.31f, 0.44f);
    (*(VFF_006BBD80 *)(screen->items[3]->methods + 0x38))(screen->items[3], 0.4f, 0.44f);
    (*(VF_006BBD80 *)(screen->items[3]->methods + 0x94))(screen->items[3], 1.0f);
    (*(VF_006BBD80 *)(screen->items[3]->methods + 0x90))(screen->items[3], 0.045f);
    (*(VF_006BBD80 *)(screen->items[8]->methods + 0xE4))(screen->items[8], 0.23f);
    return 0;
}
/* localdecomp:end func_L39_006BBD80 */

/* localdecomp:start func_L39_006BD290 */
void func_L39_006CC120(void *);
void func_L39_006CC648(void *, s32);
s32 func_L39_006CC350(void *, s32);
void func_L39_0068B058(void *);

typedef struct CityGamesData {
    u8 pad0[0x130];
    u8 *list;
    u8 pad134[0xC];
    u8 *icons[4][4];
    u8 pad180[0x8210 - 0x180];
    s32 games[1];
} CityGamesData;

/* mp_city_draw_skill: (screenPtr) Read option 3 of each visible game and show the matching
 * number of icons in its four-cell row. */
void func_L39_006BD290(u8 *screenPtr) {
    CityGamesData *screen = (CityGamesData *)screenPtr;
    u8 settings[0x1E0];
    s32 i;
    s32 j;
    s32 skill;
    s32 firstVisible;
    s32 index;
    s32 record;
    u8 *item;
    u8 **row;
    u8 **icons;

    func_L39_006CC120(settings);
    item = screen->list;
    firstVisible = (*(s32 (**)(void *))(*(u8 **)(item + 0x60) + 0xEC))(item);
    for (i = 0; i < 4; i++) {
        index = firstVisible + i;
        item = screen->list;
        if ((*(s32 (**)(void *, s32))(*(u8 **)(item + 0x60) + 0xF0))(item, index)) {
            record = screen->games[index];
            if (record == 0) {
                skill = 0;
            } else {
                func_L39_006CC648(settings, record);
                skill = func_L39_006CC350(settings, 3);
                if (skill >= 9) {
                    skill -= 8;
                }
            }
        } else {
            skill = 0;
        }
        row = (u8 **)(screenPtr + i * 16) + 0x50;
        icons = row;
        for (j = 0; j < 4; j++) {
            if (j < skill) {
                item = *row;
                (*(void (**)(void *, s32, s32))(*(u8 **)(item + 0x60) + 0x1C))(item, 1, 0);
            } else {
                item = *icons;
                (*(void (**)(void *, s32, s32))(*(u8 **)(item + 0x60) + 0x1C))(item, 0, 0);
            }
            icons++;
            row++;
        }
    }
    func_L39_0068B058(screenPtr);
    func_L39_006CC158(settings, 2);
}
/* localdecomp:end func_L39_006BD290 */

/* localdecomp:start func_L39_006BD408 */
typedef struct {
    char _p0[0x2A8];
    s32 worldId;
    char title[0x2EB - 0x2AC];
    u8 flag;
    char _p2EC[0x2F0 - 0x2EC];
    s32 channelType;
    s32 cityId;
    char _p2F8[0x304 - 0x2F8];
    s32 clanId;
    s32 opponentId;
    s32 challengeId;
} CityScreen4;
typedef struct {
    s32 header;
    s32 count;
    s32 **list;
} CityHeaderData;
typedef struct {
    u8 pending;
    char _p1[0xD - 0x1];
    u8 available;
    char _pE[0x14 - 0xE];
    CityHeaderData locations;
} CityPendingData;
typedef struct {
    s32 id;
    char name[1];
} CityIdData;
typedef struct {
    char _p0[0x78];
    CityPendingData *cities;
} CityCitiesData;

__asm__(".extern D_L39_0024D760, 16");
extern u8 *D_L39_0024D760;
extern u8 D_001A5CD0[];
extern CityCitiesData *D_001E2050_sda;
extern char D_L39_002493B0[];
extern char D_L39_002493B8[];
extern char D_L39_002494E0[];
extern u8 *func_L39_006DB750(s32 *, s32);
extern s32 func_001200E0(void *, char *, ...);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_00195410(void);
extern s32 func_L39_006D7018(void *);
extern void func_L39_006D8B88(void *);
extern void *func_00120D28(void *, void *, s32);
extern s32 func_L39_006CEA18(void *, s32);
extern s32 func_L39_006D2F18(void *, s32 *, s32 *);
extern u8 *func_L39_006D31B8(void *, s32, s32);
extern s32 func_00120884(char *);
extern void func_L39_005958F8(char *, char *, s32);
extern s32 func_0011FFA8(char *, s32, const char *, ...);
extern s32 func_00381FF0(s32);

/* mp_city_set_channel: (page, worldId) Decode the CY, CR or CC prefix in the channel name.
 * Resolve the city or clan title and save the channel type. */
void func_L39_006BD408(void *page, s32 worldId) {
    CityScreen4 *screen = (CityScreen4 *)page;
    char clanName[0x40];
    s32 firstId;
    s32 secondId;
    s32 *firstOut;
    s32 *secondOut;
    u8 *channel;
    u8 *prefix;
    s32 kind;

    screen->worldId = worldId;
    if (*(s32 *)(D_001A5CD0 + 0x2DC) != 0) {
        return;
    }
    channel = func_L39_006DB750(*(s32 **)(D_L39_0024D760 + 0x4C), worldId);
    screen->title[0] = 0;
    screen->channelType = 0;
    if (channel == 0) {
        return;
    }
    prefix = channel + 0x1C;
    firstOut = &firstId;
    secondOut = &secondId;
    kind = 8;
    /* CY encodes a city, CR a clan room and CC a clan challenge. */
    if (prefix[0] == 'C') {
        if (prefix[1] == 'Y') {
            kind = 1;
            func_001200E0(channel + 0x1E, D_L39_002493B0, firstOut, secondOut);
        } else if (prefix[1] == 'R') {
            kind = 4;
            func_001200E0(channel + 0x1E, D_L39_002493B0, firstOut, secondOut);
        } else if (prefix[1] == 'C') {
            kind = 2;
            func_001200E0(channel + 0x1E, D_L39_002493B8, firstOut, secondOut);
        }
    } else if (prefix[0] == 'H') {
        kind = 6;
        func_001200E0(channel + 0x1E, D_L39_002493B0, firstOut, secondOut);
    }
    switch (kind) {
    case 1: {
        CityPendingData *cities = D_001E2050_sda->cities;
        s32 id = firstId + 0x28;
        CityHeaderData *locations = cities->available ? &cities->locations : 0;
        s32 start = func_00130760(func_0012DCB0(), 0x24000);
        s32 i;
        s32 count;
        s32 *location;

        while (locations == 0) {
            func_L39_006D7018(cities);
            while (cities->pending != 0) {
                func_00195410();
                if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start >= 0x3A99) {
                    return;
                }
                if (D_001E2050_sda != 0) {
                    func_L39_006D8B88(D_001E2050_sda);
                }
            }
            locations = cities->available ? &cities->locations : 0;
        }
        for (i = 0; i < locations->count; i++) {
            location = locations->list[i];
            if (location[0x18 / 4] == id) {
                func_00120D28(screen->title, (u8 *)location + 0x1C, 0x40);
                screen->cityId = id;
                screen->channelType = 1;
                screen->flag = 0;
                break;
            }
        }
        break;
    }
    case 2: {
        CityIdData *clan = *(CityIdData **)(D_L39_0024D760 + 0x38);
        u8 *record;

        if (func_L39_006CEA18(clan, 0) == 0) {
            return;
        }
        screen->clanId = clan->id;
        if (func_L39_006D2F18(clan, &screen->opponentId, &screen->challengeId) != 0) {
            record = func_L39_006D31B8(clan, screen->challengeId, screen->opponentId);
            if (record != 0) {
                func_L39_005958F8(clanName, (char *)record + 0x20, func_00120884((char *)record + 0x20));
                func_0011FFA8(screen->title, 0x40, D_L39_002494E0, clan->name, clanName);
            } else {
                func_0011FFA8(screen->title, 0x40, clan->name);
            }
        } else {
            func_0011FFA8(screen->title, 0x40, clan->name);
        }
        screen->flag = 0;
        screen->channelType = 3;
        break;
    }
    case 4: {
        CityIdData *clan = *(CityIdData **)(D_L39_0024D760 + 0x38);

        if (func_L39_006CEA18(clan, 0) == 0) {
            return;
        }
        if (clan->id == -1) {
            return;
        }
        func_0011FFA8(screen->title, 0x40, (char *)func_00381FF0(0x14A0), clan->name);
        screen->channelType = 2;
        screen->flag = 0;
        break;
    }
    }
}
/* localdecomp:end func_L39_006BD408 */

/* localdecomp:start func_L39_006BD788 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_0024D764, 16");
__asm__(".extern D_L39_0024D76C, 16");
extern u8 D_L39_0024D764;
extern u8 *D_L39_0024D760;
extern s32 D_L39_0024D76C;
extern s32 D_001E2058_sda;
extern s32 func_00381FF0(s32);
extern void *func_0011D534(void *, s32, s32);
void func_L39_006CC120(void *);
void func_L39_006CC158(void *, s32);
void func_L39_006CC8F0(void *, s32, s32, s32);
s32 func_L39_006CC930(void *);
void func_L39_00689BB0(void *, s32, s32);

/* mp_city_reset_lists: (page) Replace stale lists with waiting text and submit new filters for
 * the active channel. */
void func_L39_006BD788(void *page) {
    u8 *screen = page;
    u8 filters[0x1E0];
    s32 playerText;
    s32 gameText;
    u8 *item;
    u8 *channels;
    u8 *games;
    u8 *lobby;
    u8 enabled = 1;

    playerText = func_00381FF0(0x1009);
    item = *(u8 **)(screen + 0x138);
    (*(void (**)(void *, s32, void *))(*(u8 **)(item + 0x60) + 0x6C))(item, 1, &playerText);
    item = *(u8 **)(screen + 0x138);
    (*(void (**)(void *, s32, s32))(*(u8 **)(item + 0x60) + 0x1C))(item, 2, 0);
    gameText = func_00381FF0(0x1008);
    item = *(u8 **)(screen + 0x130);
    (*(void (**)(void *, f32))(*(u8 **)(item + 0x60) + 0xE4))(item, 1.0f);
    item = *(u8 **)(screen + 0x130);
    (*(void (**)(void *, s32, void *))(*(u8 **)(item + 0x60) + 0x6C))(item, 1, &gameText);
    item = *(u8 **)(screen + 0x130);
    (*(void (**)(void *, s32, s32))(*(u8 **)(item + 0x60) + 0x1C))(item, 2, 0);
    item = *(u8 **)(screen + 0x11C);
    (*(void (**)(void *))(*(u8 **)(item + 0x60) + 0x68))(item);
    item = *(u8 **)(screen + 0x11C);
    (*(void (**)(void *, s32, s32))(*(u8 **)(item + 0x60) + 0x1C))(item, 2, 0);
    func_0011D534(screen + 0x8210, 0, 0x380);
    lobby = D_L39_0024D760;
    D_L39_0024D76C = 0;
    channels = *(u8 **)(lobby + 0x4C);
    games = *(u8 **)(lobby + 0x70);
    D_001E2058_sda = 0;
    func_L39_006CC120(filters);
    func_L39_006CC8F0(filters, 2, 2, *(s32 *)channels);
    func_L39_006CC8F0(filters, 3, 0, 8);
    func_L39_006CC930(filters);
    channels[0x168] = enabled;
    *(s32 *)(channels + 0x16C) = 10000;
    games[0x10] = enabled;
    *(s32 *)(games + 0x14) = 10000;
    screen[0x314] = enabled;
    screen[0x8204] = enabled;
    item = *(u8 **)(screen + 0x130);
    (*(void (**)(void *, s32))(*(u8 **)(item + 0x60) + 0x84))(item, 1);
    item = *(u8 **)(screen + 0x138);
    (*(void (**)(void *, s32))(*(u8 **)(item + 0x60) + 0x84))(item, 1);
    item = *(u8 **)(screen + 0x11C);
    (*(void (**)(void *, s32))(*(u8 **)(item + 0x60) + 0x84))(item, 1);
    item = *(u8 **)(screen + 0x11C);
    (*(void (**)(void *, s32, s32))(*(u8 **)(item + 0x60) + 0x1C))(item, 3, 0);
    func_L39_00689BB0(screen, 0x40, 1);
    D_L39_0024D764 = enabled;
    func_L39_006CC158(filters, 2);
}
/* localdecomp:end func_L39_006BD788 */
