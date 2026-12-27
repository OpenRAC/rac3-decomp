#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L13_003ACCB0 */
extern void func_L13_00422428(u8 *, s32, s32);
extern void func_L13_004220E8(u8 *, s32, s32, s32);
extern f32 func_L13_003ED340(u8 *, u8 *);
extern f32 tyhrranoid_melee_range_us;

/* Switches a moby's animation by distance to its target: within the squared trigger radius it plays
 * sequence 13 and sound 33, otherwise sequence 9 and sound 28. */
void tyhrranoid_choose_attack_us(struct Moby *object) {
    f32 distance = func_L13_003ED340(&object->position, ((u8 *)object->pvar) + 0x130);
    if (distance < tyhrranoid_melee_range_us * tyhrranoid_melee_range_us) {
        if (object->cur_seq != 13) {
            func_L13_004220E8(object, 13, 0, 4);
        }
        func_L13_00422428(object, 33, -1);
    } else {
        if (object->cur_seq != 9) {
            func_L13_004220E8(object, 9, 3, 16);
        }
        func_L13_00422428(object, 28, -1);
    }
}
/* localdecomp:end func_L13_003ACCB0 */
