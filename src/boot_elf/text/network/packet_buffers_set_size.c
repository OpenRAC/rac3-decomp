#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003A9588(void);
extern void func_003A9508(void);
extern long func_003A9BE8(s32 src, s32 dst, s32 w, s32 h);
extern void func_003A97F8(s32, unsigned long);
typedef struct {
    u8 pad[0x84];
    s32 f84;
} Struct227600;
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003A99D0();
extern void func_003A9A90(void);
extern void func_003A9A30(void);
extern void func_003A94C0(void);
extern void func_003A9508();
extern void func_003A96F0(s32, u32);
extern void func_003A9AF8(void);
extern void func_003A98B8(s32, s32, s32, s32);
extern void func_003A9408(void);
extern void func_003A9DF8(void);
extern void func_003A9588();
extern void func_003A9E88(void);
extern void func_003A9E88();
/* --- end of declarations from other files --- */

/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
extern u8 D_001A30B0[];
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern s32 D_001D6E1C;
extern u8 D_1A3100[];
extern void func_13CA28(void);
extern s32 func_13B620(void);
extern void func_13C170(void);
extern s32 func_12C908(s32);
extern void func_003A5A20(void);
typedef struct { u8 x0; s8 x1; s8 x2; s8 x3; u16 x4; u16 x6; s32 x8; s32 xC; u32 x10; s32 x14; s32 x18; u8 pad[0x60-0x1C]; } S_3A0200;
extern S_3A0200 D_0022D430[];
extern s32 D_0022D8B0[];
extern void func_003C2C38(s32 p);
typedef struct O2_3A02D8 { u8 pad[8]; void *f8; } O2_3A02D8;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; O2_3A02D8 *f68; } O_3A02D8;
typedef struct { O_3A02D8 *f0; u8 pad[0x40]; } S_16C580_3A02D8;
extern S_16C580_3A02D8 D_0016C580_003A5AF8;
extern u32 D_001D54D0;
extern s16 D_001D5BB0[4];
extern s16 D_001D5BB6;
extern s16 D_001D5BB8;
extern s16 D_001D5BBA;
extern s16 D_001D5BBC;
extern O_3A02D8 *func_003C2868_003A5AF8(s32, s32);
extern void func_003A5AA0(void);
typedef struct { u8 p0[0x20]; s16 f20; } S_16C580_3A0D58;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A0D58;
extern S_16C580_3A0D58 D_16C580_003A6578;
extern f32 func_00382918(void);
extern void func_003C4FD0(f32 *v, f32 r);
typedef struct { u8 pad[0x30]; s32 f30; u8 pad2[0x38]; s32 f6C; } S_225780;
typedef struct { s32 v[0x53]; } E_160C40;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad2[0xB0]; E_160C40 e[1]; } S_160C40;
extern S_225780 D_00225700_003A6C08;
extern S_160C40 D_160C40;
extern s32 func_003A2998(s32, s32, s32);
extern s32 func_003A2B50(s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A1438;
typedef struct {
    u8 pad[0x10]; V4_3A1438 f10; u8 pad20[0x40 - 0x20]; u8 f40; u8 f41; u8 pad42[2]; f32 f44;
    u8 pad48[0x61 - 0x48]; u8 f61; u8 pad62; u8 f63; u8 pad64[4]; u8 *f68; u8 pad6C[0xAA - 0x6C]; s16 fAA;
} O_3A1438;
typedef struct { u8 pad[0x20]; u8 f20; u8 pad21[0x34 - 0x21]; u16 f34; u8 pad36[0xAA - 0x36]; s16 fAA; u8 padAC[0x100 - 0xAC]; } E_3A1438;
typedef struct {
    u8 pad[0x34]; s32 f34; s32 f38; s32 f3C; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x60 - 0x4A]; s8 f60; u8 pad61[0x1A0 - 0x61]; O_3A1438 *f1A0[1];
} S_225780_3A1438;
typedef struct { u8 pad[0x1A0]; unsigned long f1A0; } Pad_3A1438;
typedef struct { u8 pad[0x25C0]; O_3A1438 *f25C0; } S_1A4BE0_3A1438;
extern S_225780_3A1438 D_00225700_003A6C90;
extern S_1A4BE0_3A1438 D_001A4BE0_003A6C90;
extern f32 D_001D9BD0_003A6C90;
extern s32 D_001D5B90_003A6C90;
extern Pad_3A1438 *D_001D52FC_003A6C90;
extern s32 D_00142690_003A6C90[];
extern s32 D_001D4D40_003A6C90;
extern s32 D_001D545C_003A6C90;
extern s32 D_00143950_003A6C90[];
extern s16 D_001CCFD4_003A6C90[];
extern O_3A1438 *D_001DA008;
extern s32 D_001D4B60_003A6C90;
extern E_3A1438 *D_001DA49C_003A6C90;
extern E_3A1438 *D_001DA4A4_003A6C90;
extern void func_003E58D8(void);
extern s32 func_003A1B98(void);
extern void func_003C2D68_003A6C90(O_3A1438 *);
extern void func_0038D200_003A6C90(void *, void *, f32);
extern void func_003A5CC0(O_3A1438 *, s32);
extern void func_0038A2F8_003A6C90(void (*)(), O_3A1438 *);
extern void func_003C7FF0_003A6C90(O_3A1438 *);
extern void func_00381C78(O_3A1438 *, s32);
extern void func_00381BA0(O_3A1438 *);
extern s32 func_00381BC0_003A6C90(void);
extern void func_003D0ED8(void);
extern void func_003A70C8(void);
extern s32 func_003A6C08(s32);
extern s32 func_003A2B50(s32);
extern void func_003E5970(void);
typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } T_3A1870;
typedef struct { u8 pad[0x10]; u8 n; u8 pad11[0xB]; s32 a[1]; } E_3A1870;
typedef struct {
    u8 pad[0x24]; T_3A1870 *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} O_3A1870;
