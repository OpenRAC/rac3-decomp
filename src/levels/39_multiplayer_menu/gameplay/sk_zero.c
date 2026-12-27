#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_004CC440 */
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ void *items;
} SkZeroStack;
extern void *mp_memset(void *, s32, u32);

/* Clear the used slots of stack and reset its count without releasing the items. */
void sk_zero(SkZeroStack *stack) {
    if (stack != 0 && stack->count > 0) {
        mp_memset(stack->items, 0, stack->count * 4);
        stack->count = 0;
    }
}
/* localdecomp:end func_L39_004CC440 */

/* localdecomp:start func_L39_004CC480 */
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ void **items;
} SkClearStack;
/* Call release on each non-null item and empty stack. */
void sk_clear_items(SkClearStack *stack, void (*release)(void *)) {
    s32 i;
    if (stack != 0) {
        for (i = 0; i < stack->count; i++) {
            if (stack->items[i] != 0) {
                release(stack->items[i]);
            }
        }
        sk_zero((void *)stack);
    }
}
/* localdecomp:end func_L39_004CC480 */

/* localdecomp:start func_L39_004CC510 */
extern void sk_clear_items();
extern void sk_free(void *);

/* Call release on the items of stack, then free the stack itself. */
void sk_pop_free(void *stack, void (*release)(void *)) {
    /* Release the values before their container. */
    sk_clear_items(stack, release);
    sk_free(stack);
}
/* localdecomp:end func_L39_004CC510 */

/* localdecomp:start func_L39_004CC538 */
typedef struct {
    /* 0x00 */ void *count;
    /* 0x04 */ void *items;
} SkFreeStack;
extern void CRYPTO_free(void *);

/* Release the item array and stack container. The caller owns the items. */
void sk_free(void *stack_arg) {
    SkFreeStack *stack = stack_arg;
    if (stack != 0) {
        if (stack->items != 0) {
            CRYPTO_free(stack->items);
        }
        CRYPTO_free(stack);
    }
}
/* localdecomp:end func_L39_004CC538 */

/* localdecomp:start func_L39_004CC588 */
extern void *TLSv1_client_method(void);

/* Return the TLS 1.0 client method for version 0x301 or null. */
void *tls1_client_method_for_version(s32 version) {
    void *method;
    if (version == 0x301) {
        method = TLSv1_client_method();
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
} Tls1MethodTable;

extern s32 tls1_client_first_call __attribute__((section(".data")));
extern Tls1MethodTable tls1_client_methods;
extern void *tls1_base_method(void);
extern s32 ssl3_connect(void *);
extern void *tls1_client_method_for_version(s32);

/* OpenSSL's TLSv1_client_method */
/* Build the TLS client method once with the SSLv3 handshake driver and return it. */
void *TLSv1_client_method(void) {
    if (tls1_client_first_call) {
        tls1_client_first_call = 0;
        tls1_client_methods = *(Tls1MethodTable *)tls1_base_method();
        tls1_client_methods.ssl_connect = ssl3_connect;
        tls1_client_methods.get_ssl_method = tls1_client_method_for_version;
    }
    return &tls1_client_methods;
}
/* localdecomp:end func_L39_004CC5B8 */

/* localdecomp:start func_L39_004CC710 */
/* Return the two-hour TLS session timeout in seconds. */
s32 tls1_default_timeout(void) {
    return 7200;
}
/* localdecomp:end func_L39_004CC710 */

/* localdecomp:start func_L39_004CC718 */
extern char tls1_common_methods[];

/* Return the common TLS 1.0 protocol method table. */
void *tls1_base_method(void) {
    return tls1_common_methods;
}
/* localdecomp:end func_L39_004CC718 */

/* localdecomp:start func_L39_004CC728 */
typedef struct Tls1NewSsl Tls1NewSsl;
typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ void (*clear)(Tls1NewSsl *);
} Tls1NewMethod;
struct Tls1NewSsl {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ Tls1NewMethod *vt;
};
extern s32 ssl3_new(Tls1NewSsl *);

/*
 * Allocate SSLv3 record state and apply the TLS reset method to ssl. Return 1 on success or zero.
 */
s32 tls1_new(Tls1NewSsl *ssl) {
    if (ssl3_new(ssl) == 0) {
        return 0;
    }
    ssl->vt->clear(ssl);
    return 1;
}
/* localdecomp:end func_L39_004CC728 */

/* localdecomp:start func_L39_004CC770 */
extern void ssl3_free(void *);
/* Release the SSLv3 record state used by the TLS connection ssl. */
void tls1_free(void *ssl) { ssl3_free(ssl); }
/* localdecomp:end func_L39_004CC770 */

/* localdecomp:start func_L39_004CC778 */
/* OpenSSL t1_lib.c's tls1_clear: ssl3_clear(s), then s->version = TLS1_VERSION */
typedef struct Tls1ClearSsl {
    s32 version;
} Tls1ClearSsl;

extern void ssl3_clear(Tls1ClearSsl *);

