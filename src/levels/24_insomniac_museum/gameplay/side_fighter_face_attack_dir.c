#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001df51c.h"
#include "names/variants/levels/24_insomniac_museum/gameplay/side_fighter_face_attack_dir.h"

/* localdecomp:start func_L24_00356100 */
extern f32 angle_approach(void *, void *, f32, f32, f32, f32, s32);
/* Turns the fighter's yaw toward the side it is attacking: half a turn if the stored direction
   (pvars +0x8E0) is positive, otherwise zero. */
void side_fighter_face_attack_dir(u8 *moby, u8 *pvars) {
    if (*(s32 *)(pvars + 0x8E0) > 0) {
        *(f32 *)(pvars + 0x8EC) = 3.1415927f;
    } else {
        *(f32 *)(pvars + 0x8EC) = 0.0f;
    }
    angle_approach(moby + 0xF8, pvars + 0x8E8, *(f32 *)(pvars + 0x8EC), 0.31415927f, 0.31415927f, 0.34906587f, 0);
}
/* localdecomp:end func_L24_00356100 */

/* localdecomp:start func_L24_00356168 */
#include "vu0.h"
typedef struct {
    u8 pad[0x1A0];
    u32 held;
    u32 pressed;
} __attribute__((aligned(16))) Pad_00356168;
extern Pad_00356168 D_001CD0C0;
extern s32 D_L24_002CF5B0[];
extern s32 side_fighter_round_reset_ticks;
/* a button-code sequence: its step and its countdown (`side_fighter_end_frame` counts it down) */
typedef struct {
    s32 step;
    s32 timer;
} SideFighterMoveInput;
extern SideFighterMoveInput side_fighter_square_move_step_00356168;
extern SideFighterMoveInput side_fighter_cross_move_step_00356168;
extern SideFighterMoveInput side_fighter_circle_move_step_00356168;
extern s32 side_fighter_square_move_ready;
extern s32 side_fighter_cross_move_ready;
extern s32 side_fighter_circle_move_ready;
extern s32 side_fighter_init(u8 *);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern s32 side_fighter_check_hits(void *);
extern void moby_remove(void *);
extern void side_fighter_reset_position(u8 *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern f32 angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern s32 anim_frame_reached(void *, f32);
extern void side_fighter_hit_at_joint(u8 *, s32, s32, s32, f32);
extern void side_fighter_face_attack_dir(u8 *, u8 *);
extern void moby_point_position(void *, s32, void *);
extern u8 *galactic_ranger_shot_spawn(u8 *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void side_fighter_sweep_hits(u8 *, u8 *);
extern void vec_set_length(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 approach_eased(f32 *, f32, void *, f32, f32, f32);
extern void side_fighter_end_frame(u8 *);

/* Per-frame update of the player-controlled fighter in a side-view fighting minigame: reads pad
   1 for walking, crouching, jumping, blocking and attacks, detects three motion-input special
   moves, takes hits, and runs the move for the current state. */
void side_fighter_update(u8 *moby) {
    u8 *pvars;
    f32 jump_pos[4];
    f32 delta[4];
    f32 offset[4];
    f32 axis[4];
    s32 dir;
    s32 crouch;
    s32 knockback;
    u32 pressed;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        side_fighter_init(moby);
        moby[0x20] = 1;
    }
    if (*(f32 *)(moby + 0x10) < 273.0f) {
        *(f32 *)(moby + 0x10) = 273.0f;
    }
    if (*(f32 *)(moby + 0x10) > 284.0f) {
        *(f32 *)(moby + 0x10) = 284.0f;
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
        hud_l01_health_gauge_show(0, 0, *(f32 *)(pvars + 0x30) / (f32)*(s16 *)(pvars + 0x34));
        if (side_fighter_round_reset_ticks != 0) {
            side_fighter_reset_position(moby);
            moby_set_state(moby, 1, 0);
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 3);
            }
            *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34);
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            *(s16 *)(pvars + 0x198) = 0;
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
        if (moby[0x95] == 3) {
            knockback = enemy_knockback_update(moby, pvars + 0x160);
            if (moby[0x42] == 9 && (moby[0x60] & 2)) {
                side_fighter_round_reset_ticks = side_fighter_round_reset_ticks + 1;
                side_fighter_reset_position(moby);
                moby_set_state(moby, 1, 0);
                if (moby[0x43] != 0) {
                    moby_anim_blend(moby, 0, 0, 3);
                }
                *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34);
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
                *(s16 *)(pvars + 0x198) = 0;
                return;
            }
            if ((knockback & 2) && *(f32 *)(pvars + 0x30) > 0.0f) {
                moby_set_state(moby, 1, 0);
            }
        }
        switch (moby[0x20]) {
        case 10:
            if (moby_state_entered(moby) != 0 && moby[0x43] != 8) {
                moby_anim_blend(moby, 8, 0, 2);
            }
        case 9:
            if (dir > 0 && side_fighter_cross_move_step_00356168.timer == 0) {
                *(f32 *)(pvars + 0x8EC) = 3.1415927f;
            } else {
                *(f32 *)(pvars + 0x8EC) = 0.0f;
            }
            *(f32 *)(pvars + 0x1C4) = *(f32 *)(pvars + 0x8EC);
            angle_approach(moby + 0xF8, pvars + 0x8E8, *(f32 *)(pvars + 0x8EC), 0.31415927f, 0.31415927f, 0.34906587f, 0);
            break;
        case 1:
            if (dir > 0 && side_fighter_cross_move_step_00356168.timer == 0) {
                *(f32 *)(pvars + 0x8EC) = 3.1415927f;
            } else {
                *(f32 *)(pvars + 0x8EC) = 0.0f;
            }
            angle_approach(moby + 0xF8, pvars + 0x8E8, *(f32 *)(pvars + 0x8EC), 0.31415927f, 0.31415927f, 0.34906587f, 0);
            if (dir != 0 && side_fighter_square_move_step_00356168.timer == 0 && side_fighter_cross_move_step_00356168.timer == 0) {
                if (crouch) {
                    *(f32 *)(moby + 0x48) = 1.0f;
                    if (moby[0x43] != 3) {
                        moby_anim_blend(moby, 3, 0, 5);
                    }
                    *(f32 *)(moby + 0x10) -= (f32)dir * 0.080000006f;
                } else {
                    if (moby[0x43] != 2) {
                        moby_anim_blend(moby, 2, 0, 5);
                    }
                    *(f32 *)(moby + 0x10) -= (f32)dir * 0.20000002f;
                }
            } else if (!crouch) {
                if (moby[0x43] != 0) {
                    moby_anim_blend(moby, 0, 0, 5);
                }
            }
            if (crouch && dir == 0) {
                if (moby[0x42] == 3) {
                    *(f32 *)(moby + 0x48) = 0.0f;
                }
                if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, 5);
                }
            }
            if ((D_001CD0C0.pressed & 0x0020)) {
                *(s32 *)(pvars + 0x8E0) = dir;
                if (moby[0x43] != 4) {
                    moby_anim_blend(moby, 4, 10, 2);
                }
                moby_set_state(moby, 4, -1);
            } else if ((D_001CD0C0.pressed & 0x0080)) {
                *(s32 *)(pvars + 0x8E0) = dir;
                if (moby[0x43] != 7) {
                    moby_anim_blend(moby, 7, 10, 2);
                }
                moby_set_state(moby, 4, -1);
            } else if ((D_001CD0C0.pressed & 0x0040)) {
                *(s32 *)(pvars + 0x8E0) = dir;
                if (moby[0x43] != 11) {
                    moby_anim_blend(moby, 11, 8, 2);
                }
                moby_set_state(moby, 4, -1);
            } else if ((D_001CD0C0.pressed & 0x0010)) {
                *(s32 *)(pvars + 0x8E0) = dir;
                if (moby[0x43] != 5) {
                    moby_anim_blend(moby, 5, 10, 2);
                }
                moby_set_state(moby, 8, -1);
            }
            if ((D_001CD0C0.held & 0x1000)) {
                *(s32 *)(pvars + 0x8E0) = dir;
                *(s32 *)(pvars + 0x8DC) = 0;
                moby_set_state(moby, 2, -1);
                if (moby[0x43] != 1) {
                    moby_anim_blend(moby, 1, 7, 2);
                }
            }
            if (side_fighter_square_move_ready != 0) {
                moby_set_state(moby, 5, -1);
                if (moby[0x43] != 6) {
                    moby_anim_blend(moby, 6, 10, 2);
                }
            }
            if (side_fighter_cross_move_ready != 0) {
                moby_set_state(moby, 6, -1);
                if (moby[0x43] != 11) {
                    moby_anim_blend(moby, 11, 8, 2);
                }
            }
            if (side_fighter_circle_move_ready != 0) {
                moby_set_state(moby, 7, -1);
                if (moby[0x43] != 10) {
                    moby_anim_blend(moby, 10, 7, 2);
                }
            }
            break;
        case 6:
            if (*(s32 *)(pvars + 0x8E0) > 0) {
                *(f32 *)(pvars + 0x8EC) = 3.1415927f;
            } else {
                *(f32 *)(pvars + 0x8EC) = 0.0f;
            }
            if (anim_frame_reached(moby, 19.0f) != 0 && moby[0x42] == 11 && *(u16 *)(moby + 0x96) < 50) {
                moby_anim_blend(moby, 11, 12, 5);
            }
            side_fighter_hit_at_joint(moby, (s32)pvars, 8, 11, 0.3f);
            *(f32 *)(moby + 0x10) += 0.053333338f;
            *(f32 *)(moby + 0x48) = 1.75f;
            if (anim_frame_reached(moby, 30.0f) != 0) {
                *(f32 *)(moby + 0x48) = 1.0f;
                if (moby[0x43] != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 1, -1);
            }
            break;
        case 5:
            side_fighter_face_attack_dir(moby, pvars);
            if (anim_frame_reached(moby, 17.0f) != 0 && moby[0x42] == 6) {
                *(vu0_q *)jump_pos = *(vu0_q *)(moby + 0xC0);
                moby_point_position(moby, 4, delta);
                galactic_ranger_shot_spawn(moby, delta, jump_pos, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 4.0f, 0.65f);
            }
            if (anim_frame_reached(moby, 35.0f) != 0) {
                if (moby[0x43] != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 1, -1);
            }
            break;
        case 8:
            side_fighter_face_attack_dir(moby, pvars);
            if (anim_frame_reached(moby, 30.0f) != 0) {
                if (moby[0x43] != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 1, -1);
            }
            break;
        case 4:
            side_fighter_face_attack_dir(moby, pvars);
            if (moby[0x60] & 2) {
                if (moby[0x43] != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 1, -1);
            }
            if (moby[0x42] == 11) {
                side_fighter_hit_at_joint(moby, (s32)pvars, 8, 11, 0.3f);
                if (anim_frame_reached(moby, 30.0f) != 0) {
                    if (moby[0x43] != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                }
            } else if (moby[0x42] == 7) {
                f32 t = moby_anim_frame_number(moby);
                if (t > 14.0f && t < 18.0f) {
                    side_fighter_hit_at_joint(moby, (s32)pvars, 4, 11, 0.25f);
                }
                if (anim_frame_reached(moby, 30.0f) != 0) {
                    if (moby[0x43] != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                }
            } else if (moby[0x42] == 4) {
                side_fighter_sweep_hits(moby, pvars);
                if (anim_frame_reached(moby, 35.0f) != 0) {
                    if (moby[0x43] != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                }
            }
            break;
        case 2:
            side_fighter_face_attack_dir(moby, pvars);
            if (dir != 0) {
                *(f32 *)(moby + 0x10) -= (f32)dir * 0.21000001f;
            }
            if (moby[0x42] == 1 || moby[0x43] == 10) {
                f32 f = moby_anim_frame_number(moby);
                if (f > 8.0f && f < 24.0f) {
                    axis[0] = 1.0f;
                    axis[2] = 0.0f;
                    axis[1] = 0.0f;
                    vec_set_length(offset, axis, (f32)*(s32 *)(pvars + 0x8E0) * -0.09375f);
                    vec_add_ba(jump_pos, moby + 0x10, offset);
                }
                if (f > 8.0f && f < 16.0f) {
                    approach_eased(&jump_pos[2], raycast_down_height_front(moby + 0x10, 0, 0, 0.5f) + 3.5f, pvars + 0x8B4, 0.41666669f, 0.20833334f, 0.4375f);
                }
                if (f == 16.0f) {
                    *(f32 *)(pvars + 0x8B4) = 0.0f;
                    if (*(s32 *)(pvars + 0x8DC) != 0 && moby[0x43] != 10) {
                        moby_anim_blend(moby, 10, 16, 0);
                    }
                }
                if (f > 16.0f && f < 24.0f) {
                    approach_eased(&jump_pos[2], raycast_down_height_front(moby + 0x10, 0, 0, 0.5f), pvars + 0x8B4, 0.036458332f, 0.21875f, 0.4375f);
                }
                if (f > 8.0f && f < 24.0f) {
                    vec_sub_ab(delta, jump_pos, moby + 0x10);
                    *(vu0_q *)(moby + 0x10) = *(vu0_q *)jump_pos;
                }
                if (moby[0x42] == 1 && anim_frame_reached(moby, 26.0f) != 0) {
                    if (moby[0x43] != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                } else if (moby[0x42] == 10 && anim_frame_reached(moby, 30.0f) != 0) {
                    if (moby[0x43] != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                }
            }
            break;
        case 7:
            side_fighter_face_attack_dir(moby, pvars);
            side_fighter_sweep_hits(moby, pvars);
            if (moby[0x42] == 1 || moby[0x43] == 10) {
                f32 f = moby_anim_frame_number(moby);
                if (f > 8.0f && f < 24.0f) {
                    f32 z = 0.0f;
                    axis[0] = 1.0f;
                    axis[2] = z;
                    axis[1] = z;
                    vec_set_length(offset, axis, z);
                    vec_add_ba(jump_pos, moby + 0x10, offset);
                }
                if (f > 8.0f && f < 16.0f) {
                    approach_eased(&jump_pos[2], raycast_down_height_front(moby + 0x10, 0, 0, 0.5f) + 3.5f, pvars + 0x8B4, 0.41666669f, 0.20833334f, 0.4375f);
                }
                if (f == 16.0f) {
                    *(f32 *)(pvars + 0x8B4) = 0.0f;
                    if (*(s32 *)(pvars + 0x8DC) != 0 && moby[0x43] != 10) {
                        moby_anim_blend(moby, 10, 16, 0);
                    }
                }
                if (f > 16.0f && f < 24.0f) {
                    approach_eased(&jump_pos[2], raycast_down_height_front(moby + 0x10, 0, 0, 0.5f), pvars + 0x8B4, 0.036458332f, 0.21875f, 0.4375f);
                }
                if (f > 8.0f && f < 24.0f) {
                    vec_sub_ab(delta, jump_pos, moby + 0x10);
                    *(vu0_q *)(moby + 0x10) = *(vu0_q *)jump_pos;
                }
                if (moby[0x42] == 1 && anim_frame_reached(moby, 26.0f) != 0) {
                    if (moby[0x43] != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 1, -1);
                } else if (moby[0x42] == 10 && anim_frame_reached(moby, 30.0f) != 0) {
                    if (moby[0x43] != 0) {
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
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
__asm__(".extern D_L24_001DD594, 4");
extern s32 side_fighter_trail_length;

/* Sweeps the fighter's weapon for hits: casts collision lines carrying damage from joint 0 to
   joint 1, to four directions blended toward the previous trail point, and to that trail point. */
void side_fighter_sweep_hits(u8 *moby, u8 *pvars) {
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
    prev_index = (*(s32 *)(pvars + 0x8B0) + t) % trail_length;
    vec_sub_ab(push, pvars + 0x2A0 + *(s32 *)(pvars + 0x8B0) * 16, pvars + 0x2A0 + prev_index * 16);
    vec_set_length(push, push, 2.5f);
    push[2] = 1.0f;
    push[3] = 5627.9248f;
    damage_info_fill(damage_info, moby, 0x10000, 10.0f, push);
    damage_info[0x18] = 0;
    damage_info[0x19] = 1;
    *(u16 *)(damage_info + 0x1A) = *(u16 *)(moby + 0xAA);
    coll_line(base, tip, 9, moby, damage_info);
    vec_sub_ab(to_prev, pvars + 0x2A0 + prev_index * 16, moby + 0x10);
    vec_sub_ab(to_tip, tip, moby + 0x10);
    dir_turn_towards(out, to_prev, to_tip, 0, 0.2f);
    vec_add_ab(out, out, moby + 0x10);
    coll_line(base, out, 9, moby, damage_info);
    dir_turn_towards(out, to_prev, to_tip, 0, 0.4f);
    vec_add_ab(out, out, moby + 0x10);
    coll_line(base, out, 9, moby, damage_info);
    dir_turn_towards(out, to_prev, to_tip, 0, 0.6f);
    vec_add_ab(out, out, moby + 0x10);
    coll_line(base, out, 9, moby, damage_info);
    dir_turn_towards(out, to_prev, to_tip, 0, 0.8f);
    vec_add_ba(out, out, moby + 0x10);
    coll_line(base, out, 9, moby, damage_info);
    coll_line(base, pvars + 0x2A0 + prev_index * 16, 9, moby, damage_info);
}
/* localdecomp:end func_L24_003572D8 */

/* localdecomp:start func_L24_00357588 */
extern void moby_point_position(void *, s32, void *);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);

/* Applies a damaging sphere at one of the moby's joints, with the given damage and radius. */
void side_fighter_hit_at_joint(u8 *moby, s32 pvars, s32 joint, s32 damage, f32 radius) {
    u8 pos[16];

    moby_point_position(moby, joint, pos);
    ball_damage_pushed(moby, pos, 0x10000, 0, 1, 0, radius, (f32)damage, 1.0f);
}
/* localdecomp:end func_L24_00357588 */

/* localdecomp:start func_L24_00357600 */
/* Sets the fighter's beam and trail colors in its pvars (+0x8C0 to +0x8CC). */
void side_fighter_set_trail_colors(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    *(s32 *)(pvars + 0x8C0) = 0x7F96006B;
    *(s32 *)(pvars + 0x8C4) = 0x6FFFFFFF;
    *(s32 *)(pvars + 0x8C8) = 0x2096006B;
    *(s32 *)(pvars + 0x8CC) = 0x450030;
}
/* localdecomp:end func_L24_00357600 */

/* localdecomp:start func_L24_00357638 */
#include "vu0.h"
extern s32 side_fighter_square_move_step;
extern s32 side_fighter_square_move_timer;
extern s32 side_fighter_square_move_ready;
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void side_fighter_set_trail_colors(u8 *);

/* Initializes the fighter: clears the first special-move input, saves the home position, sets
   its damage and movement settings, gives it 100 health if none is set, and enters state 1.
   Returns 0. */
s32 side_fighter_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.9f;
    side_fighter_square_move_step = 0;
    side_fighter_square_move_timer = 0;
    side_fighter_square_move_ready = 0;
    *(vu0_q *)(pvars + 0x8A0) = *(vu0_q *)(moby + 0x10);
    *(u8 *)(pvars + 0x170) = 9;
    *(u8 *)(pvars + 0x1A8) = 3;
    *(f32 *)(pvars + 0x1BC) = 0.5f;
    *(f32 *)(pvars + 0x74) = 0.5f;
    *(f32 *)(pvars + 0x1B8) = 0.01f;
    *(u8 *)(pvars + 0x171) = 8;
    *(u8 *)(pvars + 0x176) = 9;
    *(s32 *)(pvars + 0x20C) = 0;
    *(f32 *)(pvars + 0x70) = 0.7f;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 0.7853982f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.0039200001f;
    walker_set_params(moby, 0.004f, 0.16000001f, 0.010053097f, 0.25132742f);
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 100;
        *(f32 *)(pvars + 0x30) = 100.0f;
    }
    *(u8 *)(pvars + 0x39) = 0;
    *(f32 *)(pvars + 0x40) = 2.0f;
    side_fighter_set_trail_colors(moby);
    *(s32 *)(pvars + 0x8E4) = -1;
    moby_set_state(moby, 1, 0);
    if (*(u8 *)(moby + 0x43) != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L24_00357638 */

/* localdecomp:start func_L24_003577D0 */
#include "vu0.h"
extern void moby_point_position(void *, s32, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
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
void side_fighter_draw_glows(u8 *moby) {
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
    scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    fx_billboard(pos_a, 0xB, side_fighter_joint5_glow_color, 1, scale * side_fighter_joint5_glow_size, 0.08f, 0.0f);
    fx_billboard(pos_b, 0xB, side_fighter_joint6_glow_color, 1, scale * side_fighter_joint6_glow_size, 0.08f, 0.0f);
    fx_billboard(pos_c, 0xB, side_fighter_joint7_glow_color, 1, scale * side_fighter_joint7_glow_size, 0.08f, 0.0f);
}
/* localdecomp:end func_L24_003577D0 */

/* localdecomp:start func_L24_00357930 */
#include "vu0.h"
extern void moby_point_position(void *, s32, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_beam(void *, void *, u32, s32, u32, u32, u32, u32, f32, f32, f32);
extern void fx_trail(void *, s32, void *, void *, s32, s32, f32, s32, s32, s32);
__asm__(".extern D_L24_001DD590, 4");
__asm__(".extern D_L24_001DD594, 4");
extern u32 side_fighter_beam_texture;
extern s32 side_fighter_trail_length;

/* Draw callback that draws two layered scrolling beams between joints 0 and 1 and between joints
   2 and 3, then the trail built from the recorded points. */
void side_fighter_draw_beams(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 joint0[4];
    f32 joint2[4];
    f32 joint1[4];
    f32 joint3[4];
    f32 joint_matrix[16];
    f32 end_offset[4];
    f32 scroll;
    u8 *trail_ends;

    scroll = *(f32 *)(pvars + 0x8B8) - 0.1f;
    *(f32 *)(pvars + 0x8B8) = scroll;
    if (scroll <= -8.0f) {
        *(f32 *)(pvars + 0x8B8) = scroll + 8.0f;
    }
    moby_point_position(moby, 0, joint0);
    moby_point_position(moby, 2, joint2);
    moby_point_position(moby, 1, joint1);
    moby_point_position(moby, 3, joint3);
    trail_ends = pvars + 0x6A0;
    moby_joint_matrix(moby, 1, joint_matrix);
    *(vu0_q *)end_offset = *(vu0_q *)joint_matrix;
    vec_set_length(end_offset, end_offset, -2.25f);
    *(vu0_q *)(pvars + 0x6B0) = *(vu0_q *)end_offset;
    *(f32 *)(pvars + 0x6BC) = 1.0f;
    *(vu0_q *)end_offset = *(vu0_q *)joint_matrix;
    vec_set_length(end_offset, end_offset, 0.45f);
    *(vu0_q *)(pvars + 0x6A0) = *(vu0_q *)end_offset;
    *(f32 *)(pvars + 0x6AC) = 1.0f;
    fx_beam(joint0, joint1, side_fighter_beam_texture, 1, *(u32 *)(pvars + 0x8C0), *(u32 *)(pvars + 0x8C0), *(u32 *)(pvars + 0x8C0), *(u32 *)(pvars + 0x8C0), 0.08f, 0.75f, *(f32 *)(pvars + 0x8B8));
    fx_beam(joint2, joint3, side_fighter_beam_texture, 1, *(u32 *)(pvars + 0x8C0), *(u32 *)(pvars + 0x8C0), *(u32 *)(pvars + 0x8C0), *(u32 *)(pvars + 0x8C0), 0.08f, 0.75f, *(f32 *)(pvars + 0x8B8));
    fx_beam(joint0, joint1, side_fighter_beam_texture, 1, *(u32 *)(pvars + 0x8C4), *(u32 *)(pvars + 0x8C4), *(u32 *)(pvars + 0x8C4), *(u32 *)(pvars + 0x8C4), 0.035f, 0.75f, *(f32 *)(pvars + 0x8B8));
    fx_beam(joint2, joint3, side_fighter_beam_texture, 1, *(u32 *)(pvars + 0x8C4), *(u32 *)(pvars + 0x8C4), *(u32 *)(pvars + 0x8C4), *(u32 *)(pvars + 0x8C4), 0.035f, 0.75f, *(f32 *)(pvars + 0x8B8));
    fx_trail(trail_ends, side_fighter_trail_length, pvars + 0x2A0, pvars + 0x4A0, *(s32 *)(pvars + 0x8B0), *(s32 *)(pvars + 0x8D8), *(f32 *)(pvars + 0x8D0), *(s32 *)(pvars + 0x8C8), *(s32 *)(pvars + 0x8CC), 5);
}
/* localdecomp:end func_L24_00357930 */

/* localdecomp:start func_L24_00357BB0 */
typedef int u128_t __attribute__((mode(TI)));
/* Moves the moby back to the home position saved in its pvars (+0x8A0). */
void side_fighter_reset_position(u8 *moby) {
    *(u128_t *)(moby + 0x10) = *(u128_t *)(*(u8 **)(moby + 0x68) + 0x8A0);
}
/* localdecomp:end func_L24_00357BB0 */

/* localdecomp:start func_L24_00357BC0 */
#include "vu0.h"
extern void moby_point_position(void *, s32, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern void matrix_from_angles_xyz(void *, void *);
__asm__(".extern D_L24_001DD594, 4");
extern s32 side_fighter_trail_length;

/* Appends the current joint 1 position to the trail history ring, first adding a midpoint curved
   around the moby once the fighter has existed for two frames. */
void side_fighter_update_trail(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 tip[4];
    f32 joint_matrix[16];
    s32 angles[4];
    f32 to_tip[4];
    f32 to_prev[4];
    f32 mid[4];
    s32 prev_index;
    s32 n;
    s32 t;

    *(f32 *)(pvars + 0x8D0) = 0.0f;
    moby_point_position(moby, 1, tip);
    moby_joint_matrix(moby, 1, joint_matrix);
    if (*(f32 *)(pvars + 0x8D0) == 0.0f) {
        s32 n = side_fighter_trail_length;
        *(s32 *)(pvars + 0x8B0) = (*(s32 *)(pvars + 0x8B0) + 1) % n;
        if (*(s32 *)(pvars + 0x8D8) < n) {
            *(s32 *)(pvars + 0x8D8) = *(s32 *)(pvars + 0x8D8) + 1;
        }
    }
    angles[0] = 0;
    angles[1] = 0;
    angles[2] = 0;
    angles[3] = 0;
    if (*(s32 *)(pvars + 0x8BC) >= 2) {
        n = side_fighter_trail_length;
        t = n - 1;
        prev_index = (*(s32 *)(pvars + 0x8B0) + t) % n;
        vec_sub_ab(to_tip, tip, moby + 0x10);
        vec_sub_ba(to_prev, pvars + 0x2A0 + prev_index * 16, moby + 0x10);
        dir_turn_towards(mid, to_prev, to_tip, 0, 0.5f);
        matrix_from_angles_xyz(pvars + 0x4A0 + *(s32 *)(pvars + 0x8B0) * 16, angles);
        vec_add_ba(pvars + 0x2A0 + *(s32 *)(pvars + 0x8B0) * 16, mid, moby + 0x10);
        *(s32 *)(pvars + 0x8B0) = (*(s32 *)(pvars + 0x8B0) + 1) % side_fighter_trail_length;
    }
    matrix_from_angles_xyz(pvars + 0x4A0 + *(s32 *)(pvars + 0x8B0) * 16, angles);
    *(vu0_q *)(pvars + 0x2A0 + *(s32 *)(pvars + 0x8B0) * 16) = *(vu0_q *)tip;
}
/* localdecomp:end func_L24_00357BC0 */

/* localdecomp:start func_L24_00357D50 */
#include "vu0.h"
extern void moby_point_position(void *, s32, void *);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Spawns four sparks around joint 7, scattered and drifting along the moby's forward axis. */
void side_fighter_spawn_block_sparks(u8 *moby) {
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
        *(vu0_q *)forward = *(vu0_q *)(moby + 0xC0);
        vec_set_length(forward, forward, 0.5f);
        vec_add_ab(pos, pos, forward);
        *(vu0_q *)velocity = *(vu0_q *)(moby + 0xC0);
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
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 side_fighter_is_blocking(void *);
extern void side_fighter_spawn_block_sparks(u8 *);
extern f32 vec_moby_space_z(void *, void *, s32);
extern void gravity_direction(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec_pack_scaled_bytes(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(f32 *, void *, f32);
extern void fe_func_003C6368(void *, void *, void *, f32, f32, f32);
extern f32 vec_length_xy(void *);
extern void set_vector_length_xy(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 level_custom_gravity;

/* Starts a hit reaction of the given strength: picks and plays a hurt, knockdown or death
   animation and sets the knockback velocity and timing in the record. Returns 1 if a reaction
   started, 0 if none is available. */
s32 hit_reaction_start(void *moby_arg, void *record, void *push, s32 level, s32 anim) {
    u8 *moby = moby_arg;
    u8 *knockback = record;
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

    t = *(f32 **)(*(u8 **)(moby + 0x68) + 0x1C);
    if (anim != -1) {
        found_anim = anim;
    }
    x2 = *(f32 *)(knockback + 0x24);
    x3 = *(f32 *)(knockback + 0x28);
    x0 = *(f32 *)(knockback + 0x1C);
    x1 = *(f32 *)(knockback + 0x20);
    x6 = *(f32 *)(knockback + 0x2C);
    if (t != 0) {
        *(f32 *)(knockback + 0x30) = *t;
        *(f32 *)(knockback + 0x34) = *t;
    }
    knockback[0x14] = 0;
    started = 1;
    switch (level) {
    default:
    case 1:
        started = 0;
        knockback[7] = 0xFF;
        break;
    case 2:
        knockback[7] = 0xFF;
        if (anim != -1) {
            moby_get_reaction_values(moby, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x78);
            moby_anim_blend(moby, anim, knockback[0x78], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (moby_pick_reaction_sequence(moby, 0, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x78)) {
            moby_anim_blend(moby, found_anim, knockback[0x78], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (moby_pick_reaction_sequence(moby, 1, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x78)) {
        } else if (knockback[0x11] != 0xFF) {
            x0 *= 0.5f;
            x1 *= 0.5f;
            x4 = (s8)knockback[0x6C];
            x5 = (s8)knockback[0x6D];
            moby_anim_blend(moby, knockback[0x11], knockback[0x78], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else {
            started = 0;
        }
        break;
    case 3:
        knockback[7] = 0xFF;
        if (anim != -1) {
            moby_get_reaction_values(moby, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x79);
            moby_anim_blend(moby, anim, knockback[0x79], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (moby_pick_reaction_sequence(moby, 1, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x79)) {
            moby_anim_blend(moby, found_anim, knockback[0x79], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (moby_pick_reaction_sequence(moby, 0, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x79)) {
            moby_anim_blend(moby, found_anim, knockback[0x79], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (knockback[0x12] != 0xFF) {
            x0 *= 0.75f;
            x1 *= 0.75f;
            x4 = (s8)knockback[0x6E];
            x5 = (s8)knockback[0x6F];
            moby_anim_blend(moby, knockback[0x12], knockback[0x79], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else {
            started = 0;
        }
        break;
    case 4:
        knockback[7] = 0xFF;
        *(u16 *)(knockback + 0x38) |= 1;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) &= ~0x1000;
        if (anim != -1) {
            moby_get_reaction_values(moby, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x7A);
            moby_anim_blend(moby, found_anim, knockback[0x7A], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (moby_pick_reaction_sequence(moby, 3, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x7A)) {
            moby_anim_blend(moby, found_anim, knockback[0x7A], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (knockback[0x16] != 0xFF) {
            x4 = (s8)knockback[0x72];
            x5 = (s8)knockback[0x73];
            moby_anim_blend(moby, knockback[0x16], knockback[0x7A], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else {
            started = 0;
        }
        break;
    case 6:
        started = 0;
        break;
    case 5:
        knockback[7] = 0xFF;
        *(u16 *)(knockback + 0x38) |= 2;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) &= ~0x1000;
        if (anim != -1) {
            moby_get_reaction_values(moby, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, tmp);
            moby_anim_blend(moby, found_anim, 0, 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (moby_pick_reaction_sequence(moby, 4, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, tmp)) {
            moby_anim_blend(moby, found_anim, 0, 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (knockback[0x17] != 0xFF) {
            x0 *= 1.5f;
            x1 *= 1.5f;
            x4 = (s8)knockback[0x72];
            x5 = (s8)knockback[0x73];
            moby_anim_blend(moby, knockback[0x17], 0, 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else {
            started = 0;
        }
        *(f32 *)(knockback + 0x90) = 0.12566371f;
        *(f32 *)(knockback + 0x94) = 0.50265485f;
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
            gravity_direction(moby + 0x10, v30, 0);
            vec_set_length(v50, dir, -1.0f);
            vec_pack_scaled_bytes(v50, knockback + 0x64);
            k2 = vec3_dot(v30, dir);
            vec_set_length(v40, v30, k2);
            vec_sub_ab(dir, dir, v40);
            if (vec_length(dir) < 1.0f) {
                vec_set_length(dir, dir, 1.0f);
            }
            vec_scale((f32 *)(knockback + 0x80), dir, x0);
            vec_set_length(v40, v30, -x1 * k);
            vec_add_ab(knockback + 0x80, knockback + 0x80, v40);
        } else {
            fe_func_003C6368(moby, dir, dir, 5.0f, 0.7853982f, 4.0f);
            if (vec_length_xy(dir) < 1.0f) {
                set_vector_length_xy(dir, dir, 1.0f);
            }
            if (dir[2] < 1.0f) {
                dir[2] = 1.0f;
            }
            *(f32 *)(knockback + 0x80) = dir[0] * x0;
            *(f32 *)(knockback + 0x84) = dir[1] * x0;
            *(f32 *)(knockback + 0x88) = dir[2] * x1;
            *(f32 *)(knockback + 0x64) = angle_add(fast_atan2(dir[0], dir[1]), 3.14159f);
        }
        if (knockback[0x76] != 0 && level < 4) {
            *(f32 *)(knockback + 0x4C) = 0.0f;
            *(f32 *)(knockback + 0x50) = 0.0f;
            *(f32 *)(knockback + 0x54) = -1.0f;
            *(f32 *)(knockback + 0x60) = -1.0f;
        } else {
            *(f32 *)(knockback + 0x54) = x4;
            *(f32 *)(knockback + 0x60) = x5;
            *(f32 *)(knockback + 0x4C) = x2;
            *(f32 *)(knockback + 0x50) = x3;
            *(f32 *)(knockback + 0x2C) = x6;
        }
    }
    return 1;
    }
    return 0;
}
/* localdecomp:end func_L24_00357F70 */

/* localdecomp:start func_L24_00358860 */
#include "vu0.h"
typedef struct { u8 pad[0x50]; f32 f50; u8 pad2[0x9C]; } SideFighterWeaponRow;
__asm__(".extern D_L24_001DF51C, 4");
extern u8 *moby_array;
extern s32 frame_counter;
extern u8 item_weapon_rows[];
extern SideFighterWeaponRow weapon_table_museum[];
extern u8 hero_position[];
extern void moby_colour_pulse_update(void *, void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern f32 moby_hit_damage(void *, void *);
extern void moby_bangles_break_by_health(void *, void *, void *);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern void vec_scale(f32 *, void *, f32);
extern s32 hit_reaction_start(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Takes any queued damage: subtracts it from health, grades the hit, and starts the matching hit
   reaction. When blocking is set the damage is scaled and the hit is graded as blocked (6).
   Returns the hit level, 0 if nothing reacts. */
s32 side_fighter_take_hit(u8 *moby, u8 *knockback, s32 blocking) {
    s32 level = 0;
    u8 *pvars;
    u8 *health;
    u8 *t21;
    u8 *damage;
    f32 amount;
    f32 raw_amount;
    f32 flinch_threshold;
    s32 repeat_ticks;
    f32 push[4];

    if (!(*(u16 *)(moby + 0x34) & 0x20)) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0x68);
    health = *(u8 **)pvars;
    t21 = *(u8 **)(pvars + 0x20);
    if (knockback == 0) {
        return 0;
    }
    if (health == 0) {
        return 0;
    }
    moby_colour_pulse_update(moby, knockback);
    raw_amount = 0.0f;
    damage = damage_queue_get(moby, 0x10000, 0);
    if (timer_tick_short(health + 6) == 0) {
        damage = 0;
    }
    if (damage != 0) {
        raw_amount = *(f32 *)(damage + 0x2C);
        if (*(f32 *)(knockback + 0xA8) != 0.0f && *(u8 **)(damage + 0x20) != 0
            && *(s16 *)(moby + 0xAA) == *(s16 *)(*(u8 **)(damage + 0x20) + 0xAA)) {
            *(f32 *)(damage + 0x2C) = raw_amount * *(f32 *)(knockback + 0xA8);
        }
        if (blocking != 0) {
            *(f32 *)(damage + 0x2C) = *(f32 *)(damage + 0x2C) * *(f32 *)(knockback + 0xAC);
        }
    }
    amount = moby_hit_damage(moby, damage);
    moby[0xA8] = 0xFF;
    *(f32 *)health = *(f32 *)health - amount;
    if (t21 != 0) {
        moby_bangles_break_by_health(moby, t21, health);
    }
    if ((blocking == 0 || damage == 0) && amount == 0.0f) {
        return 0;
    }
    *(s16 *)(knockback + 0x70) = -1;
    if (damage != 0 && *(u8 **)(damage + 0x20) != 0) {
        *(s16 *)(knockback + 0x70) = (*(u8 **)(damage + 0x20) - moby_array) >> 8;
    }
    {
        s32 ix = health[0x17];
        f32 k = ((SideFighterWeaponRow *)(item_weapon_rows[ix] * 0xF0 + (u8 *)weapon_table_museum))->f50;
        repeat_ticks = 300;
        flinch_threshold = (f32)*(s16 *)(health + 4) * *(f32 *)(knockback + 0x58);
        if (flinch_threshold <= amount * k) {
            repeat_ticks = 90;
        }
    }
    if (knockback[0x77] == 0 && (repeat_ticks * 5 + 2) / 6 < abs_asm(frame_counter - *(s32 *)(knockback + 0x44)) && amount < flinch_threshold) {
        amount = flinch_threshold;
    }
    if (*(f32 *)health <= 0.0f) {
        level = 4;
    } else if ((f32)(s16)*(u16 *)(health + 4) * *(f32 *)(knockback + 0x5C) <= amount) {
        level = 3;
    } else if ((f32)(s16)*(u16 *)(health + 4) * *(f32 *)(knockback + 0x58) <= amount) {
        level = 2;
    } else if (amount != 0.0f && knockback[0x77] == 0 && damage != 0 && *(u8 **)(damage + 0x20) != 0
               && *(s16 *)(*(u8 **)(damage + 0x20) + 0xAA) == 0x47) {
        level = 2;
    } else if (raw_amount != 0.0f) {
        level = 1;
    }
    if (blocking != 0 && (u32)(level - 1) <= 2) {
        level = 6;
    }
    if (level >= 2 && damage != 0 && health[0x17] == 9) {
        f32 f = moby_vec_horizontal_length(moby, damage + 0x10, 0);
        vec_sub_ab(damage + 0x10, moby + 0x10, hero_position);
        moby_vec_set_horizontal_length(moby, damage + 0x10, damage + 0x10, 0, f);
    }
    if (level == 0) {
        return 0;
    }
    if (*(u16 *)(knockback + 0x38) & 3) {
        return 0;
    }
    if (moby[0x95] == knockback[0x48] && level < 4) {
        if (knockback[0x75] != 0) {
            return 0;
        }
        if (knockback[0x1A] < 2) {
            return 0;
        }
    }
    if (damage != 0 && (*(s32 *)(damage + 0x30) & 1)) {
        *(vu0_q *)push = *(vu0_q *)(damage + 0x10);
    } else {
        vec_scale(push, moby + 0xC0, -1.0f);
        push[2] = 1.0f;
        push[3] = 5627.925f;
    }
    if (hit_reaction_start(moby, knockback, push, level, -1) != 0) {
        *(s32 *)(knockback + 0x44) = frame_counter;
        if (blocking == 0) {
            if (knockback[0x48] != 0xFF && knockback[0x48] != 0) {
                moby_set_state(moby, knockback[0x10], knockback[0x48]);
            } else if (knockback[0x10] != 0xFF && knockback[0x10] != 0) {
                moby_set_state(moby, knockback[0x10], -1);
            }
        }
        knockback[0x1A] = 0;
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
extern s32 side_fighter_is_blocking(void *);
extern s32 side_fighter_take_hit(u8 *, u8 *, s32);

/* Runs the damage check for the fighter with the record at pvars +0x160, flagged as blocking
   when the fighter is in its block state. Always returns 0. */
s32 side_fighter_check_hits(void *moby) {
    if (side_fighter_is_blocking(moby) != 0) {
        side_fighter_take_hit(moby, (u8 *)(*(s32 *)((u8 *)moby + 0x68) + 0x160), 1);
    } else {
        side_fighter_take_hit(moby, (u8 *)(*(s32 *)((u8 *)moby + 0x68) + 0x160), 0);
    }
    return 0;
}
/* localdecomp:end func_L24_00358D20 */

/* localdecomp:start func_L24_00358D78 */
extern s32 timer_tick(void *);
extern void draw_callback2_add(void *, void *);
extern void side_fighter_draw_beams(u8 *);
extern void side_fighter_update_trail(void *);
extern void side_fighter_draw_glows(u8 *);
extern s32 side_fighter_square_move_step;
extern s32 side_fighter_square_move_timer;
extern s32 side_fighter_square_move_ready;
extern s32 side_fighter_cross_move_step;
extern s32 side_fighter_cross_move_timer;
extern s32 side_fighter_cross_move_ready;
extern s32 side_fighter_circle_move_step;
extern s32 side_fighter_circle_move_timer;
extern s32 side_fighter_circle_move_ready;

/* End of the fighter's frame: advances its frame counters, resets special-move inputs whose
   timer ran out, updates the trail and queues the beam and glow draws. */
void side_fighter_end_frame(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (*(u16 *)(moby + 0x96) <= 0xFFFE) {
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    }
    if (*(s32 *)(pvars + 0x8BC) < 10) {
        *(s32 *)(pvars + 0x8BC) = *(s32 *)(pvars + 0x8BC) + 1;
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
    if (*(s32 *)(pvars + 0x8BC) != 0) {
        draw_callback2_add(side_fighter_draw_beams, moby);
        side_fighter_update_trail(moby);
    }
    draw_callback2_add(side_fighter_draw_glows, moby);
}
/* localdecomp:end func_L24_00358D78 */
