#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F1678 */
void x509_name_cmp(s32, s32);

/* x509_subject_name_cmp: Compare the subject names of the two certificates for the store
 * comparator. */
void x509_subject_name_cmp(void *left, void *right) {
    x509_name_cmp((*(s32 *)((u8 *)((*(void **)((u8 *)left + 4))) + 0x14)), (*(s32 *)((u8 *)((*(void **)((u8 *)right + 4))) + 0x14)));
}
/* localdecomp:end func_L39_004F1678 */

/* localdecomp:start func_L39_004F16A0 */
/* x509_get_issuer_name: Return the issuer name from the signed certificate information. */
u8 *x509_get_issuer_name(void *certificate) {
    return *(u8 **)((u8 *)(*(void **)((u8 *)certificate + 4)) + 0xC);
}
/* localdecomp:end func_L39_004F16A0 */

/* localdecomp:start func_L39_004F16B0 */
/* x509_get_serial_number: Return the serial number field of the certificate. */
s32 x509_get_serial_number(void *certificate) {
    return *(s32 *)((u8 *)(*(void **)((u8 *)certificate + 4)) + 4);
}
/* localdecomp:end func_L39_004F16B0 */
