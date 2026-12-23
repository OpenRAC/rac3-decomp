#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003A9150(void);
extern long func_003A9830(s32 src, s32 dst, s32 w, s32 h);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003A9150();
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
typedef struct {
    u8 pad[0x84];
    s32 f84;
} Struct227600;
extern void func_003A9050(void);
extern void func_003A9A40(void);
extern void func_003A9440(s32, unsigned long);
extern void func_003A92F0(s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_003A96D8(void);
extern void func_003A9678(void);
extern void func_003A9618();
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003A9338(s32, u32);
extern void func_003A9740(void);
extern void func_003A9500(s32, s32, s32, s32);
extern void func_003A91D0();
extern void func_003A9108(void);
extern void func_003A9AD0();


extern u32 D_001D545C;
extern u32 D_00334CB0[];
extern s32 D_001DA058;
extern s32 D_001D5BA4;
extern void func_003A90A0(void);
/* localdecomp:start func_003A9050 */
extern u8 *D_001D6EEC_003A9050;
extern s32 func_0038DFB8_003A9050(s32, s32, f32);
extern f32 func_0038DE98_003A9050(f32, f32);
extern f32 func_003828C0_003A9050(f32, f32);
extern void func_0038D200_003A9050(f32 *, void *, f32);
extern s32 func_0038CEB0_003A9050(void *);
typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } E_3A3028_003A9050;
extern E_3A3028_003A9050 *D_001D6EEC_003A8850_003A9050;
extern f32 D_001D6EF0_003A9050;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } E_3A3128_003A9050;
extern s32 D_001D4B00_003A9050;
extern s32 D_001D4B04_003A9050;
extern s32 D_001D4B30_003A9050;
extern s32 D_001D4B34_003A9050;
extern E_3A3128_003A9050 D_0022DF20_3A88E8_003A9050[];
extern s32 func_11F1E0_003A9050();
extern u8 D_001D7FC0_003A9050;
extern s32 D_001D8000_003A9050;
extern s32 D_001D8004_003A9050;
extern s32 D_001D8008_003A9050;
extern s32 D_001D800C_003A9050;
extern s32 D_001D8010_003A9050;
extern void func_0038CFA8_003A9050(s32, s32);
extern u32 D_001D8010_003A8BE8_003A9050;
extern u32 D_001D8004_003A8BE8_003A9050;
extern s32 D_001D8000_003A9050;
extern s32 D_001D8008_003A9050;
extern s32 func_003A8B28_003A9050(s32);
extern s32 D_001DA034_003A9050;
extern u8 D_00142BA0_003A9050[];
extern s32 D_00227400_003A9050[];
extern u8 D_00143A07_003A9050[];
extern u8 D_00160C40_003A8C70_003A9050[];
extern void func_00392F98_003A9050(s32 *);
extern void func_003A8D38(s32, s32, s32, s32, s32);
extern u8 D_001A30B0_003A9050[];
extern s32 D_001DA030_003A9050;
extern s32 D_001DA034_003A9050;
extern s32 D_001DA038_003A9050;
extern s32 D_001DA03C_003A9050;
extern s32 D_001DA040_003A9050;
extern s32 D_001DA044_003A9050;
extern s16 D_001CD018_003A9050[];
extern void func_13CF80_003A9050();
extern void func_11F0A0_003A9050();
extern void func_003A5830();
extern void func_003A2028();
extern void func_0038A618();
extern void func_003A1140();
extern s32 D_001D4D40_003A9050;
extern void *D_001DA044_003A8E10;
extern u8 D_001A30B0_003A9050[];
extern void (*D_001D5BD4_003A9050)(s32);
extern s32 D_00227460_003A9050[];
extern s32 D_001D5B90_003A9050;
extern s32 D_001D5BD8_003A9050;
extern void func_0038A618(s32);
extern void func_003A1D30(void *, s32, s32);
extern void func_003A2100(void);
extern s32 D_001425AC_003A9050[];
extern s16 D_0016C5A8_003A9050[];
extern s32 D_001D4D40_003A9050;
extern void func_003931D0(s32, s32);
extern void func_0038CF30();

