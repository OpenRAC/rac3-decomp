#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004EB798 */
typedef struct {
    s32 type;
} SslPrivateKey;

extern SslPrivateKey *ssl_dispatch_public_key(void *);
extern s32 ssl_dispatch_signature_type(void *);

/* OpenSSL's ssl_cert_type(X509 *x, EVP_PKEY *pkey) */
/* ssl_cert_type: Return the SSL certificate slot for pkey or the key in certificate. Use the
 * signing algorithm to distinguish DH slots. Return -1 if unsupported. */
s32 ssl_cert_type(void *certificate, SslPrivateKey *pkey) {
    SslPrivateKey *key;
    s32 slot = -1;
    s32 type, signature_type;

    if (pkey == 0) {
        key = ssl_dispatch_public_key(certificate);
    } else {
        key = pkey;
    }
    if (key != 0) {
        type = key->type;
        if (type == 6) {
            slot = 0;
        } else if (type == 0x74) {
            slot = 2;
        } else if (type == 0x1C) {
            if (certificate == 0) {
                slot = 4;
            } else {
                signature_type = ssl_dispatch_signature_type(certificate);
                if (signature_type == 6) {
                    slot = 3;
                } else if (signature_type == 0x74) {
                    slot = 4;
                } else {
                    slot = -1;
                }
            }
        } else {
            slot = -1;
        }
    }
    return slot;
}
/* localdecomp:end func_L39_004EB798 */
