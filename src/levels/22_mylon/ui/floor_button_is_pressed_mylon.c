#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_22.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "pvars/mylon.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/mylon_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L22_003BC778 */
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
/* Returns 1 when the moby counts as activated: its progress flag or an item flag is set, the
   hero is riding or touching it (which may set the flag and save a checkpoint), or one of
   certain creatures stands on it. */
s32 floor_button_is_pressed_mylon(struct Moby *moby) {
    struct FloorButtonIsPressedMylonVars *pvars = moby->pvar;
    struct Hero *ratchet; struct Hero *hero_again; struct CollResult *last_hit; struct CollResult *last_hit_again;
    struct WalkerRecord *walker;
    s32 moby_class;
    if (pvars->unk_20 != 0) {
        if (progress_flags[moby->mission + (level_current << 4)] & 0x80) return 1;
    }
    if (pvars->level_visited_index != 0) {
        if (level_visited[pvars->level_visited_index] != 0) return 1;
    }
    ratchet = &hero;
    if (ratchet->ground_moby == moby) {
        if (ratchet->ground_frames >= 2) return 1;
    }
    if (coll_sphere_push(&moby->position, 1, moby, moby->scale * 1.1f / moby->pclass->scale) != 0) {
        last_hit = &coll_hit_result;
        if (last_hit->moby != 0) {
            hero_again = &hero;
            if (last_hit->moby == hero_again->body_moby && hero_again->ground_moby == moby) {
                if (pvars->unk_20 != 0) {
                    progress_flag_set(moby->mission);
                    checkpoint_save(&hero_again->pos, &hero_again->rot);
                }
                return 1;
            }
            last_hit_again = &coll_hit_result;
            if (((struct FloorButtonIsPressedMylonRecord *)last_hit_again->moby)->unk_34 & 0x20) {
                walker = moby_get_walker(last_hit_again->moby);
                if (walker != 0 && (walker->ground_moby == moby || walker->contact_moby == moby)) {
                    moby_class = ((struct FloorButtonIsPressedMylonRecord *)last_hit_again->moby)->moby_class;
                    if (moby_class == 0x1A4E || moby_class == 0x1AA0 || moby_class == 0x1BD3 || moby_class == 0x16BE || moby_class == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L22_003BC778 */
