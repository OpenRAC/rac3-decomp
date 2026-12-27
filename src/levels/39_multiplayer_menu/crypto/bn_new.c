#include "common.h"
#include "names/levels/level_39.h"
#include "structs/crypto_types.h"


/* localdecomp:start func_L39_004FC380 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} BigNumHeader;

extern void *CRYPTO_malloc(s32);

/* from rac4-decomp's func_L00_00538190 */
/*
 * Allocates a big number (0x14 bytes) with no digits, positive, marked as heap allocated (flags
 * 1). Returns it, or 0 when out of memory.
 */
BigNumHeader *BN_new(void) {
    BigNumHeader *a = CRYPTO_malloc(0x14);
    BigNumHeader *ret = 0;
    if (a != 0) {
        a->unk_04 = 0;
        a->unk_10 = 1;
        a->unk_0C = 0;
        a->unk_08 = 0;
        a->unk_00 = 0;
        ret = a;
    }
    return ret;
}
/* localdecomp:end func_L39_004FC380 */
