#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} EvpPkeySizeKey;


/* localdecomp:start func_L39_004E0ED0 */
s32 dsa_method_size(s32);
s32 rsa_size(s32);

/* Return the RSA or DSA signature size in bytes or zero for a missing or unsupported key. */
s32 evp_pkey_size(EvpPkeySizeKey *key) {
    s32 type;

    if (key != 0) {
        type = (*(s32 *)key);
        if (type == 6) {
            return rsa_size((key->unk_0C));
        }
        if (type == 0x74) {
            return dsa_method_size((key->unk_0C));
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004E0ED0 */
