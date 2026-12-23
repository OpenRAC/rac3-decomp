#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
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
extern s32 func_12BE28();
extern void func_13AD58();
extern void func_0039FE68();
extern void func_0039E9C0();
extern F_4CEC D_001D4CEC_f;
extern F_4CEC D_001D4CEC_f;
extern F_4CEC D_001D4CEC_f;
extern s32 D_001D4CEC[];
extern F_4CEC D_001D4CEC_f;

/* localdecomp:start func_0039C458 */
extern char D_001D5360[];
extern char D_001D5378[], D_001D5390[], D_001D53A8[], D_001D53C8[], D_001D53E8[];
extern char D_001D5418[], D_001D5438[];
extern void func_0011BB58(char *, void *, s32);
/* Builds the memory card paths for this disc from the boot path at boot_info+8: the save
   directory name takes its region letter and product number from the executable's file name, and
   is then copied to the front of each file path inside it. */
void func_0039C458(u8 *boot_info) {
    s32 i;
    u8 region_char;

    func_0011BB58(D_001D5360, boot_info + 8, 0x15);
    region_char = boot_info[0x12];
    if (region_char == 'E') {
        D_001D5378[2] = 'E';
    } else if (region_char == 'P') {
        D_001D5378[2] = 'I';
    } else if (region_char == 'K') {
        D_001D5378[2] = 'K';
    }
    for (i = 3; i < 7; i++) D_001D5378[i] = boot_info[i + 0xD];
    for (i = 8; i < 11; i++) D_001D5378[i] = boot_info[i + 0xD];
    for (i = 11; i < 13; i++) D_001D5378[i] = boot_info[i + 0xE];
    func_0011BB58(D_001D5390, D_001D5378, 0xD);
    func_0011BB58(D_001D53A8, D_001D5378, 0xD);
    func_0011BB58(D_001D53C8, D_001D5378, 0xD);
    func_0011BB58(D_001D53E8, D_001D5378, 0xD);
    func_0011BB58(D_001D53E8 + 0x14, D_001D5378, 0xD);
    func_0011BB58(D_001D5418, D_001D5378, 0xD);
    func_0011BB58(D_001D5438, D_001D5378, 0xD);
}
/* localdecomp:end func_0039C458 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039C5E8);

/* localdecomp:start func_0039C600 */
extern u8 D_00332388[];
extern u8 D_00332618[];
extern s32 func_0039EA88();
extern s32 func_0039ED78();
extern void func_0039F2B8();
/* Unpacks a whole save image into the game: the global block followed by one block for each of
   the 37 levels. Does nothing unless the two block sizes in its header match the current tables. */
void func_0039C600(u8 *save_data) {
    s32 global_size, level_size, stored_global_size, level;
    u8 *block_end;
    global_size = func_0039EA88(D_00332388);
    level_size = func_0039EA88(D_00332618);
    stored_global_size = *(s32 *)save_data;
    if (stored_global_size == global_size) {
        if (*(s32 *)(save_data + 4) == level_size) {
            save_data += 8;
            block_end = save_data + stored_global_size;
            func_0039ED78(save_data, block_end, 0, D_00332388);
            save_data = block_end;
            for (level = 0; level < 0x25; level++) {
                func_0039ED78(save_data, save_data + level_size, level, D_00332618);
                save_data += level_size;
            }
            func_0039F2B8();
        }
    }
}
/* localdecomp:end func_0039C600 */