typedef struct {
    u8 pad[0x38]; s32 f38; u8 pad3C[4]; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x54 - 0x4A]; O_3A1870 *f54; u8 pad58[0x64 - 0x58]; u8 *f64; u8 *f68; s32 f6C;
    u8 pad70[0x1A0 - 0x70]; O_3A1870 *f1A0[1];
} S_225780_3A1870;
extern S_225780_3A1870 D_00225700_003A70C8;
extern O_3A1870 *D_001D9BCC;
extern void func_11F0A0(s32);
extern void func_003A0B60(u8 *, u32);
extern O_3A1870 *func_003C2868_003A70C8(s32, s32);
extern s32 D_001D6EF8[2];
typedef struct {
    u8 pad[0x30]; s32 f30; s32 f34; u8 pad38[4]; s32 f3C; u8 pad40[8]; s16 f48; u8 pad4A[2]; s32 f4C;
    u8 pad50[8]; s32 f58; u8 pad5C[0x68 - 0x5C]; s32 f68; s32 f6C; u8 pad70[0x1E0 - 0x70];
} S_225780_3A1AD0;
typedef struct { u8 pad[8]; s32 f8; s32 fC; u8 pad10[0x14C - 0x10]; } R_3A1AD0;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad1288[0x1300 - 0x1288]; R_3A1AD0 r[1]; } S_160C40_3A1AD0;
typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } S_1CCFD0_3A1AD0;
typedef struct { u8 pad[6]; u8 f6; u8 pad7[9]; } S_143950_3A1AD0;
extern S_225780_3A1AD0 D_00225700_003A7328;
extern S_160C40_3A1AD0 D_160C40_003A7328;
extern S_1CCFD0_3A1AD0 D_1CCFD0_003A7328;
extern S_143950_3A1AD0 D_00143950_003A7328;
extern u32 D_142BA0[];
extern s32 D_002275EC[];
extern u8 D_1A5DC0[];
extern u8 D_001D9960[8];
extern u8 D_001D98A0[8];
extern u8 D_001E2240[];
extern u8 D_001D98E0[8];
extern u8 D_001D9920[8];
extern f32 D_001D5BC8;
extern s32 D_001D5BCC;
extern s32 D_001D5B94;
extern s32 D_001D9BDC_003A7328;
extern s32 D_001D9BE0_003A7328;
extern f32 D_001D9BD0_003A7328[1];
extern s32 D_001D9BD8_003A7328[1];
extern void func_0038CF58(void *, s32, s32);
extern s32 func_003A72F8(s32);
extern void func_0038A618(s32);
extern s32 func_003A6C08(s32);
extern void func_003A70C8(void);
extern void func_003A83E8(void);
extern void func_003A2F68(s32, s32);
extern s32 func_12C908(s32);
extern s32 func_003A1B98(void);
typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[6]; u16 f76; u8 p78[0x1C]; s32 f94; u8 p98[6]; u16 f9E; } S_3A1E48a;
typedef struct { u8 p0[0xC]; u8 bC; u8 pD[0x3B]; s32 f48[1]; } S_3A1E48c;
typedef struct { u8 p0[0x24]; S_3A1E48c *f24; } S_3A1E48d;
typedef struct { u8 p0[0x44]; s16 n44; u8 p46[0x15A]; S_3A1E48d *e[1]; } S_3A1E48b;
typedef struct { u8 p0[0x34]; u16 h34; } S_3A1E48e;
extern S_3A1E48a D_001CCFD0_003A76A0;
extern u8 D_00225900_003A76A0[];
extern S_3A1E48b D_00225700_003A76A0;
extern u8 D_001A4BE0_003A76A0[];
extern S_3A1E48e *D_001D9DD8;
extern s32 D_001D9BDC;
extern s32 D_001D9BE0;
extern s32 D_001D9BD0[1];
extern void func_0038A618(s32);
extern s32 func_12C908(s32);
extern void func_13B620_003A76A0(void);
extern void func_003877A0();
extern void func_003C2C38(s32 p);
typedef struct { u8 pad[0x44]; s16 h44; u8 pad2[0x15A]; s32 tbl[1]; } S_225780_3A2028;
typedef struct { u8 pad[0x28]; s32 f28; } E_3A2028;
extern S_225780_3A2028 D_00225700_3A7708;
extern E_3A2028 *D_001DA49C_3A7708;
extern s32 D_001D5B94;
extern s32 D_001D5B90;
extern s32 D_001D9BC4;
extern s32 D_001D9BC8;
extern s32 D_001D9D1C;
extern void func_003927B0();
extern void func_00392B28();
extern void func_00392698();
extern void func_0039C7F0();
extern void func_003865D0();
extern void func_003C3178();
extern void func_00388348();
extern void func_003A3F70();
extern s32 func_003A6C90();
extern void func_00392730();
extern void func_00388ED8();
extern void func_003A96A8();
extern void func_003A76A0();
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[0x14]; s32 f4C; } S_225780_3A21C0;
extern S_225780_3A21C0 D_00225700_003A7A18;
extern u8 D_00160C40_003A8C70[];
extern u8 D_00142BA0[];
extern u8 D_001A30B0[];
extern u8 D_00143A07[];
extern u8 D_001D52E0;
extern u8 D_13D208[];
extern s32 D_002275EC[];
extern s32 D_001D4BB0;
extern s32 D_001D4BB4;
extern s32 D_001D5B94;
extern s32 D_001D9BC8;
extern void func_003A2028(void);
extern s32 func_003A8B28(s32);
extern void func_13CF80(s32, s32, s32, s32, s32);
extern void func_0038A618(s32);
extern void func_003A96A8(s32);
extern s32 func_12C908(s32);
extern void func_00388348();
extern void func_003916C8(void);
extern void func_11F0A0(s32);
extern void func_003A5830(void);
extern long func_13CDF0_003A7A18(s32);
extern s32 func_13CD28(s32, s32, s32, void *);
extern void func_003A8B90(s32, s32, s32, s32);
extern u32 func_003A8BE8(s32, u32);
extern s32 func_003AFC48(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 func_12A9F0(s32, s32);
extern void func_12D4D8(u8 *);
typedef struct { u8 pad[0x20]; void *p20; u8 pad2[0x1C]; s32 p40; } S2_3A2BC0;
typedef struct { u8 pad[0x30]; s32 f30; u8 pad2[0x1C]; S2_3A2BC0 *f50; u8 pad3[0x14C]; s32 f1A0[4]; } B_3A2BC0;
extern B_3A2BC0 D_00225700;
extern S2_3A2BC0 D_00334B90[];
extern s32 D_001D7000;
extern void *D_001D7080;
extern s32 D_001D7090;
typedef struct { u8 pad[0x48]; s32 f48; s32 f4C; } E_3A2DF8;
extern u8 *D_001D6EEC;
extern f32 D_001D6EF0;
extern s32 D_001DA010[2];
extern u8 *D_001D6EEC;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A2EE0;
typedef struct {
    V4_3A2EE0 v0; V4_3A2EE0 v10;
    f32 f20; f32 f24; f32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C;
    s32 f40; s32 f44; s32 f48; s32 f4C;
} E_3A2EE0;
extern u8 *D_001D6EEC;
extern s32 func_0038DFB8(s32, s32, f32);
extern f32 func_0038DE98(f32, f32);
extern f32 func_003828C0(f32, f32);
extern void func_0038D200(f32 *, void *, f32);
extern s32 func_0038CEB0(void *);
typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } E_3A3028;
extern E_3A3028 *D_001D6EEC_003A8850;
extern f32 D_001D6EF0;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } E_3A3128;
extern s32 D_001D4B00;
extern s32 D_001D4B04;
extern s32 D_001D4B30;
extern s32 D_001D4B34;
extern E_3A3128 D_0022DF20_3A88E8[];
extern s32 func_11F1E0();
extern u8 D_001D7FC0;
extern s32 D_001D8000;
extern s32 D_001D8004;
extern s32 D_001D8008;
extern s32 D_001D800C;
extern s32 D_001D8010;
extern void func_0038CFA8(s32, s32);
extern u32 D_001D8010_003A8BE8;
extern u32 D_001D8004_003A8BE8;
extern s32 D_001D8000;
extern s32 D_001D8008;
extern s32 func_003A8B28(s32);
extern s32 D_001DA034;
extern u8 D_00142BA0[];
extern s32 D_00227400[];
extern u8 D_00143A07[];
extern u8 D_00160C40_003A8C70[];
extern void func_00392F98(s32 *);
extern void func_003A8D38(s32, s32, s32, s32, s32);
extern u8 D_001A30B0[];
extern s32 D_001DA030;
extern s32 D_001DA034;
extern s32 D_001DA038;
extern s32 D_001DA03C;
extern s32 D_001DA040;
extern s32 D_001DA044;
extern s16 D_001CD018[];
extern void func_13CF80();
extern void func_11F0A0();
extern void func_003A5830();
extern void func_003A2028();
extern void func_0038A618();
extern void func_003A1140();
extern s32 D_001D4D40;
extern void *D_001DA044_003A8E10;
extern u8 D_001A30B0[];
extern void (*D_001D5BD4)(s32);
extern s32 D_00227460[];
extern s32 D_001D5B90;
extern s32 D_001D5BD8;
extern void func_0038A618(s32);
extern void func_003A1D30(void *, s32, s32);
extern void func_003A2100(void);
extern s32 D_001425AC[];
extern s16 D_0016C5A8[];
extern s32 D_001D4D40;
extern void func_003931D0(s32, s32);
extern void func_0038CF30();

