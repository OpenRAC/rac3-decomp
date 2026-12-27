#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/checksum_regions_init_mp.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L39_0057CCC0 */



extern ChecksumRegionLists checksum_region_lists_mp;
extern u8 checksum_rpc_client_mp[] __attribute__((section(".sdata")));
extern u8 checksum_region_lists_received_mp[];
extern u8 mp_weapon_table[];
extern s32 memory_slots_mp[];
extern struct ConsistencyCheckConfig consistency_check_config;
extern s32 consistency_check_code_count;
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, s32, s32);
extern void copy_memory_aligned(void *, void *, s32);

/* Builds the two lists of memory regions that are checksummed: asks the IOP for its regions over
   RPC, appends two EE regions, word-aligns every region and totals each list. Probably part of
   an anti-cheat check. It also counts the nonzero words among 0xC0 at `consistency_check_config`. */
void checksum_regions_init_mp(void) {
    u8 send_buffer[16];
    s32 ee_count = checksum_region_lists_mp.n2;
    s32 i;
    s32 k;

    sce_sif_call_rpc(checksum_rpc_client_mp, 5, 0, send_buffer, 16, &checksum_region_lists_mp, 0x1A0, 0, 0);
    copy_memory_aligned(checksum_region_lists_received_mp, &checksum_region_lists_mp, 0x330);
    checksum_region_lists_mp.r2[ee_count].start = (s32)mp_weapon_table;
    checksum_region_lists_mp.r2[ee_count].end = (s32)mp_weapon_table + 0xC80;
    ee_count++;
    checksum_region_lists_mp.r2[ee_count].start = memory_slots_mp[10];
    checksum_region_lists_mp.r2[ee_count].end = memory_slots_mp[11];
    ee_count++;
    checksum_region_lists_mp.n2 = ee_count;
    checksum_region_lists_mp.total2 = 0;
    for (i = 0; i < checksum_region_lists_mp.n2; i++) {
        checksum_region_lists_mp.r2[i].start = (checksum_region_lists_mp.r2[i].start + 3) & ~3;
        checksum_region_lists_mp.r2[i].end &= ~3;
        checksum_region_lists_mp.total2 += checksum_region_lists_mp.r2[i].end - checksum_region_lists_mp.r2[i].start;
    }
    checksum_region_lists_mp.total1 = 0;
    for (i = 0; i < checksum_region_lists_mp.n1; i++) {
        checksum_region_lists_mp.r1[i].start = (checksum_region_lists_mp.r1[i].start + 3) & ~3;
        checksum_region_lists_mp.r1[i].end &= ~3;
        checksum_region_lists_mp.total1 += checksum_region_lists_mp.r1[i].end - checksum_region_lists_mp.r1[i].start;
    }
    consistency_check_code_count = 0;
    for (k = 0; k < 0xC0; k++) {
        if (consistency_check_config.w[k] != 0) {
            consistency_check_code_count++;
        }
    }
}
/* localdecomp:end func_L39_0057CCC0 */
