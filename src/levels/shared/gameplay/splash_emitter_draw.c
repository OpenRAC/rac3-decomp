#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* declared by functions of L02_00352C80.c, which this file was cut from */
extern void splash_emitter_draw(struct Moby *);

/* localdecomp:start func_L02_003536B8 */
extern void splash_emitter_splashes_draw(s32);
/* Draw callback of the effect emitter: draws the splashes held in the moby's pvars. */
void splash_emitter_draw(struct Moby *moby) {
    splash_emitter_splashes_draw((s32)moby->pvar);
}
/* localdecomp:end func_L02_003536B8 */
