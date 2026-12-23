#include "common.h"
#include "names/us/boot_elf.h"

/* localdecomp:start func_U_003B64D8 */
typedef struct {
    u8 pad[0xB7];
    u8 language;
} Settings_003B64D8;

extern Settings_003B64D8 display_is_50hz_us;
extern void options_reload_language(void);

void func_U_003B64D8(void)
{
    Settings_003B64D8 *settings = &display_is_50hz_us;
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
