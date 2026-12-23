#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00507510 */
s32 crypto_error_to_status(s32);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 (*unk8)(s32, s32);
    s32 unkC;
    s32 (*unk10)(s32, s32, s32);
} S_00507510_ops;

typedef struct {
    u8 pad0[0xC];
    S_00507510_ops *unkC;
    u8 pad10[0x4];
    s32 unk14;
    u8 pad18[0x4];
    s32 unk1C;
    u8 pad20[0x8];
    s32 unk28;
} AlgCipherFinishSlot;

/* alg_cipher_slot_finish: Ends a cipher run: when the slot is marked for reset it calls the algorithm's reset method, clears the mark, then calls its finish method with the given arguments. Returns 0, or the converted error code.
 * Parameters: arg0 the slot, arg1 and arg2 passed to the finish method. */
s32 alg_cipher_slot_finish(AlgCipherFinishSlot *slot, s32 key_obj, s32 iv_obj) {
    s32 ret;

    if (slot->unk28 == 1) {
        ret = slot->unkC->unk8(slot->unk1C, slot->unk14);
        if (ret != 0) {
            return crypto_error_to_status(ret);
        }
    }
    slot->unk28 = 0;
    ret = slot->unkC->unk10(slot->unk1C, key_obj, iv_obj);
    if (ret != 0) {
        return crypto_error_to_status(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_00507510 */
