#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `koros_breakable_update_a` in
 * src/levels/14_koros/gameplay/koros_breakable_tall_update.c. Constants changed from PAL to
 * NTSC-U: 125 -> 150.
 */
extern u8 D_L14_001D66B0_00352BB0;
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void glint_pieces_spawn_us(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* localdecomp:start func_L14_00352BB0 */

/* When the moby has been hit (`damage_queue_get`), plays a sound, spawns crate-style debris and a
 * particle burst, makes it drop via `bolts_drop_level`, and calls `moby_remove` on it. */
void koros_breakable_update_a_us(u8 *a0) {
    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 7, &D_L14_001D66B0_00352BB0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        glint_pieces_spawn_us(a0, a0 + 0x10, 5, 0, &D_L14_001D66B0_00352BB0, 0x963C6428, 0, 0x96, 2.0f, 10.0f, 1.5f, 2.0f);
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L14_00352BB0 */
