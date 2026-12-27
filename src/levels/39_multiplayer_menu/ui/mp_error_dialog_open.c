#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_006A0AC0 */
typedef struct MpDialogWidget MpDialogWidget;
extern u8 mp_error_dialog_empty_text[];
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_enter(MpErrorDialogWidgets *);
extern s32 mp_menu_select_item(MpErrorDialogWidgets *, s32, s32);
/* Screen 14 (error dialog). Clear the text widgets and give focus to an enabled default button. */
void mp_error_dialog_open(MpErrorDialogWidgets *screen)
{
    mp_menu_slot_push(0x2F0000);
    mp_menu_enter(screen);
    screen->unk_110->vt->unk_24(screen->unk_110, mp_error_dialog_empty_text);
    screen->unk_110->vt->unk_1C(screen->unk_110, 2, 0);
    screen->unk_114->vt->unk_24(screen->unk_114, mp_error_dialog_empty_text);
    screen->unk_114->vt->unk_1C(screen->unk_114, 2, 0);
    if (screen->unk_11C->state == 3) mp_menu_select_item(screen, 3, 0);
    if (screen->unk_124->state == 3) mp_menu_select_item(screen, 5, 0);
    if (screen->unk_128->state == 3) mp_menu_select_item(screen, 6, 0);
}
/* localdecomp:end func_L39_006A0AC0 */

/* localdecomp:start func_L39_006A0BC8 */
extern void mp_menu_close(void *);
extern void mp_error_dialog_close(void *);

extern s32 mp_menu_slot_pop();
/* Pop the GUI slot and close the error dialog widgets. */
void mp_error_dialog_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006A0BC8 */
