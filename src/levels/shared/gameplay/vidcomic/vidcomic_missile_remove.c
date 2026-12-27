#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */

/* declared by functions of L30_003501B0.c, which this file was cut from */
extern void vidcomic_missile_remove(struct Moby *);

/* localdecomp:start func_L30_00350970 */
extern void light_release(u8 *p);
extern void moby_remove(struct Moby *p);

/* Releases the shot's light (the handle at pvars +0x10) and removes the moby. */
void vidcomic_missile_remove(struct Moby *moby) {
    light_release((u8 *)moby->pvar + 16);
    moby_remove(moby);
}
/* localdecomp:end func_L30_00350970 */
