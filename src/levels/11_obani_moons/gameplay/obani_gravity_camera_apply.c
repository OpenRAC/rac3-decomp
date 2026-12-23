#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_003C7B60 */
typedef struct {
    u8 pad_0[0x70];
    u8 *follow;              /* 0x70 */
    u8 pad_74[0x84 - 0x74];
    s16 record_index;        /* 0x84 */
    s16 cls;                 /* 0x86 */
    u8 pad_88[0x94 - 0x88];
    s32 player;              /* 0x94 */
} ObaniGravityCameraObject;

typedef struct {
    u8 pad_0[0x20];
    s32 state;               /* 0x20 */
    f32 start_distance;      /* 0x24 */
    s32 override_cuboids[6]; /* 0x28 */
    f32 near_distance;       /* 0x40 */
    f32 near_height;         /* 0x44 */
    f32 far_distance;        /* 0x48 */
    f32 far_height;          /* 0x4C */
    s32 steer_delay;         /* 0x50 */
} ObaniGravityCameraVars;

typedef struct {
    f32 x, y, z;             /* 0x00 */
    u8 pad_C[0x1C - 0xC];
    ObaniGravityCameraVars *m;             /* 0x1C */
} ObaniGravityCameraRecord;

typedef struct {
    u8 pad_0[0x80];
    f32 pos[4];              /* 0x80 */
    u8 pad_90[0xB0 - 0x90];
    f32 posB0[4];            /* 0xB0 */
    u8 pad_C0[0x170 - 0xC0];
    f32 f170;                /* 0x170 */
    u8 pad_174[0x46E - 0x174];
    u8 b46E;                 /* 0x46E */
    u8 pad_46F[0x4F0 - 0x46F];
    f32 f4F0;                /* 0x4F0 */
    u8 pad_4F4[0x1434 - 0x4F4];
    s16 h1434;               /* 0x1434 */
    u8 pad_1436[0x25C0 - 0x1436];
    u8 *body;                /* 0x25C0 */
    s32 state;               /* 0x25C4 */
    u8 pad_25C8[0x25CC - 0x25C8];
    s32 f25CC;               /* 0x25CC */
    u8 pad_25D0[0x25E4 - 0x25D0];
    u8 vehicle_mode;         /* 0x25E4 */
} ObaniGravityCameraHeroView;

extern ObaniGravityCameraHeroView hero;
typedef struct { u8 pad_100[0x100]; f32 right_x; f32 right_y; } CameraRightStickPad;

extern u8 *camera_instances_obani;
extern u8 game_cameras[];
extern s32 level_custom_gravity;
extern s32 level_current;
extern s32 hero_state[];
extern CameraRightStickPad *hero_pad;
__asm__(".extern D_L11_001DE990, 4");
extern s32 D_L11_001DE990;
extern u8 hero_position[];
extern u8 hero_gravity_center[];

extern f32 D_001DE4B4_sda;
__asm__(".extern D_001DE4B4_sda, 4");
extern f32 D_001DE4B8_sda;
__asm__(".extern D_001DE4B8_sda, 4");
extern f32 D_001DE4BC_sda;
__asm__(".extern D_001DE4BC_sda, 4");
extern f32 D_001DE4C0_sda;
__asm__(".extern D_001DE4C0_sda, 4");
extern f32 D_001DE4C4_sda;
__asm__(".extern D_001DE4C4_sda, 4");
extern f32 D_001DE4C8_sda;
__asm__(".extern D_001DE4C8_sda, 4");
extern f32 D_001DE4CC_sda;
__asm__(".extern D_001DE4CC_sda, 4");
extern f32 D_001DE4D0_sda;
__asm__(".extern D_001DE4D0_sda, 4");
extern f32 D_001DE4D4_sda;
__asm__(".extern D_001DE4D4_sda, 4");
extern f32 D_001DE4D8_sda;
__asm__(".extern D_001DE4D8_sda, 4");
extern f32 D_001DE4DC_sda;
__asm__(".extern D_001DE4DC_sda, 4");
extern f32 D_001DE4E0_sda;
__asm__(".extern D_001DE4E0_sda, 4");

