#include "common.h"
#include "version.h"
#include "vu0.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_00588720 */

__asm__(".extern D_L39_0024CBD0, 16");
__asm__(".extern D_L39_00240470, 16");
__asm__(".extern D_L39_00245D34, 16");
__asm__(".extern D_L39_0024BAFC, 16");
__asm__(".extern D_L39_0024BB04, 16");
__asm__(".extern D_L39_0024CBD0_b, 4");
extern u32 *draw_chain_next_mp_us;
extern u32 *D_L39_0024CBD0_b;
extern s32 vram_alloc_next_mp_us;
extern s32 vram_reserved_top_size_mp_us;
extern s32 texture_upload_count_mp_us;
extern u8 *texture_data_base_mp_us;
extern struct TextureTableMp texture_table_mp_us[];
extern struct TextureUploadQueue texture_upload_queue_mp_us[];
#ifdef VERSION_KR
/* The fixed words of a packet that sends one texture or palette to video memory. */
extern vu0_q texture_upload_packet_0, texture_upload_packet_1, texture_upload_packet_2, texture_upload_packet_3, texture_upload_packet_4;
extern void gs_state_packet_add_1da2b0();
/* Copy the packet's fixed words to the cursor and move the cursor past it. */
#define TEXTURE_UPLOAD_PACKET() \
    ((vu0_q *)draw_chain_next_mp_us)[0] = texture_upload_packet_0; \
    ((vu0_q *)draw_chain_next_mp_us)[1] = texture_upload_packet_1; \
    ((vu0_q *)draw_chain_next_mp_us)[2] = texture_upload_packet_2; \
    ((vu0_q *)draw_chain_next_mp_us)[3] = texture_upload_packet_3; \
    qzero(&((vu0_q *)draw_chain_next_mp_us)[4]); \
    ((vu0_q *)draw_chain_next_mp_us)[5] = texture_upload_packet_4; \
    qzero(&((vu0_q *)draw_chain_next_mp_us)[6]); \
    draw_chain_next_mp_us += 0x1C
#endif
extern s32 D_L39_001FC5D0[];
__asm__(".extern D_001D6E30_sda_00588720, 4");
extern s32 D_001D6E30_sda_00588720;
__asm__(".extern D_001D6E20_sda_00588720, 8");
extern unsigned long D_001D6E20_sda_00588720;
__asm__(".extern D_001D6E28_sda_00588720, 8");
extern unsigned long D_001D6E28_sda_00588720;
extern u8 mp_first_effect_copy_packet_us[];
extern u8 mp_second_effect_copy_packet_us[];

/* Returns the GS TEX0 value for a texture table entry: on first use it allocates palette and image
 * space in video memory, builds the TEX0 word and queues an upload (up to 64 pending); a special
 * index builds a DMA packet instead. */
