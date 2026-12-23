#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

typedef int Quad_3B4618 __attribute__((mode(TI)));

/* localdecomp:start func_L13_003B4618 */
/* PAL port of the NTSC-U match src/us/levels/func_L13_003B2720.c */

extern f32 tyhrranoid_shot_scale;
__asm__(".extern D_L13_001DE8DC, 4");
extern f32 zero_vector[2];
__asm__(".extern D_L13_001D66B0, 16");
extern u8 *moby_spawn(s32, s32);
extern void moby_lights_from_hero(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_update_bounds(void *);
extern void moby_set_state(void *, s32, s32);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Spawns the Tyhrranoid shot moby (class 0x1BF4) at pos, turned to face dir, with the owner,
   shot type and one extra word stored for its update. Also leaves two sparkles at the spawn
   point. Returns the moby, or 0 if it could not be spawned. */
u8 *tyhrranoid_four_eyed_shot_spawn(void *owner, void *pos, f32 *dir, u8 type, s32 extra_word) {
    u8 *moby;
    u8 *pvars;
    Quad_3B4618 spawn_pos;
    s32 full_byte;

    moby = moby_spawn(0x1BF4, 0x40);
    if (moby != 0) {
        *(void **)(moby + 0xB8) = owner;
        pvars = *(u8 **)(moby + 0x68);
        full_byte = 0xFF;
        *(s16 *)(moby + 0x32) = full_byte;
        moby[0x30] = full_byte;
        moby[0x31] = 1;
        moby_lights_from_hero(moby);
        spawn_pos = *(Quad_3B4618 *)pos;
        *(Quad_3B4618 *)(moby + 0x10) = spawn_pos;
        *(Quad_3B4618 *)(pvars + 0x10) = spawn_pos;
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * tyhrranoid_shot_scale;
        *(Quad_3B4618 *)pvars = *(Quad_3B4618 *)dir;
        *(f32 *)(moby + 0xF8) = fast_atan2(dir[0], dir[1]);
        *(f32 *)(moby + 0xF4) = -fast_atan2(vec_length_xy(dir), dir[2]);
        *(f32 *)(pvars + 0x2C) = 1.0f;
        pvars[0x24] = type;
        *(s32 *)(pvars + 0x20) = extra_word;
        pvars[0x25] = 67;
        *(f32 *)(pvars + 0x30) = 0.0f;
        *(s32 *)(pvars + 0x34) = 0;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_update_bounds(moby);
        moby_set_state(moby, 1, -1);
        particle_spawn_sparkle((f32 *)(pvars + 0x10), 33, 0xAF076007, 0, 2, zero_vector, 10.0f, 15.0f, 0.0f, 0);
        particle_spawn_sparkle((f32 *)(pvars + 0x10), 33, 0x7F7F7F7F, 0, 2, zero_vector, 8.0f, 12.0f, 0.0f, 0);
    }
    return moby;
}
/* localdecomp:end func_L13_003B4618 */
