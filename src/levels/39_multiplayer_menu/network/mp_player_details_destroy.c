#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006B41E8 */
extern u8 mp_player_details_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_player_details_destroy: (screen, flags) Restore the Player Details method table and call
 * the base destructor with the supplied flags. */
void mp_player_details_destroy(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = mp_player_details_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006B41E8 */

/* localdecomp:start func_L39_006B4210 */
typedef struct PlayerDetailsWidget PlayerDetailsWidget;
typedef struct PlayerDetailsWidgetMethods {
    u8 pad0[0x1C];
    s32 (*setState)(PlayerDetailsWidget *, s32, s32);
    u8 pad20[0x40 - 0x20];
    s32 (*setFont)(PlayerDetailsWidget *, s32);
    s32 (*setTextOffset)(PlayerDetailsWidget *, s32, f32, f32);
    u8 pad48[0x4C - 0x48];
    s32 (*setFlags)(PlayerDetailsWidget *, s32, s32);
    u8 pad50[0x54 - 0x50];
    void (*fn54)(PlayerDetailsWidget *, s32);
    u8 pad58[0x5C - 0x58];
    void (*fn5C)(PlayerDetailsWidget *, f32);
    u8 pad60[0xB4 - 0x60];
    void (*fnB4)(PlayerDetailsWidget *);
} PlayerDetailsWidgetMethods;
struct PlayerDetailsWidget {
    u8 pad0[0x60];
    PlayerDetailsWidgetMethods *methods;
};
typedef struct PlayerDetailsScreen {
    u8 pad0[0x110];
    PlayerDetailsWidget *items[26];
    u8 pad178[0x2B5 - 0x178];
    u8 requestStats;
    u8 requestAccount;
    u8 pad2B7[0x2D8 - 0x2B7];
    u8 clanPending;
    u8 requestBuddies;
    u8 pad2DA[0x2E0 - 0x2DA];
    u8 requestIgnore;
    u8 pad2E1[0x2E8 - 0x2E1];
    u8 requestClan;
    u8 clanFlag;
    u8 isMember;
    u8 invited;
} PlayerDetailsScreen;
typedef struct PlayerDetailsClanData {
    u8 pad0[0x38];
    void *clan;
} PlayerDetailsClanData;

__asm__(".extern D_0024D760, 16");
extern s32 *mp_lobby_services;
extern f32 D_001DD854_sda;
extern f32 D_001DD858_sda;
extern f32 D_001DD85C_sda;
extern f32 D_001DD860_sda;
extern f32 D_001DD864_sda;
extern f32 D_001DD868_sda;
extern f32 D_001DD86C_sda;
extern f32 D_001DD870_sda;
extern f32 D_001DD874_sda;
extern f32 D_001DD878_sda;
extern f32 D_001DD87C_sda;
extern f32 D_001DD880_sda;
extern f32 D_001DD884_sda;
extern f32 D_001DD888_sda;
extern f32 D_001DD88C_sda;
extern f32 D_001DD890_sda;
extern f32 D_001DD894_sda;
extern f32 D_001DD898_sda;
extern f32 D_001DD89C_sda;
extern f32 D_001DD8A0_sda;
extern f32 D_001DD8A4_sda;
extern f32 D_001DD8A8_sda;
extern f32 D_001DD8AC_sda;
extern f32 D_001DD8B0_sda;
extern f32 D_001DD8B4_sda;
extern s32 text_get(s32);
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);
extern void mp_menu_scroll_arrow_set(void *, s32, u32, f32, f32, f32, f32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
extern void mp_menu_enter(void *);
extern s32 mp_clan_refresh(void *, s32);

/* mp_player_details_open: (screen) Screen 27 (Player Details). Set up the profile panels and
 * request account, buddy, ignore and clan data. */
void mp_player_details_open(PlayerDetailsScreen *screen)
{
    PlayerDetailsWidget *widget;
    s32 i;

    mp_menu_slot_push(0x3B0000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(screen, text_get(0xF88));
    mp_menu_set_footer_left(screen, text_get(0x124));
    mp_menu_footer_centre_set(screen, text_get(0x160E), 0x706EC8FF, 1.0f, 1.0f);
    mp_menu_set_footer_right(screen, text_get(0xCD5));
    mp_menu_scroll_arrow_set(screen, 0, 0x332299DE, D_001DD854_sda, D_001DD858_sda, D_001DD85C_sda, D_001DD860_sda);
    mp_menu_scroll_arrow_set(screen, 1, 0x332299DE, D_001DD864_sda, D_001DD868_sda, D_001DD86C_sda, D_001DD870_sda);
    mp_menu_scroll_arrow_set(screen, 2, 0x332299DE, D_001DD874_sda, D_001DD878_sda, D_001DD87C_sda, D_001DD880_sda);
    mp_menu_scroll_arrow_set(screen, 3, 0x332299DE, D_001DD884_sda, D_001DD888_sda, D_001DD88C_sda, D_001DD890_sda);
    mp_menu_scroll_arrow_set(screen, 4, 0x332299DE, D_001DD894_sda, D_001DD898_sda, D_001DD89C_sda, D_001DD8A0_sda);
    mp_menu_highlight_set(screen, 0, 3, 3, 1.5f, 1.5f, D_001DD89C_sda - D_001DD8A4_sda, D_001DD8AC_sda, D_001DD8B0_sda, D_001DD8B4_sda);

    mp_menu_row_bars_set(screen, 0, 2, 0x332299DE, D_001DD874_sda,
                      (D_001DD878_sda + ((D_001DD880_sda - D_001DD8A4_sda) * -0.5f) / 3.0f) + D_001DD8A8_sda,
                      (D_001DD878_sda + ((D_001DD880_sda - D_001DD8A4_sda) * 0.5f) / 3.0f) - (D_001DD878_sda + ((D_001DD880_sda - D_001DD8A4_sda) * -0.5f) / 3.0f),
                      D_001DD87C_sda - D_001DD8A4_sda);
    mp_menu_row_bars_set(screen, 1, 7, 0x332299DE, D_001DD884_sda,
                      (D_001DD888_sda + ((D_001DD890_sda - D_001DD8A4_sda) * -3.0f) / 8.0f) + D_001DD8A8_sda,
                      (D_001DD888_sda + ((D_001DD890_sda - D_001DD8A4_sda) * -2.0f) / 8.0f) - (D_001DD888_sda + ((D_001DD890_sda - D_001DD8A4_sda) * -3.0f) / 8.0f),
                      D_001DD88C_sda - D_001DD8A4_sda);
    mp_menu_row_bars_set(screen, 2, 4, 0x332299DE, D_001DD894_sda,
                      (D_001DD898_sda + ((D_001DD8A0_sda - D_001DD8A4_sda) * -1.5f) / 5.0f) + D_001DD8A8_sda,
                      (D_001DD898_sda + ((D_001DD8A0_sda - D_001DD8A4_sda) * -0.5f) / 5.0f) - (D_001DD898_sda + ((D_001DD8A0_sda - D_001DD8A4_sda) * -1.5f) / 5.0f),
                      D_001DD89C_sda - D_001DD8A4_sda);
    mp_menu_enter(screen);

    widget = screen->items[1];
    widget->methods->setState(widget, 1, 0);
    widget = screen->items[1];
    widget->methods->fnB4(widget);
    widget = screen->items[1];
    widget->methods->fn54(widget, 0);
    for (i = 0; i < 9; i++) {
        screen->items[i + 2]->methods->setFlags(screen->items[i + 2], 0x40, 1);
        screen->items[i + 2]->methods->setTextOffset(screen->items[i + 2], 1, D_001DD89C_sda - D_001DD8A4_sda, 0.0f);
    }
    widget = screen->items[13];
    widget->methods->fnB4(widget);
    widget = screen->items[14];
    widget->methods->fnB4(widget);
    widget = screen->items[15];
    widget->methods->fnB4(widget);
    widget = screen->items[16];
    widget->methods->fnB4(widget);
    widget = screen->items[17];
    widget->methods->fnB4(widget);
    widget = screen->items[18];
    widget->methods->fnB4(widget);
    widget = screen->items[19];
    widget->methods->fnB4(widget);
    widget = screen->items[20];
    widget->methods->fnB4(widget);
    widget = screen->items[21];
    widget->methods->fnB4(widget);
    widget = screen->items[2];
    widget->methods->setState(widget, 2, 0);
    widget = screen->items[3];
    widget->methods->setState(widget, 2, 0);
    widget = screen->items[4];
    widget->methods->setState(widget, 2, 0);
    widget = screen->items[5];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[6];
    widget->methods->setState(widget, 2, 0);
    widget = screen->items[7];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[8];
    widget->methods->setState(widget, 2, 0);
    widget = screen->items[9];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[10];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[20];
    widget->methods->setTextOffset(widget, 1, 1.0f, 0.0f);
    for (i = 0; i < 10; i++) {
        PlayerDetailsWidget *item = screen->items[i + 11];
        item->methods->setFont(item, 1);
        item->methods->fn5C(item, 0.375f);
        item->methods->fn54(item, 1);
        item->methods->setState(item, 1, 0);
        item->methods->fnB4(item);
    }
    {
        PlayerDetailsWidget *item = screen->items[21];
        item->methods->setFont(item, 1);
        item->methods->setState(item, 1, 0);
    }
    widget = screen->items[22];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[23];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[24];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[25];
    widget->methods->setState(widget, 0, 0);
    screen->clanFlag = 1;
    screen->clanPending = 1;
    screen->isMember = 0;
    screen->invited = 0;
    mp_clan_refresh((void *)mp_lobby_services[0x38 / 4], 0);
    screen->requestBuddies = 1;
    screen->requestIgnore = 1;
    screen->requestClan = 1;
    screen->requestAccount = 1;
    screen->requestStats = 1;
}
/* localdecomp:end func_L39_006B4210 */

/* localdecomp:start func_L39_006B4898 */
extern void mp_menu_close(void *);
extern void mp_player_details_close(void *);

extern s32 mp_menu_slot_pop();
/* mp_player_details_close: (screen) Pop the GUI slot and close the Player Details widgets. */
void mp_player_details_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006B4898 */
