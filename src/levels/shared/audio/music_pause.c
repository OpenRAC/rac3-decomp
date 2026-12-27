#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L01_0045F328 */
extern u8 music_state[];

/*
 * Resets the (-0x8000, 0) pairs of the music state, and the one too when all is set; probably
 * pauses the music.
 */
void music_Pause(s32 all) {
    struct MusicState2 *music;

    if (all != 0) {
        music = music_state;
        music->unk_78 = -0x8000;
        music->unk_7A = 0;
    }
    {
        struct MusicState2 *state;

        state = music_state;
        state->unk_50 = -0x8000;
        state->unk_52 = 0;
        state->unk_C8 = -0x8000;
        state->unk_CA = 0;
    }
}
/* localdecomp:end func_L01_0045F328 */
