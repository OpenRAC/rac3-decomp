#include "common.h"
#include "cpu.h"

/* NTSC-U version of func_0019BC10 (src/mp_core/net/voice.c): the NTSC vblank advances the playback
 * clock by 16.7 ms (16700) where PAL's advances it by 20 ms (20000). */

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

extern s32 D_U_00241880;
extern s32 D_U_00241884;
extern s32 D_U_00241898;
extern s32 D_U_0024189C[] __attribute__((section(".sdata")));
extern s32 D_U_002418C0;
extern s32 func_U_0012E3E8(s32 ticks, s32 (*handler)(s32, s32, s32, VoiceTimer *), VoiceTimer *timer);
extern s32 func_U_0019BE10(s32 alarm, s32 time, s32 scheduled, VoiceTimer *timer);

/* localdecomp:start func_U_0019BD50 */
s32 func_U_0019BD50(s32 cause, VoiceTimer *timer) {
    if ((D_U_00241884 & 7) == 0) {
        D_U_00241898 = 6;
        D_U_0024189C[0] = 8;
        D_U_002418C0 = 1;
    }
    D_U_00241884++;
    D_U_00241880 -= 16700;
    if (D_U_00241880 < 0) {
        D_U_00241880 = 0;
    }

    if (timer->alarmState.enabled) {
        timer->alarmState.remaining = timer->alarmState.wakeups - 1;
        timer->alarmState.alarm = func_U_0012E3E8(0, func_U_0019BE10, timer);
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end func_U_0019BD50 */
