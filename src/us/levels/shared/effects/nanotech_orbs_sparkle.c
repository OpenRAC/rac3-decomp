#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0039DB90 (src/levels/shared/L01_00396B78.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_0039C670;
extern vu0_v4 D_L01_001E2A40_0039C670;
extern f32 hero_gravity_down_us[];
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_0039C670;
extern f32 hero_gravity_down_us[];
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_0039C670;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_0039C670 */
extern vu0_v4 D_L01_001E2A40_0039C670;
extern f32 hero_gravity_down_us[];
extern f32 nanotech_sparkle_speed_min_us, nanotech_sparkle_speed_max_us, nanotech_sparkle_size_us, nanotech_sparkle_second_size_us;
extern s32 D_L01_001DE1E4, nanotech_sparkle_color_us, nanotech_sparkle_second_color_us, nanotech_sparkle_color_alt_us;
__asm__(".extern D_L01_001DE1DC, 4");
__asm__(".extern D_L01_001DE1E0, 4");
__asm__(".extern D_L01_001DE1F4, 4");
__asm__(".extern D_L01_001DE1F8, 4");
__asm__(".extern D_L01_001DE1E4, 4");
__asm__(".extern D_L01_001DE1E8, 4");
__asm__(".extern D_L01_001DE1EC, 4");
__asm__(".extern D_L01_001DE1F0, 4");
void nanotech_orbs_sparkle(u8 *obj) {
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern s32 func_0037E1D8(s32);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern void func_00389158(vu0_v4 *, vu0_v4 *, vu0_v4 *, f32);
    extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
    vu0_v4 delta, axis, direction;
    u8 *state;
    s32 color;
    vec_sub_ab(&delta, &D_L01_001E2A40_0039C670, obj + 0x10);
    state=*(u8 **)(obj+0x68);
    func_003886E8((f32 *)&axis, hero_gravity_down_us, func_0037E250(nanotech_sparkle_speed_min_us * 0.0166666675f, nanotech_sparkle_speed_max_us * 0.0166666675f));
    func_00389158((vu0_v4 *)&direction, (vu0_v4 *)&axis, (vu0_v4 *)&delta, func_0037E2A8());
    if (state[0x47]) color = nanotech_sparkle_color_alt_us;
    else color = nanotech_sparkle_color_us;
    particle_spawn_drift(obj+0x10, &direction, color, nanotech_sparkle_size_us, D_L01_001DE1E4, func_0037E1D8(255)&255, 1, 64, 0);
    particle_spawn_drift(obj+0x10, &direction, nanotech_sparkle_second_color_us, nanotech_sparkle_second_size_us, D_L01_001DE1E4, func_0037E1D8(255)&255, 1, 64, 0);
}
/* localdecomp:end func_L01_0039C670 */
