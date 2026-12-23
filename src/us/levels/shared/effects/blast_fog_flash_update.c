#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0034C378 (src/levels/shared/L01_00348620.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0x228];
    s32 w228;
    f32 f22C;
    u8 pad230[8];
    f32 f238;
    f32 f23C;
    u8 pad240[0x10];
    s32 w250;
    s32 w254;
    s32 w258;
} Entry;
extern Entry fog_flash_view_settings_us;

/* localdecomp:start func_L01_0034B920 */
extern u8 D_L01_001DFA64_0034B920;
extern u8 level_fog_green_us;
extern u8 level_fog_blue_us;
extern f32 D_L01_001DFA68_0034B920;
extern f32 level_fog_far_dist_us;
extern f32 level_fog_near_intensity_us;
extern f32 level_fog_far_intensity_us;
void blast_fog_flash_update(u8 *obj)
{
    extern void func_00388398(s32 *);
    extern void func_L01_003FFAC8_0034B920(void);
    f32 t, r, g, b, a, x, y, z;
    if (*(s32 *)(obj + 0x4C) > 0) {
        func_00388398((s32 *)(obj + 0x4C));
        t = (f32)*(s32 *)(obj + 0x4C) / 30.0f;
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
        fog_flash_view_settings_us.w250 = (s32)r;
        fog_flash_view_settings_us.w254 = (s32)g;
        fog_flash_view_settings_us.w258 = (s32)b;
        *(f32 *)&fog_flash_view_settings_us.w228 = a;
        y += (255.0f - y) * t;
        z += (100.0f - z) * t;
        x += (*(f32 *)(obj + 0x48) * 1024.0f * 0.4f - x) * t;
        fog_flash_view_settings_us.f238 = y;
        fog_flash_view_settings_us.f23C = z;
        fog_flash_view_settings_us.f22C = x;
        func_L01_003FFAC8_0034B920();
    }
}
/* localdecomp:end func_L01_0034B920 */
