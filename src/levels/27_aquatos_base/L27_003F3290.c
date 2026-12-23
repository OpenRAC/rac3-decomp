#include "common.h"

/* localdecomp:start func_L27_003F3290 */
typedef struct { int key; int level; } S_3F3290;
extern S_3F3290 D_L27_002D3E40[];
__asm__(".extern D_L27_002D3E40, 16");
extern unsigned char D_001D5570[8];
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns whether an item is available on the given level: always in challenge mode, for item
   0x67 when D_0014271D is set, and for listed items on their level or once that level's byte at
   D_001D5570 is set. */
int func_L27_003F3290(int item, int level) {
    int i;
    if (func_L01_0041A4F0(item, level) != 0) return 1;
    if (item == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L27_002D3E40[i].key != 0; i++) {
        if (item == D_L27_002D3E40[i].key) {
            if (D_L27_002D3E40[i].level == level || D_001D5570[D_L27_002D3E40[i].level] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L27_003F3290 */
