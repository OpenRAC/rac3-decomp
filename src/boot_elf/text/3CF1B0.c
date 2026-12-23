#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_0038D680();
extern void func_003CF1B0(void);
extern void func_003CF4A8(void);
extern void func_003CF408(void);
extern void func_0038D680(f32 *);
extern void func_003CF4A8();
extern void func_003CF408();
/* --- end of declarations from other files --- */

extern f32 D_001DA670[];
extern s32 D_001DA680[];
extern f32 D_00225B30[];
extern f32 D_00334FB0[];
extern void func_0038CF80();
/* localdecomp:start func_003CF1B0 */
/* Derives the terrain renderer's constants from three distances in D_001DA670: stores them in
   1/1024 fixed point in D_001DA680 and fills the 16 floats at D_00334FB0 with blend coefficients
   between them. Probably the level-of-detail transition distances. */
void func_003CF1B0(void) {
    f32 *distances = D_001DA670;
    f32 distance_scale = D_00225B30[0];
    f32 near_distance, near_ratio, mid_distance, far_distance, near_mid_reciprocal, mid_far_reciprocal;
    mid_distance = distances[1] * distance_scale;
    near_distance = distances[0] * distance_scale;
    near_mid_reciprocal = 1.0f / (near_distance - mid_distance);
    near_ratio = near_distance * near_mid_reciprocal;
    D_001DA680[0] = (s32)(distances[0] * 1024.0f);
    D_001DA680[1] = (s32)(distances[1] * 1024.0f);
    far_distance = distances[2] * distance_scale;
    D_001DA680[2] = (s32)(distances[2] * 1024.0f);
    mid_far_reciprocal = 1.0f / (mid_distance - far_distance);
    func_0038CF80(D_00334FB0, 0x40);
    D_00334FB0[13] = mid_distance * mid_far_reciprocal;
    D_00334FB0[3] = near_distance;
    D_00334FB0[9] = near_ratio;
    D_00334FB0[0] = near_mid_reciprocal * 0.5f;
    D_00334FB0[1] = -near_mid_reciprocal;
    D_00334FB0[8] = mid_distance * near_mid_reciprocal * -0.5f;
    D_00334FB0[4] = mid_far_reciprocal * 0.5f;
    D_00334FB0[7] = mid_distance;
    D_00334FB0[5] = -mid_far_reciprocal;
    D_00334FB0[12] = far_distance * mid_far_reciprocal * -0.5f;
}
/* localdecomp:end func_003CF1B0 */

/* localdecomp:start func_003CF2F8 */
extern u32 *D_001DA050;
extern u32 *D_001DA68C;
extern s32 D_001DA694;
extern s32 D_001D4BB0;
extern void func_003D0188(void);
extern s32 func_003D02F0(s32);
extern void func_003A99D0(void);
/* Appends the terrain's texture uploads at the end of the DMA list and links them with DMA NEXT
   tags, so that they run from the slot reserved at D_001DA68C, ahead of the terrain geometry.
   Keeps the largest upload size seen in D_001DA694. */
void func_003CF2F8(void) {
    u32 *end_slot = D_001DA050;
    s32 upload_size;
    D_001DA050 += 4;
    D_001DA68C[0] = 0x20000000;
    D_001DA68C[1] = (u32)D_001DA050;
    D_001DA68C[2] = 0;
    D_001DA68C[3] = 0;
    func_003D0188();
    upload_size = func_003D02F0(D_001D4BB0);
    func_003A99D0();
    if (D_001DA694 < upload_size) { D_001DA694 = upload_size; }
    D_001DA050[0] = 0x20000000;
    D_001DA050[1] = (u32)(D_001DA68C + 4);
    D_001DA050[2] = 0;
    D_001DA050[3] = 0;
    D_001DA050 += 4;
    end_slot[0] = 0x20000000;
    end_slot[1] = (u32)D_001DA050;
    end_slot[2] = 0;
    end_slot[3] = 0;
}
/* localdecomp:end func_003CF2F8 */

typedef struct {
    u32 word0;
    u8 pad4[0x1F];
    u8 index23;
    u8 pad24[0xC];
    u32 word30;
    u8 pad34[0x1C];
} Item_003C9AE0;
typedef struct {
    Item_003C9AE0 *items;
    s32 count;
} Group_003C9AE0;
typedef struct {
    s16 first;
    s16 second;
} Pair_003C9AE0;
extern Group_003C9AE0 D_002FD800[];
extern Pair_003C9AE0 D_002FD500[];
/* localdecomp:start func_003CF408 */
/* Patches the texture base pointers in the terrain's GIF packets (the low 14 bits of the words
   at +0 and +0x30) with the addresses in D_002FD500, indexed by each item's texture index. A
   zero address leaves the word unchanged. */
void func_003CF408(void) {
    Group_003C9AE0 *group = D_002FD800;

    if (group->items != 0) {
        do {
            Item_003C9AE0 *item = group->items;
            register s32 item_total = group->count;

            if (item_total > 0) {
                register s32 items_left = item_total;
                do {
                    Pair_003C9AE0 *tex_addresses = &D_002FD500[item->index23];
                    s16 tex_address = tex_addresses->first;

                    if (tex_address != 0) {
                        item->word0 = (item->word0 & 0xFFFFC000) | tex_address;
                    }

                    tex_address = tex_addresses->second;
                    items_left--;
                    if (tex_address != 0) {
                        item->word30 = (item->word30 & 0xFFFFC000) | tex_address;
                    }
                    item++;
                } while (items_left != 0);
            }
            group++;
        } while (group->items != 0);
    }
}
/* localdecomp:end func_003CF408 */

/* US draft of func_003CF4A8 (rac3-uya-decomp func_003CF340, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: unmapped symbols: func_003CF418. */


/* localdecomp:start func_003CF4A8 */
extern s32 D_001D4BB4;
extern u8 D_00222400[];
extern u8 D_002FDC00[];
extern void func_0038D200(f32 *, void *, f32);
extern void func_0038DA20();
extern void func_0038D160();
extern void func_11F0A0(s32);
extern void func_003CF580();
/* Draws the terrain for this frame: reserves a DMA slot for its texture uploads, sends the
   camera matrix (translated by minus the camera position times 1024) to VU1, runs the terrain
   processing and then builds the texture upload list. */
void func_003CF4A8(void) {
    u8 matrix[0x40];
    u32 *dma_cursor = D_001DA050;
    s32 texture_memory_start = D_001D4BB4;
    D_001DA68C = dma_cursor;
    dma_cursor += 4;
    D_001D4BB0 = texture_memory_start;
    D_001DA050 = dma_cursor;
    func_0038D680(matrix);
    func_0038D200((f32 *)(matrix + 0x30), D_00222400, -1024.0f);
    *(f32 *)(matrix + 0x3C) = 1.0f;
    func_0038DA20(matrix, D_00222400 - 0x100, matrix);
    func_003A9748(5, (s32)matrix, 4);
    func_003A9748(0x14D, (s32)matrix, 4);
    func_11F0A0(0);
    func_003CF580();
    func_003CF2F8();
    func_0038D160(D_002FDC00, 0x3000, 0x40);
}
/* localdecomp:end func_003CF4A8 */
TEXT_PADDING(2);

ASM_FUNC("asm/boot_elf/handwritten", func_003CF580);
