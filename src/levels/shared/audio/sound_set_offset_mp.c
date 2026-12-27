#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/sound.h"


/* localdecomp:start func_L39_005F3718 */
extern u8 mp_sound_state[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xF0];
    /* 0xF0 */ vu0_q unk_F0;
} SoundSetOffsetMpMpSoundState;


/* Sets a sound slot's offset from its moby and marks it to use it (flag 0x40). Returns 1. */
s32 sound_set_offset_mp(s32 slot, void *offset) {
    struct SoundSlot *sound;

    if ((u32)slot < 0x34) {
        sound = (struct SoundSlot *)(mp_sound_state + (slot << 7));
        sound->flags |= 0x40;
        *(vu0_q *)&((SoundSetOffsetMpMpSoundState *)(mp_sound_state + (slot << 7)))->unk_F0 = *(vu0_q *)offset;
    }
    return 1;
}
/* localdecomp:end func_L39_005F3718 */
