#include "common.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_471F18;

/* localdecomp:start func_L20_004BDEE0 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_004BA080.c */

extern E_471F18 D_L20_002F63F8[];
extern u32 D_142BA0[];
extern u8 D_00142693[];
extern s32 D_L20_001D94D8;
__asm__(".extern D_L20_001D94D8, 4");

/* Refreshes the flag of every row in the table at D_L20_002F63F8 (probably whether a menu entry
   is unlocked). The flag needs one progress bit, all bits of a list, or a fixed byte; the word
   D_L20_001D94D8 forces it on. */
void func_L20_004BDEE0(void) {
    s32 i = 0;
    s32 next;
    while (D_L20_002F63F8[i].f0 != 0) {
        switch (D_L20_002F63F8[i].mode) {
        case 1: {
            s32 k;
            D_L20_002F63F8[i].flag = 1;
            next = i + 1;
            for (k = 0; D_L20_002F63F8[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if ((D_L20_002F63F8[i].flag && (D_142BA0[D_L20_002F63F8[i].c.list[k] >> 2] & (1 << (D_L20_002F63F8[i].c.list[k] & 31)))) || D_L20_001D94D8) unlocked = 1;
                D_L20_002F63F8[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_471F18 *row = &D_L20_002F63F8[i];
            u8 unlocked = 0;
            if ((D_142BA0[D_L20_002F63F8[i].c.bit >> 2] & (1 << (D_L20_002F63F8[i].c.bit & 31))) || D_L20_001D94D8) unlocked = 1;
            row->flag = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_471F18 *row = &D_L20_002F63F8[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_L20_001D94D8) unlocked = 1;
            row->flag = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L20_002F63F8[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L20_004BDEE0 */
