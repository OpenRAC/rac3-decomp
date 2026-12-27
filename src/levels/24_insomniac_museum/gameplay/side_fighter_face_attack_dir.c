#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001df51c.h"
#include "names/variants/levels/24_insomniac_museum/gameplay/side_fighter_face_attack_dir.h"
#include "pvars/insomniac_museum.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"
#include "structs/aquatos_records.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L24_00356100 */
extern f32 angle_approach(void *, void *, f32, f32, f32, f32, s32);
/* Turns the fighter's yaw toward the side it is attacking: half a turn if the stored direction
   (pvars +0x8E0) is positive, otherwise zero. */
void side_fighter_face_attack_dir(struct Moby *moby, struct SideFighterVars *pvars) {
    if (pvars->dir > 0) {
        pvars->goal = 3.1415927f;
    } else {
        pvars->goal = 0.0f;
    }
    angle_approach(&moby->rotation.z, pvars->unk_8E8, pvars->goal, 0.31415927f, 0.31415927f, 0.34906587f, 0);
}
/* localdecomp:end func_L24_00356100 */

/* localdecomp:start func_L24_00356168 */
#include "vu0.h"
extern SideFighterUpdateView D_001CD0C0;
extern s32 D_L24_002CF5B0[];
extern s32 side_fighter_round_reset_ticks;
extern SideFighterMoveInput side_fighter_square_move_step_00356168;
extern SideFighterMoveInput side_fighter_cross_move_step_00356168;
extern SideFighterMoveInput side_fighter_circle_move_step_00356168;
extern s32 side_fighter_square_move_ready;
extern s32 side_fighter_cross_move_ready;
extern s32 side_fighter_circle_move_ready;
extern s32 side_fighter_init(struct Moby *);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern s32 side_fighter_check_hits(struct Moby *);
extern void moby_remove(void *);
extern void side_fighter_reset_position(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 anim_frame_reached(void *, f32);
extern void side_fighter_hit_at_joint(struct Moby *, s32, s32, s32, f32);
extern void side_fighter_face_attack_dir(struct Moby *, struct SideFighterVars *);
extern void moby_point_position(void *, s32, void *);
extern u8 *galactic_ranger_shot_spawn(u8 *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void side_fighter_sweep_hits(struct Moby *, struct SideFighterVars *);
extern void vec_set_length(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 approach_eased(f32 *, f32, void *, f32, f32, f32);
extern void side_fighter_end_frame(struct Moby *);

/* Per-frame update of the player-controlled fighter in a side-view fighting minigame: reads pad
   1 for walking, crouching, jumping, blocking and attacks, detects three motion-input special
   moves, takes hits, and runs the move for the current state. */
void side_fighter_update(struct Moby *moby) {
    struct SideFighterVars *pvars;
    f32 jump_pos[4];
    f32 delta[4];
    f32 offset[4];
    f32 axis[4];
    s32 dir;
    s32 crouch;
    s32 knockback;
    u32 pressed;

    pvars = moby->pvar;
    if (moby->state == 0) {
        side_fighter_init(moby);
        moby->state = 1;
    }
    if (moby->position.x < 273.0f) {
        moby->position.x = 273.0f;
    }
    if (moby->position.x > 284.0f) {
        moby->position.x = 284.0f;
    }
    if (D_L24_002CF5B0[0] == 5) {
        dir = 0;
        if ((D_001CD0C0.held & 0x2000)) {
            dir = 1;
        }
        if ((D_001CD0C0.held & 0x8000)) {
            dir = -1;
        }
        crouch = 0;
        if ((D_001CD0C0.held & 0x4000)) {
            crouch = 1;
        }
        hud_l01_health_gauge_show(0, 0, pvars->damage.health / (f32)pvars->damage.max_health);
        if (side_fighter_round_reset_ticks != 0) {
            side_fighter_reset_position(moby);
            moby_set_state(moby, 1, 0);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 3);
            }
            pvars->damage.health = (f32)pvars->damage.max_health;
            moby->collision = moby->pclass->collision;
            pvars->reaction.flags = 0;
            return;
        }
        if (side_fighter_check_hits(moby) != 0) {
            moby_remove(moby);
            return;
        }
        /* Three motion inputs, each a step counter with a timeout: down, down-left, left,
           square; left, down, left, circle; down, down-right, right, cross. */
        pressed = D_001CD0C0.pressed;
        if (side_fighter_square_move_step_00356168.step == 0) {
            if (pressed & 0x4000) {
                side_fighter_square_move_step_00356168.step = 1;
                side_fighter_square_move_step_00356168.timer = 10;
            }
        } else if (side_fighter_square_move_step_00356168.step == 1) {
            if ((D_001CD0C0.held & 0x4000) && (D_001CD0C0.pressed & 0x8000)) {
                side_fighter_square_move_step_00356168.step = 2;
                side_fighter_square_move_step_00356168.timer = 10;
            }
        } else if (side_fighter_square_move_step_00356168.step == 2) {
            if ((D_001CD0C0.held & 0x8000)) {
                side_fighter_square_move_step_00356168.step = 3;
                side_fighter_square_move_step_00356168.timer = 10;
            }
        }
        if (side_fighter_square_move_step_00356168.step == 3) {
            if ((D_001CD0C0.pressed & 0x0080)) {
                side_fighter_square_move_ready = 1;
                side_fighter_square_move_step_00356168.timer = 8;
            }
        }
        if (side_fighter_circle_move_step_00356168.step == 0) {
            if ((D_001CD0C0.pressed & 0x8000)) {
                side_fighter_circle_move_step_00356168.step = 1;
                side_fighter_circle_move_step_00356168.timer = 10;
            }
        } else if (side_fighter_circle_move_step_00356168.step == 1) {
            if ((D_001CD0C0.held & 0x4000)) {
                side_fighter_circle_move_step_00356168.step = 2;
                side_fighter_circle_move_step_00356168.timer = 10;
            }
        } else if (side_fighter_circle_move_step_00356168.step == 2) {
            if ((D_001CD0C0.held & 0x8000) && !(D_001CD0C0.held & 0x4000)) {
                side_fighter_circle_move_step_00356168.step = 3;
                side_fighter_circle_move_step_00356168.timer = 10;
            }
        }
        if (side_fighter_circle_move_step_00356168.step == 3) {
            if ((D_001CD0C0.pressed & 0x0020)) {
                side_fighter_circle_move_ready = 1;
                side_fighter_circle_move_step_00356168.timer = 8;
            }
        }
        if (side_fighter_cross_move_step_00356168.step == 0) {
            if ((D_001CD0C0.pressed & 0x4000)) {
                side_fighter_cross_move_step_00356168.step = 1;
                side_fighter_cross_move_step_00356168.timer = 10;
            }
        } else if (side_fighter_cross_move_step_00356168.step == 1) {
            if ((D_001CD0C0.held & 0x4000) && (D_001CD0C0.pressed & 0x2000)) {
                side_fighter_cross_move_step_00356168.step = 2;
                side_fighter_cross_move_step_00356168.timer = 10;
            }
        } else if (side_fighter_cross_move_step_00356168.step == 2) {
            if ((D_001CD0C0.held & 0x2000)) {
                side_fighter_cross_move_step_00356168.step = 3;
                side_fighter_cross_move_step_00356168.timer = 10;
            }
        }
        if (side_fighter_cross_move_step_00356168.step == 3) {
            if ((D_001CD0C0.pressed & 0x0040)) {
                side_fighter_cross_move_ready = 1;
                side_fighter_cross_move_step_00356168.timer = 8;
            }
        }
        if (moby->behavior == 3) {
            knockback = enemy_knockback_update(moby, &pvars->reaction);
            if (moby->prev_seq == 9 && (moby->anim_flags & 2)) {
                side_fighter_round_reset_ticks = side_fighter_round_reset_ticks + 1;
                side_fighter_reset_position(moby);
                moby_set_state(moby, 1, 0);
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 3);
                }
                pvars->damage.health = (f32)pvars->damage.max_health;
                moby->collision = moby->pclass->collision;
                pvars->reaction.flags = 0;
                return;
            }
            if ((knockback & 2) && pvars->damage.health > 0.0f) {
                moby_set_state(moby, 1, 0);
            }
        }
        switch (moby->state) {
        case 10:
            if (moby_state_entered(moby) != 0 && moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 2);
            }
        case 9:
            if (dir > 0 && side_fighter_cross_move_step_00356168.timer == 0) {
                pvars->goal = 3.1415927f;
            } else {
                pvars->goal = 0.0f;
            }
            pvars->reaction.turn_target = pvars->goal;
            angle_approach(&moby->rotation.z, pvars->unk_8E8, pvars->goal, 0.31415927f, 0.31415927f, 0.34906587f, 0);
            break;
        case 1:
            if (dir > 0 && side_fighter_cross_move_step_00356168.timer == 0) {
                pvars->goal = 3.1415927f;
            } else {
                pvars->goal = 0.0f;
            }
            angle_approach(&moby->rotation.z, pvars->unk_8E8, pvars->goal, 0.31415927f, 0.31415927f, 0.34906587f, 0);
            if (dir != 0 && side_fighter_square_move_step_00356168.timer == 0 && side_fighter_cross_move_step_00356168.timer == 0) {
                if (crouch) {
                    moby->anim_speed = 1.0f;
                    if (moby->cur_seq != 3) {
                        moby_anim_blend(moby, 3, 0, 5);
                    }
                    moby->position.x -= (f32)dir * 0.080000006f;
                } else {
                    if (moby->cur_seq != 2) {
                        moby_anim_blend(moby, 2, 0, 5);
                    }
                    moby->position.x -= (f32)dir * 0.20000002f;
                }
            } else if (!crouch) {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 5);
                }
            }
            if (crouch && dir == 0) {
                if (moby->prev_seq == 3) {
                    moby->anim_speed = 0.0f;
                }
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 5);
                }
            }
            if ((D_001CD0C0.pressed & 0x0020)) {
                pvars->dir = dir;
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 10, 2);
                }
                moby_set_state(moby, 4, -1);
            } else if ((D_001CD0C0.pressed & 0x0080)) {
                pvars->dir = dir;
                if (moby->cur_seq != 7) {
                    moby_anim_blend(moby, 7, 10, 2);
                }
                moby_set_state(moby, 4, -1);
            } else if ((D_001CD0C0.pressed & 0x0040)) {
                pvars->dir = dir;
                if (moby->cur_seq != 11) {
                    moby_anim_blend(moby, 11, 8, 2);
                }
                moby_set_state(moby, 4, -1);
            } else if ((D_001CD0C0.pressed & 0x0010)) {
                pvars->dir = dir;
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 10, 2);
                }
                moby_set_state(moby, 8, -1);
            }
            if ((D_001CD0C0.held & 0x1000)) {
                pvars->dir = dir;
                pvars->unk_8DC = 0;
                moby_set_state(moby, 2, -1);
                if (moby->cur_seq != 1) {
                    moby_anim_blend(moby, 1, 7, 2);
                }
            }
            if (side_fighter_square_move_ready != 0) {
                moby_set_state(moby, 5, -1);
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, 10, 2);
                }
            }
            if (side_fighter_cross_move_ready != 0) {
                moby_set_state(moby, 6, -1);
                if (moby->cur_seq != 11) {
                    moby_anim_blend(moby, 11, 8, 2);
                }
            }
            if (side_fighter_circle_move_ready != 0) {
                moby_set_state(moby, 7, -1);
                if (moby->cur_seq != 10) {
                    moby_anim_blend(moby, 10, 7, 2);
                }
            }
            break;
        case 6:
            if (pvars->dir > 0) {
                pvars->goal = 3.1415927f;
            } else {
                pvars->goal = 0.0f;
            }
            if (anim_frame_reached(moby, 19.0f) != 0 && moby->prev_seq == 11 && moby->state_time < 50) {
                moby_anim_blend(moby, 11, 12, 5);
            }
            side_fighter_hit_at_joint(moby, (s32)pvars, 8, 11, 0.3f);
            moby->position.x += 0.053333338f;
            moby->anim_speed = 1.75f;
            if (anim_frame_reached(moby, 30.0f) != 0) {
                moby->anim_speed = 1.0f;
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 1, -1);
            }
            break;
        case 5:
            side_fighter_face_attack_dir(moby, pvars);
            if (anim_frame_reached(moby, 17.0f) != 0 && moby->prev_seq == 6) {
                *(vu0_q *)jump_pos = *(vu0_q *)&moby->matrix[0];
                moby_point_position(moby, 4, delta);
                galactic_ranger_shot_spawn(moby, delta, jump_pos, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 4.0f, 0.65f);
            }
            if (anim_frame_reached(moby, 35.0f) != 0) {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 1, -1);
            }
            break;
        case 8:
            side_fighter_face_attack_dir(moby, pvars);
            if (anim_frame_reached(moby, 30.0f) != 0) {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 1, -1);
            }
            break;
        case 4:
            side_fighter_face_attack_dir(moby, pvars);
            if (moby->anim_flags & 2) {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 1, -1);
            }
            if (moby->prev_seq == 11) {
                side_fighter_hit_at_joint(moby, (s32)pvars, 8, 11, 0.3f);
                if (anim_frame_reached(moby, 30.0f) != 0) {
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                }
            } else if (moby->prev_seq == 7) {
                f32 t = moby_anim_frame_number(moby);
                if (t > 14.0f && t < 18.0f) {
                    side_fighter_hit_at_joint(moby, (s32)pvars, 4, 11, 0.25f);
                }
                if (anim_frame_reached(moby, 30.0f) != 0) {
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                }
            } else if (moby->prev_seq == 4) {
                side_fighter_sweep_hits(moby, pvars);
                if (anim_frame_reached(moby, 35.0f) != 0) {
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                }
            }
            break;
        case 2:
            side_fighter_face_attack_dir(moby, pvars);
            if (dir != 0) {
                moby->position.x -= (f32)dir * 0.21000001f;
            }
            if (moby->prev_seq == 1 || moby->cur_seq == 10) {
                f32 f = moby_anim_frame_number(moby);
                if (f > 8.0f && f < 24.0f) {
                    axis[0] = 1.0f;
                    axis[2] = 0.0f;
                    axis[1] = 0.0f;
                    vec_set_length(offset, axis, (f32)pvars->dir * -0.09375f);
                    vec_add_ba(jump_pos, &moby->position, offset);
                }
                if (f > 8.0f && f < 16.0f) {
                    approach_eased(&jump_pos[2], raycast_down_height_front(&moby->position, 0, 0, 0.5f) + 3.5f, &pvars->unk_8B4, 0.41666669f, 0.20833334f, 0.4375f);
                }
                if (f == 16.0f) {
                    pvars->unk_8B4 = 0.0f;
                    if (pvars->unk_8DC != 0 && moby->cur_seq != 10) {
                        moby_anim_blend(moby, 10, 16, 0);
                    }
                }
                if (f > 16.0f && f < 24.0f) {
                    approach_eased(&jump_pos[2], raycast_down_height_front(&moby->position, 0, 0, 0.5f), &pvars->unk_8B4, 0.036458332f, 0.21875f, 0.4375f);
                }
                if (f > 8.0f && f < 24.0f) {
                    vec_sub_ab(delta, jump_pos, &moby->position);
                    *(vu0_q *)&moby->position = *(vu0_q *)jump_pos;
                }
                if (moby->prev_seq == 1 && anim_frame_reached(moby, 26.0f) != 0) {
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                } else if (moby->prev_seq == 10 && anim_frame_reached(moby, 30.0f) != 0) {
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                }
            }
            break;
        case 7:
            side_fighter_face_attack_dir(moby, pvars);
            side_fighter_sweep_hits(moby, pvars);
            if (moby->prev_seq == 1 || moby->cur_seq == 10) {
                f32 f = moby_anim_frame_number(moby);
                if (f > 8.0f && f < 24.0f) {
                    f32 z = 0.0f;
                    axis[0] = 1.0f;
                    axis[2] = z;
                    axis[1] = z;
                    vec_set_length(offset, axis, z);
                    vec_add_ba(jump_pos, &moby->position, offset);
                }
                if (f > 8.0f && f < 16.0f) {
                    approach_eased(&jump_pos[2], raycast_down_height_front(&moby->position, 0, 0, 0.5f) + 3.5f, &pvars->unk_8B4, 0.41666669f, 0.20833334f, 0.4375f);
                }
                if (f == 16.0f) {
                    pvars->unk_8B4 = 0.0f;
                    if (pvars->unk_8DC != 0 && moby->cur_seq != 10) {
                        moby_anim_blend(moby, 10, 16, 0);
                    }
                }
                if (f > 16.0f && f < 24.0f) {
                    approach_eased(&jump_pos[2], raycast_down_height_front(&moby->position, 0, 0, 0.5f), &pvars->unk_8B4, 0.036458332f, 0.21875f, 0.4375f);
                }
                if (f > 8.0f && f < 24.0f) {
                    vec_sub_ab(delta, jump_pos, &moby->position);
                    *(vu0_q *)&moby->position = *(vu0_q *)jump_pos;
                }
                if (moby->prev_seq == 1 && anim_frame_reached(moby, 26.0f) != 0) {
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                } else if (moby->prev_seq == 10 && anim_frame_reached(moby, 30.0f) != 0) {
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                }
            }
            break;
        }
    }
    side_fighter_end_frame(moby);
}
/* localdecomp:end func_L24_00356168 */

