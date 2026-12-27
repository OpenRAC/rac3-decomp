#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00516FD8 */
typedef struct RngObject RngObject;
typedef struct {
    char _p0[0xC];
    s32 (*unk_0C)(RngObject *, s32, s32, s32);
} RngMethods;
struct RngObject {
    char _p0[0xC];
    RngMethods *vt;
};
typedef struct {
    char _p0[0x28];
    RngObject *obj;
} RngHandle;

extern void call_first_method();
extern s32 crypto_ctx_check_ready(void *, void (*)());

/*
 * Reads random bytes from a random generator object: it checks the object through
 * `crypto_ctx_check_ready` and calls the read method (+0xC of its table). A null object gives
 * 0x21B and an unusable one 0x21A. Parameters: p the generator, a1 the buffer, a2 the count, a3
 * the argument. Returns 0 or an error.
 */
s32 rng_read(RngHandle *p, s32 buf, s32 count, s32 arg) {
    s32 e;

    if (p == 0) {
        return 0x21B;
    }
    e = crypto_ctx_check_ready(p, call_first_method);
    if (e != 0) {
        return (e == 0x202) ? 0x21A : e;
    }
    return p->obj->vt->unk_0C(p->obj, buf, count, arg);
}
/* localdecomp:end func_L39_00516FD8 */
