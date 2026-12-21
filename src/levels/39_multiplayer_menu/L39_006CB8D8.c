#include "common.h"

/* localdecomp:start func_L39_006CB8D8 */
extern void func_L39_00688460(void *, void *, void *, void *, void *, void *, f32, f32, f32, f32, f32);

/* mp_team_skin_frame: (screen) Create the shared frame and highlight elements for team and skin
 * picker. */
void func_L39_006CB8D8(void *screen)
{
    u8 scratch[16];

    func_L39_00688460(screen, scratch, scratch, scratch, scratch, scratch, 0.6f, 0.5f, 1.0f, 1.0f, 1.5f);
}
/* localdecomp:end func_L39_006CB8D8 */

/* localdecomp:start func_L39_006CB930 */
typedef struct TeamSkinWidgetMethods {
    u8 pad[0x1C];
    void (*setState)(void *, s32, s32);
    void (*changeState)(void *, s32, s32);
    u8 pad2[0x40 - 0x24];
    void (*setFont)(void *, s32);
    void (*setTextOffset)(void *, s32, f32, f32);
    u8 pad3[0x4C - 0x48];
    void (*setFlags)(void *, s32, s32);
    u8 pad4[0x6C - 0x50];
    s32 (*setChoices)(void *, u32, void *);
    u8 pad5[0x88 - 0x70];
    void (*setSelection)(void *, s32);
} TeamSkinWidgetMethods;
typedef struct TeamSkinWidget { u8 pad[0x60]; TeamSkinWidgetMethods *methods; } TeamSkinWidget;
typedef struct TeamSkinLabelsRef { s32 labels[8]; } TeamSkinLabelsRef;
typedef struct TeamSkinScreen {
    u8 pad[0x110];
    TeamSkinWidget *items[2];
    u8 pad2[0x2A8 - 0x118];
    s32 *teamOut;
    s32 *skinOut;
    s32 pad3;
    u32 teamCount;
    u8 allowTeam;
} TeamSkinScreen;

extern s32 func_L39_0066C7D8(s32);
extern void func_L39_0067F100(s32);
extern void func_L39_0068AAB8(void *);
extern void func_L39_0068A4A8(void *, s32, s32, f32, f32, f32, f32, s32);
extern void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_L39_0068A6D0(void *, s32, s32, f32, f32, f32, f32);
extern void func_L39_0068B2F8(void *, s32, s32);
extern void func_L39_006B7E68(void *);
extern s32 D_001DE380_sda;
__asm__(".extern D_001DE380_sda, 4");

/* mp_team_skin_open: (screen) Screen 34 (team and skin picker). Load up to eight teams, apply
 * the caller's permissions and restore the current team and skin. */
void func_L39_006CB930(TeamSkinScreen *screen)
{
    TeamSkinLabelsRef colors;
    TeamSkinLabelsRef teamLabels;
    TeamSkinWidget **item;
    s32 i;

    teamLabels.labels[0] = func_L39_0066C7D8(0);
    teamLabels.labels[1] = func_L39_0066C7D8(1);
    teamLabels.labels[2] = func_L39_0066C7D8(2);
    teamLabels.labels[3] = func_L39_0066C7D8(3);
    teamLabels.labels[4] = func_L39_0066C7D8(4);
    teamLabels.labels[5] = func_L39_0066C7D8(5);
    teamLabels.labels[6] = func_L39_0066C7D8(6);
    teamLabels.labels[7] = func_L39_0066C7D8(7);
    colors = teamLabels;
    func_L39_0067F100(0x420000);
    func_L39_0068AAB8(screen);
    func_L39_0068A4A8(screen, 0, 1, 0.602f, 0.666f, 0.065f, 0.435f, 0x332299DE);
    func_L39_00689F00(screen, 0, 3, 3, 1.5f, 1.5f, 0.435f, 0.048f, 0.05f, 0.1f);
    func_L39_0068A6D0(screen, 0, 0x332299DE, 0.602f, 0.667f, 0.455f, 0.15f);

    item = screen->items;
    for (i = 1; i >= 0; i--) {
        (*item)->methods->setFlags(*item, 0x40, 1);
        (*item)->methods->setFont(*item, 1);
        (*item)->methods->setTextOffset(*item, 1, 0.41500002f, 0.0f);
        item++;
    }

    if (screen->allowTeam != 0) {
        screen->items[0]->methods->setState(screen->items[0], 3, 0);
        func_L39_0068B2F8(screen, 0, 0);
    } else {
        screen->items[0]->methods->setState(screen->items[0], 2, 0);
        func_L39_0068B2F8(screen, 1, 0);
    }
    screen->items[0]->methods->setChoices(screen->items[0], (screen->teamCount > 8) ? 8 : screen->teamCount, &colors);
    if (screen->teamOut != 0) {
        screen->items[0]->methods->setSelection(screen->items[0], *screen->teamOut);
    }
    if (screen->skinOut != 0) {
        screen->items[1]->methods->setSelection(screen->items[1], *screen->skinOut);
    }
    func_L39_006B7E68(&D_001DE380_sda);
}
/* localdecomp:end func_L39_006CB930 */
