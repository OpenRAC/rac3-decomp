#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0057CCC0 (src/levels/shared/L39_0057CCC0.c) */
/* localdecomp:start func_L39_0057BD18 */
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

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w[0xC0];
} ConsistencyCheckConfig;

extern ChecksumRegionLists checksum_region_lists_mp_us;
extern u8 checksum_rpc_client_mp_us[] __attribute__((section(".sdata")));
extern u8 checksum_region_lists_received_mp_us[];
extern u8 mp_weapon_table_us[];
extern s32 D_L39_0025F780_0057BD18[];
extern ConsistencyCheckConfig consistency_check_config_us;
extern s32 D_001D6D24_sda_0057BD18;
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, s32, s32);
extern void func_00388550(void *, void *, s32);

void checksum_regions_init_mp(void) {
    u8 buf[16];
    s32 n = checksum_region_lists_mp_us.n2;
    s32 i;
    s32 k;

    func_00129E18(checksum_rpc_client_mp_us, 5, 0, buf, 16, &checksum_region_lists_mp_us, 0x1A0, 0, 0);
    func_00388550(checksum_region_lists_received_mp_us, &checksum_region_lists_mp_us, 0x330);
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
