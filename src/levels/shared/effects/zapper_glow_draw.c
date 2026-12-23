#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C24F0 */
extern s32 colour_pulse_step(void *, s32, s32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_point_position(void *, s32, void *);
extern void fx_billboard(void *, int, int, int, float, float, float);

/* Draw callback for the zapper enemy: eases its color toward a pulsing color chosen by its mode
   and state, and draws a glow at joint point 0. */
void zapper_glow_draw(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 joint_pos[0x10];
    u8 state;

    if (moby[0x95] == 0) {
        *(s32 *)(pvars + 0x328) = colour_pulse_step(pvars + 0x32C, 0x40108010, 0x40042004, 0.16755162f);
    } else if (moby[0x95] == 2) {
        state = moby[0x20];
        if (state == 7 || state == 9 || state == 8) {
            *(s32 *)(pvars + 0x328) = colour_pulse_step(pvars + 0x32C, 0x40101080, 0x40040420, 0.16755162f);
        } else {
            *(s32 *)(pvars + 0x328) = colour_pulse_step(pvars + 0x32C, 0x40108080, 0x40084040, 0.16755162f);
        }
    } else {
        *(s32 *)(pvars + 0x328) = colour_pulse_step(pvars + 0x32C, 0x40108080, 0x40084040, 0.16755162f);
    }
    *(s32 *)(moby + 0x78) = colour_lerp(*(s32 *)(pvars + 0x328), *(s32 *)(moby + 0x78), 0.90400004f);
    moby_point_position(moby, 0, joint_pos);
    fx_billboard(joint_pos, 0xB, *(s32 *)(moby + 0x78), 1, 0.25f, 0.08f, 0.0f);
}
/* localdecomp:end func_L05_003C24F0 */