extern u32 D_001D545C_003A9050;
extern u32 D_00334CB0_003A9050[];
extern s32 D_001DA058_003A9050;
extern s32 D_001D5BA4_003A9050;
extern void func_003A90A0_003A9050(void);

/* Sets the size of each display-list (DMA packet) buffer from a table indexed by D_001D545C
   (entry 0 when out of range) and a 0x1E000-byte reserve, then recomputes the buffer limits. */
void func_003A9050(void) {
    u32 index = D_001D545C_003A9050;

    if (index >= 0x25) {
        index = 0;
    }
    D_001D5BA4_003A9050 = 0x1E000;
    D_001DA058_003A9050 = D_00334CB0_003A9050[index];
    func_003A90A0_003A9050();
}
/* localdecomp:end func_003A9050 */

extern s32 D_001DA05C;
extern s32 D_001DA048[];
extern s32 D_001DA058;
extern s32 D_001D5BA4;
extern s32 D_001D5BA8;
extern s32 D_001D9D30;
extern s32 D_001D9D34;
extern s32 D_001D9D38;
/* localdecomp:start func_003A90A0 */
/* Retail reaches D_001D5BA4, D_001D5BA8, D_001DA058, D_001DA05C and
   D_001D9D34/38 through lui/%lo; D_001D9D30 through $gp (same as func_003A9150). */
__asm__(".extern D_001D5BA4, 16");
__asm__(".extern D_001D5BA8, 16");
__asm__(".extern D_001D9D34, 16");
__asm__(".extern D_001D9D38, 16");
__asm__(".extern D_001DA058, 16");
__asm__(".extern D_001DA05C, 16");

/* Recomputes the limit addresses of the current packet buffer: its end, rounded down to 8 KB,
   less each of the two reserves, plus a third limit 0x2000 bytes below the first. */
void func_003A90A0(void) {
    u32 end = (D_001DA048[D_001DA05C] + D_001DA058) & 0xFFFFE000;
    s32 soft_limit = end - D_001D5BA4;
    D_001D9D34 = end - D_001D5BA8;
    D_001D9D38 = soft_limit - 0x2000;
    D_001D9D30 = soft_limit;
}
/* localdecomp:end func_003A90A0 */

extern Struct227600 D_00227580;
extern s32 D_001DA048[];
extern u32 *D_001DA050_g;
extern s32 D_001DA05C_g;
extern void func_003A90A0(void);
/* localdecomp:start func_003A9108 */
extern Struct227600 D_00227580_003A9108;
extern s32 D_001DA048_003A9108[];
extern u32 *D_001DA050_g_003A9108;
extern s32 D_001DA05C_g_003A9108;
extern void func_003A90A0_003A9108(void);
/* Resets packet writing to the first of the two buffers: takes both buffer addresses from
   D_00227580, points the write pointer at buffer 0 and recomputes the limits. */
void func_003A9108(void) {
    u8 *buffer_info = (u8 *)&D_00227580_003A9108;
    D_001DA048_003A9108[0] = *(s32 *)(buffer_info + 0xC);
    D_001DA048_003A9108[1] = *(s32 *)(buffer_info + 0x10);
    D_001DA050_g_003A9108 = *(u32 **)(buffer_info + 0xC);
    D_001DA05C_g_003A9108 = 0;
    func_003A90A0_003A9108();
}
/* localdecomp:end func_003A9108 */

/* func_003A9150 (frontbin), PAL retail bytes, compiled with the file's own flags
   (src/frontbin/3A53E8.c: -mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division).

   Retail reaches D_001D5BA4, D_001D5BA8, D_001DA050, D_001DA058, D_001DA05C,
   D_001D9D34 and D_001D9D38 through lui/%lo and D_001D9D30 through $gp.  With
   -G8 every one of them is small data, so gcc emits a $gp reference and the
   assembler keeps it.  The size hints below tell the assembler these seven
   are not small data (16 > the -G8 limit), so it expands each $gp reference
   into the lui/%lo form retail has; D_001D9D30 keeps no hint and stays on
   $gp, as in retail. */

