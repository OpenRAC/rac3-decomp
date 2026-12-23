#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_0039FB70(u8 *, s32, s32);
extern s32 func_0039FCF8(u8 *, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern void func_0038CF58(void *, s32, s32);
extern u8 D_0016C690[];
extern s32 D_001D600C;
typedef struct { u8 pad[0x34]; s32 arr[8]; } T_00395958;
extern T_00395958 D_0016C690_0039AB28;
typedef struct { s32 f0; s32 f4; } S_00395958;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } E_003959A8;
typedef struct { u8 pad[0x458C]; s32 g458C; E_003959A8 el[0x30]; } S_003959A8;
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; } L_003959A8;
typedef struct { s32 f0; s32 f4; u8 *f8; } A_003959A8;
extern S_003959A8 D_160C40_0039AB78;
extern void func_0039AB28();
extern void func_11F0A0();
extern s32 func_11F1E0();
extern s32 func_11F1C0();
extern s32 func_003A2A30();
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } E_00395AC8;
typedef struct { u8 pad[0x458C]; s32 g458C; E_00395AC8 el[0x30]; } S_00395AC8;
extern S_00395AC8 D_160C40_0039AC98;
typedef struct { u8 pad[0x34]; s32 f34[3]; } T_00395AC8;
extern T_00395AC8 D_16C690_0039AC98;
extern s32 D_001D6000_0039AC98;
extern u8 D_001D6004_0039AC98;
extern u8 D_001D6008_0039AC98;
extern s32 func_003A2A30();
extern void func_0039AB28();
extern void func_0039AB78();
typedef struct { s32 k; u8 pad[0x10]; } E_395BC0;
typedef struct { u8 pad[0x4590]; E_395BC0 e[0x30]; } S_395BC0;
typedef struct { u8 d[0xC800]; } B_395BC0;
typedef struct { u8 pad[0x34]; s32 f34[3]; B_395BC0 blk[1]; } S_395BC0b;
extern S_395BC0 D_160C40_0039AD90;
extern S_395BC0b D_16C690_0039AD90;
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0xDC]; } E_395C48;
typedef struct { s32 id; s32 pad[4]; } F_395C48;
typedef struct { u8 pad[0x4590]; F_395C48 e[0x30]; } S_395C48;
typedef struct { u8 pad[0x34]; s32 v[3]; } T_395C48;
typedef struct { u8 pad[0x25F8]; s32 f25F8; u8 pad2[0x18]; s32 f2614; } A_395C48;
extern A_395C48 D_1A4BE0;
extern u8 D_001425C0[];
extern s32 D_00142674[];
extern s16 D_001CCFD4[];
extern E_395C48 D_001DAA40[];
extern S_395C48 D_160C40_0039AE18;
extern T_395C48 D_16C690_0039AE18;
extern s32 func_0039AFE8(s32);
typedef struct { s32 id; s32 pad[4]; } E_395E18;
typedef struct { u8 pad[0x4590]; E_395E18 e[0x30]; } S_395E18;
typedef struct { u8 pad[0x34]; s32 v[3]; } T_395E18;
extern S_395E18 D_160C40[];
extern T_395E18 D_16C690[];
typedef struct { u8 *data; u8 *clut; u8 pad8[0xC]; s32 f14; u8 pad18[0x34]; s32 tw; s32 th; u8 pad54[4]; } T_395EB8;
typedef struct { u8 *data; s16 f4; s16 f6; u8 *clut; u8 tw; u8 th; s16 fE; } E_395EB8;
extern s32 D_001D4BB0;
extern s32 D_001D9BFC;
extern E_395EB8 D_00225C00[];
typedef struct { u8 p0[8]; s32 f8; u8 pC[4]; s32 f10; u8 p14[0x10]; s32 f24; u8 p28[0x144]; s32 f16C; } S_395FF0;
extern S_395FF0 D_00142430_0039B1C0[];
extern u8 D_001D9FA8_0039B1C0;
extern s32 D_001D4CE8_g_00395FF0;
extern s32 D_001D4CE8_0039B1C0;
extern volatile s32 D_001D4CEC_0039B1C0;
extern s32 D_001D9FA4_g_00395FF0;
extern s32 D_001D9FA4;
extern void (*D_003322F8[])(void);
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad1[0x150];
    s32 f164;
    s32 f168;
    u8 pad2[0x10];
    s32 f17c;
} S_142430;
extern S_142430 D_00142430;
extern s32 D_001D4CE8[];
typedef struct { 
    u8 pad[0x10]; 
    s32 f10; 
    u8 pad2[0x150]; 
    s32 f164; 
    s32 f168; 
    u8 pad3[0x10]; 
    s32 f17C; 
} S_142430x;
extern S_142430x D_142430;
extern s32 D_001D4CE8_g;
typedef struct { u8 p0[8]; s32 f8; u8 pC[4]; s32 f10; u8 p14[0x168]; s32 f17C; } S_142430_00396120;
extern S_142430_00396120 D_142430_0039B2F0;
extern s32 D_001D4CE8_00396122;
extern s32 D_001D4CEC_00396122;
extern s32 D_001D4CE8_0039B2F0;
extern s32 D_001D4CEC_0039B2F0;
extern s32 D_001D4CE8_0039B418;
extern s32 (*D_001D6300_0039B418)();
typedef struct { u8 pad0[0x16C]; s32 f16C; u8 pad170[0xC]; s32 f17C; } S_00142430_00396248_00396248;
extern S_00142430_00396248_00396248 D_00142430_0039B418[];
extern u8 D_001D4CEC_0039B468;
extern s32 D_001D4CE8_0039B468;
extern S_142430x D_142430;
extern s32 D_001D4CE8_g;
extern S_142430x D_142430;
extern s32 D_001D4CE8_g;
extern s32 D_00142430_0039B4E0[];
extern s32 D_001D4CE8_0039B4E0;
extern s32 D_001D4CEC_0039B4E0;
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } F_4CEC;
extern F_4CEC D_001D4CEC_f;
extern s32 D_00142438[];
extern u8 D_001D5BDD;
extern s32 D_001D4CE8_g;
extern s32 D_00142430_0039B598[];
extern s32 D_001D4CE8_0039B598;
extern s32 D_001D4CEC_0039B598;
extern u8 D_001D5BDC;
extern void func_0039C408(void);
extern S_142430x D_142430;
extern s32 D_001D4CE8_g;
typedef struct { u8 pad[0x15C]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } S_396488;
extern S_396488 D_00142430_0039B658[];
extern s32 D_001D4CEC_0039B658;
extern s32 D_001D4CE8_0039B658;
extern s32 D_00142438[];
extern s32 D_001D4CEC_0039B6B8;
extern s32 D_001D4CE8_0039B6B8;
typedef struct { u32 b0:11; u32 f11:1; u32 rest:20; } S_396538;
extern s32 D_00142430_0039B708[];
extern s32 D_001D4CE8_0039B708;
extern union { s32 i; S_396538 b; } D_001D4CEC_0039B708;
typedef struct { u8 p0[8]; s32 f8; s32 fC; u8 p10[8]; s16 h18; u8 p1A[6]; s32 f20; u8 p24[0x15C - 0x24]; s32 f15C; u8 p160[4]; s32 f164; u8 p168[4]; s32 f16C; } S_396590;
extern S_396590 D_00142430_0039B760[];
extern s32 D_001D4CE8_0039B760;
typedef struct { u8 pad0[0x10]; s32 x10; u8 pad[0x15C-0x14]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } S_396628;
extern S_396628 D_00142430_0039B7F8[];
extern s32 D_001D4CEC_0039B7F8;
extern s32 D_001D4CE8_0039B7F8;
typedef struct { u8 p0[8]; s32 f8; s32 fC; u8 p10[8]; s16 f18; u8 p1A[2]; s32 f1C; s32 f20; u8 p24[0x138]; s32 f15C; u8 p160[4]; s32 f164; u8 p168[4]; s32 f16C; } S_142430_00396680;
extern S_142430_00396680 D_142430_0039B850;
extern s32 D_001D4CEC_00396682;
extern s32 D_001D4CEC_0039B850;
extern s32 D_001D4CE8_0039B850;
extern void (*D_001D6304_0039B850)(void);
extern s32 D_001D62F0_0039B850;
extern s32 D_00142438[];
extern s32 D_001D4CE8_g;
extern s32 D_001D4CEC_g;
extern s32 D_00142438[];
extern s32 D_001D4CEC_0039B990;
extern s32 D_001D4CE8_0039B990;
extern u8 D_001D5BDC;
typedef struct { u8 pad[0x15C]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } S_396830;
extern S_396830 D_00142430_0039BA00[];
extern s32 D_001D4CEC_0039BA00;
extern s32 D_001D4CE8_0039BA00;
typedef struct { u8 pad[0x18]; s16 f18; u8 padA[0x12E]; s32 f148; u8 padB[0x10]; s32 f15C; u8 pad2[4]; s32 f164; u8 pad3[4]; s32 f16C; } S_396890;
extern S_396890 D_142430_0039BA60;
extern s32 D_001D4CEC_0039BA60;
extern s32 D_001D4CE8_0039BA60;
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x15C - 0x1A]; s32 x15C; s32 pad4; s32 x164; } S_3968F8;
extern S_3968F8 D_00142430_0039BAC8[];
extern void (*D_001D62F4_0039BAC8)(void);
extern u16 D_001D6308;
extern s32 D_001D4CE8_0039BAC8;
extern s32 D_001D4CEC_0039BAC8;
extern void func_0039C408(void);
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x148 - 0x1A]; s32 x148; u8 pad3[0x10]; s32 x15C; s32 pad4; s32 x164; } S_3969B8;
extern S_3969B8 D_00142430_0039BB88[];
extern void (*D_001D62FC)(void);
extern u16 D_001D6308;
extern s32 D_001D4CE8_0039BB88;
typedef struct { u8 pad[8]; s32 f8; u8 pad2[0x170]; s32 f17C; } S_142430_396A28;
extern S_142430_396A28 D_142430_0039BBF8;
extern s32 D_001D4CE8_0039BBF8;
extern s32 D_001D4CEC_0039BBF8;
extern s32 D_001D4CEC[];
extern s32 D_001D4CE8[];
extern void (*D_001D6304)(void);
extern s32 D_001D4CEC[];
extern s32 D_001D4CE8[];
extern s32 D_00142438[];
extern s32 D_001D4CE8_0039BD20;
extern void (*D_001D6300)(void);
extern s32 D_001D4CEC[];
extern s32 D_001D4CE8[];
typedef struct { u8 pad[0x15C]; s32 f15C; u8 pad2[4]; s32 f164; u8 pad3[4]; s32 f16C; } S_396BC0;
extern S_396BC0 D_142430_0039BD90;
extern s32 D_001D4CEC_0039BD90;
extern s32 D_001D4CE8_0039BD90;
extern s32 D_001D4CEC[];
extern s32 D_001D4CE8[];
typedef struct { u8 pad0[0x24]; s32 f24; u8 pad28[0x15C - 0x28]; s32 f15C; s32 pad160; s32 f164; s32 pad168; s32 f16C; u8 pad170[0xC]; s32 f17C; } S_00396C48;
extern S_00396C48 D_00142430_0039BE18[];
extern void (*D_001D62F8)();
extern s32 D_001D4CE8_0039BE18;
extern s32 D_001D4CEC_0039BE18;
typedef struct { u8 p0[8]; s32 f8; u8 p1[4]; s32 f10; u8 p2[0x15C-0x14]; s32 f15C; u8 p3[4]; s32 f164; u8 p4[4]; s32 f16C; u8 p5[0x17C-0x170]; s32 f17C; } S_396CE8;
extern S_396CE8 D_142430_0039BEB8[];
extern s32 D_001D4CE8_0039BEB8;
extern s32 D_001D4CEC_0039BEB8;
#define P D_142430_0039BEB8[0]
typedef struct { u32 b0:5; u32 f5:1; u32 b6:7; u32 f13:1; u32 rest:18; } S_396D70;
extern s32 D_00142438[];
extern s32 D_001D4CE8_0039BF40;
extern union { s32 i; S_396D70 b; } D_001D4CEC_0039BF40;
typedef struct { char pad0[8]; s32 x8; } S_396DC8;
extern S_396DC8 D_00142430_0039BF98;
extern s32 D_001D4CE8_0039BF98;
extern s32 D_001D4CEC_0039BF98;
extern s32 D_00142438[];
extern u32 D_001D4CEC_0039BFF0;
extern s32 D_001D4CE8_0039BFF0;
extern void func_0039C408(void);
typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x148 - 0x14]; s32 f148; } S_396E80;
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } F_4CEC_396E80;
extern S_396E80 D_00142430_0039C050[];
extern s32 D_001D62FC_0039C050;
extern s32 D_001D6300_0039C050;
extern s32 D_001D62F4;
extern s32 D_001D62F8_0039C050;
extern s32 D_001D6304_0039C050;
extern s8 D_001D9FA0;
extern F_4CEC_396E80 D_001D4CEC_f_396E80;
extern s8 D_001D9FA8;
extern s32 func_0039C228();
extern void func_0039C408(void);
typedef struct { u8 pad[0x10]; s32 x10; u8 padA[0x134]; s32 x148; } S_a;
extern void func_0039C408(void);
extern s32 D_001D62F4;
extern s32 D_001D62F8_0039C0E8;
extern s32 D_001D6308_0039C0E8;
extern s32 D_001D62FC_0039C0E8;
extern s32 D_001D6300_0039C0E8;
extern s32 D_001D6304_0039C0E8;
extern s8 D_001D9FA0;
extern s32 D_001D4CEC_0039C0E8;
extern s8 D_001D9FA8;
extern S_a D_00142430_0039C0E8[];
extern void func_0039C0E8();
extern s32 D_001D4CEC_g;
typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x148 - 0x14]; s32 f148; } S_396FD0;
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } F_4CEC_396FD0;
extern S_396FD0 D_00142430_0039C1A0[];
extern s32 D_001D62FC_0039C1A0;
extern s32 D_001D6300_0039C1A0;
extern s32 D_001D6308_0039C1A0;
extern s32 D_001D62F4;
extern s32 D_001D62F8_0039C1A0;
extern s32 D_001D6304_0039C1A0;
extern s8 D_001D9FA8;
extern F_4CEC_396FD0 D_001D4CEC_f_396FD0;
extern s8 D_001D9FA0;
extern void func_0039C408(void);
extern s32 D_001D4CEC_g;
extern s32 D_001D62F0;
extern s32 D_001D4CEC[];
extern s32 D_00142578[];
extern s32 D_001D4CEC_0039C250;
extern s32 D_00142578[];
extern s32 D_001D4CEC_0039C270;
extern u8 D_001D9FA8_g;
extern S_142430 D_00142430;
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x148 - 0x1A]; s32 f148; u8 p14C[0x18]; s32 f164; s32 f168; u8 p16C[8]; s32 f174; } S_00397100;
extern S_00397100 D_00142430_0039C2D0[];
extern u16 D_001D6308;
extern s32 D_001D545C_0039C2D0;
extern s32 D_001D4BE0_0039C2D0;
extern u8 D_001A9318_0039C2D0[];
extern void func_12BE28();
extern void func_13AD58();
extern void func_0039FE68();
extern void func_0039E9C0();
extern F_4CEC D_001D4CEC_f;
extern F_4CEC D_001D4CEC_f;
extern F_4CEC D_001D4CEC_f;
extern s32 D_001D4CEC[];
extern F_4CEC D_001D4CEC_f;
extern char D_001D5360[];
extern char D_001D5378[], D_001D5390[], D_001D53A8[], D_001D53C8[], D_001D53E8[];
extern char D_001D5418[], D_001D5438[];
extern void func_0011BB58(char *, void *, s32);
extern u8 D_00332388[];
extern u8 D_00332618[];
extern s32 func_0039EA88();
extern s32 func_0039ED78();
extern void func_0039F2B8();
typedef struct { u8 pad[0x64C]; s32 f64C; u8 p650[0x10]; s32 f660; s32 f664; } S_160C40_00397380;
typedef struct { u8 pad[0x18]; s16 f18; u8 p1A[0x162]; s32 f17C; } S_142430_00397380;
typedef struct { u8 pad[0x18]; s32 f18; u8 p1C[0x14]; s32 f30; } S_16C580_00397380;
extern S_160C40_00397380 D_160C40_0039C6E0;
extern S_142430_00397380 D_142430_0039C6E0;
extern S_16C580_00397380 D_16C580_0039C6E0;
extern u8 D_00143950_0039C6E0[];
extern s32 D_001D545C_0039C6E0;
extern s32 D_001D4B60_0039C6E0, D_001D4CEC_0039C6E0, D_001D4B90_0039C6E0, D_001D4BA0_0039C6E0;
extern void func_003932E8();
extern s32 func_003A2B50();
extern s32 func_003A2AF0();
extern void func_0038D068();
extern void func_0039C600();
typedef struct {
    s32 port;  s32 slot;  s32 type;  s32 free;
    s32 f10;   s32 f14;   s16 f18;   s16 f1A;   s32 f1C;
    s32 f20;   s32 f24;   s32 f28;   s32 f2C;   s32 f30;
    u8 p34[0x18]; s32 f4C; u8 p50[0x18]; s32 f68; u8 p6C[0x18]; s32 f84; u8 p88[0x18];
} MC_397490;
typedef struct {
    MC_397490 c[2];
    s32 f140, f144, f148, f14C, f150, f154, f158, f15C, f160, f164, f168, f16C, f170, f174, f178, f17C, f180, f184, f188;
} S_397490;
typedef struct { u8 p0[0x10]; s32 size; u8 p14[0xC]; u8 name[0x20]; } DE_397490;
typedef struct { s32 type; s32 size; u8 d[0x40]; } E_397490;
typedef struct { u8 p0[0x48]; s32 f48; } S_142660_397490;
extern S_397490 D_142430_0039C7F0;
extern S_142660_397490 D_142660;
extern DE_397490 D_0022CCC0[];
extern u8 D_0022CCE0[];
extern char D_001D5378[], D_001D5390[], D_001D53A8[], D_001D53BD[], D_001D53C8[], D_001D53DD[], D_001D53E8[];
extern char D_001D53FD[], D_001D5418[], D_001D542D[], D_001D5438[];
extern u32 D_001D545C;
extern char D_001D6348[], D_001D6350[], D_001D6358[], D_001D6360[], D_001D6380[], D_001D63A0[];
extern char D_001D63C0[], D_001D63E0[], D_001D6400[], D_001D6420[];
extern s32 D_001D6318;
extern s16 D_001CCFD4[];
extern u8 D_001C5BD0[], D_001C5BD8[], D_001CBBD0[];
extern s32 func_12E2E0(s32, s32 *, s32 *);
extern s32 func_12E400(s32, s32, s32 *, s32 *, s32 *);
extern s32 func_12E6D8(s32, s32);
extern s32 func_12E8D8(s32, s32);
extern s32 func_12E580(s32, s32, char *, s32, s32, void *);
extern s32 func_0011A264(s32, s32, s32);
extern s32 func_11B610(u8 *, char *);
extern s32 func_11B9A0(u8 *, char *, s32);
extern void func_11B754();
extern s32 func_11B2E8();
extern s32 func_12DCA0(s32, s32, char *, s32);
extern s32 func_12E050(s32, void *, s32);
extern s32 func_12E168(s32, void *, s32);
extern s32 func_12DE00(s32);
extern s32 func_12DDC8(s32, s32, char *);
extern s32 func_12E7A8(s32, s32, char *);
extern s32 func_12DEC0(s32, s32, s32);
extern s32 func_003A2998(s32, s32, s32);
extern s32 func_0039EBA8();
extern s32 func_0039EB68();
extern void func_0039ECC0();
extern u8 D_00332388[];
extern u8 D_00332618[];
extern s32 func_0039EA88();
extern s32 func_0039EBA8();
extern u8 D_00332388[];
s32 func_0039EAC0_0039EB68(void *, s32);
extern void func_0038CF58(void *, s32, s32);
extern void func_0038D068();
extern u16 func_0039EAC0(u8 *p, u32 n);
typedef struct { u8 b[8]; } V8_399948;
typedef struct { s32 f0, f4, f8, fC; V8_399948 f10; s32 f18; } E_399948;
typedef struct { u8 p0[0x30]; E_399948 e[4]; } R_399948;
extern R_399948 D_00142430_0039ECC0[];
extern s32 func_0039EB68();
typedef struct { u8 *f0; s32 f4, f8, fC; } E_399A00;
extern s32 D_001D6310;
extern s32 func_0039EB68();
extern s32 func_0039EA88();
extern s32 func_0011A01C();
extern void func_0038D068();
extern s32 func_0039F008(s32, s32);
typedef struct { u8 b[8]; } V8_399C90;
typedef struct { s32 f0, f4, f8, fC; V8_399C90 f10; s32 f18; } E_399C90;
typedef struct { u8 p0[0x18]; s16 h18; u8 p1a[0x16]; E_399C90 e[4]; u8 pA0[0xA8]; s32 f148; s32 f14C; s32 f150; u8 p154[8]; s32 f15C; u8 p160[4]; s32 f164; s32 f168; u8 p16C[0x10]; s32 f17C; } S_399C90;
typedef struct { s32 f0; u8 p4[0x2E]; u8 b32; } T_399C90;
extern S_399C90 D_142430_0039F008;
extern T_399C90 D_142660_0039F008;
extern s32 D_001D4CF0;
extern u32 D_001D545C;
extern s32 D_001D5528;
extern s32 D_001D4CEC_0039F008;
extern V8_399C90 D_1D4BE0;
extern u8 D_1A9318[];
extern u8 D_001D5570[8];
extern u8 D_001C5BD0[];
extern u8 D_001CBBD0[];
extern u8 D_00332388[];
extern u8 D_00332618[];
extern void func_003A0470();
extern s32 D_001D4B60[];
extern s32 D_001D4B90[];
extern s32 D_001D4BA0[];
extern u8 D_0016C580[];
extern u8 D_001D6580;
extern u8 D_001D6580;
extern u8 D_001D6580;
typedef struct { u8 pad[0x410]; s32 f410; } S_399F90;
extern S_399F90 D_0022CF80;
extern s32 func_0039F4E8();
extern s32 func_0039F4A8();
typedef struct { s16 f0; u8 p0[0x16]; u16 f18; u8 p1[0x12]; s16 f2c; u8 p2[2]; } E39A040;
extern E39A040 *D_00333AC8_0039F3B8[];
extern u8 D_143B30_0039F3B8[];
extern u8 D_143BF0_0039F3B8[];
extern u8 D_143CB0_0039F3B8[];
extern s32 D_00333AC8[];
extern s32 D_001D9FC0;
typedef struct { u8 p0[0x8]; s16 h8; s16 hA; s32 fC; s16 h10; u8 p1[2]; s32 f14; u16 f18; u8 p2[0xA]; s32 (*f24)(s32); s32 f28; s16 f2c; s16 f2e; } E_39A170;
extern E_39A170 *D_00333AC8_0039F4E8[];
extern E_39A170 *D_001D9FC0_0039F4E8;
extern s32 D_001D9FBC;
extern u8 D_001D5570[8];
extern s32 func_0039F728(s32, s32, s32);
extern void func_0039F2F8();
typedef struct { s32 p[3]; s32 fC; } E_39A3B0;
extern u8 D_1D5530[8];
extern u8 D_142CA0[];
extern u8 D_142D40[];
extern E_39A3B0 D_143230_0039F728[];
extern u8 D_1426E0[];
extern u32 D_142BA0[];
extern u8 D_1BBB18[];
extern u8 D_1D5570[];
extern s32 func_00381C58_0039F728(s32, s32);

