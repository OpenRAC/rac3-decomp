#include "common.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void func_L39_004EACC8_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void func_L39_004EACD8_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void func_L39_004EACE8_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EC190 */
extern s32 func_L39_004EC250(s32, s32, s32, s32, s32);

/* ssl3_cert_verify_mac: Write the CertificateVerify digest for ssl to out without a sender
 * label. Return the digest length or zero on failure. */
s32 func_L39_004EC190(s32 ssl, s32 digest, s32 out) {
    return func_L39_004EC250(ssl, digest, 0, 0, out);
}
/* localdecomp:end func_L39_004EC190 */
