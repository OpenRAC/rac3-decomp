#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00517090 */
typedef struct {
    /* 0x00 */ char _p0[0xC];
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ char _p10[0x20];
    /* 0x30 */ u8 state[8];
} RsaTransformObject;
extern u8 rsa_object_methods[];
extern void *alg_object_new(void *, s32, s32, s32);
extern void mem_set_checked(void *, s32, s32);
/*
 * Initializes an RSA transform object: base initialization (alg_object_new), clears the 8-byte
 * state and stores the table `rsa_object_methods`. Parameters: object the object, init_arg1 and
 * init_arg2 passed on to the base initialization.
 */
void rsa_object_init(RsaTransformObject *object, s32 init_arg1, s32 init_arg2) {
    alg_object_new(object, init_arg1, init_arg2, 0);
    mem_set_checked(object->state, 0, sizeof(object->state));
    object->unk_0C = rsa_object_methods;
}
/* localdecomp:end func_L39_00517090 */
