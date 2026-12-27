#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_camera.h"


/* localdecomp:start func_L24_003A8668 */
#include "vu0.h"
extern struct CameraTransform camera_transform_museum;
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_smoke_puff(void *, void *, u32, s32, s32, s32, s32, s32);
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);

/* Bursts the moby into 90 colored particles thrown upwards, probably shakes the screen
   (`camera_transform_museum`) and damages everything within a ball around it. */
void exhibit_fighter_burst(struct Moby *moby) {
    vu0_v4 pos;
    vu0_v4 vel;
    s32 i;
    f32 height;
    u8 r, g, b, a;
    s32 life, size, size_extra;
    u32 colour;

    camera_transform_museum.shake = 0.075f;
    camera_transform_museum.timer = 0x21;
    camera_transform_museum.timer_2C = 0;
    r = 10;
    for (i = 0; i < 90; i++) {
        qzero(&pos);
        vec_jitter(&pos, 1.5f);
        height = 1.5f - (fabs_asm(pos.x) + fabs_asm(pos.y)) * 0.5f;
        vec_add_ab(&pos, &pos, &moby->position);
        vel.x = rand_range(-1.0f, 1.0f) * 0.020000001f;
        vel.y = rand_range(-1.0f, 1.0f) * 0.020000001f;
        vel.z = rand_range(4.0f, height * 6.5f + 5.0f) * 0.020000001f;
        g = rand_below(200);
        b = 0xC8;
        if (rand_below(2) == 0) {
            b = 0xFF;
        }
        a = rand_below(0x80) + 0x64;
        colour = (a << 24) | (r << 16) | (g << 8) | b;
        life = rand_below(10) + 30;
        size = rand_below(50) + 50;
        size_extra = rand_below(50);
        particle_spawn_smoke_puff(&pos, &vel, colour, 0, life, size, size_extra + 250, i & 1);
    }
    ball_damage_pushed(moby, &moby->position, 0x10000, 0, 1, 0, 2.0f, 10.0f, 1.0f);
}
/* localdecomp:end func_L24_003A8668 */
