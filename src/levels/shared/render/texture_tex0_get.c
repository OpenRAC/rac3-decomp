#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/texture_tex0_get.h"

/* localdecomp:start func_L39_00589890 */
typedef struct {
    unsigned long tex0;
    u16 image;
    u16 palette;
    u8 width;
    u8 height;
    s16 format;
} TextureTableEntry;
typedef struct {
    u32 palette;
    s16 zero;
    s16 paletteAddress;
    u32 image;
    u8 width;
    u8 height;
    s16 imageAddress;
} TextureUpload;

__asm__(".extern D_L39_0024CAD0, 16");
__asm__(".extern D_L39_002402F0, 16");
__asm__(".extern D_L39_00245BB4, 16");
__asm__(".extern D_L39_0024B9FC, 16");
__asm__(".extern D_L39_0024BA04, 16");
__asm__(".extern D_L39_0024CAD0_b, 4");
extern u32 *draw_chain_next_mp;
extern u32 *draw_chain_next_mp_b;
extern s32 vram_alloc_next_mp;
extern s32 vram_reserved_top_size_mp;
extern s32 texture_upload_count_mp;
extern u8 *texture_data_base_mp;
extern TextureTableEntry texture_table_mp[];
extern TextureUpload texture_upload_queue_mp[];
extern s32 mp_vram_layout[];
__asm__(".extern D_001D6E30_sda, 4");
extern s32 D_001D6E30_sda;
__asm__(".extern D_001D6E20_sda, 8");
extern unsigned long D_001D6E20_sda;
__asm__(".extern D_001D6E28_sda, 8");
extern unsigned long D_001D6E28_sda;
extern u8 mp_first_effect_copy_packet[];
extern u8 mp_second_effect_copy_packet[];

/* Returns the GS TEX0 word for a texture. The first use of a table entry reserves VRAM for its
   palette and image and queues the upload (at most 64). Negative indices give the screen
   buffers; -1/-2 and -3/-4 also append a packet, once, that copies the frame into new VRAM. */
