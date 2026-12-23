#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void moby_remove(u8 *p);

/* localdecomp:start func_L30_003514D8 */
extern void moby_remove(u8 *p);
typedef struct {
    u8 pad[0x80];
} VidcomicSoundSlot;

extern VidcomicSoundSlot sound_slots_base[];
extern s32 hero_moby[];
extern void sound_stop(s32);

/* Shuts the flamethrower down: stops its sound if the slot still belongs to the hero and is
   playing, then removes the moby. */
void vidcomic_flamethrower_remove(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 sound_slot = *(s32 *)(vars + 0x20);

    if (sound_slot != -1) {
        u8 *slot = (u8 *)&sound_slots_base[sound_slot];
        if (*(s32 *)(slot + 0xDC) == hero_moby[0] && *(slot + 0xD0) != 0) {
            sound_stop(sound_slot);
        }
    }
    *(s32 *)(vars + 0x20) = -1;
    ((void (*)(void *))moby_remove)(moby);
}
/* localdecomp:end func_L30_003514D8 */
