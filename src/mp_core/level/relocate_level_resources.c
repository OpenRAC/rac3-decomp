#include "common.h"
#include "structs/mp_core_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_relocate_level_resources */
extern u8 mp_relocated_asset_data[];
extern s32 mp_relocated_asset_pointers[];
typedef struct {
    /* 0x00 */ s32 first;
    /* 0x04 */ s32 second;
} ResourcePair;
extern ResourcePair mp_texture_page_pairs[];
extern s32 mp_texture_pair_count;
extern void func_00280180();
#include "vu0.h"
/* from boot_elf's `particle_textures_init` (src/boot_elf/text/398190.c), its twin */
/*
 * Copy the data area from header and relocate its directory. Convert count four-word source
 * entries into packed address pairs relative to base.
 */
void mp_relocate_level_resources(struct MpRelocateLevelHeader *header, s32 base, s32 *source, s32 count) {
    s32 *offsets = (s32 *)header + 4;
    s32 entryCount = header->entry_count;
    s32 dataOffset = header->data_offset;
    s32 dataSize = header->data_size;
    s32 index;
    for (index = 0; index < entryCount; index++, offsets++) {
        s32 offset = *offsets;
        if (offset == 0) mp_relocated_asset_pointers[index] = (s32)mp_relocated_asset_data;
        else mp_relocated_asset_pointers[index] = offset - (dataOffset - (s32)mp_relocated_asset_data);
    }
    func_00280180(mp_relocated_asset_data, (u8 *)header + dataOffset, dataSize);
    for (mp_texture_pair_count = 0; mp_texture_pair_count < count; mp_texture_pair_count++) {
        s32 firstPage = *source++;
        s32 lowBits = *source++;
        s32 secondPage = *source++;
        s32 extent = *source++;
        s32 logExtent;
        logExtent = plzcw_asm(extent);
        logExtent = 30 - logExtent;
        mp_texture_page_pairs[mp_texture_pair_count].first = ((base + firstPage) << 4) + lowBits;
        mp_texture_page_pairs[mp_texture_pair_count].second = ((base + secondPage) << 4) + logExtent;
    }
}
/* localdecomp:end mp_relocate_level_resources */

ASM_FUNC("asm/mp_core/handwritten", func_002863A8);

/* localdecomp:start mp_relocate_sky */
#include "vu0.h"
typedef struct { unsigned long tex0; s16 secondOffset; s16 firstOffset; s16 widthLog2; s16 heightLog2; } SkyImage;
typedef struct {
    /* 0x00 */ s16 partCount;
    /* 0x02 */ s16 flags;
    /* 0x04 */ s16 pendingFlags;
    /* 0x06 */ u8 unk_06[0x1A];
    /* 0x20 */ s32 partData;
} SkyLayer;
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 relocated;
    /* 0x06 */ s16 layerCount;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s16 imageCount;
    /* 0x0E */ u8 unk_0E[2];
    /* 0x10 */ s32 images;
    /* 0x14 */ s32 paletteData;
    /* 0x18 */ s32 imageData;
    /* 0x1C */ s32 optionalData;
    /* 0x20 */ s32 layers[1];
} SkyHeader;
extern SkyHeader *mp_sky_header;
/* from the boot_elf twin `sky_relocate` (src/boot_elf/text/398A48.c); types from 397D48.c */
/*
 * Relocate the sky header and its layers in place. Convert image sizes to log2 dimensions and
 * clear the cached texture words.
 */
void mp_relocate_sky(SkyHeader *header) {
    SkyHeader *sky;
    s32 imageIndex, layerIndex;
    mp_sky_header = header;
    header->relocated = 1;
    header->images += (s32)header;
    header->paletteData += (s32)header;
    header->imageData += (s32)header;
    if (header->optionalData) header->optionalData += (s32)header;
    sky = mp_sky_header;
    {
        s32 *source = (s32 *)sky->images;
        for (imageIndex = 0; imageIndex < sky->imageCount; imageIndex++) {
            s32 firstOffset = *source++ >> 4;
            s32 secondOffset = *source++ >> 4;
            s32 widthLog2, heightLog2;
            widthLog2 = 30 - plzcw_asm(*source++);
            heightLog2 = 30 - plzcw_asm(*source++);
            ((SkyImage *)sky->images)[imageIndex].firstOffset = firstOffset;
            ((SkyImage *)sky->images)[imageIndex].secondOffset = secondOffset;
            ((SkyImage *)sky->images)[imageIndex].widthLog2 = widthLog2;
            ((SkyImage *)sky->images)[imageIndex].heightLog2 = heightLog2;
            ((SkyImage *)sky->images)[imageIndex].tex0 = 0;
        }
    }
    for (layerIndex = 0; layerIndex < mp_sky_header->layerCount; layerIndex++) {
        SkyLayer *layer = (SkyLayer *)(mp_sky_header->layers[layerIndex] + (s32)header);
        s32 partIndex;
        if (!(layer->flags & 1)) {
            if (layer->pendingFlags) {
                layer->flags = layer->pendingFlags;
                layer->pendingFlags = 0;
            }
        }
        mp_sky_header->layers[layerIndex] = (s32)layer;
        for (partIndex = 0; partIndex < layer->partCount; partIndex++) {
            ((SkyLayer *)((u8 *)layer + partIndex * 0x20))->partData += (s32)header;
        }
    }
}
/* localdecomp:end mp_relocate_sky */