unsigned long texture_tex0_get(int index)
{
    TextureTableEntry *entry;

    if (index < 0) {
        if (index == -5) {
            return ((long)mp_vram_layout[2] >> 8) | 0x27020000 | 0x640000000L;
        } else if (index == -8) {
            unsigned long t = ((long)mp_vram_layout[1] >> 8) | 0x25B20000;
            unsigned long u = ((long)D_001D6E30_sda << 37) | 0x640000000L;
            return (t | u) | 0x2000000000000000L;
        } else if (index == -7) {
            return ((long)mp_vram_layout[0] >> 8) | 0x24020000 | 0x640000000L;
        } else if (index == -6) {
            return ((long)mp_vram_layout[1] >> 8) | 0x24020000 | 0x640000000L;
        } else if (index == -2 || index == -1) {
            unsigned long r;
            s32 base;
            if (D_001D6E20_sda)
                return D_001D6E20_sda;
            base = (vram_alloc_next_mp + 0x1FFF) & -0x2000;
            vram_alloc_next_mp = base + 0x20000;
            r = ((base >> 8) | 0x20210000) | 0x600000000L;
            draw_chain_next_mp[0] = 0x10000003;
            draw_chain_next_mp[1] = 0;
            draw_chain_next_mp[2] = 0;
            draw_chain_next_mp[3] = 0x50000003;
            draw_chain_next_mp[4] = 0x8001;
            draw_chain_next_mp[5] = 0x20000000;
            draw_chain_next_mp[6] = 0xEE;
            draw_chain_next_mp[7] = 0;
            *(unsigned long *)&draw_chain_next_mp[8] = (base >> 13) | 0x2040000;
            draw_chain_next_mp[10] = 0x4D;
            draw_chain_next_mp[11] = 0;
            *(unsigned long *)&draw_chain_next_mp[12] = ((long)mp_vram_layout[1] >> 8) | 0x24020000 | 0x640000000L;
            draw_chain_next_mp[14] = 7;
            draw_chain_next_mp[15] = 0;
            draw_chain_next_mp[16] = 0x3000002F;
            draw_chain_next_mp[17] = (u32)mp_first_effect_copy_packet;
            draw_chain_next_mp[18] = 0;
            draw_chain_next_mp[19] = 0x5000002F;
            D_001D6E20_sda = r;
            draw_chain_next_mp_b = draw_chain_next_mp + 20;
            return r;
        } else if (index == -4 || index == -3) {
            unsigned long r;
            s32 base;
            if (D_001D6E28_sda)
                return D_001D6E28_sda;
            base = (vram_alloc_next_mp + 0x1FFF) & -0x2000;
            vram_alloc_next_mp = base + 0x2000;
            r = ((base >> 8) | 0x18204000) | 0x580000000L;
            draw_chain_next_mp[0] = 0x10000003;
            draw_chain_next_mp[1] = 0;
            draw_chain_next_mp[2] = 0;
            draw_chain_next_mp[3] = 0x50000003;
            draw_chain_next_mp[4] = 0x8002;
            draw_chain_next_mp[5] = 0x10000000;
            draw_chain_next_mp[6] = 0xEE;
            draw_chain_next_mp[7] = 0;
            *(unsigned long *)&draw_chain_next_mp[8] = (base >> 13) | 0x2010000;
            draw_chain_next_mp[10] = 0x4D;
            draw_chain_next_mp[11] = 0;
            *(unsigned long *)&draw_chain_next_mp[12] = ((long)mp_vram_layout[1] >> 8) | 0x24020000 | 0x640000000L;
            draw_chain_next_mp[14] = 7;
            draw_chain_next_mp[15] = 0;
            draw_chain_next_mp[16] = 0x3000002F;
            draw_chain_next_mp[17] = (u32)mp_second_effect_copy_packet;
            draw_chain_next_mp[18] = 0;
            draw_chain_next_mp[19] = 0x5000002F;
            D_001D6E28_sda = r;
            draw_chain_next_mp_b = draw_chain_next_mp + 20;
            return r;
        }
    } else {
        entry = &texture_table_mp[index];
        if (entry->tex0 == 0) {
            s32 palette_address, image_address, width_shift;
            unsigned long palette_bits;
            width_shift = entry->width - 6;
            if (width_shift < 0)
                width_shift = 0;
            palette_address = vram_alloc_next_mp >> 8;
            vram_alloc_next_mp += 0x400;
            image_address = vram_alloc_next_mp >> 8;
            vram_alloc_next_mp += 1 << (entry->width + entry->height);
            palette_bits = (unsigned long)palette_address << 37;
            palette_bits |= 0x8000UL << 19;
            entry->tex0 = (image_address | ((unsigned long)(1 << width_shift) << 14) | ((unsigned long)entry->format << 20) | ((unsigned long)entry->width << 26) | ((unsigned long)entry->height << 30) | palette_bits) | 0x8000000000000000UL;
            if (0x3FF000 - vram_reserved_top_size_mp < vram_alloc_next_mp)
                return entry->tex0;
            if (texture_upload_count_mp < 64) {
                TextureUpload *slot = texture_upload_queue_mp + texture_upload_count_mp;
                slot->palette = (u32)texture_data_base_mp + (entry->palette << 6);
                slot->zero = 0;
                slot->paletteAddress = palette_address;
                ((u32 *)texture_upload_queue_mp)[texture_upload_count_mp * 4 + 2] = (u32)texture_data_base_mp + (entry->image << 6);
                slot->width = entry->width;
                slot->height = entry->height;
                slot->imageAddress = image_address;
                texture_upload_count_mp++;
            }
        }
    }
    return texture_table_mp[index].tex0;
}
/* localdecomp:end func_L39_00589890 */
