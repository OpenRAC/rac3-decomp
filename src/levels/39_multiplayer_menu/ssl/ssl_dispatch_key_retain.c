#include "common.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 D_L39_00443498[];
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004BC4B0 */
extern s32 D_L39_00443498[];
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* ssl_dispatch_key_retain: Retain key through the registered callback or report a missing
 * callback. */
void func_L39_004BC4B0(void *key) {
    if (D_L39_00443498[0] != 0) {
        ((void (*)(void *))D_L39_00443498[0])(key);
    } else {
        func_L39_004BC6C8(26, 136, 14, 0, 0);
    }
}
/* localdecomp:end func_L39_004BC4B0 */

/* localdecomp:start func_L39_004BC4F8 */
/* the name of an X.520 attribute (2.5.4.n, DER 55 04 n): flag != 0 gives the short name, 0 the long one */
extern char D_L39_004751C0[];
extern char D_L39_004751D0[];
extern char D_L39_004751D8[];
extern char D_L39_004751E0[];
extern char D_L39_004751E8[];
extern char D_L39_004751F8[];
extern char D_L39_00475200[];
extern char D_L39_00475210[];
extern char D_L39_00475218[];
extern char D_L39_00475228[];
extern char D_L39_00475230[];
extern char D_L39_00475248[];
extern char D_L39_00475250[];
extern char D_L39_00475268[];
extern char D_L39_00475270[];
extern char D_L39_00475288[];
extern char D_L39_00475290[];
extern char D_L39_00475298[];
extern char D_L39_004752A0[];
extern char D_L39_004752B0[];
extern char D_L39_004752B8[];
extern char D_L39_004752C8[];
extern char D_L39_004752D0[];
extern char D_L39_004752E0[];
extern char D_L39_004752E8[];
extern char D_L39_00475300[];

/* x509_attribute_label: Return the short or long label for a three-byte X.520 attribute
 * identifier, or null if unknown. */
char *func_L39_004BC4F8(u8 *oid, s32 length, s32 short_name) {
    if (length != 3) {
        return 0;
    }
    if (oid[0] != 0x55 || oid[1] != 4) {
        return 0;
    }
    switch (oid[2]) {
    case 3:
        return short_name == 0 ? D_L39_004751C0 : D_L39_004751D0;
    case 4:
        return short_name == 0 ? D_L39_004751D8 : D_L39_004751E0;
    case 5:
        return short_name == 0 ? D_L39_004751E8 : D_L39_004751F8;
    case 6:
        return short_name == 0 ? D_L39_00475200 : D_L39_00475210;
    case 7:
        return short_name == 0 ? D_L39_00475218 : D_L39_00475228;
    case 8:
        return short_name == 0 ? D_L39_00475230 : D_L39_00475248;
    case 10:
        return short_name == 0 ? D_L39_00475250 : D_L39_00475268;
    case 11:
        return short_name == 0 ? D_L39_00475270 : D_L39_00475288;
    case 12:
        return short_name == 0 ? D_L39_00475290 : D_L39_00475298;
    case 13:
        return short_name == 0 ? D_L39_004752A0 : D_L39_004752B0;
    case 42:
        return short_name == 0 ? D_L39_004752B8 : D_L39_004752C8;
    case 43:
        return short_name == 0 ? D_L39_004752D0 : D_L39_004752E0;
    case 45:
        return short_name == 0 ? D_L39_004752E8 : D_L39_00475300;
    }
    return 0;
}
/* localdecomp:end func_L39_004BC4F8 */

/* localdecomp:start func_L39_004BC6C8 */
/* OpenSSL's ERR_put_error (err.c), with the file name cut after its last '/' */
typedef struct ERR_STATE_004BC6C8 {
    unsigned long pid;
    unsigned long err_buffer[16];
    char *err_data[16];
    s32 err_data_flags[16];
    const char *err_file[16];
    s32 err_line[16];
    s32 top;
    s32 bottom;
} ERR_STATE_004BC6C8;

extern void *func_L39_004BC8B0(void);
extern void func_L39_004BEF28(void *);

/* ERR_put_error: Pack lib, func and reason into the thread error ring. Record the basename of
 * file and the line number. */
