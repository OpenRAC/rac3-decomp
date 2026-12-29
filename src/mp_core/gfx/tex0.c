#include "common.h"
#include "version.h"
#include "vu0.h"
#include "structs/mp_core_records.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_effect_tex0 */
extern s32 mp_effect_reserved_vram;
typedef struct { unsigned long tex0; u16 pixelsOffset; u16 paletteOffset; u8 widthLog2; u8 heightLog2; s16 format; } EffectTexture;
extern EffectTexture mp_effect_textures[];
extern struct MpEffectUploads mp_effect_uploads[];
extern s32 mp_vram_layout[];
extern s32 mp_texture_cursor;
extern s32 mp_effect_upload_count;
extern s32 mp_effect_image_base;
__asm__(".extern mp_effect_copy_tex0, 8");
__asm__(".extern mp_small_effect_copy_tex0, 8");
__asm__(".extern mp_frame_palette_block, 4");
extern unsigned long mp_effect_copy_tex0;
extern unsigned long mp_small_effect_copy_tex0;
extern s32 mp_frame_palette_block;
/* the packet pointer, reloaded after every store */
extern u32 *mp_packet_cursor_0027E360[1];
extern u8 mp_first_effect_copy_packet[];
extern u8 mp_second_effect_copy_packet[];
#ifdef VERSION_KR
/* The fixed words of a packet that sends one texture or palette to video memory. */
extern vu0_q mp_effect_upload_packet_0, mp_effect_upload_packet_1, mp_effect_upload_packet_2, mp_effect_upload_packet_3, mp_effect_upload_packet_4;
extern void mp_queue_texture_upload_tail();
/* Copy the packet's fixed words to the cursor and move the cursor past it. */
#define MP_EFFECT_UPLOAD_PACKET() \
    ((vu0_q *)mp_packet_cursor_0027E360[0])[0] = mp_effect_upload_packet_0; \
    ((vu0_q *)mp_packet_cursor_0027E360[0])[1] = mp_effect_upload_packet_1; \
    ((vu0_q *)mp_packet_cursor_0027E360[0])[2] = mp_effect_upload_packet_2; \
    ((vu0_q *)mp_packet_cursor_0027E360[0])[3] = mp_effect_upload_packet_3; \
    qzero(&((vu0_q *)mp_packet_cursor_0027E360[0])[4]); \
    ((vu0_q *)mp_packet_cursor_0027E360[0])[5] = mp_effect_upload_packet_4; \
    qzero(&((vu0_q *)mp_packet_cursor_0027E360[0])[6]); \
    mp_packet_cursor_0027E360[0] += 0x1C
#endif
/*
 * Return the GS texture word for an effect index. Negative indices select frame buffers or cached
 * copies. On a cache miss reserve VRAM and queue a palette and image transfer.
 */