/* localdecomp:start func_003A9150 */
extern s32 D_001D5BA4;
extern s32 D_001D5BA8;
extern s32 D_001D9D30;
extern s32 D_001D9D34;
extern s32 D_001D9D38;
extern u8 D_001DA048_003A9150[];
extern s32 D_001DA050;
extern s32 D_001DA058;
extern s32 D_001DA05C;

/* Ps2EeAs (retail's assembler) did not know these sizes and used lui/%lo;
   the size hints reproduce that with the file's own assembler. */
__asm__(".extern D_001D5BA4, 16");
__asm__(".extern D_001D5BA8, 16");
__asm__(".extern D_001D9D34, 16");
__asm__(".extern D_001D9D38, 16");
__asm__(".extern D_001DA050, 16");
__asm__(".extern D_001DA058, 16");
__asm__(".extern D_001DA05C, 16");

/* Switches to the other packet buffer: moves the write pointer to its start and recomputes the
   limit addresses. */
void func_003A9150(void) {
    s32 soft_limit;
    s32 other_index;
    s32 base;
    s32 end;

    other_index = 1 - D_001DA05C;
    base = *(s32 *)(D_001DA048_003A9150 + (other_index * 4));
    end = (base + D_001DA058) & 0xFFFFE000;
    D_001DA05C = other_index;
    soft_limit = end - D_001D5BA4;
    D_001DA050 = base;
    D_001D9D34 = end - D_001D5BA8;
    D_001D9D38 = soft_limit - 0x2000;
    D_001D9D30 = soft_limit;
}
/* localdecomp:end func_003A9150 */

extern volatile s32 D_001D8014_003A91D0;
extern s32 D_001DA060_g_003A91D0;
extern s32 D_001DA060_003A91D0;
extern s32 D_001DA058_003A91D0;
extern s32 D_001DA05C_003A91D0;
extern s32 D_001DA048_003A91D0[];
extern u32 *D_001DA050_003A91D0;
extern s32 *func_12D650();
extern void func_12D938();
extern void func_11F0A0();
extern void func_003D9DA8();
extern void func_003A9150();
/* localdecomp:start func_003A91D0 */
__asm__(".extern D_001D8014_003A91D0, 4");
__asm__(".extern D_001DA060_g_003A91D0, 4");
/* DMA busy flags: the DMA interrupt handler func_003A9B40 clears their bits. */
extern volatile s32 D_001D8014_003A91D0;
extern s32 D_001DA060_g_003A91D0;
extern s32 D_001DA060_003A91D0;
extern s32 D_001DA058_003A91D0;
extern s32 D_001DA05C_003A91D0;
extern s32 D_001DA048_003A91D0[];
extern u32 *D_001DA050_003A91D0;
extern s32 *func_12D650();
extern void func_12D938();
extern void func_11F0A0();
extern void func_003D9DA8();
extern void func_003A9150();
extern void func_003A92F0(s32);
/* Closes the current packet buffer with an end tag and starts sending it as a DMA chain on
   channel 1, tracking the largest size used. When the buffer overflowed it also waits and swaps
   buffers, except that an overflowing second buffer is dropped instead of sent. */