/* Clear the shared record state of ssl and restore the TLS 1.0 version. */
void tls1_clear(Tls1ClearSsl *ssl) {
    ssl3_clear(ssl);
    ssl->version = 0x301;
}
/* localdecomp:end func_L39_004CC778 */

/* localdecomp:start func_L39_004CC7A8 */
extern void ssl_set_clock_callback(s32);
extern void overlay_screen_set_word_94(s32);
extern void pause_menu_set_exit_action(s32);
extern void ssl_set_time_parser(s32);
extern void ssl_set_time_formatter(s32);
extern void ssl_time_read();
extern void ssl_time_offset();
extern void ssl_time_compare();
extern void ssl_time_decode();
extern void ssl_time_encode();

/* Install the SSL time conversion and comparison hooks. Return 1. */
s32 ssl_register_time_methods(void) {
    ssl_set_clock_callback((s32)ssl_time_read);
    overlay_screen_set_word_94((s32)ssl_time_offset);
    pause_menu_set_exit_action((s32)ssl_time_compare);
    ssl_set_time_parser((s32)ssl_time_decode);
    ssl_set_time_formatter((s32)ssl_time_encode);
    return 1;
}
/* localdecomp:end func_L39_004CC7A8 */

/* localdecomp:start func_L39_004CC800 */
typedef struct X509SubjectCertInfo {
    u8 pad0[0x14];
    s32 subject;
} X509SubjectCertInfo;

typedef struct X509SubjectCertificate {
    s32 pad0;
    X509SubjectCertInfo *cert_info;
} X509SubjectCertificate;

/* Return the subject name in the signed certificate information. */
s32 x509_subject_name(X509SubjectCertificate *certificate) {
    return certificate->cert_info->subject;
}
/* localdecomp:end func_L39_004CC800 */

/* localdecomp:start func_L39_004CC810 */
typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 type;
    /* 0x08 */ u8 *data;
} X509NameValue;
typedef struct {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ void *object;
    /* 0x08 */ X509NameValue *value;
} X509NameEntry;
typedef struct {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ X509NameStack *entries;
} X509NameRecord;
typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ char *data;
    /* 0x08 */ s32 max;
} X509OnelineBuffer;

extern char x509_name_null_label[];
extern char x509_name_hex_digits[];
extern void *buf_mem_new(void);
extern s32 buf_mem_grow(void *, s32);
extern void buf_mem_free(void *);
extern s32 OBJ_obj2nid(void *);
extern char *obj_nid2sn(s32);
extern s32 asn1_object_to_text(char *, s32, void *);
extern s32 mp_strlen(const char *);
extern void *mp_memcpy(void *, const void *, unsigned int);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* OpenSSL's X509_NAME_oneline */
/*
 * Render name as slash-separated attributes, escaping nonprinting bytes. Return buf or allocated
 * text if buf is null, or null on error.
 */
char *X509_NAME_oneline(X509NameRecord *name, char *buf, s32 len) {
    X509NameEntry *entry;
    s32 i;
    s32 n, offset, total_len, name_len, value_len, num, j, type;
    char *attribute;
    char *cursor;
    u8 *bytes;
    X509OnelineBuffer *growable = 0;
    s32 keep_byte[4];
    char tmp_buf[80];

    if (name == 0) {
        return x509_name_null_label;
    }
    if (buf == 0) {
        if ((growable = buf_mem_new()) == 0) goto err;
        if (!buf_mem_grow(growable, 200)) goto err;
        growable->data[0] = '\0';
        len = 200;
    }

    len--;
    total_len = 0;
    for (i = 0; i < name->entries->num; i++) {
        entry = name->entries->data[i];
        n = OBJ_obj2nid(entry->object);
        if ((n == 0) || ((attribute = obj_nid2sn(n)) == 0)) {
            asn1_object_to_text(tmp_buf, sizeof(tmp_buf), entry->object);
            attribute = tmp_buf;
        }
        name_len = mp_strlen(attribute);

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
            if (!buf_mem_grow(growable, total_len + 1)) goto err;
            cursor = &(growable->data[offset]);
        } else if (total_len > len) {
            break;
        } else
            cursor = &(buf[offset]);
        *(cursor++) = '/';
        mp_memcpy(cursor, attribute, (unsigned int)name_len);
        cursor += name_len;
        *(cursor++) = '=';

        bytes = entry->value->data;

        for (j = 0; j < num; j++) {
            if (!keep_byte[j & 3]) continue;
            n = bytes[j];
            if ((n < ' ') || (n > '~')) {
                *(cursor++) = '\\';
                *(cursor++) = 'x';
                *(cursor++) = x509_name_hex_digits[(n >> 4) & 0x0f];
                *(cursor++) = x509_name_hex_digits[n & 0x0f];
            } else
                *(cursor++) = n;
        }
        *cursor = '\0';
    }
    if (growable != 0) {
        cursor = growable->data;
        CRYPTO_free(growable);
    } else
        cursor = buf;
    return cursor;
err:
    ERR_put_error(11, 0xE6, 0x21, 0, 0);
    if (growable != 0) buf_mem_free(growable);
    return 0;
}
/* localdecomp:end func_L39_004CC810 */
