#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F9A20 */
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *CRYPTO_malloc(s32);

/* from rac4-decomp's func_L00_00535830, renamed */
/* ASN1_OBJECT_new: Allocates an empty OBJECT (0x18 bytes) marked as heap allocated. Returns it, or 0 when out of memory. */
void *ASN1_OBJECT_new(void) {
    u8 *object = CRYPTO_malloc(0x18);
    if (object != 0) {
        *(s32 *)(object + 0x14) = 1;
        *(s32 *)(object + 0xC) = 0;
        *(s32 *)(object + 0x10) = 0;
        *(s32 *)(object + 8) = 0;
        *(s32 *)object = 0;
        *(s32 *)(object + 4) = 0;
        return object;
    }
    ERR_put_error(0xD, 0x71, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004F9A20 */
