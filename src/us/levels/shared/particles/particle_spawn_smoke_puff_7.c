#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00464EC8 (src/levels/shared/L01_00463538.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00461960 */
typedef int Q_00464EC8 __attribute__((mode(TI)));
extern f32 tuned_puff_add_start_size_us;
__asm__(".extern D_L01_001D7EE8, 4");
extern s32 tuned_puff_add_min_life_us;
__asm__(".extern D_L01_001D7EF0, 4");
extern s32 tuned_puff_add_max_life_us;
__asm__(".extern D_L01_001D7EF4, 4");
extern u32 tuned_puff_add_start_colour_a_us;
__asm__(".extern D_L01_001D7ED8, 4");
extern u32 tuned_puff_add_start_colour_b_us;
__asm__(".extern D_L01_001D7EDC, 4");
extern u32 tuned_puff_add_end_colour_a_us;
__asm__(".extern D_L01_001D7EE0, 4");
extern u32 tuned_puff_add_end_colour_b_us;
__asm__(".extern D_L01_001D7EE4, 4");
extern f32 tuned_puff_blend_start_size_us;
__asm__(".extern D_L01_001D7EC8, 4");
extern s32 tuned_puff_blend_min_life_us;
__asm__(".extern D_L01_001D7ED0, 4");
extern s32 tuned_puff_blend_max_life_us;
__asm__(".extern D_L01_001D7ED4, 4");
extern u32 tuned_puff_blend_start_colour_a_us;
__asm__(".extern D_L01_001D7EB8, 4");
extern u32 tuned_puff_blend_start_colour_b_us;
__asm__(".extern D_L01_001D7EBC, 4");
extern u32 tuned_puff_blend_end_colour_a_us;
__asm__(".extern D_L01_001D7EC0, 4");
extern u32 tuned_puff_blend_end_colour_b_us;
__asm__(".extern D_L01_001D7EC4, 4");
extern u8 *particle_tuned_puff_add_textures_us[];
extern u8 *particle_split_smoke_textures_us[];
u8 *particle_spawn_tuned_puff_us(Q_00464EC8 *pos, Q_00464EC8 *vel, u8 flags, f32 size) {
    extern u8 *func_L01_0045E440(s32, s32);
    extern f32 func_0037E250(f32, f32);
    extern u32 func_003894A0(u32, u32, f32);
    extern s32 func_0037E1D8(s32);
    extern f32 rand_range_signed(f32, f32);
    u8 *p = func_L01_0045E440(12, 0);
    u8 *vars;
    if (p) {
        *(Q_00464EC8 *)(p + 0x10) = *pos;
        vars = p + 0x20;
        *(Q_00464EC8 *)(p + 0x20) = *vel;
        if (flags & 1) {
            f32 one = 1.0f, zero = 0.0f;
            f32 initialSize = tuned_puff_add_start_size_us;
            f32 low = (f32)tuned_puff_add_min_life_us;
            f32 high = (f32)tuned_puff_add_max_life_us;
            *(u32 *)(p + 4) = tuned_puff_add_start_colour_a_us;
            *(f32 *)(p + 0xC) = initialSize * 210000.0f;
            *(s16 *)(p + 0xA) = func_0037E250(low, high);
            *(u32 *)(vars + 0x14) = func_003894A0(tuned_puff_add_start_colour_a_us, tuned_puff_add_start_colour_b_us, func_0037E250(zero, one));
            *(u32 *)(vars + 0x18) = func_003894A0(tuned_puff_add_end_colour_a_us, tuned_puff_add_end_colour_b_us, func_0037E250(zero, one));
            {
                u8 texture = particle_tuned_puff_add_textures_us[0][0];
                p[3] = 0x48;
                p[2] = texture;
            }
        } else {
            f32 zero = 0.0f, one = 1.0f;
            f32 initialSize = tuned_puff_blend_start_size_us;
            f32 low = (f32)tuned_puff_blend_min_life_us;
            f32 high = (f32)tuned_puff_blend_max_life_us;
            *(u32 *)(p + 4) = tuned_puff_blend_start_colour_a_us;
            *(f32 *)(p + 0xC) = initialSize * 210000.0f;
            *(s16 *)(p + 0xA) = func_0037E250(low, high);
            *(u32 *)(vars + 0x14) = func_003894A0(tuned_puff_blend_start_colour_a_us, tuned_puff_blend_start_colour_b_us, func_0037E250(zero, one));
            *(u32 *)(vars + 0x18) = func_003894A0(tuned_puff_blend_end_colour_a_us, tuned_puff_blend_end_colour_b_us, func_0037E250(zero, one));
            {
                u8 texture = particle_split_smoke_textures_us[0][func_0037E1D8(8)];
                p[3] = 0x44;
                p[2] = texture;
            }
        }
        p[1] = 0;
        p[9] = 0x44;
        p[8] = func_0037E1D8(255);
        vars[0x1E] = rand_range_signed(1.0f, 4.0f);
        *(f32 *)(vars + 0x10) = size;
        vars[0x1F] = flags;
        if (flags & 4) *(s16 *)(p + 0xA) /= 2;
        vars[0x1D] = p[0xA];
    }
    return p;
}
/* localdecomp:end func_L01_00461960 */
