#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004E18B8 */
extern void *evp_cipher_ctx_cipher(void *);
extern s32 PEM_def_callback(char *, s32, s32);
extern void *evp_md5(void);
extern u8 *ctx_salt_pointer(void *);
extern s32 EVP_BytesToKey(void *, void *, u8 *, u8 *, s32, s32, u8 *, u8 *);
extern s32 EVP_DecryptInit(void *, void *, u8 *, u8 *);
extern void EVP_DecryptUpdate(void *, u8 *, s32 *, u8 *, s32);
extern s32 EVP_DecryptFinal(void *, u8 *, s32 *);
extern void evp_cipher_ctx_cleanup(void *);
extern void *mp_memset(void *, s32, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* OpenSSL PEM_do_header, on an EVP_CIPHER_CTX */
/* PEM_do_header: Use callback or the default password reader to decrypt data in place with ctx.
 * Update plen and return 1 for plain or successfully decrypted data, zero on error. */
s32 PEM_do_header(void *ctx, u8 *data, long *plen, s32 (*callback)(char *, s32, s32)) {
    s32 written, tail, ok, password_len;
    long len;
    u8 key[32];
    char password[1024];

    len = *plen;
    if (evp_cipher_ctx_cipher(ctx) == 0) {
        return 1;
    }
    if (callback == 0) {
        password_len = PEM_def_callback(password, 1024, 0);
    } else {
        password_len = callback(password, 1024, 0);
    }
    if (password_len <= 0) {
        ERR_put_error(9, 0x6A, 0x68, 0, 0);
        return 0;
    }
    if (!EVP_BytesToKey(evp_cipher_ctx_cipher(ctx), evp_md5(), ctx_salt_pointer(ctx), (u8 *)password,
                           password_len, 1, key, 0)) {
        return 0;
    }
    tail = (s32)len;
    if (!EVP_DecryptInit(ctx, 0, key, 0)) {
        return 0;
    }
    EVP_DecryptUpdate(ctx, data, &written, data, tail);
    ok = EVP_DecryptFinal(ctx, &data[written], &tail);
    evp_cipher_ctx_cleanup(ctx);
    mp_memset(password, 0, sizeof(password));
    mp_memset(key, 0, sizeof(key));
    tail += written;
    if (!ok) {
        ERR_put_error(9, 0x6A, 0x65, 0, 0);
        return 0;
    }
    *plen = tail;
    return 1;
}
/* localdecomp:end func_L39_004E18B8 */
