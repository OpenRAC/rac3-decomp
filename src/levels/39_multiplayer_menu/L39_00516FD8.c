#include "common.h"

/* localdecomp:start func_L39_00516FD8 */
typedef struct O_00516FD8 O_00516FD8;
typedef struct {
    char _p0[0xC];
    s32 (*fC)(O_00516FD8 *, s32, s32, s32);
} V_00516FD8;
struct O_00516FD8 {
    char _p0[0xC];
    V_00516FD8 *vt;
};
typedef struct {
    char _p0[0x28];
    O_00516FD8 *obj;
} S_00516FD8;

extern void func_L39_00517068();
extern s32 func_L39_004F5D60(void *, void (*)());

/* rng_read: Reads random bytes from a random generator object: it checks the object through func_L39_004F5D60 and calls the read method (+0xC of its table). A null object gives 0x21B and an unusable one 0x21A.
 * Parameters: p the generator, a1 the buffer, a2 the count, a3 the argument. Returns 0 or an error. */
s32 func_L39_00516FD8(S_00516FD8 *p, s32 buf, s32 count, s32 arg) {
    s32 e;

    if (p == 0) {
        return 0x21B;
    }
    e = func_L39_004F5D60(p, func_L39_00517068);
    if (e != 0) {
        return (e == 0x202) ? 0x21A : e;
    }
    return p->obj->vt->fC(p->obj, buf, count, arg);
}
/* localdecomp:end func_L39_00516FD8 */