/* localdecomp:start func_L24_003572D8 */
#include "vu0.h"
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
__asm__(".extern D_L24_001DD594, 4");
extern s32 side_fighter_trail_length;

/* Sweeps the fighter's weapon for hits: casts collision lines carrying damage from joint 0 to
   joint 1, to four directions blended toward the previous trail point, and to that trail point. */
void side_fighter_sweep_hits(struct Moby *moby, struct SideFighterVars *pvars) {
    f32 base[4];
    f32 tip[4];
    f32 push[4];
    u8 damage_info[0x30];
    f32 to_tip[4];
    f32 out[4];
    f32 to_prev[4];
    s32 prev_index;
    s32 trail_length;
    s32 t;

    moby_point_position(moby, 0, base);
    moby_point_position(moby, 1, tip);
    trail_length = side_fighter_trail_length;
    t = trail_length - 2;
    prev_index = (pvars->unk_8B0 + t) % trail_length;
    vec_sub_ab(push, (u8 *)pvars->unk_2A0 + pvars->unk_8B0 * 16, (u8 *)pvars->unk_2A0 + prev_index * 16);
    vec_set_length(push, push, 2.5f);
    push[2] = 1.0f;
    push[3] = 5627.9248f;
    damage_info_fill(damage_info, moby, 0x10000, 10.0f, push);
    damage_info[0x18] = 0;
    damage_info[0x19] = 1;
    ((struct FireballDamage *)damage_info)->oclass = moby->oclass;
    coll_line(base, tip, 9, moby, damage_info);
    vec_sub_ab(to_prev, (u8 *)pvars->unk_2A0 + prev_index * 16, &moby->position);
    vec_sub_ab(to_tip, tip, &moby->position);
    dir_turn_towards(out, to_prev, to_tip, 0, 0.2f);
    vec_add_ab(out, out, &moby->position);
    coll_line(base, out, 9, moby, damage_info);
    dir_turn_towards(out, to_prev, to_tip, 0, 0.4f);
    vec_add_ab(out, out, &moby->position);
    coll_line(base, out, 9, moby, damage_info);
    dir_turn_towards(out, to_prev, to_tip, 0, 0.6f);
    vec_add_ab(out, out, &moby->position);
    coll_line(base, out, 9, moby, damage_info);
    dir_turn_towards(out, to_prev, to_tip, 0, 0.8f);
    vec_add_ba(out, out, &moby->position);
    coll_line(base, out, 9, moby, damage_info);
    coll_line(base, (u8 *)pvars->unk_2A0 + prev_index * 16, 9, moby, damage_info);
}
/* localdecomp:end func_L24_003572D8 */

