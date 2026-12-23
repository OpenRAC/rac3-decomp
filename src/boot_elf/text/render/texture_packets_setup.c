#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_00399D08();
extern void func_00399E28(s32, s32, void *, s32);
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern s32 D_001D5F00[];
extern s32 D_001D5EE8[];
extern s32 D_001D9F4C;
extern s32 D_001D9F48;
extern void func_13B0C8();
extern void func_003980A0();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8;
extern void func_00123C90(void);
extern void func_00123C20(void);
extern s32 func_11F1E0();
extern s32 func_11F1C0();
extern s32 func_001240E0();
extern void func_003981B0(void);
extern u8 D_00227580_00398288[];
extern u8 D_3F3777[];
extern u8 D_01FF8000[];
extern u8 D_01FFC000[];
extern u32 D_001DA058;
extern s32 func_0011A264(s32, s32, s32);
extern void func_0038E4C8();
extern u8 D_002FD0F0[];
extern s32 D_002FCE98[];
typedef struct { s32 a, b; } P_3936A8;
extern P_3936A8 D_002FC840[];
extern s32 D_001DA5D4;
extern void func_0038D068();
typedef struct { unsigned long z; s16 h8; s16 hA; s16 hC; s16 hE; } E_393878;
typedef struct { s16 h0; s16 h2; s16 h4; u8 p6[0x1A]; s32 f20; } F_393878;
typedef struct { u8 p0[4]; s16 h4; s16 h6; u8 p8[4]; s16 hC; u8 pE[2]; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20[1]; } H_393878;
extern H_393878 *D_001DA5F0;
typedef struct { s32 a, b, c, d; } E_00393A18;
typedef struct { u8 p0[0x1EB4]; s32 x1EB4; E_00393A18 e[1]; } S_160C40_00393A18;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x10]; s32 x24; } S_1A1ED0_00393A18;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } T_00393A18;
extern S_160C40_00393A18 D_160C40_00398BE8;
extern S_1A1ED0_00393A18 D_1A1ED0_00398BE8;
extern unsigned long D_1D4B70[1];
extern s32 func_003A2B50(s32);
extern s32 func_003A2AF0(s32, s32, s32);
extern s32 func_00381BC0(void);
extern void func_12C9A0(void *, s16, s16, s32, s32, s32, s16, s16);
extern void func_11F0A0(s32);
extern void func_12CCC8(void *, void *);
extern s32 func_12A9F0(s32, s32);
extern unsigned long D_0022CAD0[3];
extern s32 D_002DDC30[];
extern s32 D_002DA740[];
extern s32 D_001D4B64;
extern s32 D_001D4B68;
extern unsigned long D_001D4B70[1];
extern s32 D_001D5F40;
extern s32 D_002DE3B0[];
typedef struct { u8 p0[8]; u8 f8; u8 f9; u8 pa[5]; u8 fF; u8 p10[4]; s32 f14; } S_393C98;
typedef struct { s32 a; s32 b; } E_393C98;
extern E_393C98 D_00337480[];
extern void func_0038CF58();
extern s32 func_00381BC0();
extern void func_0038D108();
typedef struct { u8 p0[0x18]; s32 f18; u8 p1c[0x1C]; unsigned long f38; } S_16C580_00393DC8;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAD8]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393DC8;
extern S_16C580_00393DC8 D_16C580;
extern S_160C40_00393DC8 D_160C40;
extern s32 D_002275F0[];
extern unsigned long D_0022CAD0[3];
extern s32 D_001D5F30;
extern void func_003A96A8(s32);
extern s32 func_003A2AF0(s32, s32, s32);
typedef struct { u8 p0[0x30]; s32 x30; u8 p34[4]; unsigned long x38; } S_16C580_00393E90;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAF0]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393E90;
typedef struct { u8 p0[0x18]; s32 x18; u8 p1c[0x10]; s32 x2C; } S_1A1ED0_00393E90;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } T_00393E90;
extern S_16C580_00393E90 D_16C580_00399060;
extern S_160C40_00393E90 D_160C40_00399060;
extern S_1A1ED0_00393E90 D_1A1ED0_00399060;
extern s32 D_001DA05C;
extern s32 D_001DA048[];
extern s32 func_003A2B50(s32);
extern s32 func_003A2AF0(s32, s32, s32);
extern void func_12C9A0(void *, s16, s16, s32, s32, s32, s16, s16);
extern void func_11F0A0(s32);
extern void func_12CCC8(void *, void *);
extern s32 func_12A9F0(s32, s32);
typedef struct { s32 off; s32 size; } E_94060;
typedef struct { u8 p0[0x18]; s32 f18; s32 f1C; E_94060 e[5]; } B_94060;
typedef struct { u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[0x40]; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 p68[0x2C]; s32 f94; u8 p98[4]; s32 f9C; s32 fA0; s32 fA4; } G_94060;
typedef struct { u8 p0[0x10]; s32 f10; } Q_94060;
extern B_94060 *D_001D4B50_00399230;
extern int D_001D9EA0_00399230;
extern s32 D_001D9EC8[5];
extern u8 D_001D5F50[];
extern u8 D_001D5F60[];
extern u8 D_001D5F70[];
extern u8 D_001D5F80[];
extern u8 D_001D5F90[];
extern s32 D_001D9EA4;
extern s32 D_001D9EA8;
extern s32 D_001D9EAC;
extern s32 D_001D9EB0;
extern Q_94060 D_00227580[];
extern s32 func_003936A0();
extern void func_0038D108();
extern void func_003994D0();
extern s32 func_003A8A30();
extern void func_00393548();
extern void func_11F0A0();
extern void func_003933B0();
extern void func_00393518();
typedef struct { s32 off; s32 x4; } E_394300;
typedef struct { u8 pad[0x18]; E_394300 e[1]; } H_394300;
typedef struct { u8 pad[0x74]; s32 arr[1]; } G_394300;
extern H_394300 *D_001D4B50;
extern G_394300 *D_001D9EA0;
void func_003A0B60(u8 *, u32);
extern unsigned long D_001D9F60[];
extern unsigned long D_001D9F78[];
typedef struct { u8 p0[0x20]; s32 x20; u8 p24[0x10]; s32 x34; } S_1A1ED0_003947B0;
extern S_1A1ED0_003947B0 D_1A1ED0_00399980;
extern s32 D_001D4BB0;
extern s32 D_001D4BB4;
extern void func_12C9A0(void *, s16, s16, s32, s32, s32, s16, s16);
typedef s32 (*F12C9A0_3947B0)(void *, s16, s16, s32, s32, s32, s16, s16);
extern void func_11F0A0(s32);
extern void func_12CCC8(void *, void *);
extern s32 func_12A9F0(s32, s32);

