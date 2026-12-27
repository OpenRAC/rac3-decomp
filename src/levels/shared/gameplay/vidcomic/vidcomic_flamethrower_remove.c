#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void moby_remove(u8 *p);

/* localdecomp:start func_L30_003514D8 */

extern Snd80 sound_slots_base[];
extern s32 hero_moby[];
extern void sound_stop(s32);

/* Shuts the flamethrower down: stops its sound if the slot still belongs to the hero and is
   playing, then removes the moby. */
void vidcomic_flamethrower_remove(struct Moby *moby) {
    struct VidcomicFlamethrowerVars *vars = moby->pvar;
    s32 sound_slot = vars->sound_slot;

    if (sound_slot != -1) {
        struct SoundSlot *slot = (struct SoundSlot *)&sound_slots_base[sound_slot];
        if ((s32)(slot)->owner == hero_moby[0] && *(&slot->state) != 0) {
            sound_stop(sound_slot);
        }
    }
    vars->sound_slot = -1;
    ((void (*)(void *))moby_remove)(moby);
}
/* localdecomp:end func_L30_003514D8 */
