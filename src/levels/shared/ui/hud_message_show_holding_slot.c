#include "common.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L01_0041D0B0);

/* localdecomp:start func_L01_0041D0F8 */
extern void hud_message_show(void *, int);
extern s32 message_slot_show(int, int, int, int, int, int, int);
/* Passes a to `hud_message_show` with 1, then holds message slot 0 for one frame under owner 14
   with no text. */
void hud_message_show_holding_slot(void *a)
{
    hud_message_show(a, 1);
    message_slot_show(0, 14, 0, 1, 0, 0, 0);
}
/* localdecomp:end func_L01_0041D0F8 */

LINKER_REMNANT("asm/levels", func_L01_0041D138);
