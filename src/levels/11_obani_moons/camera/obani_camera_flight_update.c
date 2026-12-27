#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/camera_types.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L11_003161B8 */
__asm__(".extern D_L11_001DE75C, 16");
extern s32 obani_camera_flight_active;
__asm__(".extern D_L11_001DEF00, 16");
extern Cuboid *cuboids;
extern void camera_end_current(s32, s32);
extern void vec3_lerp(void *, void *, void *, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);

/* Flies the scripted camera from one cuboid to another over 170 frames, interpolating position
   and angles, using the moby's frame counter. When the flight is over it ends the current
   camera. */
void obani_camera_flight_update(struct Moby *moby)
{
    struct ObaniGravityControllerVars *pvars = moby->pvar;
    vu0_v4 camera_pos;
    vu0_v4 camera_angles;
    vu0_v4 start_angles;
    vu0_v4 end_angles;
    f32 progress;

    if (moby->state_time < 0xAA) {
        moby->state_time += 1;
    } else {
        camera_end_current(0, 0);
        obani_camera_flight_active = 0;
        pvars->unk_34 = 0;
        moby->state_time = 0xAA;
    }
    progress = (f32)moby->state_time / 170.0f;
    vec3_lerp(&camera_pos, &cuboids[pvars->from].position, &cuboids[pvars->cuboid_index5].position, progress);
    start_angles = cuboids[pvars->from].angles;
    end_angles = cuboids[pvars->cuboid_index5].angles;
    camera_angles.z = angle_add(angle_sub(end_angles.z, start_angles.z) * progress, start_angles.z);
    camera_angles.y = angle_add(angle_sub(end_angles.y, start_angles.y) * progress, start_angles.y);
    camera_angles.x = angle_add(angle_sub(end_angles.x, start_angles.x) * progress, start_angles.x);
    camera_scripted_set_position(0, &camera_pos);
    camera_scripted_set_angles(0, &camera_angles);
}
/* localdecomp:end func_L11_003161B8 */

/* localdecomp:start func_L11_00316318 */
#include "vu0.h"
extern struct Hero hero;
extern f32 obani_gravity_center_applied;
extern f32 obani_gravity_center_applied_y;
extern f32 obani_gravity_center[2];
extern struct Moby *moby_array;
extern u8 *moby_array_end;
extern s32 frame_counter;
extern s32 D_L11_001DE990;
extern vu0_v4 coll_hit_point_obani;
extern u16 D_001A4DC0[];
extern u8 D_0014275F[];
extern u16 D_001A8C40[];
extern u8 story_flags[];
extern void obani_camera_flight_update(struct Moby *);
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
extern void overlay_screen_set_word_94(s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x420];
    /* 0x420 */ vu0_v4 unk_420;
} ObaniGravityControllerUpdateVars;


/* Update of level 11's controller moby. It starts the camera flight when its trigger fires,
   moves the hero between moons when he enters a cuboid in state 0x31, and switches the gravity
   center (copied into the hero block) according to which cuboid he is in. When the center
   changes it re-orients the affected mobys and drops them onto the ground. It also picks the
   music track for the current moon. */
