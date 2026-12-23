#include "common.h"

/* localdecomp:start func_L39_0050C4B0 */
extern u8 D_L39_0046F3B8[];
extern void *func_L39_004F7590(s32);
extern void func_L39_005076E0(void *arg0, s32 arg1);
extern void func_L39_004F73F0(void *);
extern s32 func_L39_0050C768(void *, void *, void *, void *, void *, void *);

/* alg_object_new: Initialises (or first allocates, 0x30 bytes) an algorithm object: sets its owner and methods, clears its sub state at +0x20, and stores the handler func_L39_0050C768, the table D_L39_0046F3B8 and two arguments.
 * Parameters: obj an optional object (0 allocates one), arg1 the owner, arg2 and arg3 two values kept at +0x14 and +0x18. Returns the object, or 0 when out of memory. */
void *func_L39_0050C4B0(void *obj, s32 owner, s32 value14, s32 value18) {
    if (obj == 0) {
        obj = func_L39_004F7590(0x30);
        if (obj == 0) {
            return obj;
        }
    }
    func_L39_005076E0(obj, owner);
    func_L39_004F73F0((u8 *)obj + 0x20);
    *(void **)((u8 *)obj + 0x1C) = (void *)func_L39_0050C768;
    *(u8 **)((u8 *)obj + 0xC) = D_L39_0046F3B8;
    *(s32 *)((u8 *)obj + 0x14) = value14;
    *(s32 *)((u8 *)obj + 0x18) = value18;
    *(s32 *)((u8 *)obj + 0x2C) = 0;
    return obj;
}
/* localdecomp:end func_L39_0050C4B0 */

/* localdecomp:start func_L39_0050C550 */
extern void func_L39_004F7410(void *);

/* alg_object_release: Releases the sub state at +0x20 of an algorithm object (a buffer_record_release call).
 * Parameter a0 is the object. */