/* localdecomp:start func_003A9408 */
extern u32 D_001D545C;
extern u32 D_00334CB0[];
extern s32 D_001DA058;
extern s32 D_001D5BA4;
extern void func_003A9458(void);

/* Sets the size of each display-list (DMA packet) buffer from a table indexed by D_001D545C
   (entry 0 when out of range) and a 0x1E000-byte reserve, then recomputes the buffer limits. */
void func_003A9408(void) {
    u32 index = D_001D545C;

    if (index >= 0x25) {
        index = 0;
    }
    D_001D5BA4 = 0x1E000;
    D_001DA058 = D_00334CB0[index];
    func_003A9458();
}
/* localdecomp:end func_003A9408 */

/* localdecomp:start func_003A9458 */
extern s32 D_001DA05C;
extern s32 D_001DA048[];
extern s32 D_001DA058;
extern s32 D_001D5BA4;
extern s32 D_001D5BA8;
extern s32 D_001D9D30;
extern s32 D_001D9D34;
extern s32 D_001D9D38;
/* Recomputes the limit addresses of the current packet buffer: its end, rounded down to 8 KB,
   less each of the two reserves, plus a third limit 0x2000 bytes below the first. */
void func_003A9458(void) {
    u32 end = (D_001DA048[D_001DA05C] + D_001DA058) & 0xFFFFE000;
    s32 soft_limit = end - D_001D5BA4;
    D_001D9D34 = end - D_001D5BA8;
    D_001D9D38 = soft_limit - 0x2000;
    D_001D9D30 = soft_limit;
}
/* localdecomp:end func_003A9458 */

