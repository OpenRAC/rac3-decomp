#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003BB410 (src/levels/07_annihilation_nation/L07_003BB410.c) */
/* localdecomp:start func_L07_003B9B20 */
typedef struct ArenaAnnouncerVars {
    u8 pad[0x94];
    f32 last;
    f32 ratio;
    u8 p9c[4];
    s16 state;
    u16 fA2;
    u16 flags;
    s16 timerA6;
    s16 timerA8;
    s16 timerAA;
    s16 count;
} ArenaAnnouncerVars;
typedef struct ArenaAnnouncerHero {
    u8 pad[0x84];
    f32 time;
    u8 p88[0x2850 - 0x88];
    s32 value;
} ArenaAnnouncerHero;
extern ArenaAnnouncerHero hero_us;
extern f32 func_0037E250(f32, f32);
extern void arena_announcer_random_line_us(s32);
extern void arena_announcer_one_off_line_us(void *);
extern void arena_announcer_damage_line_us(void *);
extern s32 arena_announcer_area_reaction(s16);
extern s32 sound_stream_queue_idle_frames(void);
extern void func_003883C8(void *);

void arena_l07_announcer_update_us(void *arg) {
    ArenaAnnouncerVars *p = *(ArenaAnnouncerVars **)((u8 *)arg + 0x68);
    f32 ratio;

    ratio = (hero_us.time - 220.0f) / 280.0f;
    if (p->ratio < ratio) {
        p->ratio = ratio;
    }
    if ((f32)hero_us.value != p->last) {
        if ((f32)hero_us.value < p->last) {
            if ((((u8)p->flags ^ 1) & 1) && p->ratio > 0.48214287f) {
                sound_stream_queue_add(0x5F, (s32)arg, 0, 0x78);
                p->flags |= 1;
            } else if (p->timerA6 == 0) {
                arena_announcer_damage_line_us(arg);
            }
            p->timerA6 = 2400;
        }
        p->last = hero_us.value;
    }
    if (p->count >= 5) {
        if (p->timerAA == 0) {
            sound_stream_queue_add(func_0037E208(0x4A, 0x4E) & 0xFF, (s32)arg, 0, 0x78);
            p->timerAA = 2400;
        }
        p->count = 0;
    }
    switch (arena_announcer_area_reaction(p->state)) {
    case 0:
        sound_stream_queue_add(0x5D, (s32)arg, 0, 0x78);
        break;
    case 1:
        if (func_0037E250(0.0f, 1.0f) < 0.9f) {
            arena_announcer_random_line_us((s32)arg);
        }
        break;
    case 2: {
        f32 r = func_0037E250(0.0f, 1.0f);
        if (r < 0.5f) {
            sound_stream_queue_add(0x60, (s32)arg, 0, 0x78);
        } else if (r < 0.9f) {
            arena_announcer_random_line_us((s32)arg);
        }
        break;
    }
    case 3: {
        f32 r = func_0037E250(0.0f, 1.0f);
        if (r < 0.5f) {
            sound_stream_queue_add(func_0037E208(0x6F, 0x72) & 0xFF, (s32)arg, 0, 0x78);
        } else if (r < 0.9f) {
            arena_announcer_random_line_us((s32)arg);
        }
        break;
    }
    case 4: {
        f32 r = func_0037E250(0.0f, 1.0f);
        if (r < 0.25f) {
            sound_stream_queue_add(0x5E, (s32)arg, 0, 0x78);
        } else if (r < 0.9f) {
            arena_announcer_random_line_us((s32)arg);
        }
        break;
    }
    case 7:
        arena_announcer_random_line_us((s32)arg);
        break;
    case 10:
        if (!(p->flags & 8)) {
            sound_stream_queue_add(0x61, (s32)arg, 0, 0x78);
            p->flags |= 8;
        }
        break;
    }
    if (p->timerA8 == 0 && sound_stream_queue_idle_frames() >= 180) {
        arena_announcer_one_off_line_us(arg);
        p->timerA8 = func_0037E1D8(60) + 120;
    }
    func_003883C8(&p->timerA6);
    func_003883C8(&p->timerAA);
    func_003883C8(&p->timerA8);
}
/* localdecomp:end func_L07_003B9B20 */
