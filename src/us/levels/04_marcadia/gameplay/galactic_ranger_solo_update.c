#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/marcadia.h"
#include "structs/moby.h"

/* localdecomp:start func_L04_003CB450 */
#include "vu0.h"

extern s32 galactic_ranger_solo_prelude(struct Moby *a0);
extern void galactic_ranger_solo_remove(struct Moby *arg0, s32 arg1);
extern void galactic_ranger_solo_timers_tick(struct Moby *);
extern void galactic_ranger_solo_set_sequence(struct Moby *, s32, s32, s32);
extern void galactic_ranger_solo_hover_us(struct Moby *, struct GalacticRangerSoloVars *);
extern void galactic_ranger_solo_jets_draw_us();
extern void moby_killed_default(void *a0);
extern s32 moby_substate_entered(struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern s32 timer_tick_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 walker_turn_towards(struct Moby *, f32);
extern void walker_set_params(struct Moby *, f32, f32, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern u8 *galactic_ranger_shot_spawn(struct Moby *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 enemy_knockback_update(struct Moby *, void *);
extern void crate_debris_spawn_us(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void walker_step(struct Moby *, void *, f32);
extern f32 moby_anim_frame_number(struct Moby *);
extern void draw_callback_add(void *, void *);
extern void galactic_ranger_jets_smoke(struct Moby *, struct GalacticRangerSoloVars *);
extern void walker_step_in_place(struct Moby *);
extern u8 hero_position_us[];
extern s32 hero_moby[];
extern u8 D_L04_001D66B0_003CB450[8];
extern f32 galactic_ranger_solo_runup_speed_us;
extern f32 galactic_ranger_solo_runup_accel_us;
__asm__(".extern D_L04_001DEA30, 4");
__asm__(".extern D_L04_001DEA34, 4");

/* Per-frame update for a large enemy moby: switches on its state and sub-state to chase the hero,
 * turn, attack and spawn effects, using walker_step, moby_set_state and random timers. */
void galactic_ranger_solo_update_us(struct Moby *a0) {
    struct GalacticRangerSoloVars *s = a0->pvar;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    f32 f;
    s32 r;

    if (galactic_ranger_solo_prelude(a0) != 0) {
        galactic_ranger_solo_remove(a0, 1);
        return;
    }
    switch (a0->behavior) {
    case 0:
        if (a0->state != 0xC) {
            if ((moby_substate_entered(a0) != 0) || ((a0->state == 2) && (a0->prev_state == 9))) {
                if ((a0->prev_state != 9) && (vec_distance_xy_us(&a0->position, hero_position_us) < s->scale_2E4)) {
                    moby_set_state(a0, 9, -1);
                } else {
                    s->timer_2F4 = rand_int_us(0, 0x2D);
                    moby_set_state(a0, 3, -1);
                }
            }
            if ((s->target_info.valid == 1) && (timer_tick_us(&s->timer_2F4) != 0)) {
                if (rand_below_us(5) != 0) {
                    moby_set_state(a0, 1, 1);
                } else {
                    moby_set_state(a0, 1, 2);
                }
            }
        }
        break;
    case 1:
        if (a0->state != 0xC) {
            if ((moby_substate_entered(a0) != 0) || ((a0->state == 2) && (a0->prev_state == 0xA) && (s->unk_2FC <= 0))) {
                s->timer_2F4 = rand_int_us(0x3C, 0x78);
                s->timer_2F0 = rand_int_us(0x12C, 0x258);
                s->unk_2FC = rand_int_us(2, 4);
                moby_set_state(a0, 5, -1);
            }
            if (a0->state == 4) {
                if (s->target_info.valid == 1) {
                    if (timer_tick_us(&s->timer_2F4) != 0) {
                        moby_set_state(a0, 6, -1);
                    }
                } else {
                    if (timer_tick_us(&s->timer_2F0) != 0) {
                        moby_set_state(a0, 1, 0);
                    }
                }
            } else if (a0->state == 2) {
                if ((a0->prev_state == 4) || (a0->prev_state == 5)) {
                    moby_set_state(a0, 4, -1);
                } else if (a0->prev_state == 6) {
                    moby_set_state(a0, 7, -1);
                } else if (a0->prev_state == 7) {
                    moby_set_state(a0, 0xA, -1);
                } else if (a0->prev_state == 0xA) {
                    if (s->target_info.valid == 1) {
                        s->unk_2FC = s->unk_2FC - 1;
                        moby_set_state(a0, 7, -1);
                    } else {
                        moby_set_state(a0, 1, 1);
                    }
                }
            }
        }
        break;
    case 2:
        if (a0->state != 0xC) {
            if (moby_substate_entered(a0) != 0) {
                moby_set_state(a0, 7, -1);
            }
            if (a0->state == 2) {
                if (a0->prev_state == 7) {
                    moby_set_state(a0, 8, -1);
                } else {
                    moby_set_state(a0, 1, 1);
                }
            }
        }
        break;
    }

    switch (a0->state) {
    case 3:
        if (moby_state_entered(a0) != 0) {
            galactic_ranger_solo_set_sequence(a0, 0, 0, 10);
        }
        if (a0->anim_flags & 2) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 4:
        if (moby_state_entered(a0) != 0) {
            galactic_ranger_solo_set_sequence(a0, 0xC, 0, 3);
        }
        if (a0->anim_flags & 2) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 5:
        if (moby_state_entered(a0) != 0) {
            galactic_ranger_solo_set_sequence(a0, 0xB, 0, 3);
        }
        if (a0->anim_flags & 2) {
            galactic_ranger_solo_set_sequence(a0, 0xC, 0, 3);
            moby_set_state(a0, 2, -1);
        }
        break;
    case 6:
        if (moby_state_entered(a0) != 0) {
            galactic_ranger_solo_set_sequence(a0, 0xD, 0, 3);
        }
        if (a0->anim_flags & 2) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 7:
        if (moby_state_entered(a0) != 0) {
            galactic_ranger_solo_set_sequence(a0, 6, 0, 8);
        }
        f = fast_atan2_us(s->target_info.position.x - a0->position.x, s->target_info.position.y - a0->position.y);
        walker_turn_towards(a0, f);
        f = fast_atan2_us(s->target_info.position.x - a0->position.x, s->target_info.position.y - a0->position.y);
        if (angle_between_us(a0->rotation.z, f) < DEG_TO_RAD(3.0f)) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 8:
        if (moby_state_entered(a0) != 0) {
            galactic_ranger_solo_set_sequence(a0, 4, 0, 8);
        }
        if (a0->anim_flags & 2) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 9:
        if (moby_state_entered(a0) != 0) {
            galactic_ranger_solo_set_sequence(a0, 5, 0, 8);
        }
        if (a0->anim_flags & 2) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 10:
        if (moby_state_entered(a0) != 0) {
            galactic_ranger_solo_set_sequence(a0, 2, 0, 3);
        }
        if ((anim_frame_reached_us(s->torso, 0.5f) != 0) && (s->target_info.target != hero_moby[0])) {
            moby_point_position_us(s->torso, 0, &v90);
            vec_sub_ab(&vA0, &s->target_info.position, &v90);
            if ((s->unk_30C != 0) && (rand_below_us(0x64) < 0x1A)) {
                vec_sub_ab(&vA0, &s->target_info.position, &v90);
                galactic_ranger_shot_spawn(a0, &v90, &vA0, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, (f32)s->damage.damage, 0.65f);
            } else {
                vB0 = s->target_info.position;
                vB0.x += rand_range_signed_us(0.0f, 0.5f);
                vB0.y += rand_range_signed_us(0.0f, 0.5f);
                vB0.z += 1.0f;
                vec_sub_ab(&vA0, &vB0, &v90);
                galactic_ranger_shot_spawn(a0, &v90, &vA0, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 0.0f, 0.65f);
            }
            f = rand_range_us(8.0f, 10.0f);
            particle_spawn_ember_us(&v90, D_L04_001D66B0_003CB450, 0x14, 0x50, 0xDD0040, 0, f * 0.25f * 210000.0f, 600.0f, 0.95f, 0.0f, 0.0f);
            particle_spawn_ember_us(&v90, D_L04_001D66B0_003CB450, 0x14, 0x50, 0xDDDDDD, 0, f * 0.15f * 210000.0f, 600.0f, 0.95f, 0.0f, 0.0f);
        }
        if (a0->anim_flags & 2) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 12:
        r = enemy_knockback_update(a0, &s->reaction);
        if (s->unk_30E == 0) {
            s->damage.health = s->damage.max_health;
        }
        if ((r & 1) || (s->damage.health <= 0.0f)) {
            crate_debris_spawn_us(a0, 0xF, D_L04_001D66B0_003CB450, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            crate_debris_spawn_us(s->torso, 0xF, D_L04_001D66B0_003CB450, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_killed_default(a0);
            explosion_spawn_us(&a0->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            galactic_ranger_solo_remove(a0, 1);
            return;
        }
        if (r & 2) {
            a0->pending_flags &= 0xFD;
            moby_set_state(a0, 1, -1);
        }
        break;
    case 13:
        if ((s->timer_2F4 != 0) && (timer_tick_us(&s->timer_2F4) != 0)) {
            moby_set_state(a0, 0xE, -1);
        }
        break;
    case 14:
        if (moby_state_entered(a0) != 0) {
            walker_set_params(a0, galactic_ranger_solo_runup_accel_us * 0.00027777778f, galactic_ranger_solo_runup_speed_us * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            s->walker.flags |= 1;
            galactic_ranger_solo_set_sequence(a0, 7, rand_int_us(0, 6), 10);
        }
        vA0.x = fast_cos_us(s->yaw);
        vA0.y = fast_sin_us(s->yaw);
        vA0.z = 0.0f;
        vec_scale_us(&v90, &vA0, 10.0f);
        vec_add_ab(&v90, &v90, &a0->position);
        walker_step(a0, &v90, s->yaw);
        if (s->leave_distance < vA0.x * a0->position.x + vA0.y * a0->position.y) {
            if (30.0f < a0->position.z - s->walker.ground_z) {
                moby_set_state(a0, 0xF, -1);
            }
        }
        break;
    case 15:
        if (moby_state_entered(a0) != 0) {
            s->yaw += rand_range_us(-DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
            s->walker.velocity.x = fast_cos_us(s->yaw) * 0.16666667f;
            s->walker.velocity.y = fast_sin_us(s->yaw) * 0.16666667f;
            s->walker.velocity.z = 0.13333334f;
            *(s32 *)&s->walker.ground_z = 0;
            s->walker.ground_moby = 0;
            qzero(&s->walker.ground_normal);
            s->walker.ground_surface = 0;
            s->walker.ground_material = -1;
            galactic_ranger_solo_set_sequence(a0, 0xE, 2, 10);
        }
        galactic_ranger_solo_hover_us(a0, s);
        if (a0->anim_flags & 2) {
            s->timer_2F4 = 0;
            galactic_ranger_solo_set_sequence(a0, 0xF, 0, 5);
            moby_set_state(a0, 0x10, -1);
        }
        break;
    case 16:
        galactic_ranger_solo_hover_us(a0, s);
        if (s->timer_2F4 != 0) {
            if (timer_tick_us(&s->timer_2F4) != 0) {
                moby_set_state(a0, 0x11, -1);
            }
        } else {
            if (a0->position.z - s->walker.ground_z < 32.0f) {
                s->timer_2F4 = rand_int_us(1, 0x1E);
            }
        }
        break;
    case 17:
        if (moby_state_entered(a0) != 0) {
            s->timer_2F4 = 0;
            galactic_ranger_solo_set_sequence(a0, 0x10, 0, 5);
        }
        galactic_ranger_solo_hover_us(a0, s);
        if (a0->cur_seq == 0x10) {
            if (8.0f < moby_anim_frame_number(a0)) {
                draw_callback_add(galactic_ranger_solo_jets_draw_us, a0);
                s->timer_2F4 += 1;
            }
        }
        galactic_ranger_jets_smoke(a0, s);
        if (a0->anim_flags & 2) {
            galactic_ranger_solo_set_sequence(a0, 0x11, 0, 5);
            moby_set_state(a0, 0x12, -1);
        }
        break;
    case 18:
        galactic_ranger_solo_hover_us(a0, s);
        draw_callback_add(galactic_ranger_solo_jets_draw_us, a0);
        galactic_ranger_jets_smoke(a0, s);
        if (a0->position.z - s->walker.ground_z < 0.5f) {
            moby_set_state(a0, 0x13, -1);
        }
        break;
    case 19:
        if (moby_state_entered(a0) != 0) {
            s->timer_2F4 = 0;
            s->walker.flags &= ~1;
            galactic_ranger_solo_set_sequence(a0, 0x12, 0, 5);
        }
        walker_step_in_place(a0);
        draw_callback_add(galactic_ranger_solo_jets_draw_us, a0);
        s->timer_2F4 += 1;
        galactic_ranger_jets_smoke(a0, s);
        if (a0->anim_flags & 2) {
            galactic_ranger_solo_set_sequence(a0, 0, 0, 1);
            moby_set_state(a0, 3, 0);
        }
        break;
    }
    galactic_ranger_solo_timers_tick(a0);
}
/* localdecomp:end func_L04_003CB450 */
