#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_003161B8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3161B8;
typedef struct { u8 pad0[0x30]; V4_3161B8 pos; u8 pad40[0x30]; V4_3161B8 rot; } ObaniCameraCuboid;
typedef struct { u8 pad0[0x28]; s32 from; s32 to; s32 f30; s32 f34; } ObaniCameraFlightPvars;
__asm__(".extern D_L11_001DE75C, 16");
extern s32 obani_camera_flight_active;
__asm__(".extern D_L11_001DEF00, 16");
extern ObaniCameraCuboid *cuboids;
extern void camera_end_current(s32, s32);
extern void vec3_lerp(void *, void *, void *, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);

/* Flies the scripted camera from one cuboid to another over 170 frames, interpolating position
   and angles, using the moby's frame counter. When the flight is over it ends the current
   camera. */
void obani_camera_flight_update(u8 *moby)
{
    ObaniCameraFlightPvars *pvars = *(ObaniCameraFlightPvars **)(moby + 0x68);
    V4_3161B8 camera_pos;
    V4_3161B8 camera_angles;
    V4_3161B8 start_angles;
    V4_3161B8 end_angles;
    f32 progress;

    if (*(u16 *)(moby + 0x96) < 0xAA) {
        *(u16 *)(moby + 0x96) += 1;
    } else {
        camera_end_current(0, 0);
        obani_camera_flight_active = 0;
        pvars->f34 = 0;
        *(u16 *)(moby + 0x96) = 0xAA;
    }
    progress = (f32)*(u16 *)(moby + 0x96) / 170.0f;
    vec3_lerp(&camera_pos, &cuboids[pvars->from].pos, &cuboids[pvars->to].pos, progress);
    start_angles = cuboids[pvars->from].rot;
    end_angles = cuboids[pvars->to].rot;
    camera_angles.z = angle_add(angle_sub(end_angles.z, start_angles.z) * progress, start_angles.z);
    camera_angles.y = angle_add(angle_sub(end_angles.y, start_angles.y) * progress, start_angles.y);
    camera_angles.x = angle_add(angle_sub(end_angles.x, start_angles.x) * progress, start_angles.x);
    camera_scripted_set_position(0, &camera_pos);
    camera_scripted_set_angles(0, &camera_angles);
}
/* localdecomp:end func_L11_003161B8 */

