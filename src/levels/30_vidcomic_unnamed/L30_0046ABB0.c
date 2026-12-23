#include "common.h"

typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_47C860;

/* localdecomp:start func_L30_0046ABB0 */
/* PAL port of the NTSC-U match src/us/levels/func_L30_00467440.c */

extern E_47C860 D_L30_002EAB28[];
extern u32 D_142BA0[];
extern u8 D_00142693[];
extern s32 func_L01_0041A4F0();

/* Refreshes the unlocked flag of each entry of a table ended by a zero first word. By mode: one
   progress bit (0 and 2), any bit of a list (1), or the byte D_00142693 (otherwise); challenge
   mode unlocks every entry. */
void func_L30_0046ABB0(void) {
    s32 i = 0;
    s32 next;
    while (D_L30_002EAB28[i].key != 0) {
        switch (D_L30_002EAB28[i].mode) {
        case 0: {
            E_47C860 *entry = &D_L30_002EAB28[i];
            u8 unlocked = 0;
            if ((D_142BA0[D_L30_002EAB28[i].bits.bit >> 2] & (1 << (D_L30_002EAB28[i].bits.bit & 31))) || func_L01_0041A4F0()) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 1: {
            s32 j;
            D_L30_002EAB28[i].unlocked = 0;
            next = i + 1;
            for (j = 0; D_L30_002EAB28[i].bits.list[j] != 0; j++) {
                u8 unlocked = 0;
                if (D_L30_002EAB28[i].unlocked || (D_142BA0[D_L30_002EAB28[i].bits.list[j] >> 2] & (1 << (D_L30_002EAB28[i].bits.list[j] & 31))) || func_L01_0041A4F0()) unlocked = 1;
                D_L30_002EAB28[i].unlocked = unlocked;
            }
            break;
        }
        case 2: {
            E_47C860 *entry = &D_L30_002EAB28[i];
            u8 unlocked = 0;
            if ((D_142BA0[D_L30_002EAB28[i].bits.bit >> 2] & (1 << (D_L30_002EAB28[i].bits.bit & 31))) || func_L01_0041A4F0()) unlocked = 1;
            entry->unlocked = unlocked;
            do { next = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            E_47C860 *entry = &D_L30_002EAB28[i];
            u8 unlocked = 0;
            if (D_00142693[0] || func_L01_0041A4F0()) unlocked = 1;
            entry->unlocked = unlocked;
            do { next = i + 1; } while (0);
            break;
        }
        }
        i = next;
    }
}
/* localdecomp:end func_L30_0046ABB0 */
