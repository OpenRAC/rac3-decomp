#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_ui.h"
extern struct FogFlashViewSettings fog_flash_view_settings_us;

/* localdecomp:start func_L01_0034B920 */
extern u8 D_L01_001DFA64_0034B920;
extern u8 level_fog_green_us;
extern u8 level_fog_blue_us;
extern f32 D_L01_001DFA68_0034B920;
extern f32 level_fog_far_dist_us;
extern f32 level_fog_near_intensity_us;
extern f32 level_fog_far_intensity_us;
/* While the blast's flash timer runs, blends the probable fog color and near and far values from
   the white flash back to the level's own (`level_fog_red` to `level_fog_far_intensity`) and
   applies them. */
void blast_fog_flash_update_us(struct BlastFogFlashVars *obj)
{
    extern void timer_tick_us(s32 *);
    extern void func_L01_003FFAC8_0034B920(void);
    f32 t, r, g, b, a, x, y, z;
    if (obj->timer_4C > 0) {
        timer_tick_us(&obj->timer_4C);
        t = (f32)obj->timer_4C / 30.0f;
        r = D_L01_001DFA64_0034B920;
        g = level_fog_green_us;
        b = level_fog_blue_us;
        a = D_L01_001DFA68_0034B920;
        x = level_fog_far_dist_us;
        y = level_fog_near_intensity_us;
        z = level_fog_far_intensity_us;
        r += (255.0f - r) * t;
        g += (255.0f - g) * t;
        b += (255.0f - b) * t;
        a += (0.0f - a) * t;
        fog_flash_view_settings_us.value250 = (s32)r;
        fog_flash_view_settings_us.value254 = (s32)g;
        fog_flash_view_settings_us.value258 = (s32)b;
        *(f32 *)&fog_flash_view_settings_us.zero228 = a;
        y += (255.0f - y) * t;
        z += (100.0f - z) * t;
        x += (obj->camera_distance * 1024.0f * 0.4f - x) * t;
        fog_flash_view_settings_us.max238 = y;
        fog_flash_view_settings_us.hundred23_c = z;
        fog_flash_view_settings_us.scaled22_c = x;
        func_L01_003FFAC8_0034B920();
    }
}
/* localdecomp:end func_L01_0034B920 */
