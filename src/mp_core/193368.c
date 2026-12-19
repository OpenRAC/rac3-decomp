#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00193368 */
typedef struct { s32 a; s32 pad; long b; } E_13C578;
extern s32 D_00240BF8;
extern s32 *D_00240BA0[2];
extern s32 D_00240BA8[2];
extern E_13C578 *D_00240BB0[2];
extern u8 *D_00240BB8[2];
extern s32 D_00240BC8;
extern s32 D_00240BD0;
typedef struct { s32 a, b; } S_1D4900;
extern u8 D_001EC180[];
extern u8 D_001ED180[];
extern u8 D_001EE180[];
extern u8 D_001EF180[];
extern u8 D_001F0180[];
extern u8 D_001F05C0[];
extern char D_00240C00[];
extern char D_00240C28[];
extern void func_00129490(s32);
extern s32 func_00129C38(void *, s32, s32);
extern void func_0011E718();
extern s32 func_00193F90(s32, s32, void *);
/* Retail (Ps2EeAs) reaches the second slot of each pointer pair, D_001D4DF8,
   D_1D4A00, the two RPC client records (0x28 bytes, bound flag at +0x24) and the
   two status words with lui while gcc schedules them as small data: per-function
   aliases with a size hint over 8 keep this file's assembler from making them
   $gp-relative (the method of func_0013B818 in 13B808.c and func_0013CD28 in
   13CC10.c). */
__asm__(".extern D_00240BA0_00193368, 16");
__asm__(".extern D_00240BA8_00193368, 16");
__asm__(".extern D_00240BB0_00193368, 16");
__asm__(".extern D_00240BB8_00193368, 16");
__asm__(".extern D_00240BD8_00193368, 16");
__asm__(".extern D_00240140_00193368, 16");
__asm__(".extern D_00240040_00193368, 40");
__asm__(".extern D_00240100_00193368, 40");
extern s32 *D_00240BA0_00193368[2];
extern s32 D_00240BA8_00193368[2];
extern E_13C578 *D_00240BB0_00193368[2];
extern u8 *D_00240BB8_00193368[2];
extern long D_00240BD8_00193368;
extern s32 D_00240140_00193368;
extern S_1D4900 D_00240040_00193368;
extern S_1D4900 D_00240100_00193368;
/* sound-server status words, written by the IOP transfer (as func_0013CD28) */
extern volatile s32 D_002400C0_00193368;
extern volatile s32 D_002400D0_00193368;
__asm__(".extern D_002400C0_00193368, 16");
__asm__(".extern D_002400D0_00193368, 16");
void func_00193368(s32 flags) {
    s32 i;
    s32 sv;
    s32 buf[2];

    D_00240BA0[0] = (s32 *)D_001EC180;
    D_00240BA0_00193368[1] = (s32 *)D_001ED180;
    D_00240BB8[0] = D_001F0180;
    D_00240BB8_00193368[1] = D_001F05C0;
    D_00240BB0[0] = (E_13C578 *)D_001EE180;
    D_00240BB0_00193368[1] = (E_13C578 *)D_001EF180;
    if (flags & 2) D_00240BF8 = 1;
    else D_00240BF8 = 0;
    func_00129490(0);
    do {
        if (func_00129C38(&D_00240040_00193368, 0x123456, 0) < 0) {
            func_0011E718(D_00240C00, D_00240C28, 0xB5);
            for (;;) ;
        }
        sv = *(s32 *)((u8 *)&D_00240040_00193368 + 0x24);
        do { for (i = 9999; i != -1; i--) ; } while (0);
    } while (sv == 0);
    D_00240BC8 = 0;
    D_00240BD0 = 0;
    D_00240BD8_00193368 = 0;
    D_00240140_00193368 = 0;
    do {
        if (func_00129C38(&D_00240100_00193368, 0x123457, 0) < 0) {
            func_0011E718(D_00240C00, D_00240C28, 0xCA);
            for (;;) ;
        }
        sv = *(s32 *)((u8 *)&D_00240100_00193368 + 0x24);
        do { for (i = 9999; i != -1; i--) ; } while (0);
    } while (sv == 0);
    D_00240BA8[0] = 0xFFC;
    D_002400C0_00193368 = 0;
    *(s32 *)D_001EC180 = 0;
    *(s32 *)D_001ED180 = 0;
    D_00240BA8_00193368[1] = 0xFFC;
    buf[1] = flags;
    buf[0] = (s32)&D_002400C0_00193368;
    D_002400D0_00193368 = 0;
    func_00193F90(0, 8, buf);
}
/* localdecomp:end func_00193368 */
