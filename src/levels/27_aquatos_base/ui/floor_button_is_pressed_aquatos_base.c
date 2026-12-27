#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_27.h"
#include "names/levels/level_27.h"
#include "names/levels/shared.h"
#include "pvars/aquatos_base.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/aquatos_base_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L27_003A43A8 */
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
/* Returns 1 when a floor button (probably) counts as pressed: its saved progress flag or a level
   flag is set, the hero has been on it for two frames, or something touching it is the hero or a
   creature of one of five classes standing on it. If pvars +0x20 is set, the hero's touch also
   saves the flag and a checkpoint. */
s32 floor_button_is_pressed_aquatos_base(struct Moby *self) {
    struct FloorButtonIsPressedAquatosBaseVars *pvars = self->pvar;
    struct Hero *ratchet; struct Hero *hero_again; struct CollResult *contact; struct CollResult *contact_again;
    struct WalkerRecord *walker;
    s32 moby_class;
    if (pvars->unk_20 != 0) {
        if (progress_flags[self->mission + (level_current << 4)] & 0x80) return 1;
    }
    if (pvars->level_visited_index != 0) {
        if (level_visited[pvars->level_visited_index] != 0) return 1;
    }
    ratchet = &hero;
    if (ratchet->ground_moby == self) {
        if (ratchet->ground_frames >= 2) return 1;
    }
    if (coll_sphere_push(&self->position, 1, self, self->scale * 1.1f / self->pclass->scale) != 0) {
        contact = &coll_hit_result;
        if (contact->moby != 0) {
            hero_again = &hero;
            if (contact->moby == hero_again->body_moby && hero_again->ground_moby == self) {
                if (pvars->unk_20 != 0) {
                    progress_flag_set(self->mission);
                    checkpoint_save(&hero_again->pos, &hero_again->rot);
                }
                return 1;
            }
            contact_again = &coll_hit_result;
            if (((struct FloorButtonIsPressedAquatosBaseRecord *)contact_again->moby)->unk_34 & 0x20) {
                walker = moby_get_walker(contact_again->moby);
                if (walker != 0 && (walker->ground_moby == self || walker->contact_moby == self)) {
                    moby_class = ((struct FloorButtonIsPressedAquatosBaseRecord *)contact_again->moby)->moby_class;
                    if (moby_class == 0x1A4E || moby_class == 0x1AA0 || moby_class == 0x1BD3 || moby_class == 0x16BE || moby_class == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L27_003A43A8 */
