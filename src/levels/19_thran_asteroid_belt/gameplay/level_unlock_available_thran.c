#include "common.h"

/* localdecomp:start func_L19_0040F070 */
typedef struct { int key; int off; } S_40F070;
extern S_40F070 D_L19_002D3F80[];
__asm__(".extern D_L19_002D3F80, 16");
extern unsigned char D_001D5570[8];
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns 1 in challenge mode. Otherwise, for id 0x67 it returns whether the flag at D_0014271D
   is set; for an id in the level's table it returns 1 when the table's index equals the second
   argument or that byte of D_001D5570 is set. Returns 0 for anything else. */
int func_L19_0040F070(int id, int index) {
    int i;
    if (func_L01_0041A4F0(id, index) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L19_002D3F80[i].key != 0; i++) {
        if (id == D_L19_002D3F80[i].key) {
            if (D_L19_002D3F80[i].off == index || D_001D5570[D_L19_002D3F80[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L19_0040F070 */
