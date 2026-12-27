#include "common.h"
#include "names/levels/level_03.h"
#include "structs/gameplay_types.h"


/* declared by functions of L03_003AFC08.c, which this file was cut from */
void crew_set_present(int, int);

/* localdecomp:start func_L03_003B0ED8 */
extern s32 crew_present_mask;

/* Sets (arg1 non-zero) or clears bit arg0 of the mask of characters present. */
void crew_set_present(s32 character, s32 present) {
    if (present != 0) {
        crew_present_mask |= 1 << character;
        return;
    }
    crew_present_mask &= ~(1 << character);
}
/* localdecomp:end func_L03_003B0ED8 */
