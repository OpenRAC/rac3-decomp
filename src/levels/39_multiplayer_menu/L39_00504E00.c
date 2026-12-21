#include "common.h"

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
typedef struct S_00504E00 {
    u8 pad[8];
    s32 key_len;
    s32 iv_len;
} S_00504E00;

extern void *func_L39_004DE940(void);
extern s32 func_L39_004DD690(void *, void *);
extern void func_L39_004DD778(void *, void *, u32);
extern void func_L39_004DD7A8(void *, void *, u32 *);
extern void func_L39_004DE9B8(void *);
extern void func_0011D534(void *, s32, s32);

/* EVP_BytesToKey: Derives a key and an IV from a password: hashes password, salt and the previous digest count times, and concatenates the digests until the key and IV lengths of the cipher are filled.
 * Parameters: type the cipher (key length at +8, IV length at +0xC), md the digest, salt an optional 8-byte salt, data the password, datal its length, count the iterations, key and iv the outputs. Returns the key length, or 0 on failure. */
s32 func_L39_00504E00(S_00504E00 *cipher, void *md, void *salt, u8 *data, s32 data_len, s32 iterations, u8 *key, u8 *iv) {
    void *md_ctx;
    u8 md_buf[20];
    s32 niv, nkey, addmd = 0;
    u32 mds = 0, i;

    nkey = cipher->key_len;
    niv = cipher->iv_len;
    if (data == 0) {
        return nkey;
    }
    md_ctx = func_L39_004DE940();
    if (md_ctx == 0) {
        return 0;
    }
    for (;;) {
        if (!func_L39_004DD690(md_ctx, md)) {
            func_L39_004DE9B8(md_ctx);
            return 0;
        }
        if (++addmd != 1) {
            func_L39_004DD778(md_ctx, md_buf, mds);
        }
        func_L39_004DD778(md_ctx, data, data_len);
        if (salt != 0) {
            func_L39_004DD778(md_ctx, salt, 8);
        }
        func_L39_004DD7A8(md_ctx, md_buf, &mds);
        for (i = 1; i < (u32)iterations; i++) {
            func_L39_004DD690(md_ctx, md);
            func_L39_004DD778(md_ctx, md_buf, mds);
            func_L39_004DD7A8(md_ctx, md_buf, &mds);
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
    func_L39_004DE9B8(md_ctx);
    func_0011D534(md_buf, 0, 20);
    return cipher->key_len;
}
/* localdecomp:end func_L39_00504E00 */
