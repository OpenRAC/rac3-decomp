#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003F6A80 */
typedef s32 (*Fn003F4470)(s32, s32, s32, s32, s32);
extern s32 class_vtable_get(s32, s32, s32);
/* Looks up the handler table of moby class 2491 and calls its first entry with the same five
   arguments; returns 0 when there is no table. */
s32 class_9bb_call_first_handler(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0) {
    Fn003F4470 *f = class_vtable_get(2491, 0, 4);
    if (f == 0) {
        return 0;
    }
    return (*f)(a0, a1, a2, a3, t0);
}
/* localdecomp:end func_L03_003F6A80 */

LINKER_REMNANT("asm/levels", func_L03_003F6B10);
