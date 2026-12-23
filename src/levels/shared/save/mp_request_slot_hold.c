#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D6A78 */
typedef struct { s32 w0; s32 w4; s32 w8; u8 pad[0x10]; } MpRequestSlot;
extern MpRequestSlot mp_request_slots[];
extern u8 *hero_local_get(s32);
/* Looks up the slot number of local hero `hero_index` (word +0x2544 of the record) and sets that
   entry of `mp_request_slots` to type 5 with `value`. */
void mp_request_slot_hold(s32 hero_index, s32 value) {
    s32 slot = *(s32 *)(hero_local_get(hero_index) + 9540);
    mp_request_slots[slot].w0 = 5;
    mp_request_slots[slot].w8 = value;
}
/* localdecomp:end func_L39_005D6A78 */
