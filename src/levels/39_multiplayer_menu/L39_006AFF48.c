#include "common.h"

/* localdecomp:start func_L39_006AFF48 */
extern u8 D_L39_0047DFA0[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_split_setup_destroy: (screen, flags) Restore the split screen staging method table and
 * call the base destructor with the supplied flags. */
void func_L39_006AFF48(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = D_L39_0047DFA0;
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_006AFF48 */

/* localdecomp:start func_L39_006AFF70 */
extern f32 D_001DD62C_sda;
extern f32 D_001DD630_sda;
extern f32 D_001DD634_sda;
extern f32 D_001DD638_sda;
extern f32 D_001DD63C_sda;
extern f32 D_001DD640_sda;
extern f32 D_001DD644_sda;
extern f32 D_001DD648_sda;
extern f32 D_001DD64C_sda;
extern f32 D_001DD650_sda;
extern f32 D_001DD654_sda;
extern f32 D_001DD658_sda;
extern f32 D_001DD65C_sda;
extern f32 D_001DD660_sda;
extern f32 D_001DD664_sda;
extern f32 D_001DD668_sda;
extern f32 D_001DD66C_sda;
extern f32 D_001DD670_sda;
extern f32 D_001DD674_sda;
extern f32 D_001DD678_sda;
extern f32 D_001DD67C_sda;
extern f32 D_001DD680_sda;
extern f32 D_001DD684_sda;
extern f32 D_001DD688_sda;
extern f32 D_001DD68C_sda;
extern f32 D_001DD690_sda;
extern f32 D_001DD694_sda;
extern f32 D_001DD698_sda;
extern f32 D_001DD69C_sda;
extern f32 D_001DD6A0_sda;
extern f32 D_001DD584_sda;
extern f32 D_001DD588_sda;
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00241120, 16");
extern s32 D_L39_00240628;
__asm__(".extern D_L39_00240628, 16");
extern u8 D_L39_00248DB8[];
extern s32 func_L39_0067F100(s32);
extern void func_L39_0068A9B8(s32);
extern void func_L39_0068A8F8(s32, s32, f32, f32, f32, f32, f32);
extern s32 func_00381FF0(s32);
extern void func_L39_00689BD8(void *, s32);
extern void func_L39_00689D28(void *, s32);
extern void func_L39_00689E58(void *, s32, u32, f32, f32);
extern void func_L39_00689DB8(void *, s32);
extern void func_L39_0068AAB8(void *);
extern s32 func_00120048(u8 *, u8 *, ...);

typedef struct SplitSetupLabelsRef {
    s32 labels[8];
} SplitSetupLabelsRef;

typedef struct SplitSetupWidget {
    u8 pad[0x60];
    void **methods;
} SplitSetupWidget;

typedef struct SplitSetupHeadingData {
    u8 pad[0x110];
    SplitSetupWidget *heading;
    u8 pad114[0x11C - 0x114];
    SplitSetupWidget *items[12];
} SplitSetupHeadingData;

/* mp_split_setup_open: (screen) Screen 22 (split screen staging). Lay out the local player
 * columns and activate the selectors for the current party size. */
void func_L39_006AFF70(SplitSetupHeadingData *screen) {
    u8 caption[0x20];
    s32 playerCount;
    s32 i;

    func_L39_0067F100(0x370000);
    func_L39_0068A9B8(0);
    if (*D_L39_00241120 < 3) {
        func_L39_0068A8F8(0, 0x332299DE, D_001DD62C_sda, D_001DD630_sda, D_001DD634_sda, D_001DD638_sda, D_001DD63C_sda);
        func_L39_0068A8F8(1, 0x332299DE, D_001DD640_sda, D_001DD644_sda, D_001DD648_sda, D_001DD64C_sda, D_001DD650_sda);
    } else {
        func_L39_0068A8F8(0, 0x332299DE, D_001DD654_sda, D_001DD658_sda, D_001DD65C_sda, D_001DD660_sda, D_001DD664_sda);
        func_L39_0068A8F8(1, 0x332299DE, D_001DD668_sda, D_001DD66C_sda, D_001DD670_sda, D_001DD674_sda, D_001DD678_sda);
        func_L39_0068A8F8(2, 0x332299DE, D_001DD67C_sda, D_001DD680_sda, D_001DD684_sda, D_001DD688_sda, D_001DD68C_sda);
        func_L39_0068A8F8(3, 0x332299DE, D_001DD690_sda, D_001DD694_sda, D_001DD698_sda, D_001DD69C_sda, D_001DD6A0_sda);
    }
    func_L39_00689BD8(screen, func_00381FF0(0xFF4));
    func_00120048(caption, D_L39_00248DB8, func_00381FF0(0x1102));
    func_L39_00689D28(screen, func_00381FF0(0x124));
    func_L39_00689E58(screen, (s32)caption, 0x706EC8FF, 1.0f, 1.0f);
    func_L39_00689DB8(screen, func_00381FF0(0xCD5));
    {
        SplitSetupLabelsRef labels = { { func_00381FF0(0xF1A), func_00381FF0(0xF1B), func_00381FF0(0xF1C), func_00381FF0(0xF1D),
                                func_00381FF0(0xF1E), func_00381FF0(0xF1F), func_00381FF0(0xF20), func_00381FF0(0xF21) } };

        playerCount = 2;
        if (D_L39_00240628 == 2) {
            playerCount = 8;
        }
        ((s32 (*)(void *, s32, SplitSetupLabelsRef *))screen->items[0]->methods[0x6C / 4])(screen->items[0], playerCount, &labels);
        ((s32 (*)(void *, s32, SplitSetupLabelsRef *))screen->items[1]->methods[0x6C / 4])(screen->items[1], playerCount, &labels);
        ((s32 (*)(void *, s32, SplitSetupLabelsRef *))screen->items[2]->methods[0x6C / 4])(screen->items[2], playerCount, &labels);
        ((s32 (*)(void *, s32, SplitSetupLabelsRef *))screen->items[3]->methods[0x6C / 4])(screen->items[3], playerCount, &labels);
    }
    func_L39_0068AAB8(screen);
    for (i = 0; i < 4; i++) {
        ((s64 (*)(void *, s32, s32))screen->items[i]->methods[0x1C / 4])(screen->items[i], i < *D_L39_00241120 ? 3 : 0, 0);
        ((s64 (*)(void *, s32, s32))screen->items[i + 4]->methods[0x1C / 4])(screen->items[i + 4], i < *D_L39_00241120 ? 3 : 0, 0);
        ((s64 (*)(void *, s32, s32))screen->items[i + 8]->methods[0x1C / 4])(screen->items[i + 8], i < *D_L39_00241120 ? 3 : 0, 0);
        ((void (*)(void *, s32, s32))screen->items[i]->methods[0x48 / 4])(screen->items[i], 1, 3);
        ((void (*)(void *, s32, s32))screen->items[i + 4]->methods[0x48 / 4])(screen->items[i + 4], 1, 3);
        ((void (*)(void *, s32, s32))screen->items[i + 8]->methods[0x48 / 4])(screen->items[i + 8], 1, 3);
        ((void (*)(void *, f32, f32))screen->items[i]->methods[0x38 / 4])(screen->items[i], 1.0f, D_001DD588_sda);
        ((void (*)(void *, f32, f32))screen->items[i + 4]->methods[0x38 / 4])(screen->items[i + 4], D_001DD584_sda, D_001DD588_sda);
        ((void (*)(void *, f32, f32))screen->items[i + 8]->methods[0x38 / 4])(screen->items[i + 8], D_001DD584_sda, D_001DD588_sda);
    }
    ((s64 (*)(void *, s32, s32))screen->heading->methods[0x1C / 4])(screen->heading, 1, 0);
}
/* localdecomp:end func_L39_006AFF70 */

/* localdecomp:start func_L39_006B03B8 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_006B03B8(void *);

extern void func_L39_0067F168();
/* mp_split_setup_close: (screen) Pop the GUI slot and close the split screen staging widgets. */
void func_L39_006B03B8(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_006B03B8 */

/* localdecomp:start func_L39_006B03E8 */
extern f32 D_001DD5B0_sda;
extern f32 D_001DD5B4_sda;
extern f32 D_001DD5B8_sda;
extern f32 D_001DD5BC_sda;
extern f32 D_001DD5C0_sda;
extern f32 D_001DD60C_sda;
extern f32 D_001DD610_sda;
extern f32 D_001DD614_sda;
extern f32 D_001DD618_sda;
extern f32 D_001DD61C_sda;
extern f32 D_001DD620_sda;
extern f32 D_001DD62C_sda;
extern f32 D_001DD630_sda;
extern f32 D_001DD634_sda;
extern f32 D_001DD638_sda;
extern f32 D_001DD63C_sda;
extern f32 D_001DD640_sda;
extern f32 D_001DD644_sda;
extern f32 D_001DD648_sda;
extern f32 D_001DD64C_sda;
extern f32 D_001DD650_sda;
extern f32 D_001DD654_sda;
extern f32 D_001DD658_sda;
extern f32 D_001DD65C_sda;
extern f32 D_001DD660_sda;
extern f32 D_001DD664_sda;
extern f32 D_001DD668_sda;
extern f32 D_001DD66C_sda;
extern f32 D_001DD670_sda;
extern f32 D_001DD674_sda;
extern f32 D_001DD678_sda;
extern f32 D_001DD67C_sda;
extern f32 D_001DD680_sda;
extern f32 D_001DD684_sda;
extern f32 D_001DD688_sda;
extern f32 D_001DD68C_sda;
extern f32 D_001DD690_sda;
extern f32 D_001DD694_sda;
extern f32 D_001DD698_sda;
extern f32 D_001DD69C_sda;
extern f32 D_001DD6A0_sda;
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00241120, 16");
extern u8 *D_L39_00241640;
__asm__(".extern D_L39_00241640, 16");
extern void func_L39_0068A8F8(s32, s32, f32, f32, f32, f32, f32);
extern void func_L39_0068A7B8(void *, s32, s32, f32, f32, f32, f32);
extern void func_L39_0068A4A8(void *, s32, s32, f32, f32, f32, f32, u32);
extern void func_L39_00689A70(void);
extern s32 func_00195530(s32);
extern s32 func_00195810(void);
extern void func_L39_0059A578(s32, s32);
extern s32 func_L39_0068AEF8(void *, s32);
extern void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

typedef struct SplitSetupLevelData {
    u8 pad0[0x14];
    s32 level;
    u8 pad18[0x12C - 0x18];
    s32 ready;
    u8 pad130[0x148 - 0x130];
    s32 state;
    u8 pad14C[0x170 - 0x14C];
    s32 offline;
    s32 gameType;
    u8 pad178[0x6AD - 0x178];
    u8 flag;
} SplitSetupLevelData;
extern SplitSetupLevelData D_001A5CD0;

typedef struct SplitSetupWidget5 {
    u8 pad[0x60];
    void **methods;
} SplitSetupWidget5;

typedef struct SplitSetupSkinsData {
    u8 pad[0xC0];
    s16 skins[8];
    s16 teams[8];
} SplitSetupSkinsData;

typedef struct SplitSetupTeamItemsData {
    u8 pad[0x11C];
    SplitSetupWidget5 *teamItems[4];
    SplitSetupWidget5 *skinItems[4];
} SplitSetupTeamItemsData;

typedef struct SplitSetupScreen {
    u8 pad[0x110];
    SplitSetupWidget5 *items[(0x290 - 0x110) / 4];
    s32 focus;
} SplitSetupScreen;

/* mp_split_setup_input: (screen, event) Copy the team and skin selections to the match slots on
 * Start and launch the local map. Return 1 for a handled event, 0 otherwise. */
s32 func_L39_006B03E8(u8 *screen, s32 event) {
    f32 position[2];
    SplitSetupWidget5 *widget;
    s32 i;
    SplitSetupTeamItemsData *setup = (SplitSetupTeamItemsData *)screen;

    if (*D_L39_00241120 < 3) {
    func_L39_0068A8F8(0, 0x332299DE, D_001DD62C_sda, D_001DD630_sda, D_001DD634_sda, D_001DD638_sda, D_001DD63C_sda);
    func_L39_0068A8F8(1, 0x332299DE, D_001DD640_sda, D_001DD644_sda, D_001DD648_sda, D_001DD64C_sda, D_001DD650_sda);
    } else {
    func_L39_0068A8F8(0, 0x332299DE, D_001DD654_sda, D_001DD658_sda, D_001DD65C_sda, D_001DD660_sda, D_001DD664_sda);
    func_L39_0068A8F8(1, 0x332299DE, D_001DD668_sda, D_001DD66C_sda, D_001DD670_sda, D_001DD674_sda, D_001DD678_sda);
    func_L39_0068A8F8(2, 0x332299DE, D_001DD67C_sda, D_001DD680_sda, D_001DD684_sda, D_001DD688_sda, D_001DD68C_sda);
    func_L39_0068A8F8(3, 0x332299DE, D_001DD690_sda, D_001DD694_sda, D_001DD698_sda, D_001DD69C_sda, D_001DD6A0_sda);
    }
    func_L39_0068A7B8(screen, 2, 0x331465B7, D_001DD5B0_sda, D_001DD5B4_sda, D_001DD5B8_sda, D_001DD5BC_sda);
    func_L39_0068A4A8(screen, 0, 1, D_001DD5B0_sda, D_001DD5C0_sda, 0.0f, D_001DD5BC_sda, 0x332299DE);
    if (event == 7 && ((SplitSetupScreen *)screen)->focus == 2) {
        widget = (SplitSetupWidget5 *)screen;
        ((void (*)(void *))widget->methods[0xF0 / 4])(screen);
        func_L39_00689A70();
        D_001A5CD0.offline = 1;
        D_001A5CD0.gameType = 1;
        D_001A5CD0.state = 0;
        D_001A5CD0.flag = 0;
        D_001A5CD0.ready = 1;
        func_00195530(0);
        func_00195810();
        for (i = 0; i < *D_L39_00241120; i++) {
            widget = setup->skinItems[i];
            ((SplitSetupSkinsData *)D_L39_00241640)->skins[i] = ((s32 (*)(void *))widget->methods[0x8C / 4])(widget);
            widget = setup->teamItems[i];
            ((SplitSetupSkinsData *)D_L39_00241640)->teams[i] = ((s32 (*)(void *))widget->methods[0x8C / 4])(widget);
        }
        event = D_001A5CD0.level;
        if (*D_L39_00241120 >= 2 && event <= 0x2D) {
            event += 10;
        }
        func_L39_0059A578(event, 0);
        return 1;
    }
    if (func_L39_0068AEF8(screen, event) == 1) {
        return 1;
    }
    widget = ((SplitSetupScreen *)screen)->items[((SplitSetupScreen *)screen)->focus];
    ((void (*)(void *, f32 *, f32 *))widget->methods[0x30 / 4])(widget, &position[0], &position[1]);
    func_L39_00689F00(screen, 0, 3, 3, D_001DD60C_sda + position[0], D_001DD610_sda + position[1], D_001DD614_sda, D_001DD618_sda, D_001DD61C_sda, D_001DD620_sda);
    return 0;
}
/* localdecomp:end func_L39_006B03E8 */
