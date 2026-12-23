#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003DDB90 */
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00443B88(void *, f32, f32);
extern s32 func_00382468(s32);
extern void func_L01_0046C470(void *, void *, s32, s32, s32, s32, s32, s32, f32);

/* Emits a puff of drifting smoke-like particles from the moby: from class point 0 while
   animation 1 plays, otherwise from its bounding sphere center. */
void func_L05_003DDB90(u8 *moby) {
    vu0_v4 position;
    vu0_v4 velocity;
    vu0_v4 jitter;
    s32 i;

    if (moby[0x42] == 1) {
        func_003C2F58(moby, 0, &position);
    } else {
        func_0038CE20(&position, moby, 0.0009765625f);
    }
    func_L01_00443B88(&velocity, 0.020000001f, 0.040000003f);
    func_L01_0046C470(&position, &velocity, 0x50808080, 0x1E, func_00382468(0xFF) & 0xFF, 0, 0x40, 0, 0.5f);
    for (i = 0; i < 3; i++) {
        func_L01_00443B88(&jitter, 0.0f, 0.0066600004f);
        vec_add_ab(&velocity, &velocity, &jitter);
        func_L01_0046C470(&position, &velocity, 0x40807070, 0x1E, func_00382468(0xFF) & 0xFF, 0, 0x40, 0, 0.3f);
    }
}
/* localdecomp:end func_L05_003DDB90 */
