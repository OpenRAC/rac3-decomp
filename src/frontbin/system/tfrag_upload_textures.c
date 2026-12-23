#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_0038D2A0();
extern void func_003CEDF8(void);
extern void func_003CF0F0(void);
extern void func_003CF050(void);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_0038D2A0(void *);
extern void func_003CF0F0();
extern void func_003CF050();
/* --- end of declarations from other files --- */

extern f32 D_001DA670[];
extern s32 D_001DA680[];
extern f32 D_00225B30[];
extern f32 D_00334FB0[];
extern void func_0038CBA0();
/* localdecomp:start func_003CEDF8 */
/* log: the US draft as it stands: only retail's nops before the two div.s differ (2 and 2),
   PAL and NTSC-U alike; try_in_context: the file compiles with this block. DIVS (core: no divscheck). */
/* US draft of func_003CEDF8 (rac3-uya-decomp func_003C9888, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` (a single-function override). */

extern f32 D_001DA670[];
extern s32 D_001DA680[];
extern f32 D_00225B30[];
extern f32 D_00334FB0[];
extern void func_0038CBA0();
/* Takes the three distances in D_001DA670, scaled by D_00225B30, and builds the 4x4 table of
   blend coefficients at D_00334FB0 for the ranges between them; also stores the distances times
   1024. Probably level-of-detail distances. */
void func_003CEDF8(void) {
    f32 *distances = D_001DA670;
    f32 scale = D_00225B30[0];
    f32 near_dist, near_ratio, mid_dist, far_dist, near_inv, far_inv;
    mid_dist = distances[1] * scale;
    near_dist = distances[0] * scale;
    near_inv = 1.0f / (near_dist - mid_dist);
    near_ratio = near_dist * near_inv;
    D_001DA680[0] = (s32)(distances[0] * 1024.0f);
    D_001DA680[1] = (s32)(distances[1] * 1024.0f);
    far_dist = distances[2] * scale;
    D_001DA680[2] = (s32)(distances[2] * 1024.0f);
    far_inv = 1.0f / (mid_dist - far_dist);
    func_0038CBA0(D_00334FB0, 0x40);
    D_00334FB0[13] = mid_dist * far_inv;
    D_00334FB0[3] = near_dist;
    D_00334FB0[9] = near_ratio;
    D_00334FB0[0] = near_inv * 0.5f;
    D_00334FB0[1] = -near_inv;
    D_00334FB0[8] = mid_dist * near_inv * -0.5f;
    D_00334FB0[4] = far_inv * 0.5f;
    D_00334FB0[7] = mid_dist;
    D_00334FB0[5] = -far_inv;
    D_00334FB0[12] = far_dist * far_inv * -0.5f;
}
/* localdecomp:end func_003CEDF8 */

extern u32 *D_001DA050;
extern u32 *D_001DA68C;
extern s32 D_001DA694;
extern s32 D_001D4BB0;
extern void func_003CFDD0(void);
extern s32 func_003CFF38(s32);
extern void func_003A9618(void);
/* localdecomp:start func_003CEF40 */
extern u32 *D_001DA050_f;
extern u32 *D_001DA68C_f;
extern s32 D_001DA694_f;
extern s32 D_001D4BB0_f;
extern void func_003CFDD0_f(void);
extern s32 func_003CFF38_f(s32);
extern void func_003A9618_f(void);
/* Computes which terrain textures are needed, builds their upload chain and splices it in ahead
   of the drawing already written; D_001DA694 keeps the largest size seen. */
