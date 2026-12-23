#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003EDAB8 */
extern u8 *squad_table[];

/* players_scan_unused: an empty loop over the eight players (`squad_table`) and the entries of their +0x68 block; compiled code with no effect. */
void players_scan_unused(void) {
    s32 i;
    s32 j;
    for (i = 0; i < 8; i++) {
        u8 *m = squad_table[i];
        if (m != 0) {
            s32 *v = *(s32 **)(m + 104);
            if (v != 0) {
                for (j = 0; j < v[0]; j++) {
                }
            }
        }
    }
}
/* localdecomp:end func_L40_003EDAB8 */

LINKER_REMNANT("asm/levels", func_L40_003EDB28);
