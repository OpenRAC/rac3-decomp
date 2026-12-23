#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
    u8 pad20[0x38];
    s32 f58;
    u8 pad5C[0x24];
} E_005F2FF8;


/* localdecomp:start func_L39_005F3668 */
extern s32 D_L39_00242918;
extern s32 D_L39_0024BB68;
extern u8 *D_L39_0024BB6C;
extern u8 D_001FE020[];
extern s32 func_003A4FF8(u8 *, s32, s32, s32, s32);

/* Plays one of the extra sounds that follow the level's sounds in the table, chosen by group, b
   and c (four per group). Returns the slot or -1. */
s32 func_L39_005F3668(u32 group, s32 b, s32 c, s32 flags, s32 moby, s32 volume) {
    s32 index;
    s32 slot;
    u8 *sound;

    if (group == 0xFFFFFFFF) {
        return -1;
    }
    index = group * 4 + b * 2 + c + D_L39_00242918;
    if (index >= D_L39_0024BB68) {
        return -1;
    }
    slot = func_003A4FF8(D_L39_0024BB6C + index * 32, flags, moby, 0, volume);
    if (slot >= 0) {
        sound = D_001FE020 + (slot << 7);
        *(s32 *)(sound + 220) = moby;
        *(s16 *)(sound + 202) = index;
    }
    return slot;
}
/* localdecomp:end func_L39_005F3668 */
