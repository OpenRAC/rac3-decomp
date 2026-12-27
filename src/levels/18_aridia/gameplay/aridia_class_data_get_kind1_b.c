#include "common.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"
#include "pvars/aridia.h"
#include "structs/moby.h"

/* localdecomp:start func_L18_003E9E30 */
extern s32 D_L18_001DF4C0;
/* Returns D_L18_001DF4C0 and writes 28 to *a2 when a1 is 1, otherwise returns 0; probably a moby
   class's lookup of a table by kind. */
s32 *aridia_class_data_get_kind1_b(s32 a0, s32 kind, s32 *size) {
    if (kind == 1) {
        *size = 28;
        return &D_L18_001DF4C0;
    }
    return 0;
}
/* localdecomp:end func_L18_003E9E30 */

/* localdecomp:start func_L18_003E9E50 */
extern void *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);

/* In state 0, if the word at pvars +0x30 is positive, hands the moby to the first routine of
   class 0x19E1's table 0x6C (marking the pvars so this happens once); otherwise enters state 1. */
void aridia_class_19e1_handoff_update(struct Moby *moby) {
    struct ClassL18_003e9e50Vars *pvars = moby->pvar;
    void *handler;

    if (moby->state == 0) {
        if (pvars->unk_30 > 0) {
            handler = class_vtable_get_kind0(0x19E1, 0x6C);
            pvars->unk_30 = -1;
            pvars->unk_3E = 2;
            ((void (*)(u8 *))(*(void **)handler))(moby);
        } else {
            moby_set_state(moby, 1, -1);
        }
    }
}
/* localdecomp:end func_L18_003E9E50 */
