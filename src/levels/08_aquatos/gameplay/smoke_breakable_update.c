#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* declared by functions of L08_003BD8A0.c, which this file was cut from */
extern s32 damage_queue_get(void *, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_play_sound(s32, s32, u8 *);
extern void moby_spawn_at_moby(void *, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(u8 *);
extern s32 spark_zero_velocity;

/* localdecomp:start func_L08_003BDFB8 */
extern s32 damage_queue_get(void *, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_play_sound(s32, s32, u8 *);
extern void moby_spawn_at_moby(void *, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(u8 *);
extern void breakable_smoke_puffs_aquatos(void *, f32, f32);
extern s32 spark_zero_velocity;

/* Once the moby is hit, breaks it into debris and particles, plays its sound, spawns a class
   0x1E90 moby in its place and removes it. */
void smoke_breakable_update_aquatos(void *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        func_L01_00451FE0(moby, 1, &spark_zero_velocity, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        breakable_smoke_puffs_aquatos(moby, 0.7f, -2.3f);
        moby_play_sound(0, 0, moby);
        moby_spawn_at_moby(moby, 0x1E90, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L08_003BDFB8 */
