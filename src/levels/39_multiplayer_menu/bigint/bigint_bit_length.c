#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00511540 */
typedef struct { s32 cap; s32 n; unsigned long *d; } BigNum;
/* Returns the number of significant bits of a big number (0 when it has no data). Parameter num
   is the number. */
s32 bigint_bit_length(BigNum *num) {
    unsigned long *words = num->d;
    if (words != 0) {
        s32 i = num->n - 1;
        s32 bit_count = 1;
        unsigned long rest = words[i] >> 1;
        while (rest != 0) { rest >>= 1; bit_count++; }
        return i * 64 + bit_count;
    }
    return 0;
}
/* localdecomp:end func_L39_00511540 */

LINKER_REMNANT("asm/levels", func_L39_005115A0);
