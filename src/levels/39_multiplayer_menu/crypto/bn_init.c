#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/crypto_types.h"


/* localdecomp:start func_L39_004FC370 */
/* OpenSSL BN_init: clears the 0x14-byte BIGNUM */
typedef struct BigNum {
    void *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNum;
extern void mp_memset(void *, s32, s32);

/* Initialises a big number: zeroes its 0x14 bytes. Parameter a is the big number. */
void BN_init(BigNum *bn) {
    mp_memset(bn, 0, sizeof(BigNum));
}
/* localdecomp:end func_L39_004FC370 */
