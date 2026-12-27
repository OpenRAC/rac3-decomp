#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_vehicles.h"

/* localdecomp:start func_L39_005D6A78 */
extern struct MpRequestSlots mp_request_slots[];
extern u8 *hero_local_get(s32);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2544];
    /* 0x2544 */ s32 unk_2544;
} MpRequestSlotHoldHeroIndex;

/* Looks up the slot number of local hero `hero_index` (word +0x2544 of the record) and sets that
   entry of `mp_request_slots` to type 5 with `value`. */
void mp_request_slot_hold(s32 hero_index, s32 value) {
    s32 slot = ((MpRequestSlotHoldHeroIndex *)hero_local_get(hero_index))->unk_2544;
    mp_request_slots[slot].unk_00 = 5;
    mp_request_slots[slot].left_slot = value;
}
/* localdecomp:end func_L39_005D6A78 */