/* localdecomp:start func_L24_00357588 */
extern void ball_damage_pushed(struct Moby *, u8 *, s32, s32, s32, s32, f32, f32, f32);

/* Applies a damaging sphere at one of the moby's joints, with the given damage and radius. */
void side_fighter_hit_at_joint(struct Moby *moby, s32 pvars, s32 joint, s32 damage, f32 radius) {
    u8 pos[16];

    moby_point_position(moby, joint, pos);
    ball_damage_pushed(moby, pos, 0x10000, 0, 1, 0, radius, (f32)damage, 1.0f);
}
/* localdecomp:end func_L24_00357588 */

/* localdecomp:start func_L24_00357600 */
/* Sets the fighter's beam and trail colors in its pvars. */
void side_fighter_set_trail_colors(struct Moby *moby) {
    struct SideFighterVars *pvars = moby->pvar;
    pvars->unk_8C0 = 0x7F96006B;
    pvars->unk_8C4 = 0x6FFFFFFF;
    pvars->color1 = 0x2096006B;
    pvars->tex = 0x450030;
}
/* localdecomp:end func_L24_00357600 */

/* localdecomp:start func_L24_00357638 */
#include "vu0.h"
extern s32 side_fighter_square_move_step;
extern s32 side_fighter_square_move_timer;
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void side_fighter_set_trail_colors(struct Moby *);

