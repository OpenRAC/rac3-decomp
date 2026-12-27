#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ s32 unk_28;
} AlgCipherSlotMarkResetSlot;


/* localdecomp:start func_L39_00507500 */
/*
 * Marks a cipher slot as needing a reset before its next use (sets the flag to 1). Parameter arg0
 * is the slot.
 */
void alg_cipher_slot_mark_reset(AlgCipherSlotMarkResetSlot *slot) {
    slot->unk_28 = 1;
}
/* localdecomp:end func_L39_00507500 */
