#include "common.h"
#include "cpu.h"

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

/* localdecomp:start func_001258E8 */
/* Allocates a timer counter with interrupts disabled. Returns its handle or a negative error
   code. */
int func_001258E8(void) {
    s32 interrupts_were_enabled = func_00124920();
    s32 handle = func_00125878();
    if (interrupts_were_enabled) {
        func_00124970();
    }
    return handle;
}
/* localdecomp:end func_001258E8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00125930);

LINKER_REMNANT("asm/boot_elf/remnants", func_00125938);

/* localdecomp:start func_00125940 */
typedef struct {
    u8 pad0[8];
    u32 id;
    u32 flags;
    u64 start;
} Cnt_125940;
typedef struct {
    u8 pad0[0x1C];
    volatile s32 active;
} Tm_125940;

/* Starts the counter with handle id, arming its alarm if it has a handler. Returns 0, 1 if it
   was already running, 0x80008002 for a bad handle, or 0x80000010 if it is the counter whose
   callback is running. The caller must have interrupts disabled. */
s32 func_00125940(s32 id) {
    extern void *func_001254B8();
    Cnt_125940 *counter;
    Tm_125940 *timers;
    u64 now;

    counter = (Cnt_125940 *)(((u32)id >> 10) << 6);
    if (id < 0 || (id & 0x3FF) != counter->id) {
        return 0x80008002;
    }
    timers = (Tm_125940 *)&D_0013F288;
    if (timers->active == id) {
        return 0x80000010;
    }
    if (counter->flags & 1) {
        return 1;
    }
    now = func_00125820();
    counter->start = now;
    counter->flags |= 1;
    if (counter->flags & 2) {
        func_001254B8(counter);
        func_00125328(now);
    }
    return 0;
}
/* localdecomp:end func_00125940 */

/* localdecomp:start func_001259F0 */
extern s32 func_00125940(s32);
/* Starts a counter with interrupts disabled and returns the result of the start. */
int func_001259F0(int id) {
    s32 interrupts_were_enabled = func_00124920();
    s32 result = func_00125940(id);
    if (interrupts_were_enabled) {
        func_00124970();
    }
    return result;
}
/* localdecomp:end func_001259F0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00125A40);

LINKER_REMNANT("asm/boot_elf/remnants", func_00125A68);

/* localdecomp:start func_00125A70 */
typedef struct {
    u8 pad0[8];
    u32 id;
    u32 flags;
    u64 start;
    u64 elapsed;
    u64 time;
    s32 handler;
    void *gp;
    s32 arg;
} Alarm_125A70;
extern void func_00125540(void *);
extern void *func_001254B8();

/* Sets or clears a counter's alarm: handler is called with arg once the counter reaches time,
   and a null handler removes it. Returns 0, 0x80008002 for a bad handle, or 0x80000010 for the
   counter whose callback is running. The caller must have interrupts disabled. */
s32 func_00125A70(s32 id, u64 time, s32 handler, s32 arg) {
    Alarm_125A70 *counter;
    Tm_125940 *timers;

    counter = (Alarm_125A70 *)(((u32)id >> 10) << 6);
    if (id < 0 || (id & 0x3FF) != counter->id) {
        return 0x80008002;
    }
    timers = (Tm_125940 *)&D_0013F288;
    if (timers->active == id) {
        return 0x80000010;
    }
    if (counter->flags & 2) {
        func_00125540(counter);
    }
    counter->handler = handler;
    if (handler == 0) {
        counter->flags &= ~2;
    } else {
        counter->time = time;
        counter->flags |= 2;
        CpuStoreGp(&counter->gp);
        counter->arg = arg;
        if (counter->flags & 1) {
            func_001254B8(counter);
        }
    }
    func_00125328(func_00125820());
    return 0;
}
/* localdecomp:end func_00125A70 */