unsigned long texture_tex0_get_us(int index)
{
    struct TextureTableMp *e;

    if (index < 0) {
        if (index == -5) {
            return (D_L39_001FC5D0[2] >> 8) | 0x27020000 | 0x640000000L;
        } else if (index == -8) {
            unsigned long t = (D_L39_001FC5D0[1] >> 8) | 0x25B20000;
            unsigned long u = ((long)D_001D6E30_sda_00588720 << 37) | 0x640000000L;
            return (t | u) | 0x2000000000000000L;
        } else if (index == -7) {
            return (D_L39_001FC5D0[0] >> 8) | 0x24020000 | 0x640000000L;
        } else if (index == -6) {
            return (D_L39_001FC5D0[1] >> 8) | 0x24020000 | 0x640000000L;
        } else if (index == -2 || index == -1) {
            unsigned long r;
            s32 base;
            if (D_001D6E20_sda_00588720)
                return D_001D6E20_sda_00588720;
            base = (vram_alloc_next_mp_us + 0x1FFF) & -0x2000;
            vram_alloc_next_mp_us = base + 0x20000;
            r = ((base >> 8) | 0x20210000) | 0x600000000L;
            draw_chain_next_mp_us[0] = 0x10000003;
            draw_chain_next_mp_us[1] = 0;
            draw_chain_next_mp_us[2] = 0;
            draw_chain_next_mp_us[3] = 0x50000003;
            draw_chain_next_mp_us[4] = 0x8001;
            draw_chain_next_mp_us[5] = 0x20000000;
            draw_chain_next_mp_us[6] = 0xEE;
            draw_chain_next_mp_us[7] = 0;
            *(unsigned long *)&draw_chain_next_mp_us[8] = (base >> 13) | 0x2040000;
            draw_chain_next_mp_us[10] = 0x4D;
            draw_chain_next_mp_us[11] = 0;
            *(unsigned long *)&draw_chain_next_mp_us[12] = (D_L39_001FC5D0[1] >> 8) | 0x24020000 | 0x640000000L;
            draw_chain_next_mp_us[14] = 7;
            draw_chain_next_mp_us[15] = 0;
            draw_chain_next_mp_us[16] = 0x3000002F;
            draw_chain_next_mp_us[17] = (u32)mp_first_effect_copy_packet_us;
            draw_chain_next_mp_us[18] = 0;
            draw_chain_next_mp_us[19] = 0x5000002F;
            D_001D6E20_sda_00588720 = r;
            D_L39_0024CBD0_b = draw_chain_next_mp_us + 20;
            return r;
        } else if (index == -4 || index == -3) {
            unsigned long r;
            s32 base;
            if (D_001D6E28_sda_00588720)
                return D_001D6E28_sda_00588720;
            base = (vram_alloc_next_mp_us + 0x1FFF) & -0x2000;
            vram_alloc_next_mp_us = base + 0x2000;
            r = ((base >> 8) | 0x18204000) | 0x580000000L;
            draw_chain_next_mp_us[0] = 0x10000003;
            draw_chain_next_mp_us[1] = 0;
            draw_chain_next_mp_us[2] = 0;
            draw_chain_next_mp_us[3] = 0x50000003;
            draw_chain_next_mp_us[4] = 0x8002;
            draw_chain_next_mp_us[5] = 0x10000000;
            draw_chain_next_mp_us[6] = 0xEE;
            draw_chain_next_mp_us[7] = 0;
            *(unsigned long *)&draw_chain_next_mp_us[8] = (base >> 13) | 0x2010000;
            draw_chain_next_mp_us[10] = 0x4D;
            draw_chain_next_mp_us[11] = 0;
            *(unsigned long *)&draw_chain_next_mp_us[12] = (D_L39_001FC5D0[1] >> 8) | 0x24020000 | 0x640000000L;
            draw_chain_next_mp_us[14] = 7;
            draw_chain_next_mp_us[15] = 0;
            draw_chain_next_mp_us[16] = 0x3000002F;
            draw_chain_next_mp_us[17] = (u32)mp_second_effect_copy_packet_us;
            draw_chain_next_mp_us[18] = 0;
            draw_chain_next_mp_us[19] = 0x5000002F;
            D_001D6E28_sda_00588720 = r;
            D_L39_0024CBD0_b = draw_chain_next_mp_us + 20;
            return r;
        }
    } else {
        e = &texture_table_mp_us[index];
        if (e->tex0 == 0) {
#ifdef VERSION_KR
            s32 vram_addr = vram_alloc_next_mp_us;
            s32 buffer_width_log2;
            s32 palette_block, pixel_block, upload_count;
            unsigned long value;
            s32 size, buffer_width;
            unsigned long format = (u16)e->format;
            buffer_width_log2 = e->width;
            buffer_width_log2 -= 6;
            buffer_width = buffer_width_log2;
            if (buffer_width < 0) buffer_width = 0;
            buffer_width = 1 << buffer_width;
            palette_block = vram_addr >> 8;
            vram_addr += 0x400;
            pixel_block = vram_addr >> 8;
            size = 1 << (e->width + e->height);
            /* Korea also has textures of format 0x14, with two four-bit indices per byte. */
            if (e->format == 0x14) size >>= 1;
            value = ((unsigned long)(pixel_block) | ((unsigned long)(buffer_width) << 14) | ((long)(format << 48) >> 28) | ((unsigned long)(e->width) << 26) |
                ((unsigned long)(e->height) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(palette_block) << 37) | ((unsigned long)(4) << 61));
            vram_alloc_next_mp_us = vram_addr + size;
            e->tex0 = value;
            if (0x3FF000 - vram_reserved_top_size_mp_us < vram_alloc_next_mp_us) return value;
            upload_count = texture_upload_count_mp_us;
            if (upload_count < 0x40) {
                struct TextureUploadQueue *upload = &texture_upload_queue_mp_us[upload_count];
                *(u32 *)&upload->data = (u32)texture_data_base_mp_us + (e->palette << 6);
                upload->zero = 0;
                upload->clut_address = palette_block;
                *(u32 *)&texture_upload_queue_mp_us[upload_count].clut = (u32)texture_data_base_mp_us + (e->image << 6);
                upload->width = e->width;
                upload->height = e->height;
                upload->address = pixel_block;
                /* Textures of format 0x14 do not wait in the queue: their palette and image go into the packet now. */
                if (e->format == 0x14) {
                    u32 *packet = draw_chain_next_mp_us;
                    u32 *image;
                    s32 quadwords;
                    TEXTURE_UPLOAD_PACKET();
                    packet[18] = 0x53;
                    ((u16 *)packet)[18] = texture_upload_queue_mp_us[texture_upload_count_mp_us].clut_address;
                    ((u8 *)packet)[0x27] = texture_upload_queue_mp_us[texture_upload_count_mp_us].zero;
                    packet[12] = 8;
                    packet[13] = 2;
                    packet[20] = 0x8004;
                    packet[24] = 0x30000004;
                    packet[25] = (u32)texture_upload_queue_mp_us[texture_upload_count_mp_us].data;
                    packet[27] = 0x50000004;
                    image = draw_chain_next_mp_us;
                    TEXTURE_UPLOAD_PACKET();
                    quadwords = (1 << (texture_upload_queue_mp_us[texture_upload_count_mp_us].width + texture_upload_queue_mp_us[texture_upload_count_mp_us].height)) >> 5;
                    image[18] = 0x53;
                    ((u16 *)image)[18] = texture_upload_queue_mp_us[texture_upload_count_mp_us].address;
                    ((u8 *)image)[0x26] = buffer_width;
                    ((u8 *)image)[0x27] = 0x14;
                    image[12] = 1 << texture_upload_queue_mp_us[texture_upload_count_mp_us].width;
                    image[13] = 1 << texture_upload_queue_mp_us[texture_upload_count_mp_us].height;
                    image[20] = quadwords | 0x8000;
                    image[24] = quadwords | 0x30000000;
                    image[25] = (u32)texture_upload_queue_mp_us[texture_upload_count_mp_us].clut;
                    image[27] = quadwords | 0x50000000;
                    gs_state_packet_add_1da2b0();
                    return e->tex0;
                }
                texture_upload_count_mp_us = upload_count + 1;
            }
#else
            s32 pal, img, shift;
            unsigned long pw;
            shift = e->width - 6;
            if (shift < 0)
                shift = 0;
            pal = vram_alloc_next_mp_us >> 8;
            vram_alloc_next_mp_us += 0x400;
            img = vram_alloc_next_mp_us >> 8;
            vram_alloc_next_mp_us += 1 << (e->width + e->height);
            pw = (unsigned long)pal << 37;
            pw |= 0x8000UL << 19;
            e->tex0 = (img | ((unsigned long)(1 << shift) << 14) | ((unsigned long)e->format << 20) | ((unsigned long)e->width << 26) | ((unsigned long)e->height << 30) | pw) | 0x8000000000000000UL;
            if (0x3FF000 - vram_reserved_top_size_mp_us < vram_alloc_next_mp_us)
                return e->tex0;
            if (texture_upload_count_mp_us < 64) {
                struct TextureUploadQueue *slot = texture_upload_queue_mp_us + texture_upload_count_mp_us;
                *(u32 *)&slot->data = (u32)texture_data_base_mp_us + (e->palette << 6);
                slot->zero = 0;
                slot->clut_address = pal;
                ((u32 *)texture_upload_queue_mp_us)[texture_upload_count_mp_us * 4 + 2] = (u32)texture_data_base_mp_us + (e->image << 6);
                slot->width = e->width;
                slot->height = e->height;
                slot->address = img;
                texture_upload_count_mp_us++;
            }
#endif
        }
    }
    return texture_table_mp_us[index].tex0;
}
/* localdecomp:end func_L39_00588720 */
