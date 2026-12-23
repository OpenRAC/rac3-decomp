#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/gameplay/breakable_bolt_crate_update_daxx.h"

/* localdecomp:start func_L05_003DDCC8 */
typedef struct LinkedCollisionMoby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[3];
    s32 *f24;
    u8 pad2[0xC];
    u16 f34;
    u8 pad3[0x32];
    s32 *f68;
    u8 pad4[0x2C];
    s32 f98;
} LinkedCollisionMoby;

extern u8 *moby_array;
__asm__(".extern D_001DFB9C_sda, 4");

/* Keeps this hidden moby's collision in step with the moby its first pvars word names: off while
   that moby's byte +0xBC is set, otherwise the class default. */
void linked_hidden_collision_update_daxx(void *target) {
    LinkedCollisionMoby *moby = target;
    s32 *pvars;
    s32 linked_index;
    u8 *linked;

    pvars = moby->f68;
    if (moby->f20 == 0) {
        moby->f34 = moby->f34 | 0x41;
    }
    linked_index = *pvars;
    if (linked_index != -1) {
        linked = moby_array + (linked_index << 8);
        if (linked[0xBC] != 0) {
            moby->f98 = 0;
        } else {
            moby->f98 = ((s32 *)moby->f24)[4];
        }
    }
}
/* localdecomp:end func_L05_003DDCC8 */

/* localdecomp:start func_L05_003DDD20 */
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern void func_L01_00451E78(u8 *a0, s32 a1, f32 f);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern u8 triple_beam_aim_offset_from[8];

/* Update of a breakable object: when hit it plays its sound, throws debris, drops bolts and is
   removed. */
void breakable_bolt_crate_update_daxx(void *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0xFFF, triple_beam_aim_offset_from, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f,
                          0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L05_003DDD20 */
