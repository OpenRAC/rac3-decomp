#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L32_003B40F0 */
extern f32 lobbed_bomb_marker_spin_start;
__asm__(".extern D_L32_001DED0C, 4");
extern f32 lobbed_bomb_marker_spin_end;
__asm__(".extern D_L32_001DED08, 4");
extern f32 lobbed_bomb_marker_fade_in_progress;
__asm__(".extern D_L32_001DECFC, 4");
extern s32 lobbed_bomb_marker_color_start;
__asm__(".extern D_L32_001DECF8, 4");
extern s32 lobbed_bomb_marker_color_end;
__asm__(".extern D_L32_001DECF4, 4");
extern f32 lobbed_bomb_marker_start_scale;
__asm__(".extern D_L32_001DED00, 4");
extern f32 lobbed_bomb_marker_size;
__asm__(".extern D_L32_001DED10, 4");
extern f32 D_L32_001DED04;
__asm__(".extern D_L32_001DED04, 4");
extern f32 lerp(f32, f32, f32);
extern f32 angle_add(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);

/* Draws a spinning sprite at the end point of the projectile's arc, probably a landing marker.
   Its spin speed, size and color follow the flight progress, and it fades in over the first part
   of the flight. */
void lobbed_bomb_landing_marker_draw(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 one = 1.0f;
    f32 t;
    f32 fade;
    s32 color;
    u8 *target_pos;

    t = lerp(lobbed_bomb_marker_spin_start, lobbed_bomb_marker_spin_end, *(f32 *)(pvars + 0x34));
    t = angle_add(*(f32 *)(pvars + 0x44), t);
    fade = *(f32 *)(pvars + 0x34) / lobbed_bomb_marker_fade_in_progress;
    *(f32 *)(pvars + 0x44) = t;
    if (one < fade) {
        fade = one;
    }
    target_pos = pvars + 0x10;
    color = (colour_lerp(lobbed_bomb_marker_color_start, lobbed_bomb_marker_color_end, *(f32 *)(pvars + 0x34)) & 0xFFFFFF) | ((s32)(fade * 128.0f) << 24);
    t = lerp(lobbed_bomb_marker_start_scale, one, fade);
    fx_billboard(target_pos, 0x27, color, 0, lobbed_bomb_marker_size * t, D_L32_001DED04, *(f32 *)(pvars + 0x44));
}
/* localdecomp:end func_L32_003B40F0 */
