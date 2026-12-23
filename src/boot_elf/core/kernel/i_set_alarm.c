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
extern u32 *func_00124A28(void);
extern s32 func_001249F0(void);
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

/* localdecomp:start func_00125D18 */
typedef struct Alarm_125D18 {
    struct Alarm_125D18 *next;
    volatile int id;
    void *handler;
    void *arg;
} Alarm_125D18;
extern Alarm_125D18 *D_159EC0;
extern int func_001258E8(void);
extern s32 func_00125B68(int id, int time, void *cb, void *arg);
extern int func_001259F0(int id);
extern s32 func_00125CB8();
int func_00124920(void);
int func_00124970(void);

/* Sets an alarm that calls handler with arg after time, using a new counter. Returns the alarm
   id, 0x80000016 for a null handler, 0x80008005 when no alarm record is free, or the counter
   allocation error. */
int func_00125D18(int time, void *handler, void *arg)
{
    Alarm_125D18 *alarm;
    Alarm_125D18 *free_alarm;
    int interrupts_were_enabled;
    int counter_id;

    if (handler == 0) {
        return 0x80000016;
    }
    interrupts_were_enabled = func_00124920();
    free_alarm = D_159EC0;
    if (free_alarm) {
        D_159EC0 = free_alarm->next;
    }
    alarm = free_alarm;
    if (alarm == 0) {
        if (interrupts_were_enabled) {
            func_00124970();
        }
        return 0x80008005;
    }
    counter_id = func_001258E8();
    if (counter_id < 0) {
        alarm->next = D_159EC0;
        D_159EC0 = alarm;
        alarm->id = 0;
        if (interrupts_were_enabled) {
            func_00124970();
        }
        return counter_id;
    }
    alarm->handler = handler;
    alarm->arg = arg;
    alarm->id = counter_id;
    func_00125B68(counter_id, time, func_00125CB8, alarm);
    func_001259F0(counter_id);
    if (interrupts_were_enabled) {
        func_00124970();
    }
    return ((u32)alarm << 4) | (counter_id & 0xFE) | 1;
}
/* localdecomp:end func_00125D18 */

/* localdecomp:start func_00125E48 */
typedef struct Node_125E48 {
    struct Node_125E48 *next;
    volatile s32 id;
    s32 x8;
    s32 xC;
} Node_125E48;

extern Node_125E48 *D_159EC0_00125E48;
extern s32 func_00125878(void);
extern void func_00125A70(s32, s32, void *, Node_125E48 *);
extern s32 func_00125940(s32);
extern s32 func_00125CB8(void);

/* Pops a record off the free alarm list. Returns 0 when the list is empty. */
static inline Node_125E48 *alloc_125E48(void) {
    Node_125E48 *alarm = D_159EC0_00125E48;
    if (alarm != 0) {
        D_159EC0_00125E48 = alarm->next;
    }
    return alarm;
}

/* Pushes an alarm record back onto the free list. */
static inline void free_125E48(Node_125E48 *alarm) {
    alarm->next = D_159EC0_00125E48;
    D_159EC0_00125E48 = alarm;
}

/* Sets an alarm that calls a handler with its argument after the given time, for callers that
   already have interrupts disabled. Returns the alarm id, 0x80000016 for a null handler,
   0x80008005 when no alarm record is free, or the counter allocation error. */
s32 func_00125E48(s32 time, s32 handler, s32 arg) {
    Node_125E48 *alarm;
    s32 counter_id;

    if (handler == 0) {
        return 0x80000016;
    }
    alarm = alloc_125E48();
    if (alarm == 0) {
        return 0x80008005;
    }
    counter_id = func_00125878();
    if (counter_id < 0) {
        free_125E48(alarm);
        alarm->id = 0;
        return counter_id;
    }
    alarm->x8 = handler;
    alarm->xC = arg;
    alarm->id = counter_id;
    func_00125A70(counter_id, time, func_00125CB8, alarm);
    func_00125940(counter_id);
    return ((s32)alarm << 4) | (counter_id & 0xFE) | 1;
}
/* localdecomp:end func_00125E48 */
