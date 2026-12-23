#include "common.h"

/* localdecomp:start func_L39_00505C60 */
typedef struct {
    s32 f0;
    s32 *f4;
} S_00505C60;

s32 func_L39_004EEFF0(s32, s32);

/* sk_delete_ptr: Removes the first element of a stack that equals a value, and returns it; returns 0 when it is not in the stack.
 * Parameters: arg0 the stack (count at +0, data at +4), arg1 the value. */
s32 func_L39_00505C60(S_00505C60 *st, s32 p) {
    s32 num = st->f0;
    s32 i;

    for (i = 0; i < num; i++) {
        if (st->f4[i] == p) {
            return func_L39_004EEFF0((s32)st, i);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00505C60 */

/* localdecomp:start func_L39_00505CC0 */
typedef struct {
    s32 count;
    void **items;
} S_00505CC0;

extern void *func_L39_004CC800(void *);
extern s32 func_L39_004F16C0(void *, void *);

/* stack_find_by_name: Walks a stack of objects and returns the first one whose name (func_L39_004CC800 of the object) compares equal to key, or 0.
 * Parameters: list the stack, key the name. */
void *func_L39_00505CC0(S_00505CC0 *st, void *name) {
    s32 i;
    void *elem;

    for (i = 0; i < st->count; i++) {
        elem = st->items[i];
        if (func_L39_004F16C0(func_L39_004CC800(elem), name) == 0) {
            return elem;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00505CC0 */

/* localdecomp:start func_L39_00505D50 */
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);

typedef struct S_00505D50 S_00505D50;
typedef struct {
    s32 f0;
    s32 (*init)(S_00505D50 *);
} T_00505D50;
struct S_00505D50 {
    s32 f0;
    s32 f4;
    T_00505D50 *type;
    s32 fC;
    s32 f10;
};

/* X509_LOOKUP_new: Creates a certificate lookup of the given method type and runs the method's init when it has one; frees it again when init fails.
 * Parameter type the lookup method. Returns the lookup, or 0. */
S_00505D50 *func_L39_00505D50(T_00505D50 *type) {
    S_00505D50 *ctx = func_L39_004BEED8(sizeof(S_00505D50));

    if (ctx == 0) {
        return 0;
    }
    ctx->f0 = 0;
    ctx->f4 = 0;
    ctx->type = type;
    ctx->fC = 0;
    ctx->f10 = 0;
    if (type->init != 0 && type->init(ctx) == 0) {
        func_L39_004BEF28(ctx);
        return 0;
    }
    return ctx;
}
/* localdecomp:end func_L39_00505D50 */

/* localdecomp:start func_L39_00505DD0 */
/* the free of func_L39_00505D50's object: the type's free hook (+8), then the memory */
typedef struct S_00505DD0 S_00505DD0;
typedef struct {
    s32 f0;
    s32 (*init)(S_00505DD0 *);
    void (*free)(S_00505DD0 *);
} T_00505DD0;
struct S_00505DD0 {
    s32 f0;
    s32 f4;
    T_00505DD0 *type;
};

/* X509_LOOKUP_free: Frees a lookup: calls the method's free hook when it has one, then frees the memory. A null pointer is ignored.
 * Parameter o is the lookup. */
void func_L39_00505DD0(S_00505DD0 *ctx) {
    if (ctx == 0) {
        return;
    }
    if (ctx->type != 0 && ctx->type->free != 0) {
        ctx->type->free(ctx);
    }
    func_L39_004BEF28(ctx);
}
/* localdecomp:end func_L39_00505DD0 */

/* localdecomp:start func_L39_00505E28 */
typedef s32 (*Fn_00505E28)(void *);

typedef struct {
    u8 _p0[0x10];
    Fn_00505E28 f10;
} M_00505E28;

typedef struct {
    u8 _p0[8];
    M_00505E28 *f8;
} S_00505E28;

/* X509_LOOKUP_init: Initialises a lookup through its method (init at +0x10). Returns 0 without a method, the method's result, or 1 when the method has no init.
 * Parameter arg0 is the lookup. */
s32 func_L39_00505E28(void *ctx) {
    M_00505E28 *method = ((S_00505E28 *)ctx)->f8;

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
s32 func_L39_00505E68(void *ctx) {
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
s32 func_L39_00505EA8(void *ctx, s32 cmd, void *argc, void *argl) {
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
} L_00505EE8;

extern s32 func_L39_004CC3E0(void *, void *);

/* X509_STORE_add_lookup: Returns the store's lookup of the given method, creating and adding a new one when there is none.
 * Parameters: arg0 the store (lookup list at +8), arg1 the method. Returns the lookup, or 0. */
void *func_L39_00505EE8(void *store, s32 method) {
    L_00505EE8 *list = *(L_00505EE8 **)((u8 *)store + 8);
    s32 i;
    void *lookup;

    for (i = 0; i < list->count; i++) {
        lookup = list->items[i];
        if (method == *(s32 *)((u8 *)lookup + 8)) {
            return lookup;
        }
    }
    lookup = func_L39_00505D50((T_00505D50 *)method);
    if (lookup != 0) {
        *(void **)((u8 *)lookup + 0x10) = store;
        if (func_L39_004CC3E0(*(void **)((u8 *)store + 8), lookup)) {
            return lookup;
        }
        func_L39_00505DD0((S_00505DD0 *)lookup);
    }
    return 0;
}
/* localdecomp:end func_L39_00505EE8 */

/* localdecomp:start func_L39_00505F88 */
extern void func_L39_004F47F8(s32);
typedef struct S_00505F88 { s32 f0; s32 f4; } S_00505F88;
/* x509_object_up_ref: Raises the reference count of the certificate in a store object when the object is a certificate (type 1).
 * Parameter p is the store object. */
void func_L39_00505F88(S_00505F88 *obj) {
    if (obj->f0 == 1) {
        func_L39_004F47F8(obj->f4);
    }
}
/* localdecomp:end func_L39_00505F88 */

/* localdecomp:start func_L39_00505FA8 */
extern void func_L39_004F4818(s32);
typedef struct S_00505FA8 { s32 f0; s32 f4; } S_00505FA8;
/* x509_object_free_contents: Frees the certificate held by a store object when the object is a certificate (type 1).
 * Parameter p is the store object. */
void func_L39_00505FA8(S_00505FA8 *obj) {
    if (obj->f0 == 1) {
        func_L39_004F4818(obj->f4);
    }
}
/* localdecomp:end func_L39_00505FA8 */

/* localdecomp:start func_L39_00505FC8 */
/* OpenSSL's X509_STORE_add_cert (lhash version): lh_insert, lh_delete, X509err, CRYPTO_w_lock */
typedef struct {
    s32 type;
    void *data;
} S_00505FC8;
extern u8 D_L39_00479638[];
void *func_L39_004BEED8(s32);
void func_L39_004BEF28(void *);
void func_L39_004BC6C8(s32, s32, s32, s32, s32);
void func_L39_004BECC0(s32, s32, void *, s32);
void func_L39_00505F88();
void func_L39_00505FA8();
void *func_L39_004BCC38(void *, void *);
void *func_L39_004BCD28(void *, void *);
/* X509_STORE_add_cert: Adds a certificate to a store: wraps it in a store object, takes the store lock, and inserts it into the store's hash table; when one with the same subject is already there the new one is dropped and error 0x9B (cert already in hash table) is raised.
 * Parameters: ctx the store (hash table at +4), x the certificate. Returns 1 on success, 0 on failure. */
s32 func_L39_00505FC8(u8 *ctx, void *cert) {
    S_00505FC8 *entry;
    S_00505FC8 *old;
    s32 ok = 1;

    if (cert == 0) {
        return 0;
    }
    entry = func_L39_004BEED8(sizeof(S_00505FC8));
    if (entry == 0) {
        func_L39_004BC6C8(0xB, 0xE8, 0x21, 0, 0);
        return 0;
    }
    entry->type = 1;
    entry->data = cert;
    func_L39_004BECC0(9, 0xB, D_L39_00479638, 0x48);
    func_L39_00505F88(entry);
    old = func_L39_004BCC38(*(void **)(ctx + 4), entry);
    if (old != 0) {
        func_L39_004BCD28(*(void **)(ctx + 4), entry);
        func_L39_00505FA8(entry);
        func_L39_004BEF28(entry);
        func_L39_004BCC38(*(void **)(ctx + 4), old);
        func_L39_004BC6C8(0xB, 0xE8, 0x9B, 0, 0);
        ok = 0;
    }
    func_L39_004BECC0(10, 0xB, D_L39_00479638, 0x57);
    return ok;
}
/* localdecomp:end func_L39_00505FC8 */

LINKER_REMNANT("asm/levels", func_L39_005060E8);

LINKER_REMNANT("asm/levels", func_L39_005060F0);

/* localdecomp:start func_L39_005060F8 */
extern s32 func_L39_004E5108(void);
extern s32 func_L39_004E4C68(s32);
extern void func_L39_004E5210(s32, s32, s32, s32);
extern s32 func_L39_004E51C0(s32, s32);
extern void func_L39_004E5168(s32);

/* tmp_pair_apply: Makes two temporaries, sets up the first, optionally computes a value from the argument's fields when its type word is 0x17, applies one operation to the pair and releases both. Returns that result.
 * Parameter arg0 is a record of three words (value, type, source). */
s32 func_L39_005060F8(s32 *rec) {
    s32 first = func_L39_004E5108();
    s32 second = func_L39_004E5108();
    s32 result;

    func_L39_004E4C68(first);
    if (rec[1] == 0x17) {
        func_L39_004E5210(rec[2], rec[0], 1, second);
    }
    result = func_L39_004E51C0(second, first);
    func_L39_004E5168(second);
    func_L39_004E5168(first);
    return result;
}
/* localdecomp:end func_L39_005060F8 */

LINKER_REMNANT("asm/levels", func_L39_00506188);
