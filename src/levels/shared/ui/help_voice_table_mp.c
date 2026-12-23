#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0059A7A8 */
extern u8 mp_menu_language_index __attribute__((section(".data")));
extern u8 help_voice_table_default[];
extern u8 help_voice_table_language2[];
extern u8 help_voice_table_language3[];
extern u8 help_voice_table_language4[];
extern u8 help_voice_table_language5[];

/* Returns the table for the current language (`mp_menu_language_index`); the help message code checks a row's
   voice line against it. Languages 0, 1 and unknown values share the first table. */
void *help_voice_table_mp(void) {
    switch (mp_menu_language_index) {
    case 0:
    case 1:
    default:
        return help_voice_table_default;
    case 2:
        return help_voice_table_language2;
    case 3:
        return help_voice_table_language3;
    case 4:
        return help_voice_table_language4;
    case 5:
        return help_voice_table_language5;
    }
}
/* localdecomp:end func_L39_0059A7A8 */
