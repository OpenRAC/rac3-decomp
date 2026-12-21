#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void func_0011E718(const char *, ...);
extern s32 sound_queue_command(s32, s32, void *, s32, long);
extern char sound_missing_stream_text[];

/* localdecomp:start sound_play_vag_parts */
/* sound_play_vag_parts: Queue a two-part stream with first and second sources, packed offsets and
 * playback settings. Include group, previous handle, option and flags. Pass the result to
 * callback with context. */
void sound_play_vag_parts(s32 first, s32 second, s32 firstOffset, s32 secondOffset, s32 volume, s32 pan,
                   s32 group, s32 previous, s32 option, s32 flags, s32 callback, long context)
{
    s32 packet[8];

    if (first == 0) {
        func_0011E718(sound_missing_stream_text);
    }
    packet[0] = first;
    packet[1] = second;
    /* Volume and pan share words with the low 16 bits of the two offsets. */
    packet[2] = (volume << 16) | (firstOffset & 0xFFFF);
    packet[3] = (pan << 16) | (secondOffset & 0xFFFF);
    packet[4] = group;
    packet[5] = previous;
    packet[6] = option;
    packet[7] = flags;
    sound_queue_command(0x2C, 0x20, packet, callback, context);
}
/* localdecomp:end sound_play_vag_parts */

LINKER_REMNANT("asm/mp_core/remnants", func_00194848);