/* Initializes the fighter: clears the first special-move input, saves the home position, sets
   its damage and movement settings, gives it 100 health if none is set, and enters state 1.
   Returns 0. */
s32 side_fighter_init(struct Moby *moby) {
    struct SideFighterVars *pvars = moby->pvar;

    moby->scale = moby->pclass->scale * 0.9f;
    side_fighter_square_move_step = 0;
    side_fighter_square_move_timer = 0;
    side_fighter_square_move_ready = 0;
    *(vu0_q *)&pvars->start_position = *(vu0_q *)&moby->position;
    pvars->reaction.state = 9;
    pvars->reaction.behavior = 3;
    pvars->reaction.heavy_hit_share = 0.5f;
    pvars->walker.clearance = 0.5f;
    pvars->reaction.light_hit_share = 0.01f;
    pvars->reaction.light_hit_sequence = 8;
    pvars->reaction.death_sequence = 9;
    *(s32 *)&pvars->reaction.special_scale = 0;
    pvars->walker.radius = 0.7f;
    pvars->walker.step_up = 0.5f;
    pvars->walker.step_down = 1.0f;
    pvars->walker.max_slope = 0.7853982f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.0039200001f;
    walker_set_params(moby, 0.004f, 0.16000001f, 0.010053097f, 0.25132742f);
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 100;
        pvars->damage.health = 100.0f;
    }
    pvars->damage.hit_sound = 0;
    pvars->damage.aim_height = 2.0f;
    side_fighter_set_trail_colors(moby);
    pvars->unk_8E4 = -1;
    moby_set_state(moby, 1, 0);
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L24_00357638 */

/* localdecomp:start func_L24_003577D0 */
#include "vu0.h"
extern void moby_joint_matrix(void *, s32, void *);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
__asm__(".extern D_L24_001DD598, 4");
__asm__(".extern D_L24_001DD59C, 4");
__asm__(".extern D_L24_001DD5A0, 4");
__asm__(".extern D_L24_001DD5A4, 4");
__asm__(".extern D_L24_001DD5A8, 4");
__asm__(".extern D_L24_001DD5AC, 4");
__asm__(".extern D_L24_001DD5B0, 4");
__asm__(".extern D_L24_001DD5B4, 4");
extern u32 side_fighter_joint6_glow_color;
extern f32 side_fighter_joint6_glow_size;
extern f32 side_fighter_joint6_glow_offset;
extern u32 side_fighter_joint7_glow_color;
extern f32 side_fighter_joint7_glow_size;
extern f32 side_fighter_joint7_glow_offset;
extern u32 side_fighter_joint5_glow_color;
extern f32 side_fighter_joint5_glow_size;

/* Draw callback that puts a glow sprite at joint 5 and at points offset from joints 6 and 7,
   scaled with the moby. */
