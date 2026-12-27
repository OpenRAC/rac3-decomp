#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L07_003B18A0 */
extern u8 zero_vector_l07_us[] __attribute__((section(".sdata")));
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern s32 rand_below_us(s32);
extern s32 sound_stream_queue_add(u8, s32, u8, s16);
extern s32 timer_tick_short_us(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage_us(void *, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void item_damage_tally_add(void *, s32, f32);
extern void func_003BF4F8(void *, void *);
extern void moby_colour_pulse_update_us(void *, void *);
extern void moby_set_colour_packed(void *, s32);
extern void skill_point_award(s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32);
extern void sound_stream_queue_clear(void);
extern void enemy_group_kill(void *);
extern s32 arena_controller_target_zone(s32);
extern void wheeled_boss_exhaust_us(struct Moby *);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern void wheeled_boss_update_pose_us(struct Moby *);

/* Handles damage and per-frame upkeep for the wheeled boss: subtracts health (with an occasional
   voice line on a big hit), blows it up at zero, and otherwise updates the target, exhaust,
   health gauge, pose and timers. */
void wheeled_boss_update_common_us(struct Moby *m) {
    struct WheeledBossVars *p = m->pvar;
    WheeledBossDamageData saved;
    f32 amount, previous;
    s32 hit;

    if (m->state == 1) return;
    hit = damage_queue_get(m, -1, 0);
    amount = moby_hit_damage_us(m, hit);
    m->hit = 255;
    if ((m->mode_flags & 0x4000) && amount > 0.0f) {
        moby_play_sound_us(7, 0, m);
        previous = p->damage.health;
        p->damage.health = previous - amount;
        item_damage_tally_add(m, p->damage.weapon, amount);
        p->pulse.to[0] = 255;
        if (p->damage.weapon != 9 && p->damage.weapon != 25) p->unk_676 = 0;
        func_003BF4F8(m, &p->pulse);
        if (p->damage.health < previous - (f32)p->damage.max_health * 0.1f && p->timer_670 == 0) {
            sound_stream_queue_add(20, (s32)m, 0, 120);
            p->timer_670 = rand_below_us(150) + 300;
        }
    }
    moby_colour_pulse_update_us(m, &p->pulse);
    if (p->pulse.timer == 0) moby_set_colour_packed(m, p->colour);
    if (p->damage.health <= 0.0f) {
        if (p->unk_676) skill_point_award(8);
        saved = *(WheeledBossDamageData *)&p->pulse;
        moby_set_colour(m, saved.b[4], saved.b[5], saved.b[6]);
        crate_debris_spawn_us(m, 0x3FFF, zero_vector_l07_us, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                          255, 180, 0, 0, 35, 0, 3);
        sound_stream_queue_clear();
        sound_stream_queue_add(81, (s32)m, 0, 120);
        enemy_group_kill(m);
    } else if (p->damage.swallowed) {
        enemy_group_kill(m);
        p->damage.swallowed = 0;
    } else if (p->damage.sucked_in) {
        enemy_group_kill(m);
        p->damage.sucked_in = 0;
    } else {
        enemy_roster_add(m, 3);
        hit = arena_controller_target_zone(p->controller);
        ((s32 (*)(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32))enemy_find_target)(
            m, 0.0f, 0.0f, 1.0f, hit, 0, 0, 0, 0, 1, 0, 0, 0);
        wheeled_boss_exhaust_us(m);
        hud_l01_health_gauge_show(6, 0, p->damage.health / (f32)p->damage.max_health);
        wheeled_boss_update_pose_us(m);
        timer_tick_short_us(&p->timer_66C);
        timer_tick_short_us(&p->timer_66E);
        timer_tick_short_us(&p->timer_670);
    }
}
/* localdecomp:end func_L07_003B18A0 */
