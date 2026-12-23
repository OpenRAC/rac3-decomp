#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 func_00124920(void);
extern void func_00124970_00133BB8(void);
typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x1C0 - 0x140];
    int f1C0;
    int f1C4;
    u8 pad1C8[0x878 - 0x1C8];
    int f878;
} S_133C58;
void func_00134D68(void *s);
void func_00134D60(void *s);
int func_00132970(void *s, int n);
int func_00132888_00133C58(void *s, int n);
void func_00134C00_00133C58(void *s, int n);
int func_00132428(void *s);
void func_0013A150(void *s, char *fmt, int x);
extern s32 func_0013A0F8();
extern char D_00151DF8[];
extern char D_00151E20[];
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x68 - 0x14];
} Fb_133DF8;
typedef struct {
    u8 pad0[0x10C];
    u32 f10C;
    u32 f110;
    u32 f114;
    s32 f118[3];
    s32 f124;
    u8 pad128[0x134 - 0x128];
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    u8 pad144[0x14C - 0x144];
    s32 f14C;
    s32 f150;
    s32 f154;
    u8 pad158[0x184 - 0x158];
    s32 f184;
    s32 f188;
    s32 f18C;
    u8 pad190[0x198 - 0x190];
    s32 f198;
    u8 pad19C[0x1F8 - 0x19C];
    Fb_133DF8 fb[9];
    u8 pad5A0[0x858 - 0x5A0];
    s32 f858;
    u8 pad85C[0x87C - 0x85C];
    s32 f87C;
} S_133DF8;
typedef struct {
    s32 w;
    s32 h;
    u8 pad8[0x40 - 8];
    S_133DF8 *q;
} H_133DF8;
extern void func_00136000();
extern u32 func_00136010();
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    u8 pad174[0x1BC - 0x174];
    s32 f1BC;
    u8 pad1C0[0x85C - 0x1C0];
    s32 f85C;
    s32 f860;
    s32 f864;
} S_134460;
extern u32 func_00132888();
extern void func_00134C00();
extern void func_001349F8();
typedef struct {
    u8 pad0[0x134];
    u32 f134;
    u32 f138;
    u8 pad13C[0x144 - 0x13C];
    int f144;
    int f148;
    int f14C;
    int f150;
    u8 pad154[0x858 - 0x154];
    int f858;
} S_1345A8;
extern char D_00151E60[];
extern char D_00151E88[];
int func_00132888_001345A8(void *s, int n);
extern s32 func_0013A0F8();
typedef struct {
    u8 pad0[0x828];
    s32 x828;           
    u32 x82C;           
    u8 pad830[0x850 - 0x830];
    u32 x850;           
    u32 x854;           
} S_1346E8;
extern u32 func_00132888();
extern void func_00134BC8(S_1346E8 *);
extern s32 func_0013A0F8();
extern char D_00151EA8[];
extern char D_00151ED0[];
typedef struct { u8 pad[0x878]; s32 x878; } S_1349F8;
typedef struct { void (*f[11])(S_1349F8 *); } T_1349F8;
extern void func_00134D68_001349F8(S_1349F8 *);
extern void func_00134D60_001349F8(S_1349F8 *);
extern void func_00134C00_001349F8(S_1349F8 *, s32);
extern s32 func_00132970_001349F8(S_1349F8 *, s32);
extern u32 func_00132888_001349F8(S_1349F8 *, s32);
extern u8 D_00151FB8[];
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    u8 pad164[0x838 - 0x164];
    long f838;
    long f840;
    u8 pad848[0x868 - 0x848];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} S_134C08;
typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} Cb_134C08;
extern void func_00134D68_00134C08();
extern void func_00134C00();
extern s32 func_00132970_00134C08();
extern u32 func_00132888();
extern void func_00134110();
extern void func_001343C0();
extern void func_00134460();
extern s32 func_00135D50(s32, s32 *);
extern u32 func_00132888();
typedef struct {
    u8 pad[0x154];
    s32 f154;
    s32 f158;
    s32 f15C;
} S_134DB8;
typedef struct {
    u8 pad0[0x14C];
    s32 f14C;
    u8 pad150[0x184 - 0x150];
    s32 f184;
    s32 f188;
    u8 pad18C[0x194 - 0x18C];
    s32 f194;
    u8 pad198[0x19C - 0x198];
    s32 hoff[3];
    s32 voff[3];
} S_134EE0;
extern u32 func_00132888();
typedef struct {
    u8 pad0[0x68];
} Fb_1350A8;
typedef struct {
    Fb_1350A8 *a;
    Fb_1350A8 *b;
    s32 pad;
    Fb_1350A8 *c;
} G_1350A8;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x18 - 0x10];
    s32 f18;
    u8 pad1C[0x24 - 0x1C];
    s32 (*f24)();
    u8 pad28[0x30 - 0x28];
    s32 (*f30)();
    u8 pad34[0x3C - 0x34];
    s32 f3C;
    u8 pad40[0x48 - 0x40];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
    u8 pad58[0x60 - 0x58];
    s32 f60;
    s32 f64;
    u8 pad68[0x8C - 0x68];
    s32 f8C;
    long f90;
    s32 f98;
    s32 f9C;
    long fA0;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    u8 padB4[0xC0 - 0xB4];
    s32 fC0;
    s32 fC4;
    s32 fC8[14];
    long f100;
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118[4];
    u8 pad128[0x1C8 - 0x128];
    G_1350A8 g[3];
    Fb_1350A8 fb[9];
    u8 pad5A0[0x85C - 0x5A0];
    s32 f85C;
    s32 f860;
    s32 f864;
    void *f868;
} D_1350A8;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10 - 0xC];
    long f10;
    long f18;
    long f20;
    long f28;
    long f30;
    long f38;
    D_1350A8 *f40;
} M_1350A8;
extern char D_00152058[];
extern char D_00152008[];
extern char D_00152030[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 func_0013A0F8();
extern s32 func_0013A150_001350A8(void *, char *, ...);
extern void func_00135FD8();
extern u32 func_00136010();
extern void func_00134FD8();
extern s32 func_00135C60();
extern s32 func_00135E88();
extern s32 func_00135FF0();
extern s32 func_00136080();
extern s32 func_001360A8();
typedef struct { u8 pad[0xC4]; s32 xC4; u8 pad2[0x24]; s32 xEC; s32 xF0; s32 xF4; s32 xF8; } T_135C10;
typedef struct { u8 pad[0x40]; T_135C10 *x40; } S_135C10;
extern void func_001353A8(S_135C10 *);
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 pC[0x98 - 0xC];
    s32 x98;
    u8 p9C[0xC0 - 0x9C];
    s32 xC0;
    u8 pC4[0x128 - 0xC4];
    s32 x128;
    u8 p12C[0x858 - 0x12C];
    s32 x858;
    u8 p85C[0x878 - 0x85C];
    s32 x878;
} S_135C60;
typedef struct {
    u8 p0[8];
    s32 x8;
    u8 pC[0x40 - 0xC];
    S_135C60 *x40;
} A_135C60;
extern void func_001352E0(S_135C60 *);
typedef struct { u8 pad[0x184]; s32 x184; } T_135E40;
typedef struct { u8 pad[0x40]; T_135E40 *x40; } S_135E40;
extern void func_00135818(S_135E40 *, s32, s32);
extern void func_00135988(S_135E40 *, s32, s32);
typedef struct { u8 pad[0x28]; s32 x28; } C_135E88;
typedef struct { u8 pad[0x1C8]; C_135E88 *a0; C_135E88 *b0; u8 p1[8]; C_135E88 *a1; C_135E88 *b1; u8 p2[8]; C_135E88 *a2; C_135E88 *b2; } T_135E88;
typedef struct { u8 pad[0x40]; T_135E88 *x40; } S_135E88;
typedef struct {
    u8 pad[0x28];
    s32 x28;
} Pic_135F08;
typedef struct {
    u8 pad[0x130];
    s32 x130;
    u8 pad134[0x50];
    s32 x184;
    u8 pad188[0x48];
    Pic_135F08 *x1D0;
    u8 pad1D4[0xC];
    Pic_135F08 *x1E0;
    u8 pad1E4[0xC];
    Pic_135F08 *x1F0;
} Dec_135F08;
extern char D_00152138[];
extern char D_00152158[];
extern s32 func_0013A0F8();
extern s32 func_00131398(Dec_135F08 *);
typedef struct { u32 x0; u32 x4; u32 x8; } S_136010;
extern s32 func_0013A0F8();
extern char D_00152178[];
typedef struct { u8 pad[0x40]; u8 *x40; } S_136080;
extern void func_0013A280(u8 *);
typedef struct { u8 pad[0x40]; u8 *x40; } S_1360A8;
extern void func_0013A368(u8 *);
typedef struct {
    u8 pad0[0xEC];
    u32 fEC;
    u8 padF0[4];
    int fF4;
    int fF8;
    u8 padFC[0x184 - 0xFC];
    int f184;
} S_1360D0;
typedef struct {
    u32 f0;
    u8 pad4[0xC - 4];
    int fC;
    int f10;
} In_1360D0;
int func_00124920(void);
int func_00124970(void);
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    int fC;
    int f10;
    u8 pad14[4];
    long f18;
    long f20;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
} In_136620;
typedef struct {
    long a;
    long b;
    long c;
} TS_136620;
typedef struct {
    u8 pad0[0x10];
    TS_136620 ts[2];
} Out_136620;
typedef struct {
    u8 pad0[8];
    int f8;
    u8 padC[0x8C - 0xC];
    int f8C;
    long f90;
    int f98;
    int f9C;
    long fA0;
    u8 padA8[0xC0 - 0xA8];
    int fC0;
    int fC4;
    int fC8;
    int fCC;
    int fD0;
    int fD4;
    int fD8;
    u8 padDC[0xE0 - 0xDC];
    int fE0;
    int fE4;
    u8 padE8[0xF0 - 0xE8];
    int fF0;
    int fF4;
    int fF8;
    u8 padFC[0x100 - 0xFC];
    long f100;
    int f108;
    u8 pad10C[0x128 - 0x10C];
    int f128;
    u8 pad12C[0x184 - 0x12C];
    int f184;
    u8 pad188[0x834 - 0x188];
    int f834;
    u8 pad838[0x868 - 0x838];
    Out_136620 *f868;
} S_136620;
extern char D_00152198[];
int func_00121718(char *buf, int n, const char *fmt, ...);
void func_00136D50();
void func_001360D0();
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    u8 padC[0xC0 - 0xC];
    int fC0;
    u8 padC4[0x128 - 0xC4];
    int f128;
    u8 pad12C[0x130 - 0x12C];
    int f130;
    u8 pad134[0x184 - 0x134];
    int f184;
    u8 pad188[0x1CC - 0x188];
    int f1CC;
    u8 pad1D0[0x1DC - 0x1D0];
    In_136620 *f1DC;
    u8 pad1E0[0x1EC - 0x1E0];
    In_136620 *f1EC;
} S_136A40;
typedef struct {
    u8 pad0[8];
    int f8;
    u8 padC[0x40 - 0xC];
    S_136A40 *f40;
} O_136A40;
extern char D_001521C8[];
extern void func_00136360(S_136A40 *s, int a, int b);
void func_00136620(S_136620 *s, In_136620 *a1, In_136620 *a2, int n);
typedef struct {
    u8 pad0[0x108];
    s32 f108;
    u8 pad10C[0x160 - 0x10C];
    s32 f160;
    u8 pad164[0x184 - 0x164];
    s32 f184;
    u8 pad188[0x1C8 - 0x188];
    s32 f1C8;
    u8 pad1CC[0x1D4 - 0x1CC];
    s32 f1D4;
    u8 pad1D8[0x1D8 - 0x1D8];
    s32 f1D8;
    u8 pad1DC[0x1E4 - 0x1DC];
    s32 f1E4;
    u8 pad1E8[0x1E8 - 0x1E8];
    s32 f1E8;
    u8 pad1EC[0x1F4 - 0x1EC];
    s32 f1F4;
} S_136B00;
typedef struct {
    u64 buf;
    u64 pos;
    u32 x10;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} BS_137450;
