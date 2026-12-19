#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00198690(void);
/* --- end of declarations from other files --- */

typedef struct {
    u8 status;
    u8 second;
    u8 minute;
    u8 hour;
    u8 pad04;
    u8 day;
    u8 month;
    u8 year;
} DmeClock;

extern u8 D_001A5E50[];
extern void func_0014BCF8(void);
extern void func_0016A6A8(void);
extern void func_001629B0(void);
extern void func_0015DA00(void);
extern void func_0016EB48(void);
extern void func_0015F820(void);
extern void func_001758F0(void);
extern void *func_00198608(s32 size);
extern void func_00198660(void *block);
extern s32 func_0014ADB8(DmeAllocate allocate, DmeFree release);
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 func_0014A7C8(DmeConfig *config);
extern void func_00183BE8(char *name, char *domain);
extern s32 func_00139328(DmeClock *clock);
extern void func_0019D500(u32 seed);
extern s32 func_0019D510(void);
extern s32 func_00183BDC(void);
extern void func_00197598(IncomingMessage *message);
extern s32 func_0014A820(DmeConfig *config, DmeInitResult *status);
extern void func_0014BF08(s32 sendSize, s32 receiveSize);

/* localdecomp:start func_00198690 */
s32 func_00198690(void) {
    DmeConfig config;
    DmeInitResult status;
    char name[64];
    char domain[64];
    DmeClock clock;
    s32 port;

    func_0014BCF8();
    func_0016A6A8();
    func_001629B0();
    func_0015DA00();
    func_0016EB48();
    func_0015F820();
    func_001758F0();
    func_0014ADB8(func_00198608, func_00198660);

    func_0011D534(&config, 0, sizeof(config));
    func_0011D534(&status, 0, sizeof(status));
    func_0014A7C8(&config);
    func_00183BE8(name, domain);
    func_00139328(&clock);
    /* Mix the EE timer 1 count with the calendar clock. */
    func_0019D500(((u32)clock.second << 24 | (u32)clock.minute << 16 |
                  (u32)clock.hour << 8 | clock.day) ^ *(volatile u32 *)0x10000800);
    port = 6000 + func_0019D510() % 500;
    config.address = func_00183BDC();
    config.port = port;
    config.alias = config.name = D_001A5E50[0] ? name : 0;
    config.callback = func_00197598;
    if (func_0014A820(&config, &status)) {
        return 1;
    }
    func_0014BF08(0x2000, 0x2000);
    return 0;
}
/* localdecomp:end func_00198690 */
