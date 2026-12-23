#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0045F380 */
extern s16 sound_stream_state[];

/* from rac4-decomp's func_00489498, renamed */
void music_set_active_track_value(s32 value)
{
    if (sound_stream_state[0x28] & 0x8000) {
        sound_stream_state[0x29] = value;
    }
    if (sound_stream_state[0x64] & 0x8000) {
        sound_stream_state[0x65] = value;
    }
    if (sound_stream_state[0x3C] & 0x8000) {
        sound_stream_state[0x3D] = value;
    }
}
/* localdecomp:end func_L01_0045F380 */
