#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006A0950 */
extern int mp_error_dialog_methods[];
extern void mp_menu_destroy(struct MpErrorDialogScreen2 *, int);
/* Invalidate the frame and highlight ids before passing the flags to the base destructor. */
void mp_error_dialog_destroy(struct MpErrorDialogScreen2 *screen, int flags)
{
    screen->unk_60 = (int)mp_error_dialog_methods;
    screen->unk_2B0 = -1;
    screen->unk_2B4 = -1;
    screen->settings = -1;
    screen->unk_2BC = -1;
    screen->unk_2C4 = -1;
    screen->unk_2C8 = -1;
    screen->unk_2C0 = -1;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006A0950 */
