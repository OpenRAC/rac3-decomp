#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00672700 (src/levels/shared/L39_00672700.c) */
/* localdecomp:start func_L39_0066FDB0 */
extern s32 mp_weapon_tuning_us[];
extern u32 crc32_table_mp_us[];

/* Computes a CRC-style checksum over the 16-byte-aligned words of a 0x1D4-byte global block
 * starting at `mp_weapon_tuning_us`, using a lookup table, and returns it. */
s32 mp_tuning_checksum_us(void) {
    s32 crc = -1;
    s32 *pc;
    s32 start = (s32)mp_weapon_tuning_us;
    s32 end = start + 0x1D4;
    s32 r;
    u32 *p;
    u32 c;

    r = start % 16;
    if (r != 0) {
        start += 16 - r;
    }
    r = end % 16;
    if (r != 0) {
        end = end - r;
    }
    pc = &crc;
    c = (u32)*pc;
    for (p = (u32 *)start; p < (u32 *)end; p++) {
        c ^= *p;
        c = (c >> 8) ^ crc32_table_mp_us[c & 0xFF];
        c = (c >> 8) ^ crc32_table_mp_us[c & 0xFF];
        c = (c >> 8) ^ crc32_table_mp_us[c & 0xFF];
        c = (c >> 8) ^ crc32_table_mp_us[c & 0xFF];
    }
    *pc = c;
    return crc;
}
/* localdecomp:end func_L39_0066FDB0 */
