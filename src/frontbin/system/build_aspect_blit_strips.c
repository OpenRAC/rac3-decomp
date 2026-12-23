#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003914A0 */
typedef struct {
    u8 p0[0x150];
    s16 h150, h152, h154, h156, h158, h15A;
} E_38CC68;
extern unsigned long D_001D0560[];
extern E_38CC68 *D_001D4CF8_003914A0;
extern u8 D_001439FD[];
extern s32 D_001D5520;
/* Builds the packet at D_001D0560 that copies a frame buffer to the screen in 16 vertical
   strips. When full_height is zero the picture is squeezed vertically to 115/160 of its height;
   with use_argument zero, full_height is taken from the widescreen option instead. */
void func_003914A0(s32 use_argument, s32 full_height) {
    unsigned long *packet = D_001D0560;
    s32 half_height;
    s32 n;
    s32 i;
    packet[0] = (0xC22DUL << 46) | 1;
    packet[1] = 0xEEE;
    packet[2] = 0x30000;
    packet[3] = 0x47;
    packet[4] = (0x8000UL << 17) | 0x261;
    packet[5] = 0x14;
    packet[6] = ((long)D_001D4CF8_003914A0->h156 << 5) | ((long)(((u16)D_001D4CF8_003914A0->h150 >> 6) & 0x3F) << 14) | ((long)D_001D4CF8_003914A0->h154 << 20) | (0xEA80UL << 20);
    packet[7] = 6;
    packet[8] = (0x8800UL << 47) | 0x8010;
    packet[9] = 0x5353;
    if (use_argument == 0) full_height = D_001439FD[0] != 0;
    if (full_height) half_height = D_001D4CF8_003914A0->h15A;
    else half_height = D_001D4CF8_003914A0->h15A * 0x73 / 0xA0;
    n = 10;
    for (i = 0; i < 16; i++) {
        if (D_001D5520 != 0) {
            packet[n++] = i * D_001D4CF8_003914A0->h150;
            packet[n++] = (i * 0x280 + 0x6BF8) | ((long)(0x7FF8 - half_height * 8) << 16);
            packet[n++] = ((i + 1) * D_001D4CF8_003914A0->h150) | (0x1A0L << 20);
            packet[n++] = ((i + 1) * 0x280 + 0x6BF8) | ((long)(half_height * 8 + 0x7FF8) << 16);
        } else {
            packet[n++] = i * D_001D4CF8_003914A0->h150;
            packet[n++] = (i * 0x200 + 0x6FF8) | ((long)(0x7FF8 - half_height * 8) << 16);
            packet[n++] = ((i + 1) * D_001D4CF8_003914A0->h150) | (0x1A0L << 20);
            packet[n++] = ((i + 1) * 0x200 + 0x6FF8) | ((long)(half_height * 8 + 0x7FF8) << 16);
        }
    }
}
/* localdecomp:end func_003914A0 */
