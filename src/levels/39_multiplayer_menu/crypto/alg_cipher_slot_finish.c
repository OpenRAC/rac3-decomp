#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00507510 */
s32 crypto_error_to_status(s32);

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 (*unk_08)(s32, s32);
    s32 unk_0C;
    s32 (*unk_10)(s32, s32, s32);
} S_00507510_ops;

typedef struct {
    u8 pad0[0xC];
    S_00507510_ops *unk_0C;
    u8 pad10[0x4];
    s32 unk_14;
    u8 pad18[0x4];
    s32 unk_1C;
    u8 pad20[0x8];
    s32 unk_28;
} AlgCipherFinishSlot;

/*
 * Ends a cipher run: when the slot is marked for reset it calls the algorithm's reset method,
 * clears the mark, then calls its finish method with the given arguments. Returns 0, or the
 * converted error code. Parameters: arg0 the slot, arg1 and arg2 passed to the finish method.
 */
s32 alg_cipher_slot_finish(AlgCipherFinishSlot *slot, s32 key_obj, s32 iv_obj) {
    s32 ret;

    if (slot->unk_28 == 1) {
        ret = slot->unk_0C->unk_08(slot->unk_1C, slot->unk_14);
        if (ret != 0) {
            return crypto_error_to_status(ret);
        }
    }
    slot->unk_28 = 0;
    ret = slot->unk_0C->unk_10(slot->unk_1C, key_obj, iv_obj);
    if (ret != 0) {
        return crypto_error_to_status(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_00507510 */