/* localdecomp:start func_00399BF0 */
extern void func_00399538();
extern void func_00399830();
/* Walks group_count groups of texture register blocks and rebuilds each block's GS registers,
   after mapping its texture index through remap. Uses the texture entries when given, otherwise
   the preset table. */
void func_00399BF0(s32 *groups, u8 *textures, u8 *remap, s32 group_count) {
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
                func_00399538(block, textures + (tex_index << 4), block[0], block[1], block[4], block[5], tex_index);
            } else {
                func_00399830((unsigned long *)block, block[0], block[1], block[4], block[5], tex_index);
            }
            block += 16;
        }
        group = next_group;
    }
}
/* localdecomp:end func_00399BF0 */

/* localdecomp:start func_00399D08 */
typedef struct { s32 pad[2]; s32 f8; s32 pad2[8]; } S_227600_00394B38;
extern S_227600_00394B38 D_00227580_00399D08;
extern void func_00399BF0();
/* Turns the offsets in an armor model into pointers, remaps its texture index bytes through
   texture_remap (each list ends with 0xFF) and builds its texture registers. */
void func_00399D08(u8 *model, s32 textures, u8 *texture_remap) {
    s32 part_count, i;
    s32 *parts, *part, *list, *first_list;
    u8 *slot;
    part_count = model[0] + model[1] + model[2];
    parts = (s32 *)(model + *(s32 *)(model + 4));
    first_list = (s32 *)(model + *(s32 *)(model + 8));
    part = parts;
    for (i = 0; i < part_count; i++) {
        if (part[0] < D_00227580_00399D08.f8) {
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
    func_00399BF0(parts, textures, texture_remap, part_count);
}
/* localdecomp:end func_00399D08 */

/* localdecomp:start func_00399DE8 */
/* Fills dest from a model header: copies its first four bytes to dest+4 and stores pointers to
   the two tables at the header's offsets +4 and +8. */
void func_00399DE8(u8 *dest, u8 *model) {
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
} R_394C58;
typedef struct 
{
  u8 p0[0x10];
  u8 b10;
  u8 p11[3];
  s32 x14;
  u8 p18[4];
  s32 x1C[1];
} O_394C58;
typedef struct 
{
  u8 b0;
  u8 p1[0xB];
  s32 xC;
} E_394C58;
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
} H_394C58;
extern R_394C58 D_1A1ED0_00399E28;
extern u8 D_002DB190[];
extern s32 D_002DE3B0[];
/* Prepares a loaded moby class: turns its offsets (packets, tables, animation sequences) into
   pointers, remaps its texture indices through remap, writes the CLUT block numbers it needs and
   builds its texture registers. class_id of 0 or more also stores the class's 16-byte remap. */
void func_00399E28(s32 class_addr, s32 textures, void *remap, s32 class_id)
{
  H_394C58 *moby_class = (H_394C58 *) class_addr;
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
    E_394C58 *e = (E_394C58 *) (moby_class->x20 = ((s32) moby_class) + moby_class->x20);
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
        s32 t = tbl[remap_bytes[j]].hA + (D_1A1ED0_00399E28.x20 >> 8);
        clut_blocks[j] = t;
      }
      else
      {
        clut_blocks[j] = (D_0022CAD0[remap_bytes[j] * 3] >> 37) & 0x3FFF;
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
      O_394C58 *sequence = (O_394C58 *) (((s32) moby_class) + moby_class->x48[i]);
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
    *(((u128_394C58 *) D_002DE3B0) + (*(D_002DB190 + class_id))) = *((u128_394C58 *) remap_bytes);
  }
  if (moby_class->x0 != 0)
  {
    func_00399BF0((s32 *)moby_class->x0, (u8 *)textures, remap_bytes, packet_count);
  }
  if (moby_class->b47 == 0xFF)
  {
    moby_class->b47 = 0;
  }
}
/* localdecomp:end func_00399E28 */

