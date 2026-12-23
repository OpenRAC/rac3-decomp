#include "common.h"

/* localdecomp:start func_L05_004972F8 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 unlocked; u8 pad[3]; } E_4972F8;
extern E_4972F8 D_L05_002EF1F8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9418_sda;
__asm__(".extern D_001D9418_sda, 4");

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit (0, 2), all bits of a list (1), the byte D_00142693 (3), or always set. A
   non-zero D_001D9418 passes every test. */
void func_L05_004972F8(void) {
    s32 i = 0;
    s32 next;
    while (D_L05_002EF1F8[i].key != 0) {
        switch (D_L05_002EF1F8[i].mode) {
        case 1: {
            s32 j;
            D_L05_002EF1F8[i].unlocked = 1;
            next = i + 1;
            for (j = 0; D_L05_002EF1F8[i].c.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((D_L05_002EF1F8[i].unlocked && (D_00142BA0[D_L05_002EF1F8[i].c.list[j] >> 2] & (1 << (D_L05_002EF1F8[i].c.list[j] & 31)))) || D_001D9418_sda) unlocked = 1;
                D_L05_002EF1F8[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_4972F8 *entry = &D_L05_002EF1F8[i];
            u8 unlocked = 0;
            if ((D_00142BA0[D_L05_002EF1F8[i].c.bit >> 2] & (1 << (D_L05_002EF1F8[i].c.bit & 31))) || D_001D9418_sda) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_4972F8 *entry = &D_L05_002EF1F8[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9418_sda) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L05_002EF1F8[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L05_004972F8 */
