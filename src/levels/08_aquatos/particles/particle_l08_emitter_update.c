#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_0037CD98 */
typedef int Quad_0037CD98 __attribute__((mode(TI)));
typedef struct G_0037CD98 {
    u8 pad00[0x25C0];
    u8 *x25C0;
} G_0037CD98;

extern void moby_set_state(void *, s32, s32);
extern void particle_emitter_emit(void *);
extern G_0037CD98 hero;

/* Update of a particle emitter moby: on the first frame it copies the orientation of the hero's
   moby, then it emits every frame while the flag at pvars +0x24 is set. */
void particle_l08_emitter_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        moby_set_state(moby, 1, -1);
        moby[0x30] = 0xFF;
        *(Quad_0037CD98 *)(moby + 0xC0) = *(Quad_0037CD98 *)(hero.x25C0 + 0xC0);
        *(Quad_0037CD98 *)(moby + 0xD0) = *(Quad_0037CD98 *)(hero.x25C0 + 0xD0);
        *(Quad_0037CD98 *)(moby + 0xE0) = *(Quad_0037CD98 *)(hero.x25C0 + 0xE0);
        break;
    case 1:
        if (*(s32 *)(pvars + 0x24) != 0) {
            particle_emitter_emit(moby);
        }
        break;
    }
}
/* localdecomp:end func_L08_0037CD98 */

/* localdecomp:start func_L08_0037CE30 */
#include "vu0.h"

typedef struct V_0037CE30 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0037CE30;

extern u8 *aquatos_particle_texture_ids[];

extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern u8 *particle_spawn_drift(void *, void *, u32, s32, f32, s32, s32, s32, s32);

/* On one frame in N (N at pvars +0x20), spawns a drifting particle at a random point of a disc
   around the moby, moving along its axes. Speed, radius, size and lifetime are each drawn from a
   min/max pair in pvars. */
void particle_emitter_emit(void *moby_ptr) {
    u8 *moby = moby_ptr;
    V_0037CE30 position;
    V_0037CE30 velocity;
    u8 *pvars;
    u8 *particle;
    f32 angle;
    f32 radius;
    f32 size;
    s32 lifetime;
    s32 vis;

    pvars = *(u8 **)(moby + 0x68);
    if (rand_below(*(s32 *)(pvars + 0x20)) != 0) {
        return;
    }
    qzero(&velocity);
    velocity.z = rand_range(*(f32 *)pvars, *(f32 *)(pvars + 4)) * 0.020000001f;
    vec_rotate_by_matrix(&velocity, &velocity, moby + 0xC0);
    angle = rand_angle();
    radius = rand_range(*(f32 *)(pvars + 0x18), *(f32 *)(pvars + 0x1C));
    position.x = fast_cos(angle) * radius;
    position.y = fast_sin(angle) * radius;
    position.z = 0.0f;
    vec_rotate_by_matrix(&position, &position, moby + 0xC0);
    vec_add_ba(&position, &position, moby + 0x10);
    lifetime = ((rand_int(*(s32 *)(pvars + 0x10), *(s32 *)(pvars + 0x14)) * 5) + 2) / 6;
    size = rand_range(*(f32 *)(pvars + 8), *(f32 *)(pvars + 0xC));
    particle = particle_spawn_drift(&position, &velocity, 0x4F808080, lifetime, size, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
    if (particle != 0) {
        particle[2] = *aquatos_particle_texture_ids[0];
        particle[9] = ((*(s32 *)(pvars + 0x28) >> 5) << 4) + 4;
    }
}
/* localdecomp:end func_L08_0037CE30 */
