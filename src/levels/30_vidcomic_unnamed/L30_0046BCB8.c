#include "common.h"

/* localdecomp:start func_L30_0046BCB8 */
/* same code as func_L31 (level 31) / func_L02_00474518 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_46BCB8;
extern E_46BCB8 D_L30_002EAF18[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Refreshes the unlocked flag of each entry of a table ended by a zero first word. By mode: one
   progress bit (0 and 2), every bit of a list (1), the byte D_00142693 (3), or always set;
   D_001D9358 nonzero sets it regardless. */
void func_L30_0046BCB8(void) {
    s32 i = 0;
    s32 next;
    while (D_L30_002EAF18[i].key != 0) {
        switch (D_L30_002EAF18[i].mode) {
        case 1: {
            s32 j;
            D_L30_002EAF18[i].unlocked = 1;
            next = i + 1;
            for (j = 0; D_L30_002EAF18[i].bits.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((D_L30_002EAF18[i].unlocked && (D_00142BA0[D_L30_002EAF18[i].bits.list[j] >> 2] & (1 << (D_L30_002EAF18[i].bits.list[j] & 31)))) || D_001D9358_sda) unlocked = 1;
                D_L30_002EAF18[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_46BCB8 *entry = &D_L30_002EAF18[i];
            u8 unlocked = 0;
            if ((D_00142BA0[D_L30_002EAF18[i].bits.bit >> 2] & (1 << (D_L30_002EAF18[i].bits.bit & 31))) || D_001D9358_sda) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_46BCB8 *entry = &D_L30_002EAF18[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9358_sda) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L30_002EAF18[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L30_0046BCB8 */
