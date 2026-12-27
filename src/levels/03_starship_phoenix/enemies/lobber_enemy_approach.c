#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/03_starship_phoenix/enemies/lobber_enemy_approach.h"
#include "pvars/starship_phoenix.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/starship_phoenix_records.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/enemies_types.h"
f32 fast_atan2(f32, f32);
void mat4_scale_uniform(void *, float);
f32 angle_sub(f32, f32);
void fx_ring_fan(void *, int, int, int, int, float);
f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
void walker_step_weaving(void *, void *, f32);
void enemy_group_spread_angle(void *);
f32 challenge_enemy_steer_around(s32, void *, void *, f32);
void vec_offset_by_angle_xy(f32 *, f32 *, f32, f32);
void lobber_enemy_draw_ring(struct Moby *);


/* localdecomp:start func_L03_003A13E8 */


/* Walks the lobber towards a point 'distance' units from the target, facing the target when bit
   0x10 of pvars+0x188 is set, and staying near its squad moby. */
void lobber_enemy_approach(struct Moby *moby, float distance) {
    char destination[16];
    char *yaw;
    struct Moby *moby_bytes = moby;
    struct LobberEnemyApproachVars *pvars = moby_bytes->pvar;
    if (pvars->unk_188 & 0x10) {
        float angle;
        yaw = &moby_bytes->rotation.z;
        angle = fast_atan2(pvars->unk_130.x - moby_bytes->position.x, pvars->unk_130.y - moby_bytes->position.y);
        angle_approach(yaw, &pvars->unk_18C[120], 0, angle, pvars->accel, pvars->top, pvars->mode);
    }
    vec_offset_by_angle_xy(destination, &pvars->unk_130.x, pvars->angle2, distance);
    {
        float turn = angle_sub(pvars->angle, pvars->angle2);
        float heading = challenge_enemy_steer_around(pvars->unk_250, moby, destination, turn * 0.15f);
        walker_step_weaving(moby, destination, heading);
    }
    enemy_group_spread_angle(moby);
}
/* localdecomp:end func_L03_003A13E8 */

