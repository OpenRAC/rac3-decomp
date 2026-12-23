#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L30_00342D98 */
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(f32 *);
extern void vec_scale(void *, f32 *, f32);
extern void moby_update_bounds(void *);
extern f32 vidcomic_enemy_shot_speed;
__asm__(".extern D_L30_001DCE48, 4");
__asm__(".extern D_L30_001DCE4C, 4");
extern f32 vidcomic_enemy_shot_scale;
/* Spawns a moby of class 0x15AD (a projectile) at the given position, flying along the given
   direction and facing it, on behalf of owner, with a lifetime of 333 frames. Returns it, or 0
   if it could not be spawned. */
u8 *vidcomic_enemy_shot_spawn(u8 *owner, u128_t *position, f32 *direction) {
    u8 *shot = moby_spawn(0x15AD, 0x80);
    u8 *pvars;
    f32 pitch, speed;
    if (shot != 0) {
        pvars = *(u8 **)(shot + 0x68);
        moby_follow_parent(shot, owner);
        *(s32 *)(pvars + 0x18) = -1;
        *(f32 *)(shot + 0xF8) = angle_add(fast_atan2(direction[0], direction[1]), 1.5707964f);
        pitch = fast_atan2(vec_length_xy(direction), direction[2]);
        speed = vidcomic_enemy_shot_speed * 0.020000001f;
        *(f32 *)(shot + 0xF0) = -pitch;
        vec_scale(pvars, direction, speed);
        *(u128_t *)(shot + 0x10) = *position;
        *(u8 **)(pvars + 0x10) = owner;
        *(u128_t *)(shot + 0xF0) = *(u128_t *)(owner + 0xF0);
        *(f32 *)(shot + 0x2C) = *(f32 *)(shot + 0x2C) * vidcomic_enemy_shot_scale;
        *(s32 *)(pvars + 0x14) = 0x14D;
        shot[0xBC] = 0;
        *(u16 *)(shot + 0x34) |= 0x41;
        moby_update_bounds(shot);
    }
    return shot;
}
/* localdecomp:end func_L30_00342D98 */