/* localdecomp:start func_003A94C0 */
extern Struct227600 D_00227580;
extern s32 D_001DA048[];
extern u32 *D_001DA050_g;
extern s32 D_001DA05C_g;
extern void func_003A9458(void);
/* Resets packet writing to the first of the two buffers: takes both buffer addresses from
   D_00227580, points the write pointer at buffer 0 and recomputes the limits. */
void func_003A94C0(void) {
    u8 *buffer_info = (u8 *)&D_00227580;
    D_001DA048[0] = *(s32 *)(buffer_info + 0xC);
    D_001DA048[1] = *(s32 *)(buffer_info + 0x10);
    D_001DA050_g = *(u32 **)(buffer_info + 0xC);
    D_001DA05C_g = 0;
    func_003A9458();
}
/* localdecomp:end func_003A94C0 */

/* localdecomp:start func_003A9508 */
extern s32 D_001D5BA4;
extern s32 D_001D5BA8;
extern s32 D_001D9D30;
extern s32 D_001D9D34;
extern s32 D_001D9D38;
extern u8 D_001DA048_003A9508[];
extern s32 D_001DA050;
extern s32 D_001DA058;
extern s32 D_001DA05C;

/* Switches to the other packet buffer: moves the write pointer to its start and recomputes the
   limit addresses. */
