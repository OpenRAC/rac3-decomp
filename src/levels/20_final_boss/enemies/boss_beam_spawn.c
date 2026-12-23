#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* types of `boss_beam_spawn`, from upstream's L20_003E5058.c */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L20_003E56D8 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_003E3958.c */


extern u8 final_boss_zero_vector[8];
__asm__(".extern D_L20_001D66B0, 16");
extern u8 *moby_spawn(s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void particle_spawn_sparkle(void *, s32, s32, s32, s32, void *, s32, f32, f32, f32);

/* Spawns a boss beam (class 0x1CC1) for `owner` at `start` pointing along `dir`, carrying the
   given damage and damage flags and living for 17 frames, with a sparkle at its start. Returns
   the moby, or 0 if none was free. */
u8 *boss_beam_spawn(u8 *owner, u8 *start, u8 *dir, u8 damage, s32 damage_flags) {
    u8 *moby;
    u8 *pvars;
    u8 *start_copy;
    u128_t start_quad;

    moby = moby_spawn(0x1CC1, 0x40);
    if (moby != 0) {
        *(u8 **)(moby + 0xB8) = owner;
        moby[0x31] = 1;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x30] = 0xFF;
        pvars = *(u8 **)(moby + 0x68);
        start_quad = *(u128_t *)start;
        start_copy = pvars + 0x10;
        *(u128_t *)(moby + 0x10) = start_quad;
        *(u128_t *)start_copy = start_quad;
        *(u128_t *)pvars = *(u128_t *)dir;
        *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)dir, *(f32 *)(dir + 4));
        *(f32 *)(moby + 0xF4) = -fast_atan2(vec_length_xy(dir), *(f32 *)(dir + 8));
        *(f32 *)(pvars + 0x2C) = 0.5f;
        pvars[0x24] = damage;
        *(s32 *)(pvars + 0x20) = damage_flags;
        pvars[0x25] = 17;
        *(s32 *)(pvars + 0x34) = 0;
        *(s32 *)(pvars + 0x30) = 0;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_set_state(moby, 1, -1);
        particle_spawn_sparkle(start_copy, 8, 0x3F00005F, 0, 2, final_boss_zero_vector, 0, 2.0f, 3.0f, 0.0f);
    }
    return moby;
}
/* localdecomp:end func_L20_003E56D8 */
