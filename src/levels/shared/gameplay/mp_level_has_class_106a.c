#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00577818 */
extern s16 D_L39_0024D740;
extern s32 current_level_mp;
__asm__(".extern D_L39_002412DC, 16");
extern s32 mp_id_is_listed(s32 a0);

/* Returns 1 if the current level id is 0x1A0A, -1 or 0x27, or class 0x106A is in the level's
   list; otherwise 0. The answer is computed once and cached. */
s32 mp_level_has_class_106a(void) {
    if (D_L39_0024D740 == 0) {
        s32 level_id = current_level_mp;
        D_L39_0024D740 = (level_id != 0x1A0A && level_id != -1 && level_id != 0x27 && !mp_id_is_listed(0x106A)) ? -1 : 1;
    }
    return D_L39_0024D740 == 1;
}
/* localdecomp:end func_L39_00577818 */
