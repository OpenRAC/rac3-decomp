#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
extern void moby_set_state(void *, s32, s32);
s32 moby_play_sound(s32, s32, void *);
void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L32_003B7AB0 */
typedef struct {
    f32 f0;
    u8 pad4[0x3C];
    u8 f40[7];
    u8 f47;
    u8 pad48[0x2C];
    s32 f74;
} VidcomicSpawnerPvars;

typedef struct {
    u8 pad0[0x2C];
    f32 f2C;
} VidcomicSpawnerHit;

extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern s32 vidcomic_point_in_view(void *, f32);
extern void bomb_target_note(void *);
extern VidcomicSpawnerHit *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);

/* Per-frame upkeep of the enemy spawner: color flash and hit cooldown timers, registers it in
   the list of mobys in view, and applies queued damage, switching to state 0x42 when health runs
   out. */
void vidcomic_enemy_spawner_upkeep(u8 *moby) {
    VidcomicSpawnerPvars *pvars = *(VidcomicSpawnerPvars **)(moby + 0x68);
    VidcomicSpawnerHit *hit;

    timer_tick(&pvars->f74);
    moby_colour_pulse_update(moby, pvars->f40);
    if (vidcomic_point_in_view(moby + 0x10, 1.0f) && moby[0x20] != 0x42) {
        bomb_target_note(moby);
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby[0xA8] = 0xFF;
        if (hit->f2C > 0.0f && moby[0x20] != 0x42 && pvars->f74 == 0) {
            pvars->f47 = 0xFF;
            moby_hit_flash_start_front(moby, pvars->f40);
            pvars->f0 -= hit->f2C;
            pvars->f74 = 12;
            if (pvars->f0 <= 0.0f) {
                moby_play_sound(2, 0, moby);
                moby_set_state(moby, 0x42, -1);
            } else {
                moby_play_sound(1, 0, moby);
            }
        }
    }
}
/* localdecomp:end func_L32_003B7AB0 */
