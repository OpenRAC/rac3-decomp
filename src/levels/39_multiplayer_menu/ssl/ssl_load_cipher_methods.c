#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_004CA328 */
extern void evp_get_cipher_by_name(s32);
extern void tyhrranoid_one_eyed_death_callback(s32);
extern s32 ssl_cipher_methods_pending __attribute__((section(".data")));
extern s32 ssl_cipher_methods[];
extern s32 ssl_digest_methods[];
extern char ssl_des_method_name[];
extern char ssl_triple_des_method_name[];
extern char ssl_rc4_method_name[];
extern char ssl_rc2_method_name[];
extern char ssl_idea_method_name[];
extern char ssl_md5_method_name[];
extern char ssl_sha1_method_name[];

/* ssl_load_cipher_methods: Resolve the bulk ciphers and digest methods used to build SSL cipher
 * preferences. */
void ssl_load_cipher_methods(void) {
    ssl_cipher_methods_pending = 0;
    ssl_cipher_methods[0] = ((s32 (*)(char *))evp_get_cipher_by_name)(ssl_des_method_name);
    ssl_cipher_methods[1] = ((s32 (*)(char *))evp_get_cipher_by_name)(ssl_triple_des_method_name);
    ssl_cipher_methods[2] = ((s32 (*)(char *))evp_get_cipher_by_name)(ssl_rc4_method_name);
    ssl_cipher_methods[3] = ((s32 (*)(char *))evp_get_cipher_by_name)(ssl_rc2_method_name);
    ssl_cipher_methods[4] = ((s32 (*)(char *))evp_get_cipher_by_name)(ssl_idea_method_name);
    ssl_digest_methods[0] = ((s32 (*)(char *))tyhrranoid_one_eyed_death_callback)(ssl_md5_method_name);
    ssl_digest_methods[1] = ((s32 (*)(char *))tyhrranoid_one_eyed_death_callback)(ssl_sha1_method_name);
}
/* localdecomp:end func_L39_004CA328 */

/* localdecomp:start func_L39_004CA3D0 */
typedef struct {
    char _p0[0x10];
    unsigned long algorithms;
} SslCipher;

extern s32 evp_enc_null(void);

/* ssl_cipher_get_evp: Resolve the cipher and digest outputs for suite. Return 1 when the
 * requested algorithms are available or zero. */
s32 ssl_cipher_get_evp(SslCipher *suite, s32 *cipher, s32 *digest) {
    s32 index;

    if (suite == 0) return 0;

    switch (suite->algorithms & 0x1FC00) {
    case 0x400: index = 0; break;
    case 0x800: index = 1; break;
    case 0x1000: index = 2; break;
    case 0x2000: index = 3; break;
    case 0x4000: index = 4; break;
    case 0x10000: index = 6; break;
    default: index = -1; break;
    }
    if (index < 0 || index >= 8) {
        *cipher = 0;
    } else if (index == 6) {
        *cipher = evp_enc_null();
    } else {
        *cipher = ssl_cipher_methods[index];
    }

    switch (suite->algorithms & 0x60000) {
    case 0x20000: index = 0; break;
    case 0x40000: index = 1; break;
    default: index = -1; break;
    }
    if (index < 0 || index >= 3) {
        *digest = 0;
    } else {
        *digest = ssl_digest_methods[index];
    }

    if (*cipher != 0 && *digest != 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_004CA3D0 */
