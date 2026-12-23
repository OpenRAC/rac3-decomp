#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_00221098.h"

/* localdecomp:start func_L01_00409070 */
#include "vu0.h"
typedef int Quad_00409070 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_00409070;
typedef struct { Vec_00409070 a, b; } MobyShapePoint;
extern u8 zero_vector[8];
typedef struct { u8 pad[0xD4]; u8 *texture; } ParticleTextureRecord;
extern ParticleTextureRecord particle_type_textures[];
extern s32 func_003C2B88(void *, void *);
extern void rand_direction(void *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void vec3_lerp(void *, void *, void *, f32);
/* Gets points from func_003C2B88 in the scratchpad and spawns two sprite particles at each, a
   small one in core_colour and one six times larger in glow_colour. An entry with a second point
   puts them at a random spot between the two. Returns 0 when there are none. */
s32 moby_shape_sparks_spawn(void *source, s32 core_colour, s32 glow_colour) {
    Vec_00409070 pos, second, point;
    s32 count = func_003C2B88(source, 0);
    MobyShapePoint *entry;
    s32 i;
    s32 spin;
    s32 glow_life;
    u8 *particle;
    if (count == 0) return 0;
    entry = (MobyShapePoint *)0x70000000;
    for (i = 0; i < count; i++, entry++) {
        if (entry->b.w == 0.0f) {
            f32 f, g;
            *(Quad_00409070 *)&pos = *(Quad_00409070 *)&entry->a;
            pos.w = 1.0f;
            rand_direction(&second, 0.0f, entry->a.w);
            vec_add_ab(&pos, &pos, &second);
            spin = rand_range_signed(2.0f, 5.0f);
            f = rand_range(0.7f, 1.0f) * entry->a.w;
            particle_spawn_sprite(&pos, zero_vector, (rand_int(10, 15) * 5 + 2) / 6, core_colour, spin, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.0012f, 1);
            spin = -(spin * 2);
            glow_life = rand_int(10, 15);
            g = f * 6.0f;
            particle = particle_spawn_sprite(&pos, zero_vector, (glow_life * 5 + 2) / 6, glow_colour, spin, 0x30, 0x30, g * 210000.0f, 4200.0f, -0.0012f, 0);
            if (particle) particle[2] = *particle_type_textures[0].texture;
        } else {
            f32 f, g;
            *(Quad_00409070 *)&pos = *(Quad_00409070 *)&entry->a;
            *(Quad_00409070 *)&second = *(Quad_00409070 *)&entry->b;
            pos.w = 1.0f;
            second.w = 1.0f;
            vec3_lerp(&point, &pos, &second, rand_range(0.0f, 1.0f));
            point.x += rand_range(-entry->a.w * 0.4f, entry->a.w * 0.4f);
            point.y += rand_range(-entry->a.w * 0.4f, entry->a.w * 0.4f);
            point.z += rand_range(-entry->a.w * 0.4f, entry->a.w * 0.4f);
            spin = rand_range_signed(2.0f, 5.0f);
            f = rand_range(0.7f, 1.0f) * entry->a.w;
            particle_spawn_sprite(&point, zero_vector, (rand_int(10, 15) * 5 + 2) / 6, core_colour, spin, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.0012f, 1);
            spin = -(spin * 2);
            glow_life = rand_int(10, 15);
            g = f * 6.0f;
            particle = particle_spawn_sprite(&point, zero_vector, (glow_life * 5 + 2) / 6, glow_colour, spin, 0x30, 0x30, g * 210000.0f, 4200.0f, -0.0012f, 0);
            if (particle) particle[2] = *particle_type_textures[0].texture;
        }
    }
    return 1;
}
/* localdecomp:end func_L01_00409070 */
