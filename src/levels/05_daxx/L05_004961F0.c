#include "common.h"

typedef struct S_4961F0 {
    int key;
    int a4;
    int a8;
    unsigned bits;
    int mode;
    unsigned char unlocked;
} S_4961F0;

/* localdecomp:start func_L05_004961F0 */
/* PAL port of the NTSC-U match src/us/levels/func_L05_004922D0.c */

extern S_4961F0 D_L05_002EEE08[];
__asm__(".extern D_L05_002EEE08, 16");
extern unsigned D_142BA0[];
__asm__(".extern D_142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit, any bit of a list, or the byte D_00142693; challenge mode always sets it. */
void func_L05_004961F0(void) {
    int i;
    int j;
    int next;
    i = 0;
    while (D_L05_002EEE08[i].key) {
        switch (D_L05_002EEE08[i].mode) {
        case 0:
            D_L05_002EEE08[i].unlocked = (D_142BA0[D_L05_002EEE08[i].bits >> 2] & (1 << (D_L05_002EEE08[i].bits & 0x1F))) || func_L01_0041A4F0();
            next = i + 1;
            break;
        case 1:
            D_L05_002EEE08[i].unlocked = 0;
            next = i + 1;
            for (j = 0; ((unsigned *)D_L05_002EEE08[i].bits)[j]; j++) {
                D_L05_002EEE08[i].unlocked = D_L05_002EEE08[i].unlocked ||
                    (D_142BA0[((unsigned *)D_L05_002EEE08[i].bits)[j] >> 2] & (1 << (((unsigned *)D_L05_002EEE08[i].bits)[j] & 0x1F))) ||
                    func_L01_0041A4F0();
            }
            i = next;
            continue;
        case 2:
            D_L05_002EEE08[i].unlocked = (D_142BA0[D_L05_002EEE08[i].bits >> 2] & (1 << (D_L05_002EEE08[i].bits & 0x1F))) || func_L01_0041A4F0();
            next = i + 1;
            break;
        case 3:
        case 4:
        default:
            D_L05_002EEE08[i].unlocked = D_00142693[0] || func_L01_0041A4F0();
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L05_004961F0 */
