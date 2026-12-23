#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_0031F6C8 */
extern void bouncing_bomb_move(u8 *);
extern u8 *particle_spawn_follow_sparkle(u8 *, s32, s32, s32);
extern void bouncing_bomb_tint(u8 *);
extern f32 func_L01_0040CEC8(f32, f32);

/* Per-frame update that, while the object's byte 0x20 is 0, spawns a follow-sparkle particle at its
 * position (type 15), steps two angle fields at +0xF0 and +0xF4 toward 0, and calls two helpers. */
void bouncing_bomb_update(u8 *object) {
    u8 *effect;
    if (object[0x20] == 0) {
        bouncing_bomb_move(object);
        effect = particle_spawn_follow_sparkle(object + 0x10, 15, 0, 0);
        if (effect != 0) {
            *(f32 *)(effect + 0xC) = 157500.0f;
        }
        *(f32 *)(object + 0xF0) = func_L01_0040CEC8(*(f32 *)(object + 0xF0), 0.0349065885f);
        *(f32 *)(object + 0xF4) = func_L01_0040CEC8(*(f32 *)(object + 0xF4), 0.1308996975f);
        bouncing_bomb_tint(object);
    }
}
/* localdecomp:end func_L01_0031F6C8 */
