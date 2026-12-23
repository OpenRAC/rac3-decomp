#include "common.h"

/* localdecomp:start func_L39_0057CCC0 */
typedef struct {
    s32 start;
    s32 end;
} Region_0057CCC0;

typedef struct {
    s32 w0;
    s16 iop_count;
    s16 ee_count;
    s32 iop_bytes;
    s32 ee_bytes;
    Region_0057CCC0 iop_regions[50];
    Region_0057CCC0 ee_regions[50];
} S_0057CCC0;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w[0xC0];
} S_1A6A80_0057CCC0;

extern S_0057CCC0 D_L39_00480D78;
extern u8 D_L39_00240248[] __attribute__((section(".sdata")));
extern u8 D_L39_00228700[];
extern u8 D_L39_0049C890[];
extern s32 D_L39_0025F680[];
extern S_1A6A80_0057CCC0 D_001A6A80;
extern s32 D_001D6D24_sda;
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, s32, s32);
extern void func_0038CC88(void *, void *, s32);

/* Builds the two lists of memory regions that are checksummed: asks the IOP for its regions over
   RPC, appends two EE regions, word-aligns every region and totals each list. Probably part of
   an anti-cheat check. It also counts the nonzero words among 0xC0 at D_001A6A80. */
void func_L39_0057CCC0(void) {
    u8 send_buffer[16];
    s32 ee_count = D_L39_00480D78.ee_count;
    s32 i;
    s32 k;

    func_00129E18(D_L39_00240248, 5, 0, send_buffer, 16, &D_L39_00480D78, 0x1A0, 0, 0);
    func_0038CC88(D_L39_00228700, &D_L39_00480D78, 0x330);
    D_L39_00480D78.ee_regions[ee_count].start = (s32)D_L39_0049C890;
    D_L39_00480D78.ee_regions[ee_count].end = (s32)D_L39_0049C890 + 0xC80;
    ee_count++;
    D_L39_00480D78.ee_regions[ee_count].start = D_L39_0025F680[10];
    D_L39_00480D78.ee_regions[ee_count].end = D_L39_0025F680[11];
    ee_count++;
    D_L39_00480D78.ee_count = ee_count;
    D_L39_00480D78.ee_bytes = 0;
    for (i = 0; i < D_L39_00480D78.ee_count; i++) {
        D_L39_00480D78.ee_regions[i].start = (D_L39_00480D78.ee_regions[i].start + 3) & ~3;
        D_L39_00480D78.ee_regions[i].end &= ~3;
        D_L39_00480D78.ee_bytes += D_L39_00480D78.ee_regions[i].end - D_L39_00480D78.ee_regions[i].start;
    }
    D_L39_00480D78.iop_bytes = 0;
    for (i = 0; i < D_L39_00480D78.iop_count; i++) {
        D_L39_00480D78.iop_regions[i].start = (D_L39_00480D78.iop_regions[i].start + 3) & ~3;
        D_L39_00480D78.iop_regions[i].end &= ~3;
        D_L39_00480D78.iop_bytes += D_L39_00480D78.iop_regions[i].end - D_L39_00480D78.iop_regions[i].start;
    }
    D_001D6D24_sda = 0;
    for (k = 0; k < 0xC0; k++) {
        if (D_001A6A80.w[k] != 0) {
            D_001D6D24_sda++;
        }
    }
}
/* localdecomp:end func_L39_0057CCC0 */