void func_003A9508(void) {
    s32 soft_limit;
    s32 other_index;
    s32 base;
    s32 end;

    other_index = 1 - D_001DA05C;
    base = *(s32 *)(D_001DA048_003A9508 + (other_index * 4));
    end = (base + D_001DA058) & 0xFFFFE000;
    D_001DA05C = other_index;
    soft_limit = end - D_001D5BA4;
    D_001DA050 = base;
    D_001D9D34 = end - D_001D5BA8;
    D_001D9D38 = soft_limit - 0x2000;
    D_001D9D30 = soft_limit;
}
/* localdecomp:end func_003A9508 */

/* localdecomp:start func_003A9588 */
__asm__(".extern D_001D8014_003A9588, 4");
__asm__(".extern D_001DA060_g_003A3C80, 4");
extern s32 D_001D8014_003A9588;
extern s32 D_001DA060_g_003A3C80;
extern s32 D_001DA060_003A9588;
extern s32 D_001DA058_003A9588;
extern s32 D_001DA05C_003A9588;
extern s32 D_001DA048_003A9588[];
extern u32 *D_001DA050_003A9588;
extern s32 *func_12D650();
extern void func_12D938();
extern void func_11F0A0();
extern void func_003DA160();
extern void func_003A9508();
extern void func_003A96A8(s32);
/* Closes the current packet buffer with an end tag and starts sending it as a DMA chain on
   channel 1, tracking the largest size used. When the buffer overflowed it also waits and swaps
   buffers, except that an overflowing second buffer is dropped instead of sent. */
