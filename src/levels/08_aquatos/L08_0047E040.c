#include "common.h"

typedef struct { s32 id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_47E040;

/* localdecomp:start func_L08_0047E040 */
extern E_47E040 D_L08_002EB718[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 func_L01_0041A4F0(void);

/* Refreshes the flag of every entry of the table D_L08_002EB718 from its mode: a progress bit, a
   list of bits, the byte D_00142693 or challenge mode. Probably decides which entries are
   unlocked. */
void func_L08_0047E040(void) {
    s32 i = 0;
    s32 n;
    while (D_L08_002EB718[i].id != 0) {
        switch (D_L08_002EB718[i].mode) {
        case 0: {
            E_47E040 *entry = &D_L08_002EB718[i];
            u8 v = 0;
            if (func_L01_0041A4F0() || (D_00142BA0[D_L08_002EB718[i].c.bit >> 2] & (1 << (D_L08_002EB718[i].c.bit & 31)))) v = 1;
            entry->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            D_L08_002EB718[i].flag = 1;
            n = i + 1;
            for (k = 0; D_L08_002EB718[i].c.list[k] != 0; k++) {
                E_47E040 *entry = &D_L08_002EB718[i];
                u8 v = 0;
                if (func_L01_0041A4F0() || (entry->flag && (D_00142BA0[D_L08_002EB718[i].c.list[k] >> 2] & (1 << (D_L08_002EB718[i].c.list[k] & 31))))) v = 1;
                entry->flag = v;
            }
            break;
        }
        case 2: {
            E_47E040 *entry = &D_L08_002EB718[i];
            n = i + 1;
            entry->flag = (D_00142BA0[D_L08_002EB718[i].c.bit >> 2] & (1 << (D_L08_002EB718[i].c.bit & 31))) != 0;
            break;
        }
        case 3: {
            E_47E040 *entry = &D_L08_002EB718[i];
            n = i + 1;
            entry->flag = D_00142693[0] != 0;
            entry->flag = func_L01_0041A4F0();
            break;
        }
        case 4:
        default: {
            E_47E040 *entry = &D_L08_002EB718[i];
            if (entry->id == 0x1C3) {
                n = i + 1;
                entry->flag = 1;
            } else {
                n = i + 1;
                entry->flag = D_00142693[0] != 0;
                entry->flag = func_L01_0041A4F0();
            }
            break;
        }
        }
        i = n;
    }
}
/* localdecomp:end func_L08_0047E040 */
