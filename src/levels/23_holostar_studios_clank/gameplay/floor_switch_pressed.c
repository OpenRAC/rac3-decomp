#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
typedef struct { u8 pad[0x18]; u8 *f18; } FloorSwitchCollHit;

/* localdecomp:start func_L23_003986C8 */
__asm__(".extern D_001D545C, 4");
extern u8 progress_flags[];
__asm__(".extern D_001D5570, 16");
extern u8 level_visited[8];
extern u8 hero[];
extern FloorSwitchCollHit coll_hit_result;
extern s32 level_current;
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void progress_flag_set(s32);
extern void checkpoint_save(u8 *, u8 *);
extern u8 *moby_get_walker(u8 *);
/* Returns 1 when this moby (probably a floor switch) counts as pressed: its saved or unlock flag
   is already set, the hero has stood on it for two frames, or the hero or one of a few walker
   classes is touching it. A first press by the hero may set the saved flag and a checkpoint. */
s32 floor_switch_pressed(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *h1; u8 *h2; FloorSwitchCollHit *g1; FloorSwitchCollHit *g2;
    u8 *walker;
    s32 moby_class;
    if (*(s32 *)(vars + 0x20) != 0) {
        if (progress_flags[moby[0xB0] + (level_current << 4)] & 0x80) return 1;
    }
    if (*(s32 *)(vars + 0x30) != 0) {
        if (level_visited[*(s32 *)(vars + 0x30)] != 0) return 1;
    }
    h1 = hero;
    if (*(u8 **)(h1 + 0x35C) == moby) {
        if (*(s32 *)(h1 + 0x360) >= 2) return 1;
    }
    if (coll_sphere_push(moby + 0x10, 1, moby, *(f32 *)(moby + 0x2C) * 1.1f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24)) != 0) {
        g1 = &coll_hit_result;
        if (g1->f18 != 0) {
            h2 = hero;
            if (g1->f18 == *(u8 **)(h2 + 0x25C0) && *(u8 **)(h2 + 0x35C) == moby) {
                if (*(s32 *)(vars + 0x20) != 0) {
                    progress_flag_set(moby[0xB0]);
                    checkpoint_save(h2 + 0x80, h2 + 0x90);
                }
                return 1;
            }
            g2 = &coll_hit_result;
            if (*(u16 *)(g2->f18 + 0x34) & 0x20) {
                walker = moby_get_walker(g2->f18);
                if (walker != 0 && (*(u8 **)(walker + 0x88) == moby || *(u8 **)(walker + 0x84) == moby)) {
                    moby_class = *(s16 *)(g2->f18 + 0xAA);
                    if (moby_class == 0x1A4E || moby_class == 0x1AA0 || moby_class == 0x1BD3 || moby_class == 0x16BE || moby_class == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L23_003986C8 */
