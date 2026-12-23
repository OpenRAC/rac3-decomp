#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L20_003CFB08 */
extern f32 vec_distance_xy(f32 *, f32 *);
extern f32 final_boss_game_camera[];
__asm__(".extern D_L20_001E2E80, 16");
extern f32 approach_float(f32 *, f32, f32);
extern f32 orb_warp_size;
__asm__(".extern D_L20_001DEB80, 4");
extern void distortion_l20_quad_draw(u8 *, f32);
extern f32 red_orb_glow_phase;
__asm__(".extern D_L20_001DF178, 4");
extern s32 red_orb_glow_color_a;
__asm__(".extern D_L20_001DF170, 4");
extern s32 red_orb_glow_color_b;
__asm__(".extern D_L20_001DF174, 4");
extern f32 red_orb_glow_speed_min;
__asm__(".extern D_L20_001DF17C, 4");
extern f32 red_orb_glow_speed_max;
__asm__(".extern D_L20_001DF180, 4");
extern f32 red_orb_beam_width;
__asm__(".extern D_L20_001DF184, 4");
extern u32 red_orb_beam_tip_color;
__asm__(".extern D_L20_001DF188, 4");
extern u32 red_orb_beam_center_color;
__asm__(".extern D_L20_001DF18C, 4");
extern f32 green_orb_glow_pulse_angle;
__asm__(".extern D_L20_001DF220, 4");
extern s32 green_orb_glow_color_a;
__asm__(".extern D_L20_001DF218, 4");
extern s32 green_orb_glow_color_b;
__asm__(".extern D_L20_001DF21C, 4");
extern f32 green_orb_glow_pulse_rate_min;
__asm__(".extern D_L20_001DF224, 4");
extern f32 green_orb_glow_pulse_rate_max;
__asm__(".extern D_L20_001DF228, 4");
extern f32 green_orb_beam_width;
__asm__(".extern D_L20_001DF22C, 4");
extern u32 green_orb_beam_color_a;
__asm__(".extern D_L20_001DF230, 4");
extern u32 green_orb_beam_color_b;
__asm__(".extern D_L20_001DF234, 4");
extern f32 green_orb_blast_max_radius;
__asm__(".extern D_L20_001DF23C, 4");
extern f32 green_orb_blast_grow_speed;
__asm__(".extern D_L20_001DF240, 4");
extern s32 final_boss_zero_vector;
__asm__(".extern D_L20_001D66B0, 16");
extern void draw_callback2_add(void (*)(void *), void *);

/* Eases the distortion quad's size by the camera's horizontal distance (2.0 when far, 0.5
   between 1 and 2 units, 0 within 1) and draws it at the moby. */
void distortion_quad_draw_by_distance(u8 *moby) {
    f32 distance = vec_distance_xy((f32 *)(moby + 0x10), final_boss_game_camera);
    if (distance <= 2.0f && 1.0f < distance) {
        approach_float(&orb_warp_size, 0.5f, 0.2f);
    } else if (distance <= 1.0f) {
        approach_float(&orb_warp_size, 0.0f, 0.2f);
    } else {
        approach_float(&orb_warp_size, 2.0f, 0.1f);
    }
    distortion_l20_quad_draw(moby, orb_warp_size);
}
/* localdecomp:end func_L20_003CFB08 */
