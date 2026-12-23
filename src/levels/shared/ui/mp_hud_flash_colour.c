#include "common.h"

/* localdecomp:start func_L39_005E0ED8 */
extern void func_0038DAB8(float, float);
/* Turns a moby's yaw (+0xF8) back by a quarter turn, for use as a radar blip rotation. */
void func_L39_005E0ED8(char *moby)
{
    func_0038DAB8(*(float *)(moby + 0xF8), -1.5707964f);
}
/* localdecomp:end func_L39_005E0ED8 */

/* localdecomp:start func_L39_005E0F00 */
__asm__(".extern D_L39_0024C580, 16");
__asm__(".extern D_L39_0024C588, 16");
__asm__(".extern D_L39_0024C590, 16");
__asm__(".extern D_001D8264_sda, 4");
extern s32 D_L39_0024C580[2];
extern f32 D_L39_0024C588[2];
extern long D_L39_0024C590[1];
extern float D_001D8264_sda;
extern long func_0038DBD8(f32, s32, s32);

/* Advances a team's flash effect: while flash frames remain the output color blends from white
   towards the given color in a repeating cycle, afterwards it is the color itself. */
void func_L39_005E0F00(s32 team, long colour)
{
    if (D_L39_0024C580[team] != 0) {
        D_L39_0024C588[team] += D_001D8264_sda;
        if (D_L39_0024C588[team] > 1.0f) {
            D_L39_0024C588[team] = 0.0f;
        }
        D_L39_0024C590[team] = func_0038DBD8(D_L39_0024C588[team], 0x80FFFFFF, (s32)colour);
        D_L39_0024C580[team]--;
    } else {
        D_L39_0024C590[team] = colour;
    }
}
/* localdecomp:end func_L39_005E0F00 */