void obani_gravity_controller_update(struct Moby *moby)
{
    struct ObaniGravityControllerVars *pvars = moby->pvar;
    struct Moby *p;
    s32 r;
    s32 n;
    s16 id;
    vu0_v4 *pp;
    vu0_v4 m;
    vu0_v4 a;
    vu0_v4 o[3];
    vu0_v4 b;
    vu0_v4 m2;
    vu0_v4 o2;
    char buf[0x20];

    if (moby->state == 0) {
        moby->state = 1;
        moby->update_dist = 0xFF;
        *(vu0_v4 *)&obani_gravity_center_applied = *(vu0_v4 *)obani_gravity_center;
    }
    if (pvars->unk_34 != 0) {
        D_001A4DC0[0] = 2;
        obani_camera_flight_update(moby);
    }
    if (moby->state != 1) {
        return;
    }
    if (moby_is_triggered((u8 *)moby_array + (pvars->moby_index << 8)) != 0 && pvars->unk_38 == 0) {
        Cuboid *nd = &cuboids[pvars->from];

        m = nd->position;
        a = nd->angles;
        camera_scripted_set(0, &m, &a, 1, 0, 0);
        camera_scripted_set_position(0, &m);
        camera_scripted_set_angles(0, &a);
        pvars->unk_34 = 1;
        obani_camera_flight_active = 1;
        pvars->unk_38 = 1;
        D_0014275F[0] = 1;
    }
    if (point_in_cuboid(pp = &hero.pos, pvars->cuboid_index3, 0) != 0 && hero.state == 0x31) {
        vu0_q t;
        struct Moby *h;

        hero.vehicle_moby->position.x = 151.56f;
        hero.vehicle_moby->position.y = 395.59f;
        hero.vehicle_moby->position.z = 226.23f;
        h = hero.vehicle_moby;
        t = *(vu0_q *)&h->position;
        obani_gravity_center[1] = 400.0f;
        obani_gravity_center[0] = 200.0f;
        obani_gravity_center[2] = 200.0f;
        *(vu0_q *)pp = t;
        *(vu0_q *)&hero.gravity_point = *(vu0_q *)obani_gravity_center;
        ((ObaniGravityControllerUpdateVars *)h->pvar)->unk_420 = h->position;
        camera_reset_follow(0, 1);
    }
    if (point_in_cuboid(&hero.pos, pvars->cuboid_index4, 0) != 0) {
        pvars->timer = 3000;
    } else if (timer_tick(&pvars->timer) != 0 && D_001A8C40[0] < 4 && help_show(0x15F7, 0x12E) != 0) {
        pvars->timer = 3000;
    }
    if (point_in_cuboid(pp = &hero.pos, pvars->cuboid_index, 0) != 0 && hero.state == 0x31) {
        vu0_q t;
        struct Moby *h;

        hero.vehicle_moby->position.x = 151.56f;
        hero.vehicle_moby->position.y = 395.59f;
        hero.vehicle_moby->position.z = 226.23f;
        h = hero.vehicle_moby;
        t = *(vu0_q *)&h->position;
        obani_gravity_center[1] = 400.0f;
        obani_gravity_center[0] = 200.0f;
        obani_gravity_center[2] = 200.0f;
        *(vu0_q *)pp = t;
        *(vu0_q *)&hero.gravity_point = *(vu0_q *)obani_gravity_center;
        ((ObaniGravityControllerUpdateVars *)h->pvar)->unk_420 = h->position;
        camera_reset_follow(0, 1);
    }
    if (point_in_cuboid(&hero.pos, pvars->cuboid_index, 0) != 0) {
        if (obani_gravity_center[0] != 526.922f) {
            camera_reset_follow(0, 1);
        }
        obani_gravity_center[0] = 526.922f;
        obani_gravity_center[1] = 200.0f;
        obani_gravity_center[2] = 819.262f;
        *(vu0_q *)&hero.gravity_point = *(vu0_q *)obani_gravity_center;
    } else if (point_in_cuboid(&hero.pos, pvars->cuboid_index2, 0) != 0) {
        r = 0;
        if (obani_gravity_center[0] != 200.0f) {
            r = frame_counter < 5;
            camera_reset_follow(0, 1);
        }
        obani_gravity_center[1] = 400.0f;
        obani_gravity_center[0] = 200.0f;
        obani_gravity_center[2] = 200.0f;
        *(vu0_q *)&hero.gravity_point = *(vu0_q *)obani_gravity_center;
        if (r != 0) {
            hero_teleport(&hero.pos, &hero.rot, 0, 1);
            camera_reset_follow(0, 1);
        }
    }
    /* The gravity center changed: stand the enemies and crates up along the new gravity and put
       them on the ground. */
    if (obani_gravity_center_applied_y != obani_gravity_center[1]) {
        p = moby_array;
        *(vu0_v4 *)&obani_gravity_center_applied = *(vu0_v4 *)obani_gravity_center;
        for (; (u8 *)p < moby_array_end; p++) {
            id = p->oclass;
            if (id == 0x9B9 || id == 0xF05 || id == 0x1B6C || id == 0x1BF6 || moby_is_class_500_to_540(p) != 0 || p->oclass == 0x1C08) {
                p->mode_flags |= 0x100;
                gravity_direction(&p->position, &m, 0);
                matrix_align_to_down(&p->matrix[0], &m, o);
                vec_set_length(&a, &p->matrix[2], 0.5f);
                vec_set_length(&b, &p->matrix[2], -4.0f);
                vec_add_ab(&a, &a, &p->position);
                vec_add_ab(&b, &b, &p->position);
                if (coll_line(&a, &b, 2, p, 0) != 0) {
                    p->position = coll_hit_point_obani;
                    vec_set_length(&b, &p->matrix[2], -0.1f);
                    vec_add_ab(&p->position, &b, &p->position);
                    gravity_direction(&p->position, &m2, 0);
                    matrix_align_to_down(&p->matrix[0], &m2, &o2);
                }
            }
        }
    }
    if (point_in_cuboid(&hero.pos, pvars->cuboid_index, 0) != 0) {
        music_request_track(pvars->track_20, -1);
        n = 4;
        if (D_L11_001DE990 != n) {
            overlay_screen_set_word_94(n);
            D_L11_001DE990 = n;
        }
    } else {
        if (story_flags[0x7F] == 0) {
            story_flags[0x21] = 1;
            objectives_refresh_all();
            story_flags[0x7F] = 1;
            objectives_refresh_all();
        }
        music_request_track(pvars->track_24, -1);
        n = 3;
        if (D_L11_001DE990 != n) {
            overlay_screen_set_word_94(n);
            D_L11_001DE990 = n;
        }
    }
}
/* localdecomp:end func_L11_00316318 */