void func_003A9588(void) {
    s32 used;
    s32 flags;
    s32 peak_used;
    s32 overflowed;
    s32 *channel;
    used = (s32)D_001DA050_003A9588 - D_001DA048_003A9588[D_001DA05C_003A9588];
    flags = D_001D8014_003A9588 | 0x1F;
    peak_used = D_001DA060_003A9588;
    if (used >= peak_used) peak_used = used;
    D_001D8014_003A9588 = flags;
    overflowed = D_001DA058_003A9588 < used;
    D_001DA060_g_003A3C80 = peak_used;
    if (overflowed == 0 || D_001DA05C_003A9588 == 0) {
        D_001DA050_003A9588[0] = 0x70000000;
        D_001DA050_003A9588[1] = 0;
        D_001DA050_003A9588[2] = 0;
        D_001DA050_003A9588[3] = 0;
        channel = func_12D650(1);
        *channel |= 0xC0;
        func_11F0A0(0);
        func_12D938(channel, D_001DA048_003A9588[D_001DA05C_003A9588]);
        if (overflowed != 0) {
            func_003A96A8(1);
            func_003A9508();
        }
    } else {
        *(volatile s32 *)&D_001D8014_003A9588 = 0;
        func_003DA160();
    }
}
/* localdecomp:end func_003A9588 */

/* localdecomp:start func_003A96A8 */
/* PAL: retail reaches the flag word through $gp (lw $2, -0x489C($gp)), which Ps2EeAs
   only does for a symbol it already knows is small. D_001D8014_003A9588 is the same
   address (0x1D8014) and carries the .extern size hint earlier in this file. */
extern s32 D_001D8014_003A9588;
extern void func_0038CF30(s32);
/* Waits, spinning in short delays, until none of the bits in `mask` remain set in the packet
   transfer flags (D_001D8014). */
void func_003A96A8(s32 mask) {
    while (D_001D8014_003A9588 & mask) {
        func_0038CF30(0x400);
    }
}
/* localdecomp:end func_003A96A8 */

/* localdecomp:start func_003A96F0 */
extern u32 *D_001DA050_003A96F0;
/* Appends a DMA ref tag to the packet, so that `qwords` quadwords are read from `data`. */
void func_003A96F0(s32 data, u32 qwords) {
    D_001DA050_003A96F0[0] = qwords | 0x30000000;
    D_001DA050_003A96F0[1] = data;
    D_001DA050_003A96F0[2] = 0;
    D_001DA050_003A96F0[3] = 0;
    D_001DA050_003A96F0 += 4;
}
/* localdecomp:end func_003A96F0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A9740);

/* localdecomp:start func_003A9748 */
extern u32 *D_001DA050_003A9748;
extern void func_0038D108(u32 *, s32, s32);
/* Appends a VIF unpack to the packet that loads `qwords` quadwords (four 32-bit values each) to
   VU address `vu_address`, with the data at `data` copied in after it. */
