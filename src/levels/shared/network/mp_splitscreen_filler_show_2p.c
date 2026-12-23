#include "common.h"

/* localdecomp:start func_L39_005DEBD0 */
extern u8 D_L39_00243914;
extern s32 D_L39_00243910;
extern s32 *D_L39_00241120[];
extern void func_003E82F8(s32);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* Shows the split-screen filler pictures used with two players (the first two of the three) and
   records the frame count passed in. */
void func_L39_005DEBD0(s32 frames) {
    if (D_L39_00243914) {
        func_003E82F8((*D_L39_00241120[0] < 2) ? 0 : 4);
        D_L39_00243910 = frames;
        func_L01_00516AA0(0x80000, 1, 1);
        func_L01_00516AA0(0x80001, 1, 1);
        func_L01_00516AA0(0x80002, 1, 1);
        func_L01_00516AA0(0x80003, 1, 0);
    }
}
/* localdecomp:end func_L39_005DEBD0 */

/* localdecomp:start func_L39_005DEC68 */
extern u8 D_L39_00243914;
extern s32 D_L39_00243910;
extern s32 *D_L39_00241120[];
extern void func_003E82F8(s32);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* Shows the split-screen filler pictures used with three players (the first and third) and
   records the frame count passed in. */
void func_L39_005DEC68(s32 frames) {
    if (D_L39_00243914) {
        func_003E82F8((*D_L39_00241120[0] < 2) ? 0 : 4);
        D_L39_00243910 = frames;
        func_L01_00516AA0(0x80000, 1, 1);
        func_L01_00516AA0(0x80001, 1, 0);
        func_L01_00516AA0(0x80002, 1, 0);
        func_L01_00516AA0(0x80003, 1, 1);
    }
}
/* localdecomp:end func_L39_005DEC68 */
