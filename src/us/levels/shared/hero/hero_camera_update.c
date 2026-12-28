#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/globals_camera.h"
#include "structs/hero_types.h"
#include "structs/effects_types.h"
extern s32 hero_camera_allowed(void);
extern s32 level_custom_gravity_us;

/* localdecomp:start func_L01_0050EE90 */
extern struct Hero hero_us;
extern u8 display_is_50hz_us[];
extern struct Pad *hero_pad_us;
extern struct CameraTransform camera_transform_us;
extern vu0_q D_L01_001E2B40[];
/* Updates the hero's first-person and lock-strafe camera near the end of his tick: handles the
   button that swaps between the two, builds the look frame, moves the camera and eye, and decides
   when the hero camera starts or stops. */
void hero_camera_update_us(void) {
    extern s32 pad_button_for_us(s32, s32);
    extern void hero_camera_set(s32);
    extern f32 vec3_dot_us(void *, void *);
    extern void copy_memory_aligned_us(void *, void *, s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec3_cross_us(void *, void *, void *);
    extern void mat4_identity_us(void *);
    extern void matrix_transpose_rotation_us(HeroFacingMatrix *, HeroFacingMatrix *);
    extern void fps_cam_frame_matrix_off(void *);
    extern void fps_cam_frame_matrix_on(void *);
    extern void vec_scale_us(void *, void *, f32);
    extern void approach_float_us(void *, f32, f32);
    extern void fps_cam_update_us(void *, void *, void *, void *, void *, s32, f32);
    extern void hero_eye_update_us(void);
    extern void vec_rotate_by_matrix_us(GatlingVec4 *, f32 *, GatlingVec4 *);
    extern void matrix_from_angles_xyz_us(void *, void *);
    extern void hero_fp_gun_place_us(void);
    HeroFacingMatrix matrix;
    GatlingVec4 target;
    struct FpsCamCamState *m;
    struct Moby *actor;
    s32 input;
    s32 option;
    hero_us.look_cam_flags &= 0xFFF7;
    if (hero_us.look_cam_mode) {
        input = hero_pad_us->held & pad_button_for_us(4, 0);
        if (input && display_is_50hz_us[0xA4] == 1 && (hero_us.state == 1 || hero_us.state == 29)) {
            hero_us.look_cam_flags |= 8;
            hero_camera_set(2);
        } else if (!input && display_is_50hz_us[0xA4] == 1 &&
                   (hero_us.look_cam_mode == 2 || (hero_us.look_cam_mode == 1 && vec3_dot_us(&hero_us.look_cam_offset.x, &hero_us.look_cam_offset.x) == 0.0f))) {
            *(s32 *)&((struct Hero *)&hero_us)->look_cam_offset_len_spd = 0;
            hero_camera_set(1);
            if (hero_us.look_cam_offset_len < 2.0f) hero_us.look_cam_offset_len = 2.0f;
        }
        copy_memory_aligned_us(hero_us.unk_1480, &hero_us, 0x30);
        *(vu0_q *)&hero_us.unk_14A0.x = D_L01_001E2B40[0];
        vec_set_length_us(&hero_us.unk_14A0, &hero_us.unk_14A0, 1.0f);
        vec3_cross_us(&hero_us.unk_1480[16], hero_us.unk_1480, &hero_us.unk_14A0);
        vec_set_length_us(&hero_us.unk_1480[16], &hero_us.unk_1480[16], 1.0f);
        vec3_cross_us(hero_us.unk_1480, &hero_us.unk_14A0, &hero_us.unk_1480[16]);
        vec_set_length_us(hero_us.unk_1480, hero_us.unk_1480, 1.0f);
        mat4_identity_us(&matrix);
        matrix_transpose_rotation_us(&matrix, hero_us.unk_1480);
        copy_memory_aligned_us(&hero_us.unk_14B0[0], &matrix, 0x30);
        if ((((struct Hero *)&hero_us)->unk_20.z > 0.99999f && hero_us.gravity_boots_on == 0 && !level_custom_gravity_us) || hero_us.state == 43 || hero_us.state == 44)
            fps_cam_frame_matrix_off(&hero_us.look_cam_matrix[0].x);
        else
            fps_cam_frame_matrix_on(&hero_us.look_cam_matrix[0].x);
        if (hero_us.state_type == 17) {
            target.q = *(vu0_q *)&hero_us.pos;
            target.f[2] += 0.1f;
        } else {
            vec_scale_us(&target, &hero_us.unk_14A0, 0.7f);
            vec_add_ba(&target, &target, &hero_us.pos);
        }
        option = display_is_50hz_us[0xA4];
        if (!option && (hero_us.state == 1 || hero_us.state == 29)) hero_us.look_cam_flags |= 8;
        if (hero_us.state_type == 3 || hero_us.state_type == 20) {
            if (hero_us.look_cam_limit_up != -DEG_TO_RAD(45.0f)) approach_float_us(&hero_us.look_cam_limit_up, -DEG_TO_RAD(45.0f), DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        } else {
            if (hero_us.look_cam_limit_up != -DEG_TO_RAD(60.0f)) approach_float_us(&hero_us.look_cam_limit_up, -DEG_TO_RAD(60.0f), DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        }
        m = (struct FpsCamCamState *)hero_us.look_cam_matrix;
        fps_cam_update_us(m, hero_pad_us, (u8 *)m - 0x20, (u8 *)m - 0x30, &target, option, 1.0f);
        hero_eye_update_us();
        if (hero_us.look_cam_mode && hero_us.item_slots[0].item != 9) {
            hero_us.lockon_strafing = 2;
            hero_us.move_angle = hero_us.look_cam_yaw;
            hero_us.move_dir = hero_us.look_cam_facing;
        }
    } else if (!display_is_50hz_us[0xA4]) {
        hero_us.look_cam_pitch = camera_transform_us.pitch;
        hero_us.look_cam_yaw = camera_transform_us.yaw;
        *(vu0_q *)&hero_us.look_cam_facing = camera_transform_us.vector;
        copy_memory_aligned_us(&hero_us.look_cam_matrix[0].x, &camera_transform_us.vector, 0x30);
        vec_set_length_us(&hero_us.look_cam_matrix[3], &hero_us.unk_10[16], hero_us.look_eye_height);
        vec_add_ab(&hero_us.look_cam_matrix[3], &hero_us.look_cam_matrix[3], &hero_us.pos);
        hero_us.look_eye = hero_us.look_cam_matrix[3];
    }
    if (hero_camera_allowed() || ((hero_us.state == 1 || hero_us.state == 29) && hero_us.look_cam_ready)) {
        if (!hero_us.look_cam_mode) {
            actor = hero_us.item_slots[0].moby;
            if (actor && actor->oclass != 71) {
                vec_sub_ab(&hero_us.unk_14BC[36], &actor->position, &hero_us.pos);
                vec_rotate_by_matrix_us(&hero_us.unk_14BC[36], (f32 *)&hero_us.unk_14BC[36], &hero_us.unk_10[48]);
                matrix_from_angles_xyz_us(&hero_us.unk_14BC[52], &actor->rotation);
            }
            hero_us.look_cam_mode = display_is_50hz_us[0xA4] ? display_is_50hz_us[0xA4] : 2;
            hero_us.unk_16A8 = 1.0f;
            hero_us.unk_16AC = 0;
            *(s32 *)&((struct Hero *)&hero_us)->pull_back = 0;
        }
    } else if (hero_us.state != 1 && hero_us.state != 29) hero_us.look_cam_mode = 0;
    if (!hero_us.body_kind && hero_us.look_cam_mode == 2) hero_fp_gun_place_us();
}
/* localdecomp:end func_L01_0050EE90 */
