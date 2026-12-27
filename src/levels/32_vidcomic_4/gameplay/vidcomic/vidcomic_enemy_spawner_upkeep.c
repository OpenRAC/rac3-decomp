#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
extern void moby_set_state(void *, s32, s32);
s32 moby_play_sound(s32, s32, void *);
void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L32_003B7AB0 */

typedef struct {
    u8 pad0[0x2C];
    f32 unk_2C;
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
void vidcomic_enemy_spawner_upkeep(struct Moby *moby) {
    struct VidcomicEnemySpawnerVars *pvars = moby->pvar;
    VidcomicSpawnerHit *hit;

    timer_tick(&pvars->timer);
    moby_colour_pulse_update(moby, &pvars->unk_04[60]);
    if (vidcomic_point_in_view(&moby->position, 1.0f) && moby->state != 0x42) {
        bomb_target_note(moby);
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby->hit = 0xFF;
        if (hit->unk_2C > 0.0f && moby->state != 0x42 && pvars->timer == 0) {
            pvars->unk_47 = 0xFF;
            moby_hit_flash_start_front(moby, &pvars->unk_04[60]);
            pvars->unk_00 -= hit->unk_2C;
            pvars->timer = 12;
            if (pvars->unk_00 <= 0.0f) {
                moby_play_sound(2, 0, moby);
                moby_set_state(moby, 0x42, -1);
            } else {
                moby_play_sound(1, 0, moby);
            }
        }
    }
}
/* localdecomp:end func_L32_003B7AB0 */
