#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_003BE9C0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BE9C0;
__asm__(".extern D_L08_001DE818, 4");
__asm__(".extern D_L08_001DE81C, 4");
__asm__(".extern D_L08_001DE820, 4");
__asm__(".extern D_L08_001DE824, 4");
extern s32 glare_spray_count;
extern s32 glare_spray_life;
extern f32 glare_spray_scatter;
extern f32 glare_spray_speed;
extern void rand_direction(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *out, void *v, f32 r);
extern s32 rand_int(s32, s32);
extern void *particle_spawn_glare(void *, void *, s32, f32);

/* Sprays `glare_spray_count` glare streaks from a point, each in a random direction added to the base
   velocity, with random speed and life scaled from the level's tuning values. */
void glare_spray(V4_003BE9C0 *origin, V4_003BE9C0 *base_velocity, f32 scale) {
    V4_003BE9C0 position;
    V4_003BE9C0 velocity;
    f32 speed;
    s32 i;
    s32 life;

    position = *origin;
    for (i = 0; i < glare_spray_count; i++) {
        speed = glare_spray_scatter * scale;
        rand_direction(&velocity, speed * 0.5f, speed);
        vec_add_ab(&velocity, &velocity, base_velocity);
        vec_set_length(&velocity, &velocity, rand_range(glare_spray_speed * 0.5f, glare_spray_speed) * 0.020000001f);
        life = (rand_int((f32)glare_spray_life * 0.5f, glare_spray_life) * 5 + 2) / 6;
        particle_spawn_glare(&position, &velocity, life, rand_range(10.0f, 15.0f) * 0.00040000002f);
    }
}
/* localdecomp:end func_L08_003BE9C0 */

/* localdecomp:start func_L08_003BEB20 */
#include "vu0.h"

extern u8 spark_zero_velocity[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void func_L01_00451E78(void *, s32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void glare_spray(V4_003BE9C0 *, V4_003BE9C0 *, f32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void moby_remove(void *);

/* Once the moby is hit, breaks it into debris, sprays glares from two points on it, spawns a
   class 0x1CF3 moby and removes it. */
void aquatos_glare_breakable_update(u8 *moby) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    f32 scale;

    if (damage_queue_get(moby, -1, 0) == 0) {
        return;
    }
    func_L01_00451FE0(moby, 0x3F, spark_zero_velocity, 1.0f, 3.0f, 1.0f, 3.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    moby_play_sound(0, 0, moby);
    scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    func_L01_00451E78(moby, 1, 0.0f);
    *(vu0_q *)&a = 0;
    *(vu0_q *)&b = 0;
    a.x = -0.46f;
    b.x = 8.06f;
    vec_rotate_by_matrix(&a, &a, moby + 0xC0);
    vec_rotate_by_matrix(&b, &b, moby + 0xC0);
    vec_scale(&c, &a, scale);
    vec_add_ab(&a, &c, moby + 0x10);
    vec_scale(&c, &b, scale);
    vec_add_ab(&b, &c, moby + 0x10);
    vec_scale(&c, moby + 0xE0, -1.0f);
    glare_spray((V4_003BE9C0 *)&a, (V4_003BE9C0 *)&c, scale);
    glare_spray((V4_003BE9C0 *)&b, (V4_003BE9C0 *)&c, scale);
    moby_spawn_at_moby(moby, 0x1CF3, 0);
    moby_remove(moby);
}
/* localdecomp:end func_L08_003BEB20 */
