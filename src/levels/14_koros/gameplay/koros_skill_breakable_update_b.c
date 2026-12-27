#include "common.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_0035D590 */
extern u8 zero_vector;
extern s32 koros_breakables_broken_count;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void skill_point_award(s32);
extern void moby_remove(void *);
/* Update of a breakable object: once hit it throws its debris, plays its class sound, counts
   towards skill point 0x11 (100 destroyed), drops bolts and removes itself. */
void koros_skill_breakable_update_b(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        crate_debris_spawn(moby, 0x7FFF, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        bolts_drop_level(moby, 1, 0.0f);
        moby_play_sound(0, 0, moby);
        koros_breakables_broken_count = koros_breakables_broken_count + 1;
        if (koros_breakables_broken_count >= 100) {
            skill_point_award(0x11);
        }
        moby_remove(moby);
    }
}
/* localdecomp:end func_L14_0035D590 */
