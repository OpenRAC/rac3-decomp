#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L17_003BE210 */
typedef struct {
    /* 0x00 */ s32 cuboid;
} S_E210_D;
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
void cuboid_burst_update_crash_site(struct Moby *moby) {
    s32 level;
    S_E210_D *pvars = moby->pvar;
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
extern void moby_set_state(struct Moby *, s32, s32);
/* Setup for the controller above: enters state 1, sets byte +0x30 to 0xFF and clears the hidden
   flag. */
void cuboid_burst_init_crash_site(struct Moby *moby) {
    moby_set_state(moby, 1, -1);
    moby->update_dist = 0xFF;
    moby->mode_flags &= ~1;
}
/* localdecomp:end func_L17_003BE2F8 */

/* localdecomp:start func_L17_003BE338 */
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
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);

/* Bursts the moby: throws its pieces and spawns spinning sprites with random drift over a grid
   around it (size, counts and speeds come from level settings), then hides it, removes its
   collision and enters state 2. */
void cuboid_burst_explode_crash_site(struct Moby *moby) {
    vu0_v4 piece_velocity, pos, velocity;
    f32 step_x, step_y, speed;
    s32 i, j;

    vec_scale(&piece_velocity, &moby->matrix[2], 0.08f);
    crate_debris_spawn(moby, 0xFFFF, &piece_velocity, 0xFF, 0x32, 0, 0, 0x23, 0, 3,
                      2.0f, 4.0f, D_L17_001DE664, D_L17_001DE668, -1.0f, 0.0f, 1.0f, 1.0f);
    step_y = 1.0f / (f32)cuboid_burst_grid_rows_crash_site;
    step_x = 1.0f / (f32)cuboid_burst_grid_columns_crash_site;
    for (i = 0; i < cuboid_burst_grid_columns_crash_site; i++) {
        for (j = 0; j < cuboid_burst_grid_rows_crash_site; j++) {
            f32 r;
            pos.x = moby->position.x + (((f32)i + (f32)i) * step_x - 1.0f) * cuboid_burst_half_width_x_crash_site;
            r = rand_range(-cuboid_burst_jitter_y_crash_site, cuboid_burst_jitter_y_crash_site);
            pos.y = moby->position.y + (((f32)j + (f32)j) * step_y - 1.0f) * cuboid_burst_half_width_y_crash_site + r;
            pos.z = moby->position.z;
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
    moby->in_view = 0;
    moby->collision = 0;
    moby->state = 2;
    moby->mode_flags |= 1;
}
/* localdecomp:end func_L17_003BE338 */
