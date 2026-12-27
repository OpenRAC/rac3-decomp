#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_0050C4B0 */
extern u8 alg_object_methods[];
extern struct AlgRecord *lib_malloc(s32);
extern void alg_slot_set_owner_and_methods(void *arg0, s32 arg1);
extern void sub_state_clear(void *);
extern s32 alg_object_run_method(void *, void *, void *, void *, void *, void *);

/* alg_object_new: Initialises (or first allocates, 0x30 bytes) an algorithm object: sets its owner and methods, clears its sub state at +0x20, and stores the handler `alg_object_run_method`, the table `alg_object_methods` and two arguments.
 * Parameters: obj an optional object (0 allocates one), arg1 the owner, arg2 and arg3 two values kept at +0x14 and +0x18. Returns the object, or 0 when out of memory. */
struct AlgRecord *alg_object_new(struct AlgRecord *obj, s32 owner, s32 value14, s32 value18) {
    if (obj == 0) {
        obj = lib_malloc(0x30);
        if (obj == 0) {
            return obj;
        }
    }
    alg_slot_set_owner_and_methods(obj, owner);
    sub_state_clear(obj->unk_20);
    obj->unk_1C = alg_object_run_method;
    obj->unk_0C = alg_object_methods;
    obj->unk_14 = value14;
    obj->unk_18 = value18;
    obj->unk_2C = 0;
    return obj;
}
/* localdecomp:end func_L39_0050C4B0 */

/* localdecomp:start func_L39_0050C550 */
extern void buffer_record_release(void *);

/*
 * Releases the sub state of an algorithm object (a buffer_record_release call). Parameter a0 is
 * the object.
 */
void alg_object_release(u8 *obj) {
    buffer_record_release(obj + 0x20);
}
/* localdecomp:end func_L39_0050C550 */

/* localdecomp:start func_L39_0050C568 */
typedef struct {
    u8 pad[0x14];
    void *(*fn14)(void *);
} V_0050C568;

typedef struct {
    u8 pad[0x10];
    V_0050C568 *vt;
    u8 pad14[0xC];
    void *obj;
} S_0050C568;

extern void *crypto_error_to_status(void *);

/*
 * Calls the method of the object table with the wrapped object, and maps a non zero result through
 * crypto_error_to_status. Parameter a0 is the wrapper. Returns 0 or the mapped error.
 */
void *alg_vt14_call_checked(S_0050C568 *wrap) {
    void *result = wrap->vt->fn14(wrap->obj);
    if (result) {
        return crypto_error_to_status(result);
    }
    return result;
}
/* localdecomp:end func_L39_0050C568 */

/* localdecomp:start func_L39_0050C5A8 */
extern int alg_try_descriptors(void *, void *, int, int, int, int, int);

/*
 * Runs alg_try_descriptors on an object using its embedded descriptor area (type 1) and the count,
 * and on success points +8 at that area. Parameters: obj, a, b, c are passed on. Returns the
 * result (0 on success).
 */
int alg_try_descriptors_embedded(struct AlgTryDescriptorsEmbeddedObj *obj, int key, int descs, int arg_c) {
    int status = alg_try_descriptors(obj, &obj->unk_0C[4], 1, key, obj->unk_2C, descs, arg_c);
    if (status == 0) {
        obj->unk_08 = obj->unk_10;
    }
    return status;
}
/* localdecomp:end func_L39_0050C5A8 */

/* localdecomp:start func_L39_0050C5F8 */
typedef struct {
    s32 pad0[2];
    void *unk_08;
    s32 padC;
    s32 unk_10[7];
    s32 unk_2C;
} S_50C5F8;


/*
 * Same as alg_try_descriptors_embedded but with the descriptor type 0, written with a struct view
 * of the object. Parameters: obj, a, b, c are passed on. Returns the result (0 on success).
 */
