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
extern s32 func_L01_003B3C48(u8 *, u8 *);
extern s32 D_L01_001DE634;
extern s32 func_L01_003B5B68(u8 *);

/* localdecomp:start func_L01_003B3C48 */
typedef struct {
    u8 p0[0x58];
    u8 *next;
    u8 p5C[4];
    s32 time;
} St_003B3C48;
typedef struct {
    u8 p0[0x68];
    St_003B3C48 *st;
} Ob_003B3C48;
typedef struct {
    s32 w0;
    s32 time;
    Ob_003B3C48 *obj;
    s32 group;
    u8 p10[0x6C];
    s32 timeout;
    s32 timeout2;
    s32 check;
    s32 first;
    s32 second;
    s32 single;
    s32 all;
    s32 dead;
    s32 other;
    f32 val;
    s32 count;
    f32 val2;
    s32 count2;
} Cond_003B3C48;

extern s16 *D_L01_0021DE20[];
extern s32 D_L01_001DFB40_003B3C48;
__asm__(".extern D_L01_001DFB40_003B3C48, 16");
extern u8 *D_L01_001E001C_003B3C48;
__asm__(".extern D_L01_001E001C_003B3C48, 16");
extern s32 D_L01_001E0058;
__asm__(".extern D_L01_001E0058, 4");
extern u8 D_001A4C60[];
extern s32 func_L01_00456500(void *, s32);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_L01_003B5F10(u8 *);
extern f32 func_L01_003B5C80(u8 *, s32, s32, s32, s32);
extern s32 func_L01_003B5B88_003B3C48(u8 *, s32);
extern s32 func_L01_003B5F30_003B3C48(u8 *, s32);
extern s32 func_L01_003B5EF0_003B3C48(u8 *, s32);
extern f32 func_L01_003B5F60_003B3C48(u8 *, s32);
extern s32 func_L01_003B5FC8_003B3C48(u8 *, s32);

/* Returns 1 as soon as any of the round's failure conditions holds: a time limit passed, a
   failure member or total reaching its goal, the hero inside a shape group, or mobys triggered
   or gone. */
s32 func_L01_003B3C48(u8 *moby, u8 *vars) {
    Cond_003B3C48 *conditions = (Cond_003B3C48 *)vars;
    St_003B3C48 *terminal_vars = conditions->obj->st;

    if (conditions->timeout != 0 && conditions->timeout * 50 < D_L01_001DFB40_003B3C48 - conditions->time) {
        return 1;
    }
    if (conditions->timeout2 != 0 && conditions->timeout2 * 50 < D_L01_001DFB40_003B3C48 - terminal_vars->time) {
        return 1;
    }
    if (conditions->first != 0) {
        s16 *member = D_L01_0021DE20[conditions->group];
        while ((conditions->group & 0xFF) != 0xFF && conditions->group <= D_L01_001E0058 && member != 0 &&
               (member[-1] >= 0 || member == D_L01_0021DE20[conditions->group])) {
            u8 *member_moby = D_L01_001E001C_003B3C48 + ((*(u16 *)member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            if (func_L01_003B5B68(member_moby) && func_L01_003B5B88_003B3C48(member_moby, 1)) {
                return 1;
            }
            member++;
        }
    }
    if (conditions->second != 0) {
        s16 *member = D_L01_0021DE20[conditions->group];
        while ((conditions->group & 0xFF) != 0xFF && conditions->group <= D_L01_001E0058 && member != 0 &&
               (member[-1] >= 0 || member == D_L01_0021DE20[conditions->group])) {
            u8 *member_moby = D_L01_001E001C_003B3C48 + ((*(u16 *)member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            if (func_L01_003B5F10(member_moby) && func_L01_003B5F30_003B3C48(member_moby, 1)) {
                return 1;
            }
            member++;
        }
    }
    if (D_L01_001DE634 != 0) {
        u8 *node = (u8 *)D_L01_001DE634;
        f32 ratio_sum, ratio_sum2;
        s32 ratio_count, ratio_count2, kill_total, count_total;
        ratio_sum2 = 0.0f;
        kill_total = 0;
        count_total = 0;
        ratio_count = 0;
        ratio_count2 = 0;
        ratio_sum = ratio_sum2;
        do {
            St_003B3C48 *node_vars = ((Ob_003B3C48 *)node)->st;
            if (func_L01_003B5B68(node)) {
                if (conditions->val >= 0.0f) {
                    f32 v = func_L01_003B5C80(node, 1, 1, 0, 0);
                    if (v >= 0.0f) {
                        ratio_sum += v;
                        ratio_count++;
                    }
                } else if (conditions->count >= 0) {
                    kill_total += func_L01_003B5EF0_003B3C48(node, 1);
                    ratio_count++;
                } else if (func_L01_003B5B88_003B3C48(node, 1)) {
                    return 1;
                }
            } else if (func_L01_003B5F10(node)) {
                if (conditions->val2 >= 0.0f) {
                    ratio_sum2 += func_L01_003B5F60_003B3C48(node, 1);
                    ratio_count2++;
                } else if (conditions->count2 < 0) {
                    if (func_L01_003B5F30_003B3C48(node, 1)) {
                        return 1;
                    }
                } else {
                    count_total += func_L01_003B5FC8_003B3C48(node, 1);
                    ratio_count2++;
                }
            }
            node = node_vars->next;
        } while (node != 0);
        if (conditions->val >= 0.0f) {
            if (ratio_count >= 2) ratio_sum /= ratio_count;
            if (conditions->val <= ratio_sum) return 1;
        } else if (conditions->count >= 0 && kill_total >= conditions->count) {
            return 1;
        }
        if (conditions->val2 >= 0.0f) {
            if (ratio_count2 >= 2) ratio_sum2 /= ratio_count2;
            if (conditions->val2 <= ratio_sum2) return 1;
        } else if (conditions->count2 >= 0 && count_total >= conditions->count2) {
            return 1;
        }
    }
    if (conditions->check != -1 && func_L01_00456500(D_001A4C60, conditions->check)) {
        return 1;
    }
    if (conditions->single != -1 && func_L01_00456250(D_L01_001E001C + (conditions->single << 8))) {
        return 1;
    }
    if (conditions->all != -1) {
        s32 ok = 1;
        s16 *member = D_L01_0021DE20[conditions->all];
        while ((conditions->all & 0xFF) != 0xFF && conditions->all <= D_L01_001E0058 && member != 0 &&
               (member[-1] >= 0 || member == D_L01_0021DE20[conditions->all])) {
            u8 *member_moby = D_L01_001E001C_003B3C48 + ((*(u16 *)member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            if (!func_L01_00456250(member_moby)) {
                ok = 0;
                break;
            }
            member++;
        }
        if (ok) return 1;
    }
    if (conditions->dead != -1) {
        u8 *member_moby = D_L01_001E001C + (conditions->dead << 8);
        if (member_moby == 0) return 1;
        if (member_moby[0x20] == 0xFE) return 1;
        if (member_moby[0x20] == 0xFD) return 1;
    }
    if (conditions->other != -1 && !func_L01_00445AD0(conditions->other, -1, 0)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003B3C48 */
