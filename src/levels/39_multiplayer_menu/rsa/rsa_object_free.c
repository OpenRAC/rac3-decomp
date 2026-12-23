#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_00517090.c, which this file was cut from */
extern void mem_set_checked(void *, s32, s32);

/* localdecomp:start func_L39_005170D8 */
typedef struct { char _p0[0x30]; void *f30; s32 f34; } RsaTransformObject;
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);
extern void alg_object_release(void *);
/* rsa_object_free: Clears and frees the state buffer of an RSA transform object and releases its base state.
 * Parameter a0 is the object. */
void rsa_object_free(RsaTransformObject *a0) {
    mem_set_checked(a0->f30, 0, a0->f34);
    lib_free(a0->f30);
    alg_object_release(a0);
}
/* localdecomp:end func_L39_005170D8 */
