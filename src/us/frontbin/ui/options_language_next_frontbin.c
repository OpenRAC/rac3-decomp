#include "names/us/frontbin.h"

#include "common.h"



/* localdecomp:start func_U_003B0D18 */
typedef struct {
    u8 pad[0xB7];
    u8 language;
} Settings;

extern Settings D_00143950;
extern void options_reload_language(void);

/* Goes to the next language of the disc (0, 2, 4 and back to 0) and loads its texts. */
void options_language_next_frontbin_us(void)
{
    Settings *settings = &D_00143950;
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
/* localdecomp:end func_U_003B0D18 */