void func_003CEF40(void) {
    u32 *skip_tag = D_001DA050_f;
    s32 upload_size;
    D_001DA050_f += 4;
    D_001DA68C_f[0] = 0x20000000;
    D_001DA68C_f[1] = (u32)D_001DA050_f;
    D_001DA68C_f[2] = 0;
    D_001DA68C_f[3] = 0;
    func_003CFDD0_f();
    upload_size = func_003CFF38_f(D_001D4BB0_f);
    func_003A9618_f();
    if (D_001DA694_f < upload_size) { D_001DA694_f = upload_size; }
    D_001DA050_f[0] = 0x20000000;
    D_001DA050_f[1] = (u32)(D_001DA68C_f + 4);
    D_001DA050_f[2] = 0;
    D_001DA050_f[3] = 0;
    D_001DA050_f += 4;
    skip_tag[0] = 0x20000000;
    skip_tag[1] = (u32)D_001DA050_f;
    skip_tag[2] = 0;
    skip_tag[3] = 0;
}
/* localdecomp:end func_003CEF40 */

/* localdecomp:start func_003CF050 */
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

/* Writes the current texture addresses (low 14 bits) into the two GIF register words of every
   terrain packet, from the table D_002FD500; zero entries are left alone. */
void func_003CF050(void) {
    Group_003C9AE0 *group = D_002FD800;

    if (group->items != 0) {
        do {
            Item_003C9AE0 *packet = group->items;
            register s32 loaded_count = group->count;

            if (loaded_count > 0) {
                register s32 count = loaded_count;
                do {
                    Pair_003C9AE0 *addresses = &D_002FD500[packet->index23];
                    s16 address = addresses->first;

                    if (address != 0) {
                        packet->word0 = (packet->word0 & 0xFFFFC000) | address;
                    }

                    address = addresses->second;
                    count--;
                    if (address != 0) {
                        packet->word30 = (packet->word30 & 0xFFFFC000) | address;
                    }
                    packet++;
                } while (count != 0);
            }
            group++;
        } while (group->items != 0);
    }
}
/* localdecomp:end func_003CF050 */

extern s32 D_001D4BB4;
extern u8 D_00222400[];
extern u8 D_002FDC00[];
extern void func_0038CE20(f32 *, void *, f32);
extern void func_0038D640();
extern void func_0038CD80();
extern void func_11F0A0(s32);
/* localdecomp:start func_003CF0F0 */
/* US draft of func_003CF0F0 (rac3-uya-decomp func_003CF340, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: unmapped symbols: func_003CF418. */


extern s32 D_001D4BB4_003CF0F0;
extern u8 D_00222400_003CF0F0[];
extern u8 D_002FDC00_003CF0F0[];
extern void func_0038CE20_003CF0F0(f32 *, void *, f32);
extern void func_0038D640_003CF0F0();
extern void func_0038CD80_003CF0F0();
extern void func_11F0A0_003CF0F0(s32);
extern void func_003CF1C8_003CF0F0();
/* Draws the terrain (tfrags): builds the camera matrix, sends it to VU1, runs the terrain
   processor and then the texture uploads. */
void func_003CF0F0(void) {
    u8 camera_matrix[0x40];
    u32 *dma_ptr = D_001DA050;
    s32 t = D_001D4BB4_003CF0F0;
    D_001DA68C = dma_ptr;
    dma_ptr += 4;
    D_001D4BB0 = t;
    D_001DA050 = dma_ptr;
    func_0038D2A0(camera_matrix);
    func_0038CE20_003CF0F0((f32 *)(camera_matrix + 0x30), D_00222400_003CF0F0, -1024.0f);
    *(f32 *)(camera_matrix + 0x3C) = 1.0f;
    func_0038D640_003CF0F0(camera_matrix, D_00222400_003CF0F0 - 0x100, camera_matrix);
    func_003A9390(5, (s32)camera_matrix, 4);
    func_003A9390(0x14D, (s32)camera_matrix, 4);
    func_11F0A0_003CF0F0(0);
    func_003CF1C8_003CF0F0();
    func_003CEF40();
    func_0038CD80_003CF0F0(D_002FDC00_003CF0F0, 0x3000, 0x40);
}
/* localdecomp:end func_003CF0F0 */
TEXT_PADDING(2);

ASM_FUNC("asm/handwritten", func_003CF1C8);
