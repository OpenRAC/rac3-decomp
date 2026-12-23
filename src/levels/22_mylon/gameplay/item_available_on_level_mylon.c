#include "common.h"

/* localdecomp:start func_L22_0041F3B8 */
typedef struct { int key; int index; } S_41F3B8;
extern S_41F3B8 D_L22_002D3000[];
__asm__(".extern D_L22_002D3000, 16");
extern unsigned char D_001D5570[8];
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns 1 if func_L01_0041A4F0 (the challenge-mode check) passes, or if key is found in this
   level's table with a matching index or with the D_001D5570 byte for the table's index set. Key
   0x67 instead tests the byte D_0014271D. Otherwise returns 0. */
int func_L22_0041F3B8(int key, int index) {
    int i;
    if (func_L01_0041A4F0(key, index) != 0) return 1;
    if (key == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L22_002D3000[i].key != 0; i++) {
        if (key == D_L22_002D3000[i].key) {
            if (D_L22_002D3000[i].index == index || D_001D5570[D_L22_002D3000[i].index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L22_0041F3B8 */
