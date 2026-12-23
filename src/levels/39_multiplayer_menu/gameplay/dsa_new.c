#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004DB038.c, which this file was cut from */
extern s32 ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* localdecomp:start func_L39_004DD808 */
extern s32 ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void *crypto_get_globals(void);

/* from rac4-decomp's func_L00_00519608, renamed */
/* dsa_new: Return the registered DSA constructor result or null if no constructor is installed. */
s32 dsa_new(void) {
    s32 (*f)(void) = *(s32 (**)(void))((char *)crypto_get_globals() + 0x20);
    if (f != 0) {
        return f();
    }
    ERR_put_error(0xA, 0x68, 0xE, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004DD808 */
