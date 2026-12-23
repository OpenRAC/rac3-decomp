#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_00399D30 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; vu0_v4 pos; } A_00399D30;
extern u8 *phoenix_particle_textures[];
extern f32 rand_angle(void);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);

/* the unit vector at angle ang in the xy plane */
static __inline__ vu0_v4 angle_dir_00399D30(f32 ang) {
    vu0_v4 t;
    *(vu0_q *)&t = 0;
    t.x = fast_sin(ang);
    t.y = fast_cos(ang);
    return t;
}

/* Spawns one rising flame particle around the moby. */
void challenge_spawner_flame(void *moby_arg) {
    A_00399D30 *moby = moby_arg;
    vu0_v4 velocity;
    vu0_v4 position;
    int i;
    for (i = 0; i >= 0; i--) {
        s32 lifetime;
        u8 *particle;
        {
            vu0_v4 dir;
            dir = angle_dir_00399D30(rand_angle());
            {
                f32 sp = rand_range(4.0f, 6.0f) * 0.020000001f;
                f32 life = (sp + sp) / 0.002f;
                f32 k = rand_range(0.8f, 1.6f);
                lifetime = life;
                vec_set_length(&velocity, &dir, (1.2f - k) / life * 0.5f);
                velocity.z = sp;
                vec_set_length(&dir, &dir, k);
            }
            vec_add_ba(&position, &moby->pos, &dir);
        }
        {
            f32 z = rand_range(0.5f, 1.5f);
            s32 sign = rand_below(2) != 0 ? -2 : 2;
            z *= 210000.0f;
            particle = ((u8 *(*)(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32))particle_spawn_flame)(
                &position, &velocity, lifetime, 0x7FFFFFFF, sign, 0x7F, 0x7F, z, z, 0.002f, 0);
        }
        if (particle != 0) {
            particle[2] = phoenix_particle_textures[23][0];
            particle[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L03_00399D30 */

/* localdecomp:start func_L03_00399F38 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; u8 *p68; } A_00399F38;
extern u8 *phoenix_particle_textures[];
extern f32 rand_angle(void);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);

/* Spawns three particles around the foot of a rising spawner, taller the further it has risen. */
void challenge_spawner_dust(void *moby_arg) {
    A_00399F38 *moby = moby_arg;
    u8 *pvars = moby->p68;
    vu0_v4 velocity;
    vu0_v4 position;
    vu0_v4 dir;
    int i;
    for (i = 2; i >= 0; i--) {
        s32 lifetime;
        f32 size;
        u8 *particle;
        {
            f32 ang = rand_angle();
            vu0_v4 t;
            *(vu0_q *)&t = 0;
            t.x = fast_sin(ang);
            t.y = fast_cos(ang);
            dir = t;
        }
        vec_set_length(&velocity, &dir, rand_range(2.0f, 4.0f) * 0.020000001f);
        lifetime = rand_int(0x3C, 0x78);
        {
            f32 h = moby->pos.z - *(f32 *)(pvars + 0x44);
            if (h > 1.0f) h = 1.0f;
            size = rand_range(h * 0.5f, h);
        }
        vec_set_length(&dir, &dir, 1.7f);
        vec_add_ba(&position, &moby->pos, &dir);
        position.z = *(f32 *)(pvars + 0x44) + size * 0.5f;
        {
            s32 sign = rand_below(2) != 0 ? -2 : 2;
            particle = ((u8 *(*)(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32))particle_spawn_flame)(
                &position, &velocity, lifetime, 0x7FFFFFFF, sign, 0x7F, 0x20, size * 210000.0f, 0.0f, 0.0f, 0);
        }
        if (particle != 0) {
            particle[2] = phoenix_particle_textures[23][0];
            particle[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L03_00399F38 */

/* localdecomp:start func_L03_0039A118 */
#include "vu0.h"
extern u8 game_camera_position[];
extern u8 zero_vector_phoenix_attack;
extern u8 *phoenix_glow_particle_texture __attribute__((section(".data")));
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
/* Spawns a short glow particle most of the way from the moby towards the camera (probably), just
   above it. */
void challenge_spawner_glow(void *moby) {
    vu0_v4 position;
    vu0_v4 offset;
    u8 *particle;
    vec_sub_ab(&offset, game_camera_position, (u8 *)moby + 0x10);
    vec_set_length(&offset, &offset, 0.8f);
    vec_add_ba(&position, (u8 *)moby + 0x10, &offset);
    position.z += 0.625f;
    particle = particle_spawn_flame(&position, &zero_vector_phoenix_attack, 100, 0x7FFFFFFF, rand_below(2) != 0 ? -1 : 1, 0, 0x7F, 525000.0f, 525000.0f, 0, 0.0f);
    if (particle != 0) {
        particle[2] = phoenix_glow_particle_texture[0];
        particle[3] = 0x44;
    }
}
/* localdecomp:end func_L03_0039A118 */

/* localdecomp:start func_L03_0039A1F8 */
#include "vu0.h"
typedef struct { f32 ang; f32 spin; f32 h; f32 dh; } ChallengeSpawnerArc;
typedef struct { ChallengeSpawnerArc e[4]; u8 pad40[0x7F - 0x40]; u8 b7F; u8 b80; } ChallengeSpawnerArcVars;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; ChallengeSpawnerArcVars *p68; } A_0039A1F8;
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
extern void draw_lightning_bolt(void *, void *);
extern void challenge_spawner_draw_floor_bolts(void *);

/* Draws the spawner's glow and, for each of four arcs not yet latched (pvars+0x80), a crackling
   bolt that wanders around it. */
void challenge_spawner_draw(void *moby_arg) {
    A_0039A1F8 *moby = moby_arg;
    ChallengeSpawnerArcVars *pvars = moby->p68;
    vu0_v4 centre;
    int i;
    centre = moby->pos;
    centre.z += 1.7f;
    fx_billboard(&centre, 0x29, 0x20404040, 1, 0.8f, 0.0f, 0.0f);
    fx_billboard(&centre, 0x31, 0x80802020, 1, 1.0f, 0.0f, rand_angle());
    fx_billboard(&centre, 0x2C, 0xA0A0A0A0, 1, 0.2f, 0.0f, rand_angle());
    for (i = 0; i < 4; i++) {
        ChallengeSpawnerArc *arc = &pvars->e[i];
        vu0_v4 w;
        vu0_v4 v;
        if (((pvars->b80 >> i) ^ 1) & 1) {
            if (((pvars->b7F >> i) & 1) || rand_below(0x5A) == 0) {
                arc->h = rand_range(-0.95f, 1.15f);
                arc->dh = rand_range(-4.0f, 4.0f) * 0.020000001f;
                arc->ang = rand_angle();
                arc->spin = rand_range(-90.0f, 90.0f) * 0.017453292f * 0.020000001f;
                pvars->b7F &= ~(1 << i);
            }
            arc->h = arc->h + arc->dh;
            if (arc->h > 1.15f) {
                arc->h = 1.15f;
                arc->dh = -arc->dh;
            } else if (arc->h < -0.95f) {
                arc->h = -0.95f;
                arc->dh = -arc->dh;
            }
            arc->ang = angle_add(arc->ang, arc->spin);
            *(vu0_q *)&v = 0;
            v.x = fast_sin(arc->ang) * 2.2f;
            v.y = fast_cos(arc->ang) * 2.2f;
            v.z = arc->h;
            w = v;
            vec_add_ab(&w, &w, &centre);
            draw_lightning_bolt(&centre, &w);
        }
    }
    if (pvars->b80 != 0) challenge_spawner_draw_floor_bolts(moby);
}
/* localdecomp:end func_L03_0039A1F8 */

/* localdecomp:start func_L03_0039A4C8 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; u8 *p68; } A_0039A4C8;
typedef struct { u8 pad0[0x44]; f32 f44; u8 pad48[0x28]; f32 f70; f32 f74; u8 pad78[8]; u8 b80; u8 b81; } ChallengeSpawnerBoltVars;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern void draw_lightning_bolt(void *, void *);
/* Draws a bolt down to the floor for each arc that is latched and has not yet released its
   flash. */
void challenge_spawner_draw_floor_bolts(void *moby_arg) {
    A_0039A4C8 *moby = moby_arg;
    ChallengeSpawnerBoltVars *pvars = (ChallengeSpawnerBoltVars *)moby->p68;
    f32 angle = pvars->f74;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (((pvars->b80 & ~pvars->b81) >> i) & 1) {
            vu0_v4 centre;
            vu0_v4 end;
            vu0_v4 offset = {0, 0, 0, 0};
            centre = moby->pos;
            centre.z += 1.7f;
            offset.x = pvars->f70 * fast_sin(angle);
            offset.y = pvars->f70 * fast_cos(angle);
            end = offset;
            vec_add_ab(&end, &centre, &end);
            end.z = pvars->f44;
            draw_lightning_bolt(&centre, &end);
        }
        angle = angle_add(angle, 1.5707964f);
    }
}
/* localdecomp:end func_L03_0039A4C8 */

/* localdecomp:start func_L03_0039A5D0 */
#include "vu0.h"
extern void vec_scale(void *, void *, f32);
extern void vec_jitter(f32 *v, f32 r);
extern void fx_loop_strip(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);

/* Draws a jagged five-point lightning bolt between two points with a glow at the far end. */
void draw_lightning_bolt(void *from, void *to) {
    vu0_v4 point;
    vu0_v4 step;
    f32 points[5][4];
    int i;
    vec_sub_ba(&step, to, from);
    vec_scale(&step, &step, 0.25f);
    point = *(vu0_v4 *)from;
    for (i = 0; i < 5; i++) {
        *(vu0_v4 *)points[i] = point;
        if (i != 0 && i != 4) {
            vec_jitter(points[i], 0.3f);
        }
        points[i][3] = 0.05f;
        vec_add_ab(&point, &point, &step);
    }
    fx_loop_strip(points, 0.05f, 4.0f, 0.0f, 0x17, 0x17, 6, -1, 0x80802020, 0);
    fx_billboard(to, 0x31, -1, 1, 0.15f, 0.0f, rand_angle());
    fx_billboard(to, 0x31, 0x80802020, 1, 0.6f, 0.0f, rand_angle());
}
/* localdecomp:end func_L03_0039A5D0 */

/* localdecomp:start func_L03_0039A780 */
typedef struct BurstParticle {
    u8 pad0[2];
    u8 b2;
    u8 pad3[5];
    u8 b8;
} BurstParticle;
typedef BurstParticle *(*Spawn_0039A780)(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 rand_int(s32, s32);

/* -1 or 1 at random */
static __inline__ s32 rsign_0039A780(void) {
    return rand_below(2) ? -1 : 1;
}

/* Spawns a flash and twenty pairs of blue sparks at a point. */
void spawn_blue_burst(void *position) {
    BurstParticle *flash;
    s32 frame = 0;
    s32 i;

    flash = ((Spawn_0039A780)particle_spawn_flame)(position, &zero_vector_phoenix_attack, 15, 0xFFFFFF, 1, 0x7F, 0x7F, 420000.0f, 210000.0f, 0.0f, 0);
    if (flash != 0) {
        frame = flash->b8 + 0x20;
        flash->b2 = *phoenix_particle_textures[89];
    }
    flash = ((Spawn_0039A780)particle_spawn_flame)(position, &zero_vector_phoenix_attack, 15, 0x802020, 1, 0x40, 0x20, 630000.0f, 630000.0f, 0.0f, 0);
    if (flash != 0) {
        flash->b2 = *phoenix_particle_textures[89];
        flash->b8 = frame;
    }
    for (i = 0; i < 20; i++) {
        f32 velocity[4];
        s32 lifetime;
        f32 size;
        BurstParticle *spark;

        {
            f32 s = (rand_range(-1.0f, 1.0f) + 4.0f) * 0.0200000014f;
            f32 x = rand_angle();
            f32 y = rand_angle();
            dir_from_angles(velocity, s, x, y);
        }
        lifetime = rand_int(-10, 10) + 30;
        size = rand_range(-0.4f, 0.4f) + 0.8f;
        {
            s32 sign = rsign_0039A780();

            spark = ((Spawn_0039A780)particle_spawn_flame)(position, velocity, lifetime, 0x802020, sign, 0x40, 0x20, size * 210000.0f, size * 210000.0f, 0.00392f, 0);
            if (spark != 0) {
                frame = spark->b8 + 0x20;
                spark->b2 = *phoenix_particle_textures[89];
            }
        }
        {
            s32 sign = rsign_0039A780();

            spark = ((Spawn_0039A780)particle_spawn_flame)(position, velocity, lifetime, 0xF7F7F7, sign, 0x30, 0x30, size * 0.6f * 210000.0f, size * 0.6f * 210000.0f, 0.00392f, 0);
            if (spark != 0) {
                spark->b2 = *phoenix_particle_textures[89];
                spark->b8 = frame;
            }
        }
    }
}
/* localdecomp:end func_L03_0039A780 */