void func_003A9748(u32 vu_address, s32 data, u32 qwords) {
    D_001DA050_003A9748[0] = qwords | 0x10000000;
    D_001DA050_003A9748[1] = 0;
    D_001DA050_003A9748[2] = 0x1000404;
    D_001DA050_003A9748[3] = vu_address | (qwords << 16) | 0x6C000000;
    D_001DA050_003A9748 += 4;
    func_0038D108(D_001DA050_003A9748, data, qwords << 4);
    D_001DA050_003A9748 = (u32 *)((u8 *)D_001DA050_003A9748 + (qwords << 4));
}
/* localdecomp:end func_003A9748 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A97F0);

/* localdecomp:start func_003A97F8 */
extern u32 *D_001DA050_003A97F8;
/* Appends a packet that writes `value` to the GS register numbered `reg`. */
void func_003A97F8(s32 reg, unsigned long value) {
    D_001DA050_003A97F8[0] = 0x10000002;
    D_001DA050_003A97F8[1] = 0;
    D_001DA050_003A97F8[2] = 0;
    D_001DA050_003A97F8[3] = 0x50000002;
    D_001DA050_003A97F8[4] = 0x8001;
    D_001DA050_003A97F8[5] = 0x10000000;
    D_001DA050_003A97F8[6] = 0xE;
    D_001DA050_003A97F8[7] = 0;
    *(unsigned long *)(D_001DA050_003A97F8 + 8) = value;
    D_001DA050_003A97F8[10] = reg;
    D_001DA050_003A97F8[11] = 0;
    D_001DA050_003A97F8 += 12;
}
/* localdecomp:end func_003A97F8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A98B0);

/* localdecomp:start func_003A98B8 */
typedef struct { u8 pad[0x150]; s16 w; s16 h; } S_1CFEC0_3A3FB0;
extern S_1CFEC0_3A3FB0 D_001CFEC0_003A98B8;
extern u32 *D_001DA050_003A98B8;
/* Appends a packet that sets the GS scissor rectangle to x0..x1, y0..y1, clamped to the screen
   size. */
void func_003A98B8(s32 x0, s32 x1, s32 y0, s32 y1) {
    s32 max_x = D_001CFEC0_003A98B8.w - 1;
    s32 max_y = D_001CFEC0_003A98B8.h - 1;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (max_x < x1) x1 = max_x;
    if (max_y < y1) y1 = max_y;
    D_001DA050_003A98B8[0] = 0x10000002;
    D_001DA050_003A98B8[1] = 0;
    D_001DA050_003A98B8[2] = 0;
    D_001DA050_003A98B8[3] = 0x50000002;
    D_001DA050_003A98B8[4] = 0x8001;
    D_001DA050_003A98B8[5] = 0x10000000;
    D_001DA050_003A98B8[6] = 0xE;
    D_001DA050_003A98B8[7] = 0;
    *(unsigned long *)(D_001DA050_003A98B8 + 8) = (unsigned long)x0 | ((unsigned long)x1 << 16) | ((unsigned long)y0 << 32) | ((unsigned long)y1 << 48);
    D_001DA050_003A98B8[10] = 0x40;
    D_001DA050_003A98B8[11] = 0;
    D_001DA050_003A98B8 += 12;
}
/* localdecomp:end func_003A98B8 */

/* localdecomp:start func_003A99D0 */
extern u32 *D_001DA050_g;
extern u8 D_001D7830[];
/* Appends a reference to the prepared 3-quadword GIF packet D_001D7830 (probably a preset of GS
   register state). */
void func_003A99D0(void) {
    D_001DA050_g[0] = 0x30000003;
    D_001DA050_g[1] = (u32)D_001D7830;
    D_001DA050_g[2] = 0;
    D_001DA050_g[3] = 0x50000003;
    D_001DA050_g += 4;
}
/* localdecomp:end func_003A99D0 */

/* localdecomp:start func_003A9A30 */
extern u32 *D_001DA050_g;
extern u8 D_001D7300[];
/* Appends a reference to the prepared 3-quadword GIF packet D_001D7300 (probably a preset of GS
   register state). */
void func_003A9A30(void) {
    D_001DA050_g[0] = 0x30000003;
    D_001DA050_g[1] = (u32)D_001D7300;
    D_001DA050_g[2] = 0;
    D_001DA050_g[3] = 0x50000003;
    D_001DA050_g += 4;
}
/* localdecomp:end func_003A9A30 */

