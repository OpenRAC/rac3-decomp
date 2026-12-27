#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/daxx_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L05_003B0FD0 */
__asm__(".extern D_001D545C, 4");
extern u8 progress_flags_us[];
__asm__(".extern D_001D5570, 16");
extern u8 level_visited_us[8];
extern struct Hero hero_us;
extern struct CollResult coll_result_daxx_us;
extern s32 level_current_us;
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern void progress_flag_set(s32);
extern void checkpoint_save(u8 *, u8 *);
extern u8 *moby_get_walker(u8 *);

/* Returns 1 when the moby counts as triggered: a table flag is set, the hero targets it with a
 * count of 2 or more, or the hero's current object hits it (coll_sphere_push); else 0. */
s32 floor_button_is_pressed_us(struct Moby *self) {
    struct FloorButtonIsPressedVars *st = self->pvar;
    struct Hero *h1; struct Hero *h2; struct CollResult *g1; struct CollResult *g2;
    struct WalkerRecord *p;
    s32 id;
    if (st->unk_20 != 0) {
        if (progress_flags_us[self->mission + (level_current_us << 4)] & 0x80) return 1;
    }
    if (st->level_visited_index != 0) {
        if (level_visited_us[st->level_visited_index] != 0) return 1;
    }
    h1 = &hero_us;
    if (h1->ground_moby == self) {
        if (h1->ground_frames >= 2) return 1;
    }
    if (coll_sphere_push(&self->position, 1, self, self->scale * 1.1f / self->pclass->scale) != 0) {
        g1 = &coll_result_daxx_us;
        if (g1->moby != 0) {
            h2 = &hero_us;
            if (g1->moby == h2->body_moby && h2->ground_moby == self) {
                if (st->unk_20 != 0) {
                    progress_flag_set(self->mission);
                    checkpoint_save(&h2->pos, &h2->rot);
                }
                return 1;
            }
            g2 = &coll_result_daxx_us;
            if (((struct FloorButtonIsPressedRecord *)g2->moby)->unk_34 & 0x20) {
                p = moby_get_walker(g2->moby);
                if (p != 0 && (p->ground_moby == self || p->contact_moby == self)) {
                    id = ((struct FloorButtonIsPressedRecord *)g2->moby)->class_id;
                    if (id == 0x1A4E || id == 0x1AA0 || id == 0x1BD3 || id == 0x16BE || id == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L05_003B0FD0 */
