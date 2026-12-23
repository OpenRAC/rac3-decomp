#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004F9B38.c, which this file was cut from */
extern void ERR_put_error(int, int, int, int, int);

/* localdecomp:start func_L39_004FB620 */
/* OpenSSL ASN1_TYPE_free: free the contents, then the object; sibling call j func_004BEF28 = ee-gcc 2.9 library code */
extern void asn1_type_clear(void *);
extern void CRYPTO_free(void *);

/* ASN1_TYPE_free: Frees an ASN1_TYPE: its content (`asn1_type_clear`), then the object. A null pointer is ignored.
 * Parameter a is the value. */
void ASN1_TYPE_free(void *atype) {
    if (atype != 0) {
        asn1_type_clear(atype);
        CRYPTO_free(atype);
    }
}
/* localdecomp:end func_L39_004FB620 */
