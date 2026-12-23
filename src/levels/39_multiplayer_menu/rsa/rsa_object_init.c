#include "common.h"

/* localdecomp:start func_L39_00517090 */
typedef struct { char _p0[0xC]; void *fC; char _p10[0x20]; u8 state[8]; } S_00517090;
extern u8 D_L39_0046F4B0[];
extern void *func_L39_0050C4B0(void *, s32, s32, s32);
extern void func_L39_004F74E8(void *, s32, s32);
/* Initializes an RSA transform object: base initialization (alg_object_new), clears the 8-byte
   state at +0x30 and stores the table D_L39_0046F4B0. Parameters: object the object, init_arg1
   and init_arg2 passed on to the base initialization. */
void func_L39_00517090(S_00517090 *object, s32 init_arg1, s32 init_arg2) {
    func_L39_0050C4B0(object, init_arg1, init_arg2, 0);
    func_L39_004F74E8(object->state, 0, sizeof(object->state));
    object->fC = D_L39_0046F4B0;
}
/* localdecomp:end func_L39_00517090 */
