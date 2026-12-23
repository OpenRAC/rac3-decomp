#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003DF2E0(void);
extern void func_003DF1D8(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003DF0D0 */
extern u32 *D_001DA050;
extern u32 *D_001DA760_003DF0D0;
extern s32 D_001DA764;
extern s32 D_001D4BB0;
extern s32 func_003E0C20(s32);
extern void func_003A99D0(void);
/* Appends the shrub texture uploads at the end of the DMA list and links them with DMA NEXT tags
   so that they run from the slot reserved at D_001DA760. Keeps the largest upload size seen in
   D_001DA764. */
void func_003DF0D0(void) {
    u32 *end_slot = D_001DA050;
    s32 upload_size;
    D_001DA050 += 4;
    D_001DA760_003DF0D0[0] = 0x20000000;
    D_001DA760_003DF0D0[1] = (u32)D_001DA050;
    D_001DA760_003DF0D0[2] = 0;
    D_001DA760_003DF0D0[3] = 0;
    upload_size = func_003E0C20(D_001D4BB0);
    func_003A99D0();
    if (D_001DA764 < upload_size) { D_001DA764 = upload_size; }
    D_001DA050[0] = 0x20000000;
    D_001DA050[1] = (u32)(D_001DA760_003DF0D0 + 4);
    D_001DA050[2] = 0;
    D_001DA050[3] = 0;
    D_001DA050 += 4;
    end_slot[0] = 0x20000000;
    end_slot[1] = (u32)D_001DA050;
    end_slot[2] = 0;
    end_slot[3] = 0;
}
/* localdecomp:end func_003DF0D0 */

typedef struct { s16 h0; s16 h2; } S_98T;
extern s32 D_003063C0_003DF1D8[];
extern u8 *D_003059C0_003DF1D8[];
extern S_98T D_00305EC0_003DF1D8[];
/* localdecomp:start func_003DF1D8 */
/* Patches the texture base pointers in the shrub GIF packets (the words at +0x30 and +0x20) of
   every shrub class in the list at D_003063C0 with the addresses in D_00305EC0. */
void func_003DF1D8(void) {
    s32 *class_id = D_003063C0_003DF1D8;
    u8 *shrub_class;
    u8 *mesh_header;
    u8 *mesh;
    u8 *packet; u8 *mesh_table;
    s32 j, k, off;
    S_98T *tex_addresses;
    while (*class_id >= 0) {
        shrub_class = D_003059C0_003DF1D8[*class_id];
        j = 0;
        if (*(s16 *)(shrub_class + 0x28) > 0) {
            mesh_table = shrub_class + 0x40;
            do {
                off = j * 8;
                mesh_header = *(u8 **)(mesh_table + off);
                mesh = mesh_header + 0x10;
                packet = mesh + *(s32 *)(mesh + 4) * 16 + 0x10;
                for (k = 0; k < *(s32 *)mesh; k++, packet += 0x40) {
                    tex_addresses = &D_00305EC0_003DF1D8[packet[0x13]];
                    if (tex_addresses->h0 != 0) *(u32 *)(packet + 0x30) = (*(u32 *)(packet + 0x30) & 0xFFFFC000) | tex_addresses->h0;
                    if (tex_addresses->h2 != 0) *(u32 *)(packet + 0x20) = (*(u32 *)(packet + 0x20) & 0xFFFFC000) | tex_addresses->h2;
                }
                j++;
            } while (j < *(s16 *)(shrub_class + 0x28));
        }
        class_id++;
    }
}
/* localdecomp:end func_003DF1D8 */

/* localdecomp:start func_003DF2E0 */
extern s32 D_001D4BB0;
extern s32 D_001D4BB4;
void func_0038D160(s32 *, s32, s32);
void func_003DF348();
void func_11F0A0(s32);
extern s32 D_001DA050_003DF2E0;
extern s32 D_001DA760;
extern u8 D_003064C0[];

/* Draws the shrubs for this frame: reserves a DMA slot for their texture uploads, resets the
   texture memory cursor, runs the shrub processing and builds the upload list. */
void func_003DF2E0(void) {
    s32 dma_cursor = D_001DA050_003DF2E0;
    D_001DA760 = dma_cursor;
    dma_cursor += 0x10;
    D_001D4BB0 = D_001D4BB4;
    D_001DA050_003DF2E0 = dma_cursor;
    func_11F0A0(0);
    func_003DF348();
    func_0038D160(D_003064C0, 0x3200, 0x40);
    func_003DF0D0();
}
/* localdecomp:end func_003DF2E0 */