typedef struct {
    u64 buf;
    u64 pos;
    u32 x10;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} BS_137620;
typedef struct {
    u32 ext;
    u32 scr;
    u32 scr_hi;
    u32 sys;
} PH_137620;
extern void func_00137450_00137620(BS_137620 *, PH_137620 *);
typedef struct {
    unsigned long buf;   
    unsigned long pos;   
    u8 *base;            
    u8 *ptr;             
    s32 cnt;             
    u8 *top;             
    u8 *end;             
    s32 size;            
} BS_137CC8;
typedef struct {
    unsigned long id;    
    u32 len;             
    u32 scr;             
    unsigned long pts;   
    unsigned long dts;   
    u32 datapos;         
    s32 datalen;         
    u32 pktpos;          
} PES_137CC8;
typedef struct { u8 b[16]; } T16_137CC8;
extern const T16_137CC8 D_00152200;
extern char D_00152210[];
extern s32 func_00124920(void);
extern s32 func_00124970(void);
typedef struct { u8 pad[0xC]; s32 xC; u8 pad2[0x858]; s32 x868; } S_13A0F8;
extern s32 func_00135D50(s32, s32 *);
extern s32 func_00139F80(s32);
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern void func_0013A208(s32);
extern void func_0013A190(s32);
typedef struct {
    u32 d4madr;     
    u32 d4tadr;     
    u32 d4qwc;      
    u32 d4chcr;     
    u32 d3madr;     
    u32 d3qwc;      
    u32 d3chcr;     
    u32 ipubp;      
} E_13A368;
extern void func_0013A190_0013A368(u32);
extern void func_0013A208_0013A368(u32);
typedef int u128_13A598 __attribute__((mode(TI)));
extern volatile u128_13A598 D_001417B0[];
extern u128_13A598 D_00141800[];
void func_0013A520(int x);
#define IPU_CMD_13A598 (*(volatile u32 *)0x10002000)
#define IPU_CTRL_13A598 (*(volatile s32 *)0x10002010)
#define IPU_IN_13A598 (*(volatile u128_13A598 *)0x10007010)
extern s8 D_00141838_0013A7D0[];
extern char D_00152270_0013A7D0[];
extern s32 func_00123430();
extern void func_00123840();
extern void func_001236C0();
extern u8 D_00141838[];
extern void func_0013A7D0_0013A840(void);
extern s32 func_0013A840(void);
extern void func_0011EED0(u32 *);
extern u8 D_00141834[];
extern s32 func_0013A840(void);
extern void func_0011EED0(u32 *);
extern u8 D_00141832[];
extern s16 D_00141830[];
extern s32 func_0013A840(void);
extern void func_0011EED0(u32 *);
extern s32 func_0013A840(void);
extern void func_0011EED0(u32 *);
extern s32 func_0011F130(u8 *, s32, s32);
extern u8 D_00141836[];
typedef struct {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 x7;
} S_13AA40;
typedef struct {
    s8 d[12];
} Days_13AB10;
extern Days_13AB10 D_00152280;
extern void func_0013ACC8(void *, s32);

