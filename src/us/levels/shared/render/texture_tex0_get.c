#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00589890 (src/levels/shared/L39_00589890.c) */
/* localdecomp:start func_L39_00588720 */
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
extern TextureTableEntry texture_table_mp_us[];
extern TextureUpload texture_upload_queue_mp_us[];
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
    TextureTableEntry *e;

    if (index < 0) {
        if (index == -5) {
            return ((long)D_L39_001FC5D0[2] >> 8) | 0x27020000 | 0x640000000L;
        } else if (index == -8) {
            unsigned long t = ((long)D_L39_001FC5D0[1] >> 8) | 0x25B20000;
            unsigned long u = ((long)D_001D6E30_sda_00588720 << 37) | 0x640000000L;
            return (t | u) | 0x2000000000000000L;
        } else if (index == -7) {
            return ((long)D_L39_001FC5D0[0] >> 8) | 0x24020000 | 0x640000000L;
        } else if (index == -6) {
            return ((long)D_L39_001FC5D0[1] >> 8) | 0x24020000 | 0x640000000L;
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
            *(unsigned long *)&draw_chain_next_mp_us[12] = ((long)D_L39_001FC5D0[1] >> 8) | 0x24020000 | 0x640000000L;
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
            *(unsigned long *)&draw_chain_next_mp_us[12] = ((long)D_L39_001FC5D0[1] >> 8) | 0x24020000 | 0x640000000L;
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
                TextureUpload *slot = texture_upload_queue_mp_us + texture_upload_count_mp_us;
                slot->palette = (u32)texture_data_base_mp_us + (e->palette << 6);
                slot->zero = 0;
                slot->paletteAddress = pal;
                ((u32 *)texture_upload_queue_mp_us)[texture_upload_count_mp_us * 4 + 2] = (u32)texture_data_base_mp_us + (e->image << 6);
                slot->width = e->width;
                slot->height = e->height;
                slot->imageAddress = img;
                texture_upload_count_mp_us++;
            }
        }
    }
    return texture_table_mp_us[index].tex0;
}
/* localdecomp:end func_L39_00588720 */
