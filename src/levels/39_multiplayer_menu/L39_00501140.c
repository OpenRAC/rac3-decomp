#include "common.h"

/* localdecomp:start func_L39_00501140 */
extern s32 func_L39_00501200(s32, s32, s32);
extern s32 func_L39_005061A8(void);
extern s32 func_L39_005061C8(void);
extern s32 func_11C090(s32);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* by_file_ctrl: Control call of the file lookup: command 1 loads a certificate file. With argument type 3 (default) it loads the default certificate file and then the one from the environment; otherwise the file named.
 * Parameters: arg0 the lookup, arg1 the command, arg2 the file name, arg3 the type. Returns 1 on success, 0 on failure. */
s32 func_L39_00501140(s32 lookup, s32 cmd, s32 argp, s64 argl) {
    s32 ok = 0;

    if (cmd == 1) {
        if (argl == 3) {
            ok = func_L39_00501200(lookup, func_L39_005061A8(), 1);
            if (ok == 0) {
                func_L39_004BC6C8(0xB, 0xD6, 0x9D, 0, 0);
            } else {
                ok = func_L39_00501200(lookup, func_11C090(func_L39_005061C8()), 1);
            }
        } else {
            ok = func_L39_00501200(lookup, argp, argl);
        }
    }
    return ok != 0;
}
/* localdecomp:end func_L39_00501140 */

/* localdecomp:start func_L39_00501200 */
typedef struct {
    u8 pad[0x10];
    s32 f10;
} S_00501200;
extern s32 func_L39_005000D0(void);
extern void *func_L39_004DA968(s32);
extern s32 func_L39_004DAE48(void *, s32, s32, s32);
extern s32 func_L39_00505FC8(s32, void *);
extern void func_L39_004F4818(void *);
extern void *func_L39_004E15D8(void *, s32, s32);
extern u64 func_L39_004DE120(void);
extern void func_L39_004DE0C8(void);
extern void *func_L39_004F2118(void *, s32);
extern void func_L39_004DAAB0(void *);
/* X509_load_cert_file: Loads the certificates of a PEM or DER file into a store: opens it, reads each certificate and adds it to the store.
 * Parameters: arg0 the lookup (the store is at +0x10), arg1 the file name, arg2 the type (1 PEM, 2 DER). Returns the number of certificates added (the result of the add for DER), 1 for a null name, 0 on error (reasons 0x802 open failed, 0x809 read failed, 0x80D bad DER, 0x9A bad type). */
s32 func_L39_00501200(s32 lookup, s32 file, s32 type) {
    S_00501200 *ctx = (S_00501200 *)lookup;
    s32 ret = 0;
    void *bio;
    s32 count = 0;
    void *cert = 0;

    if (file == 0)
        return 1;
    bio = func_L39_004DA968(func_L39_005000D0());
    if (bio == 0 || func_L39_004DAE48(bio, 0x6C, 3, file) <= 0) {
        func_L39_004BC6C8(0xB, 0xE0, 0x802, 0, 0);
        goto end;
    }
    if (type == 1) {
        for (;;) {
            cert = func_L39_004E15D8(bio, 0, 0);
            if (cert == 0) {
                if ((s32)(func_L39_004DE120() & 0xFFF) == 0x6C && count > 0) {
                    func_L39_004DE0C8();
                    break;
                } else {
                    func_L39_004BC6C8(0xB, 0xE0, 0x809, 0, 0);
                    goto end;
                }
            }
            if (func_L39_00505FC8(ctx->f10, cert) == 0)
                goto end;
            count++;
            func_L39_004F4818(cert);
        }
        ret = count;
    } else if (type == 2) {
        cert = func_L39_004F2118(bio, 0);
        if (cert == 0) {
            func_L39_004BC6C8(0xB, 0xE0, 0x80D, 0, 0);
            goto end;
        }
        ret = func_L39_00505FC8(ctx->f10, cert);
    } else {
        func_L39_004BC6C8(0xB, 0xE0, 0x9A, 0, 0);
        goto end;
    }
end:
    if (cert != 0)
        func_L39_004F4818(cert);
    if (bio != 0)
        func_L39_004DAAB0(bio);
    return ret;
}
/* localdecomp:end func_L39_00501200 */
