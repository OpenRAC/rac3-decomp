#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_003E1550 */
extern void projectile_curve_release(int);
extern void moby_remove(void *);
/* Frees the blob's projectile curve slot, if it has pvars, and removes the moby. */
void infector_blob_remove(struct Moby *moby)
{
    struct N90BulletVars *vars = moby->pvar;
    if (vars != 0) {
        projectile_curve_release(vars->unk_28);
    }
    moby_remove(moby);
}
/* localdecomp:end func_L01_003E1550 */

/* localdecomp:start func_L01_003E1590 */
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void rand_direction(void *, f32, f32);
extern void vec_scale(f32 *, f32 *, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void gravity_up(void *, void *);
extern void vec_set_length(f32 *, f32 *, f32);
extern void particle_spawn_spark(void *, void *, s32, f32, f32);
extern u8 *particle_smoke_textures[], *particle_glob_textures[], *particle_bubble_textures[];
/* Emits the Infector blob's particles around it: each of four kinds on a random third of frames
   or so. */
void infector_blob_particles(u8 *blob) {
    vu0_v4 position, velocity, offset, direction;
    if (rand_below(3) == 0) {
        s32 life, spin;
        struct Particle *p;
        rand_direction(&velocity, 0.035f, 0.05f);
        vec_scale((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, blob + 0x10);
        life = (rand_int(10, 30) * 5 + 2) / 6;
        /* BUG: the limits are the wrong way round, so this is always -1; 3 times in this
           function. */
        spin = rand_int(-1, -3);
        p = particle_spawn_sprite(&position, &velocity, life, 0x5A182, spin, 64, 0, 126000.0078125f, 231000.0f, 0.009600000455975533f, 0);
        if (p) {
            p->blend = rand_below(2) ? 0x48 : 0x44;
            p->texture = *particle_smoke_textures[0];
        }
    }
    if (rand_below(3) == 0) {
        s32 life, spin;
        struct Particle *p;
        rand_direction(&velocity, 0.01f, 0.04f);
        vec_scale((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, blob + 0x10);
        life = (rand_int(10, 30) * 5 + 2) / 6;
        spin = rand_int(-1, -3);
        p = particle_spawn_sprite(&position, &velocity, life, 0x5A182, spin, 64, 0, 105000.0f, 84000.0f, 0.009600000455975533f, 0);
        if (p) {
            p->blend = rand_below(2) ? 0x48 : 0x44;
            p->texture = *particle_glob_textures[0];
        }
    }
    if (rand_below(3) == 0) {
        s32 life, spin;
        struct Particle *p;
        rand_direction(&velocity, 0.01f, 0.03f);
        vec_scale((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, blob + 0x10);
        life = (rand_int(10, 30) * 5 + 2) / 6;
        spin = rand_int(-1, -3);
        p = particle_spawn_sprite(&position, &velocity, life, 0x5A182, spin, 64, 0, 84000.0f, 42000.0f, 0.009600000455975533f, 0);
        if (p) {
            p->blend = rand_below(2) ? 0x48 : 0x44;
            p->texture = *particle_bubble_textures[0];
        }
    }
    if (rand_below(3) == 0) {
        rand_direction(&velocity, 0.01f, 0.03f);
        vec_scale((f32 *)&offset, (f32 *)&velocity, 20.0f);
        vec_add_ab(&position, &offset, blob + 0x10);
        gravity_up(blob + 0x10, &direction);
        vec_set_length((f32 *)&direction, (f32 *)&direction, -rand_range(0.01f, 0.05f));
        particle_spawn_spark(&position, &direction, 0x4005A182, -1.0f, -0.006000000052154064f);
    }
}
/* localdecomp:end func_L01_003E1590 */

/* localdecomp:start func_L01_003E1990 */
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern struct Particle *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);

/* Puffs one gas cloud at a random point within 0.6 units of point. */
void infector_blob_gas(void *point) {
    f32 angle;
    f32 radius, b, c;
    s32 life;
    s32 i;
    struct Particle *cloud;
    f32 position[4];

    i = 0;
    do {
        i--;
        angle = rand_angle();
        radius = rand_range(0.0f, 0.6f);
        b = rand_range(0.0f, 1.75f);
        c = rand_range(2.0f, 5.0f);
        life = rand_int(100, 160);
        position[0] = fast_cos(angle) * radius;
        position[1] = fast_sin(angle) * radius;
        position[2] = 0.0f;
        vec_add_ba(position, position, point);
        cloud = particle_spawn_gas_cloud(position, 0x5005C162, 0x0005C162, b, c, life);
        if (cloud != 0) {
            cloud->blend = rand_below(3) != 0 ? 0x48 : 0x44;
        }
    } while (i >= 0);
}
/* localdecomp:end func_L01_003E1990 */
