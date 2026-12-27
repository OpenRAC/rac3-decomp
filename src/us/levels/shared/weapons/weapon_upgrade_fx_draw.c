#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_render.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_00390B50 */
extern struct ScreenState screen_state_us;
extern void fx_screen_rect_us(s32, s32, s32, s32, s32);
extern f32 quad_ease_out(f32);
extern void weapon_upgrade_fx_glows_draw(void *);


/* Draw callback of the held-weapon effect: during its first 15 frames or so lays a fading white
   quad over the screen, then draws the glows. */
void weapon_upgrade_fx_draw_us(struct Moby *a0) {
    s32 n = ((WeaponUpgradeFxDrawVars *)a0->pvar)->frames_left;

    if (n >= 0x6A) {
        f32 t = quad_ease_out((f32)(n - 0x69) / 15.0f);
        s32 c = t * 128.0f;

        c = (c << 24) | 0xFFFFFF;
        ((void (*)(s32, s32, s32, s32, unsigned long))fx_screen_rect_us)(0, screen_state_us.height, 0, screen_state_us.width, c);
    }
    weapon_upgrade_fx_glows_draw(a0);
}
/* localdecomp:end func_L01_00390B50 */
