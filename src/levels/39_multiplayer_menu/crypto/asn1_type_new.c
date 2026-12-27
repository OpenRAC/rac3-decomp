#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004F9B38.c, which this file was cut from */
extern s32 ERR_put_error(int, int, int, int, int);

/* localdecomp:start func_L39_004FB5C8 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
} Asn1Type;

extern void *CRYPTO_malloc(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_005373D8 */
/*
 * Allocates an ASN1_TYPE (8 bytes) with type -1 (unset) and no value. Returns it, or 0 when out of
 * memory (ERR reason 0x21).
 */
void *ASN1_TYPE_new(void) {
    Asn1Type *atype = CRYPTO_malloc(8);
    if (atype == 0) {
        s32 err[12];
        err[11] = 0xD6;
        ERR_put_error(0xD, 0x77, 0x21, 0, 0);
        return 0;
    }
    atype->unk_00 = -1;
    atype->unk_04 = 0;
    return atype;
}
/* localdecomp:end func_L39_004FB5C8 */
