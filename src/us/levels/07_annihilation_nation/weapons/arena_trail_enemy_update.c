#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003AA4C0 */
extern void arena_trail_enemy_init_us(struct Moby *);
extern void arena_trail_enemy_common_us(struct Moby *);
extern void walker_step_in_place(struct Moby *);
extern s32 timer_tick_short_us(u8 *);
extern void arena_trail_enemy_set_state_us(struct Moby *, s32);
extern void walker_step_facing_point(struct Moby *, u8 *);
extern f32 dist2_xy(void *, void *);
extern s32 enemy_knockback_update(struct Moby *, u8 *);
extern s32 enemy_group_token_take(u8 *, struct Moby *);
extern void arena_trail_enemy_approach(struct Moby *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void func_L03_0032D348_003AA4C0(struct Moby *);
extern s32 arena_group_attack_order_next(struct Moby *);
extern s32 arena_group_may_attack(struct Moby *);
extern f32 moby_anim_frame_number(struct Moby *);
extern void arena_trail_enemy_record_trails(struct Moby *);
extern void arena_trail_enemy_trail_hit(struct Moby *);
extern void arena_trail_enemy_draw_trails(void);
extern void draw_callback2_add(void (*)(void), struct Moby *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

static __inline__ s32 odd16_AA4C0(u16 x) {
    return x & 1;
}

/* Per-frame state machine for an enemy moby: on state byte +0x20 it idles, approaches its target,
 * chases, attacks at close range and spawns effects, switching states with `arena_trail_enemy_set_state_us` based
 * on distance and animation end. */
void arena_trail_enemy_update_us(struct Moby *o) {
    struct ArenaTrailEnemyRecord *s;
    u16 *q;
    u8 *s2;
    u8 *s3;
    f32 f;

    if (o->state == 0) arena_trail_enemy_init_us(o);
    arena_trail_enemy_common_us(o);
    s = o->pvar;
    switch (o->state) {
    case 1:
        break;
    case 2:
        walker_step_in_place(o);
        if (timer_tick_short_us(s->unk_24E)) arena_trail_enemy_set_state_us(o, 3);
        break;
    case 3:
        walker_step_in_place(o);
        arena_trail_enemy_set_state_us(o, 4);
        break;
    case 4:
        walker_step_facing_point(o, (u8 *)s->controller + 0x10);
        if (dist2_xy((u8 *)s->controller + 0x10, &o->position) < 484.0f) {
            s->unk_25E = 1;
            arena_trail_enemy_set_state_us(o, 6);
        }
        break;
    case 5:
        walker_step_in_place(o);
        if (enemy_knockback_update(o, &s->reaction.pulse.timer) & 2) {
            if (s->unk_25E != 0) {
                arena_trail_enemy_set_state_us(o, 6);
            } else {
                arena_trail_enemy_set_state_us(o, 4);
            }
        }
        break;
    case 6:
        walker_step_in_place(o);
        if (enemy_group_token_take(s->controller, o) != 0) {
            if (dist2_xy(&o->position, &s->target_info.position) < 121.0f) {
                arena_trail_enemy_set_state_us(o, 8);
            } else {
                arena_trail_enemy_set_state_us(o, 7);
            }
        } else {
            arena_trail_enemy_set_state_us(o, 0xD);
        }
        break;
    case 7:
        arena_trail_enemy_approach(o, 5.0f);
        if (enemy_group_token_take(s->controller, o) != 0) {
            if (dist2_xy(&o->position, &s->target_info.position) < 64.0f) {
                arena_trail_enemy_set_state_us(o, 8);
            }
        } else {
            arena_trail_enemy_set_state_us(o, 6);
        }
        break;
    case 8:
        arena_trail_enemy_approach(o, 1.5f);
        if (enemy_group_token_take(s->controller, o) != 0) {
            s2 = &o->position;
            s3 = &s->target_info.position;
            if (121.0f < dist2_xy(s2, s3)) {
                s->walker_flags &= ~0x10;
                arena_trail_enemy_set_state_us(o, 7);
            } else if (timer_tick_short_us(&s->timer)) {
                if (dist2_xy(s2, s3) < 6.25f) {
                    s->unk_24C = arena_group_attack_order_next(o);
                    if (arena_group_may_attack(o)) arena_trail_enemy_set_state_us(o, 10);
                }
            }
        } else {
            s->walker_flags &= ~0x10;
            func_L03_0032D348_003AA4C0(o);
            arena_trail_enemy_set_state_us(o, 6);
        }
        break;
    case 9:
        arena_trail_enemy_approach(o, 1.5f);
        if (enemy_group_token_take(s->controller, o) != 0) {
            f = vec_distance_xy_us(&o->position, &s->target_info.position);
            if (11.0f < f) {
                s->walker_flags &= ~0x10;
                func_L03_0032D348_003AA4C0(o);
                arena_trail_enemy_set_state_us(o, 7);
            } else if (f < 2.5f) {
                arena_trail_enemy_set_state_us(o, 10);
            }
        } else {
            s->walker_flags &= ~0x10;
            func_L03_0032D348_003AA4C0(o);
            arena_trail_enemy_set_state_us(o, 6);
        }
        break;
    case 10: {
        f32 d = moby_anim_frame_number(o);
        walker_step_in_place(o);
        if (10.0f < d) {
            q = &s->timer;
            *q = *q + 1;
            if (!odd16_AA4C0(*q)) arena_trail_enemy_record_trails(o);
            draw_callback2_add(arena_trail_enemy_draw_trails, o);
        }
        if (13.0f < d && d < 16.0f) arena_trail_enemy_trail_hit(o);
        if (o->anim_flags & 2) {
            func_L03_0032D348_003AA4C0(o);
            if (s->unk_566 != 0) {
                arena_trail_enemy_set_state_us(o, 0xC);
            } else {
                s->timer = 0x3C;
                arena_trail_enemy_set_state_us(o, 6);
            }
        }
        break;
    }
    case 11: {
        q = &s->timer;
        *q = *q + 1;
        if (!odd16_AA4C0(*q)) arena_trail_enemy_record_trails(o);
        draw_callback2_add(arena_trail_enemy_draw_trails, o);
        walker_step_in_place(o);
        arena_trail_enemy_trail_hit(o);
        if (o->anim_flags & 2) {
            func_L03_0032D348_003AA4C0(o);
            if (s->unk_566 != 0) {
                if (o->cur_seq != 8) moby_anim_blend_us(o, 8, 0, 0xC);
                arena_trail_enemy_set_state_us(o, 0xC);
            } else {
                s->timer = 0x3C;
                if (o->cur_seq != 3) moby_anim_blend_us(o, 3, 0, 0xC);
                moby_set_state(o, 6, -1);
            }
        }
        break;
    }
    case 12:
        arena_trail_enemy_approach(o, 4.0f);
        if (o->anim_flags & 2) {
            s->walker_flags &= ~0x10;
            arena_trail_enemy_set_state_us(o, 6);
        }
        break;
    case 13:
        arena_trail_enemy_approach(o, 8.0f);
        if (enemy_group_token_take(s->controller, o) != 0) arena_trail_enemy_set_state_us(o, 6);
        break;
    }
}
/* localdecomp:end func_L07_003AA4C0 */
