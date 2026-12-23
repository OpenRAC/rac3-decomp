#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L03_0034B2F0);

/* localdecomp:start func_L03_0034B348 */
extern u8 level_current;
extern u8 story_flags[];
extern u8 player_bolts[];
extern u8 hero[];
extern void request_level_change(s32 a0, s32 a1);
/* Records the current level number, clears a set of per-visit counters and flags, and requests a
   change to the given level. */
void level_visit_start(s32 level) {
    u8 current_level = level_current;
    u8 *p = story_flags;
    u8 *g = hero;
    u8 *q;
    s32 *slot;
    s32 i;
    p[80] = current_level;
    p[82] = 0;
    p[85] = 0;
    p[86] = 0;
    *(s32 *)(g + 6904) = 0;
    p[87] = 0;
    *(s32 *)(g + 6968) = 0;
    q = player_bolts;
    *(s16 *)(q + 114) = 0;
    *(s16 *)(q + 112) = 0;
    q[116] = 0;
    q[118] = 0;
    q[117] = 0;
    q[119] = 0;
    slot = (s32 *)(q + 108);
    for (i = 3; i >= 0; i--) {
        *slot-- = 0;
    }
    request_level_change(level, 1);
}
/* localdecomp:end func_L03_0034B348 */
