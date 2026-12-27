#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F5588 */
extern u8 hmac_key_buffers_free_callback[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ void *unk_08;
} InstallHmacFreeMethodData;


/*
 * Stores the address of `hmac_key_buffers_free` (the key buffers free function) at +8 of p.
 * Returns 0.
 */
s32 install_hmac_free_method(InstallHmacFreeMethodData *p) {
    p->unk_08 = hmac_key_buffers_free_callback;
    return 0;
}
/* localdecomp:end func_L39_004F5588 */
