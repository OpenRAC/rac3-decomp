#include "common.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void func_003C2880(u8 *p);

/* localdecomp:start func_L30_003514D8 */
extern void func_003C2880(u8 *p);
typedef struct {
    u8 pad[0x80];
} S_1A30B0;

extern S_1A30B0 D_001A30B0[];
extern s32 D_001A71A0[];
extern void func_003A4F28(s32);

/* Shuts the flamethrower down: stops its sound if the slot still belongs to the hero and is
   playing, then removes the moby. */
void func_L30_003514D8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 sound_slot = *(s32 *)(vars + 0x20);

    if (sound_slot != -1) {
        u8 *slot = (u8 *)&D_001A30B0[sound_slot];
        if (*(s32 *)(slot + 0xDC) == D_001A71A0[0] && *(slot + 0xD0) != 0) {
            func_003A4F28(sound_slot);
        }
    }
    *(s32 *)(vars + 0x20) = -1;
    ((void (*)(void *))func_003C2880)(moby);
}
/* localdecomp:end func_L30_003514D8 */