typedef struct { u8 p[0x2D]; u8 b2D; } S_4F78;
extern u8 D_002DB190[];
extern s16 D_002DAFB0[];
extern s32 D_002DA740[];
extern s32 D_002DDC30[];
extern s32 D_001DA480;
extern s32 D_001DA484;
extern void func_003CD318();
/* localdecomp:start func_0039A148 */
extern int D_001DA480;
extern int D_001DA484;
extern unsigned char D_002DB190[];
extern short D_002DAFB0[];
extern char *D_002DA740_00399D68[];
extern int D_002DDC30[];
extern void func_003CD318(int, int);


/* Registers a moby class under class_id. With no class data it only gives the id the next
   empty-class number; otherwise it adds the class to the loaded-class tables and relocates it. */
void func_0039A148(char *class_data, s32 textures, void *remap, s32 class_id)
{
    if (class_data == 0) {
        func_003CD318(class_id, 1);
        D_002DB190[class_id] = *(unsigned char *)&D_001DA484;
        D_001DA484 = D_001DA484 + 1;
    } else {
        D_002DAFB0[D_001DA480] = class_id;
        D_002DB190[class_id] = *(unsigned char *)&D_001DA480;
        D_002DA740_00399D68[D_001DA480] = class_data;
        D_002DDC30[D_001DA480] = (unsigned char)class_data[0x2D] << 10;
        if ((unsigned char)class_data[0x2D] == 255)
            D_002DDC30[D_001DA480] = 0x100000;
        func_00399E28((s32)class_data, textures, remap, class_id);
        func_003CD318(class_id, 0);
        ++D_001DA480;
    }
}
/* localdecomp:end func_0039A148 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039A258);

/* localdecomp:start func_0039A260 */
#include "vu0.h"
typedef struct { u8 p0[4]; s16 h4; s16 h6; s16 h8; s16 hA; s16 hC; s16 hE; } T_0039A260;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[8]; u16 h1C; u8 p1E[0xA]; u8 b28; u8 p29[0x17]; } E_0039A260;
extern s32 D_001DA664;
extern f32 D_001DA66C;
extern f32 D_001DA670[];
extern s32 D_0022CC68 __attribute__((section(".data")));
extern E_0039A260 *D_001DA660;
extern void func_003CF1B0(void);
/* Loads a table of records that trails the header: stores the count, a scale with its 6x, 4x and
   2x multiples and one more word, turns each record's offset into a pointer, then builds the GS
   texture registers of every 0x50-byte packet the records own. */
