#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_00510BA8.c, which this file was cut from */
extern void mem_set_checked(void *, s32, s32);
typedef struct { s32 cap; s32 n; long *d; } BigNum;

/* declared by functions of L39_00511A50.c, which this file was cut from */
extern s32 bigint_exp_window_plan(void *, s32 *, s32 **, s32 *, s32 *);
extern void mem_set_checked(void *, s32, s32);
extern void *lib_malloc(s32);

/* localdecomp:start func_L39_00512620 */
extern s32 bigint_bit_length(void *);
extern s32 bigint_window_size(s32);
extern void *lib_malloc(s32);
extern void mem_set_checked(void *, s32, s32);
extern s32 bigint_next_window(void *, s32, s32, s32 *, s32 *);

/* bigint_exp_window_plan: Plans the windows of an exponent: it picks a window size from the bit length, allocates a table of (squarings, window) pairs and fills it by scanning the exponent from the top. Returns the largest window found in w.
 * Parameters: m the exponent, bits receives the window size, tab the plan table, n its length, w the largest window. Returns 0, 0x104 when a plan exists already, or 0x100 when out of memory. */
s32 bigint_exp_window_plan(void *exponent, s32 *bits, s32 **tab, s32 *n, s32 *w) {
    s32 maxv = 0;
    s32 ret;
    s32 len;
    s32 k;
    s32 i;
    s32 val;
    s32 sz;

    do {
        if (*tab != 0) {
            ret = 0x104;
            break;
        }
        len = bigint_bit_length(exponent);
        k = bigint_window_size(len);
        *bits = k;
        *n = ((len + k - 2) / k) * 2 + 2;
        *tab = lib_malloc(*n * 4);
        if (*tab == 0) {
            *n = 0;
            ret = 0x100;
            break;
        }
        mem_set_checked(*tab, 0, *n * 4);
        len -= 2;
        i = 0;
        do {
            ret = bigint_next_window(exponent, len, *bits, &val, &sz);
            if (ret != 0) {
                break;
            }
            len -= val;
            (*tab)[i] = val;
            (*tab)[i + 1] = sz;
            if (maxv < sz) {
                maxv = sz;
            }
            i += 2;
        } while (len >= 0);
    } while (0);
    *w = maxv;
    return ret;
}
/* localdecomp:end func_L39_00512620 */
