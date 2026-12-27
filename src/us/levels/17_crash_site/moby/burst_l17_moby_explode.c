#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

extern void burst_l17_moby_explode_us();

/* localdecomp:start func_L17_003BC610 */
extern f32 D_L17_001DE668_003BC610;
extern f32 D_L17_001DE66C_003BC610;
extern s32 D_L17_001DE670_003BC610;
extern s32 D_L17_001DE674_003BC610;
extern f32 burst_l17_sprite_jitter_y_us;
extern f32 burst_l17_sprite_speed_min_us;
extern f32 burst_l17_sprite_speed_max_us;
extern f32 burst_l17_sprite_rise_min_us;
extern f32 burst_l17_sprite_rise_max_us;
extern f32 burst_l17_sprite_gravity_us;
extern s32 burst_l17_sprite_life_us;
extern s32 burst_l17_sprite_start_color_us;
extern s32 burst_l17_sprite_end_color_us;
extern f32 burst_l17_sprite_start_size_us;
extern f32 burst_l17_sprite_end_size_us;
extern f32 D_L17_001DE6A4;
extern f32 D_L17_001DE6A8;
__asm__(".extern D_L17_001DE668_003BC610, 4");
__asm__(".extern D_L17_001DE66C_003BC610, 4");
__asm__(".extern D_L17_001DE670_003BC610, 4");
__asm__(".extern D_L17_001DE674_003BC610, 4");
__asm__(".extern D_L17_001DE678, 4");
__asm__(".extern D_L17_001DE67C, 4");
__asm__(".extern D_L17_001DE680, 4");
__asm__(".extern D_L17_001DE684, 4");
__asm__(".extern D_L17_001DE688, 4");
__asm__(".extern D_L17_001DE68C, 4");
__asm__(".extern D_L17_001DE690, 4");
__asm__(".extern D_L17_001DE694, 4");
__asm__(".extern D_L17_001DE698, 4");
__asm__(".extern D_L17_001DE69C, 4");
__asm__(".extern D_L17_001DE6A0, 4");
__asm__(".extern D_L17_001DE6A4, 4");
__asm__(".extern D_L17_001DE6A8, 4");
extern void vec_scale_us(void *, void *, f32);
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);

/* Bursts the moby apart: calls `crate_debris_spawn_us` with debris settings, then spawns a grid of
 * particles with random offsets and velocities across the moby's area, then sets state 2 and clears
 * its drawn byte. */
void burst_l17_moby_explode_us(struct Moby *self) {
    vu0_v4 v, pos, dir;
    f32 sx, sy, s;
    s32 i, j;

    vec_scale_us(&v, &self->matrix[2], 0.08f);
    crate_debris_spawn_us(self, 0xFFFF, &v, 0xFF, 0x3C, 0, 0, 0x23, 0, 3,
                      2.0f, 4.0f, D_L17_001DE6A4, D_L17_001DE6A8, -1.0f, 0.0f, 1.0f, 1.0f);
    sy = 1.0f / (f32)D_L17_001DE674_003BC610;
    sx = 1.0f / (f32)D_L17_001DE670_003BC610;
    for (i = 0; i < D_L17_001DE670_003BC610; i++) {
        for (j = 0; j < D_L17_001DE674_003BC610; j++) {
            f32 r;
            pos.x = self->position.x + (((f32)i + (f32)i) * sx - 1.0f) * D_L17_001DE668_003BC610;
            r = rand_range_us(-burst_l17_sprite_jitter_y_us, burst_l17_sprite_jitter_y_us);
            pos.y = self->position.y + (((f32)j + (f32)j) * sy - 1.0f) * D_L17_001DE66C_003BC610 + r;
            pos.z = self->position.z;
            s = rand_range_us(burst_l17_sprite_speed_min_us, burst_l17_sprite_speed_max_us) * 0.0166666675f;
            dir.x = rand_range_us(-1.0f, 1.0f);
            dir.y = rand_range_us(-1.0f, 1.0f);
            dir.z = 0.0f;
            vec_set_length_us(&dir, &dir, s);
            dir.z = rand_range_us(burst_l17_sprite_rise_min_us, burst_l17_sprite_rise_max_us) * 0.0166666675f;
            particle_spawn_spinning_sprite(&pos, &dir, burst_l17_sprite_life_us, 1, burst_l17_sprite_start_color_us, burst_l17_sprite_end_color_us, 0,
                              burst_l17_sprite_start_size_us * 210000.0f, burst_l17_sprite_end_size_us * 210000.0f, burst_l17_sprite_gravity_us);
        }
    }
    self->in_view = 0;
    self->collision = 0;
    self->state = 2;
    self->mode_flags |= 1;
}
/* localdecomp:end func_L17_003BC610 */
