#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0019BF20(void);
extern s32 func_0019BFF0(void);
extern void func_0019C0C0(void);
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

#include "cpu.h"

/* The interrupt callback receives the thread ID followed by its alarm state.
 * The alarm decrements remaining, which shutdown polls before deleting the thread. */
typedef struct {
    s32 remaining;
    s32 wakeups;
    s32 alarm;
    s32 enabled;
} AlarmState;

typedef struct {
    s32 thread;
    AlarmState alarmState;
} VoiceTimer;

typedef struct {
    u8 frame[6][320];
} VoiceBlock;

typedef struct {
    u8 data[320];
} VoiceFrame;

typedef struct {
    s32 status;
    void (*entry)(void *);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
    u8 pad18[8];
    u32 options;
    u8 pad24[12];
} ThreadParam;

extern u8 D_00235CE0[0x800];
extern VoiceBlock D_002364E0[16];
extern VoiceFrame D_0023DCE0[8];
extern VoiceBlock D_0023E6E0;
extern s32 D_00240660[8];
extern s32 D_00240680[8];
extern s32 D_002406A0[] __attribute__((section(".sdata")));
extern s32 D_002416E0;
extern AlarmState D_002416E4[] __attribute__((section(".sdata")));
extern s32 D_00241700;
extern s32 D_00241704;
/* The second transfer count also has its own linker symbol. */
extern s32 D_00241708[2];
extern s32 D_0024170C[] __attribute__((section(".sdata")));
extern s32 D_00241710;
extern s32 D_00241718;
extern s32 D_0024171C[] __attribute__((section(".sdata")));
extern s32 D_00241720;
extern s32 D_00241724;
extern s32 D_00241728;
extern s32 D_0024172C;
extern s32 D_00241730;
extern s32 D_00241734;
extern s32 D_00241738;
extern s32 D_0024173C;
extern s32 D_00241740;
extern s32 D_00241750[] __attribute__((section(".sdata")));
extern u8 D_00247FC0[] __attribute__((section(".sdata")));

extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 func_00125F50_0019BEB8(s32 cause, s32 (*handler)(s32, VoiceTimer *), s32 next, void *arg);
extern s32 func_00125F60(s32 cause, s32 handler);
extern s32 func_00126060(ThreadParam *thread);
extern s32 func_00126070(s32 thread);
extern s32 func_001260B0(s32 thread);
extern s32 func_00126180(void);
extern s32 func_00126D00(s32 cause);
extern s32 func_00126D68(s32 cause);
extern s32 func_00127068(s32 thread);
extern s32 func_001271D0(s32 thread, void *arg);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_0012E188(s32 high, s32 low);
extern s32 func_0012E3E8(s32 ticks, s32 (*handler)(s32, s32, s32, VoiceTimer *), VoiceTimer *timer);
extern s32 func_0018FA48(s32 target, s32 *status);
extern s32 func_0019B910(void);
extern s32 func_0019BB68(s32 direction, void *data, s32 size);
extern s32 func_0019BBD8(void);
extern s32 func_0019BCD0(s32 alarm, s32 time, s32 scheduled, VoiceTimer *timer);
extern void func_0019C148(void);
extern void func_0019D368(void);

