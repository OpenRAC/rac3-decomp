#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x00 */ int w[32];
} S;

/* localdecomp:start func_L04_004BA9F8 */
extern S sound_slots_base[];
/* Sets the word of sound slot a (0 to 0x33), probably its pitch offset. Always returns 1. */
int sound_set_pitch(unsigned int slot, int value) {
    if (slot < 0x34) { int *words = sound_slots_base[slot].w; words[0x36] = value; }
    return 1;
}
/* localdecomp:end func_L04_004BA9F8 */