/* localdecomp:start func_L11_00316318 */
#include "vu0.h"
typedef struct { u8 pad0[0x80]; V4_3161B8 pos; V4_3161B8 f90; u8 padA0[0x10]; V4_3161B8 fB0; u8 padC0[0x19E0 - 0xC0]; u8 *moby; u8 pad19E4[0x25C4 - 0x19E4]; s32 mode; } ObaniGravityHeroView;
extern ObaniGravityHeroView hero;
extern f32 obani_gravity_center_applied;
extern f32 obani_gravity_center_applied_y;
extern f32 obani_gravity_center[2];
extern u8 *moby_array;
extern u8 *moby_array_end;
extern s32 frame_counter;
extern s32 D_L11_001DE990;
extern V4_3161B8 coll_hit_point_obani;
extern u16 D_001A4DC0[];
extern u8 D_0014275F[];
extern u16 D_001A8C40[];
extern u8 story_flags[];
extern void obani_camera_flight_update(u8 *);
extern s32 moby_is_triggered(void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern void camera_reset_follow(s32, s32);
extern s32 timer_tick(void *);
extern s32 help_show(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 moby_is_class_500_to_540(void *);
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void music_request_track(s32, s32);
extern void objectives_refresh_all(void);
extern void func_L01_00415DC8(s32);

/* Update of level 11's controller moby. It starts the camera flight when its trigger fires,
   moves the hero between moons when he enters a cuboid in state 0x31, and switches the gravity
   center (copied into the hero block) according to which cuboid he is in. When the center
   changes it re-orients the affected mobys and drops them onto the ground. It also picks the
   music track for the current moon. */
void obani_gravity_controller_update(u8 *moby)
{
    s32 *pvars = *(s32 **)(moby + 0x68);
    u8 *p;
    s32 r;
    s32 n;
    s16 id;
    V4_3161B8 *pp;
    V4_3161B8 m;
    V4_3161B8 a;
    V4_3161B8 o[3];
    V4_3161B8 b;
    V4_3161B8 m2;
    V4_3161B8 o2;
    char buf[0x20];

    if (moby[0x20] == 0) {
        moby[0x20] = 1;
        moby[0x30] = 0xFF;
        *(V4_3161B8 *)&obani_gravity_center_applied = *(V4_3161B8 *)obani_gravity_center;
    }
    if (pvars[0x34 / 4] != 0) {
        D_001A4DC0[0] = 2;
        obani_camera_flight_update(moby);
    }
    if (moby[0x20] != 1) {
        return;
    }
    if (moby_is_triggered(moby_array + (pvars[0x30 / 4] << 8)) != 0 && pvars[0x38 / 4] == 0) {
        ObaniCameraCuboid *nd = &cuboids[pvars[0x28 / 4]];

        m = nd->pos;
        a = nd->rot;
        camera_scripted_set(0, &m, &a, 1, 0, 0);
        camera_scripted_set_position(0, &m);
        camera_scripted_set_angles(0, &a);
        pvars[0x34 / 4] = 1;
        obani_camera_flight_active = 1;
        pvars[0x38 / 4] = 1;
        D_0014275F[0] = 1;
    }
    if (point_in_cuboid(pp = &hero.pos, pvars[8 / 4], 0) != 0 && hero.mode == 0x31) {
        vu0_q t;
        u8 *h;

        *(f32 *)(hero.moby + 0x10) = 151.56f;
        *(f32 *)(hero.moby + 0x14) = 395.59f;
        *(f32 *)(hero.moby + 0x18) = 226.23f;
        h = hero.moby;
        t = *(vu0_q *)(h + 0x10);
        obani_gravity_center[1] = 400.0f;
        obani_gravity_center[0] = 200.0f;
        obani_gravity_center[2] = 200.0f;
        *(vu0_q *)pp = t;
        *(vu0_q *)&hero.fB0 = *(vu0_q *)obani_gravity_center;
        *(V4_3161B8 *)(*(u8 **)(h + 0x68) + 0x420) = *(V4_3161B8 *)(h + 0x10);
        camera_reset_follow(0, 1);
    }
    if (point_in_cuboid(&hero.pos, pvars[0x18 / 4], 0) != 0) {
        pvars[0x1C / 4] = 3000;
    } else if (timer_tick(&pvars[0x1C / 4]) != 0 && D_001A8C40[0] < 4 && help_show(0x15F7, 0x12E) != 0) {
        pvars[0x1C / 4] = 3000;
    }
    if (point_in_cuboid(pp = &hero.pos, pvars[0], 0) != 0 && hero.mode == 0x31) {
        vu0_q t;
        u8 *h;

        *(f32 *)(hero.moby + 0x10) = 151.56f;
        *(f32 *)(hero.moby + 0x14) = 395.59f;
        *(f32 *)(hero.moby + 0x18) = 226.23f;
        h = hero.moby;
        t = *(vu0_q *)(h + 0x10);
        obani_gravity_center[1] = 400.0f;
        obani_gravity_center[0] = 200.0f;
        obani_gravity_center[2] = 200.0f;
        *(vu0_q *)pp = t;
        *(vu0_q *)&hero.fB0 = *(vu0_q *)obani_gravity_center;
        *(V4_3161B8 *)(*(u8 **)(h + 0x68) + 0x420) = *(V4_3161B8 *)(h + 0x10);
        camera_reset_follow(0, 1);
    }
    if (point_in_cuboid(&hero.pos, pvars[0], 0) != 0) {
        if (obani_gravity_center[0] != 526.922f) {
            camera_reset_follow(0, 1);
        }
        obani_gravity_center[0] = 526.922f;
        obani_gravity_center[1] = 200.0f;
        obani_gravity_center[2] = 819.262f;
        *(vu0_q *)&hero.fB0 = *(vu0_q *)obani_gravity_center;
    } else if (point_in_cuboid(&hero.pos, pvars[1], 0) != 0) {
        r = 0;
        if (obani_gravity_center[0] != 200.0f) {
            r = frame_counter < 5;
            camera_reset_follow(0, 1);
        }
        obani_gravity_center[1] = 400.0f;
        obani_gravity_center[0] = 200.0f;
        obani_gravity_center[2] = 200.0f;
        *(vu0_q *)&hero.fB0 = *(vu0_q *)obani_gravity_center;
        if (r != 0) {
            hero_teleport(&hero.pos, &hero.f90, 0, 1);
            camera_reset_follow(0, 1);
        }
    }
    /* The gravity center changed: stand the enemies and crates up along the new gravity and put
       them on the ground. */
    if (obani_gravity_center_applied_y != obani_gravity_center[1]) {
        p = moby_array;
        *(V4_3161B8 *)&obani_gravity_center_applied = *(V4_3161B8 *)obani_gravity_center;
        for (; p < moby_array_end; p += 0x100) {
            id = *(s16 *)(p + 0xAA);
            if (id == 0x9B9 || id == 0xF05 || id == 0x1B6C || id == 0x1BF6 || moby_is_class_500_to_540(p) != 0 || *(s16 *)(p + 0xAA) == 0x1C08) {
                *(u16 *)(p + 0x34) |= 0x100;
                gravity_direction(p + 0x10, &m, 0);
                matrix_align_to_down(p + 0xC0, &m, o);
                vec_set_length(&a, p + 0xE0, 0.5f);
                vec_set_length(&b, p + 0xE0, -4.0f);
                vec_add_ab(&a, &a, p + 0x10);
                vec_add_ab(&b, &b, p + 0x10);
                if (coll_line(&a, &b, 2, p, 0) != 0) {
                    *(V4_3161B8 *)(p + 0x10) = coll_hit_point_obani;
                    vec_set_length(&b, p + 0xE0, -0.1f);
                    vec_add_ab(p + 0x10, &b, p + 0x10);
                    gravity_direction(p + 0x10, &m2, 0);
                    matrix_align_to_down(p + 0xC0, &m2, &o2);
                }
            }
        }
    }
    if (point_in_cuboid(&hero.pos, pvars[0], 0) != 0) {
        music_request_track(pvars[0x20 / 4], -1);
        n = 4;
        if (D_L11_001DE990 != n) {
            func_L01_00415DC8(n);
            D_L11_001DE990 = n;
        }
    } else {
        if (story_flags[0x7F] == 0) {
            story_flags[0x21] = 1;
            objectives_refresh_all();
            story_flags[0x7F] = 1;
            objectives_refresh_all();
        }
        music_request_track(pvars[0x24 / 4], -1);
        n = 3;
        if (D_L11_001DE990 != n) {
            func_L01_00415DC8(n);
            D_L11_001DE990 = n;
        }
    }
}
/* localdecomp:end func_L11_00316318 */
