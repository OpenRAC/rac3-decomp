#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003D96F0(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D9378 */
__asm__(".extern D_001D5634_003D9378, 4");
extern s32 D_001D5600_003D9378;
extern s32 D_001D5604_003D9378;
extern s32 D_001D5628_003D9378;
extern s32 D_001D5630_003D9378;
extern s32 D_001D5634_003D9378;
extern s32 D_001D55F8_003D9378;
extern u8 D_001D3650_003D9378[];
extern void func_003D7668(u8 **, s32, s32, s32, s32, s32, s32);
extern void func_003D7C08();
/* Builds the fixed packet in D_001D3650 that shrinks the screen into a 256 pixel buffer and
   blurs it twice, and stores its length in D_001D55F8. */
void func_003D9378(void) {
    u8 *packet;
    unsigned long *header = (unsigned long *)D_001D3650_003D9378;
    header[0] = 0x5000000000000001UL;
    header[1] = 0xEEEEEEEEEEEEEEEEUL;
    header[2] = 0;
    header[3] = 0x3F;
    header[4] = 0xA0000000A0UL;
    header[5] = 0x19;
    header[6] = 0x100000000UL;
    header[7] = 0x4F;
    header[8] = 0x60;
    header[9] = 0x15;
    header[10] = 5;
    header[11] = 9;
    packet = D_001D3650_003D9378 + 0x60;
    func_003D7668(&packet, D_001D5630_003D9378, D_001D5600_003D9378, D_001D5604_003D9378, D_001D5628_003D9378, 0x100, 0x100);
    func_003D7C08(&packet, D_001D5628_003D9378, D_001D5634_003D9378);
    func_003D7C08(&packet, D_001D5628_003D9378, D_001D5634_003D9378);
    D_001D55F8_003D9378 = packet - D_001D3650_003D9378;
}
/* localdecomp:end func_003D9378 */

extern s32 D_001D5600_003D94B8;
extern s32 D_001D5604_003D94B8;
extern s32 D_001D5628_003D94B8;
extern s32 D_001D55FC_003D94B8;
extern u8 D_001D3EF0[];
extern s32 func_003D90A8();
extern void func_003D6F78(u8 **, s32, s32, s32, s32, s32, s32);
/* localdecomp:start func_003D94B8 */
__asm__(".extern D_001D5600_003D94B8, 16");
__asm__(".extern D_001D5604_003D94B8, 16");
__asm__(".extern D_001D5628_003D94B8, 16");
__asm__(".extern D_001D55FC_003D94B8, 16");
extern s32 func_003D8A70();
extern s32 func_003D8D50();
/* Builds the fixed packet in D_001D3EF0 that turns depth into frame alpha and then draws the
   blurred screen over the frame weighted by that alpha (probably a depth-of-field effect), and
   stores its length in D_001D55FC. */
void func_003D94B8(void) {
    u8 *packet;
    packet = D_001D3EF0;
    func_003D8A70(&packet, D_001D5600_003D94B8, D_001D5604_003D94B8, D_001D5600_003D94B8 >> 6, 0, 0, (D_001D5600_003D94B8 + 1) << 4, (D_001D5604_003D94B8 + 1) << 4);
    func_003D8D50(&packet, 1);
    func_003D90A8(&packet, D_001D5600_003D94B8, D_001D5604_003D94B8, D_001D5600_003D94B8 >> 6, 0, 0, (D_001D5600_003D94B8 + 1) << 4, (D_001D5604_003D94B8 + 1) << 4, 0xFF82FF);
    func_003D6F78(&packet, D_001D5628_003D94B8, 0x100, 0x100, 0, 1, 0x80);
    D_001D55FC_003D94B8 = (s32)packet - (s32)D_001D3EF0;
}
/* localdecomp:end func_003D94B8 */

/* localdecomp:start func_003D95A8 */
__asm__(".extern D_001D5634, 4");
__asm__(".extern D_001D5630, 4");
extern s32 func_003D6DD8();
extern void func_003D9378(void);
extern void func_003D94B8(void);
extern s32 D_001D5634;
extern s32 D_001D5630;
extern s32 D_001D5628;
extern s32 D_001A1ED4[];
extern s32 D_001D55EC;
/* Allocates the two small buffers of the depth blur, takes the frame buffer address from
   D_001A1ED4, builds both packets and sets bit 1 of D_001D55EC. */
void func_003D95A8(void) {
    s32 vram_cursor[4];
    vram_cursor[0] = 0x37C000;
    D_001D5634 = func_003D6DD8(vram_cursor, 0x40000);
    D_001D5628 = func_003D6DD8(vram_cursor, 0x40000);
    D_001D5630 = D_001A1ED4[0];
    func_003D9378();
    func_003D94B8();
    D_001D55EC |= 2;
}
/* localdecomp:end func_003D95A8 */

/* localdecomp:start func_003D9618 */
extern u32 *D_001DA050;
extern s32 D_001D55F8;
extern s32 D_001D55FC;
extern u8 D_001D3650[];
extern u8 D_001D3EF0[];
/* Queues the two depth blur packets (D_001D3650 and D_001D3EF0) on the DMA list. */
void func_003D9618(void) {
    D_001DA050[0] = (D_001D55F8 >> 4) | 0x30000000;
    D_001DA050[1] = (u32)D_001D3650;
    D_001DA050[2] = 0;
    D_001DA050[3] = (D_001D55F8 >> 4) | 0x50000000;
    D_001DA050 += 4;
    D_001DA050[0] = (D_001D55FC >> 4) | 0x30000000;
    D_001DA050[1] = (u32)D_001D3EF0;
    D_001DA050[2] = 0;
    D_001DA050[3] = (D_001D55FC >> 4) | 0x50000000;
    D_001DA050 += 4;
}
/* localdecomp:end func_003D9618 */

/* localdecomp:start func_003D96F0 */
typedef struct { u8 pad[0x150]; s16 h150; s16 h152; } S_1CFEC0;
extern S_1CFEC0 D_1CFEC0;
extern s32 D_001D5604;
extern s32 D_001D5600;
extern void func_003D80E8();
extern void func_003D95A8();
/* Records the screen width and height and initializes both full-screen blur effects. */
void func_003D96F0(void) {
    S_1CFEC0 *screen = &D_1CFEC0;
    D_001D5600 = screen->h150;
    D_001D5604 = screen->h152;
    func_003D80E8();
    func_003D95A8();
}
/* localdecomp:end func_003D96F0 */
