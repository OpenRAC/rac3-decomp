#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_00397D60(s32, s32, s32, s32, s32, s32);
extern void func_00398068(void);
extern void func_00398060(void);
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
typedef struct { s16 x; s16 y; } P_3896E8;
typedef struct {
    u8 n0; u8 n1; u8 p2[0x2E];
    u8 k30[0x10];
    u8 k40[0x10];
    P_3896E8 pt[0x10];
    s32 o90[0x10];
    s32 oD0[0x10];
} T_3896E8;
extern T_3896E8 *D_001D55D0_0038E2B0[2];
extern s32 D_001D9BC8_0038E2B0;
extern s32 D_001D5B34;
extern u8 *D_001D5B38;
extern u8 *D_001D5B3C;
extern s32 D_001D5B30;
extern s32 D_001D55E8;
extern s32 D_0031CFD0_0038E2B0[][16];
extern s32 D_0031CF50_0038E2B0[][16];
extern s32 func_0038A028(s32 a, s32 b);
extern s32 func_00389EF0(s32, s32, s32, s32);
extern u8 D_00144440[];
extern u8 D_00143E40[];
extern u8 D_0014A840[];
extern u8 D_0014A240[];
extern void func_0038E1F8(s32, void *, void *);
extern s32 D_001D9BC8[];
extern s32 D_001D9BC8[];
extern s32 D_001D5B34;
extern s32 D_001D55D0[];
extern s32 D_001D55D8[];
extern s32 D_001D55E0[];
extern s32 D_001D55C0;
extern s32 D_001D55C4_0038E530;
extern s32 D_001D55C8;
extern u8 D_0031CF50[];
extern u8 D_0031CFD0[];
extern u8 *D_001D5B38;
extern u8 *D_001D5B3C;
extern s32 D_001D55E8;
extern s32 *D_001D55C4[];
typedef struct { u32 w0; u32 w4; } E_3899B8;
extern E_3899B8 *D_001D55C4_0038E5C8;
extern u8 D_001D5B42;
typedef struct { u32 w0; u32 w4; } E_389B98;
extern s32 D_001D55C8;
extern s32 *D_001D55C4[];
extern s32 func_0038E488(u8 *p, s32 off, s32 *out);
typedef struct { u32 w0; u32 w4; } E_389D18;
typedef struct { s16 ch; s8 adj; u8 end; } K_389D18;
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 h12; s16 h14, h16; } B_38BB50;
typedef struct { u32 w0, w1; } G_38BB50;
extern s32 D_001D5B94;
extern u8 D_001D5B41;
extern s32 D_001D5B48[2];
extern s32 D_001D5B5C[];
extern s32 D_001D4BC0[];
extern s32 D_001D4BC4[];
extern void func_003A98B8(s32, s32, s32, s32);
extern s32 func_0038E488(u8 *p, s32 off, s32 *out);
extern s32 func_0038E928_00390768(u8 *, s32, f32);
extern void func_0038EBC8_00390768(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
extern s32 func_0038E928();
extern s32 func_0038E5C8(void);
extern void func_0038E7A0();
extern void func_0038E7A0();
extern s32 func_0038E928();
extern s32 func_0038E928();
extern s32 func_0038E928();
extern void func_0038EBC8(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern s32 func_0038E928();
extern s32 D_001D55E8;
extern void func_0038E530(s32);
extern void func_0038EBC8_00391240(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
extern s32 func_0038E928_00391240(s32, s32, f32);
extern void func_0038EBC8(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern s32 D_001D55E8;
extern void func_0038E530(s32);
extern void func_0038EBC8(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern s32 D_001D55E8;
extern void func_0038E530(s32);
extern void func_00390768();
extern f32 func_00390FD8(s32, s32, s32, f32);
extern void func_0038EBC8_00391620(s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, unsigned long, f32);
extern void func_0038E2B0();
extern f32 func_00390FD8();
extern s32 D_00143950[];
extern s32 D_001D5520;
extern void func_12A950(void);
extern void func_12BEE8(s32, s32, s32, s32);
extern s32 D_001D4D08[];
extern s32 D_001D4D0C[];
extern s32 D_001D4D10[];
extern s32 D_001D4D14[];
extern s32 D_001D4D18[];
extern s32 D_001D4D1C[];
extern s32 D_001D4CF8[];
extern s32 D_001D4D08_003917E8;
extern s32 D_001D4D0C_003917E8;
extern void func_00391778(void);
typedef struct {
    u8 p0[0x150];
    s16 h150, h152, h154, h156, h158, h15A;
} E_38CC68;
extern unsigned long D_001D0560[];
extern E_38CC68 *D_001D4CF8_00391880;
extern u8 D_001439FD[];
extern s32 D_001D5520;
typedef int Q_38CE40 __attribute__((mode(TI)));
typedef struct { unsigned long v : 9; unsigned long r : 55; } FB_38CE40;
typedef struct {
    unsigned long dx : 12;
    unsigned long dy : 11;
    unsigned long magh : 4;
    unsigned long magv : 2;
    unsigned long p0 : 3;
    unsigned long dw : 12;
    unsigned long dh : 11;
    unsigned long p1 : 9;
} DI_38CE40;
typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long p0 : 16;
    unsigned long id : 14;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs0 : 4;
    unsigned long regs : 60;
} GT_38CE40;
typedef struct {
    u8 p0[0x10];
    FB_38CE40 q10;
    DI_38CE40 q18;
    u8 p20[0x10];
    GT_38CE40 t30;
    FB_38CE40 q40;
    unsigned long q48;
    unsigned long q50;
    u8 p58[0x68];
    GT_38CE40 tC0;
    FB_38CE40 qD0;
    unsigned long qD8;
    unsigned long qE0;
    u8 pE8[0x68];
    s16 h150, h152, h154, h156, h158, h15A, h15C, h15E;
    s16 h160, h162, h164, h166, h168, h16A, h16C, h16E;
    s32 w170;
} E_38CE40;
extern E_38CE40 D_001CFEC0_00391A58[];
extern E_38CE40 *D_001D4CF8_00391A58;
extern s32 D_001A1ED0_00391A58[];
extern s32 D_001D5520;
extern u8 D_001D551D;
extern s32 D_001D4D08_00391A58;
extern s32 D_001D4D0C_00391A58;
extern s32 D_001D4D10_00391A58;
extern s32 D_001D4D14_00391A58;
extern s32 D_001D4D18_00391A58;
extern s32 D_001D4D1C_00391A58;
extern s32 D_001D4D20_00391A58;
extern s32 D_001D4D24_00391A58;
extern s32 D_001D4D28_00391A58;
extern s32 D_001D4D2C_00391A58;
extern s32 D_001D4D30_00391A58;
extern s32 D_001D4D34_00391A58;
extern unsigned long D_001D02D0_00391A58[];
extern unsigned long D_001D0070_00391A58[];
extern unsigned long D_001D07B0_00391A58[];
extern unsigned long D_001D0900_00391A58[];
extern unsigned long D_00141850_00391A58[];
extern unsigned long D_00141990_00391A58[];
extern unsigned long D_00141AD0_00391A58[];
extern unsigned long D_00141DC0_00391A58[];
extern unsigned long D_001420B0_00391A58[];
extern void func_0012C138(void *, s32, s16, s16, s16, s16);
extern int func_0012C638(s32, s32, s32, s32, s32, s32);
extern void func_00391778(void);
extern void func_00391880(s32, s32);
extern void func_0038D068();
extern void func_11F0A0(s32);
extern unsigned long D_001D07E8[];
extern void func_12C4B0(s32);
extern s32 D_001D4CF8[];
extern u32 *D_001DA050;
extern s32 D_001D4CF8_00392698;
extern s32 func_12C820(s32);
extern u32 *D_001DA050;
extern u8 D_1D07B0[], D_1D0900[];
extern u32 *D_001DA050;
extern s32 D_001D4CF8_003927B0;
typedef struct { unsigned long lo : 9; unsigned long hi : 55; } BF_38DC08;
typedef struct { u8 p0[0x160]; s16 h160; s16 h162; s16 h164; s16 h166; u8 p168[4]; u16 h16C; s16 h16E; } S_38DC08;
extern S_38DC08 D_001CFEC0_00392820[];
extern s32 D_001DA050_00392820;
extern long D_001D4C30;
extern void func_0038CF80();
extern int func_0012C638(s32, s32, s32, s32, s32, s32);
extern u32 *D_001DA050;
extern u8 D_001D0070[];
extern u32 *D_001DA050;
extern u8 D_001D7370[];
extern u8 D_001D7390[];
extern u8 D_001D02D0[];
extern u8 D_001D7300[];
extern u32 *D_001DA050_00392C48;
extern void func_003A97F8(s32, unsigned long);
extern s32 D_001D5C78;
typedef struct { s32 a, b; } E_38E;
typedef struct { u8 pad[8]; E_38E e[10]; s32 f58, f5C, f60, f64, f68; u8 f6C; } S_38E;
extern void *func_00392E18();
extern s32 func_0039F308();
typedef struct { u8 p0[8]; struct { s32 id; s32 x; } e[10]; s32 head; s32 tail; } S_E380;
extern u8 D_00142BA0[];
extern void func_00392F98(s32 *);
extern void func_00392F78(s32 *);
typedef struct {
    u8 pad0[0x60];
    s32 active;
    u8 flag64;
    u8 pad65[3];
    s32 mode68;
    u8 flag6C;
} Object_0038E440;
extern s32 D_001D5B94;
extern s32 func_00392E60(Object_0038E440 *, s32 *, s32 *);
extern s32 func_003A12C0(s32, s32, s32, s32, u8 *);
extern void func_00392F78(s32 *);
extern s32 func_0039F308();
typedef struct { u8 pad[0x18]; s16 h18; u8 pad2[0x17C - 0x1A]; s32 x17C; } S_38E5B8;
extern S_38E5B8 D_00142430_003931D0[];
extern s32 D_001D5B74;
extern s32 D_001D9D04;
extern s32 D_001D545C;
extern s32 D_001D4CF0;
extern s32 D_001D4CEC_003931D0;
extern void func_00393120(s32 *);
extern void func_003932D0(void);
extern s32 func_0039F008(s32, s32);
extern u8 D_001D551C;
extern u8 D_001D5BDC;
extern s32 D_001D5C90;
extern s32 D_0022758C;
extern s32 D_001DA058;
extern s32 D_001D5C90;
typedef struct LookupEntry_38E730 {
    u16 key;
    u8 reserved[6];
} LookupEntry_38E730;
extern LookupEntry_38E730 *D_001D9EA4_00393348[];
typedef struct { u8 p0[0x14]; s32 a[8]; s32 b[16]; s32 c[1]; } S_0038E798;
typedef struct { u32 w; u32 x; } E_0038E798;
extern S_0038E798 *D_001D9EA0_003933B0[];
extern E_0038E798 *D_001D9EAC_003933B0[];
extern E_0038E798 *D_001D9EB0_003933B0[];
extern u32 D_001D5D50;
typedef struct { u8 p0[0x14]; s32 a[8]; s32 b[16]; s32 c[1]; } S_38E930;
typedef struct { u32 w0; u16 h4; u8 b6; u8 b7; } E_38E930;
extern S_38E930 * volatile D_001D9EA0_00393548;
extern E_38E930 *D_001D9EAC_00393548;
extern volatile s32 D_001A1F08_00393548[];
extern void func_003933B0_00393548();
extern s32 D_00227600[];
extern s32 D_001D9E98;
extern s32 D_001D9E9C;
typedef struct { s32 f0; s32 f4; u8 p8[0x18]; s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; u8 p3C[0x28]; s32 f64; s32 f68; u8 p6C[4]; s32 f70; u8 p74[8]; s32 f7C; u8 p80[0x10]; } S_EB;
extern S_EB D_00331AE0_00393728[];
extern s32 D_001D5B94_00393728;
extern s32 D_001D9E88_00393728;
extern void func_00393830();
typedef struct S_38EC18 {
    s32 pad0;
    s32 v4, v8, vC;
    void (*f10)(struct S_38EC18 *);
    s32 v14, v18, pad1C;
    s32 a20, a24, a28, a2C;
    void (*a30)(struct S_38EC18 *);
    s32 a34, a38;
    s32 pad3C[11];
    s32 x68;
} S_38EC18;
extern void func_00393918();
typedef struct { s32 pad0; s32 f4; s32 pad8[7]; s32 f24; s32 pad28[15]; s32 id; s32 f68; s32 pad6C[9]; } S_38ED78;
extern S_38ED78 D_00331AE0[];
extern s32 func_00393728();
typedef struct { u16 x0; u16 x2; u16 x4; u8 x6; u8 x7; } E_38ED00;
typedef struct { s32 x0; u8 pad[0x3C]; s16 x40; u8 x42; u8 x43; s32 x44; } S_38ED00;
extern E_38ED00 *D_001D9EA4[];
s32 func_00393348(s32);
typedef struct { u8 pad[0x58]; s32 w; s32 h; union { s32 flags; u8 c; } u; } S_38EDE8;
typedef struct { u8 p0[0x58]; s32 f58; s32 f5C; u32 f60; u8 p64[0x18]; s32 f7C; } S_38EE58;
extern f32 D_00332230[];
extern f32 D_00332290[];
typedef struct { u8 p0[8]; s32 f8; s32 *fC; u8 p1[0x48]; s32 f58; s32 f5C; s32 f60; u8 p2[0x10]; s32 f74; s32 f78; } S;
extern void func_00393BE8(void *);
typedef struct { u8 pad[0x38]; u16 h38; u8 pad2[0xF0 - 0x3A]; } S_38F310;
typedef struct { s32 w0; u8 pad[0x14]; s32 w18; } D_393F38;
extern s32 D_001D9EE8_00393F38;
extern s32 *D_001D9EF0_00393F38;
extern s32 D_001D5D40;
extern s32 D_001D5CAC;
extern s32 D_1D4C60[2];
extern s32 D_1D4C80[2];
extern u8 D_001425C0[];
extern S_38F310 D_001DAA40_00393F38[];
extern D_393F38 D_00331990[];
typedef struct { u8 pad[0x48]; s16 h48; s16 h4A; u8 p2[0x58-0x4C]; s32 w58; s32 w5C; u8 p3[0x70-0x60]; s32 w70; s32 w74; s32 w78; } S_38F3A0;
extern void func_00393F38(s32);
extern s32 D_001D9EE8[];
extern s32 D_001D9EF0[];
extern s32 D_001D5D38;
extern s32 D_001D5CAC;
typedef struct { u8 p0[0x64]; s32 f64; u8 p68[4]; s32 f6C; u8 b70[4]; s32 f74; s32 f78; s32 f7C; } S_390730;
typedef struct { u8 p0[0x148]; f32 f148; f32 f14C; u8 p150[0x70]; s32 f1C0; s32 f1C4; s32 f1C8; s32 f1CC; } P_390730;
typedef struct { u8 p0[8]; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; } T_390730;
typedef struct { u8 p0[0x286C]; s32 f286C; } G_390730;
extern P_390730 *D_001D52FC_00395370;
extern s16 D_001D9EB4;
extern s16 D_001D9EB8;
extern s16 D_001D9EBA;
extern s16 D_001D9EBC;
extern s32 D_001D9EE8_00395370;
extern s32 D_001D9EF0_00395370;
extern s32 D_001D9BC8_00395370;
extern volatile s32 D_001D5D20;
extern volatile s32 D_001D5D24;
extern volatile s32 D_001D5D28;
extern volatile s32 D_001D5D2C;
extern s32 D_001D9F28;
extern s32 D_001D9F2C;
extern s32 D_001D9F30;
extern u8 D_00143A06[];
extern G_390730 D_001A4BE0_00395370;
extern void func_003E41C0(void);
extern f32 func_0038D540(f32, f32);
extern s32 func_003A5748(s32, s32, s32);
extern void func_003E4178(void);
extern s32 func_00393898(s32);
typedef struct { u8 p0[8]; s32 w8; u8 pC[0x44]; s32 w50; s32 w54; s32 w58; s32 w5C; u8 p60[0xC]; s32 w6C; u8 p70[4]; s32 w74; } O_91A18;
extern s32 func_00396D48();
extern void func_00397040();
extern void func_003974B8();
extern void func_00393A70();
extern s16 D_001A666A[];
extern void func_00393BE8(void *);
typedef struct { s16 f0; u8 b2; u8 p3[9]; s32 fC; } O_391B70;
typedef struct { u16 h0; u16 h2; u16 h4; u8 b6; u8 b7; } E_391B70;
extern u8 *D_001D9EA4_003967B0;
extern s32 D_001D9D00_003967B0;
extern s32 func_00382848(s32, s32);
typedef struct S_391D08 {
    s32 f0;
    s32 f4;
    u8 p8[0xC];
    void (*f14)(struct S_391D08 *);
    u8 p18[0x50];
    s32 f68;
    s32 f6C;
    u8 p70[0xC];
    s32 f7C;
    u8 p80[0x10];
} S_391D08;
extern S_391D08 D_00331AE0_00396948[];
extern s32 D_001D9E8C_00396948;
extern void func_00396AB8();
extern void func_00393830();
typedef struct {
    u8 pad[0x84];
    u16 f84;
    u8 pad2[0xF0 - 0x86];
} S_391E30;
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern S_391E30 D_001DAA40[];
typedef struct {
    u8 f0;
    u8 p1[0x37];
    u16 f38;
    u8 p3A[0x50];
    u16 f8A;
    u8 p8C[0xF0 - 0x8C];
} S_391E78;
extern u8 D_001D5EA4;
extern s32 D_001D5E98;
extern s32 D_001D5E9C;
extern s32 D_001D5EA0;
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern s32 D_001427F0[];
extern S_391E78 D_001DAA40_00396AB8[];
extern s32 func_00396A70(void);
extern void func_00393990(s32 id, s32 v);
extern void func_00396770();
extern void func_00397EF0();
extern s32 func_003967A0(void);
extern void func_00393CD8();
extern s32 func_00396658();
typedef struct { u8 p0[0x18]; void (*f18)(void *); u8 p1c[0x74]; } S_391FD8;
extern S_391FD8 D_00331AE0_00396C18[];
extern s32 D_001D9EC0;
extern s32 D_001D9BDC;
extern s32 D_001D9E94;
extern s32 D_001D9DF8;
extern s32 D_001D9DFC;
extern s32 D_001D9E00;
extern s32 D_001D5B94;
typedef struct { s16 a; s16 b; } P_392108;
typedef struct { s32 w; s32 pad; } W_392108;
extern u8 D_001D5EA5;
extern P_392108 *D_001D9EA8[];
extern W_392108 *D_001D9EAC[];
extern W_392108 *D_001D9EB0[];
typedef struct { s32 w; u8 pad[2]; u8 b6; u8 b7; } W_392400;
extern P_392108 *D_001D9EA8_00397040;
extern W_392400 *D_001D9EAC_00397040;
extern u32 *D_001DA050;
extern unsigned long func_00396E18_00397040();
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern s32 D_001D9E94;
typedef int u128_3925F0 __attribute__((mode(TI)));
extern u8 D_001D76F0[];
extern P_392108 *D_001D9EA8_00397230;
extern W_392108 *D_001D9EAC_00397230;
extern s32 D_001DA050_00397230;
extern s32 D_001D9E94;
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern unsigned long func_00396E18(s32);
extern u32 *D_001DA050;
extern unsigned long func_00396E18_003974B8();
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern s32 D_001D9E94;
typedef struct { u32 w0; u16 h4; u8 b6; u8 b7; } E_392A40;
extern P_392108 *D_001D9EA8_00397680;
extern E_392A40 *D_001D9EAC_00397680;
typedef int Q_392A40 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } V4_392A40;
extern u32 *D_001DA050;
extern unsigned long func_00396E18_00397680();
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern Q_392A40 D_001D76F0_00397680[];
extern f32 func_0038D478(f32);
extern f32 func_0038D490(f32);

/* localdecomp:start func_00397A18 */
typedef int Q_392DD8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } V4_392DD8;
extern u32 *D_001DA050;
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern s32 D_001D9E94;
extern f32 func_0038D478(f32);
extern f32 func_0038D490(f32);
/* Draws the texture described by the TEX0 value tex, texels 0 to (tw, th), as a half-transparent
   quad centered on (x, y) and rotated by ang radians. h is the half-size along the direction of
   ang and w the half-size across it. */
void func_00397A18(f32 x, f32 y, f32 w, f32 h, f32 angle, s32 tex_width, s32 tex_height, unsigned long tex0) {
    V4_392DD8 half_along, half_across, center, corner0, corner1, corner2, corner3;
    unsigned long *packet;
    center.x = x;
    center.y = y;
    half_along.x = h * func_0038D490(angle);
    half_along.y = h * func_0038D478(angle);
    half_across.x = -w * func_0038D478(angle);
    half_across.y = w * func_0038D490(angle);
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner1));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner2));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(va));
    }
    {
        Q_392DD8 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner3));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(va));
    }
    D_001DA050[0] = 0x10000007;
    D_001DA050[1] = 0;
    D_001DA050[2] = 0;
    D_001DA050[3] = 0x50000007;
    packet = (unsigned long *)(D_001DA050 + 4);
    D_001DA050 = (u32 *)packet;
    packet[0] = 0xB400000000008001UL;
    packet[1] = 0x53535353106UL;
    packet[2] = tex0;
    packet[3] = 0x154;
    packet[4] = 0x807F7F7F;
    packet[5] = tex_width << 4;
    packet[6] = (unsigned long)(((s32)corner0.x + D_001D4BD0 - 8) | ((long)((s32)corner0.y + D_001D4BD4 - 8) << 16)) | ((long)D_001D9E94 << 32);
    packet[7] = (tex_height << 20) + (tex_width << 4);
    packet[8] = (unsigned long)(((s32)corner1.x + D_001D4BD0 - 8) | ((long)((s32)corner1.y + D_001D4BD4 - 8) << 16)) | ((long)D_001D9E94 << 32);
    packet[9] = 0;
    packet[10] = (unsigned long)(((s32)corner2.x + D_001D4BD0 - 8) | ((long)((s32)corner2.y + D_001D4BD4 - 8) << 16)) | ((long)D_001D9E94 << 32);
    packet[11] = tex_height << 20;
    packet[12] = (unsigned long)(((s32)corner3.x + D_001D4BD0 - 8) | ((long)((s32)corner3.y + D_001D4BD4 - 8) << 16)) | ((long)D_001D9E94 << 32);
    packet[13] = 0;
    D_001DA050 += 0x1C;
}
/* localdecomp:end func_00397A18 */

