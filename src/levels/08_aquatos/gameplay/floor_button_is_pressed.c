#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/08_aquatos/gameplay/floor_button_is_pressed.h"
#include "pvars/aquatos.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L08_003A9348 */
extern u8 progress_flags[];
extern u8 level_visited[8];
extern struct Hero hero;
extern struct CollResult coll_result;
extern s32 level_current;
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern void progress_flag_set(s32);
extern void checkpoint_save(u8 *, u8 *);
extern u8 *moby_get_walker(u8 *);
/* Returns 1 when this trigger counts as activated: its progress flag or unlock byte is already
   set, the hero has been on it for two frames, or a walking moby of certain classes is standing
   on it. When the hero steps on it and pvars +0x20 is set, it also sets the progress flag and
   saves a checkpoint. Probably a floor button. */
s32 floor_button_is_pressed_aquatos(struct Moby *moby) {
    struct FloorButtonIsPressedAquatosVars *pvars = moby->pvar;
    struct Hero *ratchet; struct Hero *hero_again; struct CollResult *contact; struct CollResult *contact2;
    struct WalkerRecord *walker;
    s32 class_id;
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
        contact = &coll_result;
        if (contact->moby != 0) {
            hero_again = &hero;
            if (contact->moby == hero_again->body_moby && hero_again->ground_moby == moby) {
                if (pvars->unk_20 != 0) {
                    progress_flag_set(moby->mission);
                    checkpoint_save(&hero_again->pos, &hero_again->rot);
                }
                return 1;
            }
            contact2 = &coll_result;
            if (contact2->moby->mode_flags & 0x20) {
                walker = moby_get_walker(contact2->moby);
                if (walker != 0 && (walker->ground_moby == moby || walker->contact_moby == moby)) {
                    class_id = contact2->moby->oclass;
                    if (class_id == 0x1A4E || class_id == 0x1AA0 || class_id == 0x1BD3 || class_id == 0x16BE || class_id == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L08_003A9348 */
