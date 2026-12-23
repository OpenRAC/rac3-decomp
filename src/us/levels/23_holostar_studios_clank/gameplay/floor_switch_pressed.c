#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L23_003986C8 (src/levels/23_holostar_studios_clank/L23_003986C8.c) */
typedef struct { u8 pad[0x18]; u8 *f18; } FloorSwitchCollHitUs;

/* localdecomp:start func_L23_00396F80 */
__asm__(".extern D_001D545C, 4");
extern u8 progress_flags_us[];
__asm__(".extern D_001D5570, 16");
extern u8 level_visited_us[8];
extern u8 hero_us[];
extern FloorSwitchCollHitUs coll_result_holostar_us;
extern s32 level_current_us;
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void progress_flag_set(s32);
extern void checkpoint_save(u8 *, u8 *);
extern u8 *moby_get_walker(u8 *);

/* Returns 1 when the moby should be passed or reset: a level-area flag is set, an item flag is set,
 * the hero is attached to it in a state of 2 or more, or a sphere push test hits the hero's current
 * target. Else 0. */
s32 floor_switch_pressed_us(u8 *self) {
    u8 *st = *(u8 **)(self + 0x68);
    u8 *h1; u8 *h2; FloorSwitchCollHitUs *g1; FloorSwitchCollHitUs *g2;
    u8 *p;
    s32 id;
    if (*(s32 *)(st + 0x20) != 0) {
        if (progress_flags_us[self[0xB0] + (level_current_us << 4)] & 0x80) return 1;
    }
    if (*(s32 *)(st + 0x30) != 0) {
        if (level_visited_us[*(s32 *)(st + 0x30)] != 0) return 1;
    }
    h1 = hero_us;
    if (*(u8 **)(h1 + 0x35C) == self) {
        if (*(s32 *)(h1 + 0x360) >= 2) return 1;
    }
    if (coll_sphere_push(self + 0x10, 1, self, *(f32 *)(self + 0x2C) * 1.1f / *(f32 *)(*(u8 **)(self + 0x24) + 0x24)) != 0) {
        g1 = &coll_result_holostar_us;
        if (g1->f18 != 0) {
            h2 = hero_us;
            if (g1->f18 == *(u8 **)(h2 + 0x25C0) && *(u8 **)(h2 + 0x35C) == self) {
                if (*(s32 *)(st + 0x20) != 0) {
                    progress_flag_set(self[0xB0]);
                    checkpoint_save(h2 + 0x80, h2 + 0x90);
                }
                return 1;
            }
            g2 = &coll_result_holostar_us;
            if (*(u16 *)(g2->f18 + 0x34) & 0x20) {
                p = moby_get_walker(g2->f18);
                if (p != 0 && (*(u8 **)(p + 0x88) == self || *(u8 **)(p + 0x84) == self)) {
                    id = *(s16 *)(g2->f18 + 0xAA);
                    if (id == 0x1A4E || id == 0x1AA0 || id == 0x1BD3 || id == 0x16BE || id == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L23_00396F80 */
