#include "common.h"

/* localdecomp:start func_L16_0035C1C0 */
typedef int TI_0035C1C0 __attribute__((mode(TI)));

typedef struct V_0035C1C0 {
    s32 hour;
    s32 sec;
    s32 min;
    s32 chime_timer;
    struct M_0035C1C0 *minute_hand;
    struct M_0035C1C0 *hour_hand;
    s32 sound_slot;
    s32 pad1C;
    s32 chimes_left;
    s32 three_oclock_moby;
    s32 even_hour_moby;
} V_0035C1C0;

typedef struct C_0035C1C0 {
    u8 pad0[0x10];
    s32 i10;
    u8 pad14[0x30];
    u16 h44;
} C_0035C1C0;

typedef struct Q_0035C1C0 {
    u8 pad0[0x38];
    s32 i38;
} Q_0035C1C0;

typedef struct M_0035C1C0 {
    u8 pad0[0x10];
    TI_0035C1C0 q10;
    u8 b20;
    u8 pad21[3];
    C_0035C1C0 *p24;
    u8 pad28[8];
    u8 b30;
    u8 b31;
    u16 h32;
    u16 h34;
    u8 pad36[2];
    long d38;
    u8 pad40[0x28];
    void *p68;
    u8 pad6C[0x2A];
    u16 h96;
    s32 i98;
    u8 pad9C[0x24];
    TI_0035C1C0 qC0;
    u8 padD0[0x20];
    union {
        TI_0035C1C0 q;
        f32 f[4];
    } rF0;
} M_0035C1C0;

