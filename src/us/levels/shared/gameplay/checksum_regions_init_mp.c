#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L39_0057BD18 */


extern ChecksumRegionLists checksum_region_lists_mp_us;
extern u8 checksum_rpc_client_mp_us[] __attribute__((section(".sdata")));
extern u8 checksum_region_lists_received_mp_us[];
extern u8 mp_weapon_table_us[];
extern s32 D_L39_0025F780_0057BD18[];
extern struct ConsistencyCheckConfig consistency_check_config_us;
extern s32 D_001D6D24_sda_0057BD18;
extern s32 sce_sif_call_rpc_us(void *, s32, s32, void *, s32, void *, s32, s32, s32);
extern void copy_memory_aligned_us(void *, void *, s32);

/* Builds the two lists of memory regions that are checksummed: asks the IOP for its regions over
   RPC, appends two EE regions, word-aligns every region and totals each list. Probably part of an
   anti-cheat check. It also counts the nonzero words among 0xC0 at `consistency_check_config`. */
void checksum_regions_init_mp_us(void) {
    u8 buf[16];
    s32 n = checksum_region_lists_mp_us.n2;
    s32 i;
    s32 k;

    sce_sif_call_rpc_us(checksum_rpc_client_mp_us, 5, 0, buf, 16, &checksum_region_lists_mp_us, 0x1A0, 0, 0);
    copy_memory_aligned_us(checksum_region_lists_received_mp_us, &checksum_region_lists_mp_us, 0x330);
    checksum_region_lists_mp_us.r2[n].start = (s32)mp_weapon_table_us;
    checksum_region_lists_mp_us.r2[n].end = (s32)mp_weapon_table_us + 0xC80;
    n++;
    checksum_region_lists_mp_us.r2[n].start = D_L39_0025F780_0057BD18[10];
    checksum_region_lists_mp_us.r2[n].end = D_L39_0025F780_0057BD18[11];
    n++;
    checksum_region_lists_mp_us.n2 = n;
    checksum_region_lists_mp_us.total2 = 0;
    for (i = 0; i < checksum_region_lists_mp_us.n2; i++) {
        checksum_region_lists_mp_us.r2[i].start = (checksum_region_lists_mp_us.r2[i].start + 3) & ~3;
        checksum_region_lists_mp_us.r2[i].end &= ~3;
        checksum_region_lists_mp_us.total2 += checksum_region_lists_mp_us.r2[i].end - checksum_region_lists_mp_us.r2[i].start;
    }
    checksum_region_lists_mp_us.total1 = 0;
    for (i = 0; i < checksum_region_lists_mp_us.n1; i++) {
        checksum_region_lists_mp_us.r1[i].start = (checksum_region_lists_mp_us.r1[i].start + 3) & ~3;
        checksum_region_lists_mp_us.r1[i].end &= ~3;
        checksum_region_lists_mp_us.total1 += checksum_region_lists_mp_us.r1[i].end - checksum_region_lists_mp_us.r1[i].start;
    }
    D_001D6D24_sda_0057BD18 = 0;
    for (k = 0; k < 0xC0; k++) {
        if (consistency_check_config_us.w[k] != 0) {
            D_001D6D24_sda_0057BD18++;
        }
    }
}
/* localdecomp:end func_L39_0057BD18 */
