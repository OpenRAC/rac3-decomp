#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/archive_chunk_decompress.h"
#include "structs/frontbin_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/render_types.h"
#include "structs/shared_types.h"
#include "structs/system_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern unsigned long preset_texture_table[3];
extern void moby_class_relocate(s32, s32, void *, s32);
extern void archive_chunk_decompress();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003990F0 */
/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
typedef struct {
    /* 0x00 */ s32 a, b;
} P_3936A8_ff;
typedef struct {
    /* 0x00 */ s32 a, b, c, d;
} E_00393A18_ff;
typedef struct {
    /* 0x0000 */ u8 unk_00[0x1EB4];
    /* 0x1EB4 */ s32 unk_1EB4;
    /* 0x1EB8 */ E_00393A18_ff e[1];
} S_160C40_00393A18_ff;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ s32 unk_24;
} S_1A1ED0_00393A18_ff;
typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} E_393C98_ff;
typedef struct { u8 unk_00[0x18]; s32 unk_18; u8 p1c[0x1C]; unsigned long unk_38; } S_16C580_00393DC8_f;
typedef struct { u8 unk_00[0x1284]; s32 unk_1284; u8 p1[0xAD8]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393DC8_f;
typedef struct { u8 unk_00[0x30]; s32 unk_30; u8 unk_34[4]; unsigned long unk_38; } S_16C580_00393E90_ff;
typedef struct { u8 unk_00[0x1284]; s32 unk_1284; u8 p1[0xAF0]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393E90_ff;
typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 p1c[0x10];
    /* 0x2C */ s32 unk_2C;
} S_1A1ED0_00393E90_ff;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} Q_94060_f;

typedef struct {
    /* 0x00 */ s32 off;
    /* 0x04 */ s32 unk_04;
} E_394300_f;
typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ E_394300_f e[1];
} H_394300_f;
typedef struct {
    /* 0x00 */ u8 pad[0x74];
    /* 0x74 */ s32 arr[1];
} G_394300_f;
extern H_394300_f *front_level_archive_f;
extern G_394300_f *D_001D9EA0_f;
void wad_decompress(u8 *, u32);
/* Decompresses entry index + 1 of the level archive to dest, rounded up to 16 bytes (skipped
   when dest is 0), and clears the word kept for that index. */
void archive_chunk_decompress(s32 index, u32 dest) {
    H_394300_f *archive;
    dest = (dest + 15) & 0xFFFFFFF0;
    if (dest) {
        archive = front_level_archive_f;
        wad_decompress((u8 *)(archive->e[index + 1].off + (s32)archive), dest);
    }
    D_001D9EA0_f->arr[index] = 0;
}
/* localdecomp:end func_003990F0 */

/* localdecomp:start func_00399158 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 tbp;
    /* 0x04 */ s16 width;
    /* 0x06 */ s16 height;
    /* 0x08 */ s16 mip_count;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
} VramTextureEntry;
extern struct FrontVramLayout front_vram_layout_00399158;
extern unsigned long texture_preset_minus2[];
extern unsigned long texture_preset_minus3[];

/* Writes the GS register values for one texture (TEX1, CLAMP, TEX0 and MIPTBP1) into packet. A
   tex_index of 0 or more uses the texture entry's VRAM layout; -2 and -3 use preset TEX0/MIPTBP1
   pairs, and -1 a fixed TEX0. */
