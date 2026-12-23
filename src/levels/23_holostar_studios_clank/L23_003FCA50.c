#include "common.h"
typedef struct { int key; int off; } S_413A00;

/* localdecomp:start func_L23_003FCA50 */
extern S_413A00 D_L23_002D2680[];
__asm__(".extern D_L23_002D2680, 16");
extern unsigned char D_001D5570[8];
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns 1 if func_L01_0041A4F0 does. Otherwise, id 0x67 returns whether D_0014271D is set, and
   any other id is looked up in a table: it returns 1 if the entry's index equals `index` or the
   flag at that index in D_001D5570 is set. */
int func_L23_003FCA50(int id, int index) {
    int i;
    if (func_L01_0041A4F0(id, index) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L23_002D2680[i].key != 0; i++) {
        if (id == D_L23_002D2680[i].key) {
            if (D_L23_002D2680[i].off == index || D_001D5570[D_L23_002D2680[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L23_003FCA50 */
