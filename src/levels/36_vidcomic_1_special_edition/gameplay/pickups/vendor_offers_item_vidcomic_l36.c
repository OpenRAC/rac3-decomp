#include "common.h"

/* localdecomp:start func_L36_003F8850 */
typedef struct { int key; int off; } S_3F8850;
extern S_3F8850 D_L36_002D1CC0[];
__asm__(".extern D_L36_002D1CC0, 16");
extern unsigned char D_001D5570[8];
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns 1 if func_L01_0041A4F0 (challenge mode) holds, or if id passes its unlock test: id
   0x67 needs the byte D_0014271D, an id in the table needs its entry to equal index or that
   entry's flag in D_001D5570 to be set. Otherwise returns 0. */
int func_L36_003F8850(int id, int index) {
    int i;
    if (func_L01_0041A4F0(id, index) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L36_002D1CC0[i].key != 0; i++) {
        if (id == D_L36_002D1CC0[i].key) {
            if (D_L36_002D1CC0[i].off == index || D_001D5570[D_L36_002D1CC0[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L36_003F8850 */
