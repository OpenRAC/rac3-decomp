#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int func_0012D570(int);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012D570 */
typedef struct Alarm_125130 {
    struct Alarm_125130 *next;
    u8 pad4[0x40 - 4];
} Alarm_125130;
typedef struct {
    u64 f0;
    int id;
    int fC;
    int f10;
    Alarm_125130 *free;
} Timer_125130;
extern Timer_125130 D_0019F398;
extern Alarm_125130 D_001C81C0[];
extern s32 func_0011D534();
extern s32 func_0012E208(void);
extern int func_00125F50(int cause, void *handler, int next, void *arg);
extern int func_00126D68(int cause);
extern void func_0012D540(int n);
extern void func_0012D550(int n);
extern void func_0012D560(int n);
extern int func_0012D9B8();
int func_0012CD60(void);
int func_0012CDB0(void);

int func_0012D570(int mode)
{
    int i;
    int id;
    int di;
    u32 m;

    if (D_0019F398.id >= 0) {
        return 0x80008001;
    }
    D_0019F398.f0 = 0;
    D_0019F398.f10 = 0;
    func_0011D534(D_001C81C0, 0, 0x2000);
    D_0019F398.free = D_001C81C0;
    for (i = 0x7F; i >= 0; i--) {
        D_001C81C0[i].next = &D_001C81C0[i + 1];
    }
    D_001C81C0[0x7F].next = 0;
    func_0012E208();
    id = func_00125F50(0xB, func_0012D9B8, 0, 0);
    if (id < 0) {
        return 0x80009021;
    }
    D_0019F398.id = id;
    di = func_0012CD60();
    m = *(volatile u32 *)0x10001010;
    m = (m & ~3) | mode;
    m |= 0x300;
    if (!(m & 0x80)) {
        func_0012D540(0);
        m |= 0xC80;
        func_0012D560(0xFFFF);
    }
    func_0012D550(m);
    func_00126D68(0xB);
    if (di) {
        func_0012CDB0();
    }
    return 0;
}
/* localdecomp:end func_0012D570 */
