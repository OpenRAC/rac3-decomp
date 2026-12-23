#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
    u8 pad20[0x38];
    s32 f58;
    u8 pad5C[0x24];
} E_005F2FF8;

/* localdecomp:start func_L39_005F35D8 */
extern int mp_level_sound_def_count;
__asm__(".extern D_L39_0024BB68, 16");
__asm__(".extern D_L39_0024BB6C, 4");
extern int mp_level_sound_defs;
extern char mp_sound_state[];

/* Plays entry number index of the sound table at the position of an object (+0x40) with the
   given volume. Returns the slot or -1. */
int sound_play_at_object_mp(int index, int flags, int object, int volume)
{
    int slot;
    char *sound;
    if (index >= mp_level_sound_def_count)
        return -1;
    if (index == 0xFFFFFFFFU) {
        return -1;
    } else {
        slot = sound_start_mp((char *)(mp_level_sound_defs + index * 32), flags, 0, object + 0x40, volume);
        if (slot >= 0) {
            sound = mp_sound_state + slot * 128;
            *(int *)(sound + 256) = object;
            *(short *)(sound + 202) = index;
        }
        return slot;
    }
}
/* localdecomp:end func_L39_005F35D8 */
