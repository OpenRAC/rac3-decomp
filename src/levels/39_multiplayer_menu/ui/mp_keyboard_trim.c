#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006ABBB8 */
s32 mp_strlen(u8 *);

/* from rac4-decomp's func_L00_0071AC50, renamed, constants adapted */
/* Remove trailing spaces in place and return the edit buffer for copying to the caller. */
u8 *mp_keyboard_trim(struct MpKeyboardScreen *screen) {
    u8 *text = screen->text;
    s32 length = mp_strlen(text) - 1;
    if (length > 0 && text[length] == 0x20) {
        do {
            length--;
        } while (length > 0 && text[length] == 0x20);
    }
    text[length + 1] = 0;
    return text;
}
/* localdecomp:end func_L39_006ABBB8 */

LINKER_REMNANT("asm/levels", func_L39_006ABC28);
