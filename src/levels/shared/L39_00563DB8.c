#include "common.h"

/* localdecomp:start func_L39_00563DB8 */
extern s32 D_L39_00241128[];
extern s32 D_L39_0024B514;
extern f32 func_L01_004C93D8(void);
extern s32 func_L39_00565008(u8 *, f32);
extern void func_003C2F58(s32, s32, u8 *);
extern void func_L39_00563E40(u8 *);
extern void func_L39_005640A0(u8 *);
extern void func_L39_00564498(u8 *);

/* Draw callback of the shield: while the game is not paused and the shield is active, finds the
   player's joint position and draws the arcs, sphere and trails. */
void func_L39_00563DB8(u8 *moby)
{
    u8 *pvars;

    if (D_L39_00241128[0] == 0) {
        pvars = *(u8 **)(moby + 104);
        if (func_L39_00565008(moby, func_L01_004C93D8()) && D_L39_0024B514 != 40) {
            func_003C2F58(*(s32 *)(*(u8 **)(pvars + 64) + 9508), 10, pvars + 48);
            func_L39_00563E40(moby);
            func_L39_005640A0(moby);
            func_L39_00564498(moby);
        }
    }
}
/* localdecomp:end func_L39_00563DB8 */
