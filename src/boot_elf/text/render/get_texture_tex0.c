#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/get_texture_tex0.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/render_types.h"
#include "structs/cutscene.h"
#include "structs/network_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void fill_screen_rgba(s32, s32, s32, s32);
extern long fx_tex0(s32);
extern void packet_add_texflush_tex0();
extern void front_early_draw_callbacks_run(void);
extern void front_pre_moby_draw_callbacks_run(void);
extern void front_draw_callbacks_run(void);
extern void front_flat_decals_draw(void);
extern void front_draw_callbacks2_run(void);
extern void front_frame_draw_callbacks_run(void);
extern void update_letterbox(void);
extern void draw_banded_overlay(void);
extern void draw_subtitles(void);
/* --- end of declarations from other files --- */

extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);

extern f32 fast_cos(f32);
void copy_qwords(void *, void *, s32);
s32 func_00381C88(void *, s32, s32, s32);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern void copy_qwords();
extern s32 screen_center_x_00385400, screen_center_y_00385400, screen_offset_x_00385400, screen_offset_y_00385400;
extern f32 reticle_size_scale, reticle_size_max, reticle_size_min, reticle_fade_speed, reticle_outer_ring_angle, reticle_spin_speed, reticle_gauge_ref_health, reticle_gauge_arc_scale;
extern s32 reticle_ring_colours, reticle_ring_faded_colours;
extern s32 reticle_gauge_texture, reticle_gauge_outer_colour_0, reticle_gauge_outer_colour_1, reticle_gauge_outer_colour_2, reticle_gauge_outer_colour_3, reticle_gauge_inner_scale, reticle_gauge_outer_scale, reticle_gauge_back_colour, reticle_gauge_fill_colour;
extern s32 screen_offset_x_00385A98, screen_offset_y_00385A98;
extern s32 screen_width_00386108, screen_height_00386108, screen_offset_x_00386108, screen_offset_y_00386108;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern u8 underwater_fog_red, underwater_fog_green, underwater_fog_blue, fog_color_r, fog_color_g, fog_color_b;
extern f32 underwater_fog_near_distance, underwater_fog_far_distance, underwater_fog_near_intensity, underwater_fog_far_intensity, fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 D_001DA5D0, D_001D9C58;
extern struct OcclusionDirectionTableAlt *occlusion_octant_table, *occlusion_direction_table, *occlusion_direction_table_alt;
extern s32 screen_width_00387648, screen_height_00387648, screen_center_x_00387648, screen_center_y_00387648;
extern s32 screen_offset_x_00387648, screen_offset_y_00387648, gs_window_right_00387648, gs_window_bottom_00387648;
extern s32 moby_draw_callback_count[], draw_callback_early_count[], draw_callback_middle_count[], moby_effect_callback_count[], draw_callbacks_late_count[], flat_decal_count[], letterbox_active[], letterbox_height[];
extern s32 visibility_fallback_mode[], D_001D99D4[], D_001D99D8[], surface_height_hook_active[];
extern u8 banded_overlay_enabled, D_001D58C0, queued_screen_fill;
extern u32 *packet_write_ptr_g;
extern void copy_memory_aligned();
extern void packet_set_gs_register(s32, unsigned long);
extern void gfx_put_draw_env(void);
extern s32 vram_top_reserved;
extern s32 display_is_50hz[];
extern void queue_clear_packet(s32);
extern void packet_wait_flags(s32);
extern s32 texture_upload_count;
extern unsigned long screen_copy_tex0_256, screen_copy_tex0_64;
extern s32 indexed_frame_clut_block;

/* localdecomp:start func_00389978 */
extern struct TextureCacheEntries texture_cache_entries[];
extern struct TextureUploadQueue texture_upload_queue[];
extern s32 gs_buffer_addresses[];
extern s32 vram_alloc_ptr;
extern s32 texture_data_base;
__asm__(".extern D_001D58E0, 8");
__asm__(".extern D_001D58E8, 8");
__asm__(".extern D_001D58F0, 4");
extern unsigned long screen_copy_tex0_256;
extern unsigned long screen_copy_tex0_64;
/* the packet pointer, reloaded after every store */
extern u32 *packet_write_ptr_00389978[1];
#ifdef VERSION_KR
/* The fixed words of a packet that sends one texture or palette to video memory. */
extern vu0_q texture_upload_packet_0, texture_upload_packet_1, texture_upload_packet_2, texture_upload_packet_3, texture_upload_packet_4;
/* Copy the packet's fixed words to the cursor and move the cursor past it. */
#define TEXTURE_UPLOAD_PACKET() \
    ((vu0_q *)packet_write_ptr_00389978[0])[0] = texture_upload_packet_0; \
    ((vu0_q *)packet_write_ptr_00389978[0])[1] = texture_upload_packet_1; \
    ((vu0_q *)packet_write_ptr_00389978[0])[2] = texture_upload_packet_2; \
    ((vu0_q *)packet_write_ptr_00389978[0])[3] = texture_upload_packet_3; \
    qzero(&((vu0_q *)packet_write_ptr_00389978[0])[4]); \
    ((vu0_q *)packet_write_ptr_00389978[0])[5] = texture_upload_packet_4; \
    qzero(&((vu0_q *)packet_write_ptr_00389978[0])[6]); \
    packet_write_ptr_00389978[0] += 0x1C
#endif
extern u8 screen_copy_256_packet[];
extern u8 screen_copy_64_packet[];
/* Returns the GS TEX0 value for texture texture_id, allocating video memory and queuing the
   pixel and palette upload on first use. Negative ids are screen buffers: -5 to -8 sample the
   frame or depth buffers directly, while -1/-2 (256x256) and -3/-4 (64x64) are reduced copies of
   the screen that are rendered once and then cached. */
