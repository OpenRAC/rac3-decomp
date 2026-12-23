#include "common.h"

typedef struct {
    u8 pad0[128];
    u8 position[9700 - 128];
    u8 body_kind;
} S_1A4BE0_00325868;

/* localdecomp:start func_L23_00325868 */
extern S_1A4BE0_00325868 D_001A4BE0;
extern f32 func_0038CF00(void *, void *);
extern void func_L23_004CF590(s32, s32, void *);

/* When the hero is playing as body kind 0 and comes within 4 units of the moby, hands control to
   that moby as body kind 2. */
void func_L23_00325868(u8 *moby) {
    if (D_001A4BE0.body_kind == 0) {
        if (func_0038CF00(D_001A4BE0.position, moby + 16) < 4.0f) {
            func_L23_004CF590(2, 90, moby);
        }
    }
}
/* localdecomp:end func_L23_00325868 */