/* localdecomp:start func_003A9A90 */
extern u32 *D_001DA050_g;
extern u8 D_001D7330[];
/* Appends a reference to the prepared 4-quadword GIF packet D_001D7330 (probably a preset of GS
   register state). */
void func_003A9A90(void) {
    D_001DA050_g[0] = 0x30000004;
    D_001DA050_g[1] = (u32)D_001D7330;
    D_001DA050_g[2] = 0;
    D_001DA050_g[3] = 0x50000004;
    D_001DA050_g += 4;
}
/* localdecomp:end func_003A9A90 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A9AF0);

/* localdecomp:start func_003A9AF8 */
extern u32 *D_001DA050_003A9AF8;
extern u8 D_00142120[];
extern u8 D_001D5330[];
extern void func_0038D068();
/* Appends a reference to the 9-quadword GIF packet D_00142120, followed by an inline copy of the
   3 quadwords at D_001D5330. */
void func_003A9AF8(void) {
    D_001DA050_003A9AF8[0] = 0x30000009;
    D_001DA050_003A9AF8[1] = (u32)D_00142120;
    D_001DA050_003A9AF8[2] = 0;
    D_001DA050_003A9AF8[3] = 0x50000009;
    D_001DA050_003A9AF8 += 4;
    D_001DA050_003A9AF8[0] = 0x10000003;
    D_001DA050_003A9AF8[1] = 0;
    D_001DA050_003A9AF8[2] = 0;
    D_001DA050_003A9AF8[3] = 0x50000003;
    D_001DA050_003A9AF8 += 4;
    func_0038D068(D_001DA050_003A9AF8, D_001D5330, 0x30);
    D_001DA050_003A9AF8 = (u32 *)((u8 *)D_001DA050_003A9AF8 + 0x30);
}
/* localdecomp:end func_003A9AF8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A9BD8);

/* localdecomp:start func_003A9BE8 */
extern void func_12C9A0(s32, s16, s16, s16, s16, s16, s16, s16);
/* Appends the packets that upload a 32-bit w by h image from `src` to GS memory at `dst`, in
   strips of 32 lines, and returns the matching TEX0 register value (without CLUT settings). */
long func_003A9BE8(s32 src, s32 dst, s32 w, s32 h) {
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
/* localdecomp:end func_003A9BE8 */

/* localdecomp:start func_003A9DF8 */
extern s32 D_001DA068;
extern s32 D_001DA06C;
extern void func_003A9EF8();
extern void func_003A9FF8();
extern s32 func_11EB30();
extern void func_11F9A8();
/* If not yet installed, enables the channel 1 bit in the DMAC status register and installs two
   interrupt handlers (causes 1 and 15, probably DMAC), then enables cause 1. */
void func_003A9DF8(void) {
    if (D_001DA068 == 0 && D_001DA06C == 0) {
        volatile u32 *dmac_status = (volatile u32 *)0x1000E010;
        if ((*dmac_status & 0x20000) == 0) {
            *(u32 *)0x1000E010 = 0x20000;
        }
        D_001DA068 = func_11EB30(1, func_003A9EF8, 0);
        D_001DA06C = func_11EB30(0xF, func_003A9FF8, 0);
        func_11F9A8(1);
    }
}
/* localdecomp:end func_003A9DF8 */

/* localdecomp:start func_003A9E88 */
extern s32 D_001DA068;
extern s32 D_001DA06C;
extern void func_11EB50(s32, s32);
extern void func_11F940(s32);
/* Undoes the handler installation: toggles off the channel 1 bit of the DMAC status register,
   removes both interrupt handlers and clears their ids. */
void func_003A9E88(void) {
    if (*(volatile u32 *)0x1000E010 & 0x20000) {
        *(volatile u32 *)0x1000E010 = 0x20000;
    }
    func_11EB50(1, D_001DA068);
    func_11EB50(15, D_001DA06C);
    func_11F940(1);
    D_001DA068 = 0;
    D_001DA06C = 0;
}
/* localdecomp:end func_003A9E88 */
