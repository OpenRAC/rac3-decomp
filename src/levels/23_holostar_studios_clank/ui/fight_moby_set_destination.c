#include "common.h"
#include "names/levels/level_23.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;

/* localdecomp:start func_L23_0039B990 */
/* Gives the moby a new destination: stores pos in its pvars at +0x550, sets the value at +0x3D4
   to 2 and raises the flag at +0x3B8. */
void fight_moby_set_destination(u8 *moby, V4 pos) {
    u8 *vars = *(u8 **)(moby + 0x68);
    *(V4 *)(vars + 0x550) = pos;
    *(s32 *)(vars + 0x3D4) = 2;
    *(s16 *)(vars + 0x3B8) = 1;
}
/* localdecomp:end func_L23_0039B990 */
