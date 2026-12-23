#include "common.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L18_004AE710 (src/levels/18_aridia/L18_004AE710.c) */
/* localdecomp:start func_L18_004AA970 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_4AE710;
extern E_4AE710 aridia_unlock_list_forced_entry_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Refreshes a table of flags: for each entry, sets its flag from a bit (or all bits of a list) in
 * the global flag array, forced on by challenge_mode_active, depending on the entry mode. */
void aridia_unlock_list_refresh_forced_entry_us(void) {
    s32 i = 0;
    s32 n;
    while (aridia_unlock_list_forced_entry_us[i].f0 != 0) {
        switch (aridia_unlock_list_forced_entry_us[i].mode) {
        case 0: {
            E_4AE710 *e = &aridia_unlock_list_forced_entry_us[i];
            u8 v = 0;
            if (challenge_mode_active() || (popup_seen_bits_us[aridia_unlock_list_forced_entry_us[i].c.bit >> 2] & (1 << (aridia_unlock_list_forced_entry_us[i].c.bit & 31)))) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            aridia_unlock_list_forced_entry_us[i].flag = 1;
            n = i + 1;
            for (k = 0; aridia_unlock_list_forced_entry_us[i].c.list[k] != 0; k++) {
                E_4AE710 *e = &aridia_unlock_list_forced_entry_us[i];
                u8 v = 0;
                if (challenge_mode_active() || (e->flag && (popup_seen_bits_us[aridia_unlock_list_forced_entry_us[i].c.list[k] >> 2] & (1 << (aridia_unlock_list_forced_entry_us[i].c.list[k] & 31))))) v = 1;
                e->flag = v;
            }
            break;
        }
        case 2: {
            E_4AE710 *e = &aridia_unlock_list_forced_entry_us[i];
            n = i + 1;
            e->flag = (popup_seen_bits_us[aridia_unlock_list_forced_entry_us[i].c.bit >> 2] & (1 << (aridia_unlock_list_forced_entry_us[i].c.bit & 31))) != 0;
            break;
        }
        case 3: {
            E_4AE710 *e = &aridia_unlock_list_forced_entry_us[i];
            n = i + 1;
            e->flag = D_00142693[0] != 0;
            e->flag = challenge_mode_active();
            break;
        }
        case 4:
        default: {
            E_4AE710 *e = &aridia_unlock_list_forced_entry_us[i];
            if (e->f0 == 0x1C3) {
                n = i + 1;
                e->flag = 1;
            } else {
                n = i + 1;
                e->flag = D_00142693[0] != 0;
                e->flag = challenge_mode_active();
            }
            break;
        }
        }
        i = n;
    }
}
/* localdecomp:end func_L18_004AA970 */
