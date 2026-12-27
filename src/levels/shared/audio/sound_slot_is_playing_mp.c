#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_audio_records.h"
#include "structs/sound.h"

/* declared by functions of L39_005F1470.c, which this file was cut from */
extern u8 mp_sound_state[];

/* localdecomp:start func_L39_005F2FA0 */

/* Returns 1 if the sound slot still belongs to the given owner and is in state 1, 2 or 7
   (probably playing or starting). */
s32 sound_slot_is_playing_mp(s32 moby, s32 slot) {
    u8 state;
    struct SoundSlot *sound;

    if (slot >= 0) {
        sound = (slot << 7) + mp_sound_state;
        if (((sound->owner) == moby) && ((state = (sound->state), (((u32) (state - 1) < 2U) != 0)) || (state == 7))) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_005F2FA0 */
