#include "common.h"

/* localdecomp:start func_L17_00474F70 */
typedef struct S_474F70 {
    int id;
    int a4;
    int a8;
    unsigned bits;
    int kind;
    unsigned char available;
} S_474F70;
extern S_474F70 D_L17_002F3858[];
__asm__(".extern D_L17_002F3858, 16");
extern unsigned D_00142BA0[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 is set by its progress bit or challenge mode; 1 needs every bit of its
   zero-ended list, or challenge mode; 2 is its progress bit alone; 3 and any other mode follow
   challenge mode, except that id 0x1C3 is always available. */
void func_L17_00474F70(void) {
    int index;
    int j;
    for (index = 0; D_L17_002F3858[index].id; index++) {
        switch (D_L17_002F3858[index].kind) {
        case 0:
            D_L17_002F3858[index].available = func_L01_0041A4F0() ||
                (D_00142BA0[D_L17_002F3858[index].bits >> 2] & (1 << (D_L17_002F3858[index].bits & 0x1F)));
            break;
        case 1:
            D_L17_002F3858[index].available = 1;
            for (j = 0; ((unsigned *)D_L17_002F3858[index].bits)[j]; j++) {
                D_L17_002F3858[index].available = func_L01_0041A4F0() ||
                    (D_L17_002F3858[index].available &&
                     (D_00142BA0[((unsigned *)D_L17_002F3858[index].bits)[j] >> 2] & (1 << (((unsigned *)D_L17_002F3858[index].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L17_002F3858[index].available = (D_00142BA0[D_L17_002F3858[index].bits >> 2] & (1 << (D_L17_002F3858[index].bits & 0x1F))) != 0;
            break;
        case 3:
            /* Overwritten by the next line, so this byte has no effect here. */
            D_L17_002F3858[index].available = D_00142693[0] != 0;
            D_L17_002F3858[index].available = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L17_002F3858[index].id == 0x1C3) D_L17_002F3858[index].available = 1;
            else {
                D_L17_002F3858[index].available = D_00142693[0] != 0;
                D_L17_002F3858[index].available = func_L01_0041A4F0();
            }
            break;
        }
    }
}
/* localdecomp:end func_L17_00474F70 */
