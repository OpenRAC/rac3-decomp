#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/checksum_queue_step_mp.h"
#include "cpu.h"

/* localdecomp:start func_L39_0057CEB0 */
typedef struct {
    u8 region_index;
    u8 is_iop;
    s16 id;
    s32 pos;
    s32 iop_end;
    s32 ee_end;
    u32 crc;
} ChecksumRequest;

typedef struct {
    s32 start;
    s32 end;
} ChecksumRegion;

typedef struct {
    s32 w0;
    s16 n1;
    s16 n2;
    s32 total1;
    s32 total2;
    ChecksumRegion r1[50];
    ChecksumRegion r2[50];
} ChecksumRegionLists;

extern ChecksumRequest checksum_request_queue_mp[];
extern ChecksumRequest checksum_request_queue_second_mp[];
extern u8 checksum_iop_fetch_buffer_mp[];
extern ChecksumRegionLists checksum_region_lists_mp;
extern u32 crc32_table_mp[];
extern s32 D_001D6D10_sda;
extern s32 check_value_id_base;
extern s32 D_001D6D1C_sda;
extern s32 mp_unlock_scan_second_format_0;
extern s32 D_001D6D44_sda;
extern s32 D_001D6D48_sda;
extern s32 rpc_get_other_data(void *, s32, void *, s32, s32);

/* Continues the CRC in *crc over the words from word up to end, a byte at a time through the
   table `crc32_table_mp`, and returns the first word not processed. */
static __inline__ u32 *crc_0057CEB0(u32 *crc, u32 *word, u32 *end) {
    u32 value = *crc;

    for (; word < end; word++) {
        value ^= *word;
        value = (value >> 8) ^ crc32_table_mp[value & 0xFF];
        value = (value >> 8) ^ crc32_table_mp[value & 0xFF];
        value = (value >> 8) ^ crc32_table_mp[value & 0xFF];
        value = (value >> 8) ^ crc32_table_mp[value & 0xFF];
    }
    *crc = value;
    return word;
}

/* Does one step, at most 0x800 bytes, of the oldest queued checksum request: IOP memory is
   fetched into `checksum_iop_fetch_buffer_mp` first, EE memory is read in place. A request over a region list
   moves on to the next region at the end of each one. Records the CPU cycles used and their
   maximum. The second queue is served only when the first is empty. */
