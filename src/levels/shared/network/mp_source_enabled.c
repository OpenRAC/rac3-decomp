#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0066F948.c, which this file was cut from */
extern u8 *mp_match_settings_ptr[];

/* localdecomp:start func_L39_00672208 */
extern u8 *mp_match_settings_ptr[];
extern s32 mp_source_to_stat_slot(void);

/* Returns the bit of the match settings byte at +0x199 for the source code passed in the first
   argument register; 1 when there are no settings. */
s32 mp_source_enabled(void) {
    u8 *settings = mp_match_settings_ptr[0];
    s32 result = 1;
    if (settings != 0) {
        s32 mask = settings[409];
        result = (mask >> mp_source_to_stat_slot()) & 1;
    }
    return result;
}
/* localdecomp:end func_L39_00672208 */
