#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/crypto/evp_cleanup.h"

typedef struct { int n; int *items; } L;

/* localdecomp:start func_L39_004DEB90 */
extern void OBJ_NAME_cleanup(s32);

/* evp_cleanup: Remove the registered digest and cipher names. */
void evp_cleanup(void) {
    OBJ_NAME_cleanup(2);
    OBJ_NAME_cleanup(1);
}
/* localdecomp:end func_L39_004DEB90 */

LINKER_REMNANT("asm/levels", func_L39_004DEBB0);

/* localdecomp:start func_L39_004DEBB8 */
extern s32 OBJ_NAME_add(void *, s32, void *);

/* evp_add_digest_alias: Register alias for digest name using the alias flag and return the
 * registry status. */
s32 evp_add_digest_alias(void *name, void *alias) {
    return OBJ_NAME_add(alias, 0x8001, name);
}
/* localdecomp:end func_L39_004DEBB8 */

LINKER_REMNANT("asm/levels", func_L39_004DEBE0);

/* localdecomp:start func_L39_004DEBF0 */
extern void CRYPTO_free(void *);

/* crypto_free_ex_index: Free the callback record for an extension index if entry exists. */
void crypto_free_ex_index(void *entry) {
    if (entry != 0) {
        CRYPTO_free(entry);
    }
}
/* localdecomp:end func_L39_004DEBF0 */

/* localdecomp:start func_L39_004DEC08 */
typedef struct ExDataCallbackRecord {
    long argl;
    void *argp;
    void *new_func;
    void *free_func;
    void *dup_func;
} ExDataCallbackRecord;

extern L *sk_new(int);
extern void ERR_put_error(int, int, int, int, int);
extern int sk_push(L *, int);
extern void *CRYPTO_malloc_004DEC08(s32);
extern void CRYPTO_free(void *);

/* crypto_set_ex_index: Install the new, duplicate and free callbacks with argl and argp at idx
 * in methods. Return the registration result. */
int crypto_set_ex_index(int idx, L **methods, long argl, void *argp, void *new_func, void *dup_func, void *free_func) {
    int status = -1;
    ExDataCallbackRecord *entry;

    if (*methods == 0) {
        *methods = sk_new(0);
    }
    if (*methods == 0) {
        ERR_put_error(0x26, 0x64, 0x21, 0, 0);
        goto err;
    }
    entry = CRYPTO_malloc_004DEC08(sizeof(ExDataCallbackRecord));
    if (entry == 0) {
        ERR_put_error(0x26, 0x64, 0x21, 0, 0);
        goto err;
    }
    entry->argl = argl;
    entry->argp = argp;
    entry->new_func = new_func;
    entry->dup_func = dup_func;
    entry->free_func = free_func;
    while ((*methods)->n <= idx) {
        if (!sk_push(*methods, 0)) {
            ERR_put_error(0x26, 0x64, 0x21, 0, 0);
            CRYPTO_free(entry);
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
extern L *sk_new(int);
extern void ERR_put_error(int, int, int, int, int);
extern int sk_push(L *, int);

/* crypto_set_ex_data: Extend the extra data stack as needed and store value at idx. Return 1 on
 * success or zero on failure. */
int crypto_set_ex_data(L **data, int idx, int value) {
    int i;
    if (*data == 0) {
        *data = sk_new(0);
        if (*data == 0) {
            ERR_put_error(0x26, 0x65, 0x21, 0, 0);
            return 0;
        }
    }
    if (idx < 0) idx = 0;
    for (i = (*data)->n; i <= idx; i++) {
        if (!sk_push(*data, 0)) {
            ERR_put_error(0x26, 0x65, 0x21, 0, 0);
            return 0;
        }
    }
    (*data)->items[idx] = value;
    return 1;
}
/* localdecomp:end func_L39_004DED48 */

/* localdecomp:start func_L39_004DEE38 */
/* crypto_get_ex_data: Return the extra value at idx or null if data has no such entry. */
int crypto_get_ex_data(L **data, int idx) {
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
} ExDataFreeCallback;
typedef struct { s32 n; ExDataFreeCallback **items; } ExDataFreeCallbackList;
extern void sk_free(L *);

/* crypto_free_ex_data: Run the indexed destructors in list for obj and release its extra data
 * stack. */
void crypto_free_ex_data(ExDataFreeCallbackList *list, s32 obj, L **data) {
    s32 i;
    s32 count;
    ExDataFreeCallback *entry;

    if (list != 0) {
        count = list->n;
        for (i = 0; i < count; i++) {
            entry = list->items[i];
            if (entry != 0 && entry->free_func != 0) {
                entry->free_func(obj, crypto_get_ex_data(data, i), data, i, entry->argl, entry->argp);
            }
        }
    }
    if (*data != 0) {
        sk_free(*data);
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
} ExDataNewCallback;
typedef struct { s32 n; ExDataNewCallback **items; } ExDataNewCallbackList;

/* crypto_new_ex_data: Initialize the extra data stack for obj and invoke the registered new
 * callbacks in methods. */
void crypto_new_ex_data(ExDataNewCallbackList *methods, void *obj, L **data) {
    s32 i;
    s32 count;
    ExDataNewCallback *entry;

    *data = 0;
    if (methods != 0) {
        count = methods->n;
        for (i = 0; i < count; i++) {
            entry = methods->items[i];
            if (entry != 0 && entry->new_func != 0) {
                entry->new_func(obj, crypto_get_ex_data(data, i), data, i, entry->argl, entry->argp);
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
} HmacDigestContexts;
extern HmacDigestContexts *CRYPTO_malloc(s32);
extern void mp_memset(void *, s32, s32);
extern void *evp_md_ctx_new(void);
extern void evp_md_ctx_free(void *);

/* hmac_ctx_new: Return an HMAC context with working, inner and outer digests or null on
 * allocation failure. */
HmacDigestContexts *hmac_ctx_new(void) {
    HmacDigestContexts *ctx = CRYPTO_malloc(0x58);
    if (ctx != 0) {
        mp_memset(ctx, 0, 0x58);
        if ((ctx->digest = evp_md_ctx_new()) != 0
            && (ctx->inner = evp_md_ctx_new()) != 0
            && (ctx->outer = evp_md_ctx_new()) != 0) {
            return ctx;
        }
        if (ctx->digest != 0) evp_md_ctx_free(ctx->digest);
        if (ctx->inner != 0) evp_md_ctx_free(ctx->inner);
        if (ctx->outer != 0) evp_md_ctx_free(ctx->outer);
        ERR_put_error(24, 100, 33, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L39_004DF010 */

/* localdecomp:start func_L39_004DF0E0 */
/* frees `hmac_ctx_new`'s object: its three members, then clears it (0x58 bytes) and frees it */
/* hmac_ctx_free: Free the three digest contexts and the HMAC wrapper ctx. */
void hmac_ctx_free(HmacDigestContexts *ctx) {
    if (ctx->digest != 0) evp_md_ctx_free(ctx->digest);
    if (ctx->inner != 0) evp_md_ctx_free(ctx->inner);
    if (ctx->outer != 0) evp_md_ctx_free(ctx->outer);
    mp_memset(ctx, 0, 0x58);
    CRYPTO_free(ctx);
}
/* localdecomp:end func_L39_004DF0E0 */
