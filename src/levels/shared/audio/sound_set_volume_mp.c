#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L39_005F3760 */
extern unsigned char mp_sound_state[];

/* Sets a sound slot's volume. Returns 1. */
int sound_set_volume_mp(unsigned int slot, int volume) {
    struct SoundSetPitchSound *sound;
    if (slot < 0x34) {
        sound = (struct SoundSetPitchSound *)(mp_sound_state + (slot << 7));
        sound->volume = volume;
    }
    return 1;
}
/* localdecomp:end func_L39_005F3760 */

/* localdecomp:start func_L39_005F3788 */
/* Sets a sound slot's pitch offset (+0x18 of the slot). Returns 1. */
int sound_set_pitch_mp(unsigned int slot, int pitch)
{
    struct SoundSetPitchSound *sound;
    if (slot < 0x34) {
        sound = (struct SoundSetPitchSound *)(mp_sound_state + slot * 128);
        sound->pitch = pitch;
    }
    return 1;
}
/* localdecomp:end func_L39_005F3788 */
