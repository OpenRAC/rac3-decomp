#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/system/by_file_ctrl.h"

/* localdecomp:start func_L39_00501140 */
extern s32 X509_load_cert_file(s32, s32, s32);
extern s32 x509_default_cert_file(void);
extern s32 x509_default_cert_file_env(void);
extern s32 mp_getenv(s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* by_file_ctrl: Control call of the file lookup: command 1 loads a certificate file. With argument type 3 (default) it loads the default certificate file and then the one from the environment; otherwise the file named.
 * Parameters: arg0 the lookup, arg1 the command, arg2 the file name, arg3 the type. Returns 1 on success, 0 on failure. */
s32 by_file_ctrl(s32 lookup, s32 cmd, s32 argp, s64 argl) {
    s32 ok = 0;

    if (cmd == 1) {
        if (argl == 3) {
            ok = X509_load_cert_file(lookup, x509_default_cert_file(), 1);
            if (ok == 0) {
                ERR_put_error(0xB, 0xD6, 0x9D, 0, 0);
            } else {
                ok = X509_load_cert_file(lookup, mp_getenv(x509_default_cert_file_env()), 1);
            }
        } else {
            ok = X509_load_cert_file(lookup, argp, argl);
        }
    }
    return ok != 0;
}
/* localdecomp:end func_L39_00501140 */

/* localdecomp:start func_L39_00501200 */
typedef struct {
    u8 pad[0x10];
    s32 f10;
} X509FileLookup;
extern s32 BIO_s_file(void);
extern void *bio_new(s32);
extern s32 bio_ctrl(void *, s32, s32, s32);
extern s32 X509_STORE_add_cert(s32, void *);
extern void X509_free(void *);
extern void *pem_read_bio_x509(void *, s32, s32);
extern u64 err_peek_error(void);
extern void err_clear_error(void);
extern void *d2i_X509_bio(void *, s32);
extern void bio_free(void *);
/* X509_load_cert_file: Loads the certificates of a PEM or DER file into a store: opens it, reads each certificate and adds it to the store.
 * Parameters: arg0 the lookup (the store is at +0x10), arg1 the file name, arg2 the type (1 PEM, 2 DER). Returns the number of certificates added (the result of the add for DER), 1 for a null name, 0 on error (reasons 0x802 open failed, 0x809 read failed, 0x80D bad DER, 0x9A bad type). */
s32 X509_load_cert_file(s32 lookup, s32 file, s32 type) {
    X509FileLookup *ctx = (X509FileLookup *)lookup;
    s32 ret = 0;
    void *bio;
    s32 count = 0;
    void *cert = 0;

    if (file == 0)
        return 1;
    bio = bio_new(BIO_s_file());
    if (bio == 0 || bio_ctrl(bio, 0x6C, 3, file) <= 0) {
        ERR_put_error(0xB, 0xE0, 0x802, 0, 0);
        goto end;
    }
    if (type == 1) {
        for (;;) {
            cert = pem_read_bio_x509(bio, 0, 0);
            if (cert == 0) {
                if ((s32)(err_peek_error() & 0xFFF) == 0x6C && count > 0) {
                    err_clear_error();
                    break;
                } else {
                    ERR_put_error(0xB, 0xE0, 0x809, 0, 0);
                    goto end;
                }
            }
            if (X509_STORE_add_cert(ctx->f10, cert) == 0)
                goto end;
            count++;
            X509_free(cert);
        }
        ret = count;
    } else if (type == 2) {
        cert = d2i_X509_bio(bio, 0);
        if (cert == 0) {
            ERR_put_error(0xB, 0xE0, 0x80D, 0, 0);
            goto end;
        }
        ret = X509_STORE_add_cert(ctx->f10, cert);
    } else {
        ERR_put_error(0xB, 0xE0, 0x9A, 0, 0);
        goto end;
    }
end:
    if (cert != 0)
        X509_free(cert);
    if (bio != 0)
        bio_free(bio);
    return ret;
}
/* localdecomp:end func_L39_00501200 */
