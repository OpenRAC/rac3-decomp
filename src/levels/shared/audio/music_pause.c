#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0045F328 */
extern u8 music_state[];

/* Resets the (-0x8000, 0) pairs at +0x50 and +0xC8 of the music state, and the one at +0x78 too
   when all is set; probably pauses the music. */
void music_Pause(s32 all) {
    u8 *music;

    if (all != 0) {
        music = music_state;
        *(s16 *)(music + 0x78) = -0x8000;
        *(s16 *)(music + 0x7a) = 0;
    }
    {
        u8 *state;

        state = music_state;
        *(s16 *)(state + 0x50) = -0x8000;
        *(s16 *)(state + 0x52) = 0;
        *(s16 *)(state + 0xc8) = -0x8000;
        *(s16 *)(state + 0xca) = 0;
    }
}
/* localdecomp:end func_L01_0045F328 */
