#include "common.h"

typedef struct { int key; int off; } S_435998;

/* localdecomp:start func_L20_00438598 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_00435998.c */

extern S_435998 D_L20_002DB240[];
__asm__(".extern D_L20_002DB240, 16");
extern unsigned char D_1D5570[8];
__asm__(".extern D_1D5570, 16");
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns 1 if func_L01_0041A4F0 does, or if id is 0x67 and its own flag is set, or if id has a
   row in the table at D_L20_002DB240 whose value equals slot or whose entry in D_1D5570 is set;
   else 0. */
int func_L20_00438598(int id, int slot) {
    int i;
    if (func_L01_0041A4F0(id, slot) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L20_002DB240[i].key != 0; i++) {
        if (id == D_L20_002DB240[i].key) {
            if (D_L20_002DB240[i].off == slot || D_1D5570[D_L20_002DB240[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L20_00438598 */
