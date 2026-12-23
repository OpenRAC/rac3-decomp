#include "common.h"

/* localdecomp:start func_L19_00492770 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_492770;
extern E_492770 D_L19_002EF138[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_L19_001D9418;
__asm__(".extern D_L19_001D9418, 4");

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit (0 and 2), all bits of a list (1), the byte D_00142693 (3), or always set;
   D_L19_001D9418 nonzero sets it regardless, except over an empty list, which is always set. */
void func_L19_00492770(void) {
    s32 i = 0;
    s32 next;
    while (D_L19_002EF138[i].key != 0) {
        switch (D_L19_002EF138[i].mode) {
        case 1: {
            s32 j;
            D_L19_002EF138[i].unlocked = 1;
            next = i + 1;
            for (j = 0; D_L19_002EF138[i].bits.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((D_L19_002EF138[i].unlocked && (D_00142BA0[D_L19_002EF138[i].bits.list[j] >> 2] & (1 << (D_L19_002EF138[i].bits.list[j] & 31)))) || D_L19_001D9418) unlocked = 1;
                D_L19_002EF138[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_492770 *entry = &D_L19_002EF138[i];
            u8 unlocked = 0;
            if ((D_00142BA0[D_L19_002EF138[i].bits.bit >> 2] & (1 << (D_L19_002EF138[i].bits.bit & 31))) || D_L19_001D9418) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_492770 *entry = &D_L19_002EF138[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_L19_001D9418) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L19_002EF138[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L19_00492770 */
