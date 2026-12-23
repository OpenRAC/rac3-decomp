#include "common.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L28_00465CF8 (src/levels/28_aquatos_sewers/L28_00465CF8.c) */
/* localdecomp:start func_L28_00461F98 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_465CF8;
extern E_465CF8 unlock_list_entries_override_aquatos_sewers_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9388_sda;
__asm__(".extern D_001D9388_sda, 4");

/* Walks a table of entries until a zero key and sets each entry's flag from the flag bits it
 * references: a bit, a list of bits, a fixed global, or always 1, depending on its mode. */
void aquatos_sewers_unlock_list_refresh_override_us(void) {
    s32 i = 0;
    s32 n;
    while (unlock_list_entries_override_aquatos_sewers_us[i].f0 != 0) {
        switch (unlock_list_entries_override_aquatos_sewers_us[i].mode) {
        case 1: {
            s32 k;
            unlock_list_entries_override_aquatos_sewers_us[i].flag = 1;
            n = i + 1;
            for (k = 0; unlock_list_entries_override_aquatos_sewers_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((unlock_list_entries_override_aquatos_sewers_us[i].flag && (popup_seen_bits_us[unlock_list_entries_override_aquatos_sewers_us[i].c.list[k] >> 2] & (1 << (unlock_list_entries_override_aquatos_sewers_us[i].c.list[k] & 31)))) || D_001D9388_sda) v = 1;
                unlock_list_entries_override_aquatos_sewers_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_465CF8 *e = &unlock_list_entries_override_aquatos_sewers_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[unlock_list_entries_override_aquatos_sewers_us[i].c.bit >> 2] & (1 << (unlock_list_entries_override_aquatos_sewers_us[i].c.bit & 31))) || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_465CF8 *e = &unlock_list_entries_override_aquatos_sewers_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            unlock_list_entries_override_aquatos_sewers_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L28_00461F98 */
