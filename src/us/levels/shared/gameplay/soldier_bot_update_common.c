#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "pvars/soldier_bot.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `soldier_bot_update_common` in
 * src/levels/shared/gameplay/soldier_bot_face_point.c: `moby_anim_blend_us` gets 3 instead of 2.
 */
/* localdecomp:start func_L05_00358760 */


extern s32 level_current_us;
extern s32 soldier_bot_is_flying(u8 *a0);
extern s32 soldier_bot_init_us(u8 *);
extern void soldier_bot_destroy(u8 *, s32);
extern void soldier_bot_alert_group(u8 *);
extern void soldier_bot_release_fire_turn(u8 *);
extern void moby_remove_us(u8 *);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void get_moby_color_us(void *, s32 *, s32 *, s32 *);
extern void moby_set_colour(void *, s32, s32, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Common part of the Soldier Bot update: first-frame setup, death, hit reactions, group alerting,
   infection, team listing and target search. Returns 1 when the caller should do nothing more
   this frame. */
s32 soldier_bot_update_common_us(u8 *a0) {
    struct Moby *m = (struct Moby *)a0;
    struct SoldierBotVars *c = m->pvar;
    s32 v[3];
    s32 r;
    s32 s5;
    u8 save;
    f32 f;

    if (m->state == 0 && soldier_bot_init_us(a0) != 0) {
        return 1;
    }
    if (level_current_us == 0xE) {
        m->lod_dist = 0;
        if (c->torso != 0) {
            c->torso->lod_dist = 0;
        }
    }
    if (c->damage.sucked_in != 0 || c->damage.swallowed != 0 || c->damage.life_state == 2) {
        soldier_bot_destroy(a0, 0);
        moby_remove_us(a0);
        return 1;
    }
    s5 = soldier_bot_is_flying(a0);
    f = c->damage.health;
    save = m->prev_state;
    r = enemy_take_hit_us(m, (u8 *)&c->reaction, 0, 0, c->delayed);
    if (f != c->damage.health) {
        soldier_bot_alert_group(a0);
    }
    if (r != 0) {
        if (r != 1) {
            if (m->prev_state == 2 || m->prev_state == 0x10 || m->prev_state == 0x11 || m->prev_state == 0x12) {
                m->prev_state = save;
            }
            if (m->prev_state == 0xE) {
                m->prev_state = 0xF;
            } else if (m->prev_state == 0xC) {
                m->prev_state = 0xB;
            }
            if (m->cur_seq < 0x12) {
                moby_anim_blend_us(c->torso, m->cur_seq, 0, 3);
            }
            if (s5 != 0 || c->flying != 0) {
                moby_anim_blend_us(m, 0x13, 0, 0);
            }
        }
    }
    m->hit = 0xFF;
    if (c->torso != 0) {
        get_moby_color_us(m, &v[0], &v[1], &v[2]);
        moby_set_colour(c->torso, v[0], v[1], v[2]);
    }
    enemy_infection_update_us(m, &c->damage.health, 0);
    if (c->damage.infected != 0) {
        soldier_bot_release_fire_turn(a0);
        if ((*(unsigned long *)&m->update_dist & 0x104100000000UL) != 0x4100000000UL || m->collision != 0) {
            if (c->damage.health > 0.0f) {
                enemy_roster_add(m, 5);
            }
        }
        if (m->behavior == 0) {
            enemy_find_target(m, c->zone, c->zone_distance, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
            return 0;
        } else {
            enemy_find_target(m, c->alert_zone, c->alert_zone_distance, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
        return 0;
    }
    if ((*(unsigned long *)&m->update_dist & 0x104100000000UL) != 0x4100000000UL || m->collision != 0) {
        if (c->damage.health > 0.0f) {
            enemy_roster_add(m, 3);
        }
    }
    if (c->alerted != 0) {
        enemy_find_target(m, -1, 255.0f, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    } else if (m->behavior == 0) {
        enemy_find_target(m, c->zone, c->zone_distance, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    } else {
        enemy_find_target(m, c->alert_zone, c->alert_zone_distance, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L05_00358760 */
