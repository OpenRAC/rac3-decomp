#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L23_003AAF58 (src/levels/23_holostar_studios_clank/L23_003AAA58.c): 0.4 -> 0.333333; 150 -> 180 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;

/* localdecomp:start func_L23_003A96E8 */
#include "vu0.h"
__asm__(".extern D_L23_001DE210, 4");
extern s32 homing_shooter_cooldown_frames;
extern s32 hero_moby[];
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern void *holostar_projectile_spawn_us(void *, void *, void *, s32, s32, s32);

/* Spawns a projectile from the moby through `holostar_projectile_spawn_us` at a point just above it, offset by
 * 0.1 along the heading at +0xF8, with a velocity along the heading scaled by 1/3, and stores a
 * global in its data. */
void homing_shooter_fire(u8 *self)
{
    u8 *s = *(u8 **)(self + 0x68);
    V4 a, b;

    a.x = func_0038D098(*(f32 *)(self + 0xF8)) * 0.1f;
    a.y = func_0038D0B0(*(f32 *)(self + 0xF8)) * 0.1f;
    a.z = 1.0f;
    vec_add_ba(&a, &a, self + 0x10);
    b.x = func_0038D098(*(f32 *)(self + 0xF8)) * 0.5f;
    b.y = func_0038D0B0(*(f32 *)(self + 0xF8)) * 0.5f;
    b.z = 0.5f;
    func_0038CF68(&b, &b, 0.333333343f);
    holostar_projectile_spawn_us(self, &a, &b, hero_moby[0], 0xB4, 1);
    *(s32 *)s = homing_shooter_cooldown_frames;
}
/* localdecomp:end func_L23_003A96E8 */
