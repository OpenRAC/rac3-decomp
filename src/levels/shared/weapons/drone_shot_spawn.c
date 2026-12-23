#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L19_003B8260 */
extern char *moby_spawn(s32, s32);
extern s32 frame_counter;
__asm__(".extern D_L19_001DF240, 16");

/* Spawns an enemy shot (class 0x1AEA) at pos with a velocity, a target, an owner and a homing
   kind, expiring 100 frames from now. The fifth argument is ignored. Returns the moby, or 0. */
char *drone_shot_spawn(s32 owner, void *pos, void *velocity, s32 target, s32 t0, s32 kind) {
    char *shot = moby_spawn(0x1AEA, 0x80);
    char *pvars;

    if (shot != 0) {
        *(u8 *)(shot + 0x20) = 0;
        *(u8 *)(shot + 0x30) = 0xFF;
        pvars = *(char **)(shot + 0x68);
        *(u128_t *)(shot + 0x10) = *(u128_t *)pos;
        *(u128_t *)pvars = *(u128_t *)pos;
        *(u128_t *)(pvars + 0x10) = *(u128_t *)velocity;
        *(s32 *)(pvars + 0x2C) = kind;
        *(s32 *)(pvars + 0x20) = target;
        *(s32 *)(pvars + 0x24) = frame_counter + 0x64;
        *(s32 *)(pvars + 0x28) = owner;
    }
    return shot;
}
/* localdecomp:end func_L19_003B8260 */
