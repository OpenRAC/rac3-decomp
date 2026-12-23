#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00672700 */
extern s32 mp_weapon_tuning[];
extern u32 crc32_table_mp[];

/* Returns a CRC, starting from -1, of the 16-byte-aligned part of the 0x1D4 bytes at `mp_weapon_tuning`. */
s32 mp_tuning_checksum(void) {
    s32 crc = -1;
    s32 *crc_ptr;
    s32 start = (s32)mp_weapon_tuning;
    s32 end = start + 0x1D4;
    s32 misalign;
    u32 *word;
    u32 value;

    misalign = start % 16;
    if (misalign != 0) {
        start += 16 - misalign;
    }
    misalign = end % 16;
    if (misalign != 0) {
        end = end - misalign;
    }
    crc_ptr = &crc;
    value = (u32)*crc_ptr;
    for (word = (u32 *)start; word < (u32 *)end; word++) {
        value ^= *word;
        value = (value >> 8) ^ crc32_table_mp[value & 0xFF];
        value = (value >> 8) ^ crc32_table_mp[value & 0xFF];
        value = (value >> 8) ^ crc32_table_mp[value & 0xFF];
        value = (value >> 8) ^ crc32_table_mp[value & 0xFF];
    }
    *crc_ptr = value;
    return crc;
}
/* localdecomp:end func_L39_00672700 */
