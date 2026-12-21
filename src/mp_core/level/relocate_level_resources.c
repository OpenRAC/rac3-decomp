#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_relocate_level_resources */
extern u8 mp_relocated_asset_data[];
extern s32 mp_relocated_asset_pointers[];
typedef struct { s32 first, second; } ResourcePair;
extern ResourcePair mp_texture_page_pairs[];
extern s32 mp_texture_pair_count;
extern void func_00280180();
#include "vu0.h"
/* from boot_elf's func_00398878 (src/boot_elf/text/398190.c), its twin */
/* mp_relocate_level_resources: Copy the data area from header and relocate its directory.
   Convert count four-word source entries into packed address pairs relative to base. */
void mp_relocate_level_resources(s32 *header, s32 base, s32 *source, s32 count) {
    s32 *offsets = header + 4;
    s32 entryCount = header[0];
    s32 dataOffset = header[2];
    s32 dataSize = header[3];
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
typedef struct { s16 partCount; s16 flags; s16 pendingFlags; u8 p6[0x1A]; s32 partData; } SkyLayer;
typedef struct { u8 p0[4]; s16 relocated; s16 layerCount; u8 p8[4]; s16 imageCount; u8 pE[2]; s32 images; s32 paletteData; s32 imageData; s32 optionalData; s32 layers[1]; } SkyHeader;
extern SkyHeader *mp_sky_header;
/* from the boot_elf twin func_00398A48 (src/boot_elf/text/398A48.c); types from 397D48.c */
/* mp_relocate_sky: Relocate the sky header and its layers in place. Convert image sizes to log2
   dimensions and clear the cached texture words. */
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
