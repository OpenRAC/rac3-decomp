#include "common.h"
#include "names/us/levels/level_07.h"

/* localdecomp:start func_L07_00334780 */
extern void sound_stream_queue_add(u8, u8 *, s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);

/* Picks a voice line for the moby by calling `sound_stream_queue_add`: lines 0x3D and 0x3E once when flag
 * 1 is set, line 0x3C when it is not, else a random line 0x62-0x68 half the time; returns 1 if one
 * was played, else 0. */
s32 arena_announce_idle_us(u8 *a0) {
    u8 *st = *(u8 **)(a0 + 0x68);
    s32 flags = *(s32 *)(st + 0xE0);

    if (flags & 1) {
        if ((flags & 2) == 0) {
            sound_stream_queue_add(0x3D, a0, 0, 0x78);
            sound_stream_queue_add(0x3E, a0, 0, 0x2D0);
            *(s32 *)(st + 0xE0) |= 2;
            return 1;
        }
    }
    if (((st[0xE0] ^ 1) & 1) != 0) {
        sound_stream_queue_add(0x3C, a0, 0, 0x78);
        *(s32 *)(st + 0xE0) |= 1;
        return 1;
    }
    if (func_0037E1D8(2) != 0) {
        sound_stream_queue_add(func_0037E208(0x62, 0x69), a0, 0, 0x78);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_00334780 */
