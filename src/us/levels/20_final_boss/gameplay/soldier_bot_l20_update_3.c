#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/final_boss_records.h"
#include "pvars/soldier_bot.h"

/* localdecomp:start func_L20_003FBCF8 */
extern s32 soldier_bot_l20_init_us(void *);
extern void soldier_bot_l20_remove(void *, s32);
extern void moby_remove_us(void *);
extern void moby_point_position_us(void *, s32, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern s32 soldier_bot_l20_in_thruster_anim(void *);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void soldier_bot_l20_alert_group(void *);
extern void get_moby_color_us(void *, s32 *, s32 *, s32 *);
extern void moby_set_colour(void *, s32, s32, s32);
extern void moby_bangles_break_by_health_us(void *, void *, void *);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Per-frame update of an enemy with an attached child moby: handles death and removal, copies the
 * child's position and matrix, runs damage and animation blending, and sets up the lit effect each
 * frame. Returns 1 when it is finished or dead, else 0. */
s32 soldier_bot_l20_update_common_us(struct Moby *obj) {
    struct SoldierBotVars *p = obj->pvar;
    u8 saved;
    s32 t;
    s32 x;
    s32 y;
    s32 z;

    if (obj->state == 0) {
        if (soldier_bot_l20_init_us(obj) != 0) {
            return 1;
        }
    }
    if (p->damage.swallowed != 0) {
        soldier_bot_l20_remove(obj, 0);
        moby_remove_us(obj);
        return 1;
    }
    if (p->torso != 0) {
        moby_point_position_us(obj, 0, &p->torso->position);
        if ((*(unsigned long *)&obj->update_dist & 0x104100000000L) != 0x4100000000L || obj->collision != 0) {
            ((struct SoldierBotL20UpdateCommonRecord *)p->torso)->unk_F0 = 0;
            ((struct SoldierBotL20UpdateCommonRecord *)p->torso)->unk_F4 = 0;
            mat3_from_euler_vu0_us(p->torso->matrix, &p->torso->rotation);
            matrix_multiply_us(p->torso->matrix, obj->matrix, p->torso->matrix);
        }
    }
    if (p->damage.life_state == 2) {
        soldier_bot_l20_remove(obj, 0);
        return 1;
    }
    t = soldier_bot_l20_in_thruster_anim(obj);
    saved = obj->prev_state;
    if (enemy_take_hit_us(obj, &*(u8 *)&p->reaction.pulse.timer, 0, 0, p->delayed) != 0) {
        if (obj->prev_state == 2 || obj->prev_state == 0x10 || obj->prev_state == 0x11 || obj->prev_state == 0x12) {
            obj->prev_state = saved;
        }
        moby_anim_blend_us(obj, obj->cur_seq, 0, 3);
        moby_anim_blend_us(p->torso, (((u8 *)p->torso))[0x43], 0, 3);
        if (t != 0) {
            moby_anim_blend_us(obj, obj->cur_seq, 0, 0);
        }
        soldier_bot_l20_alert_group(obj);
    }
    obj->hit = 0xFF;
    if (p->torso != 0) {
        get_moby_color_us(obj, &x, &y, &z);
        moby_set_colour(p->torso, x, y, z);
        moby_bangles_break_by_health_us(p->torso, ((struct SoldierBotL20UpdateCommonRecord *)p->torso)->unk_68 + 0x30, &p->damage.health);
    }
    enemy_infection_update_us(obj, &p->damage.health, 0);
    if (p->damage.infected != 0) {
        p->legs_and_torso = 0;
        p->move_mode = 1;
        p->fires_on_the_move = 1;
        p->unk_398 = 0;
        if ((*(unsigned long *)&obj->update_dist & 0x104100000000L) != 0x4100000000L || obj->collision != 0) {
            if (0.0f < p->damage.health) {
                enemy_roster_add(obj, 5);
            }
        }
        if (obj->behavior == 0) {
            enemy_find_target(obj, p->zone, p->zone_distance, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(obj, p->alert_zone, p->alert_zone_distance, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        if ((*(unsigned long *)&obj->update_dist & 0x104100000000L) != 0x4100000000L || obj->collision != 0) {
            if (0.0f < p->damage.health) {
                enemy_roster_add(obj, 3);
            }
        }
        if (obj->behavior == 0) {
            enemy_find_target(obj, p->zone, p->zone_distance, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 1);
        } else {
            enemy_find_target(obj, p->alert_zone, p->alert_zone_distance, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 1);
        }
    }
    return 0;
}
/* localdecomp:end func_L20_003FBCF8 */
