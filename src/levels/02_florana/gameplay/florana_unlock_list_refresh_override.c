#include "common.h"

/* localdecomp:start func_L02_00474518 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_474518;
extern E_474518 D_L02_002EA2B8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9398_sda;
__asm__(".extern D_001D9398_sda, 4");

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit, all bits of a list, the byte D_00142693, or always set; D_001D9398 nonzero sets
   it regardless. */
void func_L02_00474518(void) {
    s32 i = 0;
    s32 next;
    while (D_L02_002EA2B8[i].key != 0) {
        switch (D_L02_002EA2B8[i].mode) {
        case 1: {
            s32 j;
            D_L02_002EA2B8[i].unlocked = 1;
            next = i + 1;
            for (j = 0; D_L02_002EA2B8[i].bits.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((D_L02_002EA2B8[i].unlocked && (D_00142BA0[D_L02_002EA2B8[i].bits.list[j] >> 2] & (1 << (D_L02_002EA2B8[i].bits.list[j] & 31)))) || D_001D9398_sda) unlocked = 1;
                D_L02_002EA2B8[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_474518 *entry = &D_L02_002EA2B8[i];
            u8 unlocked = 0;
            if ((D_00142BA0[D_L02_002EA2B8[i].bits.bit >> 2] & (1 << (D_L02_002EA2B8[i].bits.bit & 31))) || D_001D9398_sda) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_474518 *entry = &D_L02_002EA2B8[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9398_sda) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L02_002EA2B8[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L02_00474518 */
