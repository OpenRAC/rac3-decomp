#include "common.h"

/* localdecomp:start func_L07_0041A4B8 */
typedef struct { int key; int off; } S_0041A4B8;
extern S_0041A4B8 D_L07_002D3200[];
__asm__(".extern D_L07_002D3200, 16");
extern unsigned char D_001D5570[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns 1 if func_L01_0041A4F0 is true, or if id passes its unlock test: id 0x67 needs one
   global flag, ids listed in the table need their entry to equal index or its flag to be set.
   Otherwise returns 0. */
int func_L07_0041A4B8(int id, int index) {
    int i;
    if (func_L01_0041A4F0(id, index) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L07_002D3200[i].key != 0; i++) {
        if (id == D_L07_002D3200[i].key) {
            if (D_L07_002D3200[i].off == index || D_001D5570[D_L07_002D3200[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_0041A4B8 */
