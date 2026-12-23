#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F1918 */
/* x509_get_not_before: Return the start of the certificate validity interval. */
s32 x509_get_not_before(void *certificate) {
    return *(*(s32 **)((u8 *)((*(void **)((u8 *)certificate + 4))) + 0x10));
}
/* localdecomp:end func_L39_004F1918 */

/* localdecomp:start func_L39_004F1928 */
/* x509_get_not_after: Return the end of the certificate validity interval. */
s32 x509_get_not_after(void *certificate) {
    return (*(s32 **)((u8 *)((*(void **)((u8 *)certificate + 4))) + 0x10))[1];
}
/* localdecomp:end func_L39_004F1928 */

/* localdecomp:start func_L39_004F1938 */
extern s32 OBJ_obj2nid(u32);
extern s32 evp_pkey_type(s32);

/* x509_get_signature_type: Resolve the certificate signature algorithm to its base key type.
 * Return zero if unknown. */
s32 x509_get_signature_type(void *certificate) {
    return evp_pkey_type(OBJ_obj2nid(**(u32 **)((u8 *)certificate + 8)));
}
/* localdecomp:end func_L39_004F1938 */