void texture_write_gs_regs(unsigned long *packet, VramTextureEntry *tex, s32 lod_k, s32 min_filter, s32 wrap_s, s32 wrap_t, s32 tex_index) {
    s32 vram_block = front_vram_layout_00399158.unk_20;
    s32 mip_count = tex->mip_count;
    s32 width = tex->width;
    s32 height = tex->height;
    s32 hC = tex->unk_0C;
    s32 hA = tex->unk_0A;
    s32 hE = tex->unk_0E;
    s32 tw, th, buffer_width, mip_buffer_width;
    s32 mip3_block, clut_block, mip2_block;
    vram_block >>= 8;
    mip3_block = hE + vram_block;
    mip2_block = hC + vram_block;
    clut_block = hA + vram_block;
    buffer_width = width >> 6;
    if (buffer_width <= 0) buffer_width = 1;
    mip_buffer_width = width >> 7;
    if (mip_buffer_width <= 0) mip_buffer_width = 1;
    tw = 30 - plzcw_asm(width);
    th = 30 - plzcw_asm(height);
    if (tex_index >= 0) {
        if (mip_count == 0) {
            s32 tbp = tex->tbp;
            tbp = (front_vram_layout_00399158.high_vram + tbp * 4) >> 8;
            packet[0] = ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) | ((unsigned long)lod_k << 32);
            packet += 2;
            packet[0] = (unsigned long)wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
            packet += 2;
            packet[0] = (unsigned long)tbp | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20) | ((unsigned long)tw << 26)
                 | ((unsigned long)th << 30) | ((unsigned long)1 << 34) | ((unsigned long)clut_block << 37) | ((unsigned long)4 << 61);
            packet[2] = ((unsigned long)1 << 14) | ((unsigned long)1 << 34) | ((unsigned long)1 << 54);
        } else {
            packet[0] = ((unsigned long)(mip_count - 1) << 2) | ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) | ((unsigned long)lod_k << 32);
            packet += 2;
            packet[0] = (unsigned long)wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
            packet += 2;
            packet[0] = ((unsigned long)buffer_width << 14) | ((unsigned long)0x13 << 20) | ((unsigned long)tw << 26)
                 | ((unsigned long)th << 30) | ((unsigned long)1 << 34) | ((unsigned long)clut_block << 37) | ((unsigned long)4 << 61);
            packet[2] = ((unsigned long)mip_buffer_width << 14) | ((unsigned long)mip2_block << 20) | ((unsigned long)1 << 34)
                 | ((unsigned long)mip3_block << 40) | ((unsigned long)1 << 54);
        }
    } else if (tex_index < -1) {
        unsigned long *preset = texture_preset_minus2;
        if (tex_index == -3) preset = texture_preset_minus3;
        packet[0] = (((unsigned long)min_filter << 6) | 0x20) | ((unsigned long)lod_k << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = preset[0];
        packet[2] = preset[2];
    } else {
        packet[0] = (((unsigned long)min_filter << 6) | 0x20) | ((unsigned long)lod_k << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = 0x80000004CC007FFBUL;
        packet[2] = 0;
    }
}
/* localdecomp:end func_00399158 */

/* localdecomp:start func_00399450 */
/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern unsigned long preset_texture_table_fff[3];
typedef struct { u8 unk_00[0x1284]; s32 unk_1284; u8 p1[0xAD8]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393DC8_ff;
typedef struct { u8 unk_00[0x1284]; s32 unk_1284; u8 p1[0xAF0]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393E90_fff;
void func_003A0B60(u8 *, u32);

extern unsigned long texture_preset_minus2_f[];
extern unsigned long texture_preset_minus3_f[];
/* Like `texture_write_gs_regs`, but takes TEX0, MIPTBP1 and the mip level bits from the preset table
   `preset_texture_table` (three words per texture) and not from a texture entry. */
void texture_write_preset_gs_regs(unsigned long *packet, s32 lod_k, s32 min_filter, s32 wrap_s, s32 wrap_t, s32 tex_index) {
    unsigned long tex0 = preset_texture_table_fff[tex_index * 3];
    unsigned long tex1_bits = preset_texture_table_fff[tex_index * 3 + 1];
    unsigned long miptbp = preset_texture_table_fff[tex_index * 3 + 2];
    if (tex_index >= 0) {
        packet[0] = (((tex1_bits & 0x1C) | 0x20) | ((unsigned long)min_filter << 6)) | ((unsigned long)lod_k << 32);
        packet += 2;
        packet[0] = wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
        packet += 2;
        packet[0] = tex0;
        packet[2] = miptbp;
        return;
    }
    if (tex_index < -1) {
        unsigned long *preset = texture_preset_minus2_f;
        if (tex_index == -3) preset = texture_preset_minus3_f;
        packet[0] = (((unsigned long)min_filter << 6) | 0x20) | ((unsigned long)lod_k << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = preset[0];
        packet[2] = preset[2];
    } else {
        packet[0] = (((unsigned long)min_filter << 6) | 0x20) | ((unsigned long)lod_k << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = 0x80000004CC007FFBUL;
        packet[2] = 0;
    }
}
/* localdecomp:end func_00399450 */

extern struct FrontVramLayout front_vram_layout_003995A0;
extern s32 front_vram_next_free;
extern s32 front_vram_free_start;
extern void sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
typedef s32 (*F12C9A0_3947B0)(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
/* localdecomp:start func_003995A0 */
/* Uploads textures from base to GS memory: first image_count entries (8-bit, 16-bit or 32-bit,
   chosen by the entry's pixel format) at consecutive blocks, then indexed_count PSMT8H images
   from a second VRAM base. Each entry is four words: format, height << 16 | width and two data
   offsets. */
void textures_upload_to_gs(u8 *base, s32 image_count, s32 indexed_count, s32 *entry) {
    u8 buf[0x60];
    s32 vram_start, high_vram, i, j;
    { struct FrontVramLayout *g = &front_vram_layout_003995A0; vram_start = g->unk_20; }
    front_vram_next_free = vram_start;
    front_vram_free_start = vram_start;
    if (image_count > 0) {
        s32 one = 1;
        i = image_count;
        do {
            u8 *pixels = base + entry[3];
            s32 width = entry[1] & 0xFFFF;
            s32 height = entry[1] >> 16;
            s32 vram_addr = front_vram_next_free;
            if (entry[0] == 0x13) {
                s32 t = width >> 6;
                s32 size;
                if (t == 0) t = one;
                ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, vram_addr >> 8, t, 0x13, 0, 0, width, height);
                size = width * height;
                if (size <= 0xFF) size = 0x100;
                front_vram_next_free += size;
            } else if (entry[0] == 2) {
                ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, vram_addr >> 8, 1, 2, 0, 0, 0x10, 0x10);
                front_vram_next_free += 0x200;
            } else if (entry[0] == 0) {
                ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, vram_addr >> 8, 1, 0, 0, 0, 0x10, 0x10);
                front_vram_next_free += 0x400;
            }
            flush_cache_syscall(0);
            i--;
            entry += 4;
            sceGsExecLoadImage(buf, pixels);
            WaitGsPathsIdle(0, 0);
        } while (i != 0);
    }
    high_vram = front_vram_layout_003995A0.high_vram;
    front_vram_free_start = front_vram_next_free;
    if (indexed_count > 0) {
        j = indexed_count;
        do {
            s32 width = entry[1] & 0xFFFF;
            s32 height = entry[1] >> 16;
            u8 *pixels = base + entry[2];
            s32 t = width >> 6;
            if (t == 0) t = 1;
            ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, high_vram >> 8, t, 0x1B, 0, 0, width, height);
            j--;
            entry += 4;
            high_vram += width * height * 4;
            flush_cache_syscall(0);
            sceGsExecLoadImage(buf, pixels);
            WaitGsPathsIdle(0, 0);
        } while (j != 0);
    }
}
/* localdecomp:end func_003995A0 */

/* localdecomp:start func_00399810 */
extern void texture_write_gs_regs();
extern void texture_write_preset_gs_regs();
/* Walks group_count groups of texture register blocks and rebuilds each block's GS registers,
   after mapping its texture index through remap. Uses the texture entries when given, otherwise
   the preset table. */
void texture_packets_setup(s32 *groups, u8 *textures, u8 *remap, s32 group_count) {
    s32 i, j, block_count, first_count, tex_index;
    s32 *block, *next_group;
    s32 *group = groups;
    for (i = 0; i < group_count; i++) {
        next_group = group + 4;
        block_count = group[1] >> 16;
        first_count = group[1] & 0xFFFF;
        group[1] = first_count;
        block = (s32 *)((u8 *)group[0] + ((first_count - block_count) << 4));
        for (j = 0; j < block_count; j += 4) {
            tex_index = block[8];
            if (tex_index >= 0) tex_index = remap[tex_index];
            if (textures) {
                texture_write_gs_regs(block, textures + (tex_index << 4), block[0], block[1], block[4], block[5], tex_index);
            } else {
                texture_write_preset_gs_regs((unsigned long *)block, block[0], block[1], block[4], block[5], tex_index);
            }
            block += 16;
        }
        group = next_group;
    }
}
/* localdecomp:end func_00399810 */

/* localdecomp:start func_00399928 */
extern struct MemoryRegions memory_regions;
extern void texture_packets_setup();
/* Turns the offsets in an armor model into pointers, remaps its texture index bytes through
   texture_remap (each list ends with 0xFF) and builds its texture registers. */
void armor_relocate(struct ArmorRelocateModel2 *model, s32 textures, u8 *texture_remap) {
    s32 part_count, i;
    s32 *parts, *part, *list, *first_list;
    u8 *slot;
    part_count = model->unk_00 + model->unk_01 + model->unk_02;
    parts = (s32 *)((u8 *)model + model->unk_04);
    first_list = (s32 *)((u8 *)model + model->unk_08);
    part = parts;
    for (i = 0; i < part_count; i++) {
        if (part[0] < memory_regions.unk_08) {
            part[0] = part[0] + (s32)model;
            part[2] = part[2] + (s32)model;
        }
        part += 4;
    }
    list = first_list;
    for (;;) {
        list[3] = list[3] + (s32)model;
        slot = (u8 *)list;
        if (*slot != 0xFF) {
            do {
                *slot = texture_remap[*slot];
                slot++;
            } while (*slot != 0xFF);
        }
        if (list[3] < 0) break;
        list += 4;
    }
    texture_packets_setup(parts, textures, texture_remap, part_count);
}
/* localdecomp:end func_00399928 */

/* localdecomp:start func_00399A08 */
/* Fills dest from a model header: copies its first four bytes to dest+4 and stores pointers to
   the two tables at the header's offsets +4 and +8. */
void armor_attach(struct ArmorAttachDest2 *dest, struct ArmorAttachModel2 *model) {
    dest->unk_04 = model->unk_00;
    dest->unk_05 = model->unk_01;
    dest->unk_06 = model->unk_02;
    dest->unk_07 = model->unk_03;
    dest->unk_00 = (u8 *)model + model->unk_04;
    dest->unk_20 = (u8 *)model + model->unk_08;
}
/* localdecomp:end func_00399A08 */

/* localdecomp:start func_00399A48 */
typedef struct 
{
  u8 unk_00[0xA];
  s16 unk_0A;
  u8 unk_0C[4];
} T_394C58;
typedef struct 
{
  u8 unk_00[0x10];
  u8 unk_10;
  u8 unk_11[3];
  s32 unk_14;
  u8 unk_18[4];
  s32 unk_1C[1];
} MobyClassSequence;
typedef struct 
{
  u8 unk_00;
  u8 unk_01[0xB];
  s32 unk_0C;
} MobyTextureList;
typedef struct 
{
  s32 groups;
  u8 unk_04;
  u8 unk_05;
  u8 unk_06;
  u8 unk_07;
  u8 unk_08;
  u8 unk_09;
  u8 unk_0A;
  u8 unk_0B;
  u8 unk_0C;
  u8 unk_0D[3];
  s32 unk_10;
  s32 unk_14;
  s32 unk_18;
  s32 unk_1C;
  s32 unk_20;
  s32 unk_24;
  s32 unk_28;
  u8 unk_2C;
  u8 unk_2D[0x1A];
  u8 unk_47;
  s32 unk_48[1];
} MobyClassHeader;
extern struct FrontVramLayout front_vram_layout_00399A48;
extern u8 moby_class_index_by_id[];
extern s32 moby_class_texture_remaps[];
/* Prepares a loaded moby class: turns its offsets (packets, tables, animation sequences) into
   pointers, remaps its texture indices through remap, writes the CLUT block numbers it needs and
   builds its texture registers. class_id of 0 or more also stores the class's 16-byte remap. */
void moby_class_relocate(s32 class_addr, s32 textures, void *remap, s32 class_id)
{
  MobyClassHeader *moby_class = (MobyClassHeader *) class_addr;
  T_394C58 *tbl = (T_394C58 *) textures;
  u8 *remap_bytes = remap;
  u32 packet_count;
  s32 i;
  packet_count = (moby_class->unk_04 + moby_class->unk_05) + moby_class->unk_06;
  if (moby_class->unk_2C != 0)
  {
    packet_count += (((u8 *) moby_class) + (moby_class->unk_2C << 4))[1];
  }
  if (moby_class->groups != 0)
  {
    s32 *q = (s32 *) (moby_class->groups = ((s32) moby_class) + moby_class->groups);
    if (packet_count != 0)
    {
      u32 k0 = packet_count;
      do
      {
        q[0] = q[0] + ((s32) moby_class);
        q[2] = q[2] + ((s32) moby_class);
        q += 4;
      }
      while (--k0);
    }
  }
  if (moby_class->unk_10 != 0)
  {
    moby_class->unk_10 = ((s32) moby_class) + moby_class->unk_10;
  }
  if (moby_class->unk_14 != 0)
  {
    moby_class->unk_14 = ((s32) moby_class) + moby_class->unk_14;
  }
  if (moby_class->unk_18 != 0)
  {
    moby_class->unk_18 = ((s32) moby_class) + moby_class->unk_18;
  }
  if (moby_class->unk_1C != 0)
  {
    s32 m;
    moby_class->unk_1C = ((s32) moby_class) + moby_class->unk_1C;
    m = *((s32 *) moby_class->unk_1C);
    for (i = 0; i < m; i++)
    {
      s32 *e = (s32 *) ((i << 2) + moby_class->unk_1C);
      e[1] = e[1] + ((s32) moby_class);
    }

  }
  if (moby_class->unk_20 != 0)
  {
    MobyTextureList *e = (MobyTextureList *) (moby_class->unk_20 = ((s32) moby_class) + moby_class->unk_20);
    for (;;)
    {
      u8 *s = &e->unk_00;
      e->unk_0C = e->unk_0C + ((s32) moby_class);
      if (*s != 0xFF)
      {
        do
        {
          *s = remap_bytes[*s];
          s++;
        }
        while ((*s) != 0xFF);
      }
      if (e->unk_0C < 0) break;
      e++;
    }
  }
  if (moby_class->unk_0B != 0)
  {
    s32 hi = moby_class->unk_0B >> 4;
    u16 *clut_blocks = (u16 *) ((moby_class->unk_20 - (((moby_class->unk_0B & 0xF) * hi) * 1024)) - 0x10);
    s32 j;
    for (j = 0; j < hi; j++)
    {
      if (tbl != 0)
      {
        s32 t = tbl[remap_bytes[j]].unk_0A + (front_vram_layout_00399A48.unk_20 >> 8);
        clut_blocks[j] = t;
      }
      else
      {
        clut_blocks[j] = (preset_texture_table[remap_bytes[j] * 3] >> 37) & 0x3FFF;
      }
    }
  }
  if (moby_class->unk_28 != 0)
  {
    moby_class->unk_28 = ((s32) moby_class) + moby_class->unk_28;
  }
  /* Animation sequences: each offset becomes a pointer, as do the pointers inside the sequence. */
  for (i = 0; i < moby_class->unk_0C; i++)
  {
    if (moby_class->unk_48[i] != 0)
    {
      MobyClassSequence *sequence = (MobyClassSequence *) (((s32) moby_class) + moby_class->unk_48[i]);
      s32 j;
      moby_class->unk_48[i] = (s32) sequence;
      if (moby_class->unk_08 == 0)
      {
        if (sequence->unk_10 >= 2)
        {
          sequence->unk_10 = 1;
        }
      }
      if (sequence->unk_14 != 0)
      {
        sequence->unk_14 = ((s32) sequence) + sequence->unk_14;
      }
      for (j = 0; j < sequence->unk_10; j++)
      {
        sequence->unk_1C[j] = ((s32) moby_class) + sequence->unk_1C[j];
      }

    }
  }

  if (class_id >= 0)
  {
    *(((vu0_q *) moby_class_texture_remaps) + (*(moby_class_index_by_id + class_id))) = *((vu0_q *) remap_bytes);
  }
  if (moby_class->groups != 0)
  {
    texture_packets_setup((s32 *)moby_class->groups, (u8 *)textures, remap_bytes, packet_count);
  }
  if (moby_class->unk_47 == 0xFF)
  {
    moby_class->unk_47 = 0;
  }
}
/* localdecomp:end func_00399A48 */

extern s16 moby_class_ids[];
extern s32 D_002DDC30[];
extern s32 moby_class_count;
extern s32 empty_moby_class_count;
extern void moby_class_set_update();
/* localdecomp:start func_00399D68 */
extern int moby_class_count;
extern int empty_moby_class_count;
extern unsigned char moby_class_index_by_id[];
extern short moby_class_ids[];
extern char *moby_class_table[];
extern int D_002DDC30[];
extern void moby_class_set_update(int, int);


/* Registers a moby class under class_id. With no class data it only gives the id the next
   empty-class number; otherwise it adds the class to the loaded-class tables and relocates it. */
void moby_class_register(char *class_data, s32 textures, void *remap, s32 class_id)
{
    if (class_data == 0) {
        moby_class_set_update(class_id, 1);
        moby_class_index_by_id[class_id] = *(unsigned char *)&empty_moby_class_count;
        empty_moby_class_count = empty_moby_class_count + 1;
    } else {
        moby_class_ids[moby_class_count] = class_id;
        moby_class_index_by_id[class_id] = *(unsigned char *)&moby_class_count;
        moby_class_table[moby_class_count] = class_data;
        D_002DDC30[moby_class_count] = (unsigned char)class_data[0x2D] << 10;
        if ((unsigned char)class_data[0x2D] == 255)
            D_002DDC30[moby_class_count] = 0x100000;
        moby_class_relocate((s32)class_data, textures, remap, class_id);
        moby_class_set_update(class_id, 0);
        ++moby_class_count;
    }
}
/* localdecomp:end func_00399D68 */

LINKER_REMNANT("asm/remnants", func_00399E78);

/* localdecomp:start func_00399E80 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 w;
    /* 0x04 */ s32 unk_04[3];
    /* 0x10 */ s32 lod_k;
    /* 0x14 */ s32 min_filter;
    /* 0x18 */ s32 unk_18[2];
    /* 0x20 */ s32 wrap_s;
    /* 0x24 */ s32 wrap_t;
} TexPacketParams;
extern struct FrontVramLayout front_vram_layout_00399E80;
extern TfragRecord *tex_packet_records;
extern s32 tex_packet_record_count;
extern f32 tex_packet_table_scale;
extern f32 tex_packet_scale_multiples[];
extern s32 D_0022CC68[];
extern void tfrag_build_distance_blend_table(void);

/* Loads a table of records that trails the header: stores the count, a scale with its 6x, 4x and
   2x multiples and one more word, turns each record's offset into a pointer, then builds the GS
   texture registers of every 0x50-byte packet the records own. */
void screen_tex_table_load(s32 *header, u8 *textures) {
    TfragRecord *records;
    s32 i, j, n;
    f32 scale;
    tex_packet_record_count = header[1];
    scale = *(f32 *)&header[2];
    tex_packet_table_scale = scale;
    D_0022CC68[0] = header[3];
    tex_packet_scale_multiples[0] = scale * 6.0f;
    tex_packet_scale_multiples[1] = scale * 4.0f;
    tex_packet_scale_multiples[2] = scale + scale;
    tfrag_build_distance_blend_table();
    records = (TfragRecord *)((u8 *)header + header[0]);
    tex_packet_records = records;
    for (n = 0; n < tex_packet_record_count; n++) {
        records[n].unk_10 = (s32)records + records[n].unk_10;
    }
    for (i = 0; i < tex_packet_record_count; i++) {
        for (j = 0; j < tex_packet_records[i].unk_28; j++) {
            unsigned long *packet = (unsigned long *)(tex_packet_records[i].unk_10 + tex_packet_records[i].unk_1C + j * 0x50);
            TexPacketParams *params = (TexPacketParams *)packet;
            s32 vram_block = front_vram_layout_00399E80.unk_20 >> 8;
            s32 tex_index = params->w;
            TfragTextureEntry *tex = (TfragTextureEntry *)(textures + (tex_index << 4));
            s32 lod_k = params->lod_k;
            s32 min_filter = params->min_filter;
            s32 wrap_s = params->wrap_s;
            s32 wrap_t = params->wrap_t;
            s32 mip_count = tex->mip_count;
            s32 width = tex->width;
            s32 mip3_block = tex->unk_0E + vram_block;
            s32 mip2_block = tex->unk_0C + vram_block;
            s32 clut_block = tex->unk_0A + vram_block;
            s32 tw, th, buffer_width, mip_buffer_width;
            mip_buffer_width = width >> 7;
            if (mip_buffer_width <= 0) mip_buffer_width = 1;
            buffer_width = width >> 6;
            if (buffer_width <= 0) buffer_width = 1;
            th = 30 - plzcw_asm((s32)tex->unk_06);
            tw = 30 - plzcw_asm(width);
            /* The register parameters were read from the packet before these writes overwrite
               it: TEX0, TEX1, CLAMP, then MIPTBP1. */
            packet[0] = (unsigned long)0 | ((unsigned long)buffer_width << 14) | ((unsigned long)0x13 << 20) | ((unsigned long)tw << 26)
                 | ((unsigned long)th << 30) | ((unsigned long)1 << 34) | ((unsigned long)clut_block << 37) | ((unsigned long)4 << 61);
            packet += 2;
            packet[0] = 0 | ((unsigned long)(mip_count - 1) << 2) | ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) | ((unsigned long)lod_k << 32);
            packet += 2;
            packet[0] = (unsigned long)wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
            packet += 2;
            packet[2] = 0;
            packet[0] = 0 | ((unsigned long)mip_buffer_width << 14) | ((unsigned long)mip2_block << 20) | ((unsigned long)1 << 34)
                | ((unsigned long)mip3_block << 40) | ((unsigned long)1 << 54);
        }
    }
}
/* localdecomp:end func_00399E80 */

