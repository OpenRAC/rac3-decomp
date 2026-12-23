#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 ssl_key_retain_hook[];
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004BC4B0 */
extern s32 ssl_key_retain_hook[];
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_dispatch_key_retain: Retain key through the registered callback or report a missing
 * callback. */
void ssl_dispatch_key_retain(void *key) {
    if (ssl_key_retain_hook[0] != 0) {
        ((void (*)(void *))ssl_key_retain_hook[0])(key);
    } else {
        ERR_put_error(26, 136, 14, 0, 0);
    }
}
/* localdecomp:end func_L39_004BC4B0 */

/* localdecomp:start func_L39_004BC4F8 */
/* the name of an X.520 attribute (2.5.4.n, DER 55 04 n): flag != 0 gives the short name, 0 the long one */
extern char x509_common_name_long_label[];
extern char x509_common_name_short_label[];
extern char x509_surname_long_label[];
extern char x509_surname_short_label[];
extern char x509_serial_number_long_label[];
extern char x509_serial_number_short_label[];
extern char x509_country_long_label[];
extern char x509_country_short_label[];
extern char x509_locality_long_label[];
extern char x509_locality_short_label[];
extern char x509_state_long_label[];
extern char x509_state_short_label[];
extern char x509_organization_long_label[];
extern char x509_organization_short_label[];
extern char x509_organizational_unit_long_label[];
extern char x509_organizational_unit_short_label[];
extern char x509_title_long_label[];
extern char x509_title_short_label[];
extern char x509_description_long_label[];
extern char x509_description_short_label[];
extern char x509_given_name_long_label[];
extern char x509_given_name_short_label[];
extern char x509_initials_long_label[];
extern char x509_initials_short_label[];
extern char x509_unique_identifier_long_label[];
extern char x509_unique_identifier_short_label[];

/* x509_attribute_label: Return the short or long label for a three-byte X.520 attribute
 * identifier, or null if unknown. */
char *x509_attribute_label(u8 *oid, s32 length, s32 short_name) {
    if (length != 3) {
        return 0;
    }
    if (oid[0] != 0x55 || oid[1] != 4) {
        return 0;
    }
    switch (oid[2]) {
    case 3:
        return short_name == 0 ? x509_common_name_long_label : x509_common_name_short_label;
    case 4:
        return short_name == 0 ? x509_surname_long_label : x509_surname_short_label;
    case 5:
        return short_name == 0 ? x509_serial_number_long_label : x509_serial_number_short_label;
    case 6:
        return short_name == 0 ? x509_country_long_label : x509_country_short_label;
    case 7:
        return short_name == 0 ? x509_locality_long_label : x509_locality_short_label;
    case 8:
        return short_name == 0 ? x509_state_long_label : x509_state_short_label;
    case 10:
        return short_name == 0 ? x509_organization_long_label : x509_organization_short_label;
    case 11:
        return short_name == 0 ? x509_organizational_unit_long_label : x509_organizational_unit_short_label;
    case 12:
        return short_name == 0 ? x509_title_long_label : x509_title_short_label;
    case 13:
        return short_name == 0 ? x509_description_long_label : x509_description_short_label;
    case 42:
        return short_name == 0 ? x509_given_name_long_label : x509_given_name_short_label;
    case 43:
        return short_name == 0 ? x509_initials_long_label : x509_initials_short_label;
    case 45:
        return short_name == 0 ? x509_unique_identifier_long_label : x509_unique_identifier_short_label;
    }
    return 0;
}
/* localdecomp:end func_L39_004BC4F8 */

/* localdecomp:start func_L39_004BC6C8 */
/* OpenSSL's ERR_put_error (err.c), with the file name cut after its last '/' */
typedef struct ErrQueueState {
    unsigned long pid;
    unsigned long err_buffer[16];
    char *err_data[16];
    s32 err_data_flags[16];
    const char *err_file[16];
    s32 err_line[16];
    s32 top;
    s32 bottom;
} ErrQueueState;

extern void *ERR_get_state(void);
extern void CRYPTO_free(void *);

/* ERR_put_error: Pack lib, func and reason into the thread error ring. Record the basename of
 * file and the line number. */
