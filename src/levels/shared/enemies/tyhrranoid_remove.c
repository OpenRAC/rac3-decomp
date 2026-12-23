#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_remove.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} TakeoverClassVtable;

/* localdecomp:start func_L13_003AE5F8 */

extern TakeoverClassVtable *class_vtable_get_kind0(s32, s32);
extern void moby_remove(void *);

/* Removes the moby: if the word at pvars +0x260 is set, hands it to class 0x19E1's routines (the
   second only when b is non-zero), else deletes it. */
void tyhrranoid_remove(u8 *moby, s32 run_second) {
    if (*(s32 *)(*(u8 **)(moby + 0x68) + 0x260) != 0) {
        TakeoverClassVtable *handlers = class_vtable_get_kind0(6625, 108);
        handlers->f0(moby);
        if (run_second) {
            handlers->f4(moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L13_003AE5F8 */

/* localdecomp:start func_L13_003AE678 */
extern void tyhrranoid_remove_003AE678(u8 *, s32);

/* from rac2-decomp's func_0012B3C0, renamed (constants adapted) */
void tyhrranoid_remove_full(u8 *moby)
{
    tyhrranoid_remove_003AE678(moby, 1);
}
/* localdecomp:end func_L13_003AE678 */
