#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/tfrag_upload_textures.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void mat4_identity();
extern void tfrag_build_distance_blend_table(void);
extern void tfrag_draw(void);
extern void patch_tfrag_gifs(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void mat4_identity(void *);
extern void tfrag_draw();
extern void patch_tfrag_gifs();
/* --- end of declarations from other files --- */

extern f32 tex_packet_scale_multiples[];
extern s32 tfrag_distances_fixed[];
extern f32 tfrag_distance_scale[];
extern f32 tfrag_distance_blend_table[];
extern void zero_qwords();
/* localdecomp:start func_003CEDF8 */
/* log: the US draft as it stands: only retail's nops before the two div.s differ (2 and 2),
   PAL and NTSC-U alike; try_in_context: the file compiles with this block. DIVS (core: no divscheck). */
/* US draft of `tfrag_build_distance_blend_table` (rac3-uya-decomp func_003C9888, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` (a single-function override). */

extern f32 tex_packet_scale_multiples[];
extern s32 tfrag_distances_fixed[];
extern f32 tfrag_distance_scale[];
extern f32 tfrag_distance_blend_table[];
extern void zero_qwords();
/* Takes the three distances in `tex_packet_scale_multiples`, scaled by `tfrag_distance_scale`, and builds the 4x4 table of
   blend coefficients at `tfrag_distance_blend_table` for the ranges between them; also stores the distances times
   1024. Probably level-of-detail distances. */
void tfrag_build_distance_blend_table(void) {
    f32 *distances = tex_packet_scale_multiples;
    f32 scale = tfrag_distance_scale[0];
    f32 near_dist, near_ratio, mid_dist, far_dist, near_inv, far_inv;
    mid_dist = distances[1] * scale;
    near_dist = distances[0] * scale;
    near_inv = 1.0f / (near_dist - mid_dist);
    near_ratio = near_dist * near_inv;
    tfrag_distances_fixed[0] = (s32)(distances[0] * 1024.0f);
    tfrag_distances_fixed[1] = (s32)(distances[1] * 1024.0f);
    far_dist = distances[2] * scale;
    tfrag_distances_fixed[2] = (s32)(distances[2] * 1024.0f);
    far_inv = 1.0f / (mid_dist - far_dist);
    zero_qwords(tfrag_distance_blend_table, 0x40);
    tfrag_distance_blend_table[13] = mid_dist * far_inv;
    tfrag_distance_blend_table[3] = near_dist;
    tfrag_distance_blend_table[9] = near_ratio;
    tfrag_distance_blend_table[0] = near_inv * 0.5f;
    tfrag_distance_blend_table[1] = -near_inv;
    tfrag_distance_blend_table[8] = mid_dist * near_inv * -0.5f;
    tfrag_distance_blend_table[4] = far_inv * 0.5f;
    tfrag_distance_blend_table[7] = mid_dist;
    tfrag_distance_blend_table[5] = -far_inv;
    tfrag_distance_blend_table[12] = far_dist * far_inv * -0.5f;
}
/* localdecomp:end func_003CEDF8 */

extern u32 *front_dma_cursor;
extern u32 *tfrag_texture_chain_slot;
extern s32 tfrag_texture_size_peak;
extern s32 front_vram_next_free;
extern void compute_tfrag_texture_usage(void);
extern s32 build_tfrag_texture_dma(s32);
extern void packet_add_texflush_tex0(void);
/* localdecomp:start func_003CEF40 */
extern u32 *front_dma_cursor_f;
extern u32 *tfrag_texture_chain_slot_f;
extern s32 tfrag_texture_size_peak_f;
extern s32 front_vram_next_free_f;
extern void compute_tfrag_texture_usage_f(void);
extern s32 build_tfrag_texture_dma_f(s32);
extern void packet_add_texflush_tex0_f(void);
/* Computes which terrain textures are needed, builds their upload chain and splices it in ahead
   of the drawing already written; `tfrag_texture_size_peak` keeps the largest size seen. */
void tfrag_upload_textures(void) {
    u32 *skip_tag = front_dma_cursor_f;
    s32 upload_size;
    front_dma_cursor_f += 4;
    tfrag_texture_chain_slot_f[0] = 0x20000000;
    tfrag_texture_chain_slot_f[1] = (u32)front_dma_cursor_f;
    tfrag_texture_chain_slot_f[2] = 0;
    tfrag_texture_chain_slot_f[3] = 0;
    compute_tfrag_texture_usage_f();
    upload_size = build_tfrag_texture_dma_f(front_vram_next_free_f);
    packet_add_texflush_tex0_f();
    if (tfrag_texture_size_peak_f < upload_size) { tfrag_texture_size_peak_f = upload_size; }
    front_dma_cursor_f[0] = 0x20000000;
    front_dma_cursor_f[1] = (u32)(tfrag_texture_chain_slot_f + 4);
    front_dma_cursor_f[2] = 0;
    front_dma_cursor_f[3] = 0;
    front_dma_cursor_f += 4;
    skip_tag[0] = 0x20000000;
    skip_tag[1] = (u32)front_dma_cursor_f;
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
} TfragGifPacket;

typedef struct {
    TfragGifPacket *items;
    s32 count;
} TfragGifGroup;

typedef struct {
    s16 first;
    s16 second;
} TfragTexturePair;

extern TfragGifGroup tfrag_patch_groups[];
extern TfragTexturePair D_002FD500[];

/* Writes the current texture addresses (low 14 bits) into the two GIF register words of every
   terrain packet, from the table D_002FD500; zero entries are left alone. */
void patch_tfrag_gifs(void) {
    TfragGifGroup *group = tfrag_patch_groups;

    if (group->items != 0) {
        do {
            TfragGifPacket *packet = group->items;
            register s32 loaded_count = group->count;

            if (loaded_count > 0) {
                register s32 count = loaded_count;
                do {
                    TfragTexturePair *addresses = &D_002FD500[packet->index23];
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

extern s32 front_vram_free_start;
extern u8 front_published_camera[];
extern u8 tfrag_work_buffer[];
extern void vec_scale(f32 *, void *, f32);
extern void mat4_multiply();
extern void spr_dma_from_start();
extern void flush_cache_syscall(s32);
/* localdecomp:start func_003CF0F0 */
/* US draft of `tfrag_draw` (rac3-uya-decomp func_003CF340, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: unmapped symbols: func_003CF418. */


extern s32 front_vram_free_start_003CF0F0;
extern u8 front_published_camera_003CF0F0[];
extern u8 tfrag_work_buffer_003CF0F0[];
extern void vec_scale_003CF0F0(f32 *, void *, f32);
extern void mat4_multiply_003CF0F0();
extern void spr_dma_from_start_003CF0F0();
extern void flush_cache_syscall_003CF0F0(s32);
extern void tfrag_proc_003CF0F0();
/* Draws the terrain (tfrags): builds the camera matrix, sends it to VU1, runs the terrain
   processor and then the texture uploads. */
void tfrag_draw(void) {
    u8 view_matrix[0x40];
    u32 *dma_ptr = front_dma_cursor;
    s32 t = front_vram_free_start_003CF0F0;
    tfrag_texture_chain_slot = dma_ptr;
    dma_ptr += 4;
    front_vram_next_free = t;
    front_dma_cursor = dma_ptr;
    mat4_identity(view_matrix);
    vec_scale_003CF0F0((f32 *)(view_matrix + 0x30), front_published_camera_003CF0F0, -1024.0f);
    *(f32 *)(view_matrix + 0x3C) = 1.0f;
    mat4_multiply_003CF0F0(view_matrix, front_published_camera_003CF0F0 - 0x100, view_matrix);
    packet_add_vu_unpack(5, (s32)view_matrix, 4);
    packet_add_vu_unpack(0x14D, (s32)view_matrix, 4);
    flush_cache_syscall_003CF0F0(0);
    tfrag_proc_003CF0F0();
    tfrag_upload_textures();
    spr_dma_from_start_003CF0F0(tfrag_work_buffer_003CF0F0, 0x3000, 0x40);
}
/* localdecomp:end func_003CF0F0 */
TEXT_PADDING(2);

ASM_FUNC("asm/handwritten", func_003CF1C8);
