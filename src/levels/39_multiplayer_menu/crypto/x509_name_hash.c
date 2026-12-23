#include "common.h"

/* localdecomp:start func_L39_004F1800 */
/* Matches only with ee29check.sh (@ee29 -O2 -G8: 16-byte register save slots, frame 0x170). Log: first draft (buf = tmpbuf; if (i > 256) buf = malloc) 43 diff; if/else form matched. OpenSSL X509_NAME_hash-like (i2d, md5, little-endian first 4 bytes). */
extern s32 func_L39_004FA5B0(void *, void *);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern void func_L39_005051F0(void *, s32, void *);

/* X509_NAME_hash: Encode name and return the first four MD5 bytes as a little-endian certificate
 * store hash. */
unsigned long func_L39_004F1800(void *name) {
    u8 digest[16];
    u8 local[256];
    u8 *cursor;
    u8 *encoded;
    s32 length;

    length = func_L39_004FA5B0(name, 0);
    if (length > 256) {
        encoded = func_L39_004BEED8(length);
    } else {
        encoded = local;
    }
    cursor = encoded;
    func_L39_004FA5B0(name, &cursor);
    func_L39_005051F0(encoded, length, digest);
    if (encoded != local) {
        func_L39_004BEF28(encoded);
    }
    return ((unsigned long)digest[0]) | ((unsigned long)digest[1] << 8) | ((unsigned long)digest[2] << 16) | ((unsigned long)digest[3] << 24);
}
/* localdecomp:end func_L39_004F1800 */

/* localdecomp:start func_L39_004F18C0 */
extern s32 func_L39_004F3CA8(s32);

typedef struct X509GetPubkeyView_004F18C0 { s32 f0; s32 *info; } X509GetPubkeyView_004F18C0;

/* x509_get_pubkey: Extract the public key from the certificate information. Return the key or
 * null if absent. */
s32 func_L39_004F18C0(X509GetPubkeyView_004F18C0 *certificate) {
    if (certificate == 0 || certificate->info == 0) {
        return 0;
    }
    return func_L39_004F3CA8(certificate->info[6]);
}
/* localdecomp:end func_L39_004F18C0 */

/* localdecomp:start func_L39_004F18F8 */
extern s32 func_L39_004F9728(s32);

/* x509_get_version: Return the numeric ASN.1 version from the certificate information. */
s32 func_L39_004F18F8(s32 **certificate) {
    return func_L39_004F9728(*certificate[1]);
}
/* localdecomp:end func_L39_004F18F8 */
