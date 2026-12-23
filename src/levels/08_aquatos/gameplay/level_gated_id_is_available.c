#include "common.h"

typedef struct { int key; int off; } S_3FA8D8;

/* localdecomp:start func_L08_003FD438 */
/* PAL port of the NTSC-U match src/us/levels/func_L08_003FA8D8.c */

extern S_3FA8D8 D_L08_002D0E40[];
__asm__(".extern D_L08_002D0E40, 16");
extern unsigned char D_1D5570[8];
__asm__(".extern D_1D5570, 16");
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns 1 if the pair is satisfied: always in challenge mode; for id 0x67, when D_0014271D is
   set; otherwise when the id is listed in D_L08_002D0E40 with that same number or with its
   D_1D5570 byte set. */
int func_L08_003FD438(int id, int index) {
    int i;
    if (func_L01_0041A4F0(id, index) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L08_002D0E40[i].key != 0; i++) {
        if (id == D_L08_002D0E40[i].key) {
            if (D_L08_002D0E40[i].off == index || D_1D5570[D_L08_002D0E40[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L08_003FD438 */
