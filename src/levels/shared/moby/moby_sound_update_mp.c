#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"

/* localdecomp:start func_L39_005AA700 */
extern u8 mp_sound_state[];
extern void sound_stop_mp(int);
extern int moby_play_sound_mp(int, int, char *);

/*
 * Keeps a moby's sound slot (+0x6D, 0xFF for none) in step with the sound it asks for: drops a
 * slot taken by another moby, stops the sound when the request changes or the moby's flags forbid
 * it, and otherwise starts the requested one.
 */
void moby_sound_update_mp(struct Moby *moby_ptr)
{
    struct Moby *moby = moby_ptr;
    if (moby->sound_slot != 0xFF) {
        struct MobySoundSlot *slot = mp_sound_state + moby->sound_slot * 0x80;
        if (slot->unk_DC != (int)moby) {
            moby->sound_slot = 0xFF;
        } else if (slot->unk_CA != moby->loop_sound ||
                   (moby->mode_flags & 0x40) != 0 ||
                   (moby->bangles & 0x8000) != 0) {
            sound_stop_mp(moby->sound_slot);
            moby->sound_slot = 0xFF;
        }
    } else if (moby->loop_sound != 0xFF &&
               (moby->mode_flags & 0x40) == 0 &&
               (*(long *)&moby->glow_color & 0x0004800000000000L) == 0) {
        moby->sound_slot = moby_play_sound_mp(moby->loop_sound, 4, (char *)moby);
    }
}
/* localdecomp:end func_L39_005AA700 */
