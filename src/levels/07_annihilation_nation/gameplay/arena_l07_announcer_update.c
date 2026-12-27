#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L07_003BB410 */
extern struct Hero hero;
extern f32 rand_range(f32, f32);
extern void arena_announcer_random_line(s32);
extern void arena_announcer_one_off_line(void *);
extern void arena_announcer_damage_line(void *);
extern s32 arena_announcer_area_reaction(s16);
extern s32 sound_stream_queue_idle_frames(void);
extern void timer_tick_short(void *);

/* Picks announcer lines for the controller: on losing health, after five counted enemies, on
   reaching a new area and periodically; cooldown timers keep them apart. */
void arena_l07_announcer_update(struct Moby *moby) {
    struct ArenaAnnouncerVars *vars = moby->pvar;
    f32 progress;

    progress = (hero.pos.y - 220.0f) / 280.0f;
    if (vars->furthest_progress < progress) {
        vars->furthest_progress = progress;
    }
    if ((f32)hero.health != vars->last_health) {
        if ((f32)hero.health < vars->last_health) {
            if ((((u8)vars->flags ^ 1) & 1) && vars->furthest_progress > 0.48214287f) {
                sound_stream_queue_add(0x5F, moby, 0, 0x64);
                vars->flags |= 1;
            } else if (vars->timer_a6 == 0) {
                arena_announcer_damage_line(moby);
            }
            vars->timer_a6 = 2000;
        }
        vars->last_health = hero.health;
    }
    if (vars->count >= 5) {
        if (vars->timer_aa == 0) {
            sound_stream_queue_add(rand_int(0x4A, 0x4E) & 0xFF, moby, 0, 0x64);
            vars->timer_aa = 2000;
        }
        vars->count = 0;
    }
    switch (arena_announcer_area_reaction(vars->new_areas)) {
    case 0:
        sound_stream_queue_add(0x5D, moby, 0, 0x64);
        break;
    case 1:
        if (rand_range(0.0f, 1.0f) < 0.9f) {
            arena_announcer_random_line((s32)moby);
        }
        break;
    case 2: {
        f32 r = rand_range(0.0f, 1.0f);
        if (r < 0.5f) {
            sound_stream_queue_add(0x60, moby, 0, 0x64);
        } else if (r < 0.9f) {
            arena_announcer_random_line((s32)moby);
        }
        break;
    }
    case 3: {
        f32 r = rand_range(0.0f, 1.0f);
        if (r < 0.5f) {
            sound_stream_queue_add(rand_int(0x6F, 0x72) & 0xFF, moby, 0, 0x64);
        } else if (r < 0.9f) {
            arena_announcer_random_line((s32)moby);
        }
        break;
    }
    case 4: {
        f32 r = rand_range(0.0f, 1.0f);
        if (r < 0.25f) {
            sound_stream_queue_add(0x5E, moby, 0, 0x64);
        } else if (r < 0.9f) {
            arena_announcer_random_line((s32)moby);
        }
        break;
    }
    case 7:
        arena_announcer_random_line((s32)moby);
        break;
    case 10:
        if (!(vars->flags & 8)) {
            sound_stream_queue_add(0x61, moby, 0, 0x64);
            vars->flags |= 8;
        }
        break;
    }
    if (vars->timer_a8 == 0 && sound_stream_queue_idle_frames() >= 150) {
        arena_announcer_one_off_line(moby);
        vars->timer_a8 = rand_below(50) + 100;
    }
    timer_tick_short(&vars->timer_a6);
    timer_tick_short(&vars->timer_aa);
    timer_tick_short(&vars->timer_a8);
}
/* localdecomp:end func_L07_003BB410 */