void func_0039A260(s32 *header, T_0039A260 *textures)
{
    s32 i, j, n, m;
    E_0039A260 *records;
    f32 scale;
    D_001DA664 = header[1];
    scale = ((f32 *)header)[2];
    D_001DA66C = scale;
    D_0022CC68 = header[3];
    D_001DA670[0] = scale * 6.0f;
    D_001DA670[1] = scale * 4.0f;
    D_001DA670[2] = scale + scale;
    func_003CF1B0();
    records = (E_0039A260 *)((u8 *)header + header[0]);
    D_001DA660 = records;
    n = D_001DA664;
    for (m = 0; m < n; m++) {
        records[m].x10 = (s32)records + records[m].x10;
    }
    for (i = 0; i < D_001DA664; i++) {
        for (j = 0; j < D_001DA660[i].b28; j++) {
            unsigned long *packet = (unsigned long *)(D_001DA660[i].x10 + D_001DA660[i].h1C + j * 0x50);
            s32 vram_block = D_1A1ED0_00399E28.x20 >> 8;
            s32 tex_index = ((s32 *)packet)[0];
            s32 lod_k = ((s32 *)packet)[4];
            s32 min_filter = ((s32 *)packet)[5];
            s32 wrap_s = ((s32 *)packet)[8];
            s32 wrap_t = ((s32 *)packet)[9];
            T_0039A260 *tex = &textures[tex_index];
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

typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[0x668 - 0x650]; s32 f668; s32 f66C; } S_395360;
extern S_395360 D_00160C40;
extern s32 *D_001D4B50_0039A530;
extern u8 D_01FF7FF0[];
extern s32 func_003A2A80();
/* localdecomp:start func_0039A530 */
/* Places the level archive header just below the top of memory, sets its first word to 0x60 (the
   offset of the data) and starts reading the data from disc after it. Returns 1. */
s32 func_0039A530(void)
{
    S_395360 *disc_toc = &D_00160C40;
    s32 *archive = (s32 *)((s32)(D_01FF7FF0 - (((disc_toc->f66C << 11) + 0x1057) & 0xFFFFF000)) & -16);
    D_001D4B50_0039A530 = archive;
    *archive = 0x60;
    func_003A2A80((u8 *)D_001D4B50_0039A530 + *D_001D4B50_0039A530, disc_toc->f668 + disc_toc->f64C, disc_toc->f66C);
    return 1;
}
/* localdecomp:end func_0039A530 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/boot_elf/remnants", func_0039A5B8);

typedef struct { u8 p0[0x79A4]; s32 f79A4; u8 p79A8[8]; s32 f79B0; s32 f79B4; u8 p79B8[8]; s32 f79C0; s32 f79C4; } S_160C40_003953F0;
typedef struct { u8 p0[0x90]; u32 f90; u32 f94; } S_1A30B0_003953F0;
extern S_160C40_003953F0 D_160C40_0039A5C0;
extern S_1A30B0_003953F0 D_001A30B0[];
extern s32 D_002275EC[];
extern s32 D_001D4D00;
extern s32 D_001D4D04;
extern s32 D_001D52E0;
extern s32 D_001D4B48;
extern s32 D_001D4B4C;
extern s32 D_001D4B54;
extern void func_13CA28(void);
extern s32 func_13B620(void);
extern s32 func_13CDF0(s32);
extern s32 func_13CEB0(void);
extern s32 func_12BC00(void);
extern void func_003A4660(void);
extern void func_003A1598(void);
extern void func_003A1638(s32);
extern void func_13BED0(void);
/* localdecomp:start func_0039A5C0 */
/* from frontbin's func_0039A1E0 (its twin, already C); D_001D4B50 is written as the second word of an
   8-byte pair at D_001D4B4C (Matching-Patterns.md: 'A store in the assembler's lui $at form, kept out of a
   delay slot'), where the twin used the literal address */
typedef struct { s32 f0; s32 f4; } S_0039A5C0;
extern S_0039A5C0 D_001D4B4C_0039A5C0;
__asm__(".extern D_001D4B4C_0039A5C0, 16");
/* Advances a background load one step per call (step number in D_001D4B48: two disc reads, then
   set-up calls) and returns 1 when everything has finished, else 0. While a sound load is in
   progress it only counts frames. */
s32 func_0039A5C0(void) {
    func_13CA28();
    func_13B620();
    if (func_13CDF0(1) != 0) {
        D_001D4D00++;
        if (D_001D52E0 != 1) return 0;
        if (D_001D4D00 < 0x2D1) return 0;
        D_001D4D04 = D_001D52E0;
        D_001D52E0 = 0;
        if (D_001D4B48 < 3) D_001D4B48--;
        func_13CEB0();
        return 0;
    }
    if (func_12BC00() != 0) {
        if (D_001D4D04 == 0) {
            D_001D4D04 = 1;
            D_001D52E0 = 0;
            if (D_001D4B48 < 3) D_001D4B48--;
        }
    }
    switch (D_001D4B48) {
    case 0: {
        S_160C40_003953F0 *disc_toc = &D_160C40_0039A5C0;
        u32 m = 0xFFFFF000;
        s32 a, x, c;
        x = ((disc_toc->f79C4 << 11) + 0xFFF) & m;
        a = D_002275EC[0] - x;
        D_001D4B54 = a;
        x = ((disc_toc->f79B4 << 11) + 0xFFF) & m;
        c = a - x;
        D_001D4B4C_0039A5C0.f4 = c;
        func_003A2A80(c, disc_toc->f79B0 + disc_toc->f79A4, disc_toc->f79B4);
        D_001D4B48++;
        break;
    }
    case 1: {
        S_160C40_003953F0 *disc_toc = &D_160C40_0039A5C0;
        func_003A2A80(D_001D4B54, disc_toc->f79C0 + disc_toc->f79A4, disc_toc->f79C4);
        D_001D4B48++;
        break;
    }
    case 2:
        if (D_001D4B4C != 0) return 0;
        func_003A4660();
        func_003A1598();
        D_001D4B48++;
        break;
    case 3:
        func_13B620();
        if (D_001A30B0[0].f90 == 0xFFFFFFFF) break;
        D_001D4B48++;
        break;
    case 4:
        func_003A1638(0);
        D_001D4B48++;
        break;
    case 5:
        func_13B620();
        if (D_001A30B0[0].f94 == 0xFFFFFFFF) return 0;
        func_13BED0();
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0039A5C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039A7F8);