void checksum_queue_step_mp(void) {
    u8 receive_data[0x20];
    u32 start_count;
    s32 elapsed;
    s32 pos;
    s32 chunk_end;
    s32 region_end;
    u32 *next;

    start_count = CpuGetCount();
    if (D_001D6D10_sda != check_value_id_base) {
        pos = checksum_request_queue_mp[D_001D6D10_sda].pos;
        chunk_end = pos + 0x800;
        if (checksum_request_queue_mp[D_001D6D10_sda].is_iop != 0) {
            if (checksum_request_queue_mp[D_001D6D10_sda].iop_end >= pos && checksum_request_queue_mp[D_001D6D10_sda].iop_end < chunk_end) {
                chunk_end = checksum_request_queue_mp[D_001D6D10_sda].iop_end;
            }
            if (checksum_request_queue_mp[D_001D6D10_sda].region_index != 0xFF &&
                checksum_region_lists_mp.r1[checksum_request_queue_mp[D_001D6D10_sda].region_index].end < chunk_end) {
                s32 size;

                size = checksum_region_lists_mp.r1[checksum_request_queue_mp[D_001D6D10_sda].region_index].end - (pos & ~3);
                rpc_get_other_data(receive_data, pos & ~3, checksum_iop_fetch_buffer_mp, (size + 3) & ~3, 0);
                crc_0057CEB0(&checksum_request_queue_mp[D_001D6D10_sda].crc, (u32 *)(checksum_iop_fetch_buffer_mp + (checksum_request_queue_mp[D_001D6D10_sda].pos & ~3)), (u32 *)(checksum_iop_fetch_buffer_mp + size));
                checksum_request_queue_mp[D_001D6D10_sda].region_index = (checksum_request_queue_mp[D_001D6D10_sda].region_index + 1) % checksum_region_lists_mp.n1;
                checksum_request_queue_mp[D_001D6D10_sda].pos = checksum_region_lists_mp.r1[checksum_request_queue_mp[D_001D6D10_sda].region_index].start;
            } else {
                s32 size;

                size = chunk_end - (checksum_request_queue_mp[D_001D6D10_sda].pos & ~3);
                rpc_get_other_data(receive_data, checksum_request_queue_mp[D_001D6D10_sda].pos & ~3, checksum_iop_fetch_buffer_mp, (size + 3) & ~3, 0);
                crc_0057CEB0(&checksum_request_queue_mp[D_001D6D10_sda].crc, (u32 *)(checksum_iop_fetch_buffer_mp + (checksum_request_queue_mp[D_001D6D10_sda].pos & 3)), (u32 *)(checksum_iop_fetch_buffer_mp + size));
                checksum_request_queue_mp[D_001D6D10_sda].pos = chunk_end;
            }
            if (checksum_request_queue_mp[D_001D6D10_sda].pos == checksum_request_queue_mp[D_001D6D10_sda].iop_end) {
                D_001D6D10_sda = (D_001D6D10_sda + 1) & 0xF;
            }
        } else {
            if (checksum_request_queue_mp[D_001D6D10_sda].ee_end >= pos && checksum_request_queue_mp[D_001D6D10_sda].ee_end < chunk_end) {
                chunk_end = checksum_request_queue_mp[D_001D6D10_sda].ee_end;
            }
            if (checksum_request_queue_mp[D_001D6D10_sda].region_index != 0xFF &&
                (region_end = checksum_region_lists_mp.r2[checksum_request_queue_mp[D_001D6D10_sda].region_index].end) < chunk_end) {
                crc_0057CEB0(&checksum_request_queue_mp[D_001D6D10_sda].crc, (u32 *)checksum_request_queue_mp[D_001D6D10_sda].pos, (u32 *)region_end);
                checksum_request_queue_mp[D_001D6D10_sda].region_index = (checksum_request_queue_mp[D_001D6D10_sda].region_index + 1) % checksum_region_lists_mp.n2;
                checksum_request_queue_mp[D_001D6D10_sda].pos = checksum_region_lists_mp.r2[checksum_request_queue_mp[D_001D6D10_sda].region_index].start;
            } else {
                next = crc_0057CEB0(&checksum_request_queue_mp[D_001D6D10_sda].crc, (u32 *)checksum_request_queue_mp[D_001D6D10_sda].pos, (u32 *)chunk_end);
                checksum_request_queue_mp[D_001D6D10_sda].pos = (s32)next;
            }
            if (checksum_request_queue_mp[D_001D6D10_sda].pos == checksum_request_queue_mp[D_001D6D10_sda].ee_end) {
                D_001D6D10_sda = (D_001D6D10_sda + 1) & 0xF;
            }
        }
    } else if (D_001D6D1C_sda != mp_unlock_scan_second_format_0) {
        s32 pos_2;
        s32 chunk_end_2;
        u32 *next_2;

        pos_2 = checksum_request_queue_second_mp[D_001D6D1C_sda].pos;
        chunk_end_2 = pos_2 + 0x800;
        if (checksum_request_queue_second_mp[D_001D6D1C_sda].ee_end < chunk_end_2) {
            chunk_end_2 = checksum_request_queue_second_mp[D_001D6D1C_sda].ee_end;
        }
        next_2 = crc_0057CEB0(&checksum_request_queue_second_mp[D_001D6D1C_sda].crc, (u32 *)pos_2, (u32 *)chunk_end_2);
        checksum_request_queue_second_mp[D_001D6D1C_sda].pos = (s32)next_2;
        if (checksum_request_queue_second_mp[D_001D6D1C_sda].pos == checksum_request_queue_second_mp[D_001D6D1C_sda].ee_end) {
            D_001D6D1C_sda = (D_001D6D1C_sda + 1) & 0xF;
        }
    }
    elapsed = CpuGetCount() - start_count;
    D_001D6D44_sda = elapsed;
    if (D_001D6D48_sda < elapsed) {
        D_001D6D48_sda = elapsed;
    }
}
/* localdecomp:end func_L39_0057CEB0 */

LINKER_REMNANT("asm/levels", func_L39_0057D530);
