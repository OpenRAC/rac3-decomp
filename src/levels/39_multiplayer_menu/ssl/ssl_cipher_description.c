#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004CB258 */
/* OpenSSL's SSL_CIPHER_description (ssl_ciph.c), a variant that takes the key lengths from algorithm2 */
typedef struct {
    s32 valid;
    char *name;
    unsigned long id;
    unsigned long algorithms;
    unsigned long algorithm2;
} SslCipherInfo;

extern char ssl_cipher_export_suffix[];
extern char ssl_cipher_regular_suffix[];
extern char ssl_cipher_ssl2_label[];
extern char ssl_cipher_ssl3_label[];
extern char ssl_cipher_unknown_label[];
extern char ssl_cipher_export_rsa_format[];
extern char ssl_cipher_rsa_label[];
extern char ssl_cipher_dh_rsa_label[];
extern char ssl_cipher_dh_dss_label[];
extern char ssl_cipher_fortezza_label[];
extern char ssl_cipher_export_dh_format[];
extern char ssl_cipher_dh_label[];
extern char ssl_cipher_dsa_label[];
extern char ssl_cipher_none_label[];
extern char ssl_cipher_des_label[];
extern char ssl_cipher_triple_des_label[];
extern char ssl_rc4_method_name[];
extern char ssl_cipher_rc2_label[];
extern char ssl_cipher_idea_label[];
extern char ssl_md5_method_name[];
extern char ssl_sha1_method_name[];
extern char ssl_cipher_strength_format[];
extern char *ssl_cipher_description_format __attribute__((section(".data")));

extern s32 mp_sprintf(void *, char *, ...);
extern char *mp_strcpy(char *, char *);
extern void *CRYPTO_malloc(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* SSL_CIPHER_description: Format protocol, key exchange, authentication, cipher and MAC details
 * for cipher in buf of size len. Return the description or null. */
char *SSL_CIPHER_description(SslCipherInfo *cipher, char *buf, s32 len) {
    s32 is_export, kl;
    char *ver, *exp;
    char *kx, *au, *enc, *mac;
    unsigned long alg, alg2;
    char encbuf[16];
    char kxbuf[32];

    alg = cipher->algorithms;
    alg2 = cipher->algorithm2;

    is_export = (s32)(alg >> 20) & 1;
    exp = is_export ? ssl_cipher_export_suffix : ssl_cipher_regular_suffix;

    if (alg & 0x400000)
        ver = ssl_cipher_ssl2_label;
    else if (alg & 0x800000)
        ver = ssl_cipher_ssl3_label;
    else
        ver = ssl_cipher_unknown_label;

    switch (alg & 0x1F) {
    case 0x1:
        if (is_export) {
            mp_sprintf(kxbuf, ssl_cipher_export_rsa_format, (s32)(alg2 & 0xFF00));
            kx = kxbuf;
        } else {
            kx = ssl_cipher_rsa_label;
        }
        break;
    case 0x2:
        kx = ssl_cipher_dh_rsa_label;
        break;
    case 0x4:
        kx = ssl_cipher_dh_dss_label;
        break;
    case 0x8:
        kx = ssl_cipher_fortezza_label;
        break;
    case 0x10:
        if (is_export) {
            mp_sprintf(kxbuf, ssl_cipher_export_dh_format, (s32)(alg2 & 0xFF00));
            kx = kxbuf;
        } else {
            kx = ssl_cipher_dh_label;
        }
        break;
    default:
        kx = ssl_cipher_unknown_label;
        break;
    }

    switch (alg & 0x3E0) {
    case 0x20:
        au = ssl_cipher_rsa_label;
        break;
    case 0x40:
        au = ssl_cipher_dsa_label;
        break;
    case 0x200:
        au = ssl_cipher_dh_label;
        break;
    case 0x80:
    case 0x100:
        au = ssl_cipher_none_label;
        break;
    default:
        au = ssl_cipher_unknown_label;
        break;
    }

    kl = (s32)(alg2 & 0xFF) * 8;
    switch (alg & 0x1FC00) {
    case 0x400:
        if (kl == 0 || kl > 56)
            kl = 56;
        enc = ssl_cipher_des_label;
        break;
    case 0x800:
        if (kl == 0)
            kl = 168;
        enc = ssl_cipher_triple_des_label;
        break;
    case 0x1000:
        if (kl == 0)
            kl = 128;
        enc = ssl_rc4_method_name;
        break;
    case 0x2000:
        if (kl == 0)
            kl = 128;
        enc = ssl_cipher_rc2_label;
        break;
    case 0x4000:
        if (kl == 0)
            kl = 128;
        enc = ssl_cipher_idea_label;
        break;
    case 0x8000:
        kl = -1;
        enc = ssl_cipher_fortezza_label;
        break;
    case 0x10000:
        kl = -1;
        enc = ssl_cipher_none_label;
        break;
    default:
        kl = -1;
        enc = ssl_cipher_unknown_label;
        break;
    }

    switch (alg & 0x60000) {
    case 0x20000:
        mac = ssl_md5_method_name;
        break;
    case 0x40000:
        mac = ssl_sha1_method_name;
        break;
    default:
        mac = ssl_cipher_unknown_label;
        break;
    }

    if (buf == 0) {
        buf = CRYPTO_malloc(128);
        if (buf == 0) {
            ERR_put_error(20, 0xD8, 0x21, 0, 0);
            return 0;
        }
    } else if (len < 128) {
        ERR_put_error(20, 0xD8, 0x10, 0, 0);
        return 0;
    }

    if (kl <= 0)
        mp_strcpy(encbuf, enc);
    else
        mp_sprintf(encbuf, ssl_cipher_strength_format, enc, kl);

    mp_sprintf(buf, ssl_cipher_description_format, cipher->name, ver, kx, au, encbuf, mac, exp);
    return buf;
}
/* localdecomp:end func_L39_004CB258 */

LINKER_REMNANT("asm/levels", func_L39_004CB678);
