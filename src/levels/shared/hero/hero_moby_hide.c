#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_004E12F0 */
extern struct Moby *hero_moby[];

/* Sets bit 0 of the hero moby's flags, which probably hides him. */
void hero_moby_hide(void) {
    hero_moby[0]->mode_flags |= 1;
}
/* localdecomp:end func_L02_004E12F0 */

/* localdecomp:start func_L02_004E1308 */

/* Clears bit 0 of the hero moby's flags, which probably shows him again. */
void hero_moby_show(void) {
    ((struct Moby * *)&hero_moby)[0]->mode_flags &= ~1;
}
/* localdecomp:end func_L02_004E1308 */
