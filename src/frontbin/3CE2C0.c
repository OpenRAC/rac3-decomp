#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003CE2C0(void);


extern u32 *D_001DA050_003CE2C0;
extern u32 *D_001DA600_003CE2C0;
extern u32 *D_001DA604_003CE2C0;
extern s32 D_001D4BB0_003CE2C0;
extern s32 D_001D4BB4_003CE2C0;
extern void func_003A02E8();
extern void func_003A9618();
/* localdecomp:start func_003CE2C0 */
/* from frontbin's func_00389370 */
__asm__(".extern D_001DA600_003CE2C0, 16");
__asm__(".extern D_001DA050_003CE2C0, 16");
__asm__(".extern D_001DA604_003CE2C0, 16");
__asm__(".extern D_001D4BB0_003CE2C0, 16");
__asm__(".extern D_001D4BB4_003CE2C0, 16");
/* Appends the texture paging packets after the sky's drawing and chains the DMA tags so that
   they are sent before it. */
void func_003CE2C0(void) {
    u32 *dma_ptr = D_001DA050_003CE2C0;
    D_001DA604_003CE2C0 = dma_ptr;
    dma_ptr += 4;
    D_001DA050_003CE2C0 = dma_ptr;
    D_001DA600_003CE2C0[0] = 0x20000000;
    D_001DA600_003CE2C0[1] = (u32)D_001DA050_003CE2C0;
    D_001DA600_003CE2C0[2] = 0;
    D_001DA600_003CE2C0[3] = 0;
    func_003A02E8();
    func_003A9618();
    D_001DA050_003CE2C0[0] = 0x20000000;
    D_001DA050_003CE2C0[1] = (u32)(D_001DA600_003CE2C0 + 4);
    D_001DA050_003CE2C0[2] = 0;
    D_001DA050_003CE2C0[3] = 0;
    D_001DA050_003CE2C0 += 4;
    D_001DA604_003CE2C0[0] = 0x20000000;
    D_001DA604_003CE2C0[1] = (u32)D_001DA050_003CE2C0;
    D_001DA604_003CE2C0[2] = 0;
    D_001DA604_003CE2C0[3] = 0;
    D_001D4BB0_003CE2C0 = D_001D4BB4_003CE2C0;
}
/* localdecomp:end func_003CE2C0 */

LINKER_REMNANT("asm/remnants", func_003CE3D8);

/* localdecomp:start func_003CE3E0 */
typedef struct { u16 pad; u16 flags; } Q_3C8E70;
typedef struct { u8 pad[6]; s16 n; u8 pad2[0x18]; Q_3C8E70 *arr[1]; } P_3C8E70;
extern P_3C8E70 *D_001DA5F0[];
extern void func_003CE5E8(Q_3C8E70 *);
extern void func_003CE440(Q_3C8E70 *);
/* Draws one sky shell if the index is in range, with the untextured (Gouraud) routine when flag
   bit 0 is set and the textured one otherwise. */
void func_003CE3E0(s32 shell_index) {
    P_3C8E70 *sky = D_001DA5F0[0];
    if (shell_index < sky->n) {
        Q_3C8E70 *shell = sky->arr[shell_index];
        if (shell->flags & 1) func_003CE5E8(shell);
        else func_003CE440(shell);
    }
}
/* localdecomp:end func_003CE3E0 */