void func_003A91D0(void) {
    s32 used;
    s32 flags;
    s32 overflowed;
    s32 peak_used;
    s32 *channel;
    used = (s32)D_001DA050_003A91D0 - D_001DA048_003A91D0[D_001DA05C_003A91D0];
    flags = D_001D8014_003A91D0 | 0x1F;
    peak_used = D_001DA060_003A91D0;
    if (used >= peak_used) peak_used = used;
    D_001D8014_003A91D0 = flags;
    overflowed = D_001DA058_003A91D0 < used;
    D_001DA060_g_003A91D0 = peak_used;
    if (0 == overflowed || D_001DA05C_003A91D0 == 0) {
        D_001DA050_003A91D0[0] = 0x70000000;
        D_001DA050_003A91D0[1] = 0;
        D_001DA050_003A91D0[2] = 0;
        D_001DA050_003A91D0[3] = 0;
        channel = func_12D650(1);
        *channel |= 0xC0;
        func_11F0A0(0);
        func_12D938(channel, D_001DA048_003A91D0[D_001DA05C_003A91D0]);
        if (overflowed != 0) {
            func_003A92F0(1);
            func_003A9150();
        }
    } else {
        D_001D8014_003A91D0 = 0;
        func_003D9DA8();
    }
}
/* localdecomp:end func_003A91D0 */

/* localdecomp:start func_003A92F0 */
__asm__(".extern D_001D8014, 4");
extern s32 D_001D8014;
extern void func_0038CB50(s32);
/* Waits, spinning in short delays, until none of the bits in mask remain set in the packet
   transfer flags (D_001D8014). */
void func_003A92F0(s32 mask) {
    while (D_001D8014 & mask) {
        func_0038CB50(0x400);
    }
}
/* localdecomp:end func_003A92F0 */

extern u32 *D_001DA050_003A9338;
/* localdecomp:start func_003A9338 */
extern u32 *D_001DA050_003A9338_003A9338;
/* Appends a DMA ref tag to the packet, so that qwords quadwords are read from data. */
void func_003A9338(s32 data, u32 qwords) {
    D_001DA050_003A9338_003A9338[0] = qwords | 0x30000000;
    D_001DA050_003A9338_003A9338[1] = data;
    D_001DA050_003A9338_003A9338[2] = 0;
    D_001DA050_003A9338_003A9338[3] = 0;
    D_001DA050_003A9338_003A9338 += 4;
}
/* localdecomp:end func_003A9338 */

LINKER_REMNANT("asm/remnants", func_003A9388);

/* PAL candidate for func_003A9390.
 *
 * Retail reaches the packet pointer global two different ways in this one
 * function: the reads (and the last write) are the split lui/lw form, while the
 * write in the jal delay slot is a $gp relative store.  That is the documented
 * "mixed access in one function" shape: the assembler expands a $gp access of a
 * symbol it knows is not small data into lui/lw, and keeps $gp in a branch
 * delay slot where it cannot expand.
 *
 * So the reads use an alias of the global whose size the assembler is told
 * (16, not small data), and the delay slot store uses the file's own sized
 * declaration, which stays $gp relative. */

/* localdecomp:start func_003A9390 */
extern u32 *D_001DA050_003A9390;
extern void func_0038CD28(u32 *, s32, s32);
extern u32 *D_001DA050_003A9390_x;
__asm__(".extern D_001DA050_003A9390_x, 16");
/* Appends a VIF unpack to the packet that loads qwords quadwords (four 32-bit values each) to VU
   address vu_address, with the data copied in after it. */
void func_003A9390(u32 vu_address, s32 data, u32 qwords) {
    D_001DA050_003A9390_x[0] = qwords | 0x10000000;
    D_001DA050_003A9390_x[1] = 0;
    D_001DA050_003A9390_x[2] = 0x1000404;
    D_001DA050_003A9390_x[3] = vu_address | (qwords << 16) | 0x6C000000;
    D_001DA050_003A9390 = (u32 *)((u8 *)D_001DA050_003A9390_x + 0x10);
    func_0038CD28(D_001DA050_003A9390, data, qwords << 4);
    D_001DA050_003A9390_x = (u32 *)((u8 *)D_001DA050_003A9390_x + (qwords << 4));
}
/* localdecomp:end func_003A9390 */

LINKER_REMNANT("asm/remnants", func_003A9438);

