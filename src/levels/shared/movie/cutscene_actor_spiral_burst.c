#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_movie.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L07_004249A0 */
#include "vu0.h"


extern CutscenePlayback annihilation_playing_scene;
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void *particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* On one cutscene frame (given as a 60 Hz count, converted to 50 Hz) bursts particles around
   scene moby number actor and winds a spiral of them down around it. */
void cutscene_actor_spiral_burst(s32 frame, s32 actor) {
    vu0_v4 pos;
    vu0_v4 velocity;
    vu0_v4 centre;
    struct Moby *moby;
    s32 i;
    f32 radius;
    f32 degrees;
    f32 angle;

    if (annihilation_playing_scene.frame == (frame * 5 + 2) / 6) {
        moby = ((u8 **)&annihilation_playing_scene.actors[0])[actor];
        qzero(&centre);
        centre.z = 0.6f;
        vec_add_ab(&centre, &moby->position, &centre);
        radius = 0.1f;
        for (i = 0; i < 8; i++) {
            pos = centre;
            vec_jitter(&pos, 0.6f);
            qzero(&velocity);
            velocity.z = rand_range(0.0f, 0.010000001f);
            particle_spawn_drift(&pos, &velocity, 0x60008060, rand_range(1.5f, 2.5f), 100, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
        }
        qzero(&centre);
        centre.z = 0.90000004f;
        vec_add_ab(&centre, &moby->position, &centre);
        for (i = 0; i < 720; i += 10) {
            degrees = (f32)i;
            pos = centre;
            angle = degrees * 0.017453292f;
            pos.x += radius * fast_cos(angle);
            pos.y += radius * fast_sin(angle);
            pos.z -= degrees * 0.003f;
            radius += 0.015f;
            qzero(&velocity);
            velocity.z = 0.026f;
            particle_spawn_drift(&pos, &velocity, 0x50008030, rand_range(0.2f, 0.5f), 100, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
}
/* localdecomp:end func_L07_004249A0 */
