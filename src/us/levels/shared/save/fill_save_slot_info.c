#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A88B0 (src/levels/shared/L39_005A88B0.c) */
/* localdecomp:start func_L39_005A6A98 */
typedef struct {
    int first, second, third, fourth;
    char stamp[8];
    int invalid;
} SaveInfoEntry;
typedef struct {
    char header[0x30];
    SaveInfoEntry entries[4];
} SaveInfoSlot;
extern SaveInfoSlot mp_memcard_block_us[];
extern void *memcpy(void *, const void *, unsigned int);
int func_0039E788_005A6A98(char *a0);

/* from rac2-decomp's func_0029B0B0, renamed, constants adapted */
/* Fills entry 'entry' of save slot 'slot' in the global save-info table from a save buffer: an
 * invalid flag from func_0039E788, four values read from the buffer, and an 8-byte stamp copied
 * with memcpy. */
void func_L39_005A6A98(char *src, int slot, int entry)
{
    mp_memcard_block_us[slot].entries[entry].invalid = func_0039E788_005A6A98(src) == 0;
    src += 0x10;
    mp_memcard_block_us[slot].entries[entry].first = *(int *)src;
    src += 0xC;
    mp_memcard_block_us[slot].entries[entry].second = *(int *)src;
    mp_memcard_block_us[slot].entries[entry].third = *(unsigned char *)(src + 0x32);
    src += 0x88;
    mp_memcard_block_us[slot].entries[entry].fourth = *(int *)src;
    memcpy(mp_memcard_block_us[slot].entries[entry].stamp, src + 0xC, 8);
}
/* localdecomp:end func_L39_005A6A98 */
