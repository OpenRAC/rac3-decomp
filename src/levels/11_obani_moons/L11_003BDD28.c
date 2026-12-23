#include "common.h"

/* localdecomp:start func_L11_003BDD28 */
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_004C7D98(void *, void *);
extern void func_L11_003BDA60(void *, s32, void *, s32, s32, s32, s32, s32, u32, f32, f32);

/* Update of a breakable object: once it is hit, breaks it into pieces (mask 7) and leaves a
   class 0x1ED5 moby in its place. */
void func_L11_003BDD28(u8 *moby) {
    u8 up[16];

    func_L01_004C7D98(moby + 0x10, up);
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_L11_003BDA60(moby, 7, up, 1, 0x1ED5, 1, 1, 1, 0x80302020, 1.5f, 0.6f);
    }
}
/* localdecomp:end func_L11_003BDD28 */