int alg_try_descriptors_struct(S_50C5F8 *obj, int key, int descs, int arg_c) {
    int status = alg_try_descriptors(obj, &obj->unk_10, 0, key, obj->unk_2C, descs, arg_c);
    if (status == 0) {
        obj->unk_08 = &obj->unk_10;
    }
    return status;
}
/* localdecomp:end func_L39_0050C5F8 */

/* localdecomp:start func_L39_0050C648 */
typedef struct {
    u8 pad[0x8];
    void *(*fn8)(void *, s32, s32, s32, s32, s32, s32);
} V_0050C648;

typedef struct {
    u8 pad[0x10];
    V_0050C648 *vt;
    u8 pad14[0xC];
    void *obj;
} S_0050C648;


/*
 * Calls the method at +8 of the object table with six arguments (the last argument a6 is skipped)
 * and maps a non zero result through crypto_error_to_status. Parameters: a0 the wrapper, a1 to a5
 * and a7 the arguments. Returns the result or 0.
 */
void *alg_vt8_call_checked(S_0050C648 *wrap, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    void *result = wrap->vt->fn8(wrap->obj, a1, a2, a3, a4, a5, a7);
    if (result) {
        return crypto_error_to_status(result);
    }
    return result;
}
/* localdecomp:end func_L39_0050C648 */

/* localdecomp:start func_L39_0050C690 */


/* alg_vt8_call_checked_b: A twin of alg_vt8_call_checked (same body, kept as a separate function).
 * Parameters: a0 the wrapper, a1 to a5 and a7 the arguments. Returns the result or 0. */
void *alg_vt8_call_checked_b(S_0050C648 *wrap, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    void *result = wrap->vt->fn8(wrap->obj, a1, a2, a3, a4, a5, a7);
    if (result) {
        return crypto_error_to_status(result);
    }
    return result;
}
/* localdecomp:end func_L39_0050C690 */

/* localdecomp:start func_L39_0050C6D8 */
typedef struct {
    u8 pad[0xC];
    void *(*fnC)(void *, s32, s32, s32, s32);
} V_0050C6D8;

typedef struct {
    u8 pad[0x10];
    V_0050C6D8 *vt;
    u8 pad14[0xC];
    void *obj;
} S_0050C6D8;


/*
 * Calls the method of the object table with four arguments (a4 is skipped) and maps a non zero
 * result through crypto_error_to_status. Parameters: a0 the wrapper, a1 to a3 and a5 the
 * arguments. Returns the result or 0.
 */
void *alg_vtC_call_checked(S_0050C6D8 *wrap, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    void *result = wrap->vt->fnC(wrap->obj, a1, a2, a3, a5);
    if (result) {
        return crypto_error_to_status(result);
    }
    return result;
}
/* localdecomp:end func_L39_0050C6D8 */

/* localdecomp:start func_L39_0050C720 */


/* alg_vtC_call_checked_b: A twin of alg_vtC_call_checked (same body, kept as a separate function).
 * Parameters: a0 the wrapper, a1 to a3 and a5 the arguments. Returns the result or 0. */
void *alg_vtC_call_checked_b(S_0050C6D8 *wrap, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    void *result = wrap->vt->fnC(wrap->obj, a1, a2, a3, a5);
    if (result) {
        return crypto_error_to_status(result);
    }
    return result;
}
/* localdecomp:end func_L39_0050C720 */

/* localdecomp:start func_L39_0050C768 */
typedef struct AlgContextMethods {
    s32 (*unk_00)(void *, void *, void *);
    s32 (*unk_04)(void *, void *, void *, void *, void *, void *, void *);
    s32 unk_08, unk_0C, unk_10, unk_14;
    s32 (*unk_18)(void *);
} AlgContextMethods;
typedef struct AlgMethodContext {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ AlgContextMethods *vt;
} AlgMethodContext;
typedef struct AlgObject {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void *unk_10;
} AlgObject;
extern s32 buffer_record_resize(void *, void *);

