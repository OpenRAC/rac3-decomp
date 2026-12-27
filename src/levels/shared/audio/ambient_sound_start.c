#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L40_004C5C78 */
extern s32 level_sound_count_l40;
__asm__(".extern D_L40_00248068, 16");
extern s32 level_sound_table_l40;
__asm__(".extern D_L40_0024806C, 16");
extern s32 level_sound_base_l40;
__asm__(".extern D_L40_00242918, 16");
extern char mp_sound_state[];
extern s32 sound_start_mp(void *a, s32 b, s32 c, s32 d, s32 e);

/*
 * Starts a level sound from the table `level_sound_table_l40` (32 bytes a row, offset by
 * `level_sound_base_l40`) and, when the sound slot starts, stores the second argument, the index
 * and the third.
 * @return the sound slot, or -1.
 */
s32 ambient_sound_start(s32 sound_index, s32 volume, s32 handle_arg, s32 moby_arg) {
    s32 slot;
    struct AmbientSoundRecord *p;
    if (level_sound_table_l40 == 0) {
        return -1;
    }
    sound_index = sound_index + level_sound_base_l40;
    if (sound_index >= level_sound_count_l40) {
        return -1;
    }
    slot = sound_start_mp((char *)level_sound_table_l40 + sound_index * 32, volume, handle_arg, 0, 0x400);
    if (slot >= 0) {
        p = mp_sound_state + slot * 128;
        p->handle_arg = handle_arg;
        p->sound_index = sound_index;
        p->moby_arg = moby_arg;
    }
    return slot;
}
/* localdecomp:end func_L40_004C5C78 */
