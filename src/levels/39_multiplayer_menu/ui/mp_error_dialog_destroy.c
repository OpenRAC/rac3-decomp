#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006A0950 */
extern int mp_error_dialog_methods[];
extern void mp_menu_destroy(char *, int);
/* mp_error_dialog_destroy: (screen, flags) Invalidate the frame and highlight ids before
 * passing the flags to the base destructor. */
void mp_error_dialog_destroy(char *screen, int flags)
{
    *(int *)(screen + 0x60) = (int)mp_error_dialog_methods;
    *(int *)(screen + 0x2B0) = -1;
    *(int *)(screen + 0x2B4) = -1;
    *(int *)(screen + 0x2B8) = -1;
    *(int *)(screen + 0x2BC) = -1;
    *(int *)(screen + 0x2C4) = -1;
    *(int *)(screen + 0x2C8) = -1;
    *(int *)(screen + 0x2C0) = -1;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006A0950 */