void func_L39_0050C550(u8 *obj) {
    func_L39_004F7410(obj + 0x20);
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

extern void *func_L39_00508278(void *);

/* alg_vt14_call_checked: Calls the method at +0x14 of the object table with the wrapped object, and maps a non zero result through crypto_error_to_status.
 * Parameter a0 is the wrapper. Returns 0 or the mapped error. */
void *func_L39_0050C568(S_0050C568 *wrap) {
    void *result = wrap->vt->fn14(wrap->obj);
    if (result) {
        return func_L39_00508278(result);
    }
    return result;
}
/* localdecomp:end func_L39_0050C568 */

/* localdecomp:start func_L39_0050C5A8 */
extern int func_L39_00508128(void *, void *, int, int, int, int, int);

/* alg_try_descriptors_embedded: Runs alg_try_descriptors on an object using its embedded descriptor area at +0x10 (type 1) and the count at +0x2C, and on success points +8 at that area.
 * Parameters: obj, a, b, c are passed on. Returns the result (0 on success). */
int func_L39_0050C5A8(char *obj, int arg_a, int arg_b, int arg_c) {
    int status = func_L39_00508128(obj, obj + 0x10, 1, arg_a, *(int *)(obj + 0x2C), arg_b, arg_c);
    if (status == 0) {
        *(char **)(obj + 8) = obj + 0x10;
    }
    return status;
}
/* localdecomp:end func_L39_0050C5A8 */

/* localdecomp:start func_L39_0050C5F8 */
typedef struct {
    s32 pad0[2];
    void *f8;
    s32 padC;
    s32 f10[7];
    s32 f2C;
} S_50C5F8;

extern int func_L39_00508128(void *, void *, int, int, int, int, int);

/* alg_try_descriptors_struct: Same as alg_try_descriptors_embedded but with the descriptor type 0, written with a struct view of the object.
 * Parameters: obj, a, b, c are passed on. Returns the result (0 on success). */
int func_L39_0050C5F8(S_50C5F8 *obj, int arg_a, int arg_b, int arg_c) {
    int status = func_L39_00508128(obj, &obj->f10, 0, arg_a, obj->f2C, arg_b, arg_c);
    if (status == 0) {
        obj->f8 = &obj->f10;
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

extern void *func_L39_00508278(void *);

/* alg_vt8_call_checked: Calls the method at +8 of the object table with six arguments (the last argument a6 is skipped) and maps a non zero result through crypto_error_to_status.
 * Parameters: a0 the wrapper, a1 to a5 and a7 the arguments. Returns the result or 0. */
void *func_L39_0050C648(S_0050C648 *wrap, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    void *result = wrap->vt->fn8(wrap->obj, a1, a2, a3, a4, a5, a7);
    if (result) {
        return func_L39_00508278(result);
    }
    return result;
}
/* localdecomp:end func_L39_0050C648 */

/* localdecomp:start func_L39_0050C690 */
typedef struct {
    u8 pad[0x8];
    void *(*fn8)(void *, s32, s32, s32, s32, s32, s32);
} V_0050C690;

typedef struct {
    u8 pad[0x10];
    V_0050C690 *vt;
    u8 pad14[0xC];
    void *obj;
} S_0050C690;

extern void *func_L39_00508278(void *);

/* alg_vt8_call_checked_b: A twin of alg_vt8_call_checked (same body, kept as a separate function).
 * Parameters: a0 the wrapper, a1 to a5 and a7 the arguments. Returns the result or 0. */
void *func_L39_0050C690(S_0050C690 *wrap, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    void *result = wrap->vt->fn8(wrap->obj, a1, a2, a3, a4, a5, a7);
    if (result) {
        return func_L39_00508278(result);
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

extern void *func_L39_00508278(void *);

/* alg_vtC_call_checked: Calls the method at +0xC of the object table with four arguments (a4 is skipped) and maps a non zero result through crypto_error_to_status.
 * Parameters: a0 the wrapper, a1 to a3 and a5 the arguments. Returns the result or 0. */
void *func_L39_0050C6D8(S_0050C6D8 *wrap, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    void *result = wrap->vt->fnC(wrap->obj, a1, a2, a3, a5);
    if (result) {
        return func_L39_00508278(result);
    }
    return result;
}
/* localdecomp:end func_L39_0050C6D8 */

/* localdecomp:start func_L39_0050C720 */
typedef struct {
    u8 pad[0xC];
    void *(*fnC)(void *, s32, s32, s32, s32);
} V_0050C720;

typedef struct {
    u8 pad[0x10];
    V_0050C720 *vt;
    u8 pad14[0xC];
    void *obj;
} S_0050C720;

extern void *func_L39_00508278(void *);

/* alg_vtC_call_checked_b: A twin of alg_vtC_call_checked (same body, kept as a separate function).
 * Parameters: a0 the wrapper, a1 to a3 and a5 the arguments. Returns the result or 0. */
void *func_L39_0050C720(S_0050C720 *wrap, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    void *result = wrap->vt->fnC(wrap->obj, a1, a2, a3, a5);
    if (result) {
        return func_L39_00508278(result);
    }
    return result;
}
/* localdecomp:end func_L39_0050C720 */

/* localdecomp:start func_L39_0050C768 */
typedef struct VT_0050C768 {
    s32 (*m0)(void *, void *, void *);
    s32 (*m4)(void *, void *, void *, void *, void *, void *, void *);
    s32 m8, mC, m10, m14;
    s32 (*m18)(void *);
} VT_0050C768;
typedef struct C_0050C768 { s32 p0, p4, p8; VT_0050C768 *vt; } C_0050C768;
typedef struct O_0050C768 { s32 p0, p4; void *f8; s32 pC; void *f10; } O_0050C768;
extern s32 func_L39_004F7460(void *, void *);
extern void *func_L39_00508278(void *);

/* alg_object_run_method: Handler stored in an algorithm object: asks the context method table for a buffer (m0), resizes the object buffer at +0x10 to it, optionally calls a prepare step (m18), then calls the main step (m4). Each failure is mapped through crypto_error_to_status.
 * Parameters: arg0 the object, a and b inputs, arg3 the context (with its method table at +0xC), d and e the last two arguments. Returns 0 or an error. */
s32 func_L39_0050C768(void *self, void *in_a, void *in_b, void *method_ctx, void *in_d, void *in_e) {
    O_0050C768 *obj = self;
    C_0050C768 *ctx = method_ctx;
    void *wanted;
    s32 status;

    status = ctx->vt->m0(&wanted, in_a, obj->f8);
    if (status != 0) {
        return ((s32 (*)(s32))func_L39_00508278)(status);
    }
    status = func_L39_004F7460(&obj->f10, wanted);
    if (status != 0) {
        return status;
    }
    if (ctx->vt->m18 != 0) {
        status = ctx->vt->m18(&obj->f10);
        if (status != 0) {
            return ((s32 (*)(s32))func_L39_00508278)(status);
        }
    }
    status = ctx->vt->m4(obj->f10, in_a, obj->f8, in_b, ctx, in_d, in_e);
    if (status != 0) {
        return ((s32 (*)(s32))func_L39_00508278)(status);
    }
    return status;
}
/* localdecomp:end func_L39_0050C768 */

/* localdecomp:start func_L39_0050C878 */
extern void *func_L39_004F7590(s32);
extern void func_L39_00517090(void *, void *, void *);
extern u8 D_L39_0046F3E0[];
extern u8 D_L39_0046F3D8[];

/* rsa_pad_object_new: Initialises (or first allocates, 0x44 bytes) an object over func_L39_00517090 with the table D_L39_0046F3E0, and stores D_L39_0046F3D8 at +0x40.
 * Parameters: obj an optional object, arg its owner. Returns the object, or 0 when out of memory. */
void *func_L39_0050C878(void *obj, void *owner)
{
    if (obj == 0) {
        obj = func_L39_004F7590(0x44);
        if (obj == 0) {
            return obj;
        }
    }
    func_L39_00517090(obj, owner, D_L39_0046F3E0);
    *(u8 **)((u8 *)obj + 0x40) = D_L39_0046F3D8;
    return obj;
}
/* localdecomp:end func_L39_0050C878 */

/* localdecomp:start func_L39_0050C8E8 */
typedef struct S_0050C8E8 { s32 p0, p4, p8, pC, p10, p14, p18, p1C, p20, p24, p28, p2C; u8 *buf; u32 len; u32 tail; } S_0050C8E8;
extern void func_L39_004F7538(u8 *, u8 *, s32);
extern s32 func_L39_00516FD8(void *, u8 *, s32, s32);

/* pkcs1_pad_type2: Adds PKCS#1 block type 2 padding in place: the data (tail bytes at the start
   of the buffer) is moved to the end, and the front becomes 00 02, then random non zero bytes,
   then 00. The random bytes come from func_L39_00516FD8. Parameters: block the buffer record
   (data at +0x30, length at +0x34, data length at +0x38), rng the random generator state,
   rng_arg its argument. Returns 0, 0x20D when the block is too small, or the generator error. */
s32 func_L39_0050C8E8(S_0050C8E8 *block, void *rng, s32 rng_arg) {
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
    func_L39_004F7538(block->buf + pad_len + 3, block->buf, data_len);
    block->buf[0] = 0;
    block->buf[1] = 2;
    for (i = 2; i < pad_len + 2; i++) {
        do {
            status = func_L39_00516FD8(rng, &random_byte, 1, rng_arg);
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
