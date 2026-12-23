#include "common.h"

/* declared by functions of L39_004E15D8.c, which this file was cut from */
extern s32 func_L39_004E1610(char *, char *, s32, s32, s32);

/* localdecomp:start func_L39_004E1610 */
extern s32 func_1205B0(char *, char *);
extern void func_L39_004BEF28(void *);
extern s32 func_L39_004E1DC8(s32, char **, char **, char **, s64 *);
extern void *func_L39_004DE550(void);
extern s32 func_L39_004E1A78(char *, void *);
extern s32 func_L39_004E18B8(void *, char *, s64 *, s32);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004DE828(void *);
extern char D_L39_004772A0[];
extern char D_L39_004772B0[];
extern char D_L39_004772C0[];
extern char D_L39_004772D0[];
extern char D_L39_004772E8[];
extern char D_L39_004772F8[];
extern char D_L39_00477310[];

/* pem_asn1_read_bio: Scan bio for a block matching name. Decrypt with password_cb if needed and
 * call decode with out and the payload. Return the decoded object or zero. */
s32 func_L39_004E1610(char *decode, char *name, s32 bio, s32 out, s32 password_cb) {
    char *label = 0;
    char *header = 0;
    s32 cursor = 0;
    char *data = 0;
    s64 len;
    void *cipher;
    s32 result = 0;

    for (;;) {
        if (!func_L39_004E1DC8(bio, &label, &header, &data, &len)) {
            return 0;
        }
        if (!func_1205B0(label, name)
            || (!func_1205B0(label, D_L39_004772A0) && !func_1205B0(name, D_L39_004772B0))
            || (!func_1205B0(label, D_L39_004772C0) && !func_1205B0(name, D_L39_004772B0))
            || (!func_1205B0(label, D_L39_004772D0) && !func_1205B0(name, D_L39_004772E8))
            || (!func_1205B0(label, D_L39_004772F8) && !func_1205B0(name, D_L39_00477310))) {
            break;
        }
        func_L39_004BEF28(label);
        func_L39_004BEF28(header);
        func_L39_004BEF28(data);
    }
    cipher = func_L39_004DE550();
    if (cipher && func_L39_004E1A78(header, cipher) && func_L39_004E18B8(cipher, data, &len, password_cb)) {
        cursor = (s32)data;
        if (!func_1205B0(name, D_L39_004772B0)) {
            if (!func_1205B0(label, D_L39_004772A0)) {
                result = ((s32 (*)(s32, s32, s32 *, s64))decode)(6, out, &cursor, len);
            } else if (!func_1205B0(label, D_L39_004772C0)) {
                result = ((s32 (*)(s32, s32, s32 *, s64))decode)(0x74, out, &cursor, len);
            }
        } else {
            result = ((s32 (*)(s32, s32 *, s64))decode)(out, &cursor, len);
        }
        if (!result) {
            func_L39_004BC6C8(9, 0x67, 0x80D, 0, 0);
        }
    }
    func_L39_004BEF28(label);
    func_L39_004BEF28(header);
    func_L39_004BEF28(data);
    if (cipher) {
        func_L39_004DE828(cipher);
    }
    return result;
}
/* localdecomp:end func_L39_004E1610 */
