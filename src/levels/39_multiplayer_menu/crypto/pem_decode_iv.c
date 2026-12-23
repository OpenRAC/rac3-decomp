#include "common.h"

/* localdecomp:start func_L39_004E1CB8 */
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* pem_decode_iv: Decode size bytes of hexadecimal IV at cursor into iv. Advance cursor on
 * success and return 1, or zero for a bad digit. */
s32 func_L39_004E1CB8(u8 **cursor, u8 *iv, s32 size) {
    u8 *text;
    s32 i;
    s32 nibble;
    u8 *byte;
    s32 digits;
    u8 previous;

    text = *cursor;
    for (i = 0; i < size; i++) {
        iv[i] = 0;
    }
    digits = size * 2;
    for (i = 0; i < digits; i++) {
        if ((u8)(*text - '0') < 10) {
            nibble = *text - '0';
        } else if ((u8)(*text - 'A') < 6) {
            nibble = *text - 'A' + 10;
        } else if ((u8)(*text - 'a') < 6) {
            nibble = *text - 'a' + 10;
        } else {
            func_L39_004BC6C8(9, 0x65, 0x67, 0, 0);
            return 0;
        }
        text++;
        byte = &iv[i / 2];
        previous = *byte;
        if (i % 2 == 0) {
            *byte = previous | (nibble << 4);
        } else {
            *byte = previous | nibble;
        }
    }
    *cursor = text;
    return 1;
}
/* localdecomp:end func_L39_004E1CB8 */

/* localdecomp:start func_L39_004E1DC8 */
extern void *func_L39_004DB110(void);
extern void *func_L39_00504528(void);
extern s32 func_L39_004FB898(void *, char *, s32);
extern s32 func_L39_004DB1C0(void *, s32);
extern s32 func_L39_005045C0(void *, u8 *, s32 *, u8 *, s32);
extern void func_L39_005045A8(void *);
extern s32 func_L39_00504970(void *, u8 *, s32 *);
extern void func_L39_004BEF28(void *);
extern void func_L39_004DB168(void *);
extern void func_L39_00504588(void *);
extern s32 func_00120B70(char *, char *, s32);
extern s32 func_00120884(char *);
extern void *func_00120D28(void *, void *, s32);
extern char D_L39_00477358[];
extern char D_L39_00477368[];
extern char D_L39_00477370[];

typedef struct PemReadBioView_004E1DC8 {
    s32 length;
    char *data;
    s32 capacity;
} PemReadBioView_004E1DC8;

/* from OpenSSL's PEM_read_bio (crypto/pem/pem_lib.c) */
/* PEM_read_bio: Read one PEM block from bio. Return 1 with allocated name, header and decoded
 * data and its length, or zero on error. */
