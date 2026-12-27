#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/holostar_studios_clank_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L23_003986C8 */
__asm__(".extern D_001D545C, 4");
extern u8 progress_flags[];
__asm__(".extern D_001D5570, 16");
extern u8 level_visited[8];
extern struct Hero hero;
extern struct CollResult coll_hit_result;
extern s32 level_current;
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern void progress_flag_set(s32);
extern void checkpoint_save(u8 *, u8 *);
extern u8 *moby_get_walker(u8 *);
/* Returns 1 when this moby (probably a floor switch) counts as pressed: its saved or unlock flag
   is already set, the hero has stood on it for two frames, or the hero or one of a few walker
   classes is touching it. A first press by the hero may set the saved flag and a checkpoint. */
s32 floor_switch_pressed(struct Moby *moby) {
    struct FloorSwitchPressedVars *vars = moby->pvar;
    struct Hero *h1; struct Hero *h2; struct CollResult *g1; struct CollResult *g2;
    struct WalkerRecord *walker;
    s32 moby_class;
    if (vars->unk_20 != 0) {
        if (progress_flags[moby->mission + (level_current << 4)] & 0x80) return 1;
    }
    if (vars->level_visited_index != 0) {
        if (level_visited[vars->level_visited_index] != 0) return 1;
    }
    h1 = &hero;
    if (h1->ground_moby == moby) {
        if (h1->ground_frames >= 2) return 1;
    }
    if (coll_sphere_push(&moby->position, 1, moby, moby->scale * 1.1f / moby->pclass->scale) != 0) {
        g1 = &coll_hit_result;
        if (g1->moby != 0) {
            h2 = &hero;
            if (g1->moby == h2->body_moby && h2->ground_moby == moby) {
                if (vars->unk_20 != 0) {
                    progress_flag_set(moby->mission);
                    checkpoint_save(&h2->pos, &h2->rot);
                }
                return 1;
            }
            g2 = &coll_hit_result;
            if (((struct FloorSwitchPressedRecord *)g2->moby)->unk_34 & 0x20) {
                walker = moby_get_walker(g2->moby);
                if (walker != 0 && (walker->ground_moby == moby || walker->contact_moby == moby)) {
                    moby_class = ((struct FloorSwitchPressedRecord *)g2->moby)->moby_class;
                    if (moby_class == 0x1A4E || moby_class == 0x1AA0 || moby_class == 0x1BD3 || moby_class == 0x16BE || moby_class == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L23_003986C8 */
