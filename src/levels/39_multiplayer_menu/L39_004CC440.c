#include "common.h"

/* localdecomp:start func_L39_004CC440 */
typedef struct { s32 count; void *items; } SkZeroView_004CC440;
extern void *func_0011D534(void *, s32, u32);

/* sk_zero: Clear the used slots of stack and reset its count without releasing the items. */
void func_L39_004CC440(SkZeroView_004CC440 *stack) {
    if (stack != 0 && stack->count > 0) {
        func_0011D534(stack->items, 0, stack->count * 4);
        stack->count = 0;
    }
}
/* localdecomp:end func_L39_004CC440 */

/* localdecomp:start func_L39_004CC480 */
typedef struct { s32 count; void **items; } SkClearItemsView_004CC480;
/* sk_clear_items: Call release on each non-null item and empty stack. */
void func_L39_004CC480(SkClearItemsView_004CC480 *stack, void (*release)(void *)) {
    s32 i;
    if (stack != 0) {
        for (i = 0; i < stack->count; i++) {
            if (stack->items[i] != 0) {
                release(stack->items[i]);
            }
        }
        func_L39_004CC440((void *)stack);
    }
}
/* localdecomp:end func_L39_004CC480 */

/* localdecomp:start func_L39_004CC510 */
extern void func_L39_004CC480();
extern void func_L39_004CC538(void *);

/* sk_pop_free: Call release on the items of stack, then free the stack itself. */
void func_L39_004CC510(void *stack, void (*release)(void *)) {
    /* Release the values before their container. */
    func_L39_004CC480(stack, release);
    func_L39_004CC538(stack);
}
/* localdecomp:end func_L39_004CC510 */

/* localdecomp:start func_L39_004CC538 */
typedef struct { void *count; void *items; } SkFreeView_004CC538;
extern void func_L39_004BEF28(void *);

/* sk_free: Release the item array and stack container. The caller owns the items. */
void func_L39_004CC538(void *stack_arg) {
    SkFreeView_004CC538 *stack = stack_arg;
    if (stack != 0) {
        if (stack->items != 0) {
            func_L39_004BEF28(stack->items);
        }
        func_L39_004BEF28(stack);
    }
}
/* localdecomp:end func_L39_004CC538 */

/* localdecomp:start func_L39_004CC588 */
extern void *func_L39_004CC5B8(void);

/* tls1_client_method_for_version: Return the TLS 1.0 client method for version 0x301 or null. */
void *func_L39_004CC588(s32 version) {
    void *method;
    if (version == 0x301) {
        method = func_L39_004CC5B8();
    } else {
        method = 0;
    }
    return method;
}
/* localdecomp:end func_L39_004CC588 */

/* localdecomp:start func_L39_004CC5B8 */
typedef struct {
    s32 version;
    void *ssl_new;
    void *ssl_clear;
    void *ssl_free;
    void *ssl_accept;
    void *ssl_connect;
    void *pad18[13];
    void *get_ssl_method;
    void *pad50[3];
} SSL_METHOD_004CC5B8;

extern s32 D_L39_0046576C __attribute__((section(".data")));
extern SSL_METHOD_004CC5B8 D_L39_00443800;
extern void *func_L39_004CC718(void);
extern s32 func_L39_004C63A8(void *);
extern void *func_L39_004CC588(s32);

/* OpenSSL's TLSv1_client_method */
/* TLSv1_client_method: Build the TLS client method once with the SSLv3 handshake driver and
 * return it. */
void *func_L39_004CC5B8(void) {
    if (D_L39_0046576C) {
        D_L39_0046576C = 0;
        D_L39_00443800 = *(SSL_METHOD_004CC5B8 *)func_L39_004CC718();
        D_L39_00443800.ssl_connect = func_L39_004C63A8;
        D_L39_00443800.get_ssl_method = func_L39_004CC588;
    }
    return &D_L39_00443800;
}
/* localdecomp:end func_L39_004CC5B8 */

/* localdecomp:start func_L39_004CC710 */
/* tls1_default_timeout: Return the two-hour TLS session timeout in seconds. */
s32 func_L39_004CC710(void) {
    return 7200;
}
/* localdecomp:end func_L39_004CC710 */

/* localdecomp:start func_L39_004CC718 */
extern char D_L39_004657D0[];