long mp_effect_tex0(s32 index) {
    if (index < 0) {
        if (index == -5) {
            return ((unsigned long)(mp_vram_layout[2] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0x30) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (index == -8) {
            return ((unsigned long)(mp_vram_layout[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0x1B) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(mp_frame_palette_block) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(1) << 61));
        } else if (index == -7) {
            return ((unsigned long)(mp_vram_layout[0] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (index == -6) {
            return ((unsigned long)(mp_vram_layout[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (index == -2 || index == -1) {
            s32 copyBase;
            unsigned long tex0;
            if (mp_effect_copy_tex0 != 0) return mp_effect_copy_tex0;
            copyBase = (mp_texture_cursor + 0x1FFF) & ~0x1FFF;
            mp_texture_cursor = copyBase + 0x20000;
            mp_packet_cursor_0027E360[0][0] = 0x10000003;
            mp_packet_cursor_0027E360[0][1] = 0;
            mp_packet_cursor_0027E360[0][2] = 0;
            mp_packet_cursor_0027E360[0][3] = 0x50000003;
            mp_packet_cursor_0027E360[0][4] = 0x8001;
            mp_packet_cursor_0027E360[0][5] = 0x20000000;
            mp_packet_cursor_0027E360[0][6] = 0xEE;
            mp_packet_cursor_0027E360[0][7] = 0;
            *(unsigned long *)&mp_packet_cursor_0027E360[0][8] = (long)(copyBase >> 13) | 0x2040000;
            mp_packet_cursor_0027E360[0][10] = 0x4D;
            mp_packet_cursor_0027E360[0][11] = 0;
            *(unsigned long *)&mp_packet_cursor_0027E360[0][12] = ((unsigned long)(mp_vram_layout[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            mp_packet_cursor_0027E360[0][14] = 7;
            mp_packet_cursor_0027E360[0][15] = 0;
            mp_packet_cursor_0027E360[0][16] = 0x3000002F;
            mp_packet_cursor_0027E360[0][17] = (u32)mp_first_effect_copy_packet;
            mp_packet_cursor_0027E360[0][18] = 0;
            mp_packet_cursor_0027E360[0][19] = 0x5000002F;
            tex0 = ((unsigned long)(copyBase >> 8) | ((unsigned long)(4) << 14) | ((unsigned long)(2) << 20) | ((unsigned long)(8) << 26) |
                ((unsigned long)(8) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            mp_effect_copy_tex0 = tex0;
            mp_packet_cursor_0027E360[0] += 0x14;
            return tex0;
        } else if (index == -4 || index == -3) {
            s32 copyBase;
            unsigned long tex0;
            if (mp_small_effect_copy_tex0 != 0) return mp_small_effect_copy_tex0;
            copyBase = (mp_texture_cursor + 0x1FFF) & ~0x1FFF;
            mp_texture_cursor = copyBase + 0x2000;
            mp_packet_cursor_0027E360[0][0] = 0x10000003;
            mp_packet_cursor_0027E360[0][1] = 0;
            mp_packet_cursor_0027E360[0][2] = 0;
            mp_packet_cursor_0027E360[0][3] = 0x50000003;
            mp_packet_cursor_0027E360[0][4] = 0x8002;
            mp_packet_cursor_0027E360[0][5] = 0x10000000;
            mp_packet_cursor_0027E360[0][6] = 0xEE;
            mp_packet_cursor_0027E360[0][7] = 0;
            *(unsigned long *)&mp_packet_cursor_0027E360[0][8] = (long)(copyBase >> 13) | 0x2010000;
            mp_packet_cursor_0027E360[0][10] = 0x4D;
            mp_packet_cursor_0027E360[0][11] = 0;
            *(unsigned long *)&mp_packet_cursor_0027E360[0][12] = ((unsigned long)(mp_vram_layout[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            mp_packet_cursor_0027E360[0][14] = 7;
            mp_packet_cursor_0027E360[0][15] = 0;
            mp_packet_cursor_0027E360[0][16] = 0x3000002F;
            mp_packet_cursor_0027E360[0][17] = (u32)mp_second_effect_copy_packet;
            mp_packet_cursor_0027E360[0][18] = 0;
            mp_packet_cursor_0027E360[0][19] = 0x5000002F;
            tex0 = ((unsigned long)(copyBase >> 8) | ((unsigned long)(1) << 14) | ((unsigned long)(2) << 20) | ((unsigned long)(6) << 26) |
                ((unsigned long)(6) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            mp_small_effect_copy_tex0 = tex0;
            mp_packet_cursor_0027E360[0] += 0x14;
            return tex0;
        }
    } else {
        EffectTexture *entry = &mp_effect_textures[index];
        if (entry->tex0 == 0) {
            s32 base = mp_texture_cursor;
            s32 widthShift;
            s32 paletteBlock, pixelBlock, uploadCount;
            unsigned long tex0;
#ifdef VERSION_KR
            s32 size, bufferWidth;
            unsigned long format = (u16)entry->format;
            widthShift = entry->widthLog2;
            widthShift -= 6;
            bufferWidth = widthShift;
            if (bufferWidth < 0) bufferWidth = 0;
            bufferWidth = 1 << bufferWidth;
            paletteBlock = base >> 8;
            /* The palette occupies the first 1024 bytes of this allocation. */
            base += 0x400;
            pixelBlock = base >> 8;
            size = 1 << (entry->widthLog2 + entry->heightLog2);
            /* Korea also has textures of format 0x14, with two four-bit indices per byte. */
            if (entry->format == 0x14) size >>= 1;
            tex0 = ((unsigned long)(pixelBlock) | ((unsigned long)(bufferWidth) << 14) | ((long)(format << 48) >> 28) | ((unsigned long)(entry->widthLog2) << 26) |
                ((unsigned long)(entry->heightLog2) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(paletteBlock) << 37) | ((unsigned long)(4) << 61));
            mp_texture_cursor = base + size;
#else
            widthShift = entry->widthLog2;
            widthShift -= 6;
            if (widthShift < 0) widthShift = 0;
            paletteBlock = base >> 8;
            /* The palette occupies the first 1024 bytes of this allocation. */
            base += 0x400;
            pixelBlock = base >> 8;
            tex0 = ((unsigned long)(pixelBlock) | ((unsigned long)(1 << widthShift) << 14) | ((unsigned long)(entry->format) << 20) | ((unsigned long)(entry->widthLog2) << 26) |
                ((unsigned long)(entry->heightLog2) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(paletteBlock) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(4) << 61));
            mp_texture_cursor = base + (1 << (entry->widthLog2 + entry->heightLog2));
#endif
            entry->tex0 = tex0;
            if (0x3FF000 - mp_effect_reserved_vram < mp_texture_cursor) return tex0;
            uploadCount = mp_effect_upload_count;
            if (uploadCount < 0x40) {
                struct MpEffectUploads *upload = &mp_effect_uploads[uploadCount];
                *(s32 *)&upload->clut = mp_effect_image_base + (entry->paletteOffset << 6);
                upload->zero = 0;
                upload->clut_address = paletteBlock;
                *(s32 *)&mp_effect_uploads[uploadCount].image = mp_effect_image_base + (entry->pixelsOffset << 6);
                upload->width_log2 = entry->widthLog2;
                upload->height_log2 = entry->heightLog2;
                upload->address = pixelBlock;
#ifdef VERSION_KR
                /* Textures of format 0x14 do not wait in the queue: their palette and image go into the packet now. */
                if (entry->format == 0x14) {
                    u32 *packet = mp_packet_cursor_0027E360[0];
                    u32 *image;
                    s32 quadwords;
                    MP_EFFECT_UPLOAD_PACKET();
                    packet[18] = 0x53;
                    ((u16 *)packet)[18] = mp_effect_uploads[mp_effect_upload_count].clut_address;
                    ((u8 *)packet)[0x27] = mp_effect_uploads[mp_effect_upload_count].zero;
                    packet[12] = 8;
                    packet[13] = 2;
                    packet[20] = 0x8004;
                    packet[24] = 0x30000004;
                    packet[25] = mp_effect_uploads[mp_effect_upload_count].clut;
                    packet[27] = 0x50000004;
                    image = mp_packet_cursor_0027E360[0];
                    MP_EFFECT_UPLOAD_PACKET();
                    quadwords = (1 << (mp_effect_uploads[mp_effect_upload_count].width_log2 + mp_effect_uploads[mp_effect_upload_count].height_log2)) >> 5;
                    image[18] = 0x53;
                    ((u16 *)image)[18] = mp_effect_uploads[mp_effect_upload_count].address;
                    ((u8 *)image)[0x26] = bufferWidth;
                    ((u8 *)image)[0x27] = 0x14;
                    image[12] = 1 << mp_effect_uploads[mp_effect_upload_count].width_log2;
                    image[13] = 1 << mp_effect_uploads[mp_effect_upload_count].height_log2;
                    image[20] = quadwords | 0x8000;
                    image[24] = quadwords | 0x30000000;
                    image[25] = mp_effect_uploads[mp_effect_upload_count].image;
                    image[27] = quadwords | 0x50000000;
                    mp_queue_texture_upload_tail();
                    return entry->tex0;
                }
#endif
                mp_effect_upload_count = uploadCount + 1;
            }
        }
    }
    return mp_effect_textures[index].tex0;
}
/* localdecomp:end mp_effect_tex0 */

/* localdecomp:start mp_upload_font_page */
extern s32 mp_packet_cursor;
extern u8 mp_font_page_4bit_packet[];
extern u8 mp_font_page_8bit_packet[];
extern void func_00280180();
extern void mp_queue_texture_upload_tail();
/*
 * Queue a font bitmap from pixels using log2 dimensions and GS format. Return its VRAM block
 * number.
 */
s32 mp_upload_font_page(s32 pixels, s32 widthLog2, s32 heightLog2, s32 format) {
    s32 bufferWidth = widthLog2 - 6;
    s32 quadwords;
    s32 address;
    s32 block;
    struct MpPacketCursor *packet;
    if (bufferWidth < 0) bufferWidth = 0;
    quadwords = (1 << (widthLog2 + heightLog2)) >> 4;
    bufferWidth = 1 << bufferWidth;
    /* Format 0x14 packs two four-bit indices per byte. */
    if (format == 0x14) {
        quadwords = (1 << (widthLog2 + heightLog2)) >> 5;
        func_00280180(mp_packet_cursor, mp_font_page_4bit_packet, 0x70);
    } else {
        func_00280180(mp_packet_cursor, mp_font_page_8bit_packet, 0x70);
    }
    address = mp_texture_cursor;
    block = address >> 8;
    mp_texture_cursor = address + (quadwords << 4);
    packet = (struct MpPacketCursor *)mp_packet_cursor;
    packet->buffer_width = bufferWidth;
    *(s32 *)&packet->pixels = pixels;
    *(s16 *)&packet->block = block;
    *(s32 *)&packet->unk_30 = 1 << widthLog2;
    *(s32 *)&packet->unk_34 = 1 << heightLog2;
    *(s32 *)&packet->unk_50 = quadwords | 0x8000;
    *(s32 *)&packet->unk_60 = quadwords | 0x30000000;
    *(s32 *)&packet->unk_6C = quadwords | 0x50000000;
    mp_packet_cursor = mp_packet_cursor + 0x70;
    mp_queue_texture_upload_tail();
    return block;
}
/* localdecomp:end mp_upload_font_page */

/* localdecomp:start mp_upload_font_palette */
extern u8 mp_font_small_palette_packet[];
extern u8 mp_font_large_palette_packet[];
/* Queue the font palette at data for the given texture format and return its VRAM block number. */
s32 mp_upload_font_palette(s32 data, s32 format) {
    struct MpPacketCursor *packet;
    s32 block = mp_texture_cursor >> 8;
    if (format == 0x14) {
        func_00280180(mp_packet_cursor, mp_font_small_palette_packet, 0x70);
        mp_texture_cursor = mp_texture_cursor + 0x100;
    } else {
        func_00280180(mp_packet_cursor, mp_font_large_palette_packet, 0x70);
        mp_texture_cursor = mp_texture_cursor + 0x400;
    }
    packet = (struct MpPacketCursor *)mp_packet_cursor;
    *(s32 *)&packet->pixels = data;
    packet->block = block;
    mp_packet_cursor = mp_packet_cursor + 0x70;
    mp_queue_texture_upload_tail();
    return block;
}
/* localdecomp:end mp_upload_font_palette */

/* localdecomp:start mp_font_page_tex0 */
/*
 * Return the 64-bit TEX0 for a font page. Pack the pixel and palette blocks, log2 dimensions and
 * pixel format into the register fields.
 */
unsigned long mp_font_page_tex0(s32 pixelBlock, s32 paletteBlock, s32 widthLog2, s32 heightLog2, s32 format) {
    s32 bufferWidth = widthLog2 - 6;
    if (bufferWidth < 0) bufferWidth = 0;
    bufferWidth = 1 << bufferWidth;
    return ((unsigned long)(pixelBlock) | ((unsigned long)(bufferWidth) << 14) | ((unsigned long)(format) << 20) | ((unsigned long)(widthLog2) << 26) |
        ((unsigned long)(heightLog2) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(paletteBlock) << 37) |
        ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(4) << 61));
}
/* localdecomp:end mp_font_page_tex0 */
