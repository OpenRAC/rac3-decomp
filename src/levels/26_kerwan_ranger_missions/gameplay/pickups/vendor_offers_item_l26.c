#include "common.h"

/* localdecomp:start func_L26_00423CE8 */
typedef struct { int key; int off; } S_00423CE8;
extern S_00423CE8 D_L26_002D1440[];
__asm__(".extern D_L26_002D1440, 16");
extern unsigned char D_001D5570[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns 1 if challenge mode is active, or if id passes its unlock test: id 0x67 needs the flag
   at 0x14271D, ids listed in the table need their entry to equal index or its flag to be set.
   Otherwise returns 0. */
int func_L26_00423CE8(int id, int index) {
    int i;
    if (func_L01_0041A4F0(id, index) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L26_002D1440[i].key != 0; i++) {
        if (id == D_L26_002D1440[i].key) {
            if (D_L26_002D1440[i].off == index || D_001D5570[D_L26_002D1440[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L26_00423CE8 */
