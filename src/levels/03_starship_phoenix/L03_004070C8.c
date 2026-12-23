#include "common.h"

typedef struct { int id; int required; } S_404848;

/* localdecomp:start func_L03_004070C8 */
/* PAL port of the NTSC-U match src/us/levels/func_L03_00404848.c */

extern S_404848 D_L03_002D0900[];
__asm__(".extern D_L03_002D0900, 16");
extern unsigned char D_1D5570[8];
__asm__(".extern D_1D5570, 16");
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns 1 when func_L01_0041A4F0 (challenge mode) holds. Otherwise id 0x67 follows the byte at
   D_0014271D, and an id listed in D_L03_002D0900 passes if a1 is its required entry or that
   entry's flag in D_1D5570 is set; unlisted ids return 0. */
int func_L03_004070C8(int id, int entry) {
    int i;
    if (func_L01_0041A4F0(id, entry) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L03_002D0900[i].id != 0; i++) {
        if (id == D_L03_002D0900[i].id) {
            if (D_L03_002D0900[i].required == entry || D_1D5570[D_L03_002D0900[i].required] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L03_004070C8 */
