#include "common.h"

/* localdecomp:start func_L07_0031D4C8 */
typedef struct {
    u8 pad00[0x30];
    f32 offset_u;
    f32 offset_v;
    u8 pad38[8];
} Ref_0031D4C8;

typedef struct {
    s32 index;
    f32 speed_u;
    f32 speed_v;
} State_0031D4C8;

extern Ref_0031D4C8 *D_L07_001DA9F0;

/* Moby update that scrolls entry state->index of the table D_L07_001DA9F0 (probably texture
   offsets) by the two speeds in its pvars each frame, wrapping the offsets. */
void func_L07_0031D4C8(char *moby) {
    State_0031D4C8 *vars = *(State_0031D4C8 **)(moby + 0x68);

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        *(u8 *)(moby + 0x30) = 0xFF;
        *(u8 *)(moby + 0x20) = 1;
        break;
    case 1:
        if (vars->speed_u != 0.0f) {
            D_L07_001DA9F0[vars->index].offset_u += vars->speed_u * 0.020000001f;
            while (D_L07_001DA9F0[vars->index].offset_u > 1.0f)
                D_L07_001DA9F0[vars->index].offset_u -= 1.0f;
            while (D_L07_001DA9F0[vars->index].offset_u < -1.0f)
                D_L07_001DA9F0[vars->index].offset_u += 1.0f;
        }
        if (vars->speed_v != 0.0f) {
            D_L07_001DA9F0[vars->index].offset_v += vars->speed_v * 0.020000001f;
            while (D_L07_001DA9F0[vars->index].offset_v > 1.0f)
                D_L07_001DA9F0[vars->index].offset_v -= 1.0f;
            while (D_L07_001DA9F0[vars->index].offset_v < 1.0f)
                D_L07_001DA9F0[vars->index].offset_v += 1.0f;
        }
        break;
    }
}
/* localdecomp:end func_L07_0031D4C8 */
