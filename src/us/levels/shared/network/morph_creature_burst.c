#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `morph_creature_burst` in src/levels/shared/network/mp_is_valid_target.c.
 * Constants changed from PAL to NTSC-U: 0.002 -> 0.00166667; 0.02 -> 0.0166667; 25 -> 30; 47 ->
 * 57; 250 -> 300.
 */
/* localdecomp:start func_L39_00528298 */
#include "vu0.h"
extern s32 D_L39_0024D5E0_b;
extern struct GameCameraMp game_camera_mp_us;
__asm__(".extern D_L39_0024AB80_00528298, 4");
extern f32 D_L39_0024AB80_00528298;
__asm__(".extern D_L39_0024AB84, 4");
extern f32 morph_burst_debris_rise_speed_us;
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_00528298(void);
extern f32 rand_range_signed_mp_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void particle_spawn_growing_mp_us(void *, void *, s32, s32, s32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void particle_spawn_pulled_puff_mp_us(void *, void *, s32);
extern void morph_creature_list_remove(s32);
extern void moby_remove_us(void *);

/* Spawns two bursts of particles around the moby's position (about 33 and 50 minus a global count):
 * first random puffs, then ones flying with a random speed in a direction turned from the angle
 * toward a fixed point. */
void morph_creature_burst_us(struct Moby *o) {
    vu0_v4 v0;
    vu0_v4 v1;
    s32 i;
    f32 a, b, c;
    f32 ang, spd, dir, s;

    for (i = 0; i < 0x21 - D_L39_0024D5E0_b; i++) {
        a = rand_range_mp_us(0.0f, 0.37f);
        b = func_L39_005B25C8_00528298();
        c = func_L39_005B25C8_00528298();
        dir_from_angles_us(&v1, a, b, c);
        v1.z += rand_range_mp_us(0.35f, 0.6f);
        vec_add_ba(&v1, &v1, &o->position);
        a = rand_range_mp_us(0.00166666682f, 0.0166666675f);
        b = func_L39_005B25C8_00528298();
        c = func_L39_005B25C8_00528298();
        dir_from_angles_us(&v0, a, b, c);
        particle_spawn_growing_mp_us(&v1, &v0, 0x4F20507F, 0x102F, rand_int_mp_us(0x1E, 0x39), 150000.0f);
    }
    for (i = 0; i < 0x32 - D_L39_0024D5E0_b; i++) {
        ang = fast_atan2_us(game_camera_mp_us.x - o->position.x, game_camera_mp_us.y - o->position.y);
        rand_range_signed_mp_us(1.0f, 2.0f);
        v0.x = o->position.x + rand_range_signed_mp_us(0.0f, 0.15f);
        v0.y = o->position.y + rand_range_signed_mp_us(0.0f, 0.15f);
        v0.z = o->position.z + rand_range_signed_mp_us(0.0f, 0.15f);
        s = D_L39_0024AB80_00528298;
        spd = s * 0.0166666675f;
        dir = angle_add_us(ang, rand_range_signed_mp_us(0.0f, -1.5707964f));
        v1.x = fast_cos_us(dir) * spd;
        v1.y = fast_sin_us(dir) * spd;
        s = morph_burst_debris_rise_speed_us;
        v1.z = s * 0.0166666675f;
        particle_spawn_pulled_puff_mp_us(&v0, &v1, 0x12C);
    }
    morph_creature_list_remove((s32)o);
    moby_remove_us(o);
}
/* localdecomp:end func_L39_00528298 */