/* localdecomp:start func_L03_003A14D0 */
#include "vu0.h"
extern void moby_point_position(void *, s32, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
/* Finds the lobber's landing spot: a ground point 4 to 6 units from the weapon towards the
   target. Writes the weapon joint position to 'opt' if given; 'out' is set outright when 'flag'
   is non-zero, otherwise eased towards the new spot. */
void lobber_enemy_aim_landing(struct Moby *moby, void *landing_spot, void *launch_pos, s32 snap) {
    struct LobberEnemyAimLandingVars *pvars = moby->pvar;
    vu0_v4 weapon_pos;
    vu0_v4 to_target;
    vu0_v4 point;
    vu0_v4 previous;
    f32 distance;
    u8 snap_byte = snap;
    point = pvars->point;
    moby_point_position(pvars->moby, 0, &weapon_pos);
    if (launch_pos != 0) *(vu0_v4 *)launch_pos = weapon_pos;
    vec_sub_ab(&to_target, &point, &weapon_pos);
    to_target.z = 0;
    distance = vec_length(&to_target);
    if (distance > 6.0f) distance = 6.0f;
    else if (distance < 4.0f) distance = 4.0f;
    vec_set_length(&point, &to_target, distance);
    vec_add_ab(&point, &weapon_pos, &point);
    point.z = raycast_down_height_front(&point, 0, 0, 0.5f);
    if (snap_byte != 0) {
        *(vu0_v4 *)landing_spot = point;
    } else {
        previous = *(vu0_v4 *)landing_spot;
        math_lerp_vec4(landing_spot, &point, &previous, 0.90400004f);
    }
}
/* localdecomp:end func_L03_003A14D0 */

/* localdecomp:start func_L03_003A1600 */
extern int world_up_axis_phoenix;
__asm__(".extern D_L03_001D9BE0, 16");
int colour_lerp(float, int, int);
void landing_marker_draw(void *, void *, void *, int, float);

/* Draw callback: draws the pulsing landing marker just above the spot at pvars+0x2F0. */
void lobber_enemy_draw_marker(struct Moby *moby) {
    struct LobberEnemyDrawMarkerVars *pvars = moby->pvar;
    vu0_v4 marker_pos;
    int colors[2];
    float phase, pulse, g;
    marker_pos = *(vu0_v4 *)&pvars->pos;
    marker_pos.z += 0.15f;
    phase = pvars->phase + 0.072000004f;
    pvars->phase = phase;
    if (2.0f < phase) {
        pvars->phase = phase - 2.0f;
    }
    colors[0] = 0x80802020;
    pulse = pvars->phase;
    colors[1] = colour_lerp(pulse < 1.0f ? pulse : 2.0f - pulse, 0x80A0A0A0, 0x80202080);
    landing_marker_draw(&marker_pos, &world_up_axis_phoenix, colors, 1, 1.0f);
}
/* localdecomp:end func_L03_003A1600 */

/* localdecomp:start func_L03_003A16D8 */

/* Draw callback: draws a ring on the ground under the lobber, scrolling its texture; opacity
   follows the counter at pvars+0x312. */
void lobber_enemy_draw_ring(struct Moby *moby) {
    struct LobberEnemyDrawRingVars *pvars = moby->pvar;
    LobberEnemyApproachView ring;
    float scroll;
    mat4_scale_uniform(&ring, 0.75f);
    ring.pos = moby->position;
    ring.unk_28 = -0.85f;
    ring.pos.z += 0.85f;
    scroll = pvars->scroll + 0.096f;
    pvars->scroll = scroll;
    if (1.0f < scroll) {
        pvars->scroll = scroll - 1.0f;
    }
    fx_ring_fan(&ring, 0x28, ((int)(pvars->unk_312 / 15.0f * 255.0f) << 24) | 0xFF4040, 5, 1, pvars->scroll);
}
/* localdecomp:end func_L03_003A16D8 */

/* localdecomp:start func_L03_003A17D8 */
extern u8 hero_position[];
extern u8 tyhrranosis_boss_defeated_flag[];
extern s32 D_00142C14[];
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern f32 screen_dim_level_l03;
__asm__(".extern D_L03_001DF2D0, 16");
extern f32 D_L03_001DF2D8;
__asm__(".extern D_L03_001DF2D8, 16");
extern s32 message_slot0_owner[];
__asm__(".extern D_L03_002D09B0, 16");
extern struct Pad *hero_pad;
__asm__(".extern D_001D52FC_sda_003A17D8, 4");
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_change_state(s32, s32);
extern void vr_course_return_to_start(void *);
extern s32 hero_ready_on_moby();
extern void vr_course_pad_init();
extern void moby_set_state(void *, s32, s32);

/* Update for a pad the hero stands on: offers a prompt (message 0xA24) and on the confirm press
   probably fades the screen out and back around moving the hero; state 6 runs `vr_course_return_to_start`
   on a linked moby. Also activates another moby while the hero is in a cuboid and a progress
   flag allows it. */
void vr_course_pad_update(struct Moby *moby) {
    struct VrCoursePadVars *pvars;
    u8 *linked_moby;
    vr_course_pad_init(moby);
    pvars = moby->pvar;
    if (tyhrranosis_boss_defeated_flag[0] != 0 && !(D_00142C14[2] & 0x20000000)
        && point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0) {
        linked_moby = moby_array + (pvars->unk_08 << 8);
        moby_set_triggered(linked_moby, 1);
        (*(void (**)(void *))(linked_moby + 0x64))(linked_moby);
    }
    switch (moby->state) {
    case 1:
        if (hero_ready_on_moby(moby) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        message_slot_show(0, 12, 0xA24, 1, 0, 0, 0);
        if (message_slot0_owner[0] == 12 && (hero_pad->pressed & 0x10)) {
            moby_set_state(moby, 5, -1);
        } else if (hero_ready_on_moby(moby) == 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        screen_dim_level_l03 = screen_dim_level_l03 - 0.120000005f;
        if (screen_dim_level_l03 < 0.0f) {
            screen_dim_level_l03 = 0.0f;
            hero_change_state(0, 1);
            moby_set_state(moby, 1, -1);
        }
        break;
    case 5:
        screen_dim_level_l03 = screen_dim_level_l03 + 0.120000005f;
        if (screen_dim_level_l03 >= 1.0f) {
            screen_dim_level_l03 = 1.0f;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        vr_course_return_to_start(moby_array + (pvars->unk_00 << 8));
        moby_set_state(moby, 1, -1);
        break;
    case 7:
        screen_dim_level_l03 = screen_dim_level_l03 - 0.120000005f;
        if (screen_dim_level_l03 <= 0.0f) {
            hero_change_state(0, 1);
            screen_dim_level_l03 = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 8:
        D_L03_001DF2D8 = D_L03_001DF2D8 - 0.036000002f;
        if (D_L03_001DF2D8 <= 0.0f) {
            hero_change_state(0, 1);
            D_L03_001DF2D8 = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_003A17D8 */

/* localdecomp:start func_L03_003A1A78 */
extern u8 item_owned[];
extern u8 item_new[];
__asm__(".extern D_00142D40, 16");
__asm__(".extern D_00142CA0, 16");
__asm__(".extern D_00142765, 16");
extern u8 D_00142765[];
extern s32 D_L03_00235A00[];
extern f32 D_L03_001DF5B0;
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 pad2[0x47];
    /* 0x68 */ f32 *unk_68;
} S_003A1A78;
void objectives_refresh_all(void);
void quick_select_remove(s32);
void recent_guns_remove(s32);
s32 hero_item_request(s32);
void moby_set_state(void *, s32, s32);

/* First-frame setup for that pad: if the player has item 0xB or 0x14 (outside a finished
   progress flag), takes both away, equips item 9 and may start at state 5; otherwise state 1. */
void vr_course_pad_init(S_003A1A78 *moby) {
    struct ItemOwnedRecord *owned;
    if (moby->unk_20 == 0) {
        moby->unk_68[3] = D_L03_001DF5B0;
        owned = item_owned;
        if ((owned->unk_0B != 0 || owned->unk_14 != 0) && D_00142765[0] == 0) {
            owned->unk_0B = 0;
            item_new[0xB] = 0;
            objectives_refresh_all();
            quick_select_remove(0xB);
            recent_guns_remove(0xB);
            owned->unk_14 = 0;
            item_new[0x14] = 0;
            objectives_refresh_all();
            quick_select_remove(0x14);
            recent_guns_remove(0x14);
            hero_item_request(9);
            if (D_L03_00235A00[0] != 0) {
                moby_set_state(moby, 5, -1);
                return;
            }
        }
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L03_003A1A78 */

/* localdecomp:start func_L03_003A1B70 */
extern float D_L03_001DF5B0;
__asm__(".extern D_L03_001DF5B0, 16");
extern float D_001DF2D8_sda;
__asm__(".extern D_001DF2D8_sda, 4");
void hero_change_state(int, int);
void teleport_exit_transform(void *, void *, void *);
void hero_teleport(void *, void *, int, int);
void hero_alpha_restore(void);
void moby_set_state(void *, int, int);

/* Puts the hero at moby 'a' in state 0x74. Mode 0 moves him and sets the moby to state 3; mode 1
   also remembers the saved value from pvars, restores the hero's opacity and starts the state 8
   fade. */
void teleport_hero_to(struct Moby *exit_moby, int mode) {
    struct TeleportHeroVars *pvars = exit_moby->pvar;
    char pos_and_rot[0x20];
    hero_change_state(0x74, 1);
    if (mode == 0) {
        teleport_exit_transform(exit_moby, pos_and_rot, pos_and_rot + 0x10);
        hero_teleport(pos_and_rot, pos_and_rot + 0x10, 0x74, 1);
        moby_set_state(exit_moby, 3, -1);
    } else if (mode == 1) {
        D_L03_001DF5B0 = pvars->unk_0C;
        teleport_exit_transform(exit_moby, pos_and_rot, pos_and_rot + 0x10);
        hero_teleport(pos_and_rot, pos_and_rot + 0x10, 0x74, 1);
        hero_alpha_restore();
        D_001DF2D8_sda = 0.6f;
        moby_set_state(exit_moby, 8, -1);
    }
}
/* localdecomp:end func_L03_003A1B70 */

/* localdecomp:start func_L03_003A1C60 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q v;
    /* 0x20 */ u8 pad20[0xD8];
    /* 0xF8 */ f32 angle;
} S_003A1C60;
extern f32 angle_add(f32, f32);
/* Writes where the hero should appear at moby 'a': position 'b' is the moby's position raised
   0.2, rotation 'c' is zero but for a yaw facing opposite to the moby's. */
void teleport_exit_transform(void *moby_ptr, void *out_pos, void *out_rot) {
    S_003A1C60 *moby = moby_ptr;
    Vec4f *pos = out_pos;
    Vec4f *rot = out_rot;
    qzero(rot);
    rot->z = angle_add(moby->angle, 3.14159274f);
    *(vu0_q *)pos = moby->v;
    pos->z += 0.2f;
}
/* localdecomp:end func_L03_003A1C60 */

/* localdecomp:start func_L03_003A1CD8 */
extern struct HelpState help_state;
extern u16 D_00143954[];
extern struct Hero hero;

/* Returns 1 if the hero (as Ratchet) is standing on the given moby and can interact with it,
   with no speech or other hold-up in progress. */
s32 hero_ready_on_moby(s32 moby) {
    s32 result = 0;
    if ((help_state.state == 0 && help_state.request == -1) || D_00143954[0] == 0) {
        if (hero.ground_frames != 0 && (s32)hero.ground_moby == moby && hero.body_kind == 0) {
            result = hero.guise_timer == 0;
        }
    }
    return result;
}
/* localdecomp:end func_L03_003A1CD8 */
