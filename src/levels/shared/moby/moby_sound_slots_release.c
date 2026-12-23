#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_0032F600 */
extern s32 sound_slot_active_for_moby(s32, s32);
extern void sound_stop(s32);

/* Stops every sound slot, of the first 52, that is playing for the moby. */
void moby_sound_slots_release(s32 moby) {
    s32 slot;

    for (slot = 0; slot < 52; slot++) {
        if (sound_slot_active_for_moby(moby, slot)) sound_stop(slot);
    }
}
/* localdecomp:end func_L03_0032F600 */
