#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { u128_t q; } V128;

/* localdecomp:start func_L05_00323AC0 */
extern u8 *moby_spawn(s32, s32);

/* Fires one projectile (class 0xD1B) for an enemy, copying the owner's lighting and storing the
   two vectors and two parameters in its pvars. Returns it, or 0 if none could be spawned. */
u8 *machine_gun_enemy_fire(u8 *owner, u128_t *start, u128_t *velocity_vec, float param_a, float param_b) {
    u128_t vectors[2];
    u8 *shot;
    u8 *pvars;

    vectors[0] = *start;
    vectors[1] = *velocity_vec;
    shot = moby_spawn(0xD1B, 0x80);

    if (shot != 0) {
        shot[0x30] = 0xFF;
        *(u16 *)(shot + 0x32) = 0xFF;
        shot[0x31] = 1;
        shot[0x20] = 0;
        *(u8 **)(shot + 0xB8) = owner;
        pvars = *(u8 **)(shot + 0x68);
        *(long *)(shot + 0x38) = *(long *)(owner + 0x38);
        *(u128_t *)(shot + 0x10) = *(u128_t *)pvars;
        *(u128_t *)pvars = vectors[0];
        *(u128_t *)(pvars + 0x20) = vectors[1];
        *(float *)(pvars + 0x3C) = param_a;
        *(s32 *)(pvars + 0x34) = 0;
        *(s32 *)(pvars + 0x38) = 0;
        *(float *)(pvars + 0x44) = param_b * 0.020000001f;
    }
    return shot;
}
/* localdecomp:end func_L05_00323AC0 */
