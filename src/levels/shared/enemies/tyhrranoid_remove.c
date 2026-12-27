#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_remove.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"


/* localdecomp:start func_L13_003AE5F8 */

extern TakeoverClassVtable *class_vtable_get_kind0(s32, s32);
extern void moby_remove(void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x260];
    /* 0x260 */ s32 unk_260;
} TyhrranoidRemoveVars;


/* Removes the moby: if the word at pvars +0x260 is set, hands it to class 0x19E1's routines (the
   second only when b is non-zero), else deletes it. */
void tyhrranoid_remove(struct Moby *moby, s32 run_second) {
    if (((TyhrranoidRemoveVars *)moby->pvar)->unk_260 != 0) {
        TakeoverClassVtable *handlers = class_vtable_get_kind0(6625, 108);
        handlers->unk_00(moby);
        if (run_second) {
            handlers->unk_04(moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L13_003AE5F8 */

/* localdecomp:start func_L13_003AE678 */
extern void tyhrranoid_remove_003AE678(struct Moby *, s32);

/* from rac2-decomp's func_0012B3C0, renamed (constants adapted) */
void tyhrranoid_remove_full(struct Moby *moby)
{
    tyhrranoid_remove_003AE678(moby, 1);
}
/* localdecomp:end func_L13_003AE678 */