/* localdecomp:start func_0013AFF8 */
__asm__(".extern D_1D4B50, 16");
extern u32 *D_1D4B50;

typedef struct {
    u8 *dst;
    u32 len;
    u32 pad8;
    void *entry;
} Rec_13AFF8;

/* Copies the sections of a loaded program image to their destination addresses and returns its
   entry point. The image is a run of 16-byte headers, each followed by its data, and ends where
   the entry point changes. */
void *func_0013AFF8(void)
{
    u8 *src;
    u8 *dst;
    Rec_13AFF8 *record;
    Rec_13AFF8 *cursor;
    void *entry;
    u32 *image;

    entry = 0;
    image = D_1D4B50;
    cursor = (Rec_13AFF8 *)(*image + (u32)image);
    while (record = cursor, cursor = record + 1, src = (u8 *)cursor, dst = record->dst, entry == 0 ? (entry = record->entry, 1) : entry == record->entry) {
        /* Copy by doublewords when everything is aligned, else by words. */
        if ((record->len & 7) == 0 && ((u32)src & 7) == 0 && ((u32)dst & 7) == 0) {
            unsigned long *src64 = (unsigned long *)cursor;
            unsigned long *dst64 = (unsigned long *)dst;
            unsigned long *end64 = (unsigned long *)(dst + record->len);
            while (dst64 != end64) {
                *dst64++ = *src64++;
            }
        } else {
            u8 *end32 = dst + record->len;
            while (dst != end32) {
                *(u32 *)dst = *(u32 *)src;
                dst += 4;
                src += 4;
            }
        }
        cursor = (Rec_13AFF8 *)((u8 *)cursor + record->len);
    }
    return entry;
}
/* localdecomp:end func_0013AFF8 */

