#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/01_veldin/effects/scene_smoke_puff_update.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_00423E20 */
extern struct Moby *moby_array;
extern struct Moby *moby_array_end;
extern u32 veldin_scene_mobys[];
__asm__(".extern D_L01_001E6F20, 16");
extern struct Moby *moby_array_end_sda;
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
    struct Moby *other = moby_array;
    u8 *lead_moby = (u8 *)veldin_scene_mobys[0];
    struct Moby *nearest = 0;
    f32 nearest_distance = 9999.0f;
    SmokePuffParams puff;
    vu0_v4 position;
    vu0_v4 velocity;
    s32 extra_life;
    if (other < moby_array_end) {
        do {
            if (other->oclass == 0x19B1) {
                f32 distance = func_0040E518(lead_moby + 0x10, &other->position);
                if (distance < nearest_distance) { nearest_distance = distance; nearest = other; }
            }
            other++;
        } while (other < moby_array_end_sda);
    }
    if (nearest != 0) {
        puff = *(SmokePuffParams *)&D_001D6AC0_sda;
        puff.rgba = 0x20406070;
        puff.end_rgba = 0x152030;
        puff.life = 0x50;
        puff.unk_04 = 120.0f;
        puff.unk_08 = 80.0f;
        puff.unk_0C = 0.080000005f;
        extra_life = func_00443948(0x32);
        position = nearest->position;
        position.z -= 2.8f;
        qzero(&velocity);
        func_0044BF48(&velocity, puff.unk_0C);
        velocity.z = 0;
        particle_spawn_smoke_puff(&position, &velocity, puff.rgba, puff.end_rgba, puff.life, (s32)(puff.unk_08 + extra_life), (s32)(puff.unk_04 + extra_life), func_00443948(2));
    }
}
/* localdecomp:end func_L01_00423E20 */

/* localdecomp:start func_L01_00424010 */
extern f32 func_004439C0(f32 a, f32 b);
extern void func_0040E620(void *dst, void *src, f32 s);
extern void *func_003CD878(s32, void *, void *, s32, s32, f32);
extern void *func_003AEA58(s32, void *, void *, s32, f32);
extern void func_004AAC98(s32, s32, void *, s32);

/* Sends one projectile or falling object (two kinds, chosen at random) at the moby's position
   plus offset: it starts 10 to 20 units higher and up to 15 to each side and heads back with
   some jitter. The second kind of roll may add a sound. */
void scene_spawn_incoming(struct Moby *moby, vu0_v4 *offset) {
    vu0_v4 offset_copy;
    vu0_v4 start;
    vu0_v4 from_offset;
    vu0_v4 velocity;
    void *spawned;
    offset_copy = *offset;
    from_offset.x = func_004439C0(-15.0f, 15.0f);
    from_offset.y = func_004439C0(-15.0f, 15.0f);
    from_offset.z = func_004439C0(10.0f, 20.0f);
    velocity = from_offset;
    func_0040E620(&velocity, &velocity, -0.5f);
    func_0044BF48(&velocity, 0.3f);
    vec_add_ba(&start, &moby->position, &from_offset);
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
