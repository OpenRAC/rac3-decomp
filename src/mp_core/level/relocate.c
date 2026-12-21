#include "common.h"
#include "structs/mp_level_relocate.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_patch_texture_registers */
#include "vu0.h"
typedef struct { s32 pixelOffset; s16 width; s16 height; s16 mipCount; s16 palette; s16 mip2; s16 mip3; } LevelTexture;
extern TextureBases mp_vram_layout_00286838;
extern unsigned long mp_fallback_texture[];
extern unsigned long mp_alternate_fallback_texture[];

/* mp_patch_texture_registers: Write GS texture state to packet from the descriptor, LOD bias,
   filter, wrap modes and texture index. Negative indices select fallback textures. */
void mp_patch_texture_registers(unsigned long *packet, LevelTexture *texture, s32 lodBias, s32 minFilter, s32 wrapU, s32 wrapV, s32 index) {
    s32 blockBase = mp_vram_layout_00286838.paletteBase;
    s32 mipCount = texture->mipCount;
    s32 width = texture->width;
    s32 height = texture->height;
    s32 mip2Offset = texture->mip2;
    s32 paletteOffset = texture->palette;
    s32 mip3Offset = texture->mip3;
    s32 widthLog2, heightLog2, bufferWidth, mipWidth;
    s32 mip3, palette, mip2;
    blockBase >>= 8;
    mip3 = mip3Offset + blockBase;
    mip2 = mip2Offset + blockBase;
    palette = paletteOffset + blockBase;
    bufferWidth = width >> 6;
    if (bufferWidth <= 0) bufferWidth = 1;
    mipWidth = width >> 7;
    if (mipWidth <= 0) mipWidth = 1;
    widthLog2 = 30 - plzcw_asm(width);
    heightLog2 = 30 - plzcw_asm(height);
    if (index >= 0) {
        if (mipCount == 0) {
            s32 pixelBlock = texture->pixelOffset;
            pixelBlock = (mp_vram_layout_00286838.pixelBase + pixelBlock * 4) >> 8;
            packet[0] = ((unsigned long)1 << 5) | ((unsigned long)minFilter << 6) | ((unsigned long)lodBias << 32);
            packet += 2;
            packet[0] = (unsigned long)wrapU | ((unsigned long)wrapV << 2) | ((unsigned long)index << 24);
            packet += 2;
            packet[0] = (unsigned long)pixelBlock | ((unsigned long)bufferWidth << 14) | ((unsigned long)0x1B << 20) | ((unsigned long)widthLog2 << 26)
                 | ((unsigned long)heightLog2 << 30) | ((unsigned long)1 << 34) | ((unsigned long)palette << 37) | ((unsigned long)4 << 61);
            packet[2] = ((unsigned long)1 << 14) | ((unsigned long)1 << 34) | ((unsigned long)1 << 54);
        } else {
            packet[0] = ((unsigned long)(mipCount - 1) << 2) | ((unsigned long)1 << 5) | ((unsigned long)minFilter << 6) | ((unsigned long)lodBias << 32);
            packet += 2;
            packet[0] = (unsigned long)wrapU | ((unsigned long)wrapV << 2) | ((unsigned long)index << 24);
            packet += 2;
            packet[0] = ((unsigned long)bufferWidth << 14) | ((unsigned long)0x13 << 20) | ((unsigned long)widthLog2 << 26)
                 | ((unsigned long)heightLog2 << 30) | ((unsigned long)1 << 34) | ((unsigned long)palette << 37) | ((unsigned long)4 << 61);
            packet[2] = ((unsigned long)mipWidth << 14) | ((unsigned long)mip2 << 20) | ((unsigned long)1 << 34)
                 | ((unsigned long)mip3 << 40) | ((unsigned long)1 << 54);
        }
    } else if (index < -1) {
        unsigned long *fallback = mp_fallback_texture;
        if (index == -3) fallback = mp_alternate_fallback_texture;
        packet[0] = (((unsigned long)minFilter << 6) | 0x20) | ((unsigned long)lodBias << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = fallback[0];
        packet[2] = fallback[2];
    } else {
        packet[0] = (((unsigned long)minFilter << 6) | 0x20) | ((unsigned long)lodBias << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = 0x80000004CC007FFBUL;
        packet[2] = 0;
    }
}
/* localdecomp:end mp_patch_texture_registers */

/* localdecomp:start mp_patch_cached_texture */
extern unsigned long mp_cached_texture_registers[3];
extern unsigned long mp_fallback_texture[];
extern unsigned long mp_alternate_fallback_texture[];
/* mp_patch_cached_texture: Copy the cached register triple for index into packet, merging the
   supplied LOD bias, filter and UV wrap modes. Handle negative fallback indices separately. */
void mp_patch_cached_texture(unsigned long *packet, s32 lodBias, s32 minFilter, s32 wrapU, s32 wrapV, s32 index) {
    unsigned long tex0 = mp_cached_texture_registers[index * 3];
    unsigned long tex1 = mp_cached_texture_registers[index * 3 + 1];
    unsigned long mipmap = mp_cached_texture_registers[index * 3 + 2];
    if (index >= 0) {
        packet[0] = (((tex1 & 0x1C) | 0x20) | ((unsigned long)minFilter << 6)) | ((unsigned long)lodBias << 32);
        packet += 2;
        packet[0] = wrapU | ((unsigned long)wrapV << 2) | ((unsigned long)index << 24);
        packet += 2;
        packet[0] = tex0;
        packet[2] = mipmap;
        return;
    }
    if (index < -1) {
        unsigned long *fallback = mp_fallback_texture;
        if (index == -3) fallback = mp_alternate_fallback_texture;
        packet[0] = (((unsigned long)minFilter << 6) | 0x20) | ((unsigned long)lodBias << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = fallback[0];
        packet[2] = fallback[2];
    } else {
        packet[0] = (((unsigned long)minFilter << 6) | 0x20) | ((unsigned long)lodBias << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = 0x80000004CC007FFBUL;
        packet[2] = 0;
    }
}
/* localdecomp:end mp_patch_cached_texture */

/* localdecomp:start mp_upload_level_textures */
extern TextureBases mp_vram_layout_00286C80;
extern s32 mp_texture_cursor;
extern s32 mp_texture_allocation_base;
extern void sce_gs_set_def_load_image(void *, s16, s16, s32, s32, s32, s16, s16);
typedef s32 (*F12C9A0_3947B0)(void *, s16, s16, s32, s32, s32, s16, s16);
extern void func_001264E0(s32);
extern void sce_gs_exec_load_image(void *, void *);
extern s32 sce_gs_sync_path(s32, s32);
/* mp_upload_level_textures: Read transfer records relative to base. Upload indexed images and
   palettes first, then the specified number of high-byte textures. */
void mp_upload_level_textures(u8 *base, s32 count, s32 highCount, s32 *records) {
    u8 transfer[0x60];
    s32 start, highAddress, remaining, highRemaining;
    { TextureBases *layout = &mp_vram_layout_00286C80; start = layout->paletteBase; }
    mp_texture_cursor = start;
    mp_texture_allocation_base = start;
    if (count > 0) {
        s32 minimum = 1;
        remaining = count;
        do {
            u8 *pixels = base + records[3];
            s32 width = records[1] & 0xFFFF;
            s32 height = records[1] >> 16;
            s32 address = mp_texture_cursor;
            /* Format 0x13 uses one byte per texel with a minimum allocation of one block. */
            if (records[0] == 0x13) {
                s32 bufferWidth = width >> 6;
                s32 bytes;
                if (bufferWidth == 0) bufferWidth = minimum;
                ((F12C9A0_3947B0)sce_gs_set_def_load_image)(transfer, address >> 8, bufferWidth, 0x13, 0, 0, width, height);
                bytes = width * height;
                if (bytes <= 0xFF) bytes = 0x100;
                mp_texture_cursor += bytes;
            } else if (records[0] == 2) {
                ((F12C9A0_3947B0)sce_gs_set_def_load_image)(transfer, address >> 8, 1, 2, 0, 0, 0x10, 0x10);
                mp_texture_cursor += 0x200;
            } else if (records[0] == 0) {
                ((F12C9A0_3947B0)sce_gs_set_def_load_image)(transfer, address >> 8, 1, 0, 0, 0, 0x10, 0x10);
                mp_texture_cursor += 0x400;
            }
            func_001264E0(0);
            remaining--;
            records += 4;
            sce_gs_exec_load_image(transfer, pixels);
            sce_gs_sync_path(0, 0);
        } while (remaining != 0);
    }
    highAddress = mp_vram_layout_00286C80.pixelBase;
    mp_texture_allocation_base = mp_texture_cursor;
    if (highCount > 0) {
        highRemaining = highCount;
        do {
            s32 width = records[1] & 0xFFFF;
            s32 height = records[1] >> 16;
            u8 *pixels = base + records[2];
            s32 bufferWidth = width >> 6;
            if (bufferWidth == 0) bufferWidth = 1;
            ((F12C9A0_3947B0)sce_gs_set_def_load_image)(transfer, highAddress >> 8, bufferWidth, 0x1B, 0, 0, width, height);
            highRemaining--;
            records += 4;
            highAddress += width * height * 4;
            func_001264E0(0);
            sce_gs_exec_load_image(transfer, pixels);
            sce_gs_sync_path(0, 0);
        } while (highRemaining != 0);
    }
}
/* localdecomp:end mp_upload_level_textures */

/* localdecomp:start mp_patch_class_packets */
#include "vu0.h"
extern void mp_patch_texture_registers();
extern void mp_patch_cached_texture();
/* mp_patch_class_packets: Walk count draw packets. Remap local texture slots through the class
   map and patch each register block using descriptors or cached state. */
void mp_patch_class_packets(s32 *packets, u8 *textures, u8 *remap, s32 count) {
    s32 packetIndex, quadword, tailLength, length, index;
    s32 *registers, *nextPacket;
    s32 *packet = packets;
    for (packetIndex = 0; packetIndex < count; packetIndex++) {
        nextPacket = packet + 4;
        /* The upper half counts texture quadwords at the end of the packet. */
        tailLength = packet[1] >> 16;
        length = packet[1] & 0xFFFF;
        packet[1] = length;
        registers = (s32 *)((u8 *)packet[0] + ((length - tailLength) << 4));
        for (quadword = 0; quadword < tailLength; quadword += 4) {
            index = registers[8];
            if (index >= 0) index = remap[index];
            if (textures) {
                mp_patch_texture_registers(registers, textures + (index << 4), registers[0], registers[1], registers[4], registers[5], index);
            } else {
                mp_patch_cached_texture((unsigned long *)registers, registers[0], registers[1], registers[4], registers[5], index);
            }
            registers += 16;
        }
        packet = nextPacket;
    }
}
/* localdecomp:end mp_patch_class_packets */

LINKER_REMNANT("asm/mp_core/remnants", func_00287008);

/* localdecomp:start mp_relocate_moby_class */
extern unsigned long mp_cached_texture_registers[3];
extern void mp_patch_class_packets();
typedef int u128_394C58 __attribute__((mode(TI)));
typedef struct
{
  u8 p0[0xA];
  s16 paletteOffset;
  u8 pC[4];
} ClassTexture;
typedef struct
{
  u8 p0[0x20];
  s32 paletteBase;
} ClassVram;
typedef struct
{
  u8 p0[0x10];
  u8 trackCount;
  u8 p11[3];
  s32 localData;
  u8 p18[4];
  s32 tracks[1];
} ClassSequence;
typedef struct
{
  u8 firstSlot;
  u8 p1[0xB];
  s32 data;
} TextureGroup;
typedef struct
{
  s32 packets;
  u8 highCount;
  u8 lowCount;
  u8 metalCount;
  u8 metalStart;
  u8 jointCount;
  u8 reserved9;
  u8 reservedA;
  u8 paletteLayout;
  u8 sequenceCount;
  u8 pD[3];
  s32 auxiliaryData;
  s32 skeleton;
  s32 jointOffsets;
  s32 pointLists;
  s32 textureGroups;
  s32 scaleBits;
  s32 sounds;
  u8 bangleOffset;
  u8 p2D[0x1A];
  u8 defaultIndex;
  s32 sequences[1];
} ClassHeader;
extern ClassVram mp_vram_layout_00287010;
extern u8 mp_class_slots[];
extern s32 mp_class_texture_maps[];
/* mp_relocate_moby_class: Resolve offsets in the class data, including draw packets, joints and
   animation sequences. Apply the texture map and cache it for a nonnegative class id. */
void mp_relocate_moby_class(s32 classData, s32 textures, void *textureMap, s32 classId)
{
  ClassHeader *model = (ClassHeader *) classData;
  ClassTexture *descriptors = (ClassTexture *) textures;
  u8 *remap = textureMap;
  u32 packetCount;
  s32 index;
  packetCount = (model->highCount + model->lowCount) + model->metalCount;
  if (model->bangleOffset != 0)
  {
    packetCount += (((u8 *) model) + (model->bangleOffset << 4))[1];
  }
  if (model->packets != 0)
  {
    s32 *packet = (s32 *) (model->packets = ((s32) model) + model->packets);
    if (packetCount != 0)
    {
      u32 remaining = packetCount;
      do
      {
        packet[0] = packet[0] + ((s32) model);
        packet[2] = packet[2] + ((s32) model);
        packet += 4;
      }
      while (--remaining);
    }
  }
  if (model->auxiliaryData != 0)
  {
    model->auxiliaryData = ((s32) model) + model->auxiliaryData;
  }
  if (model->skeleton != 0)
  {
    model->skeleton = ((s32) model) + model->skeleton;
  }
  if (model->jointOffsets != 0)
  {
    model->jointOffsets = ((s32) model) + model->jointOffsets;
  }
  if (model->pointLists != 0)
  {
    s32 pointCount;
    model->pointLists = ((s32) model) + model->pointLists;
    pointCount = *((s32 *) model->pointLists);
    for (index = 0; index < pointCount; index++)
    {
      s32 *entry = (s32 *) ((index << 2) + model->pointLists);
      entry[1] = entry[1] + ((s32) model);
    }

  }
  if (model->textureGroups != 0)
  {
    TextureGroup *entry = (TextureGroup *) (model->textureGroups = ((s32) model) + model->textureGroups);
    for (;;)
    {
      u8 *slot = &entry->firstSlot;
      entry->data = entry->data + ((s32) model);
      /* A byte of 0xFF terminates each texture slot list. */
      if (*slot != 0xFF)
      {
        do
        {
          *slot = remap[*slot];
          slot++;
        }
        while ((*slot) != 0xFF);
      }
      if (entry->data < 0) break;
      entry++;
    }
  }
  if (model->paletteLayout != 0)
  {
    s32 paletteCount = model->paletteLayout >> 4;
    u16 *paletteBlocks = (u16 *) ((model->textureGroups - (((model->paletteLayout & 0xF) * paletteCount) * 1024)) - 0x10);
    s32 paletteIndex;
    for (paletteIndex = 0; paletteIndex < paletteCount; paletteIndex++)
    {
      if (descriptors != 0)
      {
        s32 block = descriptors[remap[paletteIndex]].paletteOffset + (mp_vram_layout_00287010.paletteBase >> 8);
        paletteBlocks[paletteIndex] = block;
      }
      else
      {
        paletteBlocks[paletteIndex] = (mp_cached_texture_registers[remap[paletteIndex] * 3] >> 37) & 0x3FFF;
      }
    }
  }
  if (model->sounds != 0)
  {
    model->sounds = ((s32) model) + model->sounds;
  }
  for (index = 0; index < model->sequenceCount; index++)
  {
    if (model->sequences[index] != 0)
    {
      ClassSequence *sequence = (ClassSequence *) (((s32) model) + model->sequences[index]);
      s32 paletteIndex;
      model->sequences[index] = (s32) sequence;
      if (model->jointCount == 0)
      {
        if (sequence->trackCount >= 2)
        {
          sequence->trackCount = 1;
        }
      }
      if (sequence->localData != 0)
      {
        sequence->localData = ((s32) sequence) + sequence->localData;
      }
      for (paletteIndex = 0; paletteIndex < sequence->trackCount; paletteIndex++)
      {
        sequence->tracks[paletteIndex] = ((s32) model) + sequence->tracks[paletteIndex];
      }

    }
  }

  if (classId >= 0)
  {
    *(((u128_394C58 *) mp_class_texture_maps) + (*(mp_class_slots + classId))) = *((u128_394C58 *) remap);
  }
  if (model->packets != 0)
  {
    mp_patch_class_packets((s32 *)model->packets, (u8 *)textures, remap, packetCount);
  }
  if (model->defaultIndex == 0xFF)
  {
    model->defaultIndex = 0;
  }
}
/* localdecomp:end mp_relocate_moby_class */

/* localdecomp:start mp_register_moby_class */
extern void mp_relocate_moby_class(s32, s32, void *, s32);
extern int mp_moby_class_count;
extern int mp_missing_class_count;
extern unsigned char mp_class_slots_00287330[];
extern short mp_moby_class_ids[];
extern char *mp_moby_classes[];
extern int mp_moby_class_limits[];
extern void mp_register_moby_class_data(int, int);

/* mp_register_moby_class: Register the class id and relocate the model using its textures and
   slot map. A null model reserves an id in the missing-class list. */
void mp_register_moby_class(char *model, s32 textures, void *textureMap, s32 classId)
{
    if (model == 0) {
        mp_register_moby_class_data(classId, 1);
        mp_class_slots_00287330[classId] = *(unsigned char *)&mp_missing_class_count;
        mp_missing_class_count = mp_missing_class_count + 1;
    } else {
        mp_moby_class_ids[mp_moby_class_count] = classId;
        mp_class_slots_00287330[classId] = *(unsigned char *)&mp_moby_class_count;
        mp_moby_classes[mp_moby_class_count] = model;
        mp_moby_class_limits[mp_moby_class_count] = (unsigned char)model[0x2D] << 10;
        if ((unsigned char)model[0x2D] == 255)
            mp_moby_class_limits[mp_moby_class_count] = 0x100000;
        mp_relocate_moby_class((s32)model, textures, textureMap, classId);
        mp_register_moby_class_data(classId, 0);
        ++mp_moby_class_count;
    }
}
/* localdecomp:end mp_register_moby_class */

LINKER_REMNANT("asm/mp_core/remnants", func_00287440);

/* localdecomp:start mp_patch_level_geometry */
typedef struct
{
  u8 p0[0x20];
  s32 paletteBase;
} GeometryVram;
extern GeometryVram mp_vram_layout_00287448;
#include "vu0.h"
typedef struct { u8 p0[4]; s16 width; s16 height; s16 mipCount; s16 palette; s16 mip2; s16 mip3; } GeometryTexture;
typedef struct { u8 p0[0x10]; s32 data; u8 p14[8]; u16 registerOffset; u8 p1E[0xA]; u8 packetCount; u8 p29[0x17]; } GeometryRecord;
extern s32 mp_geometry_count;
extern f32 mp_geometry_base_distance;
extern f32 mp_geometry_distances[];
extern s32 D_0024D058 __attribute__((section(".data")));
extern GeometryRecord *mp_geometry_records;
extern void mp_update_geometry_projection(void);
/* mp_patch_level_geometry: Relocate the geometry records from header and derive distance
   thresholds. Use the texture table to fill each 80-byte register block. */
void mp_patch_level_geometry(s32 *header, GeometryTexture *textures)
{
    s32 recordIndex, packetIndex, count, fixup;
    GeometryRecord *records;
    f32 distance;
    mp_geometry_count = header[1];
    distance = ((f32 *)header)[2];
    mp_geometry_base_distance = distance;
    D_0024D058 = header[3];
    mp_geometry_distances[0] = distance * 6.0f;
    mp_geometry_distances[1] = distance * 4.0f;
    mp_geometry_distances[2] = distance + distance;
    mp_update_geometry_projection();
    records = (GeometryRecord *)((u8 *)header + header[0]);
    mp_geometry_records = records;
    count = mp_geometry_count;
    for (fixup = 0; fixup < count; fixup++) {
        records[fixup].data = (s32)records + records[fixup].data;
    }
    for (recordIndex = 0; recordIndex < mp_geometry_count; recordIndex++) {
        for (packetIndex = 0; packetIndex < mp_geometry_records[recordIndex].packetCount; packetIndex++) {
            unsigned long *packet = (unsigned long *)(mp_geometry_records[recordIndex].data + mp_geometry_records[recordIndex].registerOffset + packetIndex * 0x50);
            s32 blockBase = mp_vram_layout_00287448.paletteBase >> 8;
            s32 index = ((s32 *)packet)[0];
            s32 lodBias = ((s32 *)packet)[4];
            s32 minFilter = ((s32 *)packet)[5];
            s32 wrapU = ((s32 *)packet)[8];
            s32 wrapV = ((s32 *)packet)[9];
            GeometryTexture *texture = &textures[index];
            s32 width = texture->width;
            s32 height = texture->height;
            s32 mipCount = texture->mipCount;
            s32 palette = texture->palette + blockBase;
            s32 mip2 = texture->mip2 + blockBase;
            s32 mip3 = texture->mip3 + blockBase;
            s32 widthLeadingBits, heightLeadingBits;
            widthLeadingBits = plzcw_asm(width);
            heightLeadingBits = plzcw_asm(height);
            /* TEX0: TBW, PSM 0x13, TW, TH, TCC, CBP, CLD 4 */
            *packet = ((unsigned long)((width >> 6) > 0 ? (width >> 6) : 1) << 14) | ((unsigned long)0x13 << 20) |
                  ((unsigned long)(30 - widthLeadingBits) << 26) | ((unsigned long)(30 - heightLeadingBits) << 30) | ((unsigned long)1 << 34) |
                  ((unsigned long)palette << 37) | ((unsigned long)4 << 61);
            packet += 2;
            /* TEX1: MXL, MMAG, MMIN, K */
            *packet = ((unsigned long)(mipCount - 1) << 2) | ((unsigned long)1 << 5) | ((long)minFilter << 6) | ((long)lodBias << 32);
            packet += 2;
            *packet = wrapU | ((long)wrapV << 2) | ((long)index << 24);
            packet += 2;
            /* MIPTBP1: TBW1, TBP2, TBW2, TBP3, TBW3 */
            *packet = ((unsigned long)((width >> 7) > 0 ? (width >> 7) : 1) << 14) | ((unsigned long)mip2 << 20) |
                  ((unsigned long)1 << 34) | ((unsigned long)mip3 << 40) | ((unsigned long)1 << 54);
            packet[2] = 0;
        }
    }
}
/* localdecomp:end mp_patch_level_geometry */

LINKER_REMNANT("asm/mp_core/remnants", func_00287710);
