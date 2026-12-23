#include "common.h"
#include "names/levels/data_35.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct { u8 pad[0x1C]; s32 kind; } VidcomicRocketAimEntry;
typedef struct { u8 pad[0x100]; VidcomicRocketAimEntry entries[4]; } VidcomicRocketAimVars;

typedef struct { u8 pad[0x1C]; s32 mode; } Row;
typedef struct { u8 pad[0x100]; Row rows[4]; } State;

/* localdecomp:start func_L35_003A29A8 */
#include "vu0.h"

typedef struct VidcomicSparkVector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) VidcomicSparkVector;

extern f32 vidcomic_spark_y_spread;
__asm__(".extern D_L35_001DE9D0, 4");
extern f32 vidcomic_spark_z_speed_max;
__asm__(".extern D_L35_001DE9D4, 4");
extern f32 vidcomic_spark_gravity_max;
__asm__(".extern D_L35_001DE9D8, 4");
extern f32 vidcomic_spark_scatter_radius;
__asm__(".extern D_L35_001DE9DC, 4");
extern u8 *particle_type_textures[];
extern f32 rand_range(f32, f32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* Sprays count yellow spark sprites from around a point, thrown roughly along the given
   direction with random spread. */
void vidcomic_spark_spray(u8 *position, u8 *direction, s32 count, s32 lifetime, f32 speed, f32 scale) {
    VidcomicSparkVector start;
    VidcomicSparkVector velocity;
    u8 *particle;
    s32 i;
    s32 color;
    s32 texture_set;
    s32 texture;
    f32 size;

    for (i = 0; i < count; i++) {
        size = scale;
        texture_set = 0x75;
        velocity = *(VidcomicSparkVector *)direction;
        velocity.x *= rand_range(speed * 0.3f, speed) * 0.016666668f;
        velocity.y = rand_range(-vidcomic_spark_y_spread, vidcomic_spark_y_spread) * 0.016666668f;
        velocity.z = rand_range(0.0f, vidcomic_spark_z_speed_max) * 0.016666668f;
        rand_direction(&start, 0.0f, vidcomic_spark_scatter_radius);
        vec_add_ab(&start, &start, position);
        color = rand_below(3) ? 0xFFF2B3 : 0xFFE361;
        if (rand_below(2)) {
            texture = rand_int(2, 3);
            size *= rand_range(0.5f, 0.7f);
        } else {
            texture = rand_int(1, 3);
            texture_set = 0x7F;
            size *= rand_range(0.25f, 0.35f);
        }
        particle = particle_spawn_spinning_sprite(&start, &velocity, lifetime, rand_int(-8, 8), color | 0x7F000000, color & 0xFFFFFF,
                              size * 210000.0f, 42000.0f, rand_range(vidcomic_spark_gravity_max * 0.5f, vidcomic_spark_gravity_max), 0);
        if (particle != 0) {
            particle[2] = particle_type_textures[texture_set][texture];
            particle[3] = rand_below(2) ? 0x44 : 0x48;
        }
    }
}
/* localdecomp:end func_L35_003A29A8 */
