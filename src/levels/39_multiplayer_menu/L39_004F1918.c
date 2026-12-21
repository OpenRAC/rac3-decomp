#include "common.h"

/* localdecomp:start func_L39_004F1918 */
/* x509_get_not_before: Return the start of the certificate validity interval. */
s32 func_L39_004F1918(void *certificate) {
    return *(*(s32 **)((u8 *)((*(void **)((u8 *)certificate + 4))) + 0x10));
}
/* localdecomp:end func_L39_004F1918 */

/* localdecomp:start func_L39_004F1928 */
/* x509_get_not_after: Return the end of the certificate validity interval. */
s32 func_L39_004F1928(void *certificate) {
    return (*(s32 **)((u8 *)((*(void **)((u8 *)certificate + 4))) + 0x10))[1];
}
/* localdecomp:end func_L39_004F1928 */

/* localdecomp:start func_L39_004F1938 */
extern s32 func_L39_004E0C88(u32);
extern s32 func_L39_004E1160(s32);

/* x509_get_signature_type: Resolve the certificate signature algorithm to its base key type.
 * Return zero if unknown. */
s32 func_L39_004F1938(void *certificate) {
    return func_L39_004E1160(func_L39_004E0C88(**(u32 **)((u8 *)certificate + 8)));
}
/* localdecomp:end func_L39_004F1938 */