/* localdecomp:start func_0013B0C8 */
typedef struct {
    unsigned long a : 1;
    unsigned long b : 1;
    unsigned long c : 1;
    unsigned long d : 11;
    unsigned long e : 11;
    unsigned long language : 3;
    u16 g;
    u16 h;
    u8 pad8[8];
} Bits_13B0C8;
typedef struct {
    u8 pad0[8];
    u32 f8;
    u32 fC;
    u32 f10;
    u8 pad14[0xAD - 0x14];
    u8 fAD;
    u8 padAE[0xB7 - 0xAE];
    u8 language;
} S_13B0C8;
extern S_13B0C8 D_00143950_0013B0C8;
__asm__(".extern D_001D5520, 16");
__asm__(".extern D_1D4D08, 16");
__asm__(".extern D_1D4D0C, 16");
extern u32 D_001D5520;
extern u16 D_1D4D08;
extern u16 D_1D4D0C;
extern char D_001D4D88[];
extern s32 func_0011B2E8();
extern s32 func_0011B754();

/* Writes the current boot settings, including the language, to dst as 16 hex digits: the text
   that follows "BOPT=" on a command line. */
void func_0013B0C8(char *dst)
{
    Bits_13B0C8 packed;
    u8 *bytes = (u8 *)&packed;
    char hex[16];
    u32 i;

    packed.b = D_001D5520;
    packed.a = D_00143950_0013B0C8.fAD;
    packed.c = D_00143950_0013B0C8.f8;
    packed.d = D_00143950_0013B0C8.fC;
    packed.e = D_00143950_0013B0C8.f10;
    packed.language = D_00143950_0013B0C8.language;
    packed.g = D_1D4D08;
    packed.h = D_1D4D0C;
    for (i = 0; i < 8; i++) {
        func_0011B2E8(hex, D_001D4D88, bytes[i]);
        func_0011B754(dst, hex);
        dst += 2;
    }
}
/* localdecomp:end func_0013B0C8 */

/* localdecomp:start func_0013B208 */
__asm__(".extern D_001D5520_0013B208, 16");
__asm__(".extern D_1D4D08_0013B208, 16");
__asm__(".extern D_1D4D0C_0013B208, 16");
typedef union {
    u8 b[8];
    unsigned long q;
    struct { u32 a : 1; } f;
    u16 h[4];
} Cfg_13B208;
typedef struct {
    u8 pad0[8];
    s32 x8;
    s32 xC;
    s32 x10;
    u8 pad14[0xAD - 0x14];
    u8 xAD;
    u8 padAE[0xB7 - 0xAE];
    u8 language;
} S_143950_13B208;
extern S_143950_13B208 D_00143950;
extern s32 D_001D5520_0013B208;
extern s32 D_1D4D08_0013B208;
extern s32 D_1D4D0C_0013B208;
/* Parses a string of hex digit pairs (the value of the "BOPT=" argument) into 8 bytes and
   restores the boot settings packed in them, including the language. */
