#include "common.h"

/* localdecomp:start func_L14_004047D8 */
typedef struct { int key; int required; } S_4047D8;
extern S_4047D8 D_L14_002D3240[];
__asm__(".extern D_L14_002D3240, 16");
extern unsigned char D_001D5570[8];
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns 1 in challenge mode. Otherwise id 0x67 follows the byte at D_0014271D, and an id
   listed in the table passes if the index given is its required one or that one's byte in
   D_001D5570 is set. Unlisted ids return 0. */
int func_L14_004047D8(int id, int index) {
    int i;
    if (func_L01_0041A4F0(id, index) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L14_002D3240[i].key != 0; i++) {
        if (id == D_L14_002D3240[i].key) {
            if (D_L14_002D3240[i].required == index || D_001D5570[D_L14_002D3240[i].required] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L14_004047D8 */