/* localdecomp:start func_0039F890 */
/* Returns whether a mission list slot is empty (its first byte, level plus one, is 0). */
s32 func_0039F890(u8 *slot) {
    return *slot == 0;
}
/* localdecomp:end func_0039F890 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039F8A0);

/* localdecomp:start func_0039F8C8 */
extern u8 D_00142734[];

/* For ids 0x1F to 0x23, returns bit (id - 0x1E) of the byte at D_00142734; returns 0 for any
   other id. */
s32 func_0039F8C8(s32 id) {
    if ((u32)(id - 0x1F) < 5) {
        id -= 0x1E;
        if ((u32)id < 8) {
            return (D_00142734[0] >> id) & 1;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_0039F8C8 */

/* localdecomp:start func_0039F908 */
extern u8 D_00142734[];
/* Returns whether bits 1 to 4 of the byte at D_00142734 (ids 0x1F to 0x22) are all set. */
s32 func_0039F908(void) {
    s32 bits = D_00142734[0] & 0x1e;
    return bits == 0x1e;
}
/* localdecomp:end func_0039F908 */

/* localdecomp:start func_0039F920 */
extern s32 func_0039F8C8();
/* Calls func_0039F8C8 for id 0x21 and discards the result. */
void func_0039F920(void) {
    func_0039F8C8(0x21);
}
/* localdecomp:end func_0039F920 */

/* localdecomp:start func_0039F940 */
extern s32 func_0039F8C8();
/* Returns the func_0039F8C8 flag for id 0x22. */
s32 func_0039F940(void) {
    return func_0039F8C8(0x22);
}
/* localdecomp:end func_0039F940 */

extern u8 D_001D5550[];
/* localdecomp:start func_0039F960 */
extern u8 D_001D5550_0039F960[];
extern u8 D_001D5550_s_0039F960;
__asm__(".extern D_001D5550_s_0039F960, 16");
extern s32 func_0039F940_0039F960();
/* Returns 1 if the byte at D_001D5550 is nonzero and the flag for id 0x22 (func_0039F940) is
   set. */
s32 func_0039F960(void) {
    s32 result = 0;
    if (D_001D5550_s_0039F960 != 0) result = func_0039F940_0039F960() != 0;
    return result;
}
/* localdecomp:end func_0039F960 */

/* localdecomp:start func_0039F998 */
extern s32 func_0039F8C8();
/* Calls func_0039F8C8 for id 0x20 and discards the result. */
void func_0039F998(void) {
    func_0039F8C8(0x20);
}
/* localdecomp:end func_0039F998 */

/* localdecomp:start func_0039F9B8 */
extern s32 D_001D68B8[2];
extern u8 D_00142CA0[];
extern u32 D_00142C34[];
extern s32 func_0039FA58();
extern s32 func_00381B98(s32, s32);
/* Returns 0 unless bit 0x200000 of D_00142C34 is set. Then returns 1 if all five items listed at
   D_001D68B8 are owned, or if func_00381B98 accepts one that is not (in this program it always
   returns 0). */
s32 func_0039F9B8(void) {
    s32 i;
    s32 *item;
    if ((D_00142C34[0] & 0x200000) == 0) return 0;
    if (func_0039FA58()) return 1;
    i = 0;
    item = D_001D68B8;
    for (; i < 5; i++, item++) {
        if (func_00381B98(*item, -1) && D_00142CA0[*item] == 0) return 1;
    }
    return 0;
}
/* localdecomp:end func_0039F9B8 */

/* localdecomp:start func_0039FA58 */
extern u8 D_142CA0[];
extern s32 D_001D68B8[2];
/* Returns whether all five items listed at D_001D68B8 are owned. */
s32 func_0039FA58(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (D_142CA0[D_001D68B8[i]] == 0) return 0;
    }
    return 1;
}
/* localdecomp:end func_0039FA58 */

/* localdecomp:start func_0039FA98 */
extern u8 D_001427B2[];
 
/* Returns bit 0 of the byte at D_001427B2. */
s32 func_0039FA98(void) {
    return D_001427B2[0] & 1;
}
/* localdecomp:end func_0039FA98 */

/* localdecomp:start func_0039FAA8 */
extern u8 D_001427B2[];
 
/* Returns bit 1 of the byte at D_001427B2, still in place (0 or 2). */
s32 func_0039FAA8(void) {
    return D_001427B2[0] & 2;
}
/* localdecomp:end func_0039FAA8 */

/* localdecomp:start func_0039FAB8 */
typedef struct { u8 pad[0x25]; u8 f25; u8 pad2[0x0d]; u8 f33; } S_1426E0;
extern S_1426E0 D_001426E0;
/* Returns whether the bytes at +0x25 and +0x33 of D_001426E0 are both nonzero. */
s32 func_0039FAB8(void) {
    return D_001426E0.f25 != 0 && D_001426E0.f33 != 0;
}
/* localdecomp:end func_0039FAB8 */

/* localdecomp:start func_0039FAE0 */
extern s32 D_00142C4C[];
/* Returns whether bit 0x4000 of the word at D_00142C4C is set. */
s32 func_0039FAE0(void) {
    s32 bit = D_00142C4C[0] & 0x4000;
    return bit != 0;
}
/* localdecomp:end func_0039FAE0 */

/* localdecomp:start func_0039FAF8 */
extern u16 D_001A8E74[];
extern u8 D_00142CBF[];
/* Returns 1 if the halfword at D_001A8E74 is nonzero and item 0x1F is not owned (byte
   D_00142CBF). */
s32 func_0039FAF8(void) {
    if (D_001A8E74[0] != 0) {
        return D_00142CBF[0] == 0;
    }
    return 0;
}
/* localdecomp:end func_0039FAF8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039FB20);

/* localdecomp:start func_0039FB28 */
/* Searches a 96-slot mission list from the given slot for the entry (level, index). Returns its
   slot, or -1. */
s32 func_0039FB28(u8 *list, s32 level, s32 index, s32 slot) {
    for (; slot < 0x60; slot++) {
        if (list[slot * 2] - 1 == level && list[slot * 2 + 1] == index) return slot;
    }
    return -1;
}
/* localdecomp:end func_0039FB28 */

/* localdecomp:start func_0039FB70 */
extern s32 func_0039F890(u8 *);
extern s32 func_0039FB28(u8 *, s32, s32, s32);
extern void func_0038D068(u8 *, u8 *, s32);
/* Inserts a level's mission into a mission list, in order of the priority in the low byte of
   each mission's first halfword, shifting later slots up by way of scratchpad. Returns 1 if
   inserted, 0 if it is already listed or no place is found. */
s32 func_0039FB70(u8 *list, s32 level, s32 index) {
    s32 slot;
    s32 offset;
    u8 *entry;
    for (slot = 0; slot < 0x5F && !(list[slot * 2] - 1 == level && list[slot * 2 + 1] == index); slot++) {
        offset = slot * 2;
        entry = list + offset;
        if (func_0039F890(entry) == 0) {
            if (func_0039F890(entry) != 0) continue;
            if ((D_00333AC8_0039F3B8[entry[0] - 1][entry[1]].f0 & 0xFF) < (D_00333AC8_0039F3B8[level][index].f0 & 0xFF)) continue;
        }
        if (func_0039FB28(list, level, index, slot) != -1) continue;
        func_0038D068((u8 *)0x70000000, entry, (0x5F - slot) * 2);
        entry[1] = index;
        entry[0] = level + 1;
        func_0038D068(&list[offset + 2], (u8 *)0x70000000, (0x5F - slot) * 2);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0039FB70 */

/* localdecomp:start func_0039FCF8 */
extern s32 func_0039FB28(u8 *, s32, s32, s32);
extern void func_0038D068(u8 *, u8 *, s32);
/* Removes a level's mission from a mission list and closes the gap. Returns 1 if it was there,
   otherwise 0. */
s32 func_0039FCF8(u8 *list, s32 level, s32 index) {
    s32 slot = func_0039FB28(list, level, index, 0);
    if (slot >= 0) {
        func_0038D068(&list[slot * 2], &list[slot * 2 + 2], (0x5F - slot) * 2);
        list[0xBE] = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0039FCF8 */

/* localdecomp:start func_0039FD58 */
extern u8 D_001426E0_0039FD58[];
extern s32 func_0039F308();
/* Sets bit `bit` of the byte array at D_00142720, updates all mission states and returns the
   bit's previous value. It is passed the current level, so the array is probably the visited
   levels. */
s32 func_0039FD58(s32 bit) {
    s32 bit_in_byte = bit % 8;
    s32 byte_index = bit / 8;
    s32 was_set;
    if ((u32)bit_in_byte < 8) { was_set = (D_001426E0_0039FD58[0x40 + byte_index] >> bit_in_byte) & 1; } else { was_set = 0; }
    if ((u32)bit_in_byte < 8) { D_001426E0_0039FD58[0x40 + byte_index] |= 1 << bit_in_byte; }
    func_0039F308();
    return was_set;
}
/* localdecomp:end func_0039FD58 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039FDF8);
