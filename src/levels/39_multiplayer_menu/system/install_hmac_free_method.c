#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F5588 */
extern u8 hmac_key_buffers_free_callback[];

/* install_hmac_free_method: Stores the address of `hmac_key_buffers_free` (the key buffers free function) at +8 of p. Returns 0. */
s32 install_hmac_free_method(u8 *p) {
    *(void **)(p + 8) = hmac_key_buffers_free_callback;
    return 0;
}
/* localdecomp:end func_L39_004F5588 */
