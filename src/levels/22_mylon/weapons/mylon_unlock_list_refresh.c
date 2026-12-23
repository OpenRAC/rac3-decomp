#include "common.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "names/variants/levels/22_mylon/weapons/mylon_unlock_list_refresh.h"

typedef struct UnlockListEntry {
    int id;
    int a4;
    int a8;
    unsigned bit_or_list;
    int kind;
    unsigned char flag;
} UnlockListEntry;

/* localdecomp:start func_L22_004A32D0 */
/* PAL port of the NTSC-U match src/us/levels/func_L22_0049F8E8.c */

extern UnlockListEntry mylon_unlock_list[];
__asm__(".extern D_L22_002EDDC8, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Recomputes the flag byte of every entry in the table at `mylon_unlock_list` (probably whether each
   menu entry is unlocked). An entry passes on its bit of `popup_seen_bits` (any bit of its list for kind
   1), on the byte D_00142693 for kinds 3 and up, or in challenge mode. */
void mylon_unlock_list_refresh(void) {
    int i;
    int j;
    int next_index;
    i = 0;
    while (mylon_unlock_list[i].id) {
        switch (mylon_unlock_list[i].kind) {
        case 0:
            mylon_unlock_list[i].flag = (popup_seen_bits[mylon_unlock_list[i].bit_or_list >> 2] & (1 << (mylon_unlock_list[i].bit_or_list & 0x1F))) || challenge_mode_active();
            next_index = i + 1;
            break;
        case 1:
            mylon_unlock_list[i].flag = 0;
            next_index = i + 1;
            for (j = 0; ((unsigned *)mylon_unlock_list[i].bit_or_list)[j]; j++) {
                mylon_unlock_list[i].flag = mylon_unlock_list[i].flag ||
                    (popup_seen_bits[((unsigned *)mylon_unlock_list[i].bit_or_list)[j] >> 2] & (1 << (((unsigned *)mylon_unlock_list[i].bit_or_list)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = next_index;
            continue;
        case 2:
            mylon_unlock_list[i].flag = (popup_seen_bits[mylon_unlock_list[i].bit_or_list >> 2] & (1 << (mylon_unlock_list[i].bit_or_list & 0x1F))) || challenge_mode_active();
            next_index = i + 1;
            break;
        case 3:
        case 4:
        default:
            mylon_unlock_list[i].flag = D_00142693[0] || challenge_mode_active();
            next_index = i + 1;
            break;
        }
        i = next_index;
    }
}
/* localdecomp:end func_L22_004A32D0 */
