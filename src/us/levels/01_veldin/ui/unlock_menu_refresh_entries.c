#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0049BBD8 (src/levels/01_veldin/L01_0049BBD8.c) */
/* localdecomp:start func_L01_00498378 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_9BBD8;
extern E_9BBD8 unlock_menu_entries_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Walks a table of entries until one with a zero first field, and sets each entry's flag from its
 * mode: a bit test in the global flag words, an AND over a list of bits, or the result of
 * `challenge_mode_active`, challenge_mode_active. */
void unlock_menu_refresh_entries(void) {
    s32 i = 0;
    s32 n;
    while (unlock_menu_entries_us[i].f0 != 0) {
        switch (unlock_menu_entries_us[i].mode) {
        case 0: {
            E_9BBD8 *e = &unlock_menu_entries_us[i];
            u8 v = 0;
            if (challenge_mode_active() || (popup_seen_bits_us[unlock_menu_entries_us[i].c.bit >> 2] & (1 << (unlock_menu_entries_us[i].c.bit & 31)))) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            unlock_menu_entries_us[i].flag = 1;
            n = i + 1;
            for (k = 0; unlock_menu_entries_us[i].c.list[k] != 0; k++) {
                E_9BBD8 *e = &unlock_menu_entries_us[i];
                u8 v = 0;
                if (challenge_mode_active() || (e->flag && (popup_seen_bits_us[unlock_menu_entries_us[i].c.list[k] >> 2] & (1 << (unlock_menu_entries_us[i].c.list[k] & 31))))) v = 1;
                e->flag = v;
            }
            break;
        }
        case 2: {
            E_9BBD8 *e = &unlock_menu_entries_us[i];
            n = i + 1;
            e->flag = (popup_seen_bits_us[unlock_menu_entries_us[i].c.bit >> 2] & (1 << (unlock_menu_entries_us[i].c.bit & 31))) != 0;
            break;
        }
        case 3: {
            E_9BBD8 *e = &unlock_menu_entries_us[i];
            n = i + 1;
            e->flag = D_00142693[0] != 0;
            e->flag = challenge_mode_active();
            break;
        }
        case 4:
        default: {
            E_9BBD8 *e = &unlock_menu_entries_us[i];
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
/* localdecomp:end func_L01_00498378 */
