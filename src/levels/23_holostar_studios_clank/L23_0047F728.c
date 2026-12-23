#include "common.h"
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_47F728;

/* localdecomp:start func_L23_0047F728 */
extern E_47F728 D_L23_002ED838[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9498;
__asm__(".extern D_001D9498, 4");

/* Refreshes the flag of every entry in the table at D_L23_002ED838 by its mode: all bits of a
   list, one bit, a global byte, or always on. D_001D9498 forces the tested entries on. */
void func_L23_0047F728(void) {
    s32 i = 0;
    s32 next;
    while (D_L23_002ED838[i].f0 != 0) {
        switch (D_L23_002ED838[i].mode) {
        case 1: {
            s32 k;
            D_L23_002ED838[i].flag = 1;
            next = i + 1;
            for (k = 0; D_L23_002ED838[i].c.list[k] != 0; k++) {
                u8 enabled = 0;
                if ((D_L23_002ED838[i].flag && (D_00142BA0[D_L23_002ED838[i].c.list[k] >> 2] & (1 << (D_L23_002ED838[i].c.list[k] & 31)))) || D_001D9498) enabled = 1;
                D_L23_002ED838[i].flag = enabled;
            }
            break;
        }
        case 0:
        case 2: {
            E_47F728 *entry = &D_L23_002ED838[i];
            u8 enabled = 0;
            if ((D_00142BA0[D_L23_002ED838[i].c.bit >> 2] & (1 << (D_L23_002ED838[i].c.bit & 31))) || D_001D9498) enabled = 1;
            entry->flag = enabled;
            next = i + 1;
            break;
        }
        case 3: {
            E_47F728 *entry = &D_L23_002ED838[i];
            u8 enabled = 0;
            if (D_00142693[0] || D_001D9498) enabled = 1;
            entry->flag = enabled;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L23_002ED838[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L23_0047F728 */
