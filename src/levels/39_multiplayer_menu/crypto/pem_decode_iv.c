#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004E1CB8 */
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* pem_decode_iv: Decode size bytes of hexadecimal IV at cursor into iv. Advance cursor on
 * success and return 1, or zero for a bad digit. */
s32 pem_decode_iv(u8 **cursor, u8 *iv, s32 size) {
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
            ERR_put_error(9, 0x65, 0x67, 0, 0);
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
extern void *buf_mem_new(void);
extern void *func_L39_00504528(void);
extern s32 BIO_gets(void *, char *, s32);
extern s32 buf_mem_grow(void *, s32);
extern s32 EVP_DecodeUpdate(void *, u8 *, s32 *, u8 *, s32);
extern void EVP_DecodeInit(void *);
extern s32 EVP_DecodeFinal(void *, u8 *, s32 *);
extern void CRYPTO_free(void *);
extern void buf_mem_free(void *);
extern void func_L39_00504588(void *);
extern s32 mp_strncmp(char *, char *, s32);
extern s32 mp_strlen(char *);
extern void *mp_strncpy(void *, void *, s32);
extern char pem_begin_prefix[];
extern char pem_label_terminator[];
extern char pem_end_prefix[];

typedef struct BufMem {
    s32 length;
    char *data;
    s32 capacity;
} BufMem;

/* from OpenSSL's PEM_read_bio (crypto/pem/pem_lib.c) */
/* PEM_read_bio: Read one PEM block from bio. Return 1 with allocated name, header and decoded
 * data and its length, or zero on error. */
s32 PEM_read_bio(void *bio, char **name, char **header, char **data, long *length) {
    long len;
    s32 last_line = 0, i, k, bl = 0, hl = 0, nohead = 0, m;
    char line[0x100];
    BufMem *name_buf;
    BufMem *header_buf;
    BufMem *data_buf;
    BufMem *swap;
    void *decoder;

    name_buf = buf_mem_new();
    nohead = 0;
    header_buf = buf_mem_new();
    data_buf = buf_mem_new();
    decoder = func_L39_00504528();
    if (name_buf == 0 || header_buf == 0 || data_buf == 0 || decoder == 0) {
        ERR_put_error(9, 0x6D, 0x21, 0, 0);
        goto err;
    }
    line[0xFE] = 0;
    for (;;) {
        i = BIO_gets(bio, line, 0xFE);
        if (i <= 0) {
            ERR_put_error(9, 0x6D, 0x6C, 0, 0);
            goto err;
        }
        while (i >= 0 && line[i] <= ' ') i--;
        line[++i] = '\n';
        line[++i] = 0;
        if (mp_strncmp(line, pem_begin_prefix, 11) == 0) {
            i = mp_strlen(&line[11]);
            if (mp_strncmp(&line[11 + i - 6], pem_label_terminator, 6) != 0) continue;
            if (!buf_mem_grow(name_buf, i + 9)) {
                ERR_put_error(9, 0x6D, 0x21, 0, 0);
                goto err;
            }
            mp_strncpy(name_buf->data, &line[11], i - 6);
            name_buf->data[i - 6] = 0;
            break;
        }
    }
    hl = 0;
    if (!buf_mem_grow(header_buf, 256)) {
        ERR_put_error(9, 0x6D, 0x21, 0, 0);
        goto err;
    }
    header_buf->data[0] = 0;
    for (;;) {
        i = BIO_gets(bio, line, 0xFE);
        if (i <= 0) break;
        while (i >= 0 && line[i] <= ' ') i--;
        line[++i] = '\n';
        line[++i] = 0;
        if (line[0] == '\n') break;
        m = hl + i;
        if (!buf_mem_grow(header_buf, m + 9)) {
            ERR_put_error(9, 0x6D, 0x21, 0, 0);
            goto err;
        }
        if (mp_strncmp(line, pem_end_prefix, 9) == 0) {
            nohead = 1;
            break;
        }
        mp_strncpy(header_buf->data + hl, line, i);
        header_buf->data[m] = 0;
        hl = m;
    }
    bl = 0;
    if (!buf_mem_grow(data_buf, 1024)) {
        ERR_put_error(9, 0x6D, 0x21, 0, 0);
        goto err;
    }
    data_buf->data[0] = 0;
    if (!nohead) {
        for (;;) {
            i = BIO_gets(bio, line, 0xFE);
            if (i <= 0) break;
            while (i >= 0 && line[i] <= ' ') i--;
            line[++i] = '\n';
            line[++i] = 0;
            if (i != 65) last_line = 1;
            if (mp_strncmp(line, pem_end_prefix, 9) == 0) break;
            if (i > 65) break;
            if (!buf_mem_grow(data_buf, i + bl + 9)) {
                ERR_put_error(9, 0x6D, 0x21, 0, 0);
                goto err;
            }
            mp_strncpy(data_buf->data + bl, line, i);
            data_buf->data[bl + i] = 0;
            bl += i;
            if (last_line) {
                line[0] = 0;
                i = BIO_gets(bio, line, 0xFE);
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
    i = mp_strlen(name_buf->data);
    if (mp_strncmp(line, pem_end_prefix, 9) != 0 ||
        mp_strncmp(name_buf->data, &line[9], i) != 0 ||
        mp_strncmp(&line[9 + i], pem_label_terminator, 6) != 0) {
        ERR_put_error(9, 0x6D, 0x66, 0, 0);
        goto err;
    }
    EVP_DecodeInit(decoder);
    i = EVP_DecodeUpdate(decoder, (u8 *)data_buf->data, &bl, (u8 *)data_buf->data, bl);
    if (i < 0) {
        ERR_put_error(9, 0x6D, 0x64, 0, 0);
        goto err;
    }
    i = EVP_DecodeFinal(decoder, (u8 *)&data_buf->data[bl], &k);
    if (i < 0) {
        ERR_put_error(9, 0x6D, 0x64, 0, 0);
        goto err;
    }
    bl += k;
    if (bl == 0) goto err;
    len = bl;
    *name = name_buf->data;
    *header = header_buf->data;
    *data = data_buf->data;
    *length = len;
    CRYPTO_free(name_buf);
    CRYPTO_free(header_buf);
    CRYPTO_free(data_buf);
    func_L39_00504588(decoder);
    return 1;
err:
    if (decoder != 0) func_L39_00504588(decoder);
    if (name_buf != 0) {
        buf_mem_free(name_buf);
        buf_mem_free(header_buf);
    }
    if (data_buf != 0) buf_mem_free(data_buf);
    return 0;
}
/* localdecomp:end func_L39_004E1DC8 */