long fx_tex0(s32 texture_id) {
    if (texture_id < 0) {
        if (texture_id == -5) {
            return ((unsigned long)(gs_buffer_addresses[2] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0x30) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (texture_id == -8) {
            return ((unsigned long)(gs_buffer_addresses[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0x1B) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(indexed_frame_clut_block) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(1) << 61));
        } else if (texture_id == -7) {
            return ((unsigned long)(gs_buffer_addresses[0] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (texture_id == -6) {
            return ((unsigned long)(gs_buffer_addresses[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (texture_id == -2 || texture_id == -1) {
            s32 buffer_addr;
            unsigned long value;
            if (screen_copy_tex0_256 != 0) return screen_copy_tex0_256;
            buffer_addr = (vram_alloc_ptr + 0x1FFF) & ~0x1FFF;
            vram_alloc_ptr = buffer_addr + 0x20000;
            packet_write_ptr_00389978[0][0] = 0x10000003;
            packet_write_ptr_00389978[0][1] = 0;
            packet_write_ptr_00389978[0][2] = 0;
            packet_write_ptr_00389978[0][3] = 0x50000003;
            packet_write_ptr_00389978[0][4] = 0x8001;
            packet_write_ptr_00389978[0][5] = 0x20000000;
            packet_write_ptr_00389978[0][6] = 0xEE;
            packet_write_ptr_00389978[0][7] = 0;
            *(unsigned long *)&packet_write_ptr_00389978[0][8] = (long)(buffer_addr >> 13) | 0x2040000;
            packet_write_ptr_00389978[0][10] = 0x4D;
            packet_write_ptr_00389978[0][11] = 0;
            *(unsigned long *)&packet_write_ptr_00389978[0][12] = ((unsigned long)(gs_buffer_addresses[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            packet_write_ptr_00389978[0][14] = 7;
            packet_write_ptr_00389978[0][15] = 0;
            packet_write_ptr_00389978[0][16] = 0x3000002F;
            packet_write_ptr_00389978[0][17] = (u32)screen_copy_256_packet;
            packet_write_ptr_00389978[0][18] = 0;
            packet_write_ptr_00389978[0][19] = 0x5000002F;
            value = ((unsigned long)(buffer_addr >> 8) | ((unsigned long)(4) << 14) | ((unsigned long)(2) << 20) | ((unsigned long)(8) << 26) |
                ((unsigned long)(8) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            screen_copy_tex0_256 = value;
            packet_write_ptr_00389978[0] += 0x14;
            return value;
        } else if (texture_id == -4 || texture_id == -3) {
            s32 buffer_addr;
            unsigned long value;
            if (screen_copy_tex0_64 != 0) return screen_copy_tex0_64;
            buffer_addr = (vram_alloc_ptr + 0x1FFF) & ~0x1FFF;
            vram_alloc_ptr = buffer_addr + 0x2000;
            packet_write_ptr_00389978[0][0] = 0x10000003;
            packet_write_ptr_00389978[0][1] = 0;
            packet_write_ptr_00389978[0][2] = 0;
            packet_write_ptr_00389978[0][3] = 0x50000003;
            packet_write_ptr_00389978[0][4] = 0x8002;
            packet_write_ptr_00389978[0][5] = 0x10000000;
            packet_write_ptr_00389978[0][6] = 0xEE;
            packet_write_ptr_00389978[0][7] = 0;
            *(unsigned long *)&packet_write_ptr_00389978[0][8] = (long)(buffer_addr >> 13) | 0x2010000;
            packet_write_ptr_00389978[0][10] = 0x4D;
            packet_write_ptr_00389978[0][11] = 0;
            *(unsigned long *)&packet_write_ptr_00389978[0][12] = ((unsigned long)(gs_buffer_addresses[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            packet_write_ptr_00389978[0][14] = 7;
            packet_write_ptr_00389978[0][15] = 0;
            packet_write_ptr_00389978[0][16] = 0x3000002F;
            packet_write_ptr_00389978[0][17] = (u32)screen_copy_64_packet;
            packet_write_ptr_00389978[0][18] = 0;
            packet_write_ptr_00389978[0][19] = 0x5000002F;
            value = ((unsigned long)(buffer_addr >> 8) | ((unsigned long)(1) << 14) | ((unsigned long)(2) << 20) | ((unsigned long)(6) << 26) |
                ((unsigned long)(6) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            screen_copy_tex0_64 = value;
            packet_write_ptr_00389978[0] += 0x14;
            return value;
        }
    } else {
        struct TextureCacheEntries *entry = &texture_cache_entries[texture_id];
        if (entry->tex0 == 0) {
            s32 vram_addr = vram_alloc_ptr;
            s32 buffer_width_log2;
            s32 palette_block, pixel_block, upload_count;
            unsigned long value;
#ifdef VERSION_KR
            s32 size, buffer_width;
            unsigned long format = (u16)entry->psm;
            buffer_width_log2 = entry->width_log2;
            buffer_width_log2 -= 6;
            buffer_width = buffer_width_log2;
            if (buffer_width < 0) buffer_width = 0;
            buffer_width = 1 << buffer_width;
            palette_block = vram_addr >> 8;
            vram_addr += 0x400;
            pixel_block = vram_addr >> 8;
            size = 1 << (entry->width_log2 + entry->height_log2);
            /* Korea also has textures of format 0x14, with two four-bit indices per byte. */
            if (entry->psm == 0x14) size >>= 1;
            value = ((unsigned long)(pixel_block) | ((unsigned long)(buffer_width) << 14) | ((long)(format << 48) >> 28) | ((unsigned long)(entry->width_log2) << 26) |
                ((unsigned long)(entry->height_log2) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(palette_block) << 37) | ((unsigned long)(4) << 61));
            vram_alloc_ptr = vram_addr + size;
#else
            buffer_width_log2 = entry->width_log2;
            buffer_width_log2 -= 6;
            if (buffer_width_log2 < 0) buffer_width_log2 = 0;
            palette_block = vram_addr >> 8;
            vram_addr += 0x400;
            pixel_block = vram_addr >> 8;
            value = ((unsigned long)(pixel_block) | ((unsigned long)(1 << buffer_width_log2) << 14) | ((unsigned long)(entry->psm) << 20) | ((unsigned long)(entry->width_log2) << 26) |
                ((unsigned long)(entry->height_log2) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(palette_block) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(4) << 61));
            vram_alloc_ptr = vram_addr + (1 << (entry->width_log2 + entry->height_log2));
#endif
            entry->tex0 = value;
            /* No room left in video memory: the value is returned but no upload is queued. */
            if (0x3FF000 - vram_top_reserved < vram_alloc_ptr) return value;
            upload_count = texture_upload_count;
            if (upload_count < 0x40) {
                struct TextureUploadQueue *upload = &texture_upload_queue[upload_count];
                upload->data = texture_data_base + (entry->palette_offset << 6);
                upload->zero = 0;
                upload->clut_address = palette_block;
                texture_upload_queue[upload_count].clut = texture_data_base + (entry->pixel_offset << 6);
                upload->width = entry->width_log2;
                upload->height = entry->height_log2;
                upload->address = pixel_block;
#ifdef VERSION_KR
                /* Textures of format 0x14 do not wait in the queue: their palette and image go into the packet now. */
                if (entry->psm == 0x14) {
                    u32 *packet = packet_write_ptr_00389978[0];
                    u32 *image;
                    s32 quadwords;
                    TEXTURE_UPLOAD_PACKET();
                    packet[18] = 0x53;
                    ((u16 *)packet)[18] = texture_upload_queue[texture_upload_count].clut_address;
                    ((u8 *)packet)[0x27] = texture_upload_queue[texture_upload_count].zero;
                    packet[12] = 8;
                    packet[13] = 2;
                    packet[20] = 0x8004;
                    packet[24] = 0x30000004;
                    packet[25] = (u32)texture_upload_queue[texture_upload_count].data;
                    packet[27] = 0x50000004;
                    image = packet_write_ptr_00389978[0];
                    TEXTURE_UPLOAD_PACKET();
                    quadwords = (1 << (texture_upload_queue[texture_upload_count].width + texture_upload_queue[texture_upload_count].height)) >> 5;
                    image[18] = 0x53;
                    ((u16 *)image)[18] = texture_upload_queue[texture_upload_count].address;
                    ((u8 *)image)[0x26] = buffer_width;
                    ((u8 *)image)[0x27] = 0x14;
                    image[12] = 1 << texture_upload_queue[texture_upload_count].width;
                    image[13] = 1 << texture_upload_queue[texture_upload_count].height;
                    image[20] = quadwords | 0x8000;
                    image[24] = quadwords | 0x30000000;
                    image[25] = (u32)texture_upload_queue[texture_upload_count].clut;
                    image[27] = quadwords | 0x50000000;
                    packet_add_texflush_tex0();
                    return entry->tex0;
                }
#endif
                texture_upload_count = upload_count + 1;
            }
        }
    }
    return texture_cache_entries[texture_id].tex0;
}
/* localdecomp:end func_00389978 */

/* localdecomp:start func_00389EF0 */
extern s32 packet_write_ptr;
extern u8 texture_upload_packet_4bit[];
extern u8 texture_upload_packet_8bit[];
extern void packet_add_texflush_tex0();
/* Uploads a 2^width_log2 by 2^height_log2 texture from src to the next free video memory using a
   prepared transfer packet (a separate one for 4-bit pixels, psm 0x14). Returns the destination
   block number. */
s32 upload_texture(s32 src, s32 width_log2, s32 height_log2, s32 psm) {
    s32 buffer_width = width_log2 - 6;
    s32 quadwords;
    s32 vram_addr;
    s32 block;
    struct PacketWritePtrRecord *packet;
    if (buffer_width < 0) buffer_width = 0;
    quadwords = (1 << (width_log2 + height_log2)) >> 4;
    buffer_width = 1 << buffer_width;
    if (psm == 0x14) {
        quadwords = (1 << (width_log2 + height_log2)) >> 5;
        copy_memory_aligned(packet_write_ptr, texture_upload_packet_4bit, 0x70);
    } else {
        copy_memory_aligned(packet_write_ptr, texture_upload_packet_8bit, 0x70);
    }
    vram_addr = vram_alloc_ptr;
    block = vram_addr >> 8;
    vram_alloc_ptr = vram_addr + (quadwords << 4);
    packet = (struct PacketWritePtrRecord *)packet_write_ptr;
    packet->buffer_width = buffer_width;
    *(s32 *)&packet->unk_64 = src;
    *(s16 *)&packet->block = block;
    *(s32 *)&packet->unk_30 = 1 << width_log2;
    *(s32 *)&packet->unk_34 = 1 << height_log2;
    *(s32 *)&packet->unk_50 = quadwords | 0x8000;
    *(s32 *)&packet->unk_60 = quadwords | 0x30000000;
    *(s32 *)&packet->unk_6C = quadwords | 0x50000000;
    packet_write_ptr = packet_write_ptr + 0x70;
    packet_add_texflush_tex0();
    return block;
}
/* localdecomp:end func_00389EF0 */

/* localdecomp:start func_0038A028 */
extern u8 palette_upload_packet_4bit[];
extern u8 palette_upload_packet_8bit[];
/* Uploads a palette from src to the next free video memory: 0x100 bytes when psm is 0x14 (4-bit
   pixels), otherwise 0x400. Returns the destination block number. */
s32 upload_palette(s32 src, s32 psm) {
    struct PacketWritePtrRecord *packet;
    s32 block = vram_alloc_ptr >> 8;
    if (psm == 0x14) {
        copy_memory_aligned(packet_write_ptr, palette_upload_packet_4bit, 0x70);
        vram_alloc_ptr = vram_alloc_ptr + 0x100;
    } else {
        copy_memory_aligned(packet_write_ptr, palette_upload_packet_8bit, 0x70);
        vram_alloc_ptr = vram_alloc_ptr + 0x400;
    }
    packet = (struct PacketWritePtrRecord *)packet_write_ptr;
    *(s32 *)&packet->unk_64 = src;
    packet->block = block;
    packet_write_ptr = packet_write_ptr + 0x70;
    packet_add_texflush_tex0();
    return block;
}
/* localdecomp:end func_0038A028 */

/* localdecomp:start func_0038A0E0 */
/* Builds a GS TEX0 register value from the texture block, palette block, log2 width and height
   and pixel format, with the palette load control set to 4. */
unsigned long make_tex0(s32 texture_block, s32 palette_block, s32 width_log2, s32 height_log2, s32 psm) {
    s32 buffer_width = width_log2 - 6;
    if (buffer_width < 0) buffer_width = 0;
    buffer_width = 1 << buffer_width;
    return ((unsigned long)(texture_block) | ((unsigned long)(buffer_width) << 14) | ((unsigned long)(psm) << 20) | ((unsigned long)(width_log2) << 26) |
        ((unsigned long)(height_log2) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(palette_block) << 37) |
        ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(4) << 61));
}
/* localdecomp:end func_0038A0E0 */

/* localdecomp:start func_0038A140 */
extern s32 moby_draw_callback_count_0038A140;
extern s32 moby_draw_callbacks_0038A140[];
extern s32 moby_draw_callback_args[];
/* Appends a callback and its argument to the first per-frame callback list (at most 64 entries). */
void front_draw_callback_add(s32 callback_fn, s32 arg) {
    if (moby_draw_callback_count_0038A140 < 64) {
        moby_draw_callbacks_0038A140[moby_draw_callback_count_0038A140] = callback_fn;
        moby_draw_callback_args[moby_draw_callback_count_0038A140] = arg;
        moby_draw_callback_count_0038A140++;
    }
}
/* localdecomp:end func_0038A140 */

/* localdecomp:start func_0038A190 */
extern s32 moby_draw_callback_count_0038A190;
/* Calls every entry of the first callback list with its argument. The list is not cleared here. */
void front_draw_callbacks_run(void) {
    s32 i;
    for (i = 0; i < moby_draw_callback_count_0038A190; i++) moby_draw_callbacks[i](moby_draw_callback_args[i]);
}
/* localdecomp:end func_0038A190 */

/* localdecomp:start func_0038A208 */
extern s32 draw_callback_early_count_0038A208;
extern s32 draw_callbacks_early_args[];
/* Calls every entry of the callback list at `draw_callbacks_early` with its argument. The list is not
   cleared here. */
void front_early_draw_callbacks_run(void) {
    s32 i;
    for (i = 0; i < draw_callback_early_count_0038A208; i++) draw_callbacks_early[i](draw_callbacks_early_args[i]);
}
/* localdecomp:end func_0038A208 */

/* localdecomp:start func_0038A280 */
extern s32 draw_callback_middle_count_0038A280;
extern s32 draw_callbacks_middle_args[];
/* Calls every entry of the callback list at `draw_callbacks_middle` with its argument. The list is not
   cleared here. */
void front_pre_moby_draw_callbacks_run(void) {
    s32 i;
    for (i = 0; i < draw_callback_middle_count_0038A280; i++) draw_callbacks_middle[i](draw_callbacks_middle_args[i]);
}
/* localdecomp:end func_0038A280 */

/* localdecomp:start func_0038A2F8 */
extern s32 moby_effect_callback_count_0038A2F8;
extern s32 moby_effect_callback_args[];
extern s32 moby_effect_callbacks_0038A2F8[];
/* Appends a callback and its argument to the callback list at `moby_effect_callbacks` (at most 64 entries). */
void front_draw_callback2_add(s32 callback_fn, s32 arg) {
    s32 count = moby_effect_callback_count_0038A2F8;
    if (count < 0x40) {
        moby_effect_callbacks_0038A2F8[count] = callback_fn;
        moby_effect_callback_args[count] = arg;
        moby_effect_callback_count_0038A2F8 = count + 1;
    }
}
/* localdecomp:end func_0038A2F8 */

/* localdecomp:start func_0038A348 */
extern s32 moby_effect_callback_count_0038A348;
/* Calls every entry of the callback list at `moby_effect_callbacks` with its argument. The list is not
   cleared here. */
void front_draw_callbacks2_run(void) {
    s32 i;
    for (i = 0; i < moby_effect_callback_count_0038A348; i++) moby_effect_callbacks[i](moby_effect_callback_args[i]);
}
/* localdecomp:end func_0038A348 */

/* localdecomp:start func_0038A3C0 */
extern int draw_callbacks_late_count_0038A3C0;
extern void (*draw_callbacks_late[])(int);
extern int draw_callbacks_late_args[];

/* Calls every entry of the callback list at `draw_callbacks_late` with its argument. The list is not
   cleared here. */
void front_frame_draw_callbacks_run(void) {
    int index;
    register void (**callbacks)(int) __asm__("$17");
    register int *arguments __asm__("$18");

    index = 0;
    if (draw_callbacks_late_count_0038A3C0 > 0) {
        arguments = draw_callbacks_late_args;
        __asm__ volatile("" : "+r"(arguments));
        callbacks = draw_callbacks_late;
        do {
            index++;
            (*callbacks)(*arguments);
            callbacks++;
            arguments++;
        } while (index < draw_callbacks_late_count_0038A3C0);
    }
}
/* localdecomp:end func_0038A3C0 */

/* localdecomp:start func_0038A438 */
extern void fx_quad_draw();
__asm__(".extern D_001D5900, 8");
extern s32 flat_decal_corners[2];
extern s32 flat_decal_count_0038A438;
extern DecalVec4 flat_decal_list[];
/* Draws the queued flat decals (probably blob shadows) with texture 0: each entry of the table
   at D_00227000 is a position with a size in w, followed by an axis, and becomes a quad lying in
   the plane perpendicular to that axis. */
void front_flat_decals_draw(void) {
    MegaturretGlowQuad quad;
    DecalVec4 axis;
    s32 i, j, k;
    f32 along_axis, size;
    if (flat_decal_count_0038A438 == 0) return;
    quad.tex0 = fx_tex0(0);
    quad.unk_80 = 0xFF9000000260UL;
    quad.unk_70 = 5;
    quad.unk_88 = 0x8000000044UL;
    for (j = 0; j < 4; j++) {
        quad.uv[j][0] = ((DecalCorner *)flat_decal_corners)[j].u;
        quad.uv[j][1] = ((DecalCorner *)flat_decal_corners)[j].v;
        quad.col[j] = 0x40808080;
    }
    for (i = 0; i < flat_decal_count_0038A438; i++) {
        axis.q = flat_decal_list[i * 2].q;
        vec_set_length((s32)&axis, (s32)&axis, 1.0f);
        size = ((DecalVec4 *)((u8 *)flat_decal_list + i * 32 - 16))->v.w;
        for (k = 0; k < 4; k++) {
            DecalCorner *corner = &((DecalCorner *)flat_decal_corners)[k];
            along_axis = corner->x * axis.v.x + corner->y * axis.v.y;
            quad.v[k].q = ((DecalVec4 *)((u8 *)flat_decal_list + i * 32 - 16))->q;
            quad.v[k].v.x += (corner->x - axis.v.x * along_axis) * size;
            quad.v[k].v.y += (corner->y - axis.v.y * along_axis) * size;
            quad.v[k].v.z -= axis.v.z * along_axis * size;
        }
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_0038A438 */

/* localdecomp:start func_0038A618 */
extern u32 *packet_write_ptr_0038A618;
__asm__(".extern D_001DA050_g, 4");
__asm__(".extern D_001D9BC8_g, 4");
extern s32 frame_counter_total_g;
extern s32 frame_counter_total_0038A618;
extern u8 fade_frame_packet[];
extern s32 sce_gs_sync_v(s32);
extern void packet_buffers_reset(void);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap();
extern void gfx_queue_second_draw_env(void);
/* Fades the screen to black over the given number of frames, waiting for each one, then presents
   one more frame. */
void fade_to_black(s32 frames) {
    s32 i;
    s32 keep_alpha;
    packet_wait_flags(1);
    i = frames - 1;
    sce_gs_sync_v(0);
    frame_counter_total_g = frame_counter_total_0038A618 + 1;
    packet_buffers_reset();
    while (i >= 0) {
        gfx_put_draw_env();
        queue_clear_packet(1);
        gfx_queue_second_draw_env();
        packet_set_gs_register(0x42, 0x8000000044UL);
        keep_alpha = (i << 7) / (i + 1);
        i--;
        packet_set_gs_register(1, (long)(0x80 - keep_alpha) << 24);
        packet_write_ptr_0038A618[0] = 0x30000014;
        packet_write_ptr_0038A618[1] = (u32)fade_frame_packet;
        packet_write_ptr_0038A618[2] = 0;
        packet_write_ptr_0038A618[3] = 0x50000014;
        packet_write_ptr_g = packet_write_ptr_0038A618 + 4;
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_counter_total_g = frame_counter_total_0038A618 + 1;
        packet_buffer_kick();
        packet_buffer_swap();
    }
    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_counter_total_g = frame_counter_total_0038A618 + 1;
    packet_buffers_reset();
    gfx_put_draw_env();
    queue_clear_packet(1);
}
/* localdecomp:end func_0038A618 */

/* localdecomp:start func_0038A798 */
extern s32 movie_play_flags;
extern s32 scene_frame_count[];
extern s32 font_current_index;
extern void colour_lerp(s32, s32, f32);
extern void font_select(s32);
extern s32 text_get(s32);
extern void font_draw_string(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
/* When `movie_play_flags` is 1, draws text string 0x244 near the top of the screen, pulsing between two
   colors over a 100-tick cycle. It sits higher in widescreen. */
void front_pulsing_top_message_draw(void) {
    f32 pulse, text_y;
    s32 saved_state, n;
    if (movie_play_flags == 1) {
        n = ((u8 *)display_is_50hz)[0xAD] ? 0x30 : 0x5A;
        pulse = (f32)(scene_frame_count[0] % 100) / 50.0f - 1.0f;
        if (pulse < -1.0f) pulse = -1.0f;
        if (1.0f < pulse) pulse = 1.0f;
        text_y = n;
        pulse = fast_cos(pulse * 3.1415927f);
        n = ((s32 (*)(s32, s32, f32))colour_lerp)(0x7FE0E0E0, 0x5F66CCFF, (pulse + 1.0f) * 0.5f);
        saved_state = font_current_index;
        font_select(0);
        font_draw_string(480.0f, text_y, 1.0f, n, text_get(0x244), -1, 1.0f, 2, 1, 0x80000000, 1.0f, 1.0f);
        font_select(saved_state);
    }
}
/* localdecomp:end func_0038A798 */

/* localdecomp:start func_0038A8F8 */
extern CutscenePlayback cutscene_playback;
extern u8 display_is_50hz_0038A8F8[];
extern ScreenExtent screen_width_0038A8F8;
extern void font1_draw_centered(s32, s32, unsigned long, u8 *, s32);
extern void font1_draw_string(s32, s32, s32, u8 *, s32);
extern void font_set_window_forward(u16 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void font1_text_box_draw(u16 *, unsigned long, u8 *, s32);
extern u32 libc_strlen(u8 *);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);

/* from frontbin's `draw_subtitles` (src/frontbin/382380.c) */
/* Draws the subtitle lines that are active at the current playback time, in the selected
   language. Cue times are converted from 60 Hz to 50 Hz ticks. Lines starting with '*' show even
   with subtitles off ('**' ones at the upper left); a normal line gets a fading backing box, and
   only the first one active is drawn. */
void draw_subtitles(void) {
    SubtitleCue *cues_end;
    SubtitleCue *cue;
    s32 language;
    s32 line_y;
    s32 now_ticks, show_from, show_until;

    if (!cutscene_playback.subtitles) return;
    language = 0;
    if (display_is_50hz_0038A8F8[0xB7] == 5) language = display_is_50hz_0038A8F8[0xB7] - 2;
    else if (display_is_50hz_0038A8F8[0xB7] == 4) language = display_is_50hz_0038A8F8[0xB7];
    else if (display_is_50hz_0038A8F8[0xB7] >= 2 && display_is_50hz_0038A8F8[0xB7] < 6) language = display_is_50hz_0038A8F8[0xB7] - 1;

    cues_end = (SubtitleCue *)(cutscene_playback.subtitles + ((SubtitleCue *)cutscene_playback.subtitles)->text[0]);
    cue = (SubtitleCue *)cutscene_playback.subtitles;
    line_y = 0xD0;
    for (; cue < cues_end; cue++) {
        now_ticks = cutscene_playback.frame;
        show_from = (cue->start * 5 + 2) / 6;
        if (now_ticks < show_from) continue;
        show_until = (cue->end * 5 + 2) / 6;
        if (show_until < now_ticks) continue;
        if (!display_is_50hz_0038A8F8[6] && cutscene_playback.subtitles[cue->text[language]] != '*') continue;
        if (cutscene_playback.subtitles[cue->text[language]] == '*') {
            s32 y = 0x40;
            s32 alpha = 0xB0000000;
            s32 now;
            if (cutscene_playback.subtitles[cue->text[language] + 1] != '*') y = screen_width_0038A8F8.h - 0xC8;
            else if (display_is_50hz_0038A8F8[0xAD]) y = 0x18;
            now = cutscene_playback.frame;
            if ((cue->end * 5 + 2) / 6 - now < 0x12)
                alpha = (s32)((cue->end * 5 + 2) / 6 - (long)(now - 1)) << 27;
            else if (now - (cue->start * 5 + 2) / 6 < 0x12)
                alpha = (s32)(now - (long)((cue->start * 5 + 2) / 6 - 1)) << 27;
            if ((cutscene_playback.subtitles + cue->text[language])[1] != '*') {
                font1_draw_centered(0x100, line_y, alpha | 0xE0E0E0, (cutscene_playback.subtitles + cue->text[language]) + 1, -1);
                line_y += 0x14;
            } else {
                font1_draw_string(0x20, y, alpha | 0xE0E0E0, (cutscene_playback.subtitles + cue->text[language]) + 2, -1);
            }
        } else {
            u16 window[16];
            s32 fade = 0x80;
            s32 c, color, half_height, half_box_width, half_width, window_y;
            s32 screen_height = screen_width_0038A8F8.h;
            window_y = display_is_50hz_0038A8F8[0xAD] ? screen_height - 0x36 : screen_height - 0x64;
            if (show_until - now_ticks < 8) fade = (s32)(show_until - (long)(now_ticks - 1)) << 4;
            else if (now_ticks - show_from < 8) fade = (s32)(now_ticks - (long)(show_from - 1)) << 4;
            font_set_window_forward(window, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100,
                          window_y, 0x12, 7);
            color = fade + (fade >> 1);
            color = color | (color << 8) | (color << 16) | (fade << 24);
            font1_text_box_draw(window, color, cutscene_playback.subtitles + cue->text[language], -1);
            window[5] -= 4;
            half_height = ((s16)window[7] >> 1) + 5;
            half_width = (s16)window[6] >> 1;
            half_box_width = half_width + 10;
            if ((s16)window[5] + half_height > screen_width_0038A8F8.h - 0x14)
                window[5] = screen_width_0038A8F8.h - (((s16)window[7] >> 1) + 0x19);
            /* The first draw call above only sizes the window (probably because of flag 4); the
               text is drawn after the backing box. Strings of 150 characters or more are not
               drawn. */
            window[9] &= ~4;
            if (libc_strlen(cutscene_playback.subtitles + cue->text[language]) < 0x96) {
                draw_rounded_box((s16)window[5] - half_height, (s16)window[5] + half_height, 0x100 - half_box_width, 0x100 + half_box_width,
                              (fade >> 1) + (fade >> 2), 0x40404);
                font1_text_box_draw(window, color, cutscene_playback.subtitles + cue->text[language], -1);
            }
            return;
        }
    }
}
/* localdecomp:end func_0038A8F8 */

/* localdecomp:start func_0038AD28 */
extern s32 letterbox_height_0038AD28;
extern s32 letterbox_active_0038AD28;
extern s32 screen_offset_x_0038AD28;
extern s32 screen_offset_y_0038AD28;
extern s32 gs_window_right;
extern s32 gs_window_bottom;
extern u8 option_widescreen[];
extern u8 rect_giftag_prim[];
extern u8 rect_giftag_vertices[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} GetTextureTex0DmaTag;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ long unk_08;
} GetTextureTex0PrimData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} GetTextureTex0VertexTagSlot;


/* Slides the cinematic letterbox bars in while `letterbox_active` is set and out otherwise, one pixel
   per call up to 52, and draws the black top and bottom bars. Nothing is drawn with the
   widescreen option on. */
void update_letterbox(void) {
    s32 bar_height, t, bar_height_fixed;
    GetTextureTex0DmaTag *dma_tag;
    struct PacketWritePtrRecord *prim_tag;
    GetTextureTex0PrimData *prim_data;
    GetTextureTex0VertexTagSlot *vertex_tag_slot;
    struct PacketWritePtrRecord *vertex_tag;
    struct UpdateLetterboxVertices *vertices;
    if (letterbox_active_0038AD28 != 0) {
        if (letterbox_height_0038AD28 < 0x34) letterbox_height_0038AD28 = letterbox_height_0038AD28 + 1;
    } else {
        if (letterbox_height_0038AD28 == 0) return;
        letterbox_height_0038AD28 = letterbox_height_0038AD28 - 1;
    }
    bar_height = letterbox_height_0038AD28;
    if (bar_height == 0) return;
    if (option_widescreen[0] != 0) return;
    *(s32 *)&((DmaTag *)packet_write_ptr)->a = 0x10000007;
    *(s32 *)&((DmaTag *)packet_write_ptr)->b = 0;
    *(s32 *)&((DmaTag *)packet_write_ptr)->c = 0;
    *(s32 *)&((DmaTag *)packet_write_ptr)->d = 0x50000007;
    dma_tag = (u8 *)packet_write_ptr;
    packet_write_ptr = (s32)dma_tag + 0x10;
    *(vu0_q *)&dma_tag->unk_10 = *(vu0_q *)rect_giftag_prim;
    *(s16 *)packet_write_ptr = -0x7FFF;
    prim_tag = (struct PacketWritePtrRecord *)packet_write_ptr;
    prim_data = &prim_tag->unk_10;
    packet_write_ptr = (s32)prim_data;
    prim_tag->unk_10 = 0x104;
    *(long *)&prim_data->unk_08 = 0x80000000UL;
    vertex_tag_slot = (u8 *)packet_write_ptr;
    packet_write_ptr = (s32)vertex_tag_slot + 0x10;
    *(vu0_q *)&vertex_tag_slot->unk_10 = *(vu0_q *)rect_giftag_vertices;
    *(s16 *)packet_write_ptr = -0x7FF8;
    bar_height_fixed = bar_height << 4;
    vertex_tag = (struct PacketWritePtrRecord *)packet_write_ptr;
    vertices = &vertex_tag->unk_10;
    packet_write_ptr = (s32)vertices;
    *(long *)&vertex_tag->unk_10 = screen_offset_x_0038AD28 | ((long)screen_offset_y_0038AD28 << 16) | 0xFFFFF300000000UL;
    *(long *)&vertices->unk_08 = screen_offset_x_0038AD28 | ((long)(screen_offset_y_0038AD28 + bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    vertices->unk_10 = gs_window_right | ((long)screen_offset_y_0038AD28 << 16) | 0xFFFFF300000000UL;
    *(long *)&vertices->unk_18 = gs_window_right | ((long)(screen_offset_y_0038AD28 + bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    *(long *)&vertices->unk_20 = gs_window_right | ((long)gs_window_bottom << 16) | 0xFFFFF300000000UL;
    *(long *)&vertices->unk_28 = gs_window_right | ((long)(gs_window_bottom - bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    *(long *)&vertices->unk_30 = screen_offset_x_0038AD28 | ((long)gs_window_bottom << 16) | 0xFFFFF300000000UL;
    *(long *)&vertices->unk_38 = screen_offset_x_0038AD28 | ((long)(gs_window_bottom - bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    packet_write_ptr = packet_write_ptr + 0x40;
}
/* localdecomp:end func_0038AD28 */

/* localdecomp:start func_0038AFA0 */
__asm__(".extern D_001D58B8_0038AFA0, 4");
extern struct BandedOverlayRecord *banded_overlay_record;
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern struct ScreenState screen_state_0038AFA0;
/* Draws the full-screen overlay described by the record at `banded_overlay_record`: a base fill, then two
   kinds of horizontal band alternating down the screen, each with its own height, color and
   blend mode. A color with zero alpha is skipped. */
void draw_banded_overlay(void) {
    s32 band_y = 0;
    s32 screen_height = screen_state_0038AFA0.height;
    s32 band_bottom;
    if (banded_overlay_record->base_blend) {
        packet_set_gs_register(0x42, banded_overlay_record->base_blend & 0xFF000000FFUL);
    }
    if (banded_overlay_record->base_color & 0xFF000000) {
        fx_screen_rect(0, screen_height, 0, screen_state_0038AFA0.width, banded_overlay_record->base_color);
    }
    if (screen_height > 0) {
        do {
            if (banded_overlay_record->first_blend) {
                packet_set_gs_register(0x42, banded_overlay_record->first_blend & 0xFF000000FFUL);
            }
            if (banded_overlay_record->first_color & 0xFF000000) {
                band_bottom = (band_y + banded_overlay_record->first_height >= screen_height - 1) ? screen_height - 1 : band_y + banded_overlay_record->first_height;
                fx_screen_rect(band_y, band_bottom, 0, screen_state_0038AFA0.width, banded_overlay_record->first_color);
            }
            band_y += banded_overlay_record->first_height;
            if (banded_overlay_record->second_blend) {
                packet_set_gs_register(0x42, banded_overlay_record->second_blend & 0xFF000000FFUL);
            }
            if (banded_overlay_record->second_color & 0xFF000000) {
                band_bottom = (band_y + banded_overlay_record->second_height >= screen_height - 1) ? screen_height - 1 : band_y + banded_overlay_record->second_height;
                fx_screen_rect(band_y, band_bottom, 0, screen_state_0038AFA0.width, banded_overlay_record->second_color);
            }
            band_y += banded_overlay_record->second_height;
        } while (band_y < screen_height);
    }
}
/* localdecomp:end func_0038AFA0 */

/* localdecomp:start func_0038B120 */
extern s16 screen_state[];
/* Fills the whole screen with the record's color, using its blend mode if it has one, with depth
   writes off. Does nothing visible when the color's alpha is zero. */
void fill_screen(ScreenFill *fill) {
    if (fill->blend) {
        packet_set_gs_register(0x42, fill->blend & 0xFF000000FFUL);
    }
    if (fill->color & 0xFF000000) {
        packet_set_gs_register(0x4E, ((gs_buffer_addresses[2] >> 13) | 0x1000000) | 0x100000000UL);
        fx_screen_rect(0, screen_state[0xA9], 0, screen_state[0xA8], fill->color);
        packet_set_gs_register(0x4E, 0x1000000 | (gs_buffer_addresses[2] >> 13));
    }
    if (fill->blend) {
        packet_set_gs_register(0x42, 0x8000000044UL);
    }
}
/* localdecomp:end func_0038B120 */

/* localdecomp:start func_0038B200 */
extern u32 *packet_write_ptr_0038B200;
extern u8 screen_cover_packet[];
/* Covers the screen with the color (r, g, b, a) by setting it and then sending the prepared
   packet at `screen_cover_packet`, with depth writes off. */
void fill_screen_rgba(s32 r, s32 g, s32 b, s32 a) {
    packet_set_gs_register(0x4E, ((gs_buffer_addresses[2] >> 13) | 0x31000000) | (0x8000UL << 17));
    packet_set_gs_register(1, r | ((long)g << 8) | ((long)b << 16) | ((long)a << 24));
    packet_write_ptr_0038B200[0] = 0x30000014;
    packet_write_ptr_0038B200[1] = (u32)screen_cover_packet;
    packet_write_ptr_0038B200[2] = 0;
    packet_write_ptr_0038B200[3] = 0x50000014;
    packet_write_ptr_0038B200 += 4;
    packet_set_gs_register(0x4E, 0x31000000 | (gs_buffer_addresses[2] >> 13));
}
/* localdecomp:end func_0038B200 */

/* localdecomp:start func_0038B310 */
extern s32 screen_offset_x_0038B310;
extern s32 screen_offset_y_0038B310;
/* Draws a flat, untextured rectangle from (x0, y0) to (x1, y1) in screen pixels. Note that the y
   pair comes first in the arguments. */
void fx_screen_rect(s32 y0, s32 y1, s32 x0, s32 x1, unsigned long color) {
    GetTextureTex0DmaTag *dma_tag;
    struct PacketWritePtrRecord *prim_tag;
    struct FxScreenRectVertices *vertices;
    GetTextureTex0VertexTagSlot *vertex_tag_slot;
    struct PacketWritePtrRecord *vertex_tag;
    GetTextureTex0PrimData *prim_data;
    *(s32 *)&((DmaTag *)packet_write_ptr)->a = 0x10000005;
    *(s32 *)&((DmaTag *)packet_write_ptr)->b = 0;
    *(s32 *)&((DmaTag *)packet_write_ptr)->c = 0;
    *(s32 *)&((DmaTag *)packet_write_ptr)->d = 0x50000005;
    dma_tag = (u8 *)packet_write_ptr;
    packet_write_ptr = (s32)dma_tag + 0x10;
    *(vu0_q *)&dma_tag->unk_10 = *(vu0_q *)rect_giftag_prim;
    *(s16 *)packet_write_ptr = -0x7FFF;
    prim_tag = (struct PacketWritePtrRecord *)packet_write_ptr;
    prim_data = &prim_tag->unk_10;
    packet_write_ptr = (s32)prim_data;
    prim_tag->unk_10 = 0x144;
    *(unsigned long *)&prim_data->unk_08 = color;
    vertex_tag_slot = (u8 *)packet_write_ptr;
    packet_write_ptr = (s32)vertex_tag_slot + 0x10;
    *(vu0_q *)&vertex_tag_slot->unk_10 = *(vu0_q *)rect_giftag_vertices;
    *(s16 *)packet_write_ptr = -0x7FFC;
    vertex_tag = (struct PacketWritePtrRecord *)packet_write_ptr;
    vertices = &vertex_tag->unk_10;
    packet_write_ptr = (s32)vertices;
    *(long *)&vertex_tag->unk_10 = ((x0 << 4) + screen_offset_x_0038B310 - 8) | ((long)((y0 << 4) + screen_offset_y_0038B310 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)&vertices->unk_08 = ((x1 << 4) + screen_offset_x_0038B310 - 8) | ((long)((y0 << 4) + screen_offset_y_0038B310 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)&vertices->unk_10 = ((x0 << 4) + screen_offset_x_0038B310 - 8) | ((long)((y1 << 4) + screen_offset_y_0038B310 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)&vertices->unk_18 = ((x1 << 4) + screen_offset_x_0038B310 - 8) | ((long)((y1 << 4) + screen_offset_y_0038B310 - 8) << 16) | 0xFFFFF000000000UL;
    packet_write_ptr = packet_write_ptr + 0x20;
}
/* localdecomp:end func_0038B310 */
