/* PAL mp_core near miss for src/mp_core/191A78.c, flags `@ee296 @newas -O2 -G0` (the file's).
 * 12 differing words (tools/check.py): the final swap uses the first swap's stack
 * temporary (sp+0) where retail uses the loop swap's (sp+0x10), which also moves two
 * instructions around the first recursive call. Swapping through the inline helper
 * everywhere gives a third temporary (16 words); block-scoped temporaries change the
 * loop (90 or more). */
#include "common.h"

typedef struct {
    u16 caps : 1;
    u16 num : 1;
    u16 pad : 6;
    u16 key : 8;
    u16 v[4];
} KeyEntry_00191BE0;

static __inline__ void swap_00191BE0(KeyEntry_00191BE0 *x, KeyEntry_00191BE0 *y) {
    KeyEntry_00191BE0 t;
    t = *x;
    *x = *y;
    *y = t;
}

void func_00191BE0(void *table, s32 lo, s32 hi) {
    KeyEntry_00191BE0 *a = table;
    KeyEntry_00191BE0 t;
    s32 i;
    s32 last;

    if (lo >= hi) {
        return;
    }
    t = a[lo];
    a[lo] = a[(lo + hi) / 2];
    a[(lo + hi) / 2] = t;
    last = lo;
    for (i = lo + 1; i <= hi; i++) {
        if (a[i].key < a[lo].key) {
            swap_00191BE0(&a[++last], &a[i]);
        }
    }
    t = a[lo];
    a[lo] = a[last];
    a[last] = t;
    func_00191BE0(a, lo, last - 1);
    func_00191BE0(a, last + 1, hi);
}
