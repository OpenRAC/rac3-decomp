#include "common.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_0046A100;

/* localdecomp:start func_L35_0046A100 */
extern E_0046A100 D_L35_002EC3D8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 func_L01_0041A4F0(void);

/* Refreshes the flag of each entry in the table (probably which menu entries are unlocked). By
   kind it is one bit of D_00142BA0, all bits of a list, or D_00142693; challenge mode also sets
   it. */
void func_L35_0046A100(void) {
    s32 i = 0;
    s32 next;
    while (D_L35_002EC3D8[i].f0 != 0) {
        switch (D_L35_002EC3D8[i].mode) {
        case 0: {
            E_0046A100 *entry = &D_L35_002EC3D8[i];
            u8 unlocked = 0;
            if (func_L01_0041A4F0() || (D_00142BA0[D_L35_002EC3D8[i].c.bit >> 2] & (1 << (D_L35_002EC3D8[i].c.bit & 31)))) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 1: {
            s32 k;
            D_L35_002EC3D8[i].flag = 1;
            next = i + 1;
            for (k = 0; D_L35_002EC3D8[i].c.list[k] != 0; k++) {
                E_0046A100 *entry = &D_L35_002EC3D8[i];
                u8 unlocked = 0;
                if (func_L01_0041A4F0() || (entry->flag && (D_00142BA0[D_L35_002EC3D8[i].c.list[k] >> 2] & (1 << (D_L35_002EC3D8[i].c.list[k] & 31))))) unlocked = 1;
                entry->flag = unlocked;
            }
            break;
        }
        case 2: {
            E_0046A100 *entry = &D_L35_002EC3D8[i];
            next = i + 1;
            entry->flag = (D_00142BA0[D_L35_002EC3D8[i].c.bit >> 2] & (1 << (D_L35_002EC3D8[i].c.bit & 31))) != 0;
            break;
        }
        case 3: {
            E_0046A100 *entry = &D_L35_002EC3D8[i];
            next = i + 1;
            /* This value is overwritten at once by the challenge mode check. */
            entry->flag = D_00142693[0] != 0;
            entry->flag = func_L01_0041A4F0();
            break;
        }
        case 4:
        default: {
            E_0046A100 *entry = &D_L35_002EC3D8[i];
            if (entry->f0 == 0x1C3) {
                next = i + 1;
                entry->flag = 1;
            } else {
                next = i + 1;
                entry->flag = D_00142693[0] != 0;
                entry->flag = func_L01_0041A4F0();
            }
            break;
        }
        }
        i = next;
    }
}
/* localdecomp:end func_L35_0046A100 */
