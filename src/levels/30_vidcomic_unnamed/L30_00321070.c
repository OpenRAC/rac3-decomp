#include "common.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00321070 */
/* Stores a value in the float at pvars +0xF4 of the moby, if it and its pvars exist. */
void func_L30_00321070(struct Moby *moby, f32 value) {
    struct ClassL30_00321070Vars *pvars;

    if (moby != 0) {
        pvars = moby->pvar;
        if (pvars != 0) {
            pvars->unk_F4 = value;
        }
    }
}
/* localdecomp:end func_L30_00321070 */
