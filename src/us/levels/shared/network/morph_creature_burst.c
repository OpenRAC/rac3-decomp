#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005287B0 (src/levels/shared/L39_00524E00.c): 0.002 -> 0.00166667; 0.02 -> 0.0166667; 25 -> 30; 47 -> 57; 250 -> 300 */
/* localdecomp:start func_L39_00528298 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_005287B0;
typedef struct { u8 pad0[0x10]; V_005287B0 pos; } MorphCreaturePosView;
typedef struct { u8 pad0[0x140]; f32 x; f32 y; } MorphBurstCameraView;
extern s32 D_L39_0024D5E0_b;
extern MorphBurstCameraView game_camera_mp_us;
__asm__(".extern D_L39_0024AB80_00528298, 4");
extern f32 D_L39_0024AB80_00528298;
__asm__(".extern D_L39_0024AB84, 4");
extern f32 morph_burst_debris_rise_speed_us;
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_00528298(void);
extern f32 rand_range_signed_mp_us(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void particle_spawn_growing_mp_us(void *, void *, s32, s32, s32, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void particle_spawn_pulled_puff_mp_us(void *, void *, s32);
extern void morph_creature_list_remove(s32);
extern void func_003BD360(void *);

/* Spawns two bursts of particles around the moby's position (about 33 and 50 minus a global count):
 * first random puffs, then ones flying with a random speed in a direction turned from the angle
 * toward a fixed point. */
void morph_creature_burst(MorphCreaturePosView *o) {
    V_005287B0 v0;
    V_005287B0 v1;
    s32 i;
    f32 a, b, c;
    f32 ang, spd, dir, s;

    for (i = 0; i < 0x21 - D_L39_0024D5E0_b; i++) {
        a = rand_range_mp_us(0.0f, 0.37f);
        b = func_L39_005B25C8_00528298();
        c = func_L39_005B25C8_00528298();
        func_0037E4B8(&v1, a, b, c);
        v1.z += rand_range_mp_us(0.35f, 0.6f);
        vec_add_ba(&v1, &v1, &o->pos);
        a = rand_range_mp_us(0.00166666682f, 0.0166666675f);
        b = func_L39_005B25C8_00528298();
        c = func_L39_005B25C8_00528298();
        func_0037E4B8(&v0, a, b, c);
        particle_spawn_growing_mp_us(&v1, &v0, 0x4F20507F, 0x102F, rand_int_mp_us(0x1E, 0x39), 150000.0f);
    }
    for (i = 0; i < 0x32 - D_L39_0024D5E0_b; i++) {
        ang = func_00388A28(game_camera_mp_us.x - o->pos.x, game_camera_mp_us.y - o->pos.y);
        rand_range_signed_mp_us(1.0f, 2.0f);
        v0.x = o->pos.x + rand_range_signed_mp_us(0.0f, 0.15f);
        v0.y = o->pos.y + rand_range_signed_mp_us(0.0f, 0.15f);
        v0.z = o->pos.z + rand_range_signed_mp_us(0.0f, 0.15f);
        s = D_L39_0024AB80_00528298;
        spd = s * 0.0166666675f;
        dir = func_00389380(ang, rand_range_signed_mp_us(0.0f, -1.5707964f));
        v1.x = func_00388960(dir) * spd;
        v1.y = func_00388978(dir) * spd;
        s = morph_burst_debris_rise_speed_us;
        v1.z = s * 0.0166666675f;
        particle_spawn_pulled_puff_mp_us(&v0, &v1, 0x12C);
    }
    morph_creature_list_remove((s32)o);
    func_003BD360(o);
}
/* localdecomp:end func_L39_00528298 */
