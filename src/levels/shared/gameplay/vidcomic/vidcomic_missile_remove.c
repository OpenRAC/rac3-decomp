#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void moby_sounds_stop(void *, s32);

/* declared by functions of L30_003501B0.c, which this file was cut from */
extern void vidcomic_missile_remove(u8 *);

/* localdecomp:start func_L30_00350970 */
extern void light_release(u8 *p);
extern void moby_remove(u8 *p);

/* Releases the shot's light (the handle at pvars +0x10) and removes the moby. */
void vidcomic_missile_remove(u8 *moby) {
    light_release(*(u8 **)(moby + 104) + 16);
    moby_remove(moby);
}
/* localdecomp:end func_L30_00350970 */
