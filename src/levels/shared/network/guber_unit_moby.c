#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} GuberUnitMobyUnit;


/* localdecomp:start func_L40_0053FFD8 */
/*
 * Returns the moby of a unit-table entry (struct GuberUnit +0x1C).
 * @return the moby pointer.
 */
s32 guber_unit_moby(GuberUnitMobyUnit *unit) {
    return (unit->unk_1C);
}
/* localdecomp:end func_L40_0053FFD8 */
