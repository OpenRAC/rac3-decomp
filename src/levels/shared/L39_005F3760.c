#include "common.h"

/* localdecomp:start func_L39_005F3760 */
extern unsigned char D_001FE020[];

/* Sets a sound slot's volume. Returns 1. */
int func_L39_005F3760(unsigned int slot, int volume) {
    unsigned char *sound;
    if (slot < 0x34) {
        sound = D_001FE020 + (slot << 7);
        *(short *)(sound + 0xCC) = volume;
    }
    return 1;
}
/* localdecomp:end func_L39_005F3760 */

/* localdecomp:start func_L39_005F3788 */
/* Sets a sound slot's pitch offset (+0x18 of the slot). Returns 1. */
int func_L39_005F3788(unsigned int slot, int pitch)
{
    char *sound;
    if (slot < 0x34) {
        sound = D_001FE020 + slot * 128;
        *(int *)(sound + 0xD8) = pitch;
    }
    return 1;
}
/* localdecomp:end func_L39_005F3788 */
