#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00340BA8 */
typedef struct {
    f32 x, y, z, w;
} JitteryBeamPoint;

extern u8 zero_vector;
extern u8 *glow_particle_textures __attribute__((section(".data")));
extern void vec3_lerp(void *, void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern void vec_cubic(f32, void *, void *, void *, void *, void *);
extern s32 rand_below(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Animates a beam from the moby to the point held in its pvars: jitters two control points at
   one and two thirds of the way, stores five points of the curve through them, and spawns two
   glow particles at the end point. */
void jittery_beam_update(u8 *moby) {
    JitteryBeamPoint control1;
    JitteryBeamPoint control2;
    u8 *pvars;
    JitteryBeamPoint *points;
    s32 i;
    s32 c;
    u8 *r;

    pvars = *(u8 **)(moby + 0x68);
    points = (JitteryBeamPoint *)(pvars + 0x30);
    vec3_lerp(&control1, moby + 0x10, *(void **)(pvars + 0x20), 0.333f);
    vec3_lerp(&control2, moby + 0x10, *(void **)(pvars + 0x20), 0.6667f);
    control1.x += rand_range_signed(0.0f, 0.5f);
    control1.y += rand_range_signed(0.0f, 0.5f);
    control1.z += rand_range_signed(0.0f, 1.5f);
    control2.x += rand_range_signed(0.0f, 0.5f);
    control2.y += rand_range_signed(0.0f, 0.5f);
    control2.z += rand_range_signed(0.0f, 1.5f);
    for (i = 0; i < 5; i++) {
        vec_cubic((f32)i * 0.25f, points, moby + 0x10, *(void **)(pvars + 0x20), &control1, &control2);
        points++;
    }
    c = rand_below(0xFF);
    r = particle_spawn_flame(*(void **)(pvars + 0x20), &zero_vector, 2, 0x802020, c, 0x60, 0x10, 420000.0f, 420000.0f, 0.0f, 1);
    if (r != 0) {
        r[2] = *glow_particle_textures;
    }
    c = (c + 0x80) % 0xFF;
    r = particle_spawn_flame(*(void **)(pvars + 0x20), &zero_vector, 2, 0x802020, c, 0x40, 0x60, 420000.0f, 420000.0f, 0.0f, 1);
    if (r != 0) {
        r[2] = *glow_particle_textures;
    }
}
/* localdecomp:end func_L30_00340BA8 */
