#include "common.h"

typedef struct { int n; int *items; } L;

/* localdecomp:start func_L39_004DEB90 */
extern void func_L39_004E0698(s32);

/* evp_cleanup: Remove the registered digest and cipher names. */
void func_L39_004DEB90(void) {
    func_L39_004E0698(2);
    func_L39_004E0698(1);
}
/* localdecomp:end func_L39_004DEB90 */

LINKER_REMNANT("asm/levels", func_L39_004DEBB0);

/* localdecomp:start func_L39_004DEBB8 */
extern s32 func_L39_004E0490(void *, s32, void *);

/* evp_add_digest_alias: Register alias for digest name using the alias flag and return the
 * registry status. */
s32 func_L39_004DEBB8(void *name, void *alias) {
    return func_L39_004E0490(alias, 0x8001, name);
}
/* localdecomp:end func_L39_004DEBB8 */

LINKER_REMNANT("asm/levels", func_L39_004DEBE0);

/* localdecomp:start func_L39_004DEBF0 */
extern void func_L39_004BEF28(void *);

/* crypto_free_ex_index: Free the callback record for an extension index if entry exists. */
void func_L39_004DEBF0(void *entry) {
    if (entry != 0) {
        func_L39_004BEF28(entry);
    }
}
/* localdecomp:end func_L39_004DEBF0 */

/* localdecomp:start func_L39_004DEC08 */
typedef struct CryptoSetExIndexView_004DEC08 {
    long argl;
    void *argp;
    void *new_func;
    void *free_func;
    void *dup_func;
} CryptoSetExIndexView_004DEC08;

extern L *func_L39_004CC228(int);
extern void func_L39_004BC6C8(int, int, int, int, int);
extern int func_L39_004CC3E0(L *, int);
extern void *func_L39_004BEED8_004DEC08(s32);
extern void func_L39_004BEF28(void *);

/* crypto_set_ex_index: Install the new, duplicate and free callbacks with argl and argp at idx
 * in methods. Return the registration result. */
int func_L39_004DEC08(int idx, L **methods, long argl, void *argp, void *new_func, void *dup_func, void *free_func) {
    int status = -1;
    CryptoSetExIndexView_004DEC08 *entry;

    if (*methods == 0) {
        *methods = func_L39_004CC228(0);
    }
    if (*methods == 0) {
        func_L39_004BC6C8(0x26, 0x64, 0x21, 0, 0);
        goto err;
    }
    entry = func_L39_004BEED8_004DEC08(sizeof(CryptoSetExIndexView_004DEC08));
    if (entry == 0) {
        func_L39_004BC6C8(0x26, 0x64, 0x21, 0, 0);
        goto err;
    }
    entry->argl = argl;
    entry->argp = argp;
    entry->new_func = new_func;
    entry->dup_func = dup_func;
    entry->free_func = free_func;
    while ((*methods)->n <= idx) {
        if (!func_L39_004CC3E0(*methods, 0)) {
            func_L39_004BC6C8(0x26, 0x64, 0x21, 0, 0);
            func_L39_004BEF28(entry);
            goto err;
        }
    }
    (*methods)->items[idx] = (int)entry;
    status = idx;
err:
    return status;
}
/* localdecomp:end func_L39_004DEC08 */

/* localdecomp:start func_L39_004DED48 */
extern L *func_L39_004CC228(int);
extern void func_L39_004BC6C8(int, int, int, int, int);
extern int func_L39_004CC3E0(L *, int);

/* crypto_set_ex_data: Extend the extra data stack as needed and store value at idx. Return 1 on
 * success or zero on failure. */
int func_L39_004DED48(L **data, int idx, int value) {
    int i;
    if (*data == 0) {
        *data = func_L39_004CC228(0);
        if (*data == 0) {
            func_L39_004BC6C8(0x26, 0x65, 0x21, 0, 0);
            return 0;
        }
    }
    if (idx < 0) idx = 0;
    for (i = (*data)->n; i <= idx; i++) {
        if (!func_L39_004CC3E0(*data, 0)) {
            func_L39_004BC6C8(0x26, 0x65, 0x21, 0, 0);
            return 0;
        }
    }
    (*data)->items[idx] = value;
    return 1;
}
/* localdecomp:end func_L39_004DED48 */

/* localdecomp:start func_L39_004DEE38 */
/* crypto_get_ex_data: Return the extra value at idx or null if data has no such entry. */
int func_L39_004DEE38(L **data, int idx) {
    L *entries = *data;
    if (entries == 0 || idx >= entries->n) return 0;
    return entries->items[idx];
}
/* localdecomp:end func_L39_004DEE38 */

