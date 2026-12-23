#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/crypto/pem_asn1_read_bio.h"

/* declared by functions of L39_004E15D8.c, which this file was cut from */
extern s32 pem_asn1_read_bio(char *, char *, s32, s32, s32);

/* localdecomp:start func_L39_004E1610 */
extern s32 mp_strcmp(char *, char *);
extern void CRYPTO_free(void *);
extern s32 PEM_read_bio(s32, char **, char **, char **, s64 *);
extern void *evp_cipher_ctx_new(void);
extern s32 pem_get_cipher_info(char *, void *);
extern s32 PEM_do_header(void *, char *, s64 *, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void evp_cipher_ctx_free(void *);
extern char pem_rsa_private_key_label[];
extern char pem_private_key_label[];
extern char pem_dsa_private_key_label[];
extern char pem_first_alternate_label[];
extern char pem_first_alias_target[];
extern char pem_second_alternate_label[];
extern char pem_second_alias_target[];

/* pem_asn1_read_bio: Scan bio for a block matching name. Decrypt with password_cb if needed and
 * call decode with out and the payload. Return the decoded object or zero. */
s32 pem_asn1_read_bio(char *decode, char *name, s32 bio, s32 out, s32 password_cb) {
    char *label = 0;
    char *header = 0;
    s32 cursor = 0;
    char *data = 0;
    s64 len;
    void *cipher;
    s32 result = 0;

    for (;;) {
        if (!PEM_read_bio(bio, &label, &header, &data, &len)) {
            return 0;
        }
        if (!mp_strcmp(label, name)
            || (!mp_strcmp(label, pem_rsa_private_key_label) && !mp_strcmp(name, pem_private_key_label))
            || (!mp_strcmp(label, pem_dsa_private_key_label) && !mp_strcmp(name, pem_private_key_label))
            || (!mp_strcmp(label, pem_first_alternate_label) && !mp_strcmp(name, pem_first_alias_target))
            || (!mp_strcmp(label, pem_second_alternate_label) && !mp_strcmp(name, pem_second_alias_target))) {
            break;
        }
        CRYPTO_free(label);
        CRYPTO_free(header);
        CRYPTO_free(data);
    }
    cipher = evp_cipher_ctx_new();
    if (cipher && pem_get_cipher_info(header, cipher) && PEM_do_header(cipher, data, &len, password_cb)) {
        cursor = (s32)data;
        if (!mp_strcmp(name, pem_private_key_label)) {
            if (!mp_strcmp(label, pem_rsa_private_key_label)) {
                result = ((s32 (*)(s32, s32, s32 *, s64))decode)(6, out, &cursor, len);
            } else if (!mp_strcmp(label, pem_dsa_private_key_label)) {
                result = ((s32 (*)(s32, s32, s32 *, s64))decode)(0x74, out, &cursor, len);
            }
        } else {
            result = ((s32 (*)(s32, s32 *, s64))decode)(out, &cursor, len);
        }
        if (!result) {
            ERR_put_error(9, 0x67, 0x80D, 0, 0);
        }
    }
    CRYPTO_free(label);
    CRYPTO_free(header);
    CRYPTO_free(data);
    if (cipher) {
        evp_cipher_ctx_free(cipher);
    }
    return result;
}
/* localdecomp:end func_L39_004E1610 */