s32 func_L39_004E1DC8(void *bio, char **name, char **header, char **data, long *length) {
    long len;
    s32 last_line = 0, i, k, bl = 0, hl = 0, nohead = 0, m;
    char line[0x100];
    PemReadBioView_004E1DC8 *name_buf;
    PemReadBioView_004E1DC8 *header_buf;
    PemReadBioView_004E1DC8 *data_buf;
    PemReadBioView_004E1DC8 *swap;
    void *decoder;

    name_buf = func_L39_004DB110();
    nohead = 0;
    header_buf = func_L39_004DB110();
    data_buf = func_L39_004DB110();
    decoder = func_L39_00504528();
    if (name_buf == 0 || header_buf == 0 || data_buf == 0 || decoder == 0) {
        func_L39_004BC6C8(9, 0x6D, 0x21, 0, 0);
        goto err;
    }
    line[0xFE] = 0;
    for (;;) {
        i = func_L39_004FB898(bio, line, 0xFE);
        if (i <= 0) {
            func_L39_004BC6C8(9, 0x6D, 0x6C, 0, 0);
            goto err;
        }
        while (i >= 0 && line[i] <= ' ') i--;
        line[++i] = '\n';
        line[++i] = 0;
        if (func_00120B70(line, D_L39_00477358, 11) == 0) {
            i = func_00120884(&line[11]);
            if (func_00120B70(&line[11 + i - 6], D_L39_00477368, 6) != 0) continue;
            if (!func_L39_004DB1C0(name_buf, i + 9)) {
                func_L39_004BC6C8(9, 0x6D, 0x21, 0, 0);
                goto err;
            }
            func_00120D28(name_buf->data, &line[11], i - 6);
            name_buf->data[i - 6] = 0;
            break;
        }
    }
    hl = 0;
    if (!func_L39_004DB1C0(header_buf, 256)) {
        func_L39_004BC6C8(9, 0x6D, 0x21, 0, 0);
        goto err;
    }
    header_buf->data[0] = 0;
    for (;;) {
        i = func_L39_004FB898(bio, line, 0xFE);
        if (i <= 0) break;
        while (i >= 0 && line[i] <= ' ') i--;
        line[++i] = '\n';
        line[++i] = 0;
        if (line[0] == '\n') break;
        m = hl + i;
        if (!func_L39_004DB1C0(header_buf, m + 9)) {
            func_L39_004BC6C8(9, 0x6D, 0x21, 0, 0);
            goto err;
        }
        if (func_00120B70(line, D_L39_00477370, 9) == 0) {
            nohead = 1;
            break;
        }
        func_00120D28(header_buf->data + hl, line, i);
        header_buf->data[m] = 0;
        hl = m;
    }
    bl = 0;
    if (!func_L39_004DB1C0(data_buf, 1024)) {
        func_L39_004BC6C8(9, 0x6D, 0x21, 0, 0);
        goto err;
    }
    data_buf->data[0] = 0;
    if (!nohead) {
        for (;;) {
            i = func_L39_004FB898(bio, line, 0xFE);
            if (i <= 0) break;
            while (i >= 0 && line[i] <= ' ') i--;
            line[++i] = '\n';
            line[++i] = 0;
            if (i != 65) last_line = 1;
            if (func_00120B70(line, D_L39_00477370, 9) == 0) break;
            if (i > 65) break;
            if (!func_L39_004DB1C0(data_buf, i + bl + 9)) {
                func_L39_004BC6C8(9, 0x6D, 0x21, 0, 0);
                goto err;
            }
            func_00120D28(data_buf->data + bl, line, i);
            data_buf->data[bl + i] = 0;
            bl += i;
            if (last_line) {
                line[0] = 0;
                i = func_L39_004FB898(bio, line, 0xFE);
                if (i <= 0) break;
                while (i >= 0 && line[i] <= ' ') i--;
                line[++i] = '\n';
                line[++i] = 0;
                break;
            }
        }
    } else {
        /* Without a blank separator the apparent header is the base64 body. */
        swap = header_buf;
        header_buf = data_buf;
        data_buf = swap;
        bl = hl;
    }
    i = func_00120884(name_buf->data);
    if (func_00120B70(line, D_L39_00477370, 9) != 0 ||
        func_00120B70(name_buf->data, &line[9], i) != 0 ||
        func_00120B70(&line[9 + i], D_L39_00477368, 6) != 0) {
        func_L39_004BC6C8(9, 0x6D, 0x66, 0, 0);
        goto err;
    }
    func_L39_005045A8(decoder);
    i = func_L39_005045C0(decoder, (u8 *)data_buf->data, &bl, (u8 *)data_buf->data, bl);
    if (i < 0) {
        func_L39_004BC6C8(9, 0x6D, 0x64, 0, 0);
        goto err;
    }
    i = func_L39_00504970(decoder, (u8 *)&data_buf->data[bl], &k);
    if (i < 0) {
        func_L39_004BC6C8(9, 0x6D, 0x64, 0, 0);
        goto err;
    }
    bl += k;
    if (bl == 0) goto err;
    len = bl;
    *name = name_buf->data;
    *header = header_buf->data;
    *data = data_buf->data;
    *length = len;
    func_L39_004BEF28(name_buf);
    func_L39_004BEF28(header_buf);
    func_L39_004BEF28(data_buf);
    func_L39_00504588(decoder);
    return 1;
err:
    if (decoder != 0) func_L39_00504588(decoder);
    if (name_buf != 0) {
        func_L39_004DB168(name_buf);
        func_L39_004DB168(header_buf);
    }
    if (data_buf != 0) func_L39_004DB168(data_buf);
    return 0;
}
/* localdecomp:end func_L39_004E1DC8 */
