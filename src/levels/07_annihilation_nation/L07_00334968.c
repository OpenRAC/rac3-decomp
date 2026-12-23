#include "common.h"

/* localdecomp:start func_L07_00334968 */
extern s32 func_00382468(s32);

/* Shuffles count bytes by swapping each with a randomly chosen one. */
void func_L07_00334968(u8 *bytes, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        u8 j = func_00382468(count);

        if (j != i) {
            u8 first = bytes[i];
            u8 second = bytes[j];

            bytes[j] = first;
            bytes[i] = second;
        }
    }
}
/* localdecomp:end func_L07_00334968 */

/* localdecomp:start func_L07_003349E8 */
extern u8 D_001426E0[];

/* Returns nonzero if the challenge's bit is set in the saved bit array, probably meaning its
   introduction has been seen. */
s32 func_L07_003349E8(s32 challenge) {
    u32 bit = challenge & 7;
    s32 byte_index = challenge >> 3;

    return (bit < 8) ? (D_001426E0[byte_index + 0xAD] & (1 << bit)) : 0;
}
/* localdecomp:end func_L07_003349E8 */

/* localdecomp:start func_L07_00334A20 */
extern u8 D_001426E0[];
extern void func_0039EF28(void);
/* Sets the challenge's bit in the saved bit array and re-evaluates the level objectives. */
void func_L07_00334A20(s32 challenge) {
    s32 byte_index = challenge >> 3;
    u32 bit = challenge & 7;
    if (bit < 8) {
        D_001426E0[byte_index + 0xAD] |= 1 << bit;
    }
    func_0039EF28();
}
/* localdecomp:end func_L07_00334A20 */

/* localdecomp:start func_L07_00334A70 */
s32 func_L07_00333460(s32, s32);
/* Returns the item a challenge forces you to use, or -1 if none or if its rules differ by round. */
s32 func_L07_00334A70(s32 challenge) {
    s32 objective;

    objective = func_L07_00333460(challenge, -1);
    if (objective == 0) {
        return -1;
    }
    return (*(s32 *)((u8 *)objective + 8));
}
/* localdecomp:end func_L07_00334A70 */

/* localdecomp:start func_L07_00334A98 */
/* Maps a number onto a piecewise linear curve: 10 to 45 gives 0.8 to 6, 45 to 100 gives 6 to 40,
   and above 100 it rises by 18 per 100 from 40. */
f32 func_L07_00334A98(s32 value) {
    if (value < 0x2D) {
        return (f32)(value - 0xA) / 35.0f * 5.2f + 0.8f;
    }
    if (value < 0x64) {
        return (f32)(value - 0x2D) / 55.0f * 34.0f + 6.0f;
    }
    return (f32)(value - 0x64) / 100.0f * 18.0f + 40.0f;
}
/* localdecomp:end func_L07_00334A98 */
