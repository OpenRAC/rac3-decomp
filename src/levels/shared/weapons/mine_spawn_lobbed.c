#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00537998 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);
extern f32 rand_range_mp(f32, f32);
extern f32 mine_lobbed_scale;
__asm__(".extern D_L39_0024AD90, 4");
extern s32 frame_count_mp;

/* Spawns a shot moby (class 0x1099, probably a mine) for player at position pos and returns it,
   or 0 if no moby is free. With lobbed set the shot is launched with the given velocity and
   start tick, as vehicles or turrets lob it. */
u8 *mine_spawn_lobbed(s32 owner, u8 *player, u128_t *pos, u128_t *velocity, s32 lobbed, s32 start_tick) {
    u8 *moby;
    u8 *pvars;

    moby = moby_spawn(0x1099, 0x80);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0x68);
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0x7F;
        *(s32 *)(moby + 0xB8) = owner;
        *(f32 *)(moby + 0x2C) *= 0.5f;
        moby[0x31] = 1;
        moby[0x20] = 0;
        *(s16 *)(pvars + 0x36) = 0;
        if (lobbed != 0) {
            *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * mine_lobbed_scale;
            *(u128_t *)pvars = *velocity;
            pvars[0x51] = 1;
            *(s32 *)(pvars + 0x74) = start_tick;
        }
        *(u16 *)(pvars + 0x7C) = *(u16 *)(player + 0x2544);
        *(s32 *)(moby + 0x90) = *(s32 *)player;
        *(s32 *)(moby + 0x78) = 0;
        *(u16 *)(moby + 0x34) |= 0x10;
        *(u128_t *)(moby + 0x10) = *pos;
        *(f32 *)(pvars + 0x38) = rand_range_mp(0.020943953f, 0.06283186f);
        {
            s32 d;
            f32 t = rand_range_mp(0.020943953f, 0.06283186f);
            f32 z = 0.0f;
            d = frame_count_mp;
            *(f32 *)(pvars + 0x64) = z;
            *(f32 *)(pvars + 0x3C) = t;
            *(f32 *)(pvars + 0x60) = z;
            *(f32 *)(pvars + 0x70) = z;
            *(f32 *)(pvars + 0x6C) = z;
            *(s32 *)(pvars + 0x5C) = d;
            *(s32 *)(pvars + 0x68) = -1;
        }
        *(s32 *)(moby + 0x98) = 0;
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_00537998 */