void func_0013B208(char *text) {
    Cfg_13B208 packed;
    u8 *cursor = (u8 *)text;
    u8 *out = packed.b;
    s32 hi, lo;
    s32 bits_from_1, bits_from_25, bits_from_2, bits_from_3, bits_from_14;
    while (*cursor != 0) {
        hi = -1;
        lo = -1;
        if (*cursor >= '0' && *cursor <= '9') {
            hi = *cursor - '0';
        } else if (*cursor >= 'A' && *cursor <= 'F') {
            hi = *cursor - 'A' + 10;
        }
        if (cursor[1] >= '0' && cursor[1] <= '9') {
            lo = cursor[1] - '0';
        } else if (cursor[1] >= 'A' && cursor[1] <= 'F') {
            lo = cursor[1] - 'A' + 10;
        }
        cursor += 2;
        *out++ = (hi << 4) + lo;
    }
    bits_from_1 = (s32)(packed.q >> 1);
    bits_from_2 = (s32)(packed.q >> 2);
    bits_from_3 = (s32)(packed.q >> 3);
    bits_from_14 = (s32)(packed.q >> 14);
    bits_from_25 = (s32)(packed.q >> 25);
    D_001D5520_0013B208 = bits_from_1 & 1;
    D_00143950.xAD = packed.f.a;
    D_00143950.x8 = bits_from_2 & 1;
    D_00143950.xC = bits_from_3 & 0x7FF;
    D_00143950.x10 = bits_from_14 & 0x7FF;
    D_00143950.language = bits_from_25 & 7;
    D_1D4D08_0013B208 = packed.h[2];
    D_1D4D0C_0013B208 = packed.h[3];
}
/* localdecomp:end func_0013B208 */

extern u8 D_001D551D;
extern char D_001D4D90[];
extern char D_001D4D98[];
extern void func_001260D0(void);
extern s32 func_0011B9A0(char *, char *, s32);
extern s32 func_0011B610(char *, char *);
extern void func_0013B208(char *);
extern void *func_0013AFF8(void);
extern void func_0011F0A0(s32);
/* localdecomp:start func_0013B330 */
__asm__(".extern D_001D551D_0013B330, 16");
extern u8 D_001D551D_0013B330;

/* The boot program's main loop: reads the BOPT= and gooey arguments, then repeatedly runs a
   program, installs the next one from the loaded image and calls its entry point. The first one
   run is func_00381250. Never returns. */
void func_0013B330(s32 argc, char **argv) {
    extern void func_00381250(void);
    void (*entry)(void);

    func_001260D0();
    D_001D551D = 0;
    if (argc > 0) {
        do {
            if (func_0011B9A0(*argv, D_001D4D90, 5) == 0) {
                func_0013B208(*argv + 5);
                D_001D551D_0013B330 = D_001D551D + 1;
            } else if (func_0011B610(*argv, D_001D4D98) == 0) {
                D_001D551D_0013B330 = D_001D551D + 1;
            }
            argv++;
        } while (--argc != 0);
    }
    entry = func_00381250;
    for (;;) {
        entry();
        entry = (void (*)(void))func_0013AFF8();
        /* Probably flushes the data cache and then the instruction cache before running the new
           code. */
        func_0011F0A0(0);
        func_0011F0A0(2);
    }
}
/* localdecomp:end func_0013B330 */

typedef struct { s32 a; s32 pad; long b; } E_13C578;
extern s32 D_001D4E18;
extern s32 *D_001D4DC0[2];
extern s32 D_001D4DC8[2];
extern E_13C578 *D_001D4DD0[2];
extern u8 *D_001D4DD8[2];
extern s32 D_001D4DE8;
extern s32 D_001D4DF0;
extern long D_001D4DF8;
typedef struct { s32 a, b; } S_1D4900;
extern S_1D4900 D_1D4900;
extern S_1D4900 D_1D49C0;
extern s32 D_1D4980;
extern s32 D_1D4990_0013B3F8;
extern s32 D_1D4A00;
extern u8 D_15C3C0[];
extern u8 D_15D3C0[];
extern u8 D_15E3C0[];
extern u8 D_15F3C0[];
extern u8 D_1603C0[];
extern u8 D_160800[];
extern char D_001D4E20[];
extern char D_001D4E48[];
extern void func_00121FE8(s32);
extern s32 func_00122630(void *, s32, s32);
extern void func_0011AF48();
extern s32 func_0013C348(s32, s32, void *);
/* localdecomp:start func_0013B3F8 */
/* Retail (Ps2EeAs) reaches the second slot of each pointer pair, D_001D4DF8,
   D_1D4A00, the two RPC client records (0x28 bytes, bound flag at +0x24) and the
   two status words with lui while gcc schedules them as small data: per-function
   aliases with a size hint over 8 keep this file's assembler from making them
   $gp-relative (the method of func_0013B818 in 13B808.c and func_0013CD28 in
   13CC10.c). */
