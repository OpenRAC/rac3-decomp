#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L17_003BE210 */
typedef struct { s32 cuboid; } S_E210_D;
typedef struct { u8 p0[0x20]; u8 state; u8 p21[0x47]; S_E210_D *pvars; } S_E210_O;
extern u8 hero_position[];
extern s32 level_current;
extern s32 level_death_counts[];
extern s16 armor_worn[];
extern u32 help_record_273_flags[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void cuboid_burst_explode_crash_site();
extern void cuboid_burst_init_crash_site();
extern void help_show(s32, s32);
/* Update of a moby that bursts apart when the hero enters the cuboid in its pvars. Each frame it
   also asks for a help message once the level's entry in `level_death_counts` is at least 5, the armor
   worn is below 3 and the level's bit in `help_record_273_flags` is clear. */
void cuboid_burst_update_crash_site(S_E210_O *moby) {
    s32 level;
    S_E210_D *pvars = moby->pvars;
    switch (moby->state) {
    case 0:
        cuboid_burst_init_crash_site(moby);
        break;
    case 1:
        if (point_in_cuboid(hero_position, pvars->cuboid, 0) != 0) {
            moby_play_sound(0, 0, moby);
            cuboid_burst_explode_crash_site(moby);
        }
        break;
    case 2:
        break;
    }
    level = level_current;
    if (level_death_counts[level] < 5) return;
    if (armor_worn[0] < 3) {
        if ((help_record_273_flags[0] & (1 << level)) == 0) help_show(0x140F, 0x111);
    }
}
/* localdecomp:end func_L17_003BE210 */

/* localdecomp:start func_L17_003BE2F8 */
typedef struct { u8 p0[0x30]; u8 b30; u8 p31[3]; u16 mode_flags; } S_E2F8_O;
extern void moby_set_state(S_E2F8_O *, s32, s32);
/* Setup for the controller above: enters state 1, sets byte +0x30 to 0xFF and clears the hidden
   flag. */
void cuboid_burst_init_crash_site(S_E2F8_O *moby) {
    moby_set_state(moby, 1, -1);
    moby->b30 = 0xFF;
    moby->mode_flags &= ~1;
}
/* localdecomp:end func_L17_003BE2F8 */

/* localdecomp:start func_L17_003BE338 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BE338;
extern f32 cuboid_burst_half_width_x_crash_site;
extern f32 cuboid_burst_half_width_y_crash_site;
extern s32 cuboid_burst_grid_columns_crash_site;
extern s32 cuboid_burst_grid_rows_crash_site;
extern f32 cuboid_burst_jitter_y_crash_site;
extern f32 cuboid_burst_speed_min_crash_site;
extern f32 cuboid_burst_speed_max_crash_site;
extern f32 cuboid_burst_rise_speed_min_crash_site;
extern f32 cuboid_burst_rise_speed_max_crash_site;
extern f32 cuboid_burst_gravity_crash_site;
extern s32 cuboid_burst_life_frames_crash_site;
extern s32 cuboid_burst_start_colour_crash_site;
extern s32 cuboid_burst_end_colour_crash_site;
extern f32 cuboid_burst_start_size_crash_site;
extern f32 cuboid_burst_end_size_crash_site;
extern f32 D_L17_001DE664;
extern f32 D_L17_001DE668;
__asm__(".extern D_L17_001DE628, 4");
__asm__(".extern D_L17_001DE62C, 4");
__asm__(".extern D_L17_001DE630, 4");
__asm__(".extern D_L17_001DE634, 4");
__asm__(".extern D_L17_001DE638, 4");
__asm__(".extern D_L17_001DE63C, 4");
__asm__(".extern D_L17_001DE640, 4");
__asm__(".extern D_L17_001DE644, 4");
__asm__(".extern D_L17_001DE648, 4");
__asm__(".extern D_L17_001DE64C, 4");
__asm__(".extern D_L17_001DE650, 4");
__asm__(".extern D_L17_001DE654, 4");
__asm__(".extern D_L17_001DE658, 4");
__asm__(".extern D_L17_001DE65C, 4");
__asm__(".extern D_L17_001DE660, 4");
__asm__(".extern D_L17_001DE664, 4");
__asm__(".extern D_L17_001DE668, 4");
extern void vec_scale(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);

/* Bursts the moby: throws its pieces and spawns spinning sprites with random drift over a grid
   around it (size, counts and speeds come from level settings), then hides it, removes its
   collision and enters state 2. */
void cuboid_burst_explode_crash_site(u8 *moby) {
    V4_3BE338 piece_velocity, pos, velocity;
    f32 step_x, step_y, speed;
    s32 i, j;

    vec_scale(&piece_velocity, moby + 0xE0, 0.08f);
    func_L01_00451FE0(moby, 0xFFFF, &piece_velocity, 0xFF, 0x32, 0, 0, 0x23, 0, 3,
                      2.0f, 4.0f, D_L17_001DE664, D_L17_001DE668, -1.0f, 0.0f, 1.0f, 1.0f);
    step_y = 1.0f / (f32)cuboid_burst_grid_rows_crash_site;
    step_x = 1.0f / (f32)cuboid_burst_grid_columns_crash_site;
    for (i = 0; i < cuboid_burst_grid_columns_crash_site; i++) {
        for (j = 0; j < cuboid_burst_grid_rows_crash_site; j++) {
            f32 r;
            pos.x = *(f32 *)(moby + 0x10) + (((f32)i + (f32)i) * step_x - 1.0f) * cuboid_burst_half_width_x_crash_site;
            r = rand_range(-cuboid_burst_jitter_y_crash_site, cuboid_burst_jitter_y_crash_site);
            pos.y = *(f32 *)(moby + 0x14) + (((f32)j + (f32)j) * step_y - 1.0f) * cuboid_burst_half_width_y_crash_site + r;
            pos.z = *(f32 *)(moby + 0x18);
            speed = rand_range(cuboid_burst_speed_min_crash_site, cuboid_burst_speed_max_crash_site) * 0.020000001f;
            velocity.x = rand_range(-1.0f, 1.0f);
            velocity.y = rand_range(-1.0f, 1.0f);
            velocity.z = 0.0f;
            vec_set_length(&velocity, &velocity, speed);
            velocity.z = rand_range(cuboid_burst_rise_speed_min_crash_site, cuboid_burst_rise_speed_max_crash_site) * 0.020000001f;
            particle_spawn_spinning_sprite(&pos, &velocity, (cuboid_burst_life_frames_crash_site * 5 + 2) / 6, 1, cuboid_burst_start_colour_crash_site, cuboid_burst_end_colour_crash_site, 0,
                              cuboid_burst_start_size_crash_site * 210000.0f, cuboid_burst_end_size_crash_site * 210000.0f, cuboid_burst_gravity_crash_site);
        }
    }
    moby[0x31] = 0;
    *(s32 *)(moby + 0x98) = 0;
    moby[0x20] = 2;
    *(u16 *)(moby + 0x34) |= 1;
}
/* localdecomp:end func_L17_003BE338 */
