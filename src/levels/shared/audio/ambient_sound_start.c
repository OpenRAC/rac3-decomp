#include "common.h"

/* localdecomp:start func_L40_004C5C78 */
extern s32 D_L40_00248068;
__asm__(".extern D_L40_00248068, 16");
extern s32 D_L40_0024806C;
__asm__(".extern D_L40_0024806C, 16");
extern s32 D_L40_00242918;
__asm__(".extern D_L40_00242918, 16");
extern char D_001FE020[];
extern s32 func_L39_005F3138(void *a, s32 b, s32 c, s32 d, s32 e);

/* ambient_sound_start: starts a level sound from the table D_L40_0024806C (32 bytes a row, offset by D_L40_00242918) and, when the sound slot starts, stores the second argument at +0xDC, the index at +0xCA and the third at +0x114.
 * @return the sound slot, or -1 */
s32 func_L40_004C5C78(s32 sound_index, s32 volume, s32 handle_arg, s32 moby_arg) {
    s32 slot;
    char *p;
    if (D_L40_0024806C == 0) {
        return -1;
    }
    sound_index = sound_index + D_L40_00242918;
    if (sound_index >= D_L40_00248068) {
        return -1;
    }
    slot = func_L39_005F3138((char *)D_L40_0024806C + sound_index * 32, volume, handle_arg, 0, 0x400);
    if (slot >= 0) {
        p = D_001FE020 + slot * 128;
        *(s32 *)(p + 0xDC) = handle_arg;
        *(s16 *)(p + 0xCA) = sound_index;
        *(s32 *)(p + 0x114) = moby_arg;
    }
    return slot;
}
/* localdecomp:end func_L40_004C5C78 */
