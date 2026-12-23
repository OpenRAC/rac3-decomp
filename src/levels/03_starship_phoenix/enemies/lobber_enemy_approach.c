#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/03_starship_phoenix/enemies/lobber_enemy_approach.h"
#include "vu0.h"
f32 fast_atan2(f32, f32);
void mat4_scale_uniform(void *, float);
f32 angle_sub(f32, f32);
void fx_ring_fan(void *, int, int, int, int, float);
f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
void walker_step_weaving(void *, void *, f32);
void enemy_group_spread_angle(void *);
f32 challenge_enemy_steer_around(s32, void *, void *, f32);
void vec_offset_by_angle_xy(f32 *, f32 *, f32, f32);
void lobber_enemy_draw_ring(void *);

typedef struct { u8 pad[0x20]; u8 state; u8 pad21[0x47]; s32 *p68; } CoursePadMoby;
typedef struct { u8 pad[0x1A4]; s32 f1A4; } CoursePadInput;

/* localdecomp:start func_L03_003A13E8 */

typedef struct {
    char p0[0x130];
    float x130, x134;
    char p1[0x28];
    float x160, x164, x168, x16C;
    char p2[0x18];
    int x188;
    char p3[0x78];
    char x204[0x4C];
    void *x250;
    char p4[0xC];
    float x260, x264;
} LobberApproachVars;

typedef struct {
    char p0[0x10];
    float x10, x14;
    char p1[0xE0];
    char xF8[1];
    char p2[0x6F];
    LobberApproachVars *x68;
} S_003A13E8_o;

/* Walks the lobber towards a point 'distance' units from the target, facing the target when bit
   0x10 of pvars+0x188 is set, and staying near its squad moby. */
void lobber_enemy_approach(void *moby, float distance) {
    char destination[16];
    char *yaw;
    char *moby_bytes = moby;
    LobberApproachVars *pvars = *(LobberApproachVars **)(moby_bytes + 0x68);
    if (pvars->x188 & 0x10) {
        float angle;
        yaw = moby_bytes + 0xF8;
        angle = fast_atan2(pvars->x130 - *(float *)(moby_bytes + 0x10), pvars->x134 - *(float *)(moby_bytes + 0x14));
        angle_approach(yaw, pvars->x204, 0, angle, pvars->x164, pvars->x168, pvars->x16C);
    }
    vec_offset_by_angle_xy(destination, &pvars->x130, pvars->x264, distance);
    {
        float turn = angle_sub(pvars->x260, pvars->x264);
        float heading = challenge_enemy_steer_around(pvars->x250, moby, destination, turn * 0.15f);
        walker_step_weaving(moby, destination, heading);
    }
    enemy_group_spread_angle(moby);
}
/* localdecomp:end func_L03_003A13E8 */

