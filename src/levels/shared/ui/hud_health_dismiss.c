#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0047B3D8 */
extern u8 hud_health_built;
extern void gui_element_set_flags(s32, s32, s32);
extern s32 hud_health_screen(s32);
extern s32 gui_screen_pause(s32);
/* If the health HUD is built, hides its container and moves its screen from state 1 to 2.
   Returns whether it did. */
s32 hud_health_dismiss(void) {
    if (hud_health_built != 0) {
        gui_element_set_flags(0x90000, 1, 0);
        return gui_screen_pause(hud_health_screen(0));
    }
    return 0;
}
/* localdecomp:end func_L01_0047B3D8 */

/* localdecomp:start func_L01_0047B420 */
extern s32 D_L01_001D80A0;
extern s32 hud_health_screen(s32 a0);
extern s32 gui_screen_resume(s32 a0);
extern void gui_element_set_flags(s32 a0, s32 a1, s32 a2);
/* Moves the health HUD screen from state 2 back to 1, showing its container again if
   D_L01_001D80A0 (probably its timer) is nonzero. Returns 1 if the state changed. */
s32 hud_health_resume(void) {
    if (gui_screen_resume(hud_health_screen(0)) != 0) {
        if (D_L01_001D80A0 != 0) gui_element_set_flags(0x90000, 1, 1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0047B420 */

/* localdecomp:start func_L01_0047B470 */
/* Does nothing. */
void func_L01_0047B470(void) {

}
/* localdecomp:end func_L01_0047B470 */
