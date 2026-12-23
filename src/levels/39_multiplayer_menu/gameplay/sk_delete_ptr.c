#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00505C60 */
typedef struct {
    s32 f0;
    s32 *f4;
} SkDeleteStack;

s32 sk_delete(s32, s32);

/* sk_delete_ptr: Removes the first element of a stack that equals a value, and returns it; returns 0 when it is not in the stack.
 * Parameters: arg0 the stack (count at +0, data at +4), arg1 the value. */
s32 sk_delete_ptr(SkDeleteStack *st, s32 p) {
    s32 num = st->f0;
    s32 i;

    for (i = 0; i < num; i++) {
        if (st->f4[i] == p) {
            return sk_delete((s32)st, i);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00505C60 */

/* localdecomp:start func_L39_00505CC0 */
typedef struct {
    s32 count;
    void **items;
} SslStack;

extern void *x509_subject_name(void *);
extern s32 x509_name_cmp(void *, void *);

/* stack_find_by_name: Walks a stack of objects and returns the first one whose name (`x509_subject_name` of the object) compares equal to key, or 0.
 * Parameters: list the stack, key the name. */
void *stack_find_by_name(SslStack *st, void *name) {
    s32 i;
    void *elem;

    for (i = 0; i < st->count; i++) {
        elem = st->items[i];
        if (x509_name_cmp(x509_subject_name(elem), name) == 0) {
            return elem;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00505CC0 */

/* localdecomp:start func_L39_00505D50 */
extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);

typedef struct X509Lookup X509Lookup;
typedef struct {
    s32 f0;
    s32 (*init)(X509Lookup *);
} X509LookupMethod;
struct X509Lookup {
    s32 f0;
    s32 f4;
    X509LookupMethod *type;
    s32 fC;
    s32 f10;
};

/* X509_LOOKUP_new: Creates a certificate lookup of the given method type and runs the method's init when it has one; frees it again when init fails.
 * Parameter type the lookup method. Returns the lookup, or 0. */
X509Lookup *X509_LOOKUP_new(X509LookupMethod *type) {
    X509Lookup *ctx = CRYPTO_malloc(sizeof(X509Lookup));

    if (ctx == 0) {
        return 0;
    }
    ctx->f0 = 0;
    ctx->f4 = 0;
    ctx->type = type;
    ctx->fC = 0;
    ctx->f10 = 0;
    if (type->init != 0 && type->init(ctx) == 0) {
        CRYPTO_free(ctx);
        return 0;
    }
    return ctx;
}
/* localdecomp:end func_L39_00505D50 */

/* localdecomp:start func_L39_00505DD0 */
/* the free of `X509_LOOKUP_new`'s object: the type's free hook (+8), then the memory */
typedef struct X509LookupFreeView X509LookupFreeView;
typedef struct {
    s32 f0;
    s32 (*init)(X509LookupFreeView *);
    void (*free)(X509LookupFreeView *);
} X509LookupFreeMethod;
struct X509LookupFreeView {
    s32 f0;
    s32 f4;
    X509LookupFreeMethod *type;
};

/* X509_LOOKUP_free: Frees a lookup: calls the method's free hook when it has one, then frees the memory. A null pointer is ignored.
 * Parameter o is the lookup. */
void X509_LOOKUP_free(X509LookupFreeView *ctx) {
    if (ctx == 0) {
        return;
    }
    if (ctx->type != 0 && ctx->type->free != 0) {
        ctx->type->free(ctx);
    }
    CRYPTO_free(ctx);
}
/* localdecomp:end func_L39_00505DD0 */

/* localdecomp:start func_L39_00505E28 */
typedef s32 (*Fn_00505E28)(void *);

typedef struct {
    u8 _p0[0x10];
    Fn_00505E28 f10;
} X509LookupInitMethod;

typedef struct {
    u8 _p0[8];
    X509LookupInitMethod *f8;
} X509LookupInitView;

/* X509_LOOKUP_init: Initialises a lookup through its method (init at +0x10). Returns 0 without a method, the method's result, or 1 when the method has no init.
 * Parameter arg0 is the lookup. */
s32 X509_LOOKUP_init(void *ctx) {
    X509LookupInitMethod *method = ((X509LookupInitView *)ctx)->f8;

    if (method == 0) {
        return 0;
    }
    if (method->f10 != 0) {
        return method->f10(ctx);
    }
    return 1;
}
/* localdecomp:end func_L39_00505E28 */

/* localdecomp:start func_L39_00505E68 */
typedef s32 (*Fn_00505E68)(void *);

/* X509_LOOKUP_shutdown: Shuts a lookup down through its method (shutdown at +0x14). Returns -1 without a method, the method's result, or 1 when the method has no shutdown.
 * Parameter arg0 is the lookup. */
s32 X509_LOOKUP_shutdown(void *ctx) {
    void *method = *(void **)((u8 *)ctx + 8);
    Fn_00505E68 fn;

    if (method == 0) {
        return -1;
    }
    fn = *(Fn_00505E68 *)((u8 *)method + 0x14);
    if (fn != 0) {
        return fn(ctx);
    }
    return 1;
}
/* localdecomp:end func_L39_00505E68 */

/* localdecomp:start func_L39_00505EA8 */
typedef s32 (*Fn_00505EA8)(void *, s32, void *, void *);

/* X509_LOOKUP_ctrl: Control call of a lookup: forwards a command to its method (ctrl at +0x18) when the lookup is usable.
 * Parameters: arg0 the lookup, arg1 the command, arg2 and arg3 the arguments. Returns the method's result, or 0. */
s32 X509_LOOKUP_ctrl(void *ctx, s32 cmd, void *argc, void *argl) {
    void *method = *(void **)((u8 *)ctx + 8);
    Fn_00505EA8 fn;

    if (method == 0 || (fn = *(Fn_00505EA8 *)((u8 *)method + 0x18)) == 0 || *(s32 *)((u8 *)ctx + 4) != 0) {
        return 0;
    }
    return fn(ctx, cmd, argc, argl);
}
/* localdecomp:end func_L39_00505EA8 */

/* localdecomp:start func_L39_00505EE8 */
typedef struct {
    s32 count;
    void **items;
} X509LookupStack;

extern s32 sk_push(void *, void *);

/* X509_STORE_add_lookup: Returns the store's lookup of the given method, creating and adding a new one when there is none.
 * Parameters: arg0 the store (lookup list at +8), arg1 the method. Returns the lookup, or 0. */
void *X509_STORE_add_lookup(void *store, s32 method) {
    X509LookupStack *list = *(X509LookupStack **)((u8 *)store + 8);
    s32 i;
    void *lookup;

    for (i = 0; i < list->count; i++) {
        lookup = list->items[i];
        if (method == *(s32 *)((u8 *)lookup + 8)) {
            return lookup;
        }
    }
    lookup = X509_LOOKUP_new((X509LookupMethod *)method);
    if (lookup != 0) {
        *(void **)((u8 *)lookup + 0x10) = store;
        if (sk_push(*(void **)((u8 *)store + 8), lookup)) {
            return lookup;
        }
        X509_LOOKUP_free((X509LookupFreeView *)lookup);
    }
    return 0;
}
/* localdecomp:end func_L39_00505EE8 */

/* localdecomp:start func_L39_00505F88 */
extern void x509_add_reference(s32);
typedef struct X509ObjectUpRefView { s32 f0; s32 f4; } X509ObjectUpRefView;
/* x509_object_up_ref: Raises the reference count of the certificate in a store object when the object is a certificate (type 1).
 * Parameter p is the store object. */
void x509_object_up_ref(X509ObjectUpRefView *obj) {
    if (obj->f0 == 1) {
        x509_add_reference(obj->f4);
    }
}
/* localdecomp:end func_L39_00505F88 */

/* localdecomp:start func_L39_00505FA8 */
extern void X509_free(s32);
typedef struct X509ObjectFreeView { s32 f0; s32 f4; } X509ObjectFreeView;
/* x509_object_free_contents: Frees the certificate held by a store object when the object is a certificate (type 1).
 * Parameter p is the store object. */
void x509_object_free_contents(X509ObjectFreeView *obj) {
    if (obj->f0 == 1) {
        X509_free(obj->f4);
    }
}
/* localdecomp:end func_L39_00505FA8 */

/* localdecomp:start func_L39_00505FC8 */
/* OpenSSL's X509_STORE_add_cert (lhash version): lh_insert, lh_delete, X509err, CRYPTO_w_lock */
typedef struct {
    s32 type;
    void *data;
} X509Object;
extern u8 x509_lookup_lock_file_name[];
void *CRYPTO_malloc(s32);
void CRYPTO_free(void *);
void ERR_put_error(s32, s32, s32, s32, s32);
void crypto_lock(s32, s32, void *, s32);
void x509_object_up_ref();
void x509_object_free_contents();
void *lh_insert(void *, void *);
void *lh_delete(void *, void *);
/* X509_STORE_add_cert: Adds a certificate to a store: wraps it in a store object, takes the store lock, and inserts it into the store's hash table; when one with the same subject is already there the new one is dropped and error 0x9B (cert already in hash table) is raised.
 * Parameters: ctx the store (hash table at +4), x the certificate. Returns 1 on success, 0 on failure. */
s32 X509_STORE_add_cert(u8 *ctx, void *cert) {
    X509Object *entry;
    X509Object *old;
    s32 ok = 1;

    if (cert == 0) {
        return 0;
    }
    entry = CRYPTO_malloc(sizeof(X509Object));
    if (entry == 0) {
        ERR_put_error(0xB, 0xE8, 0x21, 0, 0);
        return 0;
    }
    entry->type = 1;
    entry->data = cert;
    crypto_lock(9, 0xB, x509_lookup_lock_file_name, 0x48);
    x509_object_up_ref(entry);
    old = lh_insert(*(void **)(ctx + 4), entry);
    if (old != 0) {
        lh_delete(*(void **)(ctx + 4), entry);
        x509_object_free_contents(entry);
        CRYPTO_free(entry);
        lh_insert(*(void **)(ctx + 4), old);
        ERR_put_error(0xB, 0xE8, 0x9B, 0, 0);
        ok = 0;
    }
    crypto_lock(10, 0xB, x509_lookup_lock_file_name, 0x57);
    return ok;
}
/* localdecomp:end func_L39_00505FC8 */

LINKER_REMNANT("asm/levels", func_L39_005060E8);

LINKER_REMNANT("asm/levels", func_L39_005060F0);

/* localdecomp:start func_L39_005060F8 */
extern s32 ssl_time_new(void);
extern s32 ssl_time_now(s32);
extern void ssl_time_parse(s32, s32, s32, s32);
extern s32 ssl_time_cmp(s32, s32);
extern void ssl_time_free(s32);

/* tmp_pair_apply: Makes two temporaries, sets up the first, optionally computes a value from the argument's fields when its type word is 0x17, applies one operation to the pair and releases both. Returns that result.
 * Parameter arg0 is a record of three words (value, type, source). */
s32 tmp_pair_apply(s32 *rec) {
    s32 first = ssl_time_new();
    s32 second = ssl_time_new();
    s32 result;

    ssl_time_now(first);
    if (rec[1] == 0x17) {
        ssl_time_parse(rec[2], rec[0], 1, second);
    }
    result = ssl_time_cmp(second, first);
    ssl_time_free(second);
    ssl_time_free(first);
    return result;
}
/* localdecomp:end func_L39_005060F8 */

LINKER_REMNANT("asm/levels", func_L39_00506188);
