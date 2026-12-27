#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_U_003B64D8 */

extern struct DisplayIs50hz display_is_50hz_us;
extern void options_reload_language(void);

/* Goes to the next language of the disc (0, 2, 4 and back to 0) and loads its texts. */
void options_language_next_us(void)
{
    struct DisplayIs50hz *settings = &display_is_50hz_us;
    u32 current = settings->language;

    if (current == 0) {
        settings->language = 2;
    } else if (current == 2) {
        settings->language = 4;
    } else if (current == 4) {
        settings->language = 0;
    }

    options_reload_language();
}
/* localdecomp:end func_U_003B64D8 */
