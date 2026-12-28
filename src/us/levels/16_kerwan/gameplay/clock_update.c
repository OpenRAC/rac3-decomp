#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L16_0035B6C0 */

typedef struct ClockVars {
    s32 hour;
    s32 sec;
    s32 min;
    s32 timer;
    ClockMoby *minHand;
    ClockMoby *hourHand;
    s32 sound;
    s32 pad1C;
    s32 chimes;
    s32 three_oclock_moby;
    s32 even_hour_moby;
} ClockVars;


extern u8 *D_L16_001E015C_0035B6C0;
extern void boot_sce_cd_read_clock(void *);
extern void sce_scf_get_local_time_from_rtc(void *);
extern ClockMoby *moby_spawn_us(s32, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 fast_fmod(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void moby_update_bounds_us(void *);
extern s32 timer_tick_us(void *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern void moby_sounds_stop(void *, s32);

/*
 * Update of a clock: reads the console's time once, then ticks every 60 frames, turns the three
 * hands, shows or hides a moby on even hours, sets a flag at three and chimes the hour.
 */
void clock_update_us(ClockMoby *m) {
    ClockVars *p = m->pvars;
    u8 clock[8];
    ClockMoby *o;
    f32 hf;
    s32 h;
    s32 sec;
    s32 min;
    s32 hr;
    s32 k;
    f32 hh;

    if (m->state == 0) {
        m->counter = 0;
        m->state = 1;
        m->update_dist = 0xFF;
        m->draw_dist = 0x320;
        p->timer = 0;
        p->chimes = 0;
        boot_sce_cd_read_clock(clock);
        sce_scf_get_local_time_from_rtc(clock);
        p->minHand = moby_spawn_us(0xE9F, 0x80);
        if (p->minHand != 0) {
            p->minHand->update_dist = 0xFF;
            p->minHand->draw_dist = 0x320;
            p->minHand->in_view = 1;
            p->minHand->state = 0;
            p->minHand->light = m->light;
            p->minHand->position = m->position;
            p->minHand->rotation.q = m->rotation.q;
            mat3_from_euler_vu0_us(&p->minHand->matrix, &p->minHand->rotation);
        }
        p->hourHand = moby_spawn_us(0xEA0, 0x80);
        if (p->hourHand != 0) {
            p->hourHand->update_dist = 0xFF;
            p->hourHand->draw_dist = 0x320;
            p->hourHand->in_view = 1;
            p->hourHand->state = 0;
            p->hourHand->light = m->light;
            p->hourHand->position = m->position;
            p->hourHand->rotation.q = m->rotation.q;
            mat3_from_euler_vu0_us(&p->hourHand->matrix, &p->hourHand->rotation);
        }
        o = moby_spawn_us(0xEA1, 0x80);
        if (o != 0) {
            o->update_dist = 0xFF;
            o->draw_dist = 0x320;
            o->in_view = 1;
            o->state = 0;
            o->light = m->light;
            o->position = m->position;
            o->rotation.q = m->rotation.q;
            mat3_from_euler_vu0_us(&o->matrix, &p->hourHand->rotation);
        }
        p->hour = clock[3];
        p->min = clock[2];
        p->sec = clock[1];
        sec = p->sec / 16 * 10 + (s32)fast_fmod((f32)p->sec, 16.0f);
        min = p->min / 16 * 10 + (s32)fast_fmod((f32)p->min, 16.0f);
        hr = p->hour / 16 * 10 + (s32)fast_fmod((f32)p->hour, 16.0f);
        p->min = min;
        p->sec = sec;
        p->hour = hr;
    }

    if (m->state == 1 && m->counter == 60) {
        p->sec++;
        if (p->sec >= 60) {
            p->sec = 0;
            p->min++;
        }
        if (p->min >= 60) {
            p->min = 0;
            p->hour++;
        }
        if (p->hour >= 24) {
            p->hour = 0;
        }
        hf = (f32)p->hour;
        h = (s32)hf;
        if (hf > 12.0f) {
            hf -= 12.0f;
        }
        k = (s32)hf;
        if (k == 0 || k == 2 || k == 4 || k == 6 || k == 8 || k == 10 || k == 12) {
            if (p->even_hour_moby != -1) {
                u8 *b = D_L16_001E015C_0035B6C0 + (p->even_hour_moby << 8);
                ClockMoby *e = (ClockMoby *)b;
                e->mode_flags &= 0xFFBE;
                e->mode_flags |= e->pclass->unk_44 & 0x1000;
                e->collision = e->pclass->collision;
                e->mode_flags &= ~2;
            }
        } else {
            if (p->even_hour_moby != -1) {
                ClockMoby *e = (ClockMoby *)(D_L16_001E015C_0035B6C0 + (p->even_hour_moby << 8));
                e->collision = 0;
                e->mode_flags = (e->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(e, 1);
                e->mode_flags |= 2;
            }
        }
        if (h == 3) {
            if (p->three_oclock_moby != -1) {
                ClockThreeOclockVars *q = ((ClockMoby *)(D_L16_001E015C_0035B6C0 + (p->three_oclock_moby << 8)))->pvars;
                if (q->unk_38 == 0) {
                    q->unk_38 = 1;
                }
            }
        } else {
            if (p->three_oclock_moby != -1) {
                ClockThreeOclockVars *q = ((ClockMoby *)(D_L16_001E015C_0035B6C0 + (p->three_oclock_moby << 8)))->pvars;
                if (q->unk_38 != 0) {
                    q->unk_38 = 0;
                }
            }
        }
        if (p->sec == 0 && p->min == 0) {
            p->sound = level_l01_sound_play(0x10, 0x21, m, 0);
            p->chimes = (s32)hf;
            p->timer = 10;
        }
        m->counter = 0;
    }

    m->rotation.f[0] = angle_add_us(0.0f, (f32)(p->sec * 6) * DEG_TO_RAD(1.0f));
    mat3_from_euler_vu0_us(&m->matrix, &m->rotation);
    p->minHand->rotation.f[0] = angle_add_us(0.0f, ((f32)p->min * 6.0f + (f32)p->sec * 0.1f) * DEG_TO_RAD(1.0f));
    mat3_from_euler_vu0_us(&p->minHand->matrix, &p->minHand->rotation);
    moby_update_bounds_us(p->minHand);
    hh = (f32)p->hour;
    if (hh > 12.0f) {
        hh -= 12.0f;
    }
    hh *= 30.0f;
    hh += (f32)p->min * 0.5f;
    p->hourHand->rotation.f[0] = angle_add_us(0.0f, hh * DEG_TO_RAD(1.0f));
    mat3_from_euler_vu0_us(&p->hourHand->matrix, &p->hourHand->rotation);
    moby_update_bounds_us(p->hourHand);
    if (m->counter < 0xFFFF) {
        m->counter++;
    }
    if (timer_tick_us(&p->timer) && p->chimes != 0 && !sound_slot_active_for_moby(m, p->sound)) {
        p->sound = -1;
        level_l01_sound_play(0x11, 0x21, m, 0);
        p->timer = 120;
        p->chimes--;
    }
}
/* localdecomp:end func_L16_0035B6C0 */
