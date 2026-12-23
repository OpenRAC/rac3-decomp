#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006A0AC0 */
typedef struct MpDialogWidget MpDialogWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*f1C)(MpDialogWidget *, s32, s32);
    u8 pad20[4];
    void (*f24)(MpDialogWidget *, void *);
} MpDialogWidgetMethods;
struct MpDialogWidget {
    u8 pad0[0x60];
    MpDialogWidgetMethods *vt;
};
typedef struct {
    u8 pad0[4];
    s32 state;
} MpDialogElement;
typedef struct {
    u8 pad0[0x110];
    MpDialogWidget *w110;
    MpDialogWidget *w114;
    u8 pad118[4];
    MpDialogElement *t11C;
    u8 pad120[4];
    MpDialogElement *t124;
    MpDialogElement *t128;
} MpErrorDialogWidgets;
extern u8 mp_error_dialog_empty_text[];
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_enter(MpErrorDialogWidgets *);
extern s32 mp_menu_select_item(MpErrorDialogWidgets *, s32, s32);
/* mp_error_dialog_open: (screen) Screen 14 (error dialog). Clear the text widgets and give
 * focus to an enabled default button. */
void mp_error_dialog_open(MpErrorDialogWidgets *screen)
{
    mp_menu_slot_push(0x2F0000);
    mp_menu_enter(screen);
    screen->w110->vt->f24(screen->w110, mp_error_dialog_empty_text);
    screen->w110->vt->f1C(screen->w110, 2, 0);
    screen->w114->vt->f24(screen->w114, mp_error_dialog_empty_text);
    screen->w114->vt->f1C(screen->w114, 2, 0);
    if (screen->t11C->state == 3) mp_menu_select_item(screen, 3, 0);
    if (screen->t124->state == 3) mp_menu_select_item(screen, 5, 0);
    if (screen->t128->state == 3) mp_menu_select_item(screen, 6, 0);
}
/* localdecomp:end func_L39_006A0AC0 */

/* localdecomp:start func_L39_006A0BC8 */
extern void mp_menu_close(void *);
extern void mp_error_dialog_close(void *);

extern s32 mp_menu_slot_pop();
/* mp_error_dialog_close: (screen) Pop the GUI slot and close the error dialog widgets. */
void mp_error_dialog_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006A0BC8 */
