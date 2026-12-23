#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
    u8 pad20[0x38];
    s32 f58;
    u8 pad5C[0x24];
} MpSoundSlotView;


/* localdecomp:start func_L39_005F3718 */
extern u8 mp_sound_state[];
typedef int Q_005F3718 __attribute__((mode(TI)));

/* Sets a sound slot's offset from its moby and marks it to use it (flag 0x40). Returns 1. */
s32 sound_set_offset_mp(s32 slot, void *offset) {
    u8 *sound;

    if ((u32)slot < 0x34) {
        sound = mp_sound_state + (slot << 7);
        *(u32 *)(sound + 0x118) |= 0x40;
        *(Q_005F3718 *)(mp_sound_state + (slot << 7) + 0xF0) = *(Q_005F3718 *)offset;
    }
    return 1;
}
/* localdecomp:end func_L39_005F3718 */