/* localdecomp:start func_L03_003A14D0 */
#include "vu0.h"
typedef struct { u8 pad0[0x130]; vu0_v4 v130; u8 pad140[0x1C0]; void *p300; } LobberAimVars;
extern void moby_point_position(void *, s32, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
/* Finds the lobber's landing spot: a ground point 4 to 6 units from the weapon towards the
   target. Writes the weapon joint position to 'opt' if given; 'out' is set outright when 'flag'
   is non-zero, otherwise eased towards the new spot. */
void lobber_enemy_aim_landing(void *moby, void *landing_spot, void *launch_pos, s32 snap) {
    LobberAimVars *pvars = *(LobberAimVars **)((u8 *)moby + 0x68);
    vu0_v4 weapon_pos;
    vu0_v4 to_target;
    vu0_v4 point;
    vu0_v4 previous;
    f32 distance;
    u8 snap_byte = snap;
    point = pvars->v130;
    moby_point_position(pvars->p300, 0, &weapon_pos);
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
typedef int u128_t __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_003A1600;
typedef struct { char pad[0x2F0]; V4_003A1600 pos; char pad2[0x304 - 0x300]; float t; } LobberMarkerVars;
extern int world_up_axis_phoenix;
__asm__(".extern D_L03_001D9BE0, 16");
int colour_lerp(float, int, int);
void landing_marker_draw(void *, void *, void *, int, float);

/* Draw callback: draws the pulsing landing marker just above the spot at pvars+0x2F0. */
void lobber_enemy_draw_marker(void *moby) {
    LobberMarkerVars *pvars = *(LobberMarkerVars **)((char *)moby + 0x68);
    V4_003A1600 marker_pos;
    int colors[2];
    float phase, pulse, g;
    marker_pos = pvars->pos;
    marker_pos.z += 0.15f;
    phase = pvars->t + 0.072000004f;
    pvars->t = phase;
    if (2.0f < phase) {
        pvars->t = phase - 2.0f;
    }
    colors[0] = 0x80802020;
    pulse = pvars->t;
    colors[1] = colour_lerp(pulse < 1.0f ? pulse : 2.0f - pulse, 0x80A0A0A0, 0x80202080);
    landing_marker_draw(&marker_pos, &world_up_axis_phoenix, colors, 1, 1.0f);
}
/* localdecomp:end func_L03_003A1600 */

/* localdecomp:start func_L03_003A16D8 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_003A16D8;
typedef struct { unsigned char pad0[0x308]; float t; unsigned char pad30C[6]; unsigned char a; } LobberRingVars;
typedef struct { float pad[10]; float f28; float pad2c; V4_003A16D8 pos; } L_003A16D8;

/* Draw callback: draws a ring on the ground under the lobber, scrolling its texture; opacity
   follows the counter at pvars+0x312. */
void lobber_enemy_draw_ring(void *moby) {
    LobberRingVars *pvars = *(LobberRingVars **)((char *)moby + 0x68);
    L_003A16D8 ring;
    float scroll;
    mat4_scale_uniform(&ring, 0.75f);
    ring.pos = *(V4_003A16D8 *)((char *)moby + 0x10);
    ring.f28 = -0.85f;
    ring.pos.z += 0.85f;
    scroll = pvars->t + 0.096f;
    pvars->t = scroll;
    if (1.0f < scroll) {
        pvars->t = scroll - 1.0f;
    }
    fx_ring_fan(&ring, 0x28, ((int)(pvars->a / 15.0f * 255.0f) << 24) | 0xFF4040, 5, 1, pvars->t);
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
extern CoursePadInput *hero_pad;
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
void vr_course_pad_update(CoursePadMoby *moby) {
    s32 *pvars;
    u8 *linked_moby;
    vr_course_pad_init(moby);
    pvars = moby->p68;
    if (tyhrranosis_boss_defeated_flag[0] != 0 && !(D_00142C14[2] & 0x20000000)
        && point_in_cuboid(hero_position, pvars[1], 0) != 0) {
        linked_moby = moby_array + (pvars[2] << 8);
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
        if (message_slot0_owner[0] == 12 && (hero_pad->f1A4 & 0x10)) {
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
        vr_course_return_to_start(moby_array + (pvars[0] << 8));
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
typedef struct { u8 pad[0x20]; u8 f20; u8 pad2[0x47]; f32 *p68; } S_003A1A78;
void objectives_refresh_all(void);
void quick_select_remove(s32);
void recent_guns_remove(s32);
s32 hero_item_request(s32);
void moby_set_state(void *, s32, s32);

/* First-frame setup for that pad: if the player has item 0xB or 0x14 (outside a finished
   progress flag), takes both away, equips item 9 and may start at state 5; otherwise state 1. */
void vr_course_pad_init(S_003A1A78 *moby) {
    u8 *owned;
    if (moby->f20 == 0) {
        moby->p68[3] = D_L03_001DF5B0;
        owned = item_owned;
        if ((owned[0xB] != 0 || owned[0x14] != 0) && D_00142765[0] == 0) {
            owned[0xB] = 0;
            item_new[0xB] = 0;
            objectives_refresh_all();
            quick_select_remove(0xB);
            recent_guns_remove(0xB);
            owned[0x14] = 0;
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
typedef struct { char pad[0xC]; float f; } TeleportExitVars;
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
void teleport_hero_to(void *exit_moby, int mode) {
    TeleportExitVars *pvars = *(TeleportExitVars **)((char *)exit_moby + 0x68);
    char pos_and_rot[0x20];
    hero_change_state(0x74, 1);
    if (mode == 0) {
        teleport_exit_transform(exit_moby, pos_and_rot, pos_and_rot + 0x10);
        hero_teleport(pos_and_rot, pos_and_rot + 0x10, 0x74, 1);
        moby_set_state(exit_moby, 3, -1);
    } else if (mode == 1) {
        D_L03_001DF5B0 = pvars->f;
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
typedef struct { u8 pad0[0x10]; u128_t v; u8 pad20[0xD8]; f32 fF8; } S_003A1C60;
typedef struct { f32 x, y, z, w; } V_003A1C60;
extern f32 angle_add(f32, f32);
/* Writes where the hero should appear at moby 'a': position 'b' is the moby's position raised
   0.2, rotation 'c' is zero but for a yaw facing opposite to the moby's. */
void teleport_exit_transform(void *moby_ptr, void *out_pos, void *out_rot) {
    S_003A1C60 *moby = moby_ptr;
    V_003A1C60 *pos = out_pos;
    V_003A1C60 *rot = out_rot;
    qzero(rot);
    rot->z = angle_add(moby->fF8, 3.14159274f);
    *(u128_t *)pos = moby->v;
    pos->z += 0.2f;
}
/* localdecomp:end func_L03_003A1C60 */

/* localdecomp:start func_L03_003A1CD8 */
typedef struct { s32 x0; u8 pad4[0x20]; s32 x24; } S_003A1CD8a;
typedef struct { u8 pad0[0x35C]; s32 x35C; s32 x360; u8 pad364[0x2280]; u8 x25E4; u8 pad25E5[0x2A7]; s16 x288C; } S_003A1CD8b;
extern S_003A1CD8a help_state;
extern u16 D_00143954[];
extern S_003A1CD8b hero;

/* Returns 1 if the hero (as Ratchet) is standing on the given moby and can interact with it,
   with no speech or other hold-up in progress. */
s32 hero_ready_on_moby(s32 moby) {
    s32 result = 0;
    if ((help_state.x0 == 0 && help_state.x24 == -1) || D_00143954[0] == 0) {
        if (hero.x360 != 0 && hero.x35C == moby && hero.x25E4 == 0) {
            result = hero.x288C == 0;
        }
    }
    return result;
}
/* localdecomp:end func_L03_003A1CD8 */
