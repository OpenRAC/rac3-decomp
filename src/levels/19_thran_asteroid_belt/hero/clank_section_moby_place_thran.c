#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad[0x1A50]; void *x1A50; } ClankSectionHero;

/* localdecomp:start func_L19_003BED90 */
extern ClankSectionHero hero;
extern void lure_follower_init(void *);
extern void moby_reenter_state(void *);

/* Moves a moby to the given position and rotation and calls `lure_follower_init` on it; also
   restarts the state of the moby held at hero +0x1A50 and drops that reference. */
void clank_section_moby_place_thran(u8 *moby, u128_t *position, u128_t *rotation) {
    *(u128_t *)(moby + 0x10) = *position;
    *(u128_t *)(moby + 0xF0) = *rotation;
    lure_follower_init(moby);
    if (hero.x1A50 != 0) {
        moby_reenter_state(hero.x1A50);
        hero.x1A50 = 0;
    }
}
/* localdecomp:end func_L19_003BED90 */