void side_fighter_draw_glows(struct Moby *moby) {
    f32 pos_a[4];
    f32 pos_b[4];
    f32 pos_c[4];
    f32 mtx_b[16];
    f32 mtx_c[16];
    f32 scale;

    moby_point_position(moby, 5, pos_a);
    moby_joint_matrix(moby, 6, mtx_b);
    moby_joint_matrix(moby, 7, mtx_c);
    vec_set_length(pos_b, mtx_b, side_fighter_joint6_glow_offset);
    vec_add_ab(pos_b, pos_b, &mtx_b[12]);
    vec_set_length(pos_c, mtx_c, side_fighter_joint7_glow_offset);
    vec_add_ab(pos_c, pos_c, &mtx_c[12]);
    scale = moby->scale / moby->pclass->scale;
    fx_billboard(pos_a, 0xB, side_fighter_joint5_glow_color, 1, scale * side_fighter_joint5_glow_size, 0.08f, 0.0f);
    fx_billboard(pos_b, 0xB, side_fighter_joint6_glow_color, 1, scale * side_fighter_joint6_glow_size, 0.08f, 0.0f);
    fx_billboard(pos_c, 0xB, side_fighter_joint7_glow_color, 1, scale * side_fighter_joint7_glow_size, 0.08f, 0.0f);
}
/* localdecomp:end func_L24_003577D0 */

/* localdecomp:start func_L24_00357930 */
#include "vu0.h"
extern void fx_beam(void *, void *, u32, s32, u32, u32, u32, u32, f32, f32, f32);
extern void fx_trail(void *, s32, void *, void *, s32, s32, f32, s32, s32, s32);
__asm__(".extern D_L24_001DD590, 4");
__asm__(".extern D_L24_001DD594, 4");
extern u32 side_fighter_beam_texture;

typedef struct {
    /* 0x000 */ u8 pad_00[0x8A0];
    /* 0x8A0 */ vu0_q unk_8A0;
} SideFighterResetPositionVars;


/* Draw callback that draws two layered scrolling beams between joints 0 and 1 and between joints
   2 and 3, then the trail built from the recorded points. */
void side_fighter_draw_beams(struct Moby *moby) {
    struct SideFighterVars *pvars = moby->pvar;
    f32 joint0[4];
    f32 joint2[4];
    f32 joint1[4];
    f32 joint3[4];
    f32 joint_matrix[16];
    f32 end_offset[4];
    f32 scroll;
    u8 *trail_ends;

    scroll = pvars->scroll - 0.1f;
    pvars->scroll = scroll;
    if (scroll <= -8.0f) {
        pvars->scroll = scroll + 8.0f;
    }
    moby_point_position(moby, 0, joint0);
    moby_point_position(moby, 2, joint2);
    moby_point_position(moby, 1, joint1);
    moby_point_position(moby, 3, joint3);
    trail_ends = &pvars->unk_6A0;
    moby_joint_matrix(moby, 1, joint_matrix);
    *(vu0_q *)end_offset = *(vu0_q *)joint_matrix;
    vec_set_length(end_offset, end_offset, -2.25f);
    *(vu0_q *)&pvars->unk_6B0 = *(vu0_q *)end_offset;
    pvars->unk_6B0.w = 1.0f;
    *(vu0_q *)end_offset = *(vu0_q *)joint_matrix;
    vec_set_length(end_offset, end_offset, 0.45f);
    *(vu0_q *)&pvars->unk_6A0 = *(vu0_q *)end_offset;
    pvars->unk_6A0.w = 1.0f;
    fx_beam(joint0, joint1, side_fighter_beam_texture, 1, pvars->unk_8C0, pvars->unk_8C0, pvars->unk_8C0, pvars->unk_8C0, 0.08f, 0.75f, pvars->scroll);
    fx_beam(joint2, joint3, side_fighter_beam_texture, 1, pvars->unk_8C0, pvars->unk_8C0, pvars->unk_8C0, pvars->unk_8C0, 0.08f, 0.75f, pvars->scroll);
    fx_beam(joint0, joint1, side_fighter_beam_texture, 1, pvars->unk_8C4, pvars->unk_8C4, pvars->unk_8C4, pvars->unk_8C4, 0.035f, 0.75f, pvars->scroll);
    fx_beam(joint2, joint3, side_fighter_beam_texture, 1, pvars->unk_8C4, pvars->unk_8C4, pvars->unk_8C4, pvars->unk_8C4, 0.035f, 0.75f, pvars->scroll);
    fx_trail(trail_ends, side_fighter_trail_length, pvars->unk_2A0, pvars->unk_4A0, pvars->unk_8B0, pvars->steps, pvars->color0, pvars->color1, pvars->tex, 5);
}
/* localdecomp:end func_L24_00357930 */

/* localdecomp:start func_L24_00357BB0 */
/* Moves the moby back to the home position saved in its pvars. */
void side_fighter_reset_position(struct Moby *moby) {
    *(vu0_q *)&moby->position = ((SideFighterResetPositionVars *)moby->pvar)->unk_8A0;
}
/* localdecomp:end func_L24_00357BB0 */

/* localdecomp:start func_L24_00357BC0 */
#include "vu0.h"
extern void matrix_from_angles_xyz(void *, void *);
__asm__(".extern D_L24_001DD594, 4");

/* Appends the current joint 1 position to the trail history ring, first adding a midpoint curved
   around the moby once the fighter has existed for two frames. */
