#include "common.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_47C860;

/* localdecomp:start func_L21_00473BF8 */
/* PAL port of the NTSC-U match src/us/levels/func_L21_00470418.c */

extern E_47C860 D_L21_002F4E88[];
extern u32 D_142BA0[];
extern u8 D_00142693[];
extern s32 func_L01_0041A4F0();

/* Sets the flag of every entry of the table D_L21_002F4E88 from its bit or list of bits in
   D_142BA0, from D_00142693, or from challenge mode (probably which list items are unlocked). */
void func_L21_00473BF8(void) {
    s32 i = 0;
    s32 next;
    while (D_L21_002F4E88[i].f0 != 0) {
        switch (D_L21_002F4E88[i].mode) {
        case 0: {
            E_47C860 *entry = &D_L21_002F4E88[i];
            u8 unlocked = 0;
            if ((D_142BA0[D_L21_002F4E88[i].c.bit >> 2] & (1 << (D_L21_002F4E88[i].c.bit & 31))) || func_L01_0041A4F0()) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 1: {
            s32 k;
            D_L21_002F4E88[i].flag = 0;
            next = i + 1;
            for (k = 0; D_L21_002F4E88[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if (D_L21_002F4E88[i].flag || (D_142BA0[D_L21_002F4E88[i].c.list[k] >> 2] & (1 << (D_L21_002F4E88[i].c.list[k] & 31))) || func_L01_0041A4F0()) unlocked = 1;
                D_L21_002F4E88[i].flag = unlocked;
            }
            break;
        }
        case 2: {
            E_47C860 *entry = &D_L21_002F4E88[i];
            u8 unlocked = 0;
            if ((D_142BA0[D_L21_002F4E88[i].c.bit >> 2] & (1 << (D_L21_002F4E88[i].c.bit & 31))) || func_L01_0041A4F0()) unlocked = 1;
            entry->flag = unlocked;
            do { next = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            E_47C860 *entry = &D_L21_002F4E88[i];
            u8 unlocked = 0;
            if (D_00142693[0] || func_L01_0041A4F0()) unlocked = 1;
            entry->flag = unlocked;
            do { next = i + 1; } while (0);
            break;
        }
        }
        i = next;
    }
}
/* localdecomp:end func_L21_00473BF8 */
