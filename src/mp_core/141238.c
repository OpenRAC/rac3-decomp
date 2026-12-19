#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001412D8();
extern void func_00141238();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00141238 */
/* libmpeg/libipu: IPU command word from the sync value; 2.9-ee-991111 */
extern s32 func_0012CD60(void);
extern void func_0012CDB0_00141238(void);
void func_00141238(s32 a, s32 b) {
    u32 x;
    s32 ei;

    x = a;
    ei = func_0012CD60();
    if ((x >> 28) == 7) {
        x &= 0xFFFFFFF;
        x |= 0x80000000;
    } else {
        x &= 0xFFFFFFF;
    }
    *(volatile u32 *)0x1000B010 = x;
    *(volatile s32 *)0x1000B020 = b >> 4;
    *(volatile u32 *)0x1000B000 = 0x100;
    if (ei) {
        func_0012CDB0_00141238();
    }
}
/* localdecomp:end func_00141238 */

/* localdecomp:start func_001412D8 */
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
void func_001423E8(void *s);
void func_001423E0(void *s);
int func_0013FFF0_00141238(void *s, int n);
int func_0013FF08_001412D8(void *s, int n);
void func_00142280_001412D8(void *s, int n);
int func_0013FAA8(void *s);
void func_001477D0(void *s, char *fmt, int x);
extern s32 func_00147778();
extern char D_001B65C8[];
extern char D_001B65F0[];

int func_001412D8(S_133C58 *s, int a1, int *mbaddr, int *first, int *pred)
{
    int code;
    int v;

    s->f12C = 0;
    func_001423E8(s);
    while (func_0013FFF0_00141238(s, 0x18) != 1 && s->f878 == 0) {
        func_00142280_001412D8(s, 8);
    }
    code = func_0013FFF0_00141238(s, 0x20);
    if ((u32)(code - 0x101) >= 0xAF) {
        func_001477D0(s, D_001B65C8, code);
        return 2;
    }
    func_001423E0(s);
    s->f1C4 = func_0013FF08_001412D8(s, 5);
    if (func_0013FF08_001412D8(s, 1)) {
        func_0013FF08_001412D8(s, 1);
        func_00142280_001412D8(s, 7);
        while (func_0013FF08_001412D8(s, 1)) {
            func_00142280_001412D8(s, 8);
        }
    }
    v = func_0013FAA8(s);
    *first = v;
    if (s->f12C) {
        func_00147778(s, D_001B65F0);
        return 1;
    }
    *mbaddr = ((code & 0xFF) - 1) * s->f13C + v - 1;
    *first = 1;
    s->f1C0 = 1;
    pred[5] = 0;
    pred[4] = 0;
    pred[1] = 0;
    pred[0] = 0;
    pred[7] = 0;
    pred[6] = 0;
    pred[3] = 0;
    pred[2] = 0;
    return 0;
}
/* localdecomp:end func_001412D8 */
