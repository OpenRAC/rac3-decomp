#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B9B20 */
typedef struct ArenaAnnouncerVarsLocal {
    u8 pad[0x94];
    f32 last;
    f32 ratio;
    u8 p9c[4];
    s16 state;
    u16 unk_A2;
    u16 flags;
    s16 timerA6;
    s16 timerA8;
    s16 timerAA;
    s16 count;
} ArenaAnnouncerVars;
extern struct Hero hero_us;
extern f32 rand_range_us(f32, f32);
extern void arena_announcer_random_line_us(s32);
extern void arena_announcer_one_off_line_us(void *);
extern void arena_announcer_damage_line_us(void *);
extern s32 arena_announcer_area_reaction(s16);
extern s32 sound_stream_queue_idle_frames(void);
extern void timer_tick_short_us(void *);

/* Picks announcer lines for the controller: on losing health, after five counted enemies, on
   reaching a new area and periodically; cooldown timers keep them apart. */
void arena_l07_announcer_update_us(struct Moby *arg) {
    struct ArenaAnnouncerVars *p = arg->pvar;
    f32 ratio;

    ratio = (hero_us.pos.y - 220.0f) / 280.0f;
    if (p->furthest_progress < ratio) {
        p->furthest_progress = ratio;
    }
    if ((f32)hero_us.health != p->last_health) {
        if ((f32)hero_us.health < p->last_health) {
            if ((((u8)p->flags ^ 1) & 1) && p->furthest_progress > 0.48214287f) {
                sound_stream_queue_add(0x5F, arg, 0, 0x78);
                p->flags |= 1;
            } else if (p->timer_a6 == 0) {
                arena_announcer_damage_line_us(arg);
            }
            p->timer_a6 = 2400;
        }
        p->last_health = hero_us.health;
    }
    if (p->count >= 5) {
        if (p->timer_aa == 0) {
            sound_stream_queue_add(rand_int_us(0x4A, 0x4E) & 0xFF, arg, 0, 0x78);
            p->timer_aa = 2400;
        }
        p->count = 0;
    }
    switch (arena_announcer_area_reaction(p->new_areas)) {
    case 0:
        sound_stream_queue_add(0x5D, arg, 0, 0x78);
        break;
    case 1:
        if (rand_range_us(0.0f, 1.0f) < 0.9f) {
            arena_announcer_random_line_us((s32)arg);
        }
        break;
    case 2: {
        f32 r = rand_range_us(0.0f, 1.0f);
        if (r < 0.5f) {
            sound_stream_queue_add(0x60, arg, 0, 0x78);
        } else if (r < 0.9f) {
            arena_announcer_random_line_us((s32)arg);
        }
        break;
    }
    case 3: {
        f32 r = rand_range_us(0.0f, 1.0f);
        if (r < 0.5f) {
            sound_stream_queue_add(rand_int_us(0x6F, 0x72) & 0xFF, (s32)arg, 0, 0x78);
        } else if (r < 0.9f) {
            arena_announcer_random_line_us((s32)arg);
        }
        break;
    }
    case 4: {
        f32 r = rand_range_us(0.0f, 1.0f);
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
    if (p->timer_a8 == 0 && sound_stream_queue_idle_frames() >= 180) {
        arena_announcer_one_off_line_us(arg);
        p->timer_a8 = rand_below_us(60) + 120;
    }
    timer_tick_short_us(&p->timer_a6);
    timer_tick_short_us(&p->timer_aa);
    timer_tick_short_us(&p->timer_a8);
}
/* localdecomp:end func_L07_003B9B20 */
