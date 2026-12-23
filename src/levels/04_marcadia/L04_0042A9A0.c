#include "common.h"

/* localdecomp:start func_L04_0042A9A0 */
typedef struct { int key; int index; } S_42A9A0;
extern S_42A9A0 D_L04_002D1E80[];
__asm__(".extern D_L04_002D1E80, 16");
extern unsigned char D_001D5570[8];
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns 1 in challenge mode. Otherwise id 0x67 depends on the byte D_0014271D, and any other
   id is looked up in a table that pairs it with an index: 1 if that index is the one passed in
   or its byte in D_001D5570 is set, else 0. Probably tells whether an item is available, with
   the index a level number. */
int func_L04_0042A9A0(int id, int index) {
    int i;
    if (func_L01_0041A4F0(id, index) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L04_002D1E80[i].key != 0; i++) {
        if (id == D_L04_002D1E80[i].key) {
            if (D_L04_002D1E80[i].index == index || D_001D5570[D_L04_002D1E80[i].index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L04_0042A9A0 */
