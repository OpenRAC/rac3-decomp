#include "common.h"

/* localdecomp:start func_L11_003BDE48 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BDE48;
extern void func_L01_004C7D98(void *, void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L11_003BDA60(u8 *, s32, V4_3BDE48 *, s32, s32, s32, s32, s32, f32, f32, s32);

/* Update of a breakable object: once it is hit, breaks it into pieces (mask 3) and leaves a
   class 0x1EDD moby in its place. */
void func_L11_003BDE48(u8 *moby)
{
    V4_3BDE48 up;

    func_L01_004C7D98(moby + 0x10, &up);
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_L11_003BDA60(moby, 3, &up, 1, 0x1EDD, 1, 1, 1, 2.0f, 1.0f, 0x80302020);
    }
}
/* localdecomp:end func_L11_003BDE48 */
