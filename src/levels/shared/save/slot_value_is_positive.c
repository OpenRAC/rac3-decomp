#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x0000 */ u8 pad_00[0x45E4];
    /* 0x45E4 */ f32 *unk_45E4;
} SlotValueIsPositiveBase;


/* localdecomp:start func_L40_004D5970 */
/*
 * Tells whether the float that the pointer at index a1 (0x230-byte records) points to is above 0.
 * @param a0 the base.
 * @param a1 the index.
 */
s32 slot_value_is_positive(u8 *base, s32 index) {
    return 0.0f < *((SlotValueIsPositiveBase *)(base + index * 0x230))->unk_45E4;
}
/* localdecomp:end func_L40_004D5970 */
