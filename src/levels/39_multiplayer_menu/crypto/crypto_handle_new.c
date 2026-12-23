#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F4E58 */
extern s32 crypto_handle_type_tag[];
typedef struct CryptoHandle { u8 pad[0x30]; s32 *tag; struct CryptoHandle *self; } CryptoHandle;
extern CryptoHandle *lib_malloc(s32 n);
extern void crypto_ctx_init(CryptoHandle *p);

/* crypto_handle_new: Allocates tag 0x38-byte crypto handle, clears it with `crypto_ctx_init`, points its self field at itself and sets its type tag to the table `crypto_handle_type_tag`.
 * Parameter pp receives the handle. Returns 0, or 0x206 when the allocation fails. */
s32 crypto_handle_new(CryptoHandle **pp) {
    CryptoHandle *handle;
    *pp = handle = lib_malloc(0x38);
    if (handle != 0) {
        crypto_ctx_init(handle);
        handle->self = handle;
        handle->tag = crypto_handle_type_tag;
        return 0;
    }
    return 0x206;
}
/* localdecomp:end func_L39_004F4E58 */

/* localdecomp:start func_L39_004F4EB8 */
extern void func_004F7410(void *);

/* crypto_handle_release_sub: Releases the sub-object at +8 of a handle (func_004F7410). Does nothing for a null pointer. */
void crypto_handle_release_sub(u8 *p) {
    if (p) {
        func_004F7410(p + 8);
    }
}
/* localdecomp:end func_L39_004F4EB8 */

/* localdecomp:start func_L39_004F4EE8 */
typedef struct CryptoHandleState { s32 state; s32 pad; u8 sub[8]; } CryptoHandleState;
extern void sub_state_clear(void *p);

/* crypto_handle_reset_sub: Resets the sub-object at +0xC of state record (`sub_state_clear`) and clears the record's first word. */
void crypto_handle_reset_sub(CryptoHandleState *p) {
    sub_state_clear(p->sub);
    p->state = 0;
}
/* localdecomp:end func_L39_004F4EE8 */

/* localdecomp:start func_L39_004F4F18 */
typedef struct S_004F4F18 { u8 pad[0x34]; s32 x; } S_004F4F18;
extern s32 crypto_handle_validate(S_004F4F18 *p);
extern void crypto_ctx_destroy(S_004F4F18 *p);
extern void lib_free(S_004F4F18 *p);

/* crypto_handle_free: Frees a crypto handle if it passes crypto_handle_validate: clears its +0x34 field, runs `crypto_ctx_destroy` on it and releases it with `lib_free`. Always sets *pp to 0.
 * Parameter pp points at the handle pointer. */
void crypto_handle_free(S_004F4F18 **pp) {
    S_004F4F18 *handle = *pp;
    if (crypto_handle_validate(handle) == 0) {
        handle->x = 0;
        crypto_ctx_destroy(handle);
        lib_free(handle);
    }
    *pp = 0;
}
/* localdecomp:end func_L39_004F4F18 */

/* localdecomp:start func_L39_004F4F68 */
s32 crypto_ctx_set_method(void *, s32, s32);

/* crypto_handle_generate_and_set: Validates the handle, calls the generator fn with a local buffer (0x213 if it returns non-zero) and passes the buffer and x on to `crypto_ctx_set_method`.
 * Parameters: a is the handle, fn the generator, x the extra argument. Returns 0 or an error code. */
s32 crypto_handle_generate_and_set(void *handle, s32 (*generate)(s32 *), s32 arg) {
    s32 buf;
    s32 err;

    err = crypto_handle_validate(handle);
    if (err != 0) {
        return err;
    }
    if (generate(&buf) != 0) {
        return 0x213;
    }
    return crypto_ctx_set_method(handle, buf, arg);
}
/* localdecomp:end func_L39_004F4F68 */
