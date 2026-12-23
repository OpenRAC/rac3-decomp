#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/guise_talker_can_start.h"
#include "vu0.h"

/* localdecomp:start func_L22_003B6D30 */
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_distance_squared(void *, void *);
typedef struct { u8 p0[0x80]; f32 x; f32 y; u8 p1[0x25C0 - 0x88]; u8 *body_moby; } G_003B6D30;
extern G_003B6D30 hero;
typedef struct { u8 p[0x30]; f32 x; f32 y; u8 q[0x48]; } R_003B6D30;
extern R_003B6D30 *level_cuboids_mylon;
__asm__(".extern D_L22_001DFE80, 16");

/* Returns 1 when a conversation can start: the hero moby is the disguise, the target is within 5
   units and playing sequence 18 or 23, and, while the creature still has phrases to give, the
   hero is within 120 degrees of the direction the creature will face. */
s32 guise_talker_can_start(u8 *moby, u8 *target) {
    u8 *pvars;
    u8 *ratchet_moby;
    f32 talk_yaw;
    s32 r;
    s32 r2;

    pvars = *(u8 **)(moby + 0x68);
    if (target == 0 || moby == 0 || *(s32 *)(pvars + 0x460) != 0) {
        return 0;
    }
    ratchet_moby = hero.body_moby;
    if (ratchet_moby == 0) {
        return 0;
    }
    if (*(s16 *)(ratchet_moby + 0xAA) != 0x173B && *(s16 *)(ratchet_moby + 0xAA) != 0x1A4E) {
        return 0;
    }
    if (*(s32 *)(pvars + 0x4C0) > 0 && *(s32 *)(pvars + 0x4A0) == 0) {
        r = 0;
        talk_yaw = fast_atan2(level_cuboids_mylon[*(s32 *)(pvars + 0x4B8)].x - *(f32 *)(moby + 0x10), level_cuboids_mylon[*(s32 *)(pvars + 0x4B8)].y - *(f32 *)(moby + 0x14));
        if (angle_between(fast_atan2(hero.x - *(f32 *)(moby + 0x10),
                                        hero.y - *(f32 *)(moby + 0x14)), talk_yaw) < 2.0943952f) {
            if (vec_distance_squared(target + 0x10, moby + 0x10) < 25.0f) {
                if (target[0x43] == 0x12 || target[0x43] == 0x17) {
                    r = 1;
                }
            }
        }
        return r;
    }
    r2 = 0;
    if (vec_distance_squared(target + 0x10, moby + 0x10) < 25.0f) {
        if (target[0x43] == 0x12 || target[0x43] == 0x17) {
            r2 = 1;
        }
    }
    return r2;
}
/* localdecomp:end func_L22_003B6D30 */

/* localdecomp:start func_L22_003B6EE8 */
#include "vu0.h"

typedef struct { u8 pad[0x30]; vu0_q v; u8 pad2[0x40]; } LevelCuboid;
extern LevelCuboid *level_cuboids_mylon_003B6EE8;
extern vu0_v4 guise_talk_camera_points[];
extern s32 hero_pad;
__asm__(".extern D_001D52FC, 4");
extern f32 fast_atan2(f32, f32);
extern f32 angle_lerp(f32, f32, f32);
extern void hero_move_to(void *, s32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_tuning(s32, f32, f32, f32, f32, f32, f32);
extern void guise_talk_gui_create(void *);
extern void guise_talk_gui_update(void *);
extern void func_L01_00460200(f32);
extern void camera_end_current(s32, s32);
extern void hero_change_state(s32, s32);
extern void func_L03_00503D00(void *);
extern void pad_history_clear(s32);
extern void moby_set_state(void *, s32, s32);

/* Starts (start != 0) or ends the conversation view. Starting moves the hero to face the
   creature, places the camera from three cuboids and builds the conversation GUI; ending removes
   the camera, returns the hero to normal control and puts the creature back in its idle state.
   Does nothing unless the creature is in state group 5. */
void guise_talk_set_active(u8 *moby, s32 start) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 hero_cuboid __attribute__((aligned(16)));
    vu0_v4 mid_cuboid __attribute__((aligned(16)));
    vu0_v4 camera_cuboid __attribute__((aligned(16)));
    vu0_v4 camera_rotation __attribute__((aligned(16)));
    vu0_v4 look_at __attribute__((aligned(16)));
    f32 a, b, d;

    if (moby[0x95] != 5) {
        return;
    }
    if (start != 0) {
        *(vu0_q *)&hero_cuboid = level_cuboids_mylon_003B6EE8[*(s32 *)(pvars + 0x4B4)].v;
        *(vu0_q *)&mid_cuboid = level_cuboids_mylon_003B6EE8[*(s32 *)(pvars + 0x4B8)].v;
        *(vu0_q *)&camera_cuboid = level_cuboids_mylon_003B6EE8[*(s32 *)(pvars + 0x4BC)].v;
        a = fast_atan2(hero_cuboid.x - mid_cuboid.x, hero_cuboid.y - mid_cuboid.y);
        b = fast_atan2(camera_cuboid.x - mid_cuboid.x, camera_cuboid.y - mid_cuboid.y);
        a = angle_lerp(a, b, 0.25f);
        hero_move_to(&mid_cuboid, 0, a);
        math_lerp_vec4(&look_at, &hero_cuboid, &mid_cuboid, 0.5f);
        qzero(&camera_rotation);
        look_at.z += 0.25f;
        d = vec_distance_xy(&camera_cuboid, &look_at);
        camera_rotation.y = -fast_atan2(d, look_at.z - camera_cuboid.z);
        camera_rotation.z = fast_atan2(look_at.x - camera_cuboid.x, look_at.y - camera_cuboid.y);
        camera_scripted_set(0, &guise_talk_camera_points[0], &guise_talk_camera_points[1], 0, 0, 0);
        camera_scripted_set_position(0, &camera_cuboid);
        camera_scripted_set_angles(0, &camera_rotation);
        camera_scripted_set_tuning(0, 0.75f, 0.025f, 0.1f, 0.5f, 0.015f, 0.017453292f);
        guise_talk_gui_create(moby);
        guise_talk_gui_update(moby);
        func_L01_00460200(0.5f);
    } else {
        camera_end_current(0, 2);
        hero_change_state(0x51, 1);
        func_L03_00503D00(moby);
        pad_history_clear(hero_pad);
        moby_set_state(moby, 4, 1);
        func_L01_00460200(1.0f);
    }
}
/* localdecomp:end func_L22_003B6EE8 */

/* localdecomp:start func_L22_003B7150 */
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback: when the pvars value at +0x46C is not negative, draws item 100 + that value
   above the moby (probably a prompt over its head). */
void guise_talker_prompt_icon_draw(u8 *moby) {
    vu0_v4 pos;
    u8 *pvars;
    f32 height = *(f32 *)(moby + 0xC) / 500.0f;

    *(vu0_q *)&pos = *(vu0_q *)(moby + 0x10);
    pos.z += height;
    pvars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(pvars + 0x46C) >= 0) {
        fx_billboard(&pos, *(s32 *)(pvars + 0x46C) + 100, 0x7F7F7F7F, 0, 0.3f, 0.08f, 0.0f);
    }
}
/* localdecomp:end func_L22_003B7150 */
