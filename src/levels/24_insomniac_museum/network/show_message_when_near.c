#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_003CB540 */
extern u8 hero_position[];
extern f32 vec_distance_xy(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);

/* Shows message 0x16AB while the hero is within 3 units of the moby. */
void show_message_when_near(struct Moby *moby) {
    if (vec_distance_xy(&moby->position, hero_position) <= 3.0f) {
        message_slot_show(0, 0xD, 0x16AB, 1, 0, 0, 0);
    }
}
/* localdecomp:end func_L24_003CB540 */
