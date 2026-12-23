#include "common.h"

/* declared by functions of L39_00517090.c, which this file was cut from */
extern void func_L39_004F74E8(void *, s32, s32);

/* localdecomp:start func_L39_005170D8 */
typedef struct { char _p0[0x30]; void *f30; s32 f34; } S_005170D8;
extern void func_L39_004F74E8(void *, s32, s32);
extern void func_L39_004F7620(void *);
extern void func_L39_0050C550(void *);
/* rsa_object_free: Clears and frees the state buffer of an RSA transform object and releases its base state.
 * Parameter a0 is the object. */
void func_L39_005170D8(S_005170D8 *a0) {
    func_L39_004F74E8(a0->f30, 0, a0->f34);
    func_L39_004F7620(a0->f30);
    func_L39_0050C550(a0);
}
/* localdecomp:end func_L39_005170D8 */