extern u32 *D_001DA050_003A9440;
/* localdecomp:start func_003A9440 */
/* Appends a packet that writes value to the GS register numbered reg. */
void func_003A9440(s32 reg, unsigned long value)
{
    *(u32 *)(D_001DA050 + 0) = 0x10000002u;
    *(u32 *)(D_001DA050 + 4) = 0;
    *(u32 *)(D_001DA050 + 8) = 0;
    *(u32 *)(D_001DA050 + 12) = 0x50000002u;
    *(u32 *)(D_001DA050 + 16) = 0x8001u;
    *(u32 *)(D_001DA050 + 20) = 0x10000000u;
    *(u32 *)(D_001DA050 + 24) = 0x0eu;
    *(u32 *)(D_001DA050 + 28) = 0;
    *(unsigned long *)(D_001DA050 + 32) = value;
    *(u32 *)(D_001DA050 + 40) = reg;
    *(u32 *)(D_001DA050 + 44) = 0;
    D_001DA050 += 48;
}
/* localdecomp:end func_003A9440 */

LINKER_REMNANT("asm/remnants", func_003A94F8);

/* PAL candidate for func_003A9500 (US draft func_003A3FB0).

   Retail reaches the global pointer D_001DA050 through `lui`/`lw` for every
   load of the pointer - the address is re-materialised in the register each
   load goes into - but through `$gp` for the store that writes the advanced
   pointer back.  One symbol cannot be reached both ways, so the loads use
   their own name and the store uses the sized one, exactly like the matched
   func_003C30C0 in this repository does for the same global (0x1DA050). */

/* localdecomp:start func_003A9500 */
typedef struct { u8 pad[0x150]; s16 w; s16 h; } S_1CFEC0_3A3FB0;
extern S_1CFEC0_3A3FB0 D_001CFEC0_003A9500;
extern u32 *D_001DA050_003A9500;
extern u32 *D_001DA050_003A9500_lui;
__asm__(".extern D_001DA050_003A9500_lui, 16");
/* Appends a packet that sets the GS scissor rectangle to x0..x1, y0..y1, clamped to the screen
   size. */
void func_003A9500(s32 x0, s32 x1, s32 y0, s32 y1) {
    s32 max_x = D_001CFEC0_003A9500.w - 1;
    s32 max_y = D_001CFEC0_003A9500.h - 1;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (max_x < x1) x1 = max_x;
    if (max_y < y1) y1 = max_y;
    D_001DA050_003A9500_lui[0] = 0x10000002;
    D_001DA050_003A9500_lui[1] = 0;
    D_001DA050_003A9500_lui[2] = 0;
    D_001DA050_003A9500_lui[3] = 0x50000002;
    D_001DA050_003A9500_lui[4] = 0x8001;
    D_001DA050_003A9500_lui[5] = 0x10000000;
    D_001DA050_003A9500_lui[6] = 0xE;
    D_001DA050_003A9500_lui[7] = 0;
    *(unsigned long *)(D_001DA050_003A9500_lui + 8) = (unsigned long)x0 | ((unsigned long)x1 << 16) | ((unsigned long)y0 << 32) | ((unsigned long)y1 << 48);
    D_001DA050_003A9500_lui[10] = 0x40;
    D_001DA050_003A9500_lui[11] = 0;
    D_001DA050_003A9500 = D_001DA050_003A9500_lui + 12;
}
/* localdecomp:end func_003A9500 */

extern u32 *D_001DA050_g;
extern u8 D_001D7830[];
/* localdecomp:start func_003A9618 */
extern u32 *D_001DA050_g_003A9618;
extern u8 D_001D7830_003A9618[];
/* Appends a reference to the prepared 3-quadword GIF packet D_001D7830 (probably a preset of GS
   register state). */
void func_003A9618(void) {
    D_001DA050_g_003A9618[0] = 0x30000003;
    D_001DA050_g_003A9618[1] = (u32)D_001D7830_003A9618;
    D_001DA050_g_003A9618[2] = 0;
    D_001DA050_g_003A9618[3] = 0x50000003;
    D_001DA050_g_003A9618 += 4;
}
/* localdecomp:end func_003A9618 */

