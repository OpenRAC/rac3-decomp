#include "common.h"

/* localdecomp:start func_L39_004F4E58 */
extern s32 D_L39_0046D814[];
typedef struct S_004F4E58 { u8 pad[0x30]; s32 *tag; struct S_004F4E58 *self; } S_004F4E58;
extern S_004F4E58 *func_L39_004F7590(s32 n);
extern void func_L39_004F5CB0(S_004F4E58 *p);

/* crypto_handle_new: Allocates tag 0x38-byte crypto handle, clears it with func_L39_004F5CB0, points its self field at itself and sets its type tag to the table D_L39_0046D814.
 * Parameter pp receives the handle. Returns 0, or 0x206 when the allocation fails. */
s32 func_L39_004F4E58(S_004F4E58 **pp) {
    S_004F4E58 *handle;
    *pp = handle = func_L39_004F7590(0x38);
    if (handle != 0) {
        func_L39_004F5CB0(handle);
        handle->self = handle;
        handle->tag = D_L39_0046D814;
        return 0;
    }
    return 0x206;
}
/* localdecomp:end func_L39_004F4E58 */

/* localdecomp:start func_L39_004F4EB8 */
extern void func_004F7410(void *);

/* crypto_handle_release_sub: Releases the sub-object at +8 of a handle (func_004F7410). Does nothing for a null pointer. */
void func_L39_004F4EB8(u8 *p) {
    if (p) {
        func_004F7410(p + 8);
    }
}
/* localdecomp:end func_L39_004F4EB8 */

/* localdecomp:start func_L39_004F4EE8 */
typedef struct S_004F4EE8 { s32 state; s32 pad; u8 sub[8]; } S_004F4EE8;
extern void func_L39_004F73F0(void *p);

/* crypto_handle_reset_sub: Resets the sub-object at +0xC of state record (func_L39_004F73F0) and clears the record's first word. */
void func_L39_004F4EE8(S_004F4EE8 *p) {
    func_L39_004F73F0(p->sub);
    p->state = 0;
}
/* localdecomp:end func_L39_004F4EE8 */

/* localdecomp:start func_L39_004F4F18 */
typedef struct S_004F4F18 { u8 pad[0x34]; s32 x; } S_004F4F18;
extern s32 func_L39_004F4FD8(S_004F4F18 *p);
extern void func_L39_004F5CE8(S_004F4F18 *p);
extern void func_L39_004F7620(S_004F4F18 *p);

/* crypto_handle_free: Frees a crypto handle if it passes crypto_handle_validate: clears its +0x34 field, runs func_L39_004F5CE8 on it and releases it with func_L39_004F7620. Always sets *pp to 0.
 * Parameter pp points at the handle pointer. */
void func_L39_004F4F18(S_004F4F18 **pp) {
    S_004F4F18 *handle = *pp;
    if (func_L39_004F4FD8(handle) == 0) {
        handle->x = 0;
        func_L39_004F5CE8(handle);
        func_L39_004F7620(handle);
    }
    *pp = 0;
}
/* localdecomp:end func_L39_004F4F18 */

/* localdecomp:start func_L39_004F4F68 */
s32 func_L39_004F5DA0(void *, s32, s32);

/* crypto_handle_generate_and_set: Validates the handle, calls the generator fn with a local buffer (0x213 if it returns non-zero) and passes the buffer and x on to func_L39_004F5DA0.
 * Parameters: a is the handle, fn the generator, x the extra argument. Returns 0 or an error code. */
s32 func_L39_004F4F68(void *handle, s32 (*generate)(s32 *), s32 arg) {
    s32 buf;
    s32 err;

    err = func_L39_004F4FD8(handle);
    if (err != 0) {
        return err;
    }
    if (generate(&buf) != 0) {
        return 0x213;
    }
    return func_L39_004F5DA0(handle, buf, arg);
}
/* localdecomp:end func_L39_004F4F68 */