s32 ERR_put_error(s32 lib, s32 func, s32 reason, s32 file, s32 line) {
    ErrQueueState *state;
    const char *basename;
    s32 i;

    if (file != 0) {
        basename = (const char *)file;
        i = 0;
        while (((const char *)file)[i] != 0) {
            if (((const char *)file)[i] == '/') {
                basename = &((const char *)file)[i + 1];
            }
            i++;
        }
        file = (s32)basename;
    }

    state = ERR_get_state();
    state->top = (state->top + 1) % 16;
    /* Discard the oldest entry when the ring wraps. */
    if (state->top == state->bottom) {
        state->bottom = (state->bottom + 1) % 16;
    }
    state->err_buffer[state->top] = ((unsigned long)(lib & 0xFF) << 24) | ((unsigned long)(func & 0xFFF) << 12) | ((unsigned long)(reason & 0xFFF));
    state->err_file[state->top] = (const char *)file;
    state->err_line[state->top] = line;
    if (state->err_data[state->top] != 0 && (state->err_data_flags[state->top] & 1)) {
        CRYPTO_free(state->err_data[state->top]);
        state->err_data[state->top] = 0;
    }
    state->err_data_flags[state->top] = 0;
}
/* localdecomp:end func_L39_004BC6C8 */

/* localdecomp:start func_L39_004BC880 */
/* err_thread_hash: Return a hash of the thread ID for the error table. */
s64 err_thread_hash(s64 *thread) {
    return *thread * 13;
}
/* localdecomp:end func_L39_004BC880 */

/* localdecomp:start func_L39_004BC898 */
/* err_thread_compare: Return the difference between two error records' thread IDs. */
s32 err_thread_compare(s64 *left, s64 *right) {
    return *left - *right;
}
/* localdecomp:end func_L39_004BC898 */

/* localdecomp:start func_L39_004BC8B0 */
/* OpenSSL's ERR_get_state (err.c): CRYPTO_thread_id, CRYPTO_lock, lh_new, lh_retrieve, Malloc, lh_insert, ERR_STATE_free */
typedef struct ErrorState_004BC8B0 {
    unsigned long pid;
    unsigned long err_buffer[16];
    char *err_data[16];
    s32 err_data_flags[16];
    const char *err_file[16];
    s32 err_line[16];
    s32 top;
    s32 bottom;
} ErrorState_004BC8B0;

typedef struct ErrGlobals {
    u8 pad0[8];
    void *thread_hash;
} ErrGlobals;

extern ErrGlobals *crypto_get_globals(void);
extern s64 crypto_thread_id(void);
extern s32 crypto_lock(s32, s32, char *, s32);
extern void *lh_new(void *, void *);
extern void *lh_retrieve(void *, void *);
extern void *CRYPTO_malloc(s32);
extern void *lh_insert(void *, void *);
extern void ERR_STATE_free(void *);
extern s64 err_thread_hash(s64 *);
extern s32 err_thread_compare(s64 *, s64 *);
extern char err_thread_lock_source[];
extern ErrorState_004BC8B0 err_fallback_state;

/* ERR_get_state: Find or allocate the current thread's error ring. Return the shared fallback if
 * allocation fails. */
void *ERR_get_state(void) {
    ErrorState_004BC8B0 *state = 0;
    ErrorState_004BC8B0 lookup;
    ErrorState_004BC8B0 *tmpp;
    ErrGlobals *globals;
    s32 i;
    unsigned long pid;

    globals = crypto_get_globals();
    pid = crypto_thread_id();

    crypto_lock(5, 1, err_thread_lock_source, 0x2AE);
    if (globals->thread_hash == 0) {
        crypto_lock(6, 1, err_thread_lock_source, 0x2B5);
        crypto_lock(9, 1, err_thread_lock_source, 0x2B6);
        if (globals->thread_hash == 0) {
            globals->thread_hash = lh_new(err_thread_hash, err_thread_compare);
            crypto_lock(10, 1, err_thread_lock_source, 0x2BC);
            if (globals->thread_hash == 0) {
                return &err_fallback_state;
            }
        } else {
            crypto_lock(10, 1, err_thread_lock_source, 0x2C9);
        }
    } else {
        lookup.pid = pid;
        state = lh_retrieve(globals->thread_hash, &lookup);
        crypto_lock(6, 1, err_thread_lock_source, 0x2D4);
    }

    if (state == 0) {
        state = CRYPTO_malloc(sizeof(ErrorState_004BC8B0));
        if (state == 0) {
            return &err_fallback_state;
        }
        state->pid = pid;
        state->top = 0;
        state->bottom = 0;
        for (i = 0; i < 16; i++) {
            state->err_data[i] = 0;
            state->err_data_flags[i] = 0;
        }
        crypto_lock(9, 1, err_thread_lock_source, 0x2EA);
        tmpp = lh_insert(globals->thread_hash, state);
        crypto_lock(10, 1, err_thread_lock_source, 0x2F1);
        if (tmpp != 0) {
            ERR_STATE_free(tmpp);
        }
    }
    return state;
}
/* localdecomp:end func_L39_004BC8B0 */
