#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004DAE48 */
/* functional: high. BIO_ctrl-style dispatch; retail structure identical, diff is only frame/scheduling. Caller context declares it with s32 args, so the real signature (long ret, long larg) needs the callers' externs changed when ported. */
/* BIO_ctrl: method->ctrl (at +0x18) does the work; optional bio callback (at +4) runs before (cmd 6) and after (0x86) */
typedef struct BioCtrlMethod {
    s32 pad[6];
    long (*ctrl)(void *, s32, long, void *);
} BioCtrlMethod;

typedef struct BioCtrlBio {
    BioCtrlMethod *method;
    long (*cb)(void *, s32, void *, s32, long, long);
} BioCtrlBio;

extern void ERR_put_error(s32, s32, s32, s32, s32);

/* bio_ctrl: Dispatch cmd with larg and parg on bio between callback notifications. Return the
 * method or callback result, zero for null or -2 without a method. */
long bio_ctrl(BioCtrlBio *bio, s32 cmd, long larg, void *parg) {
    long ret;
    long (*cb)(void *, s32, void *, s32, long, long);

    if (bio == 0) {
        return 0;
    }
    if (bio->method == 0 || bio->method->ctrl == 0) {
        ERR_put_error(0x20, 0x65, 0x6F, 0, 0);
        return -2;
    }
    cb = bio->cb;
    if (cb != 0) {
        ret = cb(bio, 6, parg, cmd, larg, 1);
        if (ret <= 0) {
            return ret;
        }
    }
    ret = bio->method->ctrl(bio, cmd, larg, parg);
    if (cb != 0) {
        ret = cb(bio, 0x86, parg, cmd, larg, ret);
    }
    return ret;
}
/* localdecomp:end func_L39_004DAE48 */
