#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006CB8D8 */
extern void mp_menu_elements_create(void *, void *, void *, void *, void *, void *, f32, f32, f32, f32, f32);

/* mp_team_skin_frame: (screen) Create the shared frame and highlight elements for team and skin
 * picker. */
void mp_team_skin_frame(void *screen)
{
    u8 scratch[16];

    mp_menu_elements_create(screen, scratch, scratch, scratch, scratch, scratch, 0.6f, 0.5f, 1.0f, 1.0f, 1.5f);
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

extern s32 mp_team_name_get(s32);
extern void mp_menu_slot_push(s32);
extern void mp_menu_enter(void *);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_menu_scroll_arrow_set(void *, s32, s32, f32, f32, f32, f32);
extern void mp_menu_select_item(void *, s32, s32);
extern void mp_profile_editor_set_preview_position(void *);
extern s32 D_001DE380_sda;
__asm__(".extern D_001DE380_sda, 4");

/* mp_team_skin_open: (screen) Screen 34 (team and skin picker). Load up to eight teams, apply
 * the caller's permissions and restore the current team and skin. */
void mp_team_skin_open(TeamSkinScreen *screen)
{
    TeamSkinLabelsRef colors;
    TeamSkinLabelsRef teamLabels;
    TeamSkinWidget **item;
    s32 i;

    teamLabels.labels[0] = mp_team_name_get(0);
    teamLabels.labels[1] = mp_team_name_get(1);
    teamLabels.labels[2] = mp_team_name_get(2);
    teamLabels.labels[3] = mp_team_name_get(3);
    teamLabels.labels[4] = mp_team_name_get(4);
    teamLabels.labels[5] = mp_team_name_get(5);
    teamLabels.labels[6] = mp_team_name_get(6);
    teamLabels.labels[7] = mp_team_name_get(7);
    colors = teamLabels;
    mp_menu_slot_push(0x420000);
    mp_menu_enter(screen);
    mp_menu_row_bars_set(screen, 0, 1, 0.602f, 0.666f, 0.065f, 0.435f, 0x332299DE);
    mp_menu_highlight_set(screen, 0, 3, 3, 1.5f, 1.5f, 0.435f, 0.048f, 0.05f, 0.1f);
    mp_menu_scroll_arrow_set(screen, 0, 0x332299DE, 0.602f, 0.667f, 0.455f, 0.15f);

    item = screen->items;
    for (i = 1; i >= 0; i--) {
        (*item)->methods->setFlags(*item, 0x40, 1);
        (*item)->methods->setFont(*item, 1);
        (*item)->methods->setTextOffset(*item, 1, 0.41500002f, 0.0f);
        item++;
    }

    if (screen->allowTeam != 0) {
        screen->items[0]->methods->setState(screen->items[0], 3, 0);
        mp_menu_select_item(screen, 0, 0);
    } else {
        screen->items[0]->methods->setState(screen->items[0], 2, 0);
        mp_menu_select_item(screen, 1, 0);
    }
    screen->items[0]->methods->setChoices(screen->items[0], (screen->teamCount > 8) ? 8 : screen->teamCount, &colors);
    if (screen->teamOut != 0) {
        screen->items[0]->methods->setSelection(screen->items[0], *screen->teamOut);
    }
    if (screen->skinOut != 0) {
        screen->items[1]->methods->setSelection(screen->items[1], *screen->skinOut);
    }
    mp_profile_editor_set_preview_position(&D_001DE380_sda);
}
/* localdecomp:end func_L39_006CB930 */
