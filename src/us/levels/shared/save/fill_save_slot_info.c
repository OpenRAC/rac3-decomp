#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/save_types.h"

/* localdecomp:start func_L39_005A6A98 */
extern SaveInfoSlot mp_memcard_block_us[];
extern void *memcpy(void *, const void *, unsigned int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ unsigned char unk_32;
} FillSaveSlotInfoSrc;

int func_0039E788_005A6A98(char *a0);

/* from rac2-decomp's func_0029B0B0, renamed, constants adapted */
/* Fills entry 'entry' of save slot 'slot' in the global save-info table from a save buffer: an
 * invalid flag from `save_checksum_ok`, four values read from the buffer, and an 8-byte stamp copied
 * with memcpy. */
void fill_save_slot_info_us(char *src, int slot, int entry)
{
    mp_memcard_block_us[slot].entries[entry].invalid = func_0039E788_005A6A98(src) == 0;
    src += 0x10;
    mp_memcard_block_us[slot].entries[entry].first = *(int *)src;
    src += 0xC;
    mp_memcard_block_us[slot].entries[entry].second = *(int *)src;
    mp_memcard_block_us[slot].entries[entry].third = ((FillSaveSlotInfoSrc *)src)->unk_32;
    src += 0x88;
    mp_memcard_block_us[slot].entries[entry].fourth = *(int *)src;
    memcpy(mp_memcard_block_us[slot].entries[entry].stamp, src + 0xC, 8);
}
/* localdecomp:end func_L39_005A6A98 */