/* tls1_base_method: Return the common TLS 1.0 protocol method table. */
void *func_L39_004CC718(void) {
    return D_L39_004657D0;
}
/* localdecomp:end func_L39_004CC718 */

/* localdecomp:start func_L39_004CC728 */
typedef struct Tls1NewView_004CC728 Tls1NewView_004CC728;
typedef struct { u8 pad[8]; void (*clear)(Tls1NewView_004CC728 *); } Tls1NewView2_004CC728;
struct Tls1NewView_004CC728 { u8 pad[8]; Tls1NewView2_004CC728 *vt; };
extern s32 func_L39_004C24C8(Tls1NewView_004CC728 *);

/* tls1_new: Allocate SSLv3 record state and apply the TLS reset method to ssl. Return 1 on
 * success or zero. */
s32 func_L39_004CC728(Tls1NewView_004CC728 *ssl) {
    if (func_L39_004C24C8(ssl) == 0) {
        return 0;
    }
    ssl->vt->clear(ssl);
    return 1;
}
/* localdecomp:end func_L39_004CC728 */

/* localdecomp:start func_L39_004CC770 */
extern void func_L39_004C2588(void *);
/* tls1_free: Release the SSLv3 record state used by the TLS connection ssl. */
void func_L39_004CC770(void *ssl) { func_L39_004C2588(ssl); }
/* localdecomp:end func_L39_004CC770 */

/* localdecomp:start func_L39_004CC778 */
/* OpenSSL t1_lib.c's tls1_clear: ssl3_clear(s), then s->version = TLS1_VERSION */
typedef struct Tls1ClearView_004CC778 {
    s32 version;
} Tls1ClearView_004CC778;

extern void func_L39_004C2648(Tls1ClearView_004CC778 *);

/* tls1_clear: Clear the shared record state of ssl and restore the TLS 1.0 version. */
void func_L39_004CC778(Tls1ClearView_004CC778 *ssl) {
    func_L39_004C2648(ssl);
    ssl->version = 0x301;
}
/* localdecomp:end func_L39_004CC778 */

/* localdecomp:start func_L39_004CC7A8 */
extern void func_L39_004E4CA8(s32);
extern void func_L01_00415DC8(s32);
extern void func_L01_0047DAD0(s32);
extern void func_L39_004E5250(s32);
extern void func_L39_004E52A0(s32);
extern void func_L39_004E4CB8();
extern void func_L39_004E4D18();
extern void func_L39_004E4DC8();
extern void func_L39_004E4E78();
extern void func_L39_004E4ED8();

/* ssl_register_time_methods: Install the SSL time conversion and comparison hooks. Return 1. */
s32 func_L39_004CC7A8(void) {
    func_L39_004E4CA8((s32)func_L39_004E4CB8);
    func_L01_00415DC8((s32)func_L39_004E4D18);
    func_L01_0047DAD0((s32)func_L39_004E4DC8);
    func_L39_004E5250((s32)func_L39_004E4E78);
    func_L39_004E52A0((s32)func_L39_004E4ED8);
    return 1;
}
/* localdecomp:end func_L39_004CC7A8 */

/* localdecomp:start func_L39_004CC800 */
typedef struct X509SubjectNameView_004CC800 {
    u8 pad0[0x14];
    s32 subject;
} X509SubjectNameView_004CC800;

typedef struct X509SubjectNameView2_004CC800 {
    s32 pad0;
    X509SubjectNameView_004CC800 *cert_info;
} X509SubjectNameView2_004CC800;

/* x509_subject_name: Return the subject name in the signed certificate information. */
s32 func_L39_004CC800(X509SubjectNameView2_004CC800 *certificate) {
    return certificate->cert_info->subject;
}
/* localdecomp:end func_L39_004CC800 */

/* localdecomp:start func_L39_004CC810 */
typedef struct { s32 num; void **data; } STACK_004CC810;
typedef struct { s32 length; s32 type; u8 *data; } ASN1_STRING_004CC810;
typedef struct { s32 pad0; void *object; ASN1_STRING_004CC810 *value; } NE_004CC810;
typedef struct { s32 pad0; STACK_004CC810 *entries; } NAME_004CC810;
typedef struct { s32 length; char *data; s32 max; } BUF_004CC810;

