#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004EACC8 */
extern s32 rsa_sign_callback[];
void rsa_set_sign_callback_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
/* rsa_set_sign_callback: Install the digest signing callback. */
void rsa_set_sign_callback_004EACC8(s32 callback) {
    rsa_sign_callback[0] = callback;
}
/* localdecomp:end func_L39_004EACC8 */

/* localdecomp:start func_L39_004EACD8 */
extern s32 rsa_sign_octet_callback[];
void rsa_set_octet_sign_callback_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
/* rsa_set_octet_sign_callback: Install the ASN.1 octet string signing callback. */
void rsa_set_octet_sign_callback_004EACD8(s32 callback) {
    rsa_sign_octet_callback[0] = callback;
}
/* localdecomp:end func_L39_004EACD8 */

/* localdecomp:start func_L39_004EACE8 */
extern s32 rsa_verify_callback[];
void rsa_set_verify_callback_004EACE8(s32 a0) __asm__("func_L39_004EACE8");
/* rsa_set_verify_callback: Install the digest verification callback. */
void rsa_set_verify_callback_004EACE8(s32 callback) {
    rsa_verify_callback[0] = callback;
}
/* localdecomp:end func_L39_004EACE8 */

/* localdecomp:start func_L39_004EACF8 */
extern s32 rsa_verify_octet_callback[];
/* rsa_set_octet_verify_callback: Install the ASN.1 octet string verification callback. */
void rsa_set_octet_verify_callback(void *callback) {
    rsa_verify_octet_callback[0] = (s32)callback;
}
/* localdecomp:end func_L39_004EACF8 */

LINKER_REMNANT("asm/levels", func_L39_004EAD08);
