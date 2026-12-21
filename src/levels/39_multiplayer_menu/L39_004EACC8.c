#include "common.h"

/* localdecomp:start func_L39_004EACC8 */
extern s32 D_L39_0046D3B0[];
void func_L39_004EACC8_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
/* rsa_set_sign_callback: Install the digest signing callback. */
void func_L39_004EACC8_004EACC8(s32 callback) {
    D_L39_0046D3B0[0] = callback;
}
/* localdecomp:end func_L39_004EACC8 */

/* localdecomp:start func_L39_004EACD8 */
extern s32 D_L39_0046D3B4[];
void func_L39_004EACD8_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
/* rsa_set_octet_sign_callback: Install the ASN.1 octet string signing callback. */
void func_L39_004EACD8_004EACD8(s32 callback) {
    D_L39_0046D3B4[0] = callback;
}
/* localdecomp:end func_L39_004EACD8 */

/* localdecomp:start func_L39_004EACE8 */
extern s32 D_L39_0046D3B8[];
void func_L39_004EACE8_004EACE8(s32 a0) __asm__("func_L39_004EACE8");
/* rsa_set_verify_callback: Install the digest verification callback. */
void func_L39_004EACE8_004EACE8(s32 callback) {
    D_L39_0046D3B8[0] = callback;
}
/* localdecomp:end func_L39_004EACE8 */

/* localdecomp:start func_L39_004EACF8 */
extern s32 D_L39_0046D3BC[];
/* rsa_set_octet_verify_callback: Install the ASN.1 octet string verification callback. */
void func_L39_004EACF8(void *callback) {
    D_L39_0046D3BC[0] = (s32)callback;
}
/* localdecomp:end func_L39_004EACF8 */

LINKER_REMNANT("asm/levels", func_L39_004EAD08);