extern u32 *D_001DA050_g;
extern u8 D_001D7300[];
/* localdecomp:start func_003A9678 */
extern u32 *D_001DA050_g_003A9678;
extern u8 D_001D7300_003A9678[];
/* Appends a reference to the prepared 3-quadword GIF packet D_001D7300 (probably a preset of GS
   register state). */
void func_003A9678(void) {
    D_001DA050_g_003A9678[0] = 0x30000003;
    D_001DA050_g_003A9678[1] = (u32)D_001D7300_003A9678;
    D_001DA050_g_003A9678[2] = 0;
    D_001DA050_g_003A9678[3] = 0x50000003;
    D_001DA050_g_003A9678 += 4;
}
/* localdecomp:end func_003A9678 */

extern u32 *D_001DA050_g;
extern u8 D_001D7330[];
/* localdecomp:start func_003A96D8 */
/* func_003A96D8: PAL frontbin. Retail reads D_001DA050 through lui/%lo (not $gp) and
   writes it back through $gp in the jr delay slot: the reads use a per-function alias
   declared sized 16 for the assembler, the final store uses the file's sized global. */
__asm__(".extern D_001DA050_003A96D8, 16");
extern u32 *D_001DA050_003A96D8;

/* Appends a reference to the prepared 4-quadword GIF packet D_001D7330 (probably a preset of GS
   register state). */
void func_003A96D8(void) {
    D_001DA050_003A96D8[0] = 0x30000004;
    D_001DA050_003A96D8[1] = (u32)D_001D7330;
    D_001DA050_003A96D8[2] = 0;
    D_001DA050_003A96D8[3] = 0x50000004;
    D_001DA050_g = D_001DA050_003A96D8 + 4;
}
/* localdecomp:end func_003A96D8 */

LINKER_REMNANT("asm/remnants", func_003A9738);

extern u32 *D_001DA050_003A9740;
extern u8 D_00142120[];
extern u8 D_001D5330[];
extern void func_0038CC88();
/* localdecomp:start func_003A9740 */
__asm__(".extern D_001DA050_003A9740, 16");
extern u32 *D_001DA050_003A9740;
extern u8 D_00142120[];
extern u8 D_001D5330[];
extern void func_0038CC88();
/* Appends a reference to the prepared 9-quadword GIF packet D_00142120, then an inline
   3-quadword GIF packet copied from D_001D5330. */
void func_003A9740(void) {
    D_001DA050_003A9740[0] = 0x30000009;
    D_001DA050_003A9740[1] = (u32)D_00142120;
    D_001DA050_003A9740[2] = 0;
    D_001DA050_003A9740[3] = 0x50000009;
    D_001DA050_003A9740 += 4;
    D_001DA050_003A9740[0] = 0x10000003;
    D_001DA050_003A9740[1] = 0;
    D_001DA050_003A9740[2] = 0;
    D_001DA050_003A9740[3] = 0x50000003;
    D_001DA050_g = D_001DA050_003A9740 + 4;
    func_0038CC88(D_001DA050_003A9740 + 4, D_001D5330, 0x30);
    D_001DA050_003A9740 = (u32 *)((u8 *)D_001DA050_003A9740 + 0x30);
}
/* localdecomp:end func_003A9740 */

LINKER_REMNANT("asm/remnants", func_003A9820);

extern void func_12C9A0(s32, s16, s16, s16, s16, s16, s16, s16);
/* localdecomp:start func_003A9830 */
#include "vu0.h"
/* Appends the packets that upload a 32-bit w by h image from src to GS memory at dst, in strips
   of 32 lines, and returns the matching TEX0 register value (without CLUT settings). */