/*
 * Handler stored in an algorithm object: asks the context method table for a buffer (m0), resizes
 * the object buffer to it, optionally calls a prepare step (m18), then calls the main step (m4).
 * Each failure is mapped through crypto_error_to_status. Parameters: arg0 the object, a and b
 * inputs, arg3 the context (with its method table), d and e the last two arguments. Returns 0 or
 * an error.
 */
s32 alg_object_run_method(void *self, void *in_a, void *in_b, void *method_ctx, void *in_d, void *in_e) {
    AlgObject *obj = self;
    AlgMethodContext *ctx = method_ctx;
    void *wanted;
    s32 status;

    status = ctx->vt->unk_00(&wanted, in_a, obj->unk_08);
    if (status != 0) {
        return ((s32 (*)(s32))crypto_error_to_status)(status);
    }
    status = buffer_record_resize(&obj->unk_10, wanted);
    if (status != 0) {
        return status;
    }
    if (ctx->vt->unk_18 != 0) {
        status = ctx->vt->unk_18(&obj->unk_10);
        if (status != 0) {
            return ((s32 (*)(s32))crypto_error_to_status)(status);
        }
    }
    status = ctx->vt->unk_04(obj->unk_10, in_a, obj->unk_08, in_b, ctx, in_d, in_e);
    if (status != 0) {
        return ((s32 (*)(s32))crypto_error_to_status)(status);
    }
    return status;
}
/* localdecomp:end func_L39_0050C768 */

/* localdecomp:start func_L39_0050C878 */
extern void rsa_object_init(void *, void *, void *);
extern u8 D_L39_0046F3E0[];
extern u8 rsa_padding_methods[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ u8 *unk_40;
} AlgObjectNewObj;


/*
 * Initialises (or first allocates, 0x44 bytes) an object over `rsa_object_init` with the table
 * D_L39_0046F3E0, and stores `rsa_padding_methods`. Parameters: obj an optional object, arg its
 * owner. Returns the object, or 0 when out of memory.
 */
void *rsa_pad_object_new(AlgObjectNewObj *obj, void *owner)
{
    if (obj == 0) {
        obj = lib_malloc(0x44);
        if (obj == 0) {
            return obj;
        }
    }
    rsa_object_init(obj, owner, D_L39_0046F3E0);
    obj->unk_40 = rsa_padding_methods;
    return obj;
}
/* localdecomp:end func_L39_0050C878 */

/* localdecomp:start func_L39_0050C8E8 */
typedef struct RsaPadBuffer {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 *buf;
    /* 0x34 */ u32 len;
    /* 0x38 */ u32 tail;
} RsaPadBuffer;
extern void mem_move_checked(u8 *, u8 *, s32);
extern s32 rng_read(void *, u8 *, s32, s32);

/*
 * Adds PKCS#1 block type 2 padding in place: the data (tail bytes at the start of the buffer) is
 * moved to the end, and the front becomes 00 02, then random non zero bytes, then 00. The random
 * bytes come from `rng_read`. Parameters: block the buffer record (data, length, data length), rng
 * the random generator state, rng_arg its argument. Returns 0, 0x20D when the block is too small,
 * or the generator error.
 */
s32 pkcs1_pad_type2(RsaPadBuffer *block, void *rng, s32 rng_arg) {
    u32 block_len = block->len;
    u32 data_len = block->tail;
    u32 i;
    u32 pad_len;
    s32 status;
    u8 random_byte;

    if (block_len < data_len + 3) {
        return 0x20D;
    }
    pad_len = block_len - data_len - 3;
    mem_move_checked(block->buf + pad_len + 3, block->buf, data_len);
    block->buf[0] = 0;
    block->buf[1] = 2;
    for (i = 2; i < pad_len + 2; i++) {
        do {
            status = rng_read(rng, &random_byte, 1, rng_arg);
            if (status != 0) {
                return status;
            }
        } while (random_byte == 0);
        block->buf[i] = random_byte;
    }
    block->buf[pad_len + 2] = 0;
    return 0;
}
/* localdecomp:end func_L39_0050C8E8 */