LINKER_REMNANT("asm/remnants", func_0039A148);

extern struct DiscToc disc_toc;
extern s32 *front_level_archive_0039A150;
extern u8 main_memory_top[];
extern s32 disc_read_blocking();
/* localdecomp:start func_0039A150 */
/* Places the level archive header just below the top of memory, sets its first word to 0x60 (the
   offset of the data) and starts reading the data from disc after it. Returns 1. */
s32 hud_archive_load_start(void)
{
    struct DiscToc *toc = &disc_toc;
    s32 *archive = (s32 *)((s32)(main_memory_top - (((toc->unk_66C << 11) + 0x1057) & 0xFFFFF000)) & -16);
    front_level_archive_0039A150 = archive;
    *archive = 0x60;
    disc_read_blocking((u8 *)front_level_archive_0039A150 + *front_level_archive_0039A150, toc->unk_668 + toc->base_64C, toc->unk_66C);
    return 1;
}
/* localdecomp:end func_0039A150 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/remnants", func_0039A1D8);

extern struct DiscToc disc_toc_0039A1E0;
extern SoundBankStatus sound_slots_base[];
extern s32 free_memory_end[];
extern s32 archive_load_stall_frames;
extern s32 archive_load_spindle_fallback;
extern s32 disc_read_spindle_mode;
extern s32 transition_load_progress;
extern s32 transition_load_started;
extern s32 level_archive_extra_block;
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern s32 snd_CheckLoadInProgress(s32);
extern s32 CdStopRead(void);
extern s32 sce_cd_get_error(void);
extern void pads_queue_sound_command_51(void);
extern void sound_bank_load_global(void);
extern void sound_bank_load_entry(s32);
extern void snd_queue_command_08(void);
/* localdecomp:start func_0039A1E0 */
/* Advances the background load of the level archive one step per call (step number in
   `transition_load_progress`: two disc reads, then the set-up calls). Returns 1 when everything has finished,
   else 0. */