/* localdecomp:start func_L39_004DEE70 */
typedef struct {
    long argl;
    s32 argp;
    s32 pad;
    void (*free_func)(s32, s32, L **, s32, long, s32);
} ExtraDataMethod_004DEE70;
typedef struct { s32 n; ExtraDataMethod_004DEE70 **items; } ExtraDataMethods_004DEE70;
extern void func_L39_004CC538(L *);

/* crypto_free_ex_data: Run the indexed destructors in list for obj and release its extra data
 * stack. */
void func_L39_004DEE70(ExtraDataMethods_004DEE70 *list, s32 obj, L **data) {
    s32 i;
    s32 count;
    ExtraDataMethod_004DEE70 *entry;

    if (list != 0) {
        count = list->n;
        for (i = 0; i < count; i++) {
            entry = list->items[i];
            if (entry != 0 && entry->free_func != 0) {
                entry->free_func(obj, func_L39_004DEE38(data, i), data, i, entry->argl, entry->argp);
            }
        }
    }
    if (*data != 0) {
        func_L39_004CC538(*data);
        *data = 0;
    }
}
/* localdecomp:end func_L39_004DEE70 */

/* localdecomp:start func_L39_004DEF48 */
/* CRYPTO_new_ex_data */
typedef struct {
    long argl;
    s32 argp;
    void (*new_func)(void *, s32, L **, s32, long, s32);
} ExtraDataMethod_004DEF48;
typedef struct { s32 n; ExtraDataMethod_004DEF48 **items; } ExtraDataMethods_004DEF48;

/* crypto_new_ex_data: Initialize the extra data stack for obj and invoke the registered new
 * callbacks in methods. */
void func_L39_004DEF48(ExtraDataMethods_004DEF48 *methods, void *obj, L **data) {
    s32 i;
    s32 count;
    ExtraDataMethod_004DEF48 *entry;

    *data = 0;
    if (methods != 0) {
        count = methods->n;
        for (i = 0; i < count; i++) {
            entry = methods->items[i];
            if (entry != 0 && entry->new_func != 0) {
                entry->new_func(obj, func_L39_004DEE38(data, i), data, i, entry->argl, entry->argp);
            }
        }
    }
}
/* localdecomp:end func_L39_004DEF48 */

/* localdecomp:start func_L39_004DF010 */
typedef struct {
    void *method;
    void *digest;
    void *inner;
    void *outer;
    char _p10[0x48];
} HmacCtxNewView_004DF010;
extern HmacCtxNewView_004DF010 *func_L39_004BEED8(s32);
extern void func_0011D534(void *, s32, s32);
extern void *func_L39_004DE940(void);
extern void func_L39_004DE9B8(void *);

/* hmac_ctx_new: Return an HMAC context with working, inner and outer digests or null on
 * allocation failure. */
HmacCtxNewView_004DF010 *func_L39_004DF010(void) {
    HmacCtxNewView_004DF010 *ctx = func_L39_004BEED8(0x58);
    if (ctx != 0) {
        func_0011D534(ctx, 0, 0x58);
        if ((ctx->digest = func_L39_004DE940()) != 0
            && (ctx->inner = func_L39_004DE940()) != 0
            && (ctx->outer = func_L39_004DE940()) != 0) {
            return ctx;
        }
        if (ctx->digest != 0) func_L39_004DE9B8(ctx->digest);
        if (ctx->inner != 0) func_L39_004DE9B8(ctx->inner);
        if (ctx->outer != 0) func_L39_004DE9B8(ctx->outer);
        func_L39_004BC6C8(24, 100, 33, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L39_004DF010 */

/* localdecomp:start func_L39_004DF0E0 */
/* frees func_L39_004DF010's object: its three members, then clears it (0x58 bytes) and frees it */
/* hmac_ctx_free: Free the three digest contexts and the HMAC wrapper ctx. */
void func_L39_004DF0E0(HmacCtxNewView_004DF010 *ctx) {
    if (ctx->digest != 0) func_L39_004DE9B8(ctx->digest);
    if (ctx->inner != 0) func_L39_004DE9B8(ctx->inner);
    if (ctx->outer != 0) func_L39_004DE9B8(ctx->outer);
    func_0011D534(ctx, 0, 0x58);
    func_L39_004BEF28(ctx);
}
/* localdecomp:end func_L39_004DF0E0 */
