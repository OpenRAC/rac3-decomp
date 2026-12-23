#include "common.h"

/* localdecomp:start func_L39_0061E118 */
typedef struct S_0061E118 {
    u32 key;
    struct S_0061E118 *next;
} S_0061E118;

extern s32 D_L39_00245FD0[8] __attribute__((section(".sdata")));
extern s32 D_L39_0024CEE0[8] __attribute__((section(".sdata")));
extern S_0061E118 *D_L39_0024CEA0_0061E118[8] __attribute__((section(".sdata")));

/* Returns the owned record of a guber UID, or 0: tries the pool entry at the UID's index, then
   the type's used list. */
S_0061E118 *func_L39_0061E118(u32 uid)
{
    s32 type = (uid >> 24) & 0xF;
    S_0061E118 *record = (S_0061E118 *)(D_L39_0024CEE0[type] + (uid & 0xFFF) * D_L39_00245FD0[type]);
    if (record->key == uid) return record;
    for (record = D_L39_0024CEA0_0061E118[type]; record != 0; record = record->next) {
        if (record->key == uid) return record;
    }
    return 0;
}
/* localdecomp:end func_L39_0061E118 */

LINKER_REMNANT("asm/levels", func_L39_0061E1A0);
