#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/shrub_build_texture_dma.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_render.h"
#include "structs/network_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void front_shrubs_draw(void);
extern void shrub_patch_packet_textures(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003DF0D0 */
extern u32 *packet_write_ptr;
extern u32 *shrub_texture_dma_slot_003DF0D0;
extern s32 shrub_texture_upload_peak;
extern s32 vram_alloc_ptr;
extern s32 build_tie_texture_dma(s32);
extern void packet_add_texflush_tex0(void);
/* Appends the shrub texture uploads at the end of the DMA list and links them with DMA NEXT tags
   so that they run from the slot reserved at `shrub_texture_dma_slot`. Keeps the largest upload size seen in
   `shrub_texture_upload_peak`. */
void shrub_build_texture_dma(void) {
    DmaTag *end_slot = packet_write_ptr;
    s32 upload_size;
    packet_write_ptr += 4;
    shrub_texture_dma_slot_003DF0D0[0] = 0x20000000;
    shrub_texture_dma_slot_003DF0D0[1] = (u32)packet_write_ptr;
    shrub_texture_dma_slot_003DF0D0[2] = 0;
    shrub_texture_dma_slot_003DF0D0[3] = 0;
    upload_size = build_tie_texture_dma(vram_alloc_ptr);
    packet_add_texflush_tex0();
    if (shrub_texture_upload_peak < upload_size) { shrub_texture_upload_peak = upload_size; }
    packet_write_ptr[0] = 0x20000000;
    packet_write_ptr[1] = (u32)(shrub_texture_dma_slot_003DF0D0 + 4);
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0;
    packet_write_ptr += 4;
    ((u32 *)end_slot)[0] = 0x20000000;
    end_slot->b = (u32)packet_write_ptr;
    end_slot->c = 0;
    end_slot->d = 0;
}
/* localdecomp:end func_003DF0D0 */

extern s32 shrub_texture_patch_classes[];
extern u8 *D_003059C0_003DF1D8[];
extern struct ShrubTextureAddresses shrub_texture_addresses[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} ShrubBuildTextureDmaMesh;

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ s16 unk_28;
} ShrubBuildTextureDmaShrubClass;


/* localdecomp:start func_003DF1D8 */
/*
 * Patches the texture base pointers in the shrub GIF packets (the words) of every shrub class in
 * the list at `shrub_texture_patch_classes` with the addresses in `shrub_texture_addresses`.
 */
void shrub_patch_packet_textures(void) {
    s32 *class_id = shrub_texture_patch_classes;
    u8 *shrub_class;
    u8 *mesh_header;
    u8 *mesh;
    struct ShrubPatchPacketTexturesPacket *packet; u8 *mesh_table;
    s32 j, k, off;
    struct ShrubTextureAddresses *tex_addresses;
    while (*class_id >= 0) {
        shrub_class = D_003059C0_003DF1D8[*class_id];
        j = 0;
        if (((ShrubBuildTextureDmaShrubClass *)shrub_class)->unk_28 > 0) {
            mesh_table = shrub_class + 0x40;
            do {
                off = j * 8;
                mesh_header = *(u8 **)(mesh_table + off);
                mesh = mesh_header + 0x10;
                packet = (struct ShrubPatchPacketTexturesPacket *)(mesh + ((ShrubBuildTextureDmaMesh *)mesh)->unk_04 * 16 + 0x10);
                for (k = 0; k < *(s32 *)mesh; k++, packet = (struct ShrubPatchPacketTexturesPacket *)((u8 *)packet + 0x40)) {
                    tex_addresses = &shrub_texture_addresses[packet->unk_13];
                    if (tex_addresses->unk_00 != 0) packet->unk_30 = (packet->unk_30 & 0xFFFFC000) | tex_addresses->unk_00;
                    if (tex_addresses->unk_02 != 0) packet->unk_20 = (packet->unk_20 & 0xFFFFC000) | tex_addresses->unk_02;
                }
                j++;
            } while (j < ((ShrubBuildTextureDmaShrubClass *)shrub_class)->unk_28);
        }
        class_id++;
    }
}
/* localdecomp:end func_003DF1D8 */

/* localdecomp:start func_003DF2E0 */
extern s32 vram_alloc_base;
void spr_dma_from_start(s32 *, s32, s32);
void shrub_proc();
void flush_cache_syscall(s32);
extern s32 packet_write_ptr_003DF2E0;
extern s32 shrub_texture_dma_slot;
extern u8 shrub_visible_list[];

/* Draws the shrubs for this frame: reserves a DMA slot for their texture uploads, resets the
   texture memory cursor, runs the shrub processing and builds the upload list. */
void front_shrubs_draw(void) {
    s32 dma_cursor = packet_write_ptr_003DF2E0;
    shrub_texture_dma_slot = dma_cursor;
    dma_cursor += 0x10;
    vram_alloc_ptr = vram_alloc_base;
    packet_write_ptr_003DF2E0 = dma_cursor;
    flush_cache_syscall(0);
    shrub_proc();
    spr_dma_from_start(shrub_visible_list, 0x3200, 0x40);
    shrub_build_texture_dma();
}
/* localdecomp:end func_003DF2E0 */
