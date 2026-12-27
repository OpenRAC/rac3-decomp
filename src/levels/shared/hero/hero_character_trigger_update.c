#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L19_0032F1E8 */
extern struct Hero hero;
extern f32 vec_distance(void *, void *);
extern void hero_set_character(s32, s32, void *);
/* When hero byte +0x25E4 is clear and the hero is within 1.7 units of the moby, calls
   hero_set_character(1, 63, moby). */
void hero_character_trigger_update(struct Moby *moby) {
    if (hero.body_kind == 0) {
        if (vec_distance(&hero.pos, &moby->position) < 1.7f) {
            hero_set_character(1, 63, moby);
        }
    }
}
/* localdecomp:end func_L19_0032F1E8 */
