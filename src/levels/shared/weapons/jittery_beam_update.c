#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/particle.h"

/* localdecomp:start func_L30_00340BA8 */

extern u8 zero_vector;
extern u8 *glow_particle_textures __attribute__((section(".data")));
extern void vec3_lerp(void *, void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern void vec_cubic(f32, void *, void *, void *, void *, void *);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Animates a beam from the moby to the point held in its pvars: jitters two control points at
   one and two thirds of the way, stores five points of the curve through them, and spawns two
   glow particles at the end point. */
void jittery_beam_update(struct Moby *moby) {
    Vec4f control1;
    Vec4f control2;
    struct BeamEffect2Vars *pvars;
    Vec4f *points;
    s32 i;
    s32 c;
    struct Particle *r;

    pvars = moby->pvar;
    points = (Vec4f *)pvars->unk_30;
    vec3_lerp(&control1, &moby->position, pvars->colors_20, 0.333f);
    vec3_lerp(&control2, &moby->position, pvars->colors_20, 0.6667f);
    control1.x += rand_range_signed(0.0f, 0.5f);
    control1.y += rand_range_signed(0.0f, 0.5f);
    control1.z += rand_range_signed(0.0f, 1.5f);
    control2.x += rand_range_signed(0.0f, 0.5f);
    control2.y += rand_range_signed(0.0f, 0.5f);
    control2.z += rand_range_signed(0.0f, 1.5f);
    for (i = 0; i < 5; i++) {
        vec_cubic((f32)i * 0.25f, points, &moby->position, pvars->colors_20, &control1, &control2);
        points++;
    }
    c = rand_below(0xFF);
    r = particle_spawn_flame(pvars->colors_20, &zero_vector, 2, 0x802020, c, 0x60, 0x10, 420000.0f, 420000.0f, 0.0f, 1);
    if (r != 0) {
        r->texture = *glow_particle_textures;
    }
    c = (c + 0x80) % 0xFF;
    r = particle_spawn_flame(pvars->colors_20, &zero_vector, 2, 0x802020, c, 0x40, 0x60, 420000.0f, 420000.0f, 0.0f, 1);
    if (r != 0) {
        r->texture = *glow_particle_textures;
    }
}
/* localdecomp:end func_L30_00340BA8 */