/* localdecomp:start func_00397D60 */
extern u32 *D_001DA050_00397D60;
extern int func_12C9A0(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_11F0A0(s32);
extern int func_12CCC8(void *, s32);
/* Uploads a 1<<log2_width by 1<<log2_height image from pixels to GS memory at block vram_block.
   It appends the transfer to the DMA chain, or performs it at once when immediate is nonzero. */
void func_00397D60(s32 pixels, s32 vram_block, s32 psm, s32 log2_width, s32 log2_height, s32 immediate) {
    u32 local_packet[24];
    u32 *packet;
    s32 buffer_width, qword_count;
    buffer_width = (1 << log2_width) >> 6;
    qword_count = 1 << (log2_width + log2_height - 4);
    if (buffer_width <= 0) buffer_width = 1;
    if (immediate == 0) {
        D_001DA050_00397D60[0] = 0x10000006;
        D_001DA050_00397D60[1] = 0;
        D_001DA050_00397D60[2] = 0;
        D_001DA050_00397D60[3] = 0x50000006;
        packet = D_001DA050_00397D60 + 4;
        D_001DA050_00397D60 = (u32 *)((u8 *)D_001DA050_00397D60 + 0x70);
    } else {
        packet = local_packet;
    }
    func_12C9A0(packet, vram_block, buffer_width, psm, 0, 0, 1 << log2_width, 1 << log2_height);
    if (immediate == 0) {
        D_001DA050_00397D60[0] = qword_count | 0x30000000;
        D_001DA050_00397D60[1] = pixels;
        D_001DA050_00397D60[2] = 0;
        D_001DA050_00397D60[3] = qword_count | 0x50000000;
        D_001DA050_00397D60 += 4;
    } else {
        func_11F0A0(0);
        func_12CCC8(packet, pixels);
    }
}
/* localdecomp:end func_00397D60 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00397ED0);

/* localdecomp:start func_00397EF0 */
typedef struct {
    u8 pad0[8]; s32 max_value; s32 *value_ptr; u8 pad10[0x5C]; s32 fade_level; u8 b[2]; u8 pad72[2]; s32 shown_value; u8 pad78[4]; s32 hold_timer;
} S_00397EF0;
/* Update handler of the ammo counter widget: copies the value, clamped to 0..max, into the shown
   field. While the hold timer is at least 4 it advances two opening steps (each up to 8),
   otherwise it winds them back and then lets the widget hide. */
void func_00397EF0(S_00397EF0 *widget) {
    u8 *open_steps = widget->b;
    s32 value = *widget->value_ptr;
    s32 max_value = widget->max_value;
    widget->shown_value = value;
    if (max_value < value) {
        widget->shown_value = max_value;
    } else if (value < 0) {
        widget->shown_value = 0;
    }
    if (widget->hold_timer >= 4) {
        widget->hold_timer = 4;
        if (open_steps[0] < 8) {
            open_steps[0]++;
        } else if (open_steps[1] < 8) {
            open_steps[1]++;
        }
    } else {
        widget->fade_level = 1;
        if (open_steps[1] != 0) {
            open_steps[1]--;
        } else if (open_steps[0] != 0) {
            open_steps[0]--;
        } else {
            widget->fade_level = -6;
        }
    }
}
/* localdecomp:end func_00397EF0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00397FA0);

/* localdecomp:start func_00397FB0 */
extern u8 D_001D5EDC;
/* Asks for the screen to be dimmed this frame. */
void func_00397FB0(void) { D_001D5EDC = 1; }
/* localdecomp:end func_00397FB0 */

/* localdecomp:start func_00397FC0 */
__asm__(".extern D_001D5EDC, 1");
__asm__(".extern D_001D5ED8, 4");
extern u8 D_001D5EDC;
extern s32 D_001D5ED8;
extern void func_0038B200();
/* Moves the screen dimming one step up if it was requested since the last call, else one step
   down (0 to 10), and draws a black full-screen layer with alpha up to 48 when the level is
   above zero. */
void func_00397FC0(void) {
    s32 alpha;
    f32 level;
    if (D_001D5EDC) {
        D_001D5EDC = 0;
        D_001D5ED8 = D_001D5ED8 + 1;
        if (D_001D5ED8 > 10) D_001D5ED8 = 10;
    } else {
        D_001D5ED8 = D_001D5ED8 - 1;
        if (D_001D5ED8 < 0) D_001D5ED8 = 0;
    }
    level = (f32)D_001D5ED8;
    level = level / 10.0f;
    level = level * 48.0f;
    alpha = (s32)level;
    if (alpha) func_0038B200(0, 0, 0, alpha);
}
/* localdecomp:end func_00397FC0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00398058);

/* localdecomp:start func_00398060 */
extern u8 D_001D5EDD;
/* Clears the byte flag D_001D5EDD. */
void func_00398060(void) {
    D_001D5EDD = 0;
}
/* localdecomp:end func_00398060 */

/* localdecomp:start func_00398068 */
extern s32 D_001D5EE0;
/* Resets the state D_001D5EE0 to 0 (idle). */
void func_00398068(void) {
    D_001D5EE0 = 0;
}
/* localdecomp:end func_00398068 */
