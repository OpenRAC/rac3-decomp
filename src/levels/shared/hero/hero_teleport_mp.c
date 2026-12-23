#include "common.h"

/* localdecomp:start func_L39_0061CFC8 */
extern u8 D_L39_004997E0[];
typedef struct { u8 pad[0x128]; s32 f128; } G_0061CFC8;
extern G_0061CFC8 D_001A5CD0[];
extern void func_L39_00637EC8(void *, void *, void *, s32, s32, s32, s32);
extern void func_L39_0061ECE0(s32, void *, s32);

/* Places a multiplayer hero at a position and rotation while keeping its current state, then
   restarts its position smoothing at the new position with the current network time. */
void func_L39_0061CFC8(u8 *hero, void *position, void *rotation, s32 clear_pad, s32 camera_reset) {
    u32 raw[2];
    u8 *slot;
    u8 *dst;
    u8 *new_position;
    s32 state;
    s32 i;
    slot = hero + 0x19E4;
    if (*slot == 0) {
        state = 0;
    } else {
        s32 index = *slot;
        s32 column = index + 1;
        s32 phase = ((s32)slot - index) & 7;
        dst = (u8 *)raw;
        for (i = 0; i < 40; i += 5) {
            *dst++ = D_L39_004997E0[column + ((phase + i) & 7) * 255];
        }
        raw[0] ^= (u32)slot;
        raw[1] ^= raw[0];
        state = raw[1];
    }
    new_position = hero + 0xA0;
    func_L39_00637EC8(hero, position, rotation, state, camera_reset, clear_pad, 0);
    func_L39_0061ECE0(*(s32 *)(hero + 0x2558) + 0x10, new_position, D_001A5CD0->f128);
}
/* localdecomp:end func_L39_0061CFC8 */
