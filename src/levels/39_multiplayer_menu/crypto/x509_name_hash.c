#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F1800 */
/* Matches only with ee29check.sh (@ee29 -O2 -G8: 16-byte register save slots, frame 0x170). Log: first draft (buf = tmpbuf; if (i > 256) buf = malloc) 43 diff; if/else form matched. OpenSSL X509_NAME_hash-like (i2d, md5, little-endian first 4 bytes). */
extern s32 i2d_X509_NAME(void *, void *);
extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);
extern void digest_buffer_oneshot(void *, s32, void *);

/* X509_NAME_hash: Encode name and return the first four MD5 bytes as a little-endian certificate
 * store hash. */
unsigned long X509_NAME_hash(void *name) {
    u8 digest[16];
    u8 local[256];
    u8 *cursor;
    u8 *encoded;
    s32 length;

    length = i2d_X509_NAME(name, 0);
    if (length > 256) {
        encoded = CRYPTO_malloc(length);
    } else {
        encoded = local;
    }
    cursor = encoded;
    i2d_X509_NAME(name, &cursor);
    digest_buffer_oneshot(encoded, length, digest);
    if (encoded != local) {
        CRYPTO_free(encoded);
    }
    return ((unsigned long)digest[0]) | ((unsigned long)digest[1] << 8) | ((unsigned long)digest[2] << 16) | ((unsigned long)digest[3] << 24);
}
/* localdecomp:end func_L39_004F1800 */

/* localdecomp:start func_L39_004F18C0 */
extern s32 X509_PUBKEY_get(s32);

typedef struct X509Certificate { s32 f0; s32 *info; } X509Certificate;

/* x509_get_pubkey: Extract the public key from the certificate information. Return the key or
 * null if absent. */
s32 x509_get_pubkey(X509Certificate *certificate) {
    if (certificate == 0 || certificate->info == 0) {
        return 0;
    }
    return X509_PUBKEY_get(certificate->info[6]);
}
/* localdecomp:end func_L39_004F18C0 */

/* localdecomp:start func_L39_004F18F8 */
extern s32 ASN1_INTEGER_get(s32);

/* x509_get_version: Return the numeric ASN.1 version from the certificate information. */
s32 x509_get_version(s32 **certificate) {
    return ASN1_INTEGER_get(*certificate[1]);
}
/* localdecomp:end func_L39_004F18F8 */
