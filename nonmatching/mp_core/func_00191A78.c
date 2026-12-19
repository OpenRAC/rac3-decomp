/* PAL mp_core near miss for src/mp_core/191A78.c, flags `@ee296 @newas -O2 -G0` (the file's).
 * 56 differing words (tools/check.py; the earlier draft: 59). The non-alt arm differs:
 * retail loads 1 and clears it with movz when shift is 0, then reloads the entry
 * (recomputing its address) for the caps bit; ours turns `shift ? 1 : 0` into sltu and
 * reuses the loaded halfword. The binary search and the switch match; the constants
 * 1/2/3 also sit in other registers ($a1/$s0/$s1 in retail). */
#include "common.h"

typedef struct {
    u32 shift : 1;
    u32 caps : 1;
    u32 num : 1;
    u32 alt : 1;
} KeyMods_00191DB8;

typedef struct {
    u16 caps : 1;
    u16 num : 1;
    u16 pad : 6;
    u16 key : 8;
    u16 v[4];
} KeyEntry_00191A78;

u32 func_00191A78(u8 key, KeyMods_00191DB8 mods, void *table, s32 n) {
    KeyEntry_00191A78 *tbl = table;
    s32 lo = 0;
    s32 hi = n - 1;
    u32 res = 0x80000000;

    while (lo <= hi) {
        s32 mid = (lo + hi) / 2;
        if (key < tbl[mid].key) {
            hi = mid - 1;
        } else if (key > tbl[mid].key) {
            lo = mid + 1;
        } else {

            if (tbl[mid].num) {
                res |= 0x40000000;
                if (!mods.num) {
                    break;
                }
            }
            hi = 3;
            if (mods.alt) {
                if (!mods.shift) {
                    hi = 2;
                }
            } else {
                hi = 1;
                if (!mods.shift) {
                    hi = 0;
                }
                if (mods.caps) {
                    hi ^= tbl[mid].caps;
                }
            }
            switch (hi) {
            case 0:
                return tbl[mid].v[0];
            case 1:
                return tbl[mid].v[1];
            case 2:
                return tbl[mid].v[2];
            case 3:
                return tbl[mid].v[3];
            default:
                return tbl[mid].v[0];
            }
        }
    }
    return key | res;
}