__asm__(".extern D_001D4DC0_0013B3F8, 16");
__asm__(".extern D_001D4DC8_0013B3F8, 16");
__asm__(".extern D_001D4DD0_0013B3F8, 16");
__asm__(".extern D_001D4DD8_0013B3F8, 16");
__asm__(".extern D_001D4DF8_0013B3F8, 16");
__asm__(".extern D_1D4A00_0013B3F8, 16");
__asm__(".extern D_1D4900_0013B3F8, 40");
__asm__(".extern D_1D49C0_0013B3F8, 40");
extern s32 *D_001D4DC0_0013B3F8[2];
extern s32 D_001D4DC8_0013B3F8[2];
extern E_13C578 *D_001D4DD0_0013B3F8[2];
extern u8 *D_001D4DD8_0013B3F8[2];
extern long D_001D4DF8_0013B3F8;
extern s32 D_1D4A00_0013B3F8;
extern S_1D4900 D_1D4900_0013B3F8;
extern S_1D4900 D_1D49C0_0013B3F8;
/* sound-server status words, written by the IOP transfer (as func_0013CD28) */
extern volatile s32 D_1D4980_0013B3F8;
extern volatile s32 D_001D4990_0013B3F8;
__asm__(".extern D_1D4980_0013B3F8, 16");
__asm__(".extern D_001D4990_0013B3F8, 16");
/* Starts the 989snd sound system: sets up the command and reply buffers, waits until both RPC
   clients are bound to the sound server, then sends it the start command with the address of the
   status word and the flags. Hangs if a bind fails. */
void func_0013B3F8(s32 flags) {
    s32 i;
    s32 server;
    s32 args[2];

    D_001D4DC0[0] = (s32 *)D_15C3C0;
    D_001D4DC0_0013B3F8[1] = (s32 *)D_15D3C0;
    D_001D4DD8[0] = D_1603C0;
    D_001D4DD8_0013B3F8[1] = D_160800;
    D_001D4DD0[0] = (E_13C578 *)D_15E3C0;
    D_001D4DD0_0013B3F8[1] = (E_13C578 *)D_15F3C0;
    if (flags & 2) D_001D4E18 = 1;
    else D_001D4E18 = 0;
    func_00121FE8(0);
    do {
        if (func_00122630(&D_1D4900_0013B3F8, 0x123456, 0) < 0) {
            func_0011AF48(D_001D4E20, D_001D4E48, 0xB5);
            for (;;) ;
        }
        server = *(s32 *)((u8 *)&D_1D4900_0013B3F8 + 0x24);
        do { for (i = 9999; i != -1; i--) ; } while (0);
    } while (server == 0);
    D_001D4DE8 = 0;
    D_001D4DF0 = 0;
    D_001D4DF8_0013B3F8 = 0;
    D_1D4A00_0013B3F8 = 0;
    do {
        if (func_00122630(&D_1D49C0_0013B3F8, 0x123457, 0) < 0) {
            func_0011AF48(D_001D4E20, D_001D4E48, 0xCA);
            for (;;) ;
        }
        server = *(s32 *)((u8 *)&D_1D49C0_0013B3F8 + 0x24);
        do { for (i = 9999; i != -1; i--) ; } while (0);
    } while (server == 0);
    D_001D4DC8[0] = 0xFFC;
    D_1D4980_0013B3F8 = 0;
    *(s32 *)D_15C3C0 = 0;
    *(s32 *)D_15D3C0 = 0;
    D_001D4DC8_0013B3F8[1] = 0xFFC;
    args[1] = flags;
    args[0] = (s32)&D_1D4980_0013B3F8;
    D_001D4990_0013B3F8 = 0;
    func_0013C348(0, 8, args);
}
/* localdecomp:end func_0013B3F8 */
