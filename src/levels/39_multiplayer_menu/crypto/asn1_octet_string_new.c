#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/crypto/asn1_octet_string_new.h"

/* localdecomp:start func_L39_004FA460 */
extern void *ASN1_STRING_type_new(s32);

/* ASN1_OCTET_STRING_new: Allocates an empty OCTET STRING (a string of type 4); a wrapper for ASN1_STRING_type_new. */
void ASN1_OCTET_STRING_new(void) {
    ASN1_STRING_type_new(4);
}
/* localdecomp:end func_L39_004FA460 */
