#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void rsa_set_sign_callback_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void rsa_set_octet_sign_callback_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void rsa_set_verify_callback_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EC768 */
extern s32 ssl_dispatch_store_ex_index(void);
extern s32 ssl_store_ctx_index __attribute__((section(".data")));
extern u8 ssl_store_ctx_index_label[];

/* ssl_get_ex_data_x509_store_ctx_idx: Reserve the certificate verification slot used to recover
 * the SSL connection. Return its cached index or the allocation result. */
s32 ssl_get_ex_data_x509_store_ctx_idx(void) {
    s32 index = ssl_store_ctx_index;

    if (index < 0) {
        index = ((s32 (*)(s32, void *, s32, s32, s32))ssl_dispatch_store_ex_index)(0, ssl_store_ctx_index_label, 0, 0, 0);
        ssl_store_ctx_index = index;
    }
    return index;
}
/* localdecomp:end func_L39_004EC768 */
