#include "common.h"

typedef struct { int a, b, c; } T;

/* declared by functions of L39_0067A788.c, which this file was cut from */
extern void func_L39_00595628(u8 *, u8 *);

/* localdecomp:start func_L39_0067CE08 */
/*
 * Passes the address of the frame function D_L39_0067CAC0 (func_L39_0067CAC0) to func_001953B8
 * and func_001953D0, which register it with the frame loop.
 */
void func_001953B8(void *);
void func_001953D0(void *);
extern u8 D_L39_0067CAC0[];

void func_L39_0067CE08(void) {
    func_001953B8(D_L39_0067CAC0);
    func_001953D0(D_L39_0067CAC0);
}
/* localdecomp:end func_L39_0067CE08 */

/* localdecomp:start func_L39_0067CE40 */
/*
 * Returns the byte at +0x9D of the object arg0. Called by func_L39_0067C408.
 */
u8 func_L39_0067CE40(void *obj) {
    return (*(u8 *)((u8 *)obj + 0x9D));
}
/* localdecomp:end func_L39_0067CE40 */

/* localdecomp:start func_L39_0067CE48 */
/*
 * ascii_to_charset_inplace_b: A second copy of ascii_to_charset_inplace (func_L39_0067A788):
 * widens the byte string arg0 to 16-bit characters (0x200-byte buffer) and converts it back in
 * place with ucs2_to_charset (func_L39_00595628).
 */
extern void func_L39_00595628(u8 *, u8 *);

void func_L39_0067CE48(u8 *str) {
    u8 buf[0x200];
    u8 *dst = buf;
    u8 *src = str;
    while (*src != 0) {
        *dst++ = 0;
        *dst++ = *src++;
    }
    *dst++ = 0;
    *dst = 0;
    func_L39_00595628(buf, str);
}
/* localdecomp:end func_L39_0067CE48 */

/* localdecomp:start func_L39_0067CEA0 */
/*
 * Returns func_00130760(func_0012DCB0(), 0x24000): the value the idle check of mp_menu_frame
 * subtracts the menu's start time from. Same code as rac4-decomp's func_L00_0077E000.
 */
extern long func_0012DCB0(void);
extern long func_00130760(long arg0, long arg1);

/* from rac4-decomp's func_L00_0077E000 */
s32 func_L39_0067CEA0(void) {
    return func_00130760(func_0012DCB0(), 0x24000);
}
/* localdecomp:end func_L39_0067CEA0 */

/* localdecomp:start func_L39_0067CED8 */
/*
 * mp_entry_alt: A second program entry like mp_entry (func_L39_0059DAD0): the first time it
 * fills a three-pointer block (D_L39_00246890, a local buffer, D_L39_002468A8) as the argument
 * block D_001E19F0, then copies D_L39_002468B0 into the buffer, calls func_00193038 on the part
 * after it and runs mp_startup (func_L39_0059D978) with D_L39_002468B8 as the name and argc 3.
 */
typedef struct S_0067CED8_Blk { char *a; char *b; char *c; } S_0067CED8_Blk;
typedef struct S_0067CED8_Src { s32 w; s16 h; } S_0067CED8_Src;
typedef struct S_0067CED8_Buf { s32 w; s16 h; u8 pad[26]; } S_0067CED8_Buf;
__asm__(".extern D_001E19F0_sda, 4");
extern S_0067CED8_Blk D_001E19F0_sda[] __attribute__((section(".sdata")));
extern s32 D_001E19FC_sda;
extern char D_L39_00246890[];
extern char D_L39_002468A8[];
extern S_0067CED8_Src D_L39_002468B0[];
extern char D_L39_002468B8[];
extern void func_00193038(char *);
extern void func_L39_0059D978(char *, s32, S_0067CED8_Blk *);

void func_L39_0067CED8(void) {
    S_0067CED8_Buf arg_buf;
    S_0067CED8_Blk args;

    if (D_001E19FC_sda == 0) {
        args.a = D_L39_00246890;
        args.c = D_L39_002468A8;
        args.b = (char *)&arg_buf;
        D_001E19FC_sda = 1;
        D_001E19F0_sda[0] = args;
    }
    arg_buf.w = D_L39_002468B0[0].w;
    arg_buf.h = D_L39_002468B0[0].h;
    func_00193038((char *)&arg_buf + 5);
    func_L39_0059D978(D_L39_002468B8, 3, D_001E19F0_sda);
}
/* localdecomp:end func_L39_0067CED8 */
