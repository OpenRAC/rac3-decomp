#include "common.h"

/* localdecomp:start func_L01_0041C4A0 */
typedef struct {
    u8 pad[0x14];
    int a[8];
    int b[16];
    int base[8];
} S_419D98;

extern int D_L01_001DFD18[];
extern int D_L01_001DFD24[];
extern int D_L01_001DFD28[];

/* Unlinks HUD bank n: turns the pointers in its two sets of 8-byte records back into offsets
   marked with the top bit and forgets the bank's base. For bank 0 it first clears a halfword in
   every record of the second set. */
void func_L01_0041C4A0(int bank) {
    int bank_base = ((S_419D98 *)D_L01_001DFD18[0])->base[bank];
    int i;
    int end;
    int start;
    int j;

    if (bank == 0) {
        for (j = 0; j < ((S_419D98 *)D_L01_001DFD18[0])->b[0]; j++) {
            *(s16 *)(j * 8 + D_L01_001DFD24[0] + 4) = 0;
        }
    }
    start = bank != 0 ? ((S_419D98 *)D_L01_001DFD18[0])->a[bank - 1] : 0;
    end = ((S_419D98 *)D_L01_001DFD18[0])->a[bank];
    for (i = start; i < end; i++) {
        *(int *)(i * 8 + D_L01_001DFD28[0]) -= bank_base;
        *(int *)(i * 8 + D_L01_001DFD28[0]) |= 0x80000000;
    }
    start = bank != 0 ? ((S_419D98 *)D_L01_001DFD18[0])->b[bank - 1] : 0;
    end = ((S_419D98 *)D_L01_001DFD18[0])->b[bank];
    for (i = start; i < end; i++) {
        *(int *)(i * 8 + D_L01_001DFD24[0]) -= bank_base;
        *(int *)(i * 8 + D_L01_001DFD24[0]) |= 0x80000000;
    }
    ((S_419D98 *)D_L01_001DFD18[0])->base[bank] = 0;
}
/* localdecomp:end func_L01_0041C4A0 */