extern u8 *D_L16_001E015C;
extern void func_12BE28(void *);
extern void func_13AD58(void *);
extern M_0035C1C0 *func_003C24B0(s32, s32);
extern void func_0038D308(void *, void *);
extern f32 func_L01_0040F518(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C7C38(void *);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_004AA710(void *, s32);
extern s32 func_L01_004AADE8(s32, s32, void *, s32);
extern void func_L01_004AA7E8(void *, s32);

/* Update of a clock: reads the console's time once, then ticks every 50 frames, turns the three
   hands, shows or hides a moby on even hours, sets a flag at three and chimes the hour. */
void func_L16_0035C1C0(M_0035C1C0 *moby) {
    V_0035C1C0 *pvars = moby->p68;
    u8 time_bcd[8];
    M_0035C1C0 *clock_face_part;
    f32 hour12;
    s32 hour24;
    s32 sec;
    s32 min;
    s32 hour;
    s32 k;
    f32 hour_angle;

    if (moby->b20 == 0) {
        moby->h96 = 0;
        moby->b20 = 1;
        moby->b30 = 0xFF;
        moby->h32 = 0x320;
        pvars->chime_timer = 0;
        pvars->chimes_left = 0;
        func_12BE28(time_bcd);
        func_13AD58(time_bcd);
        pvars->minute_hand = func_003C24B0(0xE9F, 0x80);
        if (pvars->minute_hand != 0) {
            pvars->minute_hand->b30 = 0xFF;
            pvars->minute_hand->h32 = 0x320;
            pvars->minute_hand->b31 = 1;
            pvars->minute_hand->b20 = 0;
            pvars->minute_hand->d38 = moby->d38;
            pvars->minute_hand->q10 = moby->q10;
            pvars->minute_hand->rF0.q = moby->rF0.q;
            func_0038D308(&pvars->minute_hand->qC0, &pvars->minute_hand->rF0);
        }
        pvars->hour_hand = func_003C24B0(0xEA0, 0x80);
        if (pvars->hour_hand != 0) {
            pvars->hour_hand->b30 = 0xFF;
            pvars->hour_hand->h32 = 0x320;
            pvars->hour_hand->b31 = 1;
            pvars->hour_hand->b20 = 0;
            pvars->hour_hand->d38 = moby->d38;
            pvars->hour_hand->q10 = moby->q10;
            pvars->hour_hand->rF0.q = moby->rF0.q;
            func_0038D308(&pvars->hour_hand->qC0, &pvars->hour_hand->rF0);
        }
        clock_face_part = func_003C24B0(0xEA1, 0x80);
        if (clock_face_part != 0) {
            clock_face_part->b30 = 0xFF;
            clock_face_part->h32 = 0x320;
            clock_face_part->b31 = 1;
            clock_face_part->b20 = 0;
            clock_face_part->d38 = moby->d38;
            clock_face_part->q10 = moby->q10;
            clock_face_part->rF0.q = moby->rF0.q;
            func_0038D308(&clock_face_part->qC0, &pvars->hour_hand->rF0);
        }
        pvars->hour = time_bcd[3];
        pvars->min = time_bcd[2];
        pvars->sec = time_bcd[1];
        sec = pvars->sec / 16 * 10 + (s32)func_L01_0040F518((f32)pvars->sec, 16.0f);
        min = pvars->min / 16 * 10 + (s32)func_L01_0040F518((f32)pvars->min, 16.0f);
        hour = pvars->hour / 16 * 10 + (s32)func_L01_0040F518((f32)pvars->hour, 16.0f);
        pvars->min = min;
        pvars->sec = sec;
        pvars->hour = hour;
    }

    if (moby->b20 == 1 && moby->h96 == 50) {
        pvars->sec++;
        if (pvars->sec >= 60) {
            pvars->sec = 0;
            pvars->min++;
        }
        if (pvars->min >= 60) {
            pvars->min = 0;
            pvars->hour++;
        }
        if (pvars->hour >= 24) {
            pvars->hour = 0;
        }
        hour12 = (f32)pvars->hour;
        hour24 = (s32)hour12;
        if (hour12 > 12.0f) {
            hour12 -= 12.0f;
        }
        k = (s32)hour12;
        if (k == 0 || k == 2 || k == 4 || k == 6 || k == 8 || k == 10 || k == 12) {
            if (pvars->even_hour_moby != -1) {
                u8 *b = D_L16_001E015C + (pvars->even_hour_moby << 8);
                M_0035C1C0 *e = (M_0035C1C0 *)b;
                e->h34 &= 0xFFBE;
                e->h34 |= e->p24->h44 & 0x1000;
                e->i98 = e->p24->i10;
                e->h34 &= ~2;
            }
        } else {
            if (pvars->even_hour_moby != -1) {
                M_0035C1C0 *e = (M_0035C1C0 *)(D_L16_001E015C + (pvars->even_hour_moby << 8));
                e->i98 = 0;
                e->h34 = (e->h34 | 0x41) & 0xEFFF;
                func_L01_004AA7E8(e, 1);
                e->h34 |= 2;
            }
        }
        if (hour24 == 3) {
            if (pvars->three_oclock_moby != -1) {
                Q_0035C1C0 *q = ((M_0035C1C0 *)(D_L16_001E015C + (pvars->three_oclock_moby << 8)))->p68;
                if (q->i38 == 0) {
                    q->i38 = 1;
                }
            }
        } else {
            if (pvars->three_oclock_moby != -1) {
                Q_0035C1C0 *q = ((M_0035C1C0 *)(D_L16_001E015C + (pvars->three_oclock_moby << 8)))->p68;
                if (q->i38 != 0) {
                    q->i38 = 0;
                }
            }
        }
        if (pvars->sec == 0 && pvars->min == 0) {
            pvars->sound_slot = func_L01_004AADE8(0x10, 0x21, moby, 0);
            pvars->chimes_left = (s32)hour12;
            pvars->chime_timer = 8;
        }
        moby->h96 = 0;
    }

    moby->rF0.f[0] = func_0038DAB8(0.0f, (f32)(pvars->sec * 6) * 0.017453292f);
    func_0038D308(&moby->qC0, &moby->rF0);
    pvars->minute_hand->rF0.f[0] = func_0038DAB8(0.0f, ((f32)pvars->min * 6.0f + (f32)pvars->sec * 0.1f) * 0.017453292f);
    func_0038D308(&pvars->minute_hand->qC0, &pvars->minute_hand->rF0);
    func_003C7C38(pvars->minute_hand);
    hour_angle = (f32)pvars->hour;
    if (hour_angle > 12.0f) {
        hour_angle -= 12.0f;
    }
    hour_angle *= 30.0f;
    hour_angle += (f32)pvars->min * 0.5f;
    pvars->hour_hand->rF0.f[0] = func_0038DAB8(0.0f, hour_angle * 0.017453292f);
    func_0038D308(&pvars->hour_hand->qC0, &pvars->hour_hand->rF0);
    func_003C7C38(pvars->hour_hand);
    if (moby->h96 < 0xFFFF) {
        moby->h96++;
    }
    if (func_0038CAD0(&pvars->chime_timer) && pvars->chimes_left != 0 && !func_L01_004AA710(moby, pvars->sound_slot)) {
        pvars->sound_slot = -1;
        func_L01_004AADE8(0x11, 0x21, moby, 0);
        pvars->chime_timer = 100;
        pvars->chimes_left--;
    }
}
/* localdecomp:end func_L16_0035C1C0 */