long func_003A9830(s32 src, s32 dst, s32 w, s32 h) {
    s32 log2_width, log2_height, width_zeros, height_zeros, last_byte;
    s32 bytes_left, strip_bytes, offset;
    s32 tag;
    width_zeros = plzcw_asm(w);
    log2_width = 0x1E - width_zeros;
    if (w & (w - 1)) log2_width++;
    strip_bytes = w << 7;
    height_zeros = plzcw_asm(h);
    log2_height = 0x1E - height_zeros;
    if (h & (h - 1)) log2_height++;
    bytes_left = w * (h << 2);
    last_byte = bytes_left - 1;
    bytes_left = (last_byte + strip_bytes) & -strip_bytes;
    offset = 0;
    while (bytes_left > 0) {
        *(s32 *)(D_001DA050 + 0) = 0x10000006;
        *(s32 *)(D_001DA050 + 4) = 0;
        *(s32 *)(D_001DA050 + 8) = 0;
        *(s32 *)(D_001DA050 + 0xC) = 0x50000006;
        bytes_left -= strip_bytes;
        D_001DA050 = D_001DA050 + 0x10;
        func_12C9A0(D_001DA050, (dst + offset) >> 8, w >> 6, 0, 0, 0, w, 0x20);
        tag = D_001DA050;
        D_001DA050 = tag + 0x60;
        *(s32 *)(tag + 0x60) = (strip_bytes >> 4) | 0x30000000;
        *(s32 *)(D_001DA050 + 4) = src + offset;
        *(s32 *)(D_001DA050 + 8) = 0;
        *(s32 *)(D_001DA050 + 0xC) = (strip_bytes >> 4) | 0x50000000;
        offset += strip_bytes;
        D_001DA050 = D_001DA050 + 0x10;
    }
    return (dst >> 8) | ((long)(w >> 6) << 14) | ((long)log2_width << 26) | ((long)log2_height << 30) | (0x8000UL << 19);
}
/* localdecomp:end func_003A9830 */

/* Candidate for func_003A9A40 (PAL frontbin).
   Retail reaches D_001DA068/D_001DA06C with lui/lo (not $gp): the compiler emits a
   plain `lw $2,sym` for a small-data scalar and the assembler turns that into the
   $gp form because the symbol's size (4) says it is small data.  Declaring the size
   as 16 before the first use tells the assembler the symbol is not small data, so
   it expands the macro to lui + access, the way retail has it. */

/* localdecomp:start func_003A9A40 */
__asm__(".extern D_001DA068, 16");
__asm__(".extern D_001DA06C, 16");
extern s32 D_001DA068;
extern s32 D_001DA06C;
extern void func_003A9B40();
extern void func_003A9C40();
extern s32 func_11EB30();
extern void func_11F9A8();
/* If not yet installed, enables the channel 1 bit in the DMAC status register and installs two
   interrupt handlers (causes 1 and 15, probably DMAC), then enables cause 1. */
void func_003A9A40(void) {
    if (D_001DA068 == 0 && D_001DA06C == 0) {
        volatile u32 *dmac_status = (volatile u32 *)0x1000E010;
        if ((*dmac_status & 0x20000) == 0) {
            *(u32 *)0x1000E010 = 0x20000;
        }
        D_001DA068 = func_11EB30(1, func_003A9B40, 0);
        D_001DA06C = func_11EB30(0xF, func_003A9C40, 0);
        func_11F9A8(1);
    }
}
/* localdecomp:end func_003A9A40 */

extern s32 D_001DA068;
extern s32 D_001DA06C;
extern void func_11EB50(s32, s32);
extern void func_11F940(s32);
/* localdecomp:start func_003A9AD0 */
/* Undoes the handler installation: toggles off the channel 1 bit of the DMAC status register,
   removes both interrupt handlers and clears their ids. Same code as boot_elf's func_003A9E88. */
void func_003A9AD0(void) {
    if (*(volatile u32 *)0x1000E010 & 0x20000) {
        *(volatile u32 *)0x1000E010 = 0x20000;
    }
    func_11EB50(1, D_001DA068);
    func_11EB50(15, D_001DA06C);
    func_11F940(1);
    D_001DA068 = 0;
    D_001DA06C = 0;
}
/* localdecomp:end func_003A9AD0 */

ASM_FUNC("asm/handwritten", func_003A9B40);

ASM_FUNC("asm/handwritten", func_003A9C40);
