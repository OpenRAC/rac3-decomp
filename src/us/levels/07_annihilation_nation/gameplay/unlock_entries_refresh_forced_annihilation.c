#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_0049CC70 (src/levels/07_annihilation_nation/L07_0049CC70.c) */
/* localdecomp:start func_L07_00499490 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_471F18;
extern E_471F18 annihilation_unlock_list_override_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9448_sda;
__asm__(".extern D_001D9448_sda, 4");

/* Walks a table of entries until a null one and sets each entry's flag from a bit (or list of bits)
 * in the global flag array, or from a debug override; mode 4 entries are always set. */
void annihilation_unlock_list_refresh_override_us(void) {
    s32 i = 0;
    s32 n;
    while (annihilation_unlock_list_override_us[i].f0 != 0) {
        switch (annihilation_unlock_list_override_us[i].mode) {
        case 1: {
            s32 k;
            annihilation_unlock_list_override_us[i].flag = 1;
            n = i + 1;
            for (k = 0; annihilation_unlock_list_override_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((annihilation_unlock_list_override_us[i].flag && (popup_seen_bits_us[annihilation_unlock_list_override_us[i].c.list[k] >> 2] & (1 << (annihilation_unlock_list_override_us[i].c.list[k] & 31)))) || D_001D9448_sda) v = 1;
                annihilation_unlock_list_override_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_471F18 *e = &annihilation_unlock_list_override_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[annihilation_unlock_list_override_us[i].c.bit >> 2] & (1 << (annihilation_unlock_list_override_us[i].c.bit & 31))) || D_001D9448_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_471F18 *e = &annihilation_unlock_list_override_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9448_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            annihilation_unlock_list_override_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L07_00499490 */