void side_fighter_update_trail(void *moby_arg) {
    struct Moby *moby = moby_arg;
    struct SideFighterVars *pvars = moby->pvar;
    f32 tip[4];
    f32 joint_matrix[16];
    s32 angles[4];
    f32 to_tip[4];
    f32 to_prev[4];
    f32 mid[4];
    s32 prev_index;
    s32 n;
    s32 t;

    pvars->color0 = 0.0f;
    moby_point_position(moby, 1, tip);
    moby_joint_matrix(moby, 1, joint_matrix);
    if (pvars->color0 == 0.0f) {
        s32 n = side_fighter_trail_length;
        pvars->unk_8B0 = (pvars->unk_8B0 + 1) % n;
        if (pvars->steps < n) {
            pvars->steps = pvars->steps + 1;
        }
    }
    angles[0] = 0;
    angles[1] = 0;
    angles[2] = 0;
    angles[3] = 0;
    if (pvars->unk_8BC >= 2) {
        n = side_fighter_trail_length;
        t = n - 1;
        prev_index = (pvars->unk_8B0 + t) % n;
        vec_sub_ab(to_tip, tip, &moby->position);
        vec_sub_ba(to_prev, (u8 *)pvars->unk_2A0 + prev_index * 16, &moby->position);
        dir_turn_towards(mid, to_prev, to_tip, 0, 0.5f);
        matrix_from_angles_xyz((u8 *)pvars->unk_4A0 + pvars->unk_8B0 * 16, angles);
        vec_add_ba((u8 *)pvars->unk_2A0 + pvars->unk_8B0 * 16, mid, &moby->position);
        pvars->unk_8B0 = (pvars->unk_8B0 + 1) % side_fighter_trail_length;
    }
    matrix_from_angles_xyz((u8 *)pvars->unk_4A0 + pvars->unk_8B0 * 16, angles);
    ((vu0_q *)pvars->unk_2A0)[pvars->unk_8B0] = *(vu0_q *)tip;
}
/* localdecomp:end func_L24_00357BC0 */

/* localdecomp:start func_L24_00357D50 */
#include "vu0.h"
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Spawns four sparks around joint 7, scattered and drifting along the moby's forward axis. */
void side_fighter_spawn_block_sparks(struct Moby *moby) {
    f32 velocity[4];
    f32 pos[4];
    f32 forward[4];
    f32 size;
    s32 sparks_left;
    s32 spin;

    sparks_left = 3;
    do {
        moby_point_position(moby, 7, pos);
        sparks_left--;
        pos[0] += rand_range(-0.15f, 0.15f);
        pos[1] += rand_range(-0.15f, 0.15f);
        pos[2] += rand_range(-0.15f, 0.15f);
        *(vu0_q *)forward = *(vu0_q *)&moby->matrix[0];
        vec_set_length(forward, forward, 0.5f);
        vec_add_ab(pos, pos, forward);
        *(vu0_q *)velocity = *(vu0_q *)&moby->matrix[0];
        velocity[0] += rand_range(-0.07f, 0.07f);
        velocity[1] += rand_range(-0.07f, 0.07f);
        velocity[2] += rand_range(0.0f, 0.3f);
        vec_set_length(velocity, velocity, rand_range(0.05f, 0.2f));
        size = rand_range(0.15f, 0.3f);
        spin = rand_below(2);
        if (spin == 0)
            spin = spin - 1;
        particle_spawn_sparkle(pos, 0x96, 0x7F007FFF, 0, spin, velocity, size * 0.1f, size, 0.0028800003f, 0);
    } while (sparks_left >= 0);
}
/* localdecomp:end func_L24_00357D50 */