s32 transition_load_step(void) {
    func_13CA28();
    snd_Pump();
    if (snd_CheckLoadInProgress(1) != 0) {
        archive_load_stall_frames++;
        if (disc_read_spindle_mode != 1) return 0;
        if (archive_load_stall_frames < 0x2D1) return 0;
        archive_load_spindle_fallback = disc_read_spindle_mode;
        disc_read_spindle_mode = 0;
        if (transition_load_progress < 3) transition_load_progress--;
        CdStopRead();
        return 0;
    }
    if (sce_cd_get_error() != 0) {
        if (archive_load_spindle_fallback == 0) {
            archive_load_spindle_fallback = 1;
            disc_read_spindle_mode = 0;
            if (transition_load_progress < 3) transition_load_progress--;
        }
    }
    switch (transition_load_progress) {
    case 0: {
        struct DiscToc *toc = &disc_toc_0039A1E0;
        u32 m = 0xFFFFF000;
        s32 a, x, c;
        x = ((toc->unk_79C4 << 11) + 0xFFF) & m;
        a = free_memory_end[0] - x;
        level_archive_extra_block = a;
        x = ((toc->unk_79B4 << 11) + 0xFFF) & m;
        c = a - x;
        /* `front_level_archive` by address: as a declared scalar, reorg moves this store into the b delay slot */
        *(s32 *)0x1D4B50 = c;
        disc_read_blocking(c, toc->unk_79B0 + toc->unk_79A4, toc->unk_79B4);
        transition_load_progress++;
        break;
    }
    case 1: {
        struct DiscToc *toc = &disc_toc_0039A1E0;
        disc_read_blocking(level_archive_extra_block, toc->unk_79C0 + toc->unk_79A4, toc->unk_79C4);
        transition_load_progress++;
        break;
    }
    case 2:
        if (transition_load_started != 0) return 0;
        pads_queue_sound_command_51();
        sound_bank_load_global();
        transition_load_progress++;
        break;
    case 3:
        snd_Pump();
        if (sound_slots_base[0].unk_90 == 0xFFFFFFFF) break;
        transition_load_progress++;
        break;
    case 4:
        sound_bank_load_entry(0);
        transition_load_progress++;
        break;
    case 5:
        snd_Pump();
        if (sound_slots_base[0].unk_94 == 0xFFFFFFFF) return 0;
        snd_queue_command_08();
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0039A1E0 */

LINKER_REMNANT("asm/remnants", func_0039A418);

extern CutscenePlayback cutscene_playback_0039A438;
extern struct Hero hero;
extern struct Moby *cutscene_hero_moby;
extern struct Moby *moby_spawn(s32, s32);
/* localdecomp:start func_0039A438 */
extern void moby_init();
/* Decompresses a scene block and creates or reuses one moby for each actor in it (class 0 uses
   an existing moby), then points each moby and its class at that actor's animation data.
   Probably sets up an in-engine cutscene. */
void front_scene_load(void) {
    struct FrontSceneLoadRecord2 *scene;
    s32 *actor_offsets;
    s32 *actor;
    s32 i, k, class_id, b, x;
    s32 anim_data;
    struct Moby *moby;
    flush_cache_syscall(0);
    wad_decompress((u8 *)cutscene_playback_0039A438.chunk_packed, (u32)cutscene_playback_0039A438.chunk_data);
    flush_cache_syscall(0);
    scene = cutscene_playback_0039A438.chunk_data;
    cutscene_playback_0039A438.chunk_frame = 0;
    actor_offsets = (s32 *)((u8 *)scene + 0x14);
    cutscene_playback_0039A438.length = scene->unk_00;
    x = scene->unk_04;
    cutscene_playback_0039A438.voice_frame = scene->unk_08;
    cutscene_playback_0039A438.actor_count = scene->unk_0C;
    cutscene_playback_0039A438.camera_keys = (s32)scene + scene->unk_10;
    if (x != 0) {
        cutscene_playback_0039A438.tail_sectors = x;
        cutscene_playback_0039A438.head_sectors = (x >> 16) + 1;
    }
    for (i = 0; i < cutscene_playback_0039A438.actor_count; i++) {
        actor = (s32 *)((u8 *)scene + *actor_offsets++);
        class_id = *actor;
        actor += 3;
        anim_data = (s32)scene + *actor++;
        if (class_id == 0x215 || class_id == 0x10D1) class_id = 0xD54;
        moby = cutscene_playback_0039A438.actors[i];
        if (moby == 0) {
            if (class_id == 0) {
                moby = cutscene_hero_moby;
                moby_init(moby, 0);
            } else {
                moby = moby_spawn(class_id, 0);
            }
            moby->draw_dist = 0x1FF;
            moby->lod_dist = 0xFF;
            moby->mode_flags |= 6;
            moby->collision = 0;
            moby->bolts = 0;
            if ((u8 *)hero.body_moby == 0) {
                moby->light = 0xE0E0E000UL << 22;
            } else {
                moby->light = hero.body_moby->light;
            }
            if (((SceneActorClass *)moby->pclass)->unk_06 != 0) moby->metal_dist = 0x18;
            b = ((SceneActorClass *)moby->pclass)->unk_0C;
            ((SceneActorClass *)moby->pclass)->unk_0C = b + 1;
            moby->prev_seq = b;
            moby->cur_seq = b;
            cutscene_playback_0039A438.actors[i] = moby;
            if (moby->oclass == 0xD54) cutscene_playback_0039A438.ship = (s32)moby;
        }
        *(s32 *)&moby->pvar = anim_data;
        ((SceneActorClass *)moby->pclass)->unk_48[moby->prev_seq] = (s32)actor;
        for (k = 0; k < ((u8 *)actor)[0x10]; k++) {
            s32 *q = (s32 *)((u8 *)actor + 0x1C);
            q[k] = (s32)actor + q[k];
        }
    }
}
/* localdecomp:end func_0039A438 */

/*
 * From the NTSC decomp's func_003958A0. PAL change: retail reads the word at 0x001DA058 (global
 * `packet_buffer_size`) with %hi/%lo (lui/lw), not through $gp. `packet_buffer_size` is declared
 * sized, with an `.extern X, 16` hint, as in `init_memory_slots`'s block (src/frontbin/397D48.c,
 * the file this code was in before the cut at 0x00398E50), so the assembler expands the load with
 * lui (see there).
 */

/* localdecomp:start func_0039A690 */
extern u32 packet_buffer_size;
__asm__(".extern D_001DA058, 16");

extern CutscenePlayback cutscene_playback[];
extern u32 D_00227590[];
extern void front_scene_load(void);

/* Loads scene number a0 with `front_scene_load`, using that scene's entry as the source, then
   restores the default source pointer. */
void front_scene_load_set(s32 scene_index) {
    u32 scene_source = cutscene_playback[0].chunk_sources[scene_index];

    cutscene_playback[0].chunk_packed = scene_source;
    front_scene_load();
    cutscene_playback[0].chunk_packed = D_00227590[0] + packet_buffer_size;
}
/* localdecomp:end func_0039A690 */
