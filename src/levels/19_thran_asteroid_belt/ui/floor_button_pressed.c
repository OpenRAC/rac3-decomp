#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L19_003AD6B0 */
extern struct Hero hero;
extern struct CollResult coll_hit_result;
extern s32 level_current;
extern u8 progress_flags[];
extern u8 level_visited[8];
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void progress_flag_set(s32);
extern void checkpoint_save(void *, void *);
extern u8 *moby_get_walker(u8 *);

/* Tells whether a floor button counts as pressed: by its saved progress flag or a global flag,
   by the hero standing on it, or by one of a few moby classes using it as its ground. The hero's
   first press sets the flag and saves a checkpoint. */
s32 floor_button_pressed(struct Moby *obj) {
    struct FloorButtonPressedVars *pvars = obj->pvar;
    struct WalkerRecord *walker;
    s32 moby_class;
    struct CollResult *hit;

    if (pvars->unk_20 != 0) {
        if (progress_flags[obj->mission + level_current * 16] & 0x80)
            return 1;
    }
    if (pvars->level_visited_index != 0) {
        if (level_visited[pvars->level_visited_index] != 0)
            return 1;
    }
    if (hero.ground_moby == obj) {
        if (hero.ground_frames >= 2)
            return 1;
    }
    if (coll_sphere_push(&obj->position, 1, obj, obj->scale * 1.1f / obj->pclass->scale) == 0)
        return 0;
    if (coll_hit_result.moby == 0)
        return 0;
    if (coll_hit_result.moby == hero.body_moby && hero.ground_moby == obj) {
        if (pvars->unk_20 != 0) {
            progress_flag_set(obj->mission);
            checkpoint_save(&hero.pos, &hero.rot);
        }
        return 1;
    }
    hit = &coll_hit_result;
    if (((struct FloorButtonPressedRecord *)hit->moby)->unk_34 & 0x20) {
        walker = moby_get_walker(hit->moby);
        if (walker != 0 && (walker->ground_moby == obj || walker->contact_moby == obj)) {
            moby_class = ((struct FloorButtonPressedRecord *)hit->moby)->moby_class;
            if (moby_class == 0x1A4E || moby_class == 0x1AA0 || moby_class == 0x1BD3 || moby_class == 0x16BE || moby_class == 0x1BA0)
                return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L19_003AD6B0 */
