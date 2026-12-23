#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
    u8 pad20[0x38];
    s32 f58;
    u8 pad5C[0x24];
} E_005F2FF8;

/* localdecomp:start func_L39_005F35D8 */
extern int D_L39_0024BB68;
__asm__(".extern D_L39_0024BB68, 16");
__asm__(".extern D_L39_0024BB6C, 4");
extern int D_L39_0024BB6C;
extern char D_001FE020[];

/* Plays entry number index of the sound table at the position of an object (+0x40) with the
   given volume. Returns the slot or -1. */
int func_L39_005F35D8(int index, int flags, int object, int volume)
{
    int slot;
    char *sound;
    if (index >= D_L39_0024BB68)
        return -1;
    if (index == 0xFFFFFFFFU) {
        return -1;
    } else {
        slot = func_L39_005F3138((char *)(D_L39_0024BB6C + index * 32), flags, 0, object + 0x40, volume);
        if (slot >= 0) {
            sound = D_001FE020 + slot * 128;
            *(int *)(sound + 256) = object;
            *(short *)(sound + 202) = index;
        }
        return slot;
    }
}
/* localdecomp:end func_L39_005F35D8 */
