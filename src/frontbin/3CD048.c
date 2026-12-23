#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003CD058();
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003CD048);

/* US draft of func_003CD058 (rac3-uya-decomp func_003C7AE8, commit 13cf5c5), names moved to PAL addresses
   where known. The US call to func_003C1A90 is the PAL function func_003C6FE0 (src/frontbin/3C6FB0.c). */


/* localdecomp:start func_003CD058 */
typedef struct N_3C7AE8 { u8 p0[0x20]; s8 state; u8 p21[0x7]; struct N_3C7AE8 *next; u8 p2C[0x8]; u16 mode_bits; u8 p36[0x2E]; void (*update)(struct N_3C7AE8 *); } N_3C7AE8;
extern N_3C7AE8 *func_003C7550();
extern void func_003C6FE0();
extern void func_003C7C38();
extern u8 D_001DA4AC[];
extern N_3C7AE8 *D_001DA4A8;
/* Runs every moby in the list once per frame: advances its animation, calls its update function
   and updates its bounds, each skipped by a flag at +0x34. Mobys with a negative state are
   skipped entirely. */
void func_003CD058(void) {
    N_3C7AE8 *moby;
    moby = D_001DA4A8 = func_003C7550(D_001DA4AC);
    while (moby != 0) {
        if (moby->state >= 0) {
            if ((moby->mode_bits & 0x40) == 0) {
                func_003C6FE0(moby);
            }
            if (moby->update != 0 && (moby->mode_bits & 2) == 0) {
                moby->update(moby);
            }
            if ((moby->mode_bits & 4) == 0) {
                func_003C7C38(moby);
            }
        }
        moby = moby->next;
    }
}
/* localdecomp:end func_003CD058 */

LINKER_REMNANT("asm/remnants", func_003CD100);
