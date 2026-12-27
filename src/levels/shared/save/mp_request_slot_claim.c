#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_vehicles.h"

/* localdecomp:start func_L39_005BD300 */
extern struct MpRequestSlots mp_request_slots[];
/* Ticks the 8 request slots: counts idle frames (up to 10) in free ones, and counts down each
   timer, freeing the slot when it reaches 0. */
void mp_request_slots_update(void) {
    s32 i;
    struct MpRequestSlots *slot;
    for (i = 0; i < 8; i++) {
        slot = &mp_request_slots[i];
        if (slot->unk_00 == 0) {
            slot->right_slot++;
            if (slot->right_slot > 10) slot->right_slot = 10;
        } else {
            slot->right_slot = 0;
        }
        if (slot->left_slot != 0) {
            slot->left_slot--;
            if (slot->left_slot == 0) slot->unk_00 = 0;
        }
    }
}
/* localdecomp:end func_L39_005BD300 */

/* localdecomp:start func_L39_005BD368 */
typedef struct MpRequestSlot {
    s32 request;
    s32 unk_04;
    s32 frames;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} MpRequestSlot;

/* Asks for request slot idx. Returns 2 if it already holds the same request (the timer is
   renewed), 1 if it was free and is now taken, 0 if another request holds it. Probably used for
   on-screen prompts. */
s32 mp_request_slot_claim(s32 idx, s32 request, s32 param, s32 frames, s32 unused, s32 extra_a, s32 extra_b) {
    MpRequestSlot *slot = (MpRequestSlot *)&mp_request_slots[idx];

    if (slot->request == request && slot->unk_14 == extra_a && slot->unk_18 == extra_b && slot->unk_04 == param) {
        slot->frames = frames;
        slot->unk_04 = param;
        slot->unk_14 = extra_a;
        slot->unk_18 = extra_b;
        return 2;
    }
    if (slot->request == 0) {
        slot->frames = frames;
        slot->request = request;
        slot->unk_04 = param;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_005BD368 */
