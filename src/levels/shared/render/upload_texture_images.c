#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/shared/render/upload_texture_images.h"

/* localdecomp:start func_L39_0059FC80 */
typedef struct { s32 type; s32 packed; s32 offset; s32 size; } TextureUploadEntry;
typedef struct { u8 p0[0x20]; s32 w20; u8 p24[0x10]; s32 w34; } VramLayoutUploadView;
typedef struct { u8 d[0x60]; } GsLoadImagePacket;

extern VramLayoutUploadView mp_vram_layout;
extern s32 vram_alloc_next_mp;
extern s32 texture_allocation_base_mp;
extern s32 vram_alloc_next_mp_sda;
extern s32 texture_allocation_base_mp_sda;
extern s32 sce_gs_set_def_load_image(GsLoadImagePacket *, s16, s32, s32, s32, s32, s16, s16);
extern void mp_flush_cache(s32);
extern void sce_gs_exec_load_image(GsLoadImagePacket *, void *);
extern void sce_gs_sync_path(s32, s32);

/* Uploads textures from base to GS memory: first count entries (8-bit, 16-bit or 32-bit, chosen
   by the entry's pixel format) at consecutive blocks, then palettes more PSMT8H images from a
   second VRAM base. */
void func_L39_0059FC80(s32 base, s32 image_count, s32 indexed_count, TextureUploadEntry *entry) {
    GsLoadImagePacket load_image;
    s32 i, j, vram_addr;
    texture_allocation_base_mp = vram_alloc_next_mp_sda = mp_vram_layout.w20;
    for (i = 0; i < image_count; i++, entry++) {
        s32 pixels = base + entry->size;
        s32 packed = entry->packed;
        s32 t = vram_alloc_next_mp;
        s32 type = entry->type;
        s32 width = packed & 0xffff;
        s32 height = packed >> 16;
        if (type == 0x13) {
            s32 dbw = width >> 6;
            s32 size;
            if (dbw < 1) dbw = 1;
            sce_gs_set_def_load_image(&load_image, t >> 8, dbw, 0x13, 0, 0, width, height);
            size = width * height;
            if (size < 0x100) size = 0x100;
            vram_alloc_next_mp_sda = vram_alloc_next_mp + size;
        } else if (type == 2) {
            sce_gs_set_def_load_image(&load_image, t >> 8, 1, 2, 0, 0, 16, 16);
            vram_alloc_next_mp += 0x200;
        } else if (type == 0) {
            sce_gs_set_def_load_image(&load_image, t >> 8, 1, 0, 0, 0, 16, 16);
            vram_alloc_next_mp += 0x400;
        }
        mp_flush_cache(0);
        sce_gs_exec_load_image(&load_image, (void *)pixels);
        sce_gs_sync_path(0, 0);
    }
    texture_allocation_base_mp_sda = vram_alloc_next_mp;
    vram_addr = mp_vram_layout.w34;
    for (j = 0; j < indexed_count; j++, entry++) {
        s32 packed = entry->packed;
        s32 pixels = base + entry->offset;
        s32 width = packed & 0xffff;
        s32 height = packed >> 16;
        s32 dbw = width >> 6;
        if (dbw < 1) dbw = 1;
        sce_gs_set_def_load_image(&load_image, vram_addr >> 8, dbw, 0x1b, 0, 0, width, height);
        vram_addr += width * height * 4;
        mp_flush_cache(0);
        sce_gs_exec_load_image(&load_image, (void *)pixels);
        sce_gs_sync_path(0, 0);
    }
}
/* localdecomp:end func_L39_0059FC80 */
