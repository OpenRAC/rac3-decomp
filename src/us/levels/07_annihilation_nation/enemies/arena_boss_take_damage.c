#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"

/* localdecomp:start func_L07_003B6690 */

typedef struct {
    u8 pad_00[0x144];
    u8 *unk_144;
    s32 unk_148;
} ArenaBossHelperMoby;

extern u8 *D_L07_001DF41C_003B6690;
__asm__(".extern D_L07_001DF41C_003B6690, 16");
extern ArenaBossHelperMoby D_L07_001E1EC0_003B6690;
__asm__(".extern D_L07_001E1EC0_003B6690, 16");

extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage_us(void *, void *);
extern void item_damage_tally_add(void *, s32, f32);
extern void func_003BF4F8(void *, void *);
extern void moby_colour_pulse_update_us(void *, void *);
extern void moby_set_colour_packed(void *, s32);
extern void func_L07_003A5CA8_003B6690(s32, s32, s32);
extern void arena_boss_set_state_us(void *, s32);
extern void sound_stream_queue_add(s32, void *, s32, s32);
extern void enemy_group_kill(void *);
extern void hud_l01_gauge_show(s32, s32, s32, f32);
extern void enemy_roster_add(void *, s32);
extern s32 arena_controller_target_zone(s32);
extern void enemy_find_target(f32, f32, f32, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void arena_boss_drive_joints_us(void *);
extern s32 moby_is_triggered(void *);
extern s32 rand_below_us(s32);
extern void moby_set_triggered(void *, s32);
extern s32 timer_tick_short_us(void *);
extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

/* Per-frame update of an enemy with health at f30: applies damage taken, advances health-phase
 * thresholds (65% and 30%) with sounds and flags, handles death, boss-bar and shield effects, and
 * starts the contact-damage check near the hero. */
void arena_boss_take_damage_us(struct Moby *obj) {
    struct ArenaBossVars *s = obj->pvar;
    struct MobyHit *t;
    u8 *hit;
    f32 f20;
    s32 pool;

    if (obj->state == 1) {
        return;
    }
    t = damage_queue_get(obj, -1, 0);
    f20 = moby_hit_damage_us(obj, t);
    obj->hit = 0xFF;
    if ((obj->mode_flags & 0x4000) != 0 && 0.0f < f20) {
        if (t != 0 && t->attacker != 0 && t->attacker->oclass == 0x1A1C) {
            f20 = 1.0f;
        }
        s->damage.health = s->damage.health - f20;
        item_damage_tally_add(obj, s->damage.weapon, f20);
        s->pulse.to[0] = 0xFF;
        func_003BF4F8(obj, &s->pulse);
        if ((f32)s->damage.max_health * 0.1f <= f20) {
            hit = D_L07_001DF41C_003B6690 + (s->moby_index << 8);
            if (hit[0xBC] == 0) {
                hit[0xBC] = 2;
            }
        }
    }
    moby_colour_pulse_update_us(obj, &s->pulse);
    if (s->pulse.timer == 0) {
        moby_set_colour_packed(obj, s->colour);
    }
    if (s->unk_296 == 0) {
        if (s->damage.health < (f32)s->damage.max_health * 0.65f) {
            func_L07_003A5CA8_003B6690(s->effect_moby, 0, 0xA);
            arena_boss_set_state_us(obj, 0xD);
            s->unk_296 = 1;
            s->damage.health = (f32)s->damage.max_health * 0.65f;
            D_L07_001DF41C_003B6690[(s->moby_index << 8) + 0xBC] = 3;
        }
    } else if (s->unk_296 == 1) {
        if (s->damage.health < (f32)s->damage.max_health * 0.3f) {
            func_L07_003A5CA8_003B6690(s->effect_moby, 0, 0xA);
            s->unk_296 = 2;
            s->damage.health = (f32)s->damage.max_health * 0.3f;
            D_L07_001DF41C_003B6690[(s->moby_index << 8) + 0xBC] = 4;
            sound_stream_queue_add(0xA, obj, 0, 0x78);
        }
    }
    if (s->damage.health <= 0.0f) {
        s->unk_299 = 0;
        func_L07_003A5CA8_003B6690(s->effect_moby, 0, 0xA);
        arena_boss_set_state_us(obj, 0x11);
        return;
    }
    if (s->damage.swallowed != 0) {
        enemy_group_kill(obj);
        s->damage.swallowed = 0;
        return;
    }
    if (s->damage.sucked_in != 0) {
        enemy_group_kill(obj);
        s->damage.sucked_in = 0;
        return;
    }
    if (s->unk_299 != 0) {
        if (D_L07_001E1EC0_003B6690.unk_144 != obj && D_L07_001E1EC0_003B6690.unk_144 == 0) {
            D_L07_001E1EC0_003B6690.unk_144 = obj;
            D_L07_001E1EC0_003B6690.unk_148 = 0;
        }
    } else {
        if (D_L07_001E1EC0_003B6690.unk_144 == obj) {
            D_L07_001E1EC0_003B6690.unk_144 = 0;
        }
    }
    hud_l01_gauge_show(3, 2, D_L07_001E1EC0_003B6690.unk_144 != obj, s->damage.health / (f32)s->damage.max_health);
    enemy_roster_add(obj, 3);
    pool = arena_controller_target_zone((s32)s->target);
    enemy_find_target(0.0f, 0.0f, 1.0f, obj, pool, 0, 0, 0, 0, 1, 0, 0, 0);
    arena_boss_drive_joints_us(obj);
    if (moby_is_triggered(obj) != 0) {
        if (s->unk_29E == 0) {
            hit = D_L07_001DF41C_003B6690 + (s->moby_index << 8);
            if (hit[0xBC] == 0) {
                hit[0xBC] = 1;
            }
            if (rand_below_us(2) != 0) {
                sound_stream_queue_add(0, obj, 0, 0x78);
            } else {
                sound_stream_queue_add(1, obj, 0, 0x78);
            }
            s->unk_29E = 0x4B0;
        }
        moby_set_triggered(obj, 0);
    }
    timer_tick_short_us(&s->timer_29C);
    joint_layer_scale_by_flag(obj, 4, s->node, 2.5f);
    if (vec_distance_squared(&D_L07_001E1EC0_003B6690, &obj->position) < 5625.0f) {
        moby_ground_probe(obj);
        obj->shadow_range = 0x46;
    }
}
/* localdecomp:end func_L07_003B6690 */
