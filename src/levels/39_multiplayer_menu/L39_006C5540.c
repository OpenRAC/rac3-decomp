#include "common.h"

/* localdecomp:start func_L39_006C5540 */
typedef struct StatsWidget StatsWidget;
typedef struct StatsWidgetMethods {
    u8 pad0[0x1C];
    void (*setState)(StatsWidget *, s32, s32);
    u8 pad20[0x38 - 0x20];
    void (*setBounds)(StatsWidget *, f32, f32);
    u8 pad3C[0x40 - 0x3C];
    void (*setFont)(StatsWidget *, s32);
    void (*setTextOffset)(StatsWidget *, s32, f32, f32);
    void (*setAlignment)(StatsWidget *, s32, s32);
    void (*setFlags)(StatsWidget *, s32, s32);
    void (*setColor)(StatsWidget *, s32);
    u8 pad54[0x68 - 0x54];
    void (*setList)(StatsWidget *);
    u8 pad6C[0x84 - 0x6C];
    void (*setListMode)(StatsWidget *, s32);
    u8 pad88[0x90 - 0x88];
    void (*setRowHeight)(StatsWidget *, f32);
    void (*setScale)(StatsWidget *, f32);
    u8 pad98[0xB8 - 0x98];
    void (*setEditText)(StatsWidget *, s32);
} StatsWidgetMethods;
struct StatsWidget {
    u8 pad[0x60];
    StatsWidgetMethods *methods;
};
typedef struct StatsScreen {
    u8 pad0[0x110];
    StatsWidget *items[35];
    u8 pad19C[0x2AC - 0x19C];
    u8 refresh;
    u8 pad2AD[0xB60 - 0x2AD];
    u8 hasRows;
    u8 restore;
    u8 padB62[0xB68 - 0xB62];
    s32 selectedRow;
    u8 padB6C[0xBA8 - 0xB6C];
    s32 firstRank;
    s32 lastRank;
    u8 mode;
    u8 padBB1[0xBB4 - 0xBB1];
    s32 hasStats;
    u8 padBB8[0xD48 - 0xBB8];
    s32 playerRank;
} StatsScreen;
extern u8 D_00249778[];
extern s32 D_001DE028_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DE028_sda, 8");
extern s32 D_001DDF0C_sda;
extern f32 D_001DDF10_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DDF10_sda, 4");
extern f32 D_001DDF14_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DDF14_sda, 4");
extern u8 D_001E1B50_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001E1B50_sda, 8");
extern s32 func_L39_0067F100(s32);
extern void func_L39_0068A9B8(s32);
extern s32 func_00381FF0(s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_00120884(s32);
extern void func_L39_005958A0(u8 *, s32, s32);
extern void func_L39_00689BD8(void *, s32);
extern void func_L39_00689D28(void *, s32);
extern void func_L39_00689E58(void *, u8 *, u32, f32, f32);
extern void func_L39_00689DB8(void *, s32);
extern void func_L39_00689B80(void *);
extern void func_L39_0068AAB8(void *);
extern void func_L39_006C69C0(void *, s32);
extern void func_L39_006C7D28(void *, s32, s32, u8 **);
extern void func_L39_006C7E10(void *, s32);
extern void func_L39_006C6B30(void *, s32, s32);
extern void func_L39_006C7C40(void *, s32);
extern s32 func_L39_0068B2F8(void *, s32, s32);
extern void func_L39_006C5B60(void *);

/* mp_stats_open: (screen) Screen 35 (Stats). Set up the leaderboard columns and restore the
 * previous selection or start the initial query. */
void func_L39_006C5540(StatsScreen *screen)
{
    u8 text[32];
    u8 *labels[1];
    s32 i;
    s32 choice;

    func_L39_0067F100(0x430000);
    func_L39_0068A9B8(0);
    func_L39_00689BD8(screen, func_00381FF0(0xF68));
    func_L39_00689D28(screen, func_00381FF0(0x124));
    func_00120048(text, D_00249778, func_00381FF0(0x1340));
    func_L39_00689E58(screen, text, 0x706EC8FF, 0.8f, 0.9f);
    func_L39_00689DB8(screen, func_00381FF0(0xCD5));
    func_L39_00689B80(screen);
    func_L39_0068AAB8(screen);
    screen->refresh = 1;

    for (i = 0; i < 7; i++) {
        screen->items[i]->methods->setFlags(screen->items[i], 0x40, 1);
        screen->items[i]->methods->setBounds(screen->items[i], 0.8f, 1.0f);
    }
    screen->items[10]->methods->setFlags(screen->items[10], 0x40, 1);
    screen->items[10]->methods->setBounds(screen->items[10], 0.85f, 1.0f);
    screen->items[8]->methods->setFlags(screen->items[8], 0x40, 1);
    screen->items[8]->methods->setAlignment(screen->items[8], 3, 3);
    screen->items[8]->methods->setBounds(screen->items[8], 0.7f, 1.0f);
    screen->items[8]->methods->setEditText(screen->items[8], func_00381FF0(D_001DE028_sda[screen->mode]));
    screen->items[12]->methods->setFlags(screen->items[12], 0x40, 1);
    screen->items[12]->methods->setAlignment(screen->items[12], 3, 3);
    screen->items[12]->methods->setBounds(screen->items[12], 0.75f, 1.0f);
    screen->items[14]->methods->setFlags(screen->items[14], 0x40, 1);
    screen->items[14]->methods->setAlignment(screen->items[14], 1, 3);
    screen->items[14]->methods->setBounds(screen->items[14], 0.8f, 1.0f);
    screen->items[13]->methods->setFlags(screen->items[13], 0x40, 1);
    screen->items[13]->methods->setAlignment(screen->items[13], 1, 3);
    screen->items[13]->methods->setBounds(screen->items[13], 0.8f, 1.0f);
    screen->items[14]->methods->setColor(screen->items[14], D_001DDF0C_sda);
    screen->items[13]->methods->setColor(screen->items[13], D_001DDF0C_sda);
    screen->items[11]->methods->setAlignment(screen->items[11], 3, 3);
    screen->items[11]->methods->setFlags(screen->items[11], 0x40, 1);

    for (i = 15; i < 35; i++) {
        screen->items[i]->methods->setFlags(screen->items[i], 0x40, 1);
        screen->items[i]->methods->setState(screen->items[i], 1, 0);
        screen->items[i]->methods->setFont(screen->items[i], 1);
        if (i >= 25) {
            screen->items[i]->methods->setAlignment(screen->items[i], 2, 3);
            screen->items[i]->methods->setTextOffset(screen->items[i], 1, 0.1f, 0.0f);
        } else {
            screen->items[i]->methods->setAlignment(screen->items[i], 1, 3);
            screen->items[i]->methods->setTextOffset(screen->items[i], 1, 0.27f, 0.0f);
        }
    }

    labels[0] = (u8 *)func_00381FF0(0x1341);
    choice = func_00381FF0(0x1341);
    func_L39_005958A0(D_001E1B50_sda, choice, func_00120884(func_00381FF0(0x1341)));
    labels[0] = D_001E1B50_sda;

    screen->items[7]->methods->setList(screen->items[7]);
    screen->items[7]->methods->setListMode(screen->items[7], 1);
    screen->items[7]->methods->setFlags(screen->items[7], 0x40, 1);
    screen->items[7]->methods->setRowHeight(screen->items[7], D_001DDF10_sda + D_001DDF14_sda);
    screen->items[7]->methods->setBounds(screen->items[7], 0.53f, 0.9f);
    screen->items[7]->methods->setScale(screen->items[7], 0.7f);
    screen->items[7]->methods->setFont(screen->items[7], 1);

    func_L39_006C69C0(screen, 0);
    func_L39_006C7D28(screen, 0, 1, labels);
    func_L39_006C7E10(screen, 1);
    if (screen->restore) {
        func_L39_006C6B30(screen, 1, screen->hasRows);
        func_L39_006C7C40(screen, screen->selectedRow);
    } else {
        screen->playerRank = 0;
        screen->hasStats = 0;
        func_L39_006C6B30(screen, 0, 0);
        func_L39_0068B2F8(screen, 0, 0);
        screen->lastRank = 0x7FFFFFFF;
        screen->firstRank = 1;
        screen->hasRows = 0;
        screen->mode = 0;
        screen->selectedRow = 0;
    }
    func_L39_006C5B60(screen);
}
/* localdecomp:end func_L39_006C5540 */
