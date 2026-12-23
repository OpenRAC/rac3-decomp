#include "common.h"

typedef struct { int key; int off; } S_003F0228;

/* localdecomp:start func_L21_003F27E8 */
/* PAL port of the NTSC-U match src/us/levels/func_L21_003F0228.c */

extern S_003F0228 D_L21_002DA0C0[];
__asm__(".extern D_L21_002DA0C0, 16");
extern unsigned char D_1D5570[8];
__asm__(".extern D_1D5570, 16");
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern int func_L01_0041A4F0(int a0, int a1);

/* Returns 1 when func_L01_0041A4F0 does, for key 0x67 when D_0014271D is set, or when the key's
   entry in the table D_L21_002DA0C0 names a1 or has its flag in D_001D5570 set; otherwise 0. */
int func_L21_003F27E8(int key, int slot) {
    int i;
    if (func_L01_0041A4F0(key, slot) != 0) return 1;
    if (key == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L21_002DA0C0[i].key != 0; i++) {
        if (key == D_L21_002DA0C0[i].key) {
            if (D_L21_002DA0C0[i].off == slot || D_1D5570[D_L21_002DA0C0[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L21_003F27E8 */
