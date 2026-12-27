#include "common.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `koros_breakable_burst_glints` in
 * src/levels/14_koros/gameplay/koros_breakable_tall_update.c. Constants changed from PAL to
 * NTSC-U: 125 -> 150; 0.05 -> 0.0416667.
 */
#include "vu0.h"
extern u8 D_L14_001D66B0_003528F8;

/* localdecomp:start func_L14_003528F8 */
extern void glint_pieces_spawn_us(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Spawns two effects at pos for a moby: a burst through `glint_pieces_spawn_us` (count 5, colour
 * 0xC850C828) and a spray through `moby_particle_spray_us` (count 10). */
void koros_breakable_burst_glints_us(void *a0, void *pos, void *dir, s32 n) {
    vu0_v4 p;
    vu0_v4 d;
    p = *(vu0_v4 *)pos;
    d = *(vu0_v4 *)dir;
    glint_pieces_spawn_us(a0, &p, 5, 0, &D_L14_001D66B0_003528F8, 0xC850C828, 0, 0x96, 0.0f, 10.0f, 0.8f, 1.2f);
    moby_particle_spray_us(a0, &p, 0.0f, &D_L14_001D66B0_003528F8, 10, 0, 0.0416666679f, 1.5f, 3.0f, 1.0f, 1);
}
/* localdecomp:end func_L14_003528F8 */
