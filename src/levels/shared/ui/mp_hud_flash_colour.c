#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_005E0ED8 */
extern void angle_add(float, float);
/* Turns a moby's yaw back by a quarter turn, for use as a radar blip rotation. */
void mp_radar_blip_heading(struct Moby *moby)
{
    angle_add(moby->rotation.z, -DEG_TO_RAD(90.0f));
}
/* localdecomp:end func_L39_005E0ED8 */

/* localdecomp:start func_L39_005E0F00 */
__asm__(".extern D_L39_0024C580, 16");
__asm__(".extern D_L39_0024C588, 16");
__asm__(".extern D_L39_0024C590, 16");
__asm__(".extern D_001D8264_sda, 4");
extern s32 mp_hud_flash_frames[2];
extern f32 mp_hud_flash_phase[2];
extern long mp_hud_flash_colours[1];
extern float D_001D8264_sda;
extern long colour_lerp(f32, s32, s32);

/* Advances a team's flash effect: while flash frames remain the output color blends from white
   towards the given color in a repeating cycle, afterwards it is the color itself. */
void mp_hud_flash_colour(s32 team, long colour)
{
    if (mp_hud_flash_frames[team] != 0) {
        mp_hud_flash_phase[team] += D_001D8264_sda;
        if (mp_hud_flash_phase[team] > 1.0f) {
            mp_hud_flash_phase[team] = 0.0f;
        }
        mp_hud_flash_colours[team] = colour_lerp(mp_hud_flash_phase[team], 0x80FFFFFF, colour);
        mp_hud_flash_frames[team]--;
    } else {
        mp_hud_flash_colours[team] = colour;
    }
}
/* localdecomp:end func_L39_005E0F00 */
