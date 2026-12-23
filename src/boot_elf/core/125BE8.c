#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
typedef struct { s32 pad0; s32 f4; s32 f8; s32 fc; s32 f10; void *f14; s32 f18; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30; void *f34; } S_124988;
extern s32 D_0013E310[];
extern s32 D_0013E314[];
extern u8 D_00150DC0[];
extern u8 D_00150DD0[];
extern s32 func_0011EE20(void *);
extern u32 D_0013E300[4];
extern u32 D_0013E2F8;
extern void func_00124B80(u32, u32);
extern u32 func_00124A68(u32, u32, void *);
extern void func_00124A28(void);
extern void func_001249F0(void);
extern void func_0011EED0(s32 *);
extern void func_0011EEC0(s32 *);
extern char *D_0013E020;
extern int D_0013EAD8[];
extern void func_00124DA8(int a, int b);
extern void *func_00124D68(void *dst, void *src, int n);
extern int func_0011B868();
extern void func_0011EA60(char *p, s32 argc, char *s);
extern void func_00124ED0();
extern void func_00124ED0(s32);
extern void func_0011EA40(s32);
typedef struct { u32 a; u32 v; } P_124FB8;
extern void func_00124F50(u32, u32);
extern void func_00124F60(u32, void *, s32);
extern u32 func_00124FA8(u32);
extern void func_0011F0A0(s32);
extern P_124FB8 D_0013F248[];
extern u8 D_0013EAE0[];
extern u8 D_0013F220[];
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
extern Timer_125130 D_0013F288;
extern Alarm_125130 D_157AC0[];
extern s32 func_0011A264();
extern s32 func_00125C68(void);
extern int func_0011EB10(int cause, void *handler, int next, void *arg);
extern int func_0011F8D8(int cause);
extern void func_00125100(int n);
extern void func_00125110(int n);
extern void func_00125120(int n);
extern int func_00125578();
int func_00124920(void);
int func_00124970(void);
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern void func_00125110(int);
extern u64 func_00125820(void);
extern void func_00125328(u64);
typedef struct Blk_1254B8 {
    struct Blk_1254B8 *next;
    struct Blk_1254B8 *prev;
    u8 pad8[8];
    unsigned long f10;
    unsigned long f18;
    unsigned long f20;
} Blk_1254B8;
typedef struct N_125540 { struct N_125540 *next; struct N_125540 *prev; } N_125540;
extern N_125540 *D_0013F2A0[];
typedef struct {
    u8 p0[0xC];
    s32 xC;
    s32 x10;
    s32 x14;
} G_125878;
typedef struct {
    s32 next;
    u8 p4[0x4];
    s32 x8;
    s32 xC;
    u8 p10[0x8];
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
} N_125878;
extern G_125878 D_0013F288_125878;
int func_00124920(void);
int func_00124970(void);
extern s32 func_00125A70_00125B68();

/* localdecomp:start func_00125BE8 */
/* TimerUSec2BusClock, also present in rac5-sm-decomp. The EE bus clock is 147456000 Hz. */
u64 func_00125BE8(u32 seconds, u32 microseconds) {
    return (u64)seconds * 147456000u + (u64)microseconds * 147456000u / 1000000u;
}
/* localdecomp:end func_00125BE8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00125C58);

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00125C60);

/* localdecomp:start func_00125C68 */
typedef struct Alarm_125C68 {
    struct Alarm_125C68 *next;
    s32 id;
    void *handler;
    void *arg;
} Alarm_125C68;

/* Builds the free list of 64 alarm records. Returns 0. */
s32 func_00125C68(void) {
    extern Alarm_125C68 D_159AC0[];
    extern Alarm_125C68 *D_159EC0;
    s32 i;
    D_159EC0 = D_159AC0;
    for (i = 63; i >= 0; i--) {
        D_159AC0[i].next = &D_159AC0[i + 1];
    }
    D_159AC0[63].next = 0;
    return 0;
}
/* localdecomp:end func_00125C68 */

/* localdecomp:start func_00125CB8 */
typedef struct Alarm_00125CB8 {
    struct Alarm_00125CB8 *next;
    volatile int id;
    s32 (*handler)(s32, s32, s32, void *);
    void *arg;
} Alarm_00125CB8;
extern Alarm_00125CB8 *D_159EC0;

/* Counter callback behind every alarm: calls the alarm's handler with the alarm id and its
   argument. If the handler returns 0, frees the alarm record and returns -1; otherwise passes
   the returned value back. */
s32 func_00125CB8(s32 counter_id, s32 b, s32 c, Alarm_00125CB8 *alarm)
{
    s32 result;

    result = alarm->handler(((s32)alarm << 4) | (counter_id & 0xFE) | 1, b, c, alarm->arg);
    if (result == 0) {
        alarm->next = D_159EC0;
        D_159EC0 = alarm;
        alarm->id = 0;
        return -1;
    }
    return result;
}
/* localdecomp:end func_00125CB8 */