/* localdecomp:start func_L24_00357F70 */
#include "vu0.h"
extern void moby_get_reaction_values(void *, s32, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, u8 *);
extern s32 moby_pick_reaction_sequence(void *, s32, s32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, u8 *);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 side_fighter_is_blocking(void *);
extern void side_fighter_spawn_block_sparks(struct Moby *);
extern f32 vec_moby_space_z(void *, void *, s32);
extern void gravity_direction(void *, void *, s32);
extern void vec_pack_scaled_bytes(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(f32 *, void *, f32);
extern void steer_reaction_direction(void *, void *, void *, f32, f32, f32);
extern f32 vec_length_xy(void *);
extern void set_vector_length_xy(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 level_custom_gravity;

/* Starts a hit reaction of the given strength: picks and plays a hurt, knockdown or death
   animation and sets the knockback velocity and timing in the record. Returns 1 if a reaction
   started, 0 if none is available. */
s32 hit_reaction_start(void *moby_arg, void *record, void *push, s32 level, s32 anim) {
    struct Moby *moby = moby_arg;
    struct HitReactionStartKnockback *knockback = record;
    f32 *dir = push;
    f32 *t;
    s32 started;
    s32 found_anim;
    f32 x0;
    f32 x1;
    f32 x2;
    f32 x3;
    f32 x4;
    f32 x5;
    f32 x6;
    u8 tmp[16];
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    f32 k;
    f32 k2;

    t = ((struct HitReactionStartVars *)moby->pvar)->unk_1C;
    if (anim != -1) {
        found_anim = anim;
    }
    x2 = knockback->unk_24;
    x3 = knockback->unk_28;
    x0 = knockback->unk_1C;
    x1 = knockback->unk_20;
    x6 = knockback->unk_2C;
    if (t != 0) {
        knockback->unk_30 = *t;
        knockback->unk_34 = *t;
    }
    knockback->unk_14 = 0;
    started = 1;
    switch (level) {
    default:
    case 1:
        started = 0;
        knockback->unk_07 = 0xFF;
        break;
    case 2:
        knockback->unk_07 = 0xFF;
        if (anim != -1) {
            moby_get_reaction_values(moby, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &knockback->start_key);
            moby_anim_blend(moby, anim, knockback->start_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 0, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &knockback->start_key)) {
            moby_anim_blend(moby, found_anim, knockback->start_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 1, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &knockback->start_key)) {
        } else if (knockback->unk_11 != 0xFF) {
            x0 *= 0.5f;
            x1 *= 0.5f;
            x4 = (s8)knockback->unk_6C;
            x5 = (s8)knockback->unk_6D;
            moby_anim_blend(moby, knockback->unk_11, knockback->start_key, 2);
            moby->anim_time = moby->anim_step;
        } else {
            started = 0;
        }
        break;
    case 3:
        knockback->unk_07 = 0xFF;
        if (anim != -1) {
            moby_get_reaction_values(moby, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &knockback->start_key2);
            moby_anim_blend(moby, anim, knockback->start_key2, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 1, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &knockback->start_key2)) {
            moby_anim_blend(moby, found_anim, knockback->start_key2, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 0, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &knockback->start_key2)) {
            moby_anim_blend(moby, found_anim, knockback->start_key2, 2);
            moby->anim_time = moby->anim_step;
        } else if (knockback->unk_12 != 0xFF) {
            x0 *= 0.75f;
            x1 *= 0.75f;
            x4 = (s8)knockback->unk_6E;
            x5 = (s8)knockback->unk_6F;
            moby_anim_blend(moby, knockback->unk_12, knockback->start_key2, 2);
            moby->anim_time = moby->anim_step;
        } else {
            started = 0;
        }
        break;
    case 4:
        knockback->unk_07 = 0xFF;
        knockback->unk_38 |= 1;
        moby->collision = 0;
        moby->mode_flags &= ~0x1000;
        if (anim != -1) {
            moby_get_reaction_values(moby, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &knockback->start_key3);
            moby_anim_blend(moby, found_anim, knockback->start_key3, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 3, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &knockback->start_key3)) {
            moby_anim_blend(moby, found_anim, knockback->start_key3, 2);
            moby->anim_time = moby->anim_step;
        } else if (knockback->unk_16 != 0xFF) {
            x4 = (s8)knockback->unk_72;
            x5 = (s8)knockback->unk_73;
            moby_anim_blend(moby, knockback->unk_16, knockback->start_key3, 2);
            moby->anim_time = moby->anim_step;
        } else {
            started = 0;
        }
        break;
    case 6:
        started = 0;
        break;
    case 5:
        knockback->unk_07 = 0xFF;
        knockback->unk_38 |= 2;
        moby->collision = 0;
        moby->mode_flags &= ~0x1000;
        if (anim != -1) {
            moby_get_reaction_values(moby, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, tmp);
            moby_anim_blend(moby, found_anim, 0, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 4, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, tmp)) {
            moby_anim_blend(moby, found_anim, 0, 2);
            moby->anim_time = moby->anim_step;
        } else if (knockback->unk_17 != 0xFF) {
            x0 *= 1.5f;
            x1 *= 1.5f;
            x4 = (s8)knockback->unk_72;
            x5 = (s8)knockback->unk_73;
            moby_anim_blend(moby, knockback->unk_17, 0, 2);
            moby->anim_time = moby->anim_step;
        } else {
            started = 0;
        }
        knockback->unk_90 = 0.12566371f;
        knockback->unk_94 = 0.50265485f;
        break;
    }
    if (side_fighter_is_blocking(moby) == 0) {
        moby_hit_flash_start_front(moby, knockback);
    } else {
        side_fighter_spawn_block_sparks(moby);
    }
    if (started != 0) {
    if (level != 1) {
        if (level_custom_gravity != 0) {
            k = vec_moby_space_z(moby, dir, 0);
            if (k < 1.0f) {
                k = 1.0f;
            }
            gravity_direction(&moby->position, v30, 0);
            vec_set_length(v50, dir, -1.0f);
            vec_pack_scaled_bytes(v50, &knockback->angle);
            k2 = vec3_dot(v30, dir);
            vec_set_length(v40, v30, k2);
            vec_sub_ab(dir, dir, v40);
            if (vec_length(dir) < 1.0f) {
                vec_set_length(dir, dir, 1.0f);
            }
            vec_scale((&knockback->unk_80), dir, x0);
            vec_set_length(v40, v30, -x1 * k);
            vec_add_ab(&knockback->unk_80, &knockback->unk_80, v40);
        } else {
            steer_reaction_direction(moby, dir, dir, 5.0f, 0.7853982f, 4.0f);
            if (vec_length_xy(dir) < 1.0f) {
                set_vector_length_xy(dir, dir, 1.0f);
            }
            if (dir[2] < 1.0f) {
                dir[2] = 1.0f;
            }
            knockback->unk_80 = dir[0] * x0;
            knockback->unk_84 = dir[1] * x0;
            knockback->unk_88 = dir[2] * x1;
            knockback->angle = angle_add(fast_atan2(dir[0], dir[1]), 3.14159f);
        }
        if (knockback->unk_76 != 0 && level < 4) {
            knockback->unk_4C = 0.0f;
            knockback->unk_50 = 0.0f;
            knockback->unk_54 = -1.0f;
            knockback->unk_60 = -1.0f;
        } else {
            knockback->unk_54 = x4;
            knockback->unk_60 = x5;
            knockback->unk_4C = x2;
            knockback->unk_50 = x3;
            knockback->unk_2C = x6;
        }
    }
    return 1;
    }
    return 0;
}
/* localdecomp:end func_L24_00357F70 */

/* localdecomp:start func_L24_00358860 */
#include "vu0.h"
__asm__(".extern D_L24_001DF51C, 4");
extern u8 *moby_array;
extern s32 frame_counter;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_museum[];
extern u8 hero_position[];
extern void moby_colour_pulse_update(void *, void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern f32 moby_hit_damage(void *, void *);
extern void moby_bangles_break_by_health(void *, void *, void *);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern s32 hit_reaction_start(void *, void *, void *, s32, s32);

/* Takes any queued damage: subtracts it from health, grades the hit, and starts the matching hit
   reaction. When blocking is set the damage is scaled and the hit is graded as blocked (6).
   Returns the hit level, 0 if nothing reacts. */
s32 side_fighter_take_hit(struct Moby *moby, struct SideFighterTakeRecord *knockback, s32 blocking) {
    s32 level = 0;
    struct SideFighterVars *pvars;
    struct SideFighterTakeHealth *health;
    u8 *t21;
    struct MobyHit *damage;
    f32 amount;
    f32 raw_amount;
    f32 flinch_threshold;
    s32 repeat_ticks;
    f32 push[4];

    if (!(moby->mode_flags & 0x20)) {
        return 0;
    }
    pvars = moby->pvar;
    health = pvars->health;
    t21 = pvars->unk_20;
    if (knockback == 0) {
        return 0;
    }
    if (health == 0) {
        return 0;
    }
    moby_colour_pulse_update(moby, knockback);
    raw_amount = 0.0f;
    damage = damage_queue_get(moby, 0x10000, 0);
    if (timer_tick_short(health->unk_06) == 0) {
        damage = 0;
    }
    if (damage != 0) {
        raw_amount = damage->damage;
        if (knockback->unk_A8 != 0.0f && damage->attacker != 0
            && moby->oclass == damage->attacker->oclass) {
            damage->damage = raw_amount * knockback->unk_A8;
        }
        if (blocking != 0) {
            damage->damage = damage->damage * knockback->unk_AC;
        }
    }
    amount = moby_hit_damage(moby, damage);
    moby->hit = 0xFF;
    health->health = health->health - amount;
    if (t21 != 0) {
        moby_bangles_break_by_health(moby, t21, health);
    }
    if ((blocking == 0 || damage == 0) && amount == 0.0f) {
        return 0;
    }
    knockback->unk_70 = -1;
    if (damage != 0 && damage->attacker != 0) {
        knockback->unk_70 = ((u8 *)damage->attacker - moby_array) >> 8;
    }
    {
        s32 ix = health->unk_17;
        f32 k = ((struct WeaponRow *)(item_weapon_rows[ix] * 0xF0 + (u8 *)weapon_table_museum))->shots_per_second;
        repeat_ticks = 300;
        flinch_threshold = (f32)(s16)health->unk_04 * knockback->unk_58;
        if (flinch_threshold <= amount * k) {
            repeat_ticks = 90;
        }
    }
    if (knockback->unk_77 == 0 && (repeat_ticks * 5 + 2) / 6 < abs_asm(frame_counter - knockback->unk_44) && amount < flinch_threshold) {
        amount = flinch_threshold;
    }
    if (health->health <= 0.0f) {
        level = 4;
    } else if ((f32)(s16)health->unk_04 * knockback->unk_5C <= amount) {
        level = 3;
    } else if ((f32)(s16)health->unk_04 * knockback->unk_58 <= amount) {
        level = 2;
    } else if (amount != 0.0f && knockback->unk_77 == 0 && damage != 0 && damage->attacker != 0
               && damage->attacker->oclass == 0x47) {
        level = 2;
    } else if (raw_amount != 0.0f) {
        level = 1;
    }
    if (blocking != 0 && (u32)(level - 1) <= 2) {
        level = 6;
    }
    if (level >= 2 && damage != 0 && health->unk_17 == 9) {
        f32 f = moby_vec_horizontal_length(moby, &damage->momentum, 0);
        vec_sub_ab(&damage->momentum, &moby->position, hero_position);
        moby_vec_set_horizontal_length(moby, &damage->momentum, &damage->momentum, 0, f);
    }
    if (level == 0) {
        return 0;
    }
    if (knockback->unk_38 & 3) {
        return 0;
    }
    if (moby->behavior == knockback->substate && level < 4) {
        if (knockback->unk_75 != 0) {
            return 0;
        }
        if (knockback->unk_1A < 2) {
            return 0;
        }
    }
    if (damage != 0 && (damage->pushed & 1)) {
        *(vu0_q *)push = *(vu0_q *)&damage->momentum;
    } else {
        vec_scale(push, moby->matrix, -1.0f);
        push[2] = 1.0f;
        push[3] = 5627.925f;
    }
    if (hit_reaction_start(moby, knockback, push, level, -1) != 0) {
        knockback->unk_44 = frame_counter;
        if (blocking == 0) {
            if (knockback->substate != 0xFF && knockback->substate != 0) {
                moby_set_state(moby, knockback->state, knockback->substate);
            } else if (knockback->state != 0xFF && knockback->state != 0) {
                moby_set_state(moby, knockback->state, -1);
            }
        }
        knockback->unk_1A = 0;
    }
    return level;
}
/* localdecomp:end func_L24_00358860 */

/* localdecomp:start func_L24_00358D10 */
/* from rac2-decomp's func_00312B58, renamed (constants adapted) */
s32 side_fighter_is_blocking(void *p)
{
    return *((u8 *)p + 0x20) == 8;
}
/* localdecomp:end func_L24_00358D10 */

/* localdecomp:start func_L24_00358D20 */
extern s32 side_fighter_take_hit(struct Moby *, struct SideFighterTakeRecord *, s32);

/* Runs the damage check for the fighter with the record at pvars +0x160, flagged as blocking
   when the fighter is in its block state. Always returns 0. */
s32 side_fighter_check_hits(struct Moby *moby) {
    if (side_fighter_is_blocking(moby) != 0) {
        side_fighter_take_hit(moby, (moby->pvar + 0x160), 1);
    } else {
        side_fighter_take_hit(moby, (moby->pvar + 0x160), 0);
    }
    return 0;
}
/* localdecomp:end func_L24_00358D20 */

/* localdecomp:start func_L24_00358D78 */
extern s32 timer_tick(void *);
extern void draw_callback2_add(void *, void *);
extern void side_fighter_draw_beams(struct Moby *);
extern void side_fighter_update_trail(void *);
extern void side_fighter_draw_glows(struct Moby *);
extern s32 side_fighter_cross_move_step;
extern s32 side_fighter_cross_move_timer;
extern s32 side_fighter_circle_move_step;
extern s32 side_fighter_circle_move_timer;

/* End of the fighter's frame: advances its frame counters, resets special-move inputs whose
   timer ran out, updates the trail and queues the beam and glow draws. */
void side_fighter_end_frame(struct Moby *moby) {
    struct SideFighterVars *pvars = moby->pvar;
    if (moby->state_time <= 0xFFFE) {
        moby->state_time = moby->state_time + 1;
    }
    if (pvars->unk_8BC < 10) {
        pvars->unk_8BC = pvars->unk_8BC + 1;
    }
    if (timer_tick(&side_fighter_square_move_timer) != 0) {
        side_fighter_square_move_step = 0;
        side_fighter_square_move_timer = 0;
        side_fighter_square_move_ready = 0;
    }
    if (timer_tick(&side_fighter_cross_move_timer) != 0) {
        side_fighter_cross_move_step = 0;
        side_fighter_cross_move_timer = 0;
        side_fighter_cross_move_ready = 0;
    }
    if (timer_tick(&side_fighter_circle_move_timer) != 0) {
        side_fighter_circle_move_step = 0;
        side_fighter_circle_move_timer = 0;
        side_fighter_circle_move_ready = 0;
    }
    if (pvars->unk_8BC != 0) {
        draw_callback2_add(side_fighter_draw_beams, moby);
        side_fighter_update_trail(moby);
    }
    draw_callback2_add(side_fighter_draw_glows, moby);
}
/* localdecomp:end func_L24_00358D78 */
