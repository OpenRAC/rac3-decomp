#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/tfrag_build_texture_dma.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void mat4_identity();
extern void tfrag_build_distance_blend_table(void);
extern void tfrag_draw(void);
extern void patch_tfrag_gifs(void);
extern void mat4_identity(f32 *);
extern void tfrag_draw();
extern void patch_tfrag_gifs();
/* --- end of declarations from other files --- */

extern f32 tfrag_lod_distances[];
extern s32 tfrag_lod_distances_fixed[];
extern f32 D_00225B30[];
extern f32 tfrag_lod_blend_coefficients[];
extern void zero_qwords();
/* localdecomp:start func_003CF1B0 */
/* Derives the terrain renderer's constants from three distances in `tfrag_lod_distances`: stores them in
   1/1024 fixed point in `tfrag_lod_distances_fixed` and fills the 16 floats at `tfrag_lod_blend_coefficients` with blend coefficients
   between them. Probably the level-of-detail transition distances. */
void tfrag_build_distance_blend_table(void) {
    f32 *distances = tfrag_lod_distances;
    f32 distance_scale = D_00225B30[0];
    f32 near_distance, near_ratio, mid_distance, far_distance, near_mid_reciprocal, mid_far_reciprocal;
    mid_distance = distances[1] * distance_scale;
    near_distance = distances[0] * distance_scale;
    near_mid_reciprocal = 1.0f / (near_distance - mid_distance);
    near_ratio = near_distance * near_mid_reciprocal;
    tfrag_lod_distances_fixed[0] = (s32)(distances[0] * 1024.0f);
    tfrag_lod_distances_fixed[1] = (s32)(distances[1] * 1024.0f);
    far_distance = distances[2] * distance_scale;
    tfrag_lod_distances_fixed[2] = (s32)(distances[2] * 1024.0f);
    mid_far_reciprocal = 1.0f / (mid_distance - far_distance);
    zero_qwords(tfrag_lod_blend_coefficients, 0x40);
    tfrag_lod_blend_coefficients[13] = mid_distance * mid_far_reciprocal;
    tfrag_lod_blend_coefficients[3] = near_distance;
    tfrag_lod_blend_coefficients[9] = near_ratio;
    tfrag_lod_blend_coefficients[0] = near_mid_reciprocal * 0.5f;
    tfrag_lod_blend_coefficients[1] = -near_mid_reciprocal;
    tfrag_lod_blend_coefficients[8] = mid_distance * near_mid_reciprocal * -0.5f;
    tfrag_lod_blend_coefficients[4] = mid_far_reciprocal * 0.5f;
    tfrag_lod_blend_coefficients[7] = mid_distance;
    tfrag_lod_blend_coefficients[5] = -mid_far_reciprocal;
    tfrag_lod_blend_coefficients[12] = far_distance * mid_far_reciprocal * -0.5f;
}
/* localdecomp:end func_003CF1B0 */

/* localdecomp:start func_003CF2F8 */
extern u32 *packet_write_ptr;
extern u32 *tfrag_upload_dma_slot;
extern s32 tfrag_max_upload_size;
extern s32 vram_alloc_ptr;
extern void compute_tfrag_texture_usage(void);
extern s32 build_tfrag_texture_dma(s32);
extern void packet_add_texflush_tex0(void);
/* Appends the terrain's texture uploads at the end of the DMA list and links them with DMA NEXT
   tags, so that they run from the slot reserved at `tfrag_upload_dma_slot`, ahead of the terrain geometry.
   Keeps the largest upload size seen in `tfrag_max_upload_size`. */
void tfrag_upload_textures(void) {
    u32 *end_slot = packet_write_ptr;
    s32 upload_size;
    packet_write_ptr += 4;
    tfrag_upload_dma_slot[0] = 0x20000000;
    tfrag_upload_dma_slot[1] = (u32)packet_write_ptr;
    tfrag_upload_dma_slot[2] = 0;
    tfrag_upload_dma_slot[3] = 0;
    compute_tfrag_texture_usage();
    upload_size = build_tfrag_texture_dma(vram_alloc_ptr);
    packet_add_texflush_tex0();
    if (tfrag_max_upload_size < upload_size) { tfrag_max_upload_size = upload_size; }
    packet_write_ptr[0] = 0x20000000;
    packet_write_ptr[1] = (u32)(tfrag_upload_dma_slot + 4);
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0;
    packet_write_ptr += 4;
    end_slot[0] = 0x20000000;
    end_slot[1] = (u32)packet_write_ptr;
    end_slot[2] = 0;
    end_slot[3] = 0;
}
/* localdecomp:end func_003CF2F8 */

typedef struct {
    u32 word0;
    u8 pad4[0x1F];
    u8 texture_index;
    u8 pad24[0xC];
    u32 word30;
    u8 pad34[0x1C];
} TfragGifPacket;
typedef struct {
    TfragGifPacket *items;
    s32 count;
} TfragGifGroup;
typedef struct {
    s16 first;
    s16 second;
} TfragTexturePair;
extern TfragGifGroup tfrag_gif_groups[];
extern TfragTexturePair D_002FD500[];
/* localdecomp:start func_003CF408 */
/* Patches the texture base pointers in the terrain's GIF packets (the low 14 bits of the words
   at +0 and +0x30) with the addresses in D_002FD500, indexed by each item's texture index. A
   zero address leaves the word unchanged. */
void patch_tfrag_gifs(void) {
    TfragGifGroup *group = tfrag_gif_groups;

    if (group->items != 0) {
        do {
            TfragGifPacket *item = group->items;
            register s32 item_total = group->count;

            if (item_total > 0) {
                register s32 items_left = item_total;
                do {
                    TfragTexturePair *tex_addresses = &D_002FD500[item->texture_index];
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

/* US draft of `tfrag_draw` (rac3-uya-decomp func_003CF340, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: unmapped symbols: func_003CF418. */


/* localdecomp:start func_003CF4A8 */
extern s32 vram_alloc_base;
extern u8 camera_eye_position[];
extern u8 tfrag_visible_list[];
extern void vec_scale(f32 *, void *, f32);
extern void mat4_multiply();
extern void spr_dma_from_start();
extern void flush_cache_syscall(s32);
extern void tfrag_proc();
/* Draws the terrain for this frame: reserves a DMA slot for its texture uploads, sends the
   camera matrix (translated by minus the camera position times 1024) to VU1, runs the terrain
   processing and then builds the texture upload list. */
void tfrag_draw(void) {
    u8 matrix[0x40];
    u32 *dma_cursor = packet_write_ptr;
    s32 texture_memory_start = vram_alloc_base;
    tfrag_upload_dma_slot = dma_cursor;
    dma_cursor += 4;
    vram_alloc_ptr = texture_memory_start;
    packet_write_ptr = dma_cursor;
    mat4_identity(matrix);
    vec_scale((f32 *)(matrix + 0x30), camera_eye_position, -1024.0f);
    *(f32 *)(matrix + 0x3C) = 1.0f;
    mat4_multiply(matrix, camera_eye_position - 0x100, matrix);
    packet_add_vu_unpack(5, (s32)matrix, 4);
    packet_add_vu_unpack(0x14D, (s32)matrix, 4);
    flush_cache_syscall(0);
    tfrag_proc();
    tfrag_upload_textures();
    spr_dma_from_start(tfrag_visible_list, 0x3000, 0x40);
}
/* localdecomp:end func_003CF4A8 */
TEXT_PADDING(2);

ASM_FUNC("asm/boot_elf/handwritten", func_003CF580);
