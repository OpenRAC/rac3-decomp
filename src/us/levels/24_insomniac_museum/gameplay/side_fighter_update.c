#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);

/* localdecomp:start func_L24_00355130 */
#include "vu0.h"
extern SideFighterUpdateView pad_records_us;
extern s32 D_L24_002CF570[];
extern s32 D_L24_001DD5B4_00355130;
extern SideFighterMoveInput D_L24_001E0FF0_00355130;
extern SideFighterMoveInput D_L24_001E1000_00355130;
extern SideFighterMoveInput D_L24_001E1010_00355130;
extern s32 D_L24_001E0FF8_00355130;
extern s32 D_L24_001E1008_00355130;
extern s32 D_L24_001E1018_00355130;
extern s32 side_fighter_init_us(u8 *);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern s32 side_fighter_check_hits(void *);
extern void moby_remove_us(void *);
extern void side_fighter_reset_position(u8 *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 anim_frame_reached_us(void *, f32);
extern void side_fighter_hit_at_joint(u8 *, s32, s32, s32, f32);
extern void side_fighter_face_attack_dir_us(u8 *, struct SideFighterVars *);
extern void moby_point_position_us(void *, s32, void *);
extern u8 *galactic_ranger_shot_spawn(u8 *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void side_fighter_sweep_hits(u8 *, struct SideFighterVars *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void approach_eased_us(f32 *, f32, void *, f32, f32, f32);
extern void side_fighter_end_frame(u8 *);

/* Per-frame update of the player-controlled fighter in a side-view fighting minigame: reads pad 1
   for walking, crouching, jumping, blocking and attacks, detects three motion-input special
   moves, takes hits, and runs the move for the current state. */
void side_fighter_update_us(struct Moby *obj) {
    struct SideFighterVars *s;
    f32 pos[4];
    f32 d[4];
    f32 e[4];
    f32 u[4];
    s32 dir;
    s32 up;
    s32 r;
    u32 pressed;

    s = obj->pvar;
    if (obj->state == 0) {
        side_fighter_init_us(obj);
        obj->state = 1;
    }
    if (obj->position.x < 273.0f) {
        obj->position.x = 273.0f;
    }
    if (obj->position.x > 284.0f) {
        obj->position.x = 284.0f;
    }
    if (D_L24_002CF570[0] == 5) {
        dir = 0;
        if ((pad_records_us.held & 0x2000)) {
            dir = 1;
        }
        if ((pad_records_us.held & 0x8000)) {
            dir = -1;
        }
        up = 0;
        if ((pad_records_us.held & 0x4000)) {
            up = 1;
        }
        hud_l01_health_gauge_show(0, 0, s->damage.health / (f32)s->damage.max_health);
        if (D_L24_001DD5B4_00355130 != 0) {
            side_fighter_reset_position(obj);
            moby_set_state(obj, 1, 0);
            if (obj->cur_seq != 0) {
                moby_anim_blend_us(obj, 0, 0, 4);
            }
            s->damage.health = (f32)s->damage.max_health;
            obj->collision = obj->pclass->collision;
            s->reaction.flags = 0;
            return;
        }
        if (side_fighter_check_hits(obj) != 0) {
            moby_remove_us(obj);
            return;
        }
        pressed = pad_records_us.pressed;
        if (D_L24_001E0FF0_00355130.step == 0) {
            if (pressed & 0x4000) {
                D_L24_001E0FF0_00355130.step = 1;
                D_L24_001E0FF0_00355130.timer = 12;
            }
        } else if (D_L24_001E0FF0_00355130.step == 1) {
            if ((pad_records_us.held & 0x4000) && (pad_records_us.pressed & 0x8000)) {
                D_L24_001E0FF0_00355130.step = 2;
                D_L24_001E0FF0_00355130.timer = 12;
            }
        } else if (D_L24_001E0FF0_00355130.step == 2) {
            if ((pad_records_us.held & 0x8000)) {
                D_L24_001E0FF0_00355130.step = 3;
                D_L24_001E0FF0_00355130.timer = 12;
            }
        }
        if (D_L24_001E0FF0_00355130.step == 3) {
            if ((pad_records_us.pressed & 0x0080)) {
                D_L24_001E0FF8_00355130 = 1;
                D_L24_001E0FF0_00355130.timer = 10;
            }
        }
        if (D_L24_001E1010_00355130.step == 0) {
            if ((pad_records_us.pressed & 0x8000)) {
                D_L24_001E1010_00355130.step = 1;
                D_L24_001E1010_00355130.timer = 12;
            }
        } else if (D_L24_001E1010_00355130.step == 1) {
            if ((pad_records_us.held & 0x4000)) {
                D_L24_001E1010_00355130.step = 2;
                D_L24_001E1010_00355130.timer = 12;
            }
        } else if (D_L24_001E1010_00355130.step == 2) {
            if ((pad_records_us.held & 0x8000) && !(pad_records_us.held & 0x4000)) {
                D_L24_001E1010_00355130.step = 3;
                D_L24_001E1010_00355130.timer = 12;
            }
        }
        if (D_L24_001E1010_00355130.step == 3) {
            if ((pad_records_us.pressed & 0x0020)) {
                D_L24_001E1018_00355130 = 1;
                D_L24_001E1010_00355130.timer = 10;
            }
        }
        if (D_L24_001E1000_00355130.step == 0) {
            if ((pad_records_us.pressed & 0x4000)) {
                D_L24_001E1000_00355130.step = 1;
                D_L24_001E1000_00355130.timer = 12;
            }
        } else if (D_L24_001E1000_00355130.step == 1) {
            if ((pad_records_us.held & 0x4000) && (pad_records_us.pressed & 0x2000)) {
                D_L24_001E1000_00355130.step = 2;
                D_L24_001E1000_00355130.timer = 12;
            }
        } else if (D_L24_001E1000_00355130.step == 2) {
            if ((pad_records_us.held & 0x2000)) {
                D_L24_001E1000_00355130.step = 3;
                D_L24_001E1000_00355130.timer = 12;
            }
        }
        if (D_L24_001E1000_00355130.step == 3) {
            if ((pad_records_us.pressed & 0x0040)) {
                D_L24_001E1008_00355130 = 1;
                D_L24_001E1000_00355130.timer = 10;
            }
        }
        if (obj->behavior == 3) {
            r = enemy_knockback_update(obj, &s->reaction);
            if (obj->prev_seq == 9 && (obj->anim_flags & 2)) {
                D_L24_001DD5B4_00355130 = D_L24_001DD5B4_00355130 + 1;
                side_fighter_reset_position(obj);
                moby_set_state(obj, 1, 0);
                if (obj->cur_seq != 0) {
                    moby_anim_blend_us(obj, 0, 0, 4);
                }
                s->damage.health = (f32)s->damage.max_health;
                obj->collision = obj->pclass->collision;
                s->reaction.flags = 0;
                return;
            }
            if ((r & 2) && s->damage.health > 0.0f) {
                moby_set_state(obj, 1, 0);
            }
        }
        switch (obj->state) {
        case 10:
            if (moby_state_entered(obj) != 0 && obj->cur_seq != 8) {
                moby_anim_blend_us(obj, 8, 0, 3);
            }
        case 9:
            if (dir > 0 && D_L24_001E1000_00355130.timer == 0) {
                s->goal = DEG_TO_RAD(180.0f);
            } else {
                s->goal = 0.0f;
            }
            s->reaction.turn_target = s->goal;
            ((void (*)(void *, void *, f32, f32, f32, f32, s32))angle_approach)(&obj->rotation.z, s->unk_8E8, s->goal, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME, 0);
            break;
        case 1:
            if (dir > 0 && D_L24_001E1000_00355130.timer == 0) {
                s->goal = DEG_TO_RAD(180.0f);
            } else {
                s->goal = 0.0f;
            }
            ((void (*)(void *, void *, f32, f32, f32, f32, s32))angle_approach)(&obj->rotation.z, s->unk_8E8, s->goal, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME, 0);
            if (dir != 0 && D_L24_001E0FF0_00355130.timer == 0 && D_L24_001E1000_00355130.timer == 0) {
                if (up) {
                    obj->anim_speed = 1.0f;
                    if (obj->cur_seq != 3) {
                        moby_anim_blend_us(obj, 3, 0, 6);
                    }
                    obj->position.x -= (f32)dir * 0.0666666701436f;
                } else {
                    if (obj->cur_seq != 2) {
                        moby_anim_blend_us(obj, 2, 0, 6);
                    }
                    obj->position.x -= (f32)dir * 0.166666671634f;
                }
            } else if (!up) {
                if (obj->cur_seq != 0) {
                    moby_anim_blend_us(obj, 0, 0, 6);
                }
            }
            if (up && dir == 0) {
                if (obj->prev_seq == 3) {
                    obj->anim_speed = 0.0f;
                }
                if (obj->cur_seq != 3) {
                    moby_anim_blend_us(obj, 3, 0, 6);
                }
            }
            if ((pad_records_us.pressed & 0x0020)) {
                s->dir = dir;
                if (obj->cur_seq != 4) {
                    moby_anim_blend_us(obj, 4, 10, 3);
                }
                moby_set_state(obj, 4, -1);
            } else if ((pad_records_us.pressed & 0x0080)) {
                s->dir = dir;
                if (obj->cur_seq != 7) {
                    moby_anim_blend_us(obj, 7, 10, 3);
                }
                moby_set_state(obj, 4, -1);
            } else if ((pad_records_us.pressed & 0x0040)) {
                s->dir = dir;
                if (obj->cur_seq != 11) {
                    moby_anim_blend_us(obj, 11, 8, 3);
                }
                moby_set_state(obj, 4, -1);
            } else if ((pad_records_us.pressed & 0x0010)) {
                s->dir = dir;
                if (obj->cur_seq != 5) {
                    moby_anim_blend_us(obj, 5, 10, 3);
                }
                moby_set_state(obj, 8, -1);
            }
            if ((pad_records_us.held & 0x1000)) {
                s->dir = dir;
                s->unk_8DC = 0;
                moby_set_state(obj, 2, -1);
                if (obj->cur_seq != 1) {
                    moby_anim_blend_us(obj, 1, 7, 2);
                }
            }
            if (D_L24_001E0FF8_00355130 != 0) {
                moby_set_state(obj, 5, -1);
                if (obj->cur_seq != 6) {
                    moby_anim_blend_us(obj, 6, 10, 3);
                }
            }
            if (D_L24_001E1008_00355130 != 0) {
                moby_set_state(obj, 6, -1);
                if (obj->cur_seq != 11) {
                    moby_anim_blend_us(obj, 11, 8, 3);
                }
            }
            if (D_L24_001E1018_00355130 != 0) {
                moby_set_state(obj, 7, -1);
                if (obj->cur_seq != 10) {
                    moby_anim_blend_us(obj, 10, 7, 2);
                }
            }
            break;
        case 6:
            if (s->dir > 0) {
                s->goal = DEG_TO_RAD(180.0f);
            } else {
                s->goal = 0.0f;
            }
            if (anim_frame_reached_us(obj, 19.0f) != 0 && obj->prev_seq == 11 && obj->state_time < 60) {
                moby_anim_blend_us(obj, 11, 12, 6);
            }
            side_fighter_hit_at_joint(obj, (s32)s, 8, 11, 0.3f);
            obj->position.x += (160.0f / 60.0f / 60.0f);
            obj->anim_speed = 1.75f;
            if (anim_frame_reached_us(obj, 30.0f) != 0) {
                obj->anim_speed = 1.0f;
                if (obj->cur_seq != 0) {
                    moby_anim_blend_us(obj, 0, 0, 10);
                }
                moby_set_state(obj, 1, -1);
            }
            break;
        case 5:
            side_fighter_face_attack_dir_us(obj, s);
            if (anim_frame_reached_us(obj, 17.0f) != 0 && obj->prev_seq == 6) {
                *(vu0_q *)pos = *(vu0_q *)&obj->matrix[0];
                moby_point_position_us(obj, 4, d);
                galactic_ranger_shot_spawn(obj, d, pos, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 4.0f, 0.65f);
            }
            if (anim_frame_reached_us(obj, 35.0f) != 0) {
                if (obj->cur_seq != 0) {
                    moby_anim_blend_us(obj, 0, 0, 10);
                }
                moby_set_state(obj, 1, -1);
            }
            break;
        case 8:
            side_fighter_face_attack_dir_us(obj, s);
            if (anim_frame_reached_us(obj, 30.0f) != 0) {
                if (obj->cur_seq != 0) {
                    moby_anim_blend_us(obj, 0, 0, 10);
                }
                moby_set_state(obj, 1, -1);
            }
            break;
        case 4:
            side_fighter_face_attack_dir_us(obj, s);
            if (obj->anim_flags & 2) {
                if (obj->cur_seq != 0) {
                    moby_anim_blend_us(obj, 0, 0, 10);
                }
                moby_set_state(obj, 1, -1);
            }
            if (obj->prev_seq == 11) {
                side_fighter_hit_at_joint(obj, (s32)s, 8, 11, 0.3f);
                if (anim_frame_reached_us(obj, 30.0f) != 0) {
                    if (obj->cur_seq != 0) {
                        moby_anim_blend_us(obj, 0, 0, 10);
                    }
                    moby_set_state(obj, 1, -1);
                }
            } else if (obj->prev_seq == 7) {
                f32 t = moby_anim_frame_number(obj);
                if (t > 14.0f && t < 18.0f) {
                    side_fighter_hit_at_joint(obj, (s32)s, 4, 11, 0.25f);
                }
                if (anim_frame_reached_us(obj, 30.0f) != 0) {
                    if (obj->cur_seq != 0) {
                        moby_anim_blend_us(obj, 0, 0, 10);
                    }
                    moby_set_state(obj, 1, -1);
                }
            } else if (obj->prev_seq == 4) {
                side_fighter_sweep_hits(obj, s);
                if (anim_frame_reached_us(obj, 35.0f) != 0) {
                    if (obj->cur_seq != 0) {
                        moby_anim_blend_us(obj, 0, 0, 10);
                    }
                    moby_set_state(obj, 1, -1);
                }
            }
            break;
        case 2:
            side_fighter_face_attack_dir_us(obj, s);
            if (dir != 0) {
                obj->position.x -= (f32)dir * 0.175000011921f;
            }
            if (obj->prev_seq == 1 || obj->cur_seq == 10) {
                f32 f = moby_anim_frame_number(obj);
                if (f > 8.0f && f < 24.0f) {
                    u[0] = 1.0f;
                    u[2] = 0.0f;
                    u[1] = 0.0f;
                    vec_set_length_us(e, u, (f32)s->dir * -0.09375f);
                    vec_add_ba(pos, &obj->position, e);
                }
                if (f > 8.0f && f < 16.0f) {
                    approach_eased_us(&pos[2], raycast_down_height_us(&obj->position, 0, 0, 0.5f) + 3.5f, &s->unk_8B4, 0.41666669f, 0.20833334f, 0.4375f);
                }
                if (f == 16.0f) {
                    s->unk_8B4 = 0.0f;
                    if (s->unk_8DC != 0 && obj->cur_seq != 10) {
                        moby_anim_blend_us(obj, 10, 16, 0);
                    }
                }
                if (f > 16.0f && f < 24.0f) {
                    approach_eased_us(&pos[2], raycast_down_height_us(&obj->position, 0, 0, 0.5f), &s->unk_8B4, (0.875f / 24.0f), 0.21875f, 0.4375f);
                }
                if (f > 8.0f && f < 24.0f) {
                    vec_sub_ab(d, pos, &obj->position);
                    *(vu0_q *)&obj->position = *(vu0_q *)pos;
                }
                if (obj->prev_seq == 1 && anim_frame_reached_us(obj, 26.0f) != 0) {
                    if (obj->cur_seq != 0) {
                        moby_anim_blend_us(obj, 0, 0, 10);
                    }
                    moby_set_state(obj, 1, -1);
                } else if (obj->prev_seq == 10 && anim_frame_reached_us(obj, 30.0f) != 0) {
                    if (obj->cur_seq != 0) {
                        moby_anim_blend_us(obj, 0, 0, 10);
                    }
                    moby_set_state(obj, 1, -1);
                }
            }
            break;
        case 7:
            side_fighter_face_attack_dir_us(obj, s);
            side_fighter_sweep_hits(obj, s);
            if (obj->prev_seq == 1 || obj->cur_seq == 10) {
                f32 f = moby_anim_frame_number(obj);
                if (f > 8.0f && f < 24.0f) {
                    f32 z = 0.0f;
                    u[0] = 1.0f;
                    u[2] = z;
                    u[1] = z;
                    vec_set_length_us(e, u, z);
                    vec_add_ba(pos, &obj->position, e);
                }
                if (f > 8.0f && f < 16.0f) {
                    approach_eased_us(&pos[2], raycast_down_height_us(&obj->position, 0, 0, 0.5f) + 3.5f, &s->unk_8B4, 0.41666669f, 0.20833334f, 0.4375f);
                }
                if (f == 16.0f) {
                    s->unk_8B4 = 0.0f;
                    if (s->unk_8DC != 0 && obj->cur_seq != 10) {
                        moby_anim_blend_us(obj, 10, 16, 0);
                    }
                }
                if (f > 16.0f && f < 24.0f) {
                    approach_eased_us(&pos[2], raycast_down_height_us(&obj->position, 0, 0, 0.5f), &s->unk_8B4, (0.875f / 24.0f), 0.21875f, 0.4375f);
                }
                if (f > 8.0f && f < 24.0f) {
                    vec_sub_ab(d, pos, &obj->position);
                    *(vu0_q *)&obj->position = *(vu0_q *)pos;
                }
                if (obj->prev_seq == 1 && anim_frame_reached_us(obj, 26.0f) != 0) {
                    if (obj->cur_seq != 0) {
                        moby_anim_blend_us(obj, 0, 0, 10);
                    }
                    moby_set_state(obj, 1, -1);
                } else if (obj->prev_seq == 10 && anim_frame_reached_us(obj, 30.0f) != 0) {
                    if (obj->cur_seq != 0) {
                        moby_anim_blend_us(obj, 0, 0, 10);
                    }
                    moby_set_state(obj, 1, -1);
                }
            }
            break;
        }
    }
    side_fighter_end_frame(obj);
}
/* localdecomp:end func_L24_00355130 */
