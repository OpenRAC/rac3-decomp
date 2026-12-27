#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `koros_breakable_counted_update`. Constants changed from PAL to NTSC-U: 167 ->
 * 200.
 */
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_00352778 */
extern u8 D_L14_001D66B0_00352778;
extern s32 D_L14_001D67B8_00352778;
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void glint_pieces_spawn_us(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void skill_point_award(s32);
extern void moby_remove_us(void *);
extern void vec_set_length_us(void *, void *, f32);

/* On a hit, makes a moby break: plays sound 0, spawns `crate_debris_spawn_us` (probably
 * crate_debris_spawn) debris and a burst through `glint_pieces_spawn_us`, drops bolts with
 * `bolts_drop_level` (probably bolts_drop_level), counts it in a global (a flag call at 100) and
 * removes it. */
void koros_breakable_counted_update_us(struct Moby *a0) {
    vu0_v4 buf10;
    vu0_v4 v20;
    vu0_v4 *v10;
    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 7, &D_L14_001D66B0_00352778, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        v10 = &buf10;
        *v10 = a0->position;
        buf10.z += 1.5f;
        vec_set_length_us(&v20, &a0->matrix[1], 1.0f);
        vec_add_ab(v10, v10, &v20);
        glint_pieces_spawn_us(a0, v10, 5, 0, &D_L14_001D66B0_00352778, 0x463C5028, 0, 0xC8, 1.0f, 30.0f, 1.5f, 2.5f);
        bolts_drop_level(a0, 1, 0.0f);
        D_L14_001D67B8_00352778 = D_L14_001D67B8_00352778 + 1;
        if (D_L14_001D67B8_00352778 >= 100) {
            skill_point_award(0x11);
        }
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L14_00352778 */
