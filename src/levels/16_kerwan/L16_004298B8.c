#include "common.h"

typedef struct { int key; int off; } S_00426FF8;

/* localdecomp:start func_L16_004298B8 */
/* PAL port of the NTSC-U match src/us/levels/func_L16_00426FF8.c */

extern S_00426FF8 D_L16_002DCFC0[];
__asm__(".extern D_L16_002DCFC0, 16");
extern unsigned char D_1D5570[8];
__asm__(".extern D_1D5570, 16");
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns whether an id counts as available for an index: true if func_L01_0041A4F0 says so, if
   id 0x67 has its flag set, or if the id's table entry names that index or has its flag set. */
int func_L16_004298B8(int id, int index) {
    int i;
    if (func_L01_0041A4F0(id, index) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L16_002DCFC0[i].key != 0; i++) {
        if (id == D_L16_002DCFC0[i].key) {
            if (D_L16_002DCFC0[i].off == index || D_1D5570[D_L16_002DCFC0[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L16_004298B8 */
