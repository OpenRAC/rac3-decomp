#include "common.h"

/* localdecomp:start func_L09_00433068 */
typedef struct { int key; int index; } S_00433068;
extern S_00433068 D_L09_002D1D80[];
__asm__(".extern D_L09_002D1D80, 16");
extern unsigned char D_001D5570[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern s32 func_L01_0041A4F0(void);

/* Returns 1 in challenge mode. Otherwise, for key 0x67 tests one flag byte; for a key found in
   the level's table, returns 1 if the table's index equals the given one or that index's flag is
   set; else 0. */
int func_L09_00433068(int key, int index) {
    int i;
    if (func_L01_0041A4F0() != 0) return 1;
    if (key == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L09_002D1D80[i].key != 0; i++) {
        if (key == D_L09_002D1D80[i].key) {
            if (D_L09_002D1D80[i].index == index || D_001D5570[D_L09_002D1D80[i].index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L09_00433068 */
