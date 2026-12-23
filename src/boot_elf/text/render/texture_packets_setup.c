#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/texture_packets_setup.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void armor_relocate();
extern void moby_class_relocate(s32, s32, void *, s32);
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern s32 exec_boot_option_prefix[];
extern s32 exec_program_path[];
extern s32 exec_boot_args_second;
extern s32 exec_boot_args;
extern void encode_boot_options();
extern void shutdown_and_exec();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8;
extern void func_00123C90(void);
extern void func_00123C20(void);
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 boot_iop_load_module_buffer_no_result();
extern void func_003981B0(void);
extern u8 packet_buffer_info_00398288[];
extern u8 D_3F3777[];
extern u8 D_01FF8000[];
extern u8 D_01FFC000[];
extern u32 packet_buffer_size;
extern s32 func_0011A264(s32, s32, s32);
extern void fonts_init();
extern u8 relocated_asset_data[];
extern s32 relocated_asset_pointers[];
typedef struct { s32 a, b; } P_3936A8;
extern P_3936A8 D_002FC840[];
extern s32 D_001DA5D4;
extern void copy_memory_aligned();
typedef struct { unsigned long z; s16 h8; s16 hA; s16 hC; s16 hE; } SkyTexture;
typedef struct { s16 h0; s16 h2; s16 h4; u8 p6[0x1A]; s32 f20; } SkyLayer;
typedef struct { u8 p0[4]; s16 h4; s16 h6; u8 p8[4]; s16 hC; u8 pE[2]; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20[1]; } SkyHeader;
extern SkyHeader *sky_data;
typedef struct { s32 a, b, c, d; } ArmorTocEntry;
typedef struct { u8 p0[0x1EB4]; s32 x1EB4; ArmorTocEntry e[1]; } ArmorDiscToc;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x10]; s32 x24; } ArmorVramLayout;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } ArmorImageHeader;
extern ArmorDiscToc disc_toc_00398BE8;
extern ArmorVramLayout gs_buffer_addresses_00398BE8;
extern unsigned long armor_texture_registers_short[1];
extern s32 disc_read_update(s32);
extern s32 disc_read(s32, s32, s32);
extern s32 skin_get(void);
extern void sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
extern unsigned long texture_preset_registers[3];
extern s32 D_002DDC30[];
extern s32 moby_class_defs[];
extern s32 armor_buffer;
extern s32 armor_texture_count;
extern unsigned long armor_texture_registers[1];
extern s32 armor_texture_remap;
extern s32 moby_class_texture_remaps[];
typedef struct { u8 p0[8]; u8 f8; u8 f9; u8 pa[5]; u8 fF; u8 p10[4]; s32 f14; } ArmorMobyClass;
typedef struct { s32 a; s32 b; } ArmorPatchBlock;
extern ArmorPatchBlock armor_patch_blocks[];
extern void fill_words();
extern s32 skin_get();
extern void copy_qwords();
typedef struct { u8 p0[0x18]; s32 f18; u8 p1c[0x1C]; unsigned long f38; } HullScreenState;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAD8]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393DC8;
extern HullScreenState D_16C580;
extern S_160C40_00393DC8 disc_toc_short;
extern s32 ship_hull_buffer[];
extern unsigned long texture_preset_registers[3];
extern s32 D_001D5F30;
extern void packet_wait_flags(s32);
extern s32 disc_read(s32, s32, s32);
typedef struct { u8 p0[0x30]; s32 x30; u8 p34[4]; unsigned long x38; } PaintScreenState;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAF0]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393E90;
typedef struct { u8 p0[0x18]; s32 x18; u8 p1c[0x10]; s32 x2C; } PaintVramLayout;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } PaintImageHeader;
extern PaintScreenState D_16C580_00399060;
extern S_160C40_00393E90 disc_toc_00399060;
extern PaintVramLayout gs_buffer_addresses_00399060;
extern s32 packet_buffer_index;
extern s32 packet_buffer_addresses[];
extern s32 disc_read_update(s32);
extern s32 disc_read(s32, s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
typedef struct { s32 off; s32 size; } HudBankEntry;
typedef struct { u8 p0[0x18]; s32 f18; s32 f1C; HudBankEntry e[5]; } HudArchive;
typedef struct { u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[0x40]; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 p68[0x2C]; s32 f94; u8 p98[4]; s32 f9C; s32 fA0; s32 fA4; } G_94060;
typedef struct { u8 p0[0x10]; s32 f10; } Q_94060;
extern HudArchive *hud_archive_00399230;
extern int hud_header_00399230;
extern s32 hud_bank_sizes[5];
extern u8 D_001D5F50[];
extern u8 D_001D5F60[];
extern u8 D_001D5F70[];
extern u8 D_001D5F80[];
extern u8 D_001D5F90[];
extern s32 hud_anim_defs;
extern s32 hud_frame_refs;
extern s32 hud_image_pages;
extern s32 hud_palette_pages;
extern Q_94060 packet_buffer_info[];
extern s32 hud_heap_alloc();
extern void copy_qwords();
extern void archive_chunk_decompress();
extern s32 queue_buffer_upload();
extern void hud_upload_bank();
extern void flush_cache_syscall();
extern void hud_link_bank();
extern void hud_vram_free();
typedef struct { s32 off; s32 x4; } E_394300;
typedef struct { u8 pad[0x18]; E_394300 e[1]; } H_394300;
typedef struct { u8 pad[0x74]; s32 arr[1]; } G_394300;
extern H_394300 *hud_archive;
extern G_394300 *hud_header;
void wad_decompress(u8 *, u32);
extern unsigned long special_texture_registers[];
extern unsigned long special_texture_registers_second[];
typedef struct { u8 p0[0x20]; s32 x20; u8 p24[0x10]; s32 x34; } S_1A1ED0_003947B0;
extern S_1A1ED0_003947B0 gs_buffer_addresses_00399980;
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern void sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
typedef s32 (*F12C9A0_3947B0)(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);

/* localdecomp:start func_00399BF0 */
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
/* localdecomp:end func_00399BF0 */

/* localdecomp:start func_00399D08 */
typedef struct { s32 pad[2]; s32 f8; s32 pad2[8]; } S_227600_00394B38;
extern S_227600_00394B38 packet_buffer_info_00399D08;
extern void texture_packets_setup();
/* Turns the offsets in an armor model into pointers, remaps its texture index bytes through
   texture_remap (each list ends with 0xFF) and builds its texture registers. */
void armor_relocate(u8 *model, s32 textures, u8 *texture_remap) {
    s32 part_count, i;
    s32 *parts, *part, *list, *first_list;
    u8 *slot;
    part_count = model[0] + model[1] + model[2];
    parts = (s32 *)(model + *(s32 *)(model + 4));
    first_list = (s32 *)(model + *(s32 *)(model + 8));
    part = parts;
    for (i = 0; i < part_count; i++) {
        if (part[0] < packet_buffer_info_00399D08.f8) {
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
/* localdecomp:end func_00399D08 */

/* localdecomp:start func_00399DE8 */
/* Fills dest from a model header: copies its first four bytes to dest+4 and stores pointers to
   the two tables at the header's offsets +4 and +8. */
void armor_attach(u8 *dest, u8 *model) {
    dest[4] = model[0];
    dest[5] = model[1];
    dest[6] = model[2];
    dest[7] = model[3];
    *(u8 **)dest = model + *(s32 *)(model + 4);
    *(u8 **)(dest + 0x20) = model + *(s32 *)(model + 8);
}
/* localdecomp:end func_00399DE8 */

/* localdecomp:start func_00399E28 */
typedef int u128_394C58 __attribute__((mode(TI)));
typedef struct 
{
  u8 p0[0xA];
  s16 hA;
  u8 pC[4];
} T_394C58;
typedef struct 
{
  u8 p0[0x20];
  s32 x20;
} ClutVramAddresses;
typedef struct 
{
  u8 p0[0x10];
  u8 b10;
  u8 p11[3];
  s32 x14;
  u8 p18[4];
  s32 x1C[1];
} MobyClassSequence;
typedef struct 
{
  u8 b0;
  u8 p1[0xB];
  s32 xC;
} MobyTextureList;
typedef struct 
{
  s32 x0;
  u8 b4;
  u8 b5;
  u8 b6;
  u8 b7;
  u8 b8;
  u8 b9;
  u8 bA;
  u8 bB;
  u8 bC;
  u8 pD[3];
  s32 x10;
  s32 x14;
  s32 x18;
  s32 x1C;
  s32 x20;
  s32 x24;
  s32 x28;
  u8 b2C;
  u8 p2D[0x1A];
  u8 b47;
  s32 x48[1];
} MobyClassHeader;
extern ClutVramAddresses gs_buffer_addresses_00399E28;
extern u8 moby_class_slots[];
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
  packet_count = (moby_class->b4 + moby_class->b5) + moby_class->b6;
  if (moby_class->b2C != 0)
  {
    packet_count += (((u8 *) moby_class) + (moby_class->b2C << 4))[1];
  }
  if (moby_class->x0 != 0)
  {
    s32 *q = (s32 *) (moby_class->x0 = ((s32) moby_class) + moby_class->x0);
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
  if (moby_class->x10 != 0)
  {
    moby_class->x10 = ((s32) moby_class) + moby_class->x10;
  }
  if (moby_class->x14 != 0)
  {
    moby_class->x14 = ((s32) moby_class) + moby_class->x14;
  }
  if (moby_class->x18 != 0)
  {
    moby_class->x18 = ((s32) moby_class) + moby_class->x18;
  }
  if (moby_class->x1C != 0)
  {
    s32 m;
    moby_class->x1C = ((s32) moby_class) + moby_class->x1C;
    m = *((s32 *) moby_class->x1C);
    for (i = 0; i < m; i++)
    {
      s32 *e = (s32 *) ((i << 2) + moby_class->x1C);
      e[1] = e[1] + ((s32) moby_class);
    }

  }
  if (moby_class->x20 != 0)
  {
    MobyTextureList *e = (MobyTextureList *) (moby_class->x20 = ((s32) moby_class) + moby_class->x20);
    for (;;)
    {
      u8 *s = &e->b0;
      e->xC = e->xC + ((s32) moby_class);
      if (*s != 0xFF)
      {
        do
        {
          *s = remap_bytes[*s];
          s++;
        }
        while ((*s) != 0xFF);
      }
      if (e->xC < 0) break;
      e++;
    }
  }
  if (moby_class->bB != 0)
  {
    s32 hi = moby_class->bB >> 4;
    u16 *clut_blocks = (u16 *) ((moby_class->x20 - (((moby_class->bB & 0xF) * hi) * 1024)) - 0x10);
    s32 j;
    for (j = 0; j < hi; j++)
    {
      if (tbl != 0)
      {
        s32 t = tbl[remap_bytes[j]].hA + (gs_buffer_addresses_00399E28.x20 >> 8);
        clut_blocks[j] = t;
      }
      else
      {
        clut_blocks[j] = (texture_preset_registers[remap_bytes[j] * 3] >> 37) & 0x3FFF;
      }
    }
  }
  if (moby_class->x28 != 0)
  {
    moby_class->x28 = ((s32) moby_class) + moby_class->x28;
  }
  /* Animation sequences: each offset becomes a pointer, as do the pointers inside the sequence. */
  for (i = 0; i < moby_class->bC; i++)
  {
    if (moby_class->x48[i] != 0)
    {
      MobyClassSequence *sequence = (MobyClassSequence *) (((s32) moby_class) + moby_class->x48[i]);
      s32 j;
      moby_class->x48[i] = (s32) sequence;
      if (moby_class->b8 == 0)
      {
        if (sequence->b10 >= 2)
        {
          sequence->b10 = 1;
        }
      }
      if (sequence->x14 != 0)
      {
        sequence->x14 = ((s32) sequence) + sequence->x14;
      }
      for (j = 0; j < sequence->b10; j++)
      {
        sequence->x1C[j] = ((s32) moby_class) + sequence->x1C[j];
      }

    }
  }

  if (class_id >= 0)
  {
    *(((u128_394C58 *) moby_class_texture_remaps) + (*(moby_class_slots + class_id))) = *((u128_394C58 *) remap_bytes);
  }
  if (moby_class->x0 != 0)
  {
    texture_packets_setup((s32 *)moby_class->x0, (u8 *)textures, remap_bytes, packet_count);
  }
  if (moby_class->b47 == 0xFF)
  {
    moby_class->b47 = 0;
  }
}
/* localdecomp:end func_00399E28 */

typedef struct { u8 p[0x2D]; u8 b2D; } S_4F78;
extern u8 moby_class_slots[];
extern s16 moby_class_ids[];
extern s32 moby_class_defs[];
extern s32 D_002DDC30[];
extern s32 moby_class_count;
extern s32 moby_missing_class_count;
extern void moby_class_set_update();
/* localdecomp:start func_0039A148 */
extern int moby_class_count;
extern int moby_missing_class_count;
extern unsigned char moby_class_slots[];
extern short moby_class_ids[];
extern char *moby_class_defs_00399D68[];
extern int D_002DDC30[];
extern void moby_class_set_update(int, int);


/* Registers a moby class under class_id. With no class data it only gives the id the next
   empty-class number; otherwise it adds the class to the loaded-class tables and relocates it. */
void moby_class_register(char *class_data, s32 textures, void *remap, s32 class_id)
{
    if (class_data == 0) {
        moby_class_set_update(class_id, 1);
        moby_class_slots[class_id] = *(unsigned char *)&moby_missing_class_count;
        moby_missing_class_count = moby_missing_class_count + 1;
    } else {
        moby_class_ids[moby_class_count] = class_id;
        moby_class_slots[class_id] = *(unsigned char *)&moby_class_count;
        moby_class_defs_00399D68[moby_class_count] = class_data;
        D_002DDC30[moby_class_count] = (unsigned char)class_data[0x2D] << 10;
        if ((unsigned char)class_data[0x2D] == 255)
            D_002DDC30[moby_class_count] = 0x100000;
        moby_class_relocate((s32)class_data, textures, remap, class_id);
        moby_class_set_update(class_id, 0);
        ++moby_class_count;
    }
}
/* localdecomp:end func_0039A148 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039A258);

/* localdecomp:start func_0039A260 */
#include "vu0.h"
typedef struct { u8 p0[4]; s16 h4; s16 h6; s16 h8; s16 hA; s16 hC; s16 hE; } TfragTextureEntry;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[8]; u16 h1C; u8 p1E[0xA]; u8 b28; u8 p29[0x17]; } TfragRecord;
extern s32 tfrag_record_count;
extern f32 tfrag_base_distance;
extern f32 tfrag_lod_distances[];
extern s32 D_0022CC68 __attribute__((section(".data")));
extern TfragRecord *tfrag_records;
extern void tfrag_build_distance_blend_table(void);
/* Loads a table of records that trails the header: stores the count, a scale with its 6x, 4x and
   2x multiples and one more word, turns each record's offset into a pointer, then builds the GS
   texture registers of every 0x50-byte packet the records own. */
void screen_tex_table_load(s32 *header, TfragTextureEntry *textures)
{
    s32 i, j, n, m;
    TfragRecord *records;
    f32 scale;
    tfrag_record_count = header[1];
    scale = ((f32 *)header)[2];
    tfrag_base_distance = scale;
    D_0022CC68 = header[3];
    tfrag_lod_distances[0] = scale * 6.0f;
    tfrag_lod_distances[1] = scale * 4.0f;
    tfrag_lod_distances[2] = scale + scale;
    tfrag_build_distance_blend_table();
    records = (TfragRecord *)((u8 *)header + header[0]);
    tfrag_records = records;
    n = tfrag_record_count;
    for (m = 0; m < n; m++) {
        records[m].x10 = (s32)records + records[m].x10;
    }
    for (i = 0; i < tfrag_record_count; i++) {
        for (j = 0; j < tfrag_records[i].b28; j++) {
            unsigned long *packet = (unsigned long *)(tfrag_records[i].x10 + tfrag_records[i].h1C + j * 0x50);
            s32 vram_block = gs_buffer_addresses_00399E28.x20 >> 8;
            s32 tex_index = ((s32 *)packet)[0];
            s32 lod_k = ((s32 *)packet)[4];
            s32 min_filter = ((s32 *)packet)[5];
            s32 wrap_s = ((s32 *)packet)[8];
            s32 wrap_t = ((s32 *)packet)[9];
            TfragTextureEntry *tex = &textures[tex_index];
            s32 width = tex->h4;
            s32 h = tex->h6;
            s32 mip_count = tex->h8;
            s32 clut_block = tex->hA + vram_block;
            s32 mip2_block = tex->hC + vram_block;
            s32 mip3_block = tex->hE + vram_block;
            s32 tw, th;
            /* The register parameters were read from the packet before the writes below
               overwrite it: TEX0, TEX1, CLAMP, then MIPTBP1. */
            tw = plzcw_asm(width);
            th = plzcw_asm(h);
            /* TEX0: TBW, PSM 0x13, TW, TH, TCC, CBP, CLD 4 */
            *packet = ((unsigned long)((width >> 6) > 0 ? (width >> 6) : 1) << 14) | ((unsigned long)0x13 << 20) |
                  ((unsigned long)(30 - tw) << 26) | ((unsigned long)(30 - th) << 30) | ((unsigned long)1 << 34) |
                  ((unsigned long)clut_block << 37) | ((unsigned long)4 << 61);
            packet += 2;
            /* TEX1: MXL, MMAG, MMIN, K */
            *packet = ((unsigned long)(mip_count - 1) << 2) | ((unsigned long)1 << 5) | ((long)min_filter << 6) | ((long)lod_k << 32);
            packet += 2;
            *packet = wrap_s | ((long)wrap_t << 2) | ((long)tex_index << 24);
            packet += 2;
            /* MIPTBP1: TBW1, TBP2, TBW2, TBP3, TBW3 */
            *packet = ((unsigned long)((width >> 7) > 0 ? (width >> 7) : 1) << 14) | ((unsigned long)mip2_block << 20) |
                  ((unsigned long)1 << 34) | ((unsigned long)mip3_block << 40) | ((unsigned long)1 << 54);
            packet[2] = 0;
        }
    }
}
/* localdecomp:end func_0039A260 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039A528);

typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[0x668 - 0x650]; s32 f668; s32 f66C; } HudDiscToc;
extern HudDiscToc D_00160C40;
extern s32 *hud_archive_0039A530;
extern u8 D_01FF7FF0[];
extern s32 disc_read_blocking();
/* localdecomp:start func_0039A530 */
/* Places the level archive header just below the top of memory, sets its first word to 0x60 (the
   offset of the data) and starts reading the data from disc after it. Returns 1. */
s32 hud_archive_load_start(void)
{
    HudDiscToc *disc_toc = &D_00160C40;
    s32 *archive = (s32 *)((s32)(D_01FF7FF0 - (((disc_toc->f66C << 11) + 0x1057) & 0xFFFFF000)) & -16);
    hud_archive_0039A530 = archive;
    *archive = 0x60;
    disc_read_blocking((u8 *)hud_archive_0039A530 + *hud_archive_0039A530, disc_toc->f668 + disc_toc->f64C, disc_toc->f66C);
    return 1;
}
/* localdecomp:end func_0039A530 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/boot_elf/remnants", func_0039A5B8);

typedef struct { u8 p0[0x79A4]; s32 f79A4; u8 p79A8[8]; s32 f79B0; s32 f79B4; u8 p79B8[8]; s32 f79C0; s32 f79C4; } TransitionDiscToc;
typedef struct { u8 p0[0x90]; u32 f90; u32 f94; } SoundBankStatus;
extern TransitionDiscToc disc_toc_0039A5C0;
extern SoundBankStatus sound_slots_base[];
extern s32 memory_top_address[];
extern s32 transition_load_wait_frames;
extern s32 D_001D4D04;
extern s32 disc_read_spindle_mode;
extern s32 transition_load_progress;
extern s32 transition_load_started;
extern s32 level_wad_buffer;
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern s32 snd_CheckLoadInProgress(s32);
extern s32 CdStopRead(void);
extern s32 sce_cd_get_error(void);
extern void func_003A4660(void);
extern void sound_bank_load_global(void);
extern void sound_bank_load_entry(s32);
extern void snd_queue_command_08(void);
/* localdecomp:start func_0039A5C0 */
/* from frontbin's func_0039A1E0 (its twin, already C); `hud_archive` is written as the second word of an
   8-byte pair at `transition_load_started` (Matching-Patterns.md: 'A store in the assembler's lui $at form, kept out of a
   delay slot'), where the twin used the literal address */
typedef struct { s32 f0; s32 f4; } S_0039A5C0;
extern S_0039A5C0 transition_load_started_0039A5C0;
__asm__(".extern D_001D4B4C_0039A5C0, 16");
/* Advances a background load one step per call (step number in `transition_load_progress`: two disc reads, then
   set-up calls) and returns 1 when everything has finished, else 0. While a sound load is in
   progress it only counts frames. */
s32 transition_load_step(void) {
    func_13CA28();
    snd_Pump();
    if (snd_CheckLoadInProgress(1) != 0) {
        transition_load_wait_frames++;
        if (disc_read_spindle_mode != 1) return 0;
        if (transition_load_wait_frames < 0x2D1) return 0;
        D_001D4D04 = disc_read_spindle_mode;
        disc_read_spindle_mode = 0;
        if (transition_load_progress < 3) transition_load_progress--;
        CdStopRead();
        return 0;
    }
    if (sce_cd_get_error() != 0) {
        if (D_001D4D04 == 0) {
            D_001D4D04 = 1;
            disc_read_spindle_mode = 0;
            if (transition_load_progress < 3) transition_load_progress--;
        }
    }
    switch (transition_load_progress) {
    case 0: {
        TransitionDiscToc *disc_toc = &disc_toc_0039A5C0;
        u32 m = 0xFFFFF000;
        s32 a, x, c;
        x = ((disc_toc->f79C4 << 11) + 0xFFF) & m;
        a = memory_top_address[0] - x;
        level_wad_buffer = a;
        x = ((disc_toc->f79B4 << 11) + 0xFFF) & m;
        c = a - x;
        transition_load_started_0039A5C0.f4 = c;
        disc_read_blocking(c, disc_toc->f79B0 + disc_toc->f79A4, disc_toc->f79B4);
        transition_load_progress++;
        break;
    }
    case 1: {
        TransitionDiscToc *disc_toc = &disc_toc_0039A5C0;
        disc_read_blocking(level_wad_buffer, disc_toc->f79C0 + disc_toc->f79A4, disc_toc->f79C4);
        transition_load_progress++;
        break;
    }
    case 2:
        if (transition_load_started != 0) return 0;
        func_003A4660();
        sound_bank_load_global();
        transition_load_progress++;
        break;
    case 3:
        snd_Pump();
        if (sound_slots_base[0].f90 == 0xFFFFFFFF) break;
        transition_load_progress++;
        break;
    case 4:
        sound_bank_load_entry(0);
        transition_load_progress++;
        break;
    case 5:
        snd_Pump();
        if (sound_slots_base[0].f94 == 0xFFFFFFFF) return 0;
        snd_queue_command_08();
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0039A5C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039A7F8);
