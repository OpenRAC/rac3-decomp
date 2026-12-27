#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_enemy_glow_spawn.h"
#include "structs/moby.h"
#include "structs/particle.h"


/* localdecomp:start func_L30_003A2DE8 */
#include "vu0.h"


__asm__(".extern D_L30_001DEA00, 8");
extern vu0_v4 vidcomic_enemy_glow_offset __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DE908, 4");
__asm__(".extern D_L30_001DE90C, 4");
__asm__(".extern D_L30_001DE914, 4");
__asm__(".extern D_L30_001DE918, 4");
__asm__(".extern D_L30_001DE91C, 4");
__asm__(".extern D_L30_001DE920, 4");
__asm__(".extern D_L30_001DE924, 4");

extern s32 vidcomic_enemy_glow_color;
extern f32 vidcomic_enemy_glow_size;
extern s32 vidcomic_enemy_halo_side_color;
extern s32 vidcomic_enemy_halo_front_color;
extern f32 vidcomic_enemy_halo_size;
extern f32 vidcomic_enemy_halo_end_size;
extern s32 vidcomic_enemy_halo_life;
extern s32 zero_vector;
extern u8 *glow_particle_textures __attribute__((section(".data")));
extern u8 *vidcomic_burst_particle_textures __attribute__((section(".data")));
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern struct Particle *particle_spawn_fading_sprite(void *, s32, s32, s32, f32, f32);

/* Draws the glow at an offset point of the moby: two particles whose size, opacity and color
   grow as the offset points towards negative y (probably towards the camera). */
void vidcomic_enemy_glow_spawn(struct Moby *moby) {
    vu0_v4 offset;
    vu0_v4 position;
    f32 facing;
    s32 alpha;
    struct Particle *particle;

    vec_rotate_by_matrix(&offset, &vidcomic_enemy_glow_offset, &moby->matrix[0]);
    vec_add_ba(&position, &offset, &moby->position);
    facing = -offset.y / vec_length(&offset);
    if (facing >= -0.1f) {
        if (facing < 0.6f) {
            facing = 0.6f;
        }
        alpha = (u8)(s32)(facing * 96.0f);
        particle = particle_spawn_sprite(&position, &zero_vector, 2, vidcomic_enemy_glow_color | (alpha << 24), 0, alpha, alpha, (facing * (vidcomic_enemy_glow_size * 0.5f) + vidcomic_enemy_glow_size * 0.5f) * 210000.0f,
                              (facing * (vidcomic_enemy_glow_size * 0.5f) + vidcomic_enemy_glow_size * 0.5f) * 210000.0f,
                              0.0f, 0);
        if (particle != 0) {
            particle->texture = glow_particle_textures[0];
        }
    }
    {
        s32 color = colour_lerp(vidcomic_enemy_halo_side_color, vidcomic_enemy_halo_front_color, facing);
        particle = particle_spawn_fading_sprite(&position, color, color & 0xFFFFFF, (vidcomic_enemy_halo_life * 5 + 2) / 6,
                              vidcomic_enemy_halo_size * (facing * 0.35f + 0.35f + 0.3f), vidcomic_enemy_halo_end_size);
        if (particle != 0) {
            particle->texture = vidcomic_burst_particle_textures[1];
        }
    }
}
/* localdecomp:end func_L30_003A2DE8 */
