#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/01_veldin/effects/scene_smoke_puff_update.h"
#include "vu0.h"

/* localdecomp:start func_L01_00423E20 */
typedef struct { s16 f0; s16 pad; f32 f4; f32 f8; f32 fC; u32 f10; u32 f14; u32 f18; u32 f1C; } SmokePuffParams;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_423E20;
typedef struct { V4_423E20 a; V4_423E20 b; } S_B_423E20;
typedef struct { u8 p[0x10]; V4_423E20 v; u8 q[0x8A]; s16 fAA; u8 r[0x50]; } S_Obj_423E20;
extern S_Obj_423E20 *moby_array;
extern S_Obj_423E20 *moby_array_end;
extern u32 veldin_scene_mobys[];
__asm__(".extern D_L01_001E6F20, 16");
extern S_Obj_423E20 *moby_array_end_sda;
__asm__(".extern D_001E0020_sda, 4");
extern u8 D_001D6AC0_sda;
__asm__(".extern D_001D6AC0_sda, 4");
extern f32 func_0040E518(void *, void *);
extern s32 func_00443948(s32);
extern void func_0044BF48(void *, f32);
extern void particle_spawn_smoke_puff(void *, void *, u32, u32, s32, s32, s32, s32);
/* Finds the class 0x19B1 moby nearest to the scene's first moby and spawns a smoke puff just
   below it, with a little random drift and extra lifetime. */
void scene_smoke_puff_update(void) {
    S_Obj_423E20 *other = moby_array;
    u8 *lead_moby = (u8 *)veldin_scene_mobys[0];
    S_Obj_423E20 *nearest = 0;
    f32 nearest_distance = 9999.0f;
    SmokePuffParams puff;
    V4_423E20 position;
    V4_423E20 velocity;
    s32 extra_life;
    if (other < moby_array_end) {
        do {
            if (other->fAA == 0x19B1) {
                f32 distance = func_0040E518(lead_moby + 0x10, (u8 *)other + 0x10);
                if (distance < nearest_distance) { nearest_distance = distance; nearest = other; }
            }
            other++;
        } while (other < moby_array_end_sda);
    }
    if (nearest != 0) {
        puff = *(SmokePuffParams *)&D_001D6AC0_sda;
        puff.f14 = 0x20406070;
        puff.f18 = 0x152030;
        puff.f0 = 0x50;
        puff.f4 = 120.0f;
        puff.f8 = 80.0f;
        puff.fC = 0.080000005f;
        extra_life = func_00443948(0x32);
        position = nearest->v;
        position.z -= 2.8f;
        qzero(&velocity);
        func_0044BF48(&velocity, puff.fC);
        velocity.z = 0;
        particle_spawn_smoke_puff(&position, &velocity, puff.f14, puff.f18, puff.f0, (s32)(puff.f8 + extra_life), (s32)(puff.f4 + extra_life), func_00443948(2));
    }
}
/* localdecomp:end func_L01_00423E20 */

/* localdecomp:start func_L01_00424010 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_424010;
extern f32 func_004439C0(f32 a, f32 b);
extern s32 func_00443948(s32);
extern void func_0040E620(void *dst, void *src, f32 s);
extern void func_0044BF48(void *, f32);
extern void *func_003CD878(s32, void *, void *, s32, s32, f32);
extern void *func_003AEA58(s32, void *, void *, s32, f32);
extern void func_004AAC98(s32, s32, void *, s32);

/* Sends one projectile or falling object (two kinds, chosen at random) at the moby's position
   plus offset: it starts 10 to 20 units higher and up to 15 to each side and heads back with
   some jitter. The second kind of roll may add a sound. */
void scene_spawn_incoming(u8 *moby, V4_424010 *offset) {
    V4_424010 offset_copy;
    V4_424010 start;
    V4_424010 from_offset;
    V4_424010 velocity;
    void *spawned;
    offset_copy = *offset;
    from_offset.x = func_004439C0(-15.0f, 15.0f);
    from_offset.y = func_004439C0(-15.0f, 15.0f);
    from_offset.z = func_004439C0(10.0f, 20.0f);
    velocity = from_offset;
    func_0040E620(&velocity, &velocity, -0.5f);
    func_0044BF48(&velocity, 0.3f);
    vec_add_ba(&start, moby + 0x10, &from_offset);
    vec_add_ab(&start, &start, &offset_copy);
    if (func_00443948(2) == 0) {
        spawned = func_003CD878(0, &start, &velocity, 0, 200, 0.0f);
    } else {
        spawned = func_003AEA58(0, &velocity, &start, 0, 0.0f);
    }
    if (spawned != 0) {
        if (func_00443948(2) == 0) {
            func_004AAC98(0, 0, spawned, 0x1F7C);
        }
    }
}
/* localdecomp:end func_L01_00424010 */
