#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BigNumTopView;

/* localdecomp:start func_L39_004FC380 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} BigNumHeader;

extern void *CRYPTO_malloc(s32);

/* from rac4-decomp's func_L00_00538190 */
/* BN_new: Allocates a big number (0x14 bytes) with no digits, positive, marked as heap allocated (flags 1).
 * Returns it, or 0 when out of memory. */
BigNumHeader *BN_new(void) {
    BigNumHeader *a = CRYPTO_malloc(0x14);
    BigNumHeader *ret = 0;
    if (a != 0) {
        a->f4 = 0;
        a->f10 = 1;
        a->fC = 0;
        a->f8 = 0;
        a->f0 = 0;
        ret = a;
    }
    return ret;
}
/* localdecomp:end func_L39_004FC380 */