extern char D_L39_00475F40[];
extern char D_L39_00465830[];
extern void *func_L39_004DB110(void);
extern s32 func_L39_004DB1C0(void *, s32);
extern void func_L39_004DB168(void *);
extern s32 func_L39_004E0C88(void *);
extern char *func_L39_004E0B10(s32);
extern s32 func_L39_004D9CA0(char *, s32, void *);
extern s32 func_00120884(const char *);
extern void *func_0011D380(void *, const void *, unsigned int);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004BEF28(void *);

/* OpenSSL's X509_NAME_oneline */
/* X509_NAME_oneline: Render name as slash-separated attributes, escaping nonprinting bytes.
 * Return buf or allocated text if buf is null, or null on error. */
char *func_L39_004CC810(NAME_004CC810 *name, char *buf, s32 len) {
    NE_004CC810 *entry;
    s32 i;
    s32 n, offset, total_len, name_len, value_len, num, j, type;
    char *attribute;
    char *cursor;
    u8 *bytes;
    BUF_004CC810 *growable = 0;
    s32 keep_byte[4];
    char tmp_buf[80];

    if (name == 0) {
        return D_L39_00475F40;
    }
    if (buf == 0) {
        if ((growable = func_L39_004DB110()) == 0) goto err;
        if (!func_L39_004DB1C0(growable, 200)) goto err;
        growable->data[0] = '\0';
        len = 200;
    }

    len--;
    total_len = 0;
    for (i = 0; i < name->entries->num; i++) {
        entry = name->entries->data[i];
        n = func_L39_004E0C88(entry->object);
        if ((n == 0) || ((attribute = func_L39_004E0B10(n)) == 0)) {
            func_L39_004D9CA0(tmp_buf, sizeof(tmp_buf), entry->object);
            attribute = tmp_buf;
        }
        name_len = func_00120884(attribute);

        type = entry->value->type;
        num = entry->value->length;
        bytes = entry->value->data;

        if ((type == 27) && ((num % 4) == 0)) {
            keep_byte[0] = keep_byte[1] = keep_byte[2] = keep_byte[3] = 0;
            for (j = 0; j < num; j++)
                if (bytes[j] != 0) keep_byte[j & 3] = 1;

            if (keep_byte[0] | keep_byte[1] | keep_byte[2])
                keep_byte[0] = keep_byte[1] = keep_byte[2] = keep_byte[3] = 1;
            else {
                keep_byte[0] = keep_byte[1] = keep_byte[2] = 0;
                keep_byte[3] = 1;
            }
        } else
            keep_byte[0] = keep_byte[1] = keep_byte[2] = keep_byte[3] = 1;

        for (value_len = j = 0; j < num; j++) {
            if (!keep_byte[j & 3]) continue;
            value_len++;
            if ((bytes[j] < ' ') || (bytes[j] > '~')) value_len += 3;
        }

        offset = total_len;
        total_len += 1 + name_len + 1 + value_len;
        if (growable != 0) {
            if (!func_L39_004DB1C0(growable, total_len + 1)) goto err;
            cursor = &(growable->data[offset]);
        } else if (total_len > len) {
            break;
        } else
            cursor = &(buf[offset]);
        *(cursor++) = '/';
        func_0011D380(cursor, attribute, (unsigned int)name_len);
        cursor += name_len;
        *(cursor++) = '=';

        bytes = entry->value->data;

        for (j = 0; j < num; j++) {
            if (!keep_byte[j & 3]) continue;
            n = bytes[j];
            if ((n < ' ') || (n > '~')) {
                *(cursor++) = '\\';
                *(cursor++) = 'x';
                *(cursor++) = D_L39_00465830[(n >> 4) & 0x0f];
                *(cursor++) = D_L39_00465830[n & 0x0f];
            } else
                *(cursor++) = n;
        }
        *cursor = '\0';
    }
    if (growable != 0) {
        cursor = growable->data;
        func_L39_004BEF28(growable);
    } else
        cursor = buf;
    return cursor;
err:
    func_L39_004BC6C8(11, 0xE6, 0x21, 0, 0);
    if (growable != 0) func_L39_004DB168(growable);
    return 0;
}
/* localdecomp:end func_L39_004CC810 */
