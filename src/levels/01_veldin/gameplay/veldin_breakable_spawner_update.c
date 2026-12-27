#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003D9428 */
extern u8 zero_vector[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void func_004AABF0(s32, s32, void *);
extern void crate_debris_spawn(f32, f32, f32, f32, f32, f32, f32, f32, void *, s32, void *, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void *moby_spawn_at_moby(void *, s32, s32);
extern void func_00439300(void *);

/* Update of a breakable moby: once it has a pending hit, plays its class sound 0, throws its
   debris pieces, spawns a moby of class 0x1E80 at its place, drops bolts and calls func_00439300
   on it (probably removing it). */
void veldin_breakable_spawner_update(struct Moby *moby) {
    struct Moby *spawned;
    if (damage_queue_get(moby, -1, 0) != 0) {
        func_004AABF0(0, 0, moby);
        crate_debris_spawn(2.0f, 3.0f, 2.0f, 4.0f, -1.0f, -1.0f, 1.0f, 1.0f, moby, 0x7F, zero_vector, 255, 180, 0, 0, 35, 0, 3);
        spawned = moby_spawn_at_moby(moby, 0x1E80, 0);
        if (spawned != 0) spawned->collision = spawned->pclass->collision;
        bolts_drop_level(moby, 1, 0.0f);
        func_00439300(moby);
    }
}
/* localdecomp:end func_L01_003D9428 */
