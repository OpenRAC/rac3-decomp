#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_003AA4C0 */
typedef struct {
    u8 p0[0x20];
    u8 b20;
    u8 p21[0x22];
    u8 b43;
    u8 p44[0x1C];
    u8 b60;
    u8 p61[7];
    u8 *f68;
} ArenaTrailEnemyUpdateMoby;
extern void arena_trail_enemy_init_us(ArenaTrailEnemyUpdateMoby *);
extern void arena_trail_enemy_common_us(ArenaTrailEnemyUpdateMoby *);
extern void walker_step_in_place(ArenaTrailEnemyUpdateMoby *);
extern s32 func_003883C8(u8 *);
extern void arena_trail_enemy_set_state_us(ArenaTrailEnemyUpdateMoby *, s32);
extern void walker_step_facing_point(ArenaTrailEnemyUpdateMoby *, u8 *);
extern f32 dist2_xy(void *, void *);
extern s32 enemy_knockback_update(ArenaTrailEnemyUpdateMoby *, u8 *);
extern s32 enemy_group_token_take(u8 *, ArenaTrailEnemyUpdateMoby *);
extern void arena_trail_enemy_approach(ArenaTrailEnemyUpdateMoby *, f32);
extern f32 func_00388800(void *, void *);
extern void func_L03_0032D348_003AA4C0(ArenaTrailEnemyUpdateMoby *);
extern s32 arena_group_attack_order_next(ArenaTrailEnemyUpdateMoby *);
extern s32 arena_group_may_attack(ArenaTrailEnemyUpdateMoby *);
extern f32 moby_anim_frame_number(ArenaTrailEnemyUpdateMoby *);
extern void arena_trail_enemy_record_trails(ArenaTrailEnemyUpdateMoby *);
extern void arena_trail_enemy_trail_hit(ArenaTrailEnemyUpdateMoby *);
extern void arena_trail_enemy_draw_trails(void);
extern void draw_callback2_add(void (*)(void), ArenaTrailEnemyUpdateMoby *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

static __inline__ s32 odd16_AA4C0(u16 x) {
    return x & 1;
}

/* Per-frame state machine for an enemy moby: on state byte +0x20 it idles, approaches its target,
 * chases, attacks at close range and spawns effects, switching states with `arena_trail_enemy_set_state_us` based
 * on distance and animation end. */
void arena_trail_enemy_update_us(ArenaTrailEnemyUpdateMoby *o) {
    u8 *s;
    u16 *q;
    u8 *s2;
    u8 *s3;
    f32 f;

    if (o->b20 == 0) arena_trail_enemy_init_us(o);
    arena_trail_enemy_common_us(o);
    s = o->f68;
    switch (o->b20) {
    case 1:
        break;
    case 2:
        walker_step_in_place(o);
        if (func_003883C8(s + 0x24E)) arena_trail_enemy_set_state_us(o, 3);
        break;
    case 3:
        walker_step_in_place(o);
        arena_trail_enemy_set_state_us(o, 4);
        break;
    case 4:
        walker_step_facing_point(o, *(u8 **)(s + 0x240) + 0x10);
        if (dist2_xy(*(u8 **)(s + 0x240) + 0x10, (u8 *)o + 0x10) < 484.0f) {
            s[0x25E] = 1;
            arena_trail_enemy_set_state_us(o, 6);
        }
        break;
    case 5:
        walker_step_in_place(o);
        if (enemy_knockback_update(o, s + 0x70) & 2) {
            if (s[0x25E] != 0) {
                arena_trail_enemy_set_state_us(o, 6);
            } else {
                arena_trail_enemy_set_state_us(o, 4);
            }
        }
        break;
    case 6:
        walker_step_in_place(o);
        if (enemy_group_token_take(*(u8 **)(s + 0x240), o) != 0) {
            if (dist2_xy((u8 *)o + 0x10, s + 0x130) < 121.0f) {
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
        if (enemy_group_token_take(*(u8 **)(s + 0x240), o) != 0) {
            if (dist2_xy((u8 *)o + 0x10, s + 0x130) < 64.0f) {
                arena_trail_enemy_set_state_us(o, 8);
            }
        } else {
            arena_trail_enemy_set_state_us(o, 6);
        }
        break;
    case 8:
        arena_trail_enemy_approach(o, 1.5f);
        if (enemy_group_token_take(*(u8 **)(s + 0x240), o) != 0) {
            s2 = (u8 *)o + 0x10;
            s3 = s + 0x130;
            if (121.0f < dist2_xy(s2, s3)) {
                *(s32 *)(s + 0x188) &= ~0x10;
                arena_trail_enemy_set_state_us(o, 7);
            } else if (func_003883C8(s + 0x564)) {
                if (dist2_xy(s2, s3) < 6.25f) {
                    *(s16 *)(s + 0x24C) = arena_group_attack_order_next(o);
                    if (arena_group_may_attack(o)) arena_trail_enemy_set_state_us(o, 10);
                }
            }
        } else {
            *(s32 *)(s + 0x188) &= ~0x10;
            func_L03_0032D348_003AA4C0(o);
            arena_trail_enemy_set_state_us(o, 6);
        }
        break;
    case 9:
        arena_trail_enemy_approach(o, 1.5f);
        if (enemy_group_token_take(*(u8 **)(s + 0x240), o) != 0) {
            f = func_00388800((u8 *)o + 0x10, s + 0x130);
            if (11.0f < f) {
                *(s32 *)(s + 0x188) &= ~0x10;
                func_L03_0032D348_003AA4C0(o);
                arena_trail_enemy_set_state_us(o, 7);
            } else if (f < 2.5f) {
                arena_trail_enemy_set_state_us(o, 10);
            }
        } else {
            *(s32 *)(s + 0x188) &= ~0x10;
            func_L03_0032D348_003AA4C0(o);
            arena_trail_enemy_set_state_us(o, 6);
        }
        break;
    case 10: {
        f32 d = moby_anim_frame_number(o);
        walker_step_in_place(o);
        if (10.0f < d) {
            q = (u16 *)(s + 0x564);
            *q = *q + 1;
            if (!odd16_AA4C0(*q)) arena_trail_enemy_record_trails(o);
            draw_callback2_add(arena_trail_enemy_draw_trails, o);
        }
        if (13.0f < d && d < 16.0f) arena_trail_enemy_trail_hit(o);
        if (o->b60 & 2) {
            func_L03_0032D348_003AA4C0(o);
            if (s[0x566] != 0) {
                arena_trail_enemy_set_state_us(o, 0xC);
            } else {
                *(s16 *)(s + 0x564) = 0x3C;
                arena_trail_enemy_set_state_us(o, 6);
            }
        }
        break;
    }
    case 11: {
        q = (u16 *)(s + 0x564);
        *q = *q + 1;
        if (!odd16_AA4C0(*q)) arena_trail_enemy_record_trails(o);
        draw_callback2_add(arena_trail_enemy_draw_trails, o);
        walker_step_in_place(o);
        arena_trail_enemy_trail_hit(o);
        if (o->b60 & 2) {
            func_L03_0032D348_003AA4C0(o);
            if (s[0x566] != 0) {
                if (o->b43 != 8) func_003BE4F0(o, 8, 0, 0xC);
                arena_trail_enemy_set_state_us(o, 0xC);
            } else {
                *(s16 *)(s + 0x564) = 0x3C;
                if (o->b43 != 3) func_003BE4F0(o, 3, 0, 0xC);
                moby_set_state(o, 6, -1);
            }
        }
        break;
    }
    case 12:
        arena_trail_enemy_approach(o, 4.0f);
        if (o->b60 & 2) {
            *(s32 *)(s + 0x188) &= ~0x10;
            arena_trail_enemy_set_state_us(o, 6);
        }
        break;
    case 13:
        arena_trail_enemy_approach(o, 8.0f);
        if (enemy_group_token_take(*(u8 **)(s + 0x240), o) != 0) arena_trail_enemy_set_state_us(o, 6);
        break;
    }
}
/* localdecomp:end func_L07_003AA4C0 */
