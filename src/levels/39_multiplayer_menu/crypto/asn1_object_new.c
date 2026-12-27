#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004F9A20 */
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern struct ASN1OBJECTNewObject *CRYPTO_malloc(s32);

/* from rac4-decomp's func_L00_00535830, renamed */
/*
 * Allocates an empty OBJECT (0x18 bytes) marked as heap allocated. Returns it, or 0 when out of
 * memory.
 */
struct ASN1OBJECTNewObject *ASN1_OBJECT_new(void) {
    struct ASN1OBJECTNewObject *object = CRYPTO_malloc(0x18);
    if (object != 0) {
        object->unk_14 = 1;
        object->unk_0C = 0;
        object->unk_10 = 0;
        object->unk_08 = 0;
        object->unk_00 = 0;
        object->unk_04 = 0;
        return object;
    }
    ERR_put_error(0xD, 0x71, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004F9A20 */
