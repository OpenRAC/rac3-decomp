#include "common.h"

/* localdecomp:start func_L40_00449B20 */
typedef struct {
    u8 b0;
    u8 b1;
    s16 id;
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
} E_00449B20;

extern s32 D_001D6D14_sda;
extern s32 D_001D6D18_sda;
extern E_00449B20 D_L40_00257CC0[];
extern s32 func_L40_00449A38(void *, s32 *, s32 *, u16 *, u8 *);

/* ring_entry_add: adds an entry to the 16-slot ring D_L40_00257CC0: reads two words, a short and a byte from the source (func_L40_00449A38), stores them and returns the 16-bit id (slot | counter << 6), or 0 when the source gives nothing.
 * @return the entry id, or 0 */
s32 func_L40_00449B20(void *source) {
    u16 segment;
    u8 wrapped;
    s32 start;
    s32 end;
    s32 slot;
    s16 id;

    if (source != 0 && func_L40_00449A38(source, &start, &end, &segment, &wrapped) != 0) {
        slot = D_001D6D14_sda;
        id = (u16)D_001D6D14_sda | ((u16)D_001D6D18_sda << 6);
        D_L40_00257CC0[slot].b1 = wrapped;
        D_L40_00257CC0[slot].w8 = start;
        D_L40_00257CC0[slot].wC = end;
        if (wrapped == 0) {
            D_L40_00257CC0[slot].w4 = start;
        } else {
            D_L40_00257CC0[slot].w4 = end;
        }
        D_001D6D18_sda++;
        D_L40_00257CC0[D_001D6D14_sda].b0 = segment;
        D_L40_00257CC0[D_001D6D14_sda].id = id;
        D_L40_00257CC0[D_001D6D14_sda].w10 = -1;
        D_001D6D14_sda = (D_001D6D14_sda + 1) & 0xF;
        return id;
    }
    return 0;
}
/* localdecomp:end func_L40_00449B20 */

/* localdecomp:start func_L40_00449C10 */
typedef struct {
    u8 pad0[0xC];
    s32 xC[0xC0];
} S_00449C10;

extern S_00449C10 D_001A6A80;
extern s32 D_001D6D24_sda;
extern s32 func_L39_005B4398(s32);

/* ring_entry_pick_random: picks a random entry from the 0xC0-word list D_001A6A80 (+0xC): counts down a random number below D_001D6D24 over the non-zero words and returns the one it lands on, or 0.
 * @return the entry word, or 0 */
s32 func_L40_00449C10(void) {
    s32 n = func_L39_005B4398(D_001D6D24_sda);
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (D_001A6A80.xC[i] != 0) {
            if (--n == 0) {
                return D_001A6A80.xC[i];
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L40_00449C10 */