extern f32 vec_distance(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 timer_tick(void *);
extern s32 camera_follow_release(u8 *);
extern s32 camera_follow_claim(u8 *);
extern f32 gravity_height_at(void *);
extern void camera_no_push_back(s32);
extern void camera_set_arm_drag(s32, s32);
extern void camera_look_blend_on(s32);
extern void camera_look_springs_h(s32, f32, f32);
extern void camera_steer_at(s32, f32 *, f32, f32);
extern f32 hero_ticks_to_land(f32, f32, f32);
extern void func_L11_003C36A8(s32, f32, f32);
extern void func_L11_003C3650(s32, f32, f32);
extern void camera_set_look_height(s32, s32, f32, f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_set_height(s32, f32, f32);
extern void camera_set_tilt(s32, f32);

/* Applies a camera volume while its conditions hold (the special gravity flag, or hero state
   0x86 on level 16): claims the follow camera and sets its distance, height, spring and tilt
   values, from the override cuboid the hero is in, from his movement or vehicle state, or
   blended by how far he has moved since the volume started. Releases the camera when the
   conditions fail. */
void obani_gravity_camera_apply(ObaniGravityCameraObject *level_camera)
{
    ObaniGravityCameraRecord *record;
    ObaniGravityCameraVars *vars;
    ObaniGravityCameraObject *follow_camera;
    u8 *camera_obj;
    u8 *camera;
    CameraRightStickPad *pad;
    f32 center[4];
    s32 frames_to_land;
    s32 i;
    s32 cuboid;

    record = (ObaniGravityCameraRecord *)(level_camera->record_index * 0x20 + (u32)camera_instances_obani);
    vars = record->m;
    if (vars->state == 0) {
        if (!level_custom_gravity &&
            (level_current != 0x10 || hero_state[0] != 0x86))
            return;
        center[0] = record->x;
        center[1] = record->y;
        center[2] = record->z;
        center[3] = 0.0f;
        vars->start_distance = vec_distance(center, hero_gravity_center);
        vars->state = 1;
        return;
    }

    camera = (u8 *)game_cameras + level_camera->player * 0x460;
    camera_obj = *(u8 **)(camera + 0x50);
    if (*(s16 *)(camera_obj + 0x86) != 0 ||
        !(level_custom_gravity ||
          (level_current == 0x10 && hero_state[0] == 0x86))) {
        if (gravity_height_at((u8 *)game_cameras + level_camera->player * 0x460) >
            D_001DE4E0_sda) {
            if (level_current != 0xB)
                D_L11_001DE990 = 3;
        } else if (level_current != 0xB) {
            D_L11_001DE990 = 0;
        }
        camera_follow_release((u8 *)level_camera);
        return;
    }

    if (camera_follow_claim((u8 *)level_camera) <= 0)
        return;
    i = 0;
    do {
        cuboid = vars->override_cuboids[i];
        if (cuboid < 0)
            break;
        if (point_in_cuboid(hero_position, cuboid, 0) != 0) {
            func_L11_003C36A8(level_camera->player, 0.04f, 0.2f);
            camera_set_distance(level_camera->player, 0, vars->near_distance, 0.003f);
            camera_set_height(level_camera->player, vars->near_height, 0.003f);
            return;
        }
        i++;
    } while (i < 6);

    if (hero.vehicle_mode == 2) {
        if (hero.h1434 != 0 || hero.state == 0x5F ||
            __builtin_fabsf(hero_pad->right_x) >= 0.3f ||
            __builtin_fabsf(hero_pad->right_y) >= 0.3f) {
            camera_no_push_back(level_camera->player);
            camera_set_arm_drag(level_camera->player, 0);
        }
    } else {
        camera_no_push_back(level_camera->player);
        camera_set_arm_drag(level_camera->player, 0);
    }
    camera_look_blend_on(level_camera->player);
    camera_look_springs_h(level_camera->player, D_001DE4B8_sda, 0.2f);
    if (timer_tick(&vars->steer_delay) != 0 && !(0.005f < hero.f170)) {
        camera_steer_at(level_camera->player, (f32 *)((u8 *)hero.body + 0xC0),
                          0.0052359877f, 0.0f);
    }
    if (__builtin_fabsf(hero_pad->right_x) >= 0.3f ||
        __builtin_fabsf(hero_pad->right_y) >= 0.3f)
        vars->steer_delay = 0xFA;

    {

        if (hero.vehicle_mode == 2) {
            /* Retail reads the player index through the incoming $s3 before it loads
             * the camera into that register. Florana's `camera_volume_apply` has the same lookup. */
            u8 *gc2 = (u8 *)game_cameras + follow_camera->player * 0x460;
            follow_camera = *(ObaniGravityCameraObject **)(gc2 + 0x50);
            *(s32 *)(follow_camera->follow + 0x270) = 2;
            frames_to_land = 0;
            if (hero.b46E)
                frames_to_land = (s32)hero_ticks_to_land(90.0f, hero.f4F0, -1.0f);
            if (hero.state == 0x5F &&
                (!hero.b46E || frames_to_land >= 0x11)) {
                camera_look_springs_h(follow_camera->player, 0.5f, 1.0f);
                func_L11_003C36A8(follow_camera->player, 0.05f, 0.2f);
                func_L11_003C3650(follow_camera->player, 0.04f, 0.0f);
                camera_set_look_height(follow_camera->player, 0, D_001DE4D8_sda, 0.005f);
                camera_set_distance(follow_camera->player, 1, D_001DE4CC_sda, 0.01f);
                camera_set_height(follow_camera->player, D_001DE4D0_sda, 0.01f);
                {
                    f32 radians_per_degree = 0.017453292f;
                    camera_set_tilt(follow_camera->player, D_001DE4DC_sda * radians_per_degree);
                }
            } else {
                f32 f;
                f32 a;
                f32 b;
                f32 t;
                camera_set_look_height(follow_camera->player, 0, D_001DE4D4_sda, 0.03f);
                if (hero.f25CC == 2)
                    func_L11_003C36A8(follow_camera->player, 0.04f, 0.2f);
                else
                    func_L11_003C36A8(follow_camera->player, 0.015f, 0.2f);
                f = vec_distance(hero_position, hero_position + 0x30);
                f = f - vars->start_distance;
                if (D_001DE4B4_sda < f)
                    f = D_001DE4B4_sda;
                else if (f < 0.0f)
                    f = 0.0f;
                t = f / D_001DE4B4_sda;
                a = (D_001DE4C4_sda - D_001DE4BC_sda) * t + D_001DE4BC_sda;
                b = (D_001DE4C8_sda - D_001DE4C0_sda) * t + D_001DE4C0_sda;
                camera_set_distance(follow_camera->player, 1, a, 0.005f);
                camera_set_height(follow_camera->player, b, 0.005f);
            }
            {
                f32 f;
                f = gravity_height_at((u8 *)game_cameras + follow_camera->player * 0x460);
                if (D_001DE4E0_sda < f)
                    D_L11_001DE990 = 3;
                else
                    D_L11_001DE990 = 0;
            }
            return;
        }

        if (hero.state == 0x86) {
            func_L11_003C36A8(level_camera->player, 0.05f, 0.2f);
            func_L11_003C3650(level_camera->player, 0.04f, 0.0f);
            if (level_current == 0x10) {
                camera_set_look_height(level_camera->player, 0, 0.5f, 0.04f);
                camera_set_distance(level_camera->player, 0, 4.0f, 0.002f);
                camera_set_height(level_camera->player, 2.0f, 0.04f);
            } else {
                camera_set_look_height(level_camera->player, 0, 1.0f, 0.04f);
                camera_set_distance(level_camera->player, 0, 2.0f, 0.002f);
                camera_set_height(level_camera->player, 7.0f, 0.04f);
            }
            return;
        }

        if (hero.f25CC == 2) {
            if (level_current == 0xB) {
                camera_set_distance(level_camera->player, 0, 4.0f, 0.003f);
                camera_set_height(level_camera->player, 7.5f, 0.003f);
            }
            func_L11_003C36A8(level_camera->player, 0.04f, 0.2f);
        } else {
            func_L11_003C36A8(level_camera->player, 0.015f, 0.2f);
        }

        if (hero.f25CC == 5) {
            camera_set_distance(level_camera->player, 0, 4.0f, 0.003f);
            camera_set_height(level_camera->player, 6.0f, 0.003f);
            if (level_current == 0xB) {
                camera_set_distance(level_camera->player, 0, 4.0f, 0.003f);
                camera_set_height(level_camera->player, 7.5f, 0.003f);
            }
            return;
        }

    }
    {
        f32 f;
        f32 a;
        f32 b;
        f32 t;
        f = vec_distance(hero.pos, hero.posB0);
        f = f - vars->start_distance;
        if (level_current == 0xB) {
            if (f > 31.0f)
                f -= 31.0f;
            else if (f > 29.0f)
                f -= 29.0f;
            else if (f > 17.0f)
                f -= 17.0f;
        }
        if (f > D_001DE4B4_sda)
            f = D_001DE4B4_sda;
        else if (f < 0.0f)
            f = 0.0f;
        t = f / D_001DE4B4_sda;
        if (level_current == 0xB) {
            vars->near_distance = 7.0f;
            vars->near_height = 4.0f;
        }
        a = (vars->far_distance - vars->near_distance) * t + vars->near_distance;
        b = (vars->far_height - vars->near_height) * t + vars->near_height;
        camera_set_distance(level_camera->player, 0, a, 0.003f);
        camera_set_height(level_camera->player, b, 0.003f);
    }
    return;
}
/* localdecomp:end func_L11_003C7B60 */

/* localdecomp:start func_L11_003C84F0 */
/* Camera volume update entry: runs `obani_gravity_camera_apply` and returns 0. */
s32 obani_gravity_camera_update(ObaniGravityCameraObject *level_camera) {
    obani_gravity_camera_apply(level_camera);
    return 0;
}
/* localdecomp:end func_L11_003C84F0 */