/* localdecomp:start func_0019BC10 */
s32 func_0019BC10(s32 cause, VoiceTimer *timer) {
    /* The PAL vblank advances the playback clock by 20 ms. */
    if ((D_00241704 & 7) == 0) {
        D_00241718 = 6;
        D_0024171C[0] = 8;
        D_00241740 = 1;
    }
    D_00241704++;
    D_00241700 -= 20000;
    if (D_00241700 < 0) {
        D_00241700 = 0;
    }

    if (timer->alarmState.enabled) {
        timer->alarmState.remaining = timer->alarmState.wakeups - 1;
        timer->alarmState.alarm = func_0012E3E8(0, func_0019BCD0, timer);
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end func_0019BC10 */

/* localdecomp:start func_0019BCB0 */
void func_0019BCB0(void *arg) {
    for (;;) {
        func_00126180();
        func_0019C148();
    }
}
/* localdecomp:end func_0019BCB0 */

/* localdecomp:start func_0019BCD0 */
s32 func_0019BCD0(s32 alarm, s32 time, s32 scheduled, VoiceTimer *timer) {
    if (timer->alarmState.enabled) {
        func_00127068(timer->thread);
        if (timer->alarmState.remaining) {
            timer->alarmState.remaining--;
            timer->alarmState.alarm =
                func_0012E3E8(func_0012E188(0, 16666 / timer->alarmState.wakeups),
                              func_0019BCD0, timer);
        }
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end func_0019BCD0 */

/* localdecomp:start func_0019BD50 */
VoiceBlock *func_0019BD50(void) {
    VoiceBlock *block = &D_002364E0[D_00241730];
    s32 next = D_00241730 + 1;

    D_00241730 = next < 0 ? 16 : (next == 16 ? 0 : next);
    return block;
}
/* localdecomp:end func_0019BD50 */

/* localdecomp:start func_0019BD90 */
VoiceFrame *func_0019BD90(void) {
    VoiceFrame *frame = 0;

    if (D_00241738 != D_0024173C) {
        s32 next = D_00241738 + 1;

        frame = &D_0023DCE0[D_00241738];
        D_00241738 = next < 0 ? 8 : (next == 8 ? 0 : next);
    }
    return frame;
}
/* localdecomp:end func_0019BD90 */

/* localdecomp:start func_0019BDE0 */
void func_0019BDE0(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        D_00240660[i] = -1;
    }
    func_0019D368();
    func_0011D534(&D_0023E6E0, 0, sizeof(VoiceBlock));
    D_00241750[0] = 6;
    D_00241738 = 0;
    D_0024173C = 0;
    D_0024172C = 0;
    D_00241730 = 0;
    for (i = 0; i < 16; i++) {
        func_0011D534(&D_002364E0[i], 0, sizeof(VoiceBlock));
    }
    D_00241734 = sizeof(VoiceFrame);
    D_00241728 = sizeof(VoiceBlock);
    D_00241708[0] = 0;
    D_0024170C[0] = 0;
}
/* localdecomp:end func_0019BDE0 */

/* localdecomp:start func_0019BEB8 */
void func_0019BEB8(s32 wakeups) {
    func_0019BDE0();
    if (wakeups) {
        D_002416E4[0].wakeups = wakeups;
        D_002416E4[0].enabled = 1;
    }
    D_00241710 = func_00125F50_0019BEB8(2, func_0019BC10, -1, &D_002416E0);
    func_00126D68(2);
    D_00241720 = 1;
}
/* localdecomp:end func_0019BEB8 */

/* localdecomp:start func_0019BF20 */
void func_0019BF20(void) {
    volatile s32 *pending;

    if (D_00241720) {
        if (func_00126D00(2) == 1) {
            func_00125F60(2, D_00241710);
        }
        func_0012CD60();
        func_0012CDB0();
        if (D_002416E4[0].enabled) {
            func_0012CD60();
            pending = &D_002416E4[0].remaining;
            func_0012CDB0();
            if (*pending) {
                while (*pending) {
                }
            }
            D_002416E4[0].wakeups = 0;
            D_002416E4[0].remaining = 0;
            D_002416E4[0].alarm = 0;
            D_002416E4[0].enabled = 0;
        }
        D_00241720 = 0;
        D_00241710 = -1;
    }
}
/* localdecomp:end func_0019BF20 */

/* localdecomp:start func_0019BFF0 */
s32 func_0019BFF0(void) {
    ThreadParam thread;
    s32 i;

    if (!D_00241724) {
        func_0011D534(D_00235CE0, 0, sizeof(D_00235CE0));
        thread.entry = func_0019BCB0;
        thread.stackSize = sizeof(D_00235CE0);
        thread.stack = D_00235CE0;
        thread.gp = D_00247FC0;
        thread.priority = 1;
        thread.options = 0;
        D_002416E0 = func_00126060(&thread);
        if (D_002416E0 == -1) {
            return 0;
        }
        func_001271D0(D_002416E0, 0);
        for (i = 0; i < 8; i++) {
            D_00240680[i] = 0;
        }
        D_00241724 = 1;
    }
    return 1;
}
/* localdecomp:end func_0019BFF0 */

/* localdecomp:start func_0019C0C0 */
void func_0019C0C0(void) {
    volatile s32 *pending;

    if (D_00241724) {
        func_0012CD60();
        pending = &D_002416E4[0].remaining;
        func_0012CDB0();
        if (*pending) {
            while (*pending) {
            }
        }
        func_001260B0(D_002416E0);
        func_00126070(D_002416E0);
        D_00241724 = 0;
        D_002416E0 = -1;
    }
}
/* localdecomp:end func_0019C0C0 */

/* localdecomp:start func_0019C148 */
void func_0019C148(void) {
    s32 direction;
    void *data;
    s32 size;
    s32 nextIn, nextOut;
    s32 transferredIn, transferredOut;

    if (!func_0019B910()) {
        return;
    }
    if (func_0018FA48(1, D_002406A0) == 1) {
        return;
    }
    direction = func_0019BBD8();
    if (direction == -1) {
        return;
    }

    /* Capture advances before the transfer. Playback still uses the current block. */
    if (direction == 0) {
        transferredIn = D_00241708[0];
        D_00241708[0] = 0;
        D_00241734 -= transferredIn;
        if (D_00241734 == 0) {
            nextIn = D_0024173C + 1;
            D_0024173C = nextIn < 0 ? 8 : (nextIn == 8 ? 0 : nextIn);
            D_00241734 = sizeof(VoiceFrame);
        }
        data = &D_0023DCE0[D_0024173C];
        size = D_00241734;
    } else {
        data = &D_002364E0[D_0024172C];
        transferredOut = D_00241708[D_00241740];
        D_00241708[D_00241740] = 0;
        D_00241728 -= transferredOut;
        if (D_00241728 == 0) {
            nextOut = D_0024172C + 1;
            D_0024172C = nextOut < 0 ? 16 : (nextOut == 16 ? 0 : nextOut);
            D_00241728 = sizeof(VoiceBlock);
        }
        size = D_00241728;
    }

    func_0019BB68(direction, data, size);
    if (direction == 1) {
        D_00241700 += (size / 320) * 20000;
    }
}
/* localdecomp:end func_0019C148 */

LINKER_REMNANT("asm/mp_core/remnants", func_0019C2B8);
