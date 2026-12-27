#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L12_003E6160 */

extern ShieldL12RemoveClass19E1Interface *class_vtable_get_kind0(s32, s32);
extern void moby_remove(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
} ShieldL12RemoveVars;


/* Removes the moby: if the word at pvars +0x30 is set, hands it to class 0x19E1's routines (the
   second only when b is non-zero), else deletes it. */
void shield_l12_remove(struct Moby *moby, s32 run_second) {
    if (((ShieldL12RemoveVars *)moby->pvar)->unk_30 != 0) {
        ShieldL12RemoveClass19E1Interface *handlers = class_vtable_get_kind0(6625, 108);
        handlers->unk_00(moby);
        if (run_second) {
            handlers->unk_04(moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L12_003E6160 */
