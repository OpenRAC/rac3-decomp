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
extern s32 func_L01_003B5B68(u8 *);

/* localdecomp:start func_L01_003B3548 */
extern u8 *D_L01_001E001C_003B3548;
__asm__(".extern D_L01_001E001C_003B3548, 16");
extern s32 D_L01_001E0058;
extern s16 *D_L01_0021DE20[];
extern u8 D_L01_001FDBD0[];
extern s16 D_L01_001FD9F0[];
extern u8 *D_L01_001FD180[];
extern s32 func_L01_003B5B68(u8 *a0);
extern s32 func_L01_003B64C0(S_3B4CC0 *a0);

/* Totals func_L01_003B64C0 over the round's group members that are not failure members and whose
   spawned class is of kind 5 or 0x194C. */
s32 func_L01_003B3548(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 total = 0;
    s16 *member;
    if (*(s32 *)(vars + 0xC) != -1) {
        for (member = D_L01_0021DE20[*(s32 *)(vars + 0xC)];
             (*(s32 *)(vars + 0xC) & 0xFF) != 0xFF && *(s32 *)(vars + 0xC) <= D_L01_001E0058 && member != 0 && (member[-1] >= 0 || member == D_L01_0021DE20[*(s32 *)(vars + 0xC)]);
             member++) {
            u8 *member_moby = D_L01_001E001C_003B3548 + ((*(u16 *)member & 0x7FFF) << 8);
            s32 spawn_class;
            u8 class_slot;
            if (member_moby == 0) break;
            spawn_class = **(s32 **)(member_moby + 0x68);
            class_slot = D_L01_001FDBD0[spawn_class];
            if (D_L01_001FD9F0[class_slot] != spawn_class ? spawn_class != 0x194C : D_L01_001FD180[class_slot][0x46] != 5) continue;
            if (func_L01_003B5B68(member_moby) == 0) total += func_L01_003B64C0((S_3B4CC0 *)member_moby);
        }
    }
    return total;
}
/* localdecomp:end func_L01_003B3548 */
