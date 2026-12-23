#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 (*ssl_key_decode_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004BC468 */
__asm__(".extern D_L39_00443494, 16");
extern s32 (*ssl_key_decode_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F8268 */
/* ssl_dispatch_key_decode: Return the decoded public key or null without a decoder. */
s32 ssl_dispatch_key_decode(void) {
    if (ssl_key_decode_hook[0] != 0) {
        return ssl_key_decode_hook[0]();
    }
    ERR_put_error(26, 108, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BC468 */
