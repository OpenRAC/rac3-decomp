#include "common.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} Moby_003B3CC0;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} S_3B4CC0b;
typedef struct {
    u8 pad0[0x68];
    S_3B4CC0b *p68;
} S_3B4CC0;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } C_3B5048;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } V_3B5048;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; C_3B5048 *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; V_3B5048 *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} M_3B5048;
typedef struct { f32 f0; s16 h4; } A_3B5048;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } B_3B5048;
typedef struct { u8 p0[8]; void *w8; } E_3B5048;
typedef struct Obj_003B51A0 {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct Obj_003B51A0 *);
} Obj_003B51A0;
typedef void (*Fn_003B52B0)(u8 *, s32);

extern void func_L01_004450F0(s32, s32, s32);
extern u8 *D_L01_001E001C;
extern void func_L01_003B3368(u8 *a0);
extern u8 *func_L01_003B3430(u8 *a0);
extern u8 *D_L01_001E0100[];
extern void func_L01_004F50C8(u8 *, u8 *, s32, s32);
extern void func_L01_003EE650(s32);
extern s32 func_L01_003B3548(u8 *);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern void func_L01_003B4D80(u8 *, u8 *);
extern s32 D_L01_001DE634;

/* localdecomp:start func_L01_003B4D80 */
extern s32 func_0011B2E8(char *, char *, ...);
extern s32 func_L01_00516FD8(s32, char *);
extern s32 func_L01_003B4818(void *a, u8 *b);
extern s32 D_L01_001DFB40_003B4D80;
__asm__(".extern D_L01_001DFB40_003B4D80, 16");
extern char D_L01_001DE720[];
extern char D_L01_001DE728[];
extern char D_L01_001DE738[];
extern char D_L01_001DE740[];
extern char D_L01_001E2130[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E2130, 4");
extern char D_L01_001E2170[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E2170, 4");
extern s32 D_L01_001E0058;
__asm__(".extern D_L01_001E0058, 4");
extern s16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C_003B4D80;
__asm__(".extern D_L01_001E001C_003B4D80, 16");

/* Refreshes a timed round's HUD: writes the time left as minutes and seconds, rounding up, and
   on level 26 also the remaining count (total minus done) of the member that spawns class
   0x1D75. */
void func_L01_003B4D80(u8 *moby, u8 *vars) {
    s32 time_limit;
    s32 frames_left;
    s32 minutes;
    s32 seconds;
    s32 remaining;
    u8 *node;
    u8 *node_vars;
    s16 *member;

    time_limit = *(s32 *)(vars + 0x24);
    if (time_limit == 0) {
        return;
    }
    frames_left = time_limit * 50 - (D_L01_001DFB40_003B4D80 - *(s32 *)(*(u8 **)(*(u8 **)(vars + 8) + 0x68) + 0x60));
    if (frames_left < 0) {
        frames_left = 0;
    }
    seconds = frames_left / 50 % 60;
    minutes = frames_left / 3000;
    if (frames_left % 50 != 0) {
        seconds++;
        if (seconds >= 60) {
            minutes++;
            seconds = 0;
        }
    }
    func_0011B2E8(D_L01_001E2130, D_L01_001DE728, minutes < 10 ? D_L01_001DE738 : D_L01_001DE720, minutes,
                  seconds < 10 ? D_L01_001DE738 : D_L01_001DE720, seconds);
    func_L01_00516FD8(0x140004, D_L01_001E2130);
    if (func_L01_003B4818(moby, vars) == 0) {
        return;
    }
    if ((u8 *)D_L01_001DE634 != 0) {
        remaining = 0;
        for (node = (u8 *)D_L01_001DE634; node != 0; node = *(u8 **)(node_vars + 0x58)) {
            node_vars = *(u8 **)(node + 0x68);
            if (*(s32 *)node_vars == 0x1D75) {
                remaining = *(s32 *)(node_vars + 0xC0) - *(s32 *)(node_vars + 0xC4);
                break;
            }
        }
        func_0011B2E8(D_L01_001E2170, D_L01_001DE740, remaining);
        func_L01_00516FD8(0x140007, D_L01_001E2170);
    } else {
        if (*(s32 *)(vars + 0xC) != -1) {
            remaining = 0;
            for (member = D_L01_0021DE20[*(s32 *)(vars + 0xC)]; (*(s32 *)(vars + 0xC) & 0xFF) != 0xFF && *(s32 *)(vars + 0xC) <= D_L01_001E0058 && member != 0 && (member[-1] >= 0 || member == D_L01_0021DE20[*(s32 *)(vars + 0xC)]); member++) {
                node = D_L01_001E001C_003B4D80 + ((*(u16 *)member & 0x7FFF) << 8);
                if (node == 0) break;
                node_vars = *(u8 **)(node + 0x68);
                if (*(s32 *)node_vars == 0x1D75) {
                    remaining = *(s32 *)(node_vars + 0xC0) - *(s32 *)(node_vars + 0xC4);
                    break;
                }
            }
            func_0011B2E8(D_L01_001E2170, D_L01_001DE740, remaining);
            func_L01_00516FD8(0x140007, D_L01_001E2170);
        } else {
            func_L01_00516FD8(0x140007, D_L01_001DE738);
        }
    }
}
/* localdecomp:end func_L01_003B4D80 */
