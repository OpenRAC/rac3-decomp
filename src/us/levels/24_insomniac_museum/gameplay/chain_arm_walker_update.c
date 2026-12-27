#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
/* localdecomp:start func_L24_0034A1B8 */
extern s32 chain_arm_walker_damage_us(void *);
extern void chain_arms_targets_update(void *), chain_arms_points_ease_us(void *), chain_arms_place_and_damage(void *), chain_arm_walker_tick_timers(void *), chain_arm_walker_kill(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void death_list_add(void *, s32, s32);
extern s32 rand_int_us(s32, s32), rand_below_us(s32);
extern void approach_float_us(void *, f32, f32);
extern void walker_step_facing_point(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern void walker_turn_towards(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 D_001DD3DC_sda, D_001DD3E0_sda;
__asm__(".extern D_001DD3DC_sda, 4");
__asm__(".extern D_001DD3E0_sda, 4");
extern struct { u8 pad[0x80]; f32 x, y; } hero_us;
extern u8 hero_position_us[];

/* Steps an enemy moby: returns early if its death check fires, otherwise runs its three update
 * helpers when idle, or switches on its mode byte (0x95) to pick animations and states via
 * moby_set_state, then on its state. */
void chain_arm_walker_update_us(struct Moby *m) {
    struct ChainVars *p = m->pvar;
    if (chain_arm_walker_damage_us(m)) return;
    if (!p->unk_588) {
        chain_arms_targets_update(m);
        chain_arms_points_ease_us(m);
        chain_arms_place_and_damage(m);
        return;
    }
    switch (m->behavior) {
    case 0:
        if (p->target_valid == 1) {
            p->unk_584 = 0.5f;
            if (m->cur_seq != 5) moby_anim_blend_us(m, 5, 0, 5);
            moby_set_state(m, 3, 2);
        } else if (p->alerted) {
            moby_set_state(m, 2, 1);
            p->alerted = 0;
            if (p->give_up_timer < 300) p->give_up_timer = rand_int_us(480, 600);
        }
        break;
    case 1:
        if (p->target_valid == 1) moby_set_state(m, 5, 2);
        else if (!p->give_up_timer) moby_set_state(m, 1, 0);
        break;
    case 2:
        break;
    case 3:
        approach_float_us(&p->unk_584, 0.6f, 0.03333333507f);
        if (m->anim_flags & 2) {
            chain_arm_walker_kill(m);
            death_list_add(m, 0, 0);
            return;
        }
        break;
    }
    switch (m->state) {
    case 1: break;
    case 2: break;
    case 3:
if (m->anim_flags & 2) {
if (m->cur_seq != 2) moby_anim_blend_us(m, 2, 0, 5);
moby_set_state(m, 5, -1);
D_001DD3DC_sda = 0;
}
        break;
    case 4:
approach_float_us(&p->unk_584, 0.6f, 0.03333333507f);
walker_step_facing_point(m, hero_position_us);
moby_set_state(m, 5, -1);
if (m->cur_seq != 2) moby_anim_blend_us(m, 2, 0, 6);
if (!rand_below_us(4)) {
if (m->cur_seq != 15) moby_anim_blend_us(m, 15, 0, 6);
}
        break;
    case 5:
walker_turn_towards(m, fast_atan2_us(hero_us.x-m->position.x, hero_us.y-m->position.y));
approach_float_us(&p->unk_584, 1.6f, 0.02916666865f);
if (m->anim_flags & 2) {
moby_set_state(m, 6, -1);
if (m->cur_seq != 7) moby_anim_blend_us(m, 7, 0, 10);
if (D_001DD3DC_sda) {
if (m->cur_seq != 6) moby_anim_blend_us(m, 6, 0, 10);
moby_set_state(m, 7, -1);
if (D_001DD3DC_sda == 2 && rand_below_us(10)) {
 if (m->cur_seq != rand_below_us(2)+4) moby_anim_blend_us(m, rand_below_us(2)+4, 0, 10);
}
}
}
        break;
    case 7:
if (moby_anim_frame_number(m) < 125.0f && (m->prev_seq == 6 || m->cur_seq == 6)) {
approach_float_us(&p->unk_584, 0.0f, 0.06666667014f);
} else if (m->prev_seq == 6) {
approach_float_us(&p->unk_584, 0.6f, 0.06666667014f);
} else {
approach_float_us(&p->unk_584, 0.6f, 0.6666666865f);
}
if (m->anim_flags&2) {
if (m->cur_seq != 5) moby_anim_blend_us(m, 5, 0, 5);
moby_set_state(m, 3, 2);
}
        break;
    case 6:
approach_float_us(&p->unk_584, 0.5f, 0.1333333403f);
if (m->anim_flags&2) {
 if (m->prev_seq == 7) {
moby_set_state(m, 8, -1);
if (m->cur_seq != 11) moby_anim_blend_us(m, 11, 0, 10);
} else if (D_001DD3DC_sda == 2) {
if (m->cur_seq != 5) moby_anim_blend_us(m, 5, 0, 5);
moby_set_state(m, 3, 2);
} else {
moby_set_state(m, 4, -1);
if (m->cur_seq != 1) moby_anim_blend_us(m, 1, 0, 10);
}
}
        break;
    case 8:
approach_float_us(&p->unk_584, 0.6f, 0.03333333507f);
if(m->anim_flags&2) {
if (m->cur_seq != 8) moby_anim_blend_us(m, 8, 0, 10);
moby_set_state(m, 9, -1);
D_001DD3DC_sda = 1;
}
        break;
    case 9:
walker_turn_towards(m, fast_atan2_us(hero_us.x-m->position.x, hero_us.y-m->position.y));
if (p->unk_58C+3.0f < m->position.z) {
if (m->cur_seq != 10) moby_anim_blend_us(m, 10, 0, 10);
moby_set_state(m, 12, -1);
if(D_001DD3E0_sda) {
if (m->cur_seq != 9) moby_anim_blend_us(m, 9, 0, 10);
}
} else m->position.z += 0.1666666716f;
        break;
    case 12:
walker_turn_towards(m, fast_atan2_us(hero_us.x-m->position.x, hero_us.y-m->position.y));
if (moby_anim_frame_number(m) < 19.0f) {
approach_float_us(&p->unk_584, 0.7f, 0.05000000447f);
} else {
approach_float_us(&p->unk_584, 2.0f, 0.3f);
}
if (m->anim_flags&2) {
moby_set_state(m, 11, -1);
if (m->cur_seq != 13) moby_anim_blend_us(m, 13, 0, 10);
if (D_001DD3E0_sda) {
if (m->cur_seq != 14) moby_anim_blend_us(m, 14, 0, 10);
}
}
        break;
    case 11:
walker_turn_towards(m, fast_atan2_us(hero_us.x-m->position.x, hero_us.y-m->position.y));
approach_float_us(&p->unk_584, 0.6f, 0.1000000089f);
if(m->anim_flags&2) {
if (m->cur_seq != 8) moby_anim_blend_us(m, 8, 0, 5);
moby_set_state(m, 9, -1);
if(D_001DD3E0_sda) {
moby_set_state(m, 10, -1);
}
D_001DD3E0_sda = 1;
}
        break;
    case 10:
approach_float_us(&p->unk_584, 0.5f, 0.03333333507f);
walker_turn_towards(m, fast_atan2_us(hero_us.x-m->position.x, hero_us.y-m->position.y));
if (m->position.z <= p->unk_58C) {
if (m->cur_seq != 12) moby_anim_blend_us(m, 12, 0, 10);
moby_set_state(m, 13, -1);
} else m->position.z -= 0.1000000089f;
        break;
    case 13:
if(m->anim_flags&2) {
if (m->cur_seq != 5) moby_anim_blend_us(m, 5, 0, 10);
moby_set_state(m, 6, -1);
}
        break;
    }
    chain_arms_targets_update(m);
    chain_arms_points_ease_us(m);
    chain_arms_place_and_damage(m);
    chain_arm_walker_tick_timers(m);
}
/* localdecomp:end func_L24_0034A1B8 */
