#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004FA4E8 */
extern void CRYPTO_free(void *);

typedef struct Asn1String {
    s32 length;
    s32 type;
    void *data;
} Asn1String;

/* ASN1_STRING_free: Frees an ASN1_STRING and its data. A null pointer is ignored. */
void ASN1_STRING_free(Asn1String *str) {
    if (str == 0) return;
    if (str->data != 0) CRYPTO_free(str->data);
    CRYPTO_free(str);
}
/* localdecomp:end func_L39_004FA4E8 */
