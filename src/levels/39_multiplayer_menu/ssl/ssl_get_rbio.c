#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void rsa_set_sign_callback_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void rsa_set_octet_sign_callback_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void rsa_set_verify_callback_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EC7B8 */
/* Return the BIO used for reads on ssl. */
s32 ssl_get_rbio(struct SslGetDefaultTimeoutSsl *ssl) {
    return (ssl->unk_0C);
}
/* localdecomp:end func_L39_004EC7B8 */

/* localdecomp:start func_L39_004EC7C0 */
/* Return the BIO used for writes on ssl. */
s32 ssl_get_wbio(struct SslGetDefaultTimeoutSsl *ssl) {
    return (ssl->unk_10);
}
/* localdecomp:end func_L39_004EC7C0 */

/* localdecomp:start func_L39_004EC7C8 */
/* Return the configured certificate chain depth limit for ssl. */
s32 ssl_get_verify_depth(struct SslGetDefaultTimeoutSsl *ssl) {
    return (ssl->unk_B8);
}
/* localdecomp:end func_L39_004EC7C8 */

LINKER_REMNANT("asm/levels", func_L39_004EC7D0);

/* localdecomp:start func_L39_004EC7D8 */
typedef struct SslMethodTimeoutView {
    u8 pad[0x50];
    s32 (*default_timeout)(void *);
} SslMethodTimeoutView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ void *unk_08;
} SslGetRbioSsl;


/* Return the protocol method's session timeout for ssl when no context override is set. */
s32 ssl_get_default_timeout(SslGetRbioSsl *ssl) {
    return (((SslMethodTimeoutView *)ssl->unk_08))->default_timeout(ssl);
}
/* localdecomp:end func_L39_004EC7D8 */
