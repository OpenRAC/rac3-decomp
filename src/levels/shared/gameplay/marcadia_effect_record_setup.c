#include "common.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L04_00433DE8);

/* localdecomp:start func_L04_00433E40 */
extern f32 D_L04_001D6AF4;
extern s32 D_L04_001D6AB0;
extern u8 D_L04_001D6AA5;
extern s32 D_L04_002E7220[];

/* Fills in part of the record at D_L04_002E7220 (a pointer to D_L04_001D6AB0 and an enable
   word), sets D_L04_001D6AF4 to 1.0 and clears the byte at D_L04_001D6AA5. */
void marcadia_effect_record_setup(void) {
    D_L04_001D6AF4 = 1.0f;
    D_L04_002E7220[8] = (s32)&D_L04_001D6AB0;
    D_L04_002E7220[12] = 1;
    D_L04_001D6AA5 = 0;
}
/* localdecomp:end func_L04_00433E40 */
