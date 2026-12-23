#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

typedef struct S_00504410 {
    u8 pad[0x20];
    u8 *f20;
    void (*f24)(void);
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} S_00504410;

/* localdecomp:start func_L39_00504E00 */
/* from OpenSSL's EVP_BytesToKey (1.1.0 shape, no asserts, only the first Init checked) */
typedef struct EvpCipher {
    u8 pad[8];
    s32 key_len;
    s32 iv_len;
} EvpCipher;

extern void *evp_md_ctx_new(void);
extern s32 evp_digest_init(void *, void *);
extern void evp_digest_update(void *, void *, u32);
extern void evp_digest_final(void *, void *, u32 *);
extern void evp_md_ctx_free(void *);
extern void mp_memset(void *, s32, s32);

/* EVP_BytesToKey: Derives a key and an IV from a password: hashes password, salt and the previous digest count times, and concatenates the digests until the key and IV lengths of the cipher are filled.
 * Parameters: type the cipher (key length at +8, IV length at +0xC), md the digest, salt an optional 8-byte salt, data the password, datal its length, count the iterations, key and iv the outputs. Returns the key length, or 0 on failure. */
s32 EVP_BytesToKey(EvpCipher *cipher, void *md, void *salt, u8 *data, s32 data_len, s32 iterations, u8 *key, u8 *iv) {
    void *md_ctx;
    u8 md_buf[20];
    s32 niv, nkey, addmd = 0;
    u32 mds = 0, i;

    nkey = cipher->key_len;
    niv = cipher->iv_len;
    if (data == 0) {
        return nkey;
    }
    md_ctx = evp_md_ctx_new();
    if (md_ctx == 0) {
        return 0;
    }
    for (;;) {
        if (!evp_digest_init(md_ctx, md)) {
            evp_md_ctx_free(md_ctx);
            return 0;
        }
        if (++addmd != 1) {
            evp_digest_update(md_ctx, md_buf, mds);
        }
        evp_digest_update(md_ctx, data, data_len);
        if (salt != 0) {
            evp_digest_update(md_ctx, salt, 8);
        }
        evp_digest_final(md_ctx, md_buf, &mds);
        for (i = 1; i < (u32)iterations; i++) {
            evp_digest_init(md_ctx, md);
            evp_digest_update(md_ctx, md_buf, mds);
            evp_digest_final(md_ctx, md_buf, &mds);
        }
        i = 0;
        if (nkey) {
            for (;;) {
                if (nkey == 0) break;
                if (i == mds) break;
                if (key != 0) {
                    *(key++) = md_buf[i];
                }
                nkey--;
                i++;
            }
        }
        if (niv && (i != mds)) {
            for (;;) {
                if (niv == 0) break;
                if (i == mds) break;
                if (iv != 0) {
                    *(iv++) = md_buf[i];
                }
                niv--;
                i++;
            }
        }
        if ((nkey == 0) && (niv == 0)) break;
    }
    evp_md_ctx_free(md_ctx);
    mp_memset(md_buf, 0, 20);
    return cipher->key_len;
}
/* localdecomp:end func_L39_00504E00 */
