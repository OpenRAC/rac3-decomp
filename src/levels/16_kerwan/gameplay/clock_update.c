#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "names/variants/levels/16_kerwan/gameplay/clock_update.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L16_0035C1C0 */

typedef struct ClockVars {
    s32 hour;
    s32 sec;
    s32 min;
    s32 chime_timer;
    ClockMoby *minute_hand;
    ClockMoby *hour_hand;
    s32 sound_slot;
    s32 pad1C;
    s32 chimes_left;
    s32 three_oclock_moby;
    s32 even_hour_moby;
} ClockVars;


extern u8 *moby_array;
extern void boot_sce_cd_read_clock(void *);
extern void sce_scf_get_local_time_from_rtc(void *);
extern ClockMoby *moby_spawn(s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 fast_fmod(f32, f32);
extern f32 angle_add(f32, f32);
extern void moby_update_bounds(void *);
extern s32 timer_tick(void *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern void moby_sounds_stop(void *, s32);

/* Update of a clock: reads the console's time once, then ticks every 50 frames, turns the three
   hands, shows or hides a moby on even hours, sets a flag at three and chimes the hour. */
void clock_update(ClockMoby *moby) {
    ClockVars *pvars = moby->pvars;
    u8 time_bcd[8];
    ClockMoby *clock_face_part;
    f32 hour12;
    s32 hour24;
    s32 sec;
    s32 min;
    s32 hour;
    s32 k;
    f32 hour_angle;

    if (moby->state == 0) {
        moby->counter = 0;
        moby->state = 1;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x320;
        pvars->chime_timer = 0;
        pvars->chimes_left = 0;
        boot_sce_cd_read_clock(time_bcd);
        sce_scf_get_local_time_from_rtc(time_bcd);
        pvars->minute_hand = moby_spawn(0xE9F, 0x80);
        if (pvars->minute_hand != 0) {
            pvars->minute_hand->update_dist = 0xFF;
            pvars->minute_hand->draw_dist = 0x320;
            pvars->minute_hand->in_view = 1;
            pvars->minute_hand->state = 0;
            pvars->minute_hand->light = moby->light;
            pvars->minute_hand->position = moby->position;
            pvars->minute_hand->rotation.q = moby->rotation.q;
            mat3_from_euler_vu0(&pvars->minute_hand->matrix, &pvars->minute_hand->rotation);
        }
        pvars->hour_hand = moby_spawn(0xEA0, 0x80);
        if (pvars->hour_hand != 0) {
            pvars->hour_hand->update_dist = 0xFF;
            pvars->hour_hand->draw_dist = 0x320;
            pvars->hour_hand->in_view = 1;
            pvars->hour_hand->state = 0;
            pvars->hour_hand->light = moby->light;
            pvars->hour_hand->position = moby->position;
            pvars->hour_hand->rotation.q = moby->rotation.q;
            mat3_from_euler_vu0(&pvars->hour_hand->matrix, &pvars->hour_hand->rotation);
        }
        clock_face_part = moby_spawn(0xEA1, 0x80);
        if (clock_face_part != 0) {
            clock_face_part->update_dist = 0xFF;
            clock_face_part->draw_dist = 0x320;
            clock_face_part->in_view = 1;
            clock_face_part->state = 0;
            clock_face_part->light = moby->light;
            clock_face_part->position = moby->position;
            clock_face_part->rotation.q = moby->rotation.q;
            mat3_from_euler_vu0(&clock_face_part->matrix, &pvars->hour_hand->rotation);
        }
        pvars->hour = time_bcd[3];
        pvars->min = time_bcd[2];
        pvars->sec = time_bcd[1];
        sec = pvars->sec / 16 * 10 + (s32)fast_fmod((f32)pvars->sec, 16.0f);
        min = pvars->min / 16 * 10 + (s32)fast_fmod((f32)pvars->min, 16.0f);
        hour = pvars->hour / 16 * 10 + (s32)fast_fmod((f32)pvars->hour, 16.0f);
        pvars->min = min;
        pvars->sec = sec;
        pvars->hour = hour;
    }

    if (moby->state == 1 && moby->counter == 50) {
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
                u8 *b = moby_array + (pvars->even_hour_moby << 8);
                ClockMoby *e = (ClockMoby *)b;
                e->mode_flags &= 0xFFBE;
                e->mode_flags |= e->pclass->unk_44 & 0x1000;
                e->collision = e->pclass->collision;
                e->mode_flags &= ~2;
            }
        } else {
            if (pvars->even_hour_moby != -1) {
                ClockMoby *e = (ClockMoby *)(moby_array + (pvars->even_hour_moby << 8));
                e->collision = 0;
                e->mode_flags = (e->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(e, 1);
                e->mode_flags |= 2;
            }
        }
        if (hour24 == 3) {
            if (pvars->three_oclock_moby != -1) {
                ClockThreeOclockVars *q = ((ClockMoby *)(moby_array + (pvars->three_oclock_moby << 8)))->pvars;
                if (q->unk_38 == 0) {
                    q->unk_38 = 1;
                }
            }
        } else {
            if (pvars->three_oclock_moby != -1) {
                ClockThreeOclockVars *q = ((ClockMoby *)(moby_array + (pvars->three_oclock_moby << 8)))->pvars;
                if (q->unk_38 != 0) {
                    q->unk_38 = 0;
                }
            }
        }
        if (pvars->sec == 0 && pvars->min == 0) {
            pvars->sound_slot = level_l01_sound_play(0x10, 0x21, moby, 0);
            pvars->chimes_left = (s32)hour12;
            pvars->chime_timer = 8;
        }
        moby->counter = 0;
    }

    moby->rotation.f[0] = angle_add(0.0f, (f32)(pvars->sec * 6) * 0.017453292f);
    mat3_from_euler_vu0(&moby->matrix, &moby->rotation);
    pvars->minute_hand->rotation.f[0] = angle_add(0.0f, ((f32)pvars->min * 6.0f + (f32)pvars->sec * 0.1f) * 0.017453292f);
    mat3_from_euler_vu0(&pvars->minute_hand->matrix, &pvars->minute_hand->rotation);
    moby_update_bounds(pvars->minute_hand);
    hour_angle = (f32)pvars->hour;
    if (hour_angle > 12.0f) {
        hour_angle -= 12.0f;
    }
    hour_angle *= 30.0f;
    hour_angle += (f32)pvars->min * 0.5f;
    pvars->hour_hand->rotation.f[0] = angle_add(0.0f, hour_angle * 0.017453292f);
    mat3_from_euler_vu0(&pvars->hour_hand->matrix, &pvars->hour_hand->rotation);
    moby_update_bounds(pvars->hour_hand);
    if (moby->counter < 0xFFFF) {
        moby->counter++;
    }
    if (timer_tick(&pvars->chime_timer) && pvars->chimes_left != 0 && !sound_slot_active_for_moby(moby, pvars->sound_slot)) {
        pvars->sound_slot = -1;
        level_l01_sound_play(0x11, 0x21, moby, 0);
        pvars->chime_timer = 100;
        pvars->chimes_left--;
    }
}
/* localdecomp:end func_L16_0035C1C0 */
