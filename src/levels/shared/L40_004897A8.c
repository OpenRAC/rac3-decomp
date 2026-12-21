#include "common.h"

typedef struct { u8 p0[0x10]; s16 h10; u8 p12[0xC]; u8 b1E; u8 p1F; } E_004897A8;

/* localdecomp:start func_L40_004897A8 */
extern s32 func_L40_00489900(void *, void *);
extern s32 func_L03_0043C438(void *, void *);
__asm__(".extern D_L40_00241120, 16");
extern s32 *D_L40_00241120;
extern E_004897A8 *D_L40_00248EF4;
extern E_004897A8 *D_L40_00248F48[];

/* effect_entry_mark_active: Finds the table entry for a pair of values (func_L40_00489900, else func_L03_0043C438), sets bit 4 of its flags and its value (+0x10) to 0x7F80, in the main table and in every extra local player's copy. What the entries are is not known.
 * @param a first key.
 * @param b second key.
 */
void func_L40_004897A8(void *key_a, void *key_b) {
    s32 entry;
    s32 i, j;
    s32 *players;

    entry = func_L40_00489900(key_a, key_b);
    if (entry == -1) {
        entry = func_L03_0043C438(key_a, key_b);
    }
    if (entry >= 0) {
        D_L40_00248EF4[entry].b1E |= 4;
        if (*D_L40_00241120 >= 2) {
            for (i = 1; i < *D_L40_00241120; i++) {
                D_L40_00248F48[i][entry].b1E = D_L40_00248EF4[entry].b1E;
            }
        }
        D_L40_00248EF4[entry].h10 = 0x7F80;
        players = D_L40_00241120;
        if (*players >= 2) {
            for (j = 1; j < *players; j++) {
                D_L40_00248F48[j][entry].h10 = 0x7F80;
            }
        }
    }
}
/* localdecomp:end func_L40_004897A8 */
