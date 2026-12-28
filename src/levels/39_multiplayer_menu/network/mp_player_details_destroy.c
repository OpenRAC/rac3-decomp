#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_camera.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_006B41E8 */
extern u8 mp_player_details_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* Restore the Player Details method table and call the base destructor with the supplied flags. */
void mp_player_details_destroy(struct MpErrorDialogScreen2 *screen, s32 flags)
{
    screen->unk_60 = mp_player_details_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006B41E8 */

/* localdecomp:start func_L39_006B4210 */
#ifdef VERSION_KR
__asm__(".extern D_001DD854_sda, 4");
__asm__(".extern D_001DD858_sda, 4");
__asm__(".extern D_001DD85C_sda, 4");
__asm__(".extern D_001DD860_sda, 4");
__asm__(".extern D_001DD864_sda, 4");
__asm__(".extern D_001DD868_sda, 4");
__asm__(".extern D_001DD86C_sda, 4");
__asm__(".extern D_001DD870_sda, 4");
__asm__(".extern D_001DD874_sda, 4");
__asm__(".extern D_001DD878_sda, 4");
__asm__(".extern D_001DD87C_sda, 4");
__asm__(".extern D_001DD880_sda, 4");
__asm__(".extern D_001DD884_sda, 4");
__asm__(".extern D_001DD888_sda, 4");
__asm__(".extern D_001DD88C_sda, 4");
__asm__(".extern D_001DD890_sda, 4");
__asm__(".extern D_001DD894_sda, 4");
__asm__(".extern D_001DD898_sda, 4");
__asm__(".extern D_001DD89C_sda, 4");
__asm__(".extern D_001DD8A0_sda, 4");
__asm__(".extern D_001DD8A4_sda, 4");
__asm__(".extern D_001DD8A8_sda, 4");
__asm__(".extern D_001DD8AC_sda, 4");
__asm__(".extern D_001DD8B0_sda, 4");
__asm__(".extern D_001DD8B4_sda, 4");
#endif
typedef struct PlayerDetailsScreen {
    u8 pad0[0x110];
    struct MpWidget *items[26];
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

/*
 * Screen 27 (Player Details). Set up the profile panels and request account, buddy, ignore and
 * clan data.
 */
void mp_player_details_open(PlayerDetailsScreen *screen)
{
    struct MpWidget *widget;
    s32 i;

    mp_menu_slot_push(0x3B0000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(screen, text_get(0xF88));
#ifdef VERSION_KR
    mp_menu_set_footer_left(screen, text_get(0x124));
    mp_menu_footer_centre_set(screen, text_get(0x1FEB), 0x706EC8FF, 1.0f, 1.0f);
    mp_menu_set_footer_left(screen, text_get(0x1FE9));
    mp_menu_set_footer_right(screen, text_get(0xCD5));
#else
    mp_menu_set_footer_left(screen, text_get(MP_FOOTER_TEXT));
#ifdef VERSION_ASIA
    mp_menu_set_footer_left(screen, text_get(MP_FOOTER_TEXT));
#endif
    mp_menu_footer_centre_set(screen, text_get(0x160E), 0x706EC8FF, 1.0f, 1.0f);
    mp_menu_set_footer_right(screen, text_get(0xCD5));
#endif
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
    widget->vtable->on_state_change(widget, 1, 0);
    widget = screen->items[1];
    widget->vtable->clear_text(widget);
    widget = screen->items[1];
    widget->vtable->set_value_align(widget, 0);
    for (i = 0; i < 9; i++) {
        screen->items[i + 2]->vtable->set_flags(screen->items[i + 2], 0x40, 1);
        screen->items[i + 2]->vtable->set_shrink_to_fit(screen->items[i + 2], 1, D_001DD89C_sda - D_001DD8A4_sda, 0.0f);
    }
    widget = screen->items[13];
    widget->vtable->clear_text(widget);
    widget = screen->items[14];
    widget->vtable->clear_text(widget);
    widget = screen->items[15];
    widget->vtable->clear_text(widget);
    widget = screen->items[16];
    widget->vtable->clear_text(widget);
    widget = screen->items[17];
    widget->vtable->clear_text(widget);
    widget = screen->items[18];
    widget->vtable->clear_text(widget);
    widget = screen->items[19];
    widget->vtable->clear_text(widget);
    widget = screen->items[20];
    widget->vtable->clear_text(widget);
    widget = screen->items[21];
    widget->vtable->clear_text(widget);
    widget = screen->items[2];
    widget->vtable->on_state_change(widget, 2, 0);
    widget = screen->items[3];
    widget->vtable->on_state_change(widget, 2, 0);
    widget = screen->items[4];
    widget->vtable->on_state_change(widget, 2, 0);
    widget = screen->items[5];
    widget->vtable->on_state_change(widget, 0, 0);
    widget = screen->items[6];
    widget->vtable->on_state_change(widget, 2, 0);
    widget = screen->items[7];
    widget->vtable->on_state_change(widget, 0, 0);
    widget = screen->items[8];
    widget->vtable->on_state_change(widget, 2, 0);
    widget = screen->items[9];
    widget->vtable->on_state_change(widget, 0, 0);
    widget = screen->items[10];
    widget->vtable->on_state_change(widget, 0, 0);
    widget = screen->items[20];
    widget->vtable->set_shrink_to_fit(widget, 1, 1.0f, 0.0f);
    for (i = 0; i < 10; i++) {
        struct MpWidget *item = screen->items[i + 11];
        item->vtable->set_font_mode(item, 1);
        item->vtable->set_value_offset(item, 0.375f);
        item->vtable->set_value_align(item, 1);
        item->vtable->on_state_change(item, 1, 0);
        item->vtable->clear_text(item);
    }
    {
        struct MpWidget *item = screen->items[21];
        item->vtable->set_font_mode(item, 1);
        item->vtable->on_state_change(item, 1, 0);
    }
    widget = screen->items[22];
    widget->vtable->on_state_change(widget, 0, 0);
    widget = screen->items[23];
    widget->vtable->on_state_change(widget, 0, 0);
    widget = screen->items[24];
    widget->vtable->on_state_change(widget, 0, 0);
    widget = screen->items[25];
    widget->vtable->on_state_change(widget, 0, 0);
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
/* Pop the GUI slot and close the Player Details widgets. */
void mp_player_details_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006B4898 */
