#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/texture_packets_setup.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/render_types.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void armor_relocate();
extern void moby_class_relocate(s32, s32, void *, s32);
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern unsigned long texture_preset_registers[3];
extern s32 D_002DDC30[];
extern s32 moby_class_texture_remaps[];
void wad_decompress(u8 *, u32);
typedef s32 (*F12C9A0_3947B0)(void *, s16, s16, s32, s32, s32, s16, s16);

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
                texture_write_preset_gs_regs(block, block[0], block[1], block[4], block[5], tex_index);
            }
            block += 16;
        }
        group = next_group;
    }
}
/* localdecomp:end func_00399BF0 */

/* localdecomp:start func_00399D08 */
extern struct PacketBufferInfo packet_buffer_info;
extern void texture_packets_setup();
/* Turns the offsets in an armor model into pointers, remaps its texture index bytes through
   texture_remap (each list ends with 0xFF) and builds its texture registers. */
void armor_relocate(struct ArmorRelocateModel *model, s32 textures, u8 *texture_remap) {
    s32 part_count, i;
    s32 *parts, *part, *list, *first_list;
    u8 *slot;
    part_count = model->unk_00 + model->unk_01 + model->unk_02;
    parts = (s32 *)((u8 *)model + model->unk_04);
    first_list = (s32 *)((u8 *)model + model->unk_08);
    part = parts;
    for (i = 0; i < part_count; i++) {
        if (part[0] < packet_buffer_info.unk_08) {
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
void armor_attach(struct ArmorAttachDest *dest, struct ArmorAttachModel *model) {
    dest->unk_04 = model->unk_00;
    dest->unk_05 = model->unk_01;
    dest->unk_06 = model->unk_02;
    dest->unk_07 = model->unk_03;
    dest->unk_00 = (u8 *)model + model->unk_04;
    dest->unk_20 = (u8 *)model + model->unk_08;
}
/* localdecomp:end func_00399DE8 */

/* localdecomp:start func_00399E28 */
typedef struct 
{
  u8 unk_00[0xA];
  s16 unk_0A;
  u8 unk_0C[4];
} T_394C58;
typedef struct 
{
  u8 unk_00[0x20];
  s32 unk_20;
} ClutVramAddresses;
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
extern ClutVramAddresses gs_buffer_addresses;
extern u8 moby_class_slots[];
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
        s32 t = tbl[remap_bytes[j]].unk_0A + (gs_buffer_addresses.unk_20 >> 8);
        clut_blocks[j] = t;
      }
      else
      {
        clut_blocks[j] = (texture_preset_registers[remap_bytes[j] * 3] >> 37) & 0x3FFF;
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
    *(((vu0_q *) moby_class_texture_remaps) + (*(moby_class_slots + class_id))) = *((vu0_q *) remap_bytes);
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
/* localdecomp:end func_00399E28 */

extern s16 moby_class_ids[];
extern s32 moby_class_count;
extern s32 moby_missing_class_count;
extern void moby_class_set_update();
/* localdecomp:start func_0039A148 */
extern int moby_class_count;
extern int moby_missing_class_count;
extern unsigned char moby_class_slots[];
extern short moby_class_ids[];
extern char *moby_class_defs[];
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
        moby_class_defs[moby_class_count] = class_data;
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
        records[m].unk_10 = (s32)records + records[m].unk_10;
    }
    for (i = 0; i < tfrag_record_count; i++) {
        for (j = 0; j < tfrag_records[i].unk_28; j++) {
            unsigned long *packet = (unsigned long *)(tfrag_records[i].unk_10 + tfrag_records[i].unk_1C + j * 0x50);
            s32 vram_block = gs_buffer_addresses.unk_20 >> 8;
            s32 tex_index = ((s32 *)packet)[0];
            s32 lod_k = ((s32 *)packet)[4];
            s32 min_filter = ((s32 *)packet)[5];
            s32 wrap_s = ((s32 *)packet)[8];
            s32 wrap_t = ((s32 *)packet)[9];
            TfragTextureEntry *tex = &textures[tex_index];
            s32 width = tex->width;
            s32 h = tex->unk_06;
            s32 mip_count = tex->mip_count;
            s32 clut_block = tex->unk_0A + vram_block;
            s32 mip2_block = tex->unk_0C + vram_block;
            s32 mip3_block = tex->unk_0E + vram_block;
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

extern struct DiscToc D_00160C40;
extern s32 *hud_archive;
extern u8 D_01FF7FF0[];
extern s32 disc_read_blocking();
/* localdecomp:start func_0039A530 */
/* Places the level archive header just below the top of memory, sets its first word to 0x60 (the
   offset of the data) and starts reading the data from disc after it. Returns 1. */
s32 hud_archive_load_start(void)
{
    struct DiscToc *disc_toc = &D_00160C40;
    s32 *archive = (s32 *)((s32)(D_01FF7FF0 - (((disc_toc->unk_66C << 11) + 0x1057) & 0xFFFFF000)) & -16);
    hud_archive = archive;
    *archive = 0x60;
    disc_read_blocking((u8 *)hud_archive + *hud_archive, disc_toc->unk_668 + disc_toc->base_64C, disc_toc->unk_66C);
    return 1;
}
/* localdecomp:end func_0039A530 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/boot_elf/remnants", func_0039A5B8);

extern struct DiscToc disc_toc_0039A5C0;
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
extern void pads_queue_sound_command_51(void);
extern void sound_bank_load_global(void);
extern void sound_bank_load_entry(s32);
extern void snd_queue_command_08(void);
/* localdecomp:start func_0039A5C0 */
/* from frontbin's `transition_load_step` (its twin, already C); `hud_archive` is written as the second word of an
   8-byte pair at `transition_load_started` (Matching-Patterns.md: 'A store in the assembler's lui $at form, kept out of a
   delay slot'), where the twin used the literal address */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} S_0039A5C0;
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
        struct DiscToc *disc_toc = &disc_toc_0039A5C0;
        u32 m = 0xFFFFF000;
        s32 a, x, c;
        x = ((disc_toc->unk_79C4 << 11) + 0xFFF) & m;
        a = memory_top_address[0] - x;
        level_wad_buffer = a;
        x = ((disc_toc->unk_79B4 << 11) + 0xFFF) & m;
        c = a - x;
        transition_load_started_0039A5C0.unk_04 = c;
        disc_read_blocking(c, disc_toc->unk_79B0 + disc_toc->unk_79A4, disc_toc->unk_79B4);
        transition_load_progress++;
        break;
    }
    case 1: {
        struct DiscToc *disc_toc = &disc_toc_0039A5C0;
        disc_read_blocking(level_wad_buffer, disc_toc->unk_79C0 + disc_toc->unk_79A4, disc_toc->unk_79C4);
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
/* localdecomp:end func_0039A5C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039A7F8);
