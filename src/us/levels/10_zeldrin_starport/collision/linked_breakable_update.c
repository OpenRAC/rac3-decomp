#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `linked_breakable_update` in
 * src/levels/10_zeldrin_starport/collision/animated_cuboid_platform_update.c. Constants changed
 * from PAL to NTSC-U: 0.1 -> 0.0833333.
 */
extern s32 moby_play_sound_us(s32, s32, void *);

/* localdecomp:start func_L10_00357F60 */
extern u8 *moby_array_base_starport_us;
extern void linked_breakable_init(void *);
extern void moby_set_state(s32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* Per-frame update for a destructible moby: in state 1 waits for a table entry to reach 0xFD then
 * sets state 2; in state 2 plays a sound, spawns crate debris, drops bolts and removes itself. */
void linked_breakable_update_us(struct Moby *m) {
    struct LinkedBreakableVars *v = m->pvar;
    vu0_v4 c;
    s32 i;

    linked_breakable_init(m);
    switch (m->state) {
    case 1:
        i = v->linked_index;
        if (i != -1 && *(moby_array_base_starport_us + (i << 8) + 0x20) >= 0xFD) {
            moby_set_state((s32)m, 2, -1);
        }
        break;
    case 2:
        vec_set_length_us(&c, m->matrix, 0.0833333358f);
        moby_play_sound_us(0, 0, m);
        crate_debris_spawn_us(m, 0x3F, &c, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        bolts_drop_level(m, 1, 0.0f);
        moby_remove_us(m);
        break;
    }
}
/* localdecomp:end func_L10_00357F60 */