s32 func_L39_004BC6C8(s32 lib, s32 func, s32 reason, s32 file, s32 line) {
    ERR_STATE_004BC6C8 *state;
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

    state = func_L39_004BC8B0();
    state->top = (state->top + 1) % 16;
    /* Discard the oldest entry when the ring wraps. */
    if (state->top == state->bottom) {
        state->bottom = (state->bottom + 1) % 16;
    }
    state->err_buffer[state->top] = ((unsigned long)(lib & 0xFF) << 24) | ((unsigned long)(func & 0xFFF) << 12) | ((unsigned long)(reason & 0xFFF));
    state->err_file[state->top] = (const char *)file;
    state->err_line[state->top] = line;
    if (state->err_data[state->top] != 0 && (state->err_data_flags[state->top] & 1)) {
        func_L39_004BEF28(state->err_data[state->top]);
        state->err_data[state->top] = 0;
    }
    state->err_data_flags[state->top] = 0;
}
/* localdecomp:end func_L39_004BC6C8 */

/* localdecomp:start func_L39_004BC880 */
/* err_thread_hash: Return a hash of the thread ID for the error table. */
s64 func_L39_004BC880(s64 *thread) {
    return *thread * 13;
}
/* localdecomp:end func_L39_004BC880 */

/* localdecomp:start func_L39_004BC898 */
/* err_thread_compare: Return the difference between two error records' thread IDs. */
s32 func_L39_004BC898(s64 *left, s64 *right) {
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

typedef struct ErrorGlobals_004BC8B0 {
    u8 pad0[8];
    void *thread_hash;
} ErrorGlobals_004BC8B0;

extern ErrorGlobals_004BC8B0 *func_L39_004DBA08(void);
extern s64 func_L39_004BEDB0(void);
extern s32 func_L39_004BECC0(s32, s32, char *, s32);
extern void *func_L39_004BCA88(void *, void *);
extern void *func_L39_004BCDE0(void *, void *);
extern void *func_L39_004BEED8(s32);
extern void *func_L39_004BCC38(void *, void *);
extern void func_L39_004DDFC8(void *);
extern s64 func_L39_004BC880(s64 *);
extern s32 func_L39_004BC898(s64 *, s64 *);
extern char D_L39_004753C0[];
extern ErrorState_004BC8B0 D_L39_004434A0;

/* ERR_get_state: Find or allocate the current thread's error ring. Return the shared fallback if
 * allocation fails. */
void *func_L39_004BC8B0(void) {
    ErrorState_004BC8B0 *state = 0;
    ErrorState_004BC8B0 lookup;
    ErrorState_004BC8B0 *tmpp;
    ErrorGlobals_004BC8B0 *globals;
    s32 i;
    unsigned long pid;

    globals = func_L39_004DBA08();
    pid = func_L39_004BEDB0();

    func_L39_004BECC0(5, 1, D_L39_004753C0, 0x2AE);
    if (globals->thread_hash == 0) {
        func_L39_004BECC0(6, 1, D_L39_004753C0, 0x2B5);
        func_L39_004BECC0(9, 1, D_L39_004753C0, 0x2B6);
        if (globals->thread_hash == 0) {
            globals->thread_hash = func_L39_004BCA88(func_L39_004BC880, func_L39_004BC898);
            func_L39_004BECC0(10, 1, D_L39_004753C0, 0x2BC);
            if (globals->thread_hash == 0) {
                return &D_L39_004434A0;
            }
        } else {
            func_L39_004BECC0(10, 1, D_L39_004753C0, 0x2C9);
        }
    } else {
        lookup.pid = pid;
        state = func_L39_004BCDE0(globals->thread_hash, &lookup);
        func_L39_004BECC0(6, 1, D_L39_004753C0, 0x2D4);
    }

    if (state == 0) {
        state = func_L39_004BEED8(sizeof(ErrorState_004BC8B0));
        if (state == 0) {
            return &D_L39_004434A0;
        }
        state->pid = pid;
        state->top = 0;
        state->bottom = 0;
        for (i = 0; i < 16; i++) {
            state->err_data[i] = 0;
            state->err_data_flags[i] = 0;
        }
        func_L39_004BECC0(9, 1, D_L39_004753C0, 0x2EA);
        tmpp = func_L39_004BCC38(globals->thread_hash, state);
        func_L39_004BECC0(10, 1, D_L39_004753C0, 0x2F1);
        if (tmpp != 0) {
            func_L39_004DDFC8(tmpp);
        }
    }
    return state;
}
/* localdecomp:end func_L39_004BC8B0 */
