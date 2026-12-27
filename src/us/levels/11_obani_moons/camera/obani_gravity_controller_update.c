#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/camera_types.h"
#include "structs/cuboid.h"

extern s32 D_L11_001DE75C_00315F10;
extern Cuboid *D_L11_001DEF00_00315F10;
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);

/* localdecomp:start func_L11_00315F10 */
#include "vu0.h"
extern struct Hero hero_us;
extern f32 D_L11_001E0540_00315F10;
extern f32 D_L11_001E0544_00315F10;
extern f32 D_L11_001DEA50_00315F10[2];
extern struct Moby *D_L11_001DEE1C_00315F10;
extern u8 *D_L11_001DEE20_00315F10;
extern s32 D_L11_001DE940_00315F10;
extern s32 D_L11_001DE990_00315F10;
extern vu0_v4 D_L11_001E84E0_00315F10;
extern u16 D_001A4DC0[];
extern u8 D_0014275F[];
extern u16 D_001A8C40[];
extern u8 story_flags_us[];
extern void obani_camera_flight_update(struct Moby *);
extern s32 moby_is_triggered(void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void camera_reset_follow(s32, s32);
extern s32 timer_tick_us(void *);
extern s32 help_show(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 moby_is_class_500_to_540_us(void *);
extern void gravity_direction_us(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void music_request_track(s32, s32);
extern void objectives_refresh_all_us(void);
extern void overlay_screen_set_word_94(s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x420];
    /* 0x420 */ vu0_v4 unk_420;
} ObaniGravityControllerUpdateVarsView;


/* Update of level 11's controller moby. It starts the camera flight when its trigger fires, moves
   the hero between moons when he enters a cuboid in state 0x31, and switches the gravity center
   (copied into the hero block) according to which cuboid he is in. When the center changes it
   re-orients the affected mobys and drops them onto the ground. It also picks the music track for
   the current moon. */
void obani_gravity_controller_update_us(struct Moby *a0)
{
    struct ObaniGravityControllerVars *v = a0->pvar;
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

    if (a0->state == 0) {
        a0->state = 1;
        a0->update_dist = 0xFF;
        *(vu0_v4 *)&D_L11_001E0540_00315F10 = *(vu0_v4 *)D_L11_001DEA50_00315F10;
    }
    if (v->unk_34 != 0) {
        D_001A4DC0[0] = 2;
        obani_camera_flight_update(a0);
    }
    if (a0->state != 1) {
        return;
    }
    if (moby_is_triggered((u8 *)D_L11_001DEE1C_00315F10 + (v->moby_index << 8)) != 0 && v->unk_38 == 0) {
        Cuboid *nd = &D_L11_001DEF00_00315F10[v->from];

        m = nd->position;
        a = nd->angles;
        camera_scripted_set(0, &m, &a, 1, 0, 0);
        camera_scripted_set_position(0, &m);
        camera_scripted_set_angles(0, &a);
        v->unk_34 = 1;
        D_L11_001DE75C_00315F10 = 1;
        v->unk_38 = 1;
        D_0014275F[0] = 1;
    }
    if (point_in_cuboid_us(pp = &hero_us.pos, v->cuboid_index3, 0) != 0 && hero_us.state == 0x31) {
        vu0_q t;
        struct Moby *h;

        hero_us.vehicle_moby->position.x = 151.56f;
        hero_us.vehicle_moby->position.y = 395.59f;
        hero_us.vehicle_moby->position.z = 226.23f;
        h = hero_us.vehicle_moby;
        t = *(vu0_q *)&h->position;
        D_L11_001DEA50_00315F10[1] = 400.0f;
        D_L11_001DEA50_00315F10[0] = 200.0f;
        D_L11_001DEA50_00315F10[2] = 200.0f;
        *(vu0_q *)pp = t;
        *(vu0_q *)&hero_us.gravity_point = *(vu0_q *)D_L11_001DEA50_00315F10;
        ((ObaniGravityControllerUpdateVarsView *)h->pvar)->unk_420 = h->position;
        camera_reset_follow(0, 1);
    }
    if (point_in_cuboid_us(&hero_us.pos, v->cuboid_index4, 0) != 0) {
        v->timer = 3600;
    } else if (timer_tick_us(&v->timer) != 0 && D_001A8C40[0] < 4 && help_show(0x15F7, 0x12E) != 0) {
        v->timer = 3600;
    }
    if (point_in_cuboid_us(pp = &hero_us.pos, v->cuboid_index, 0) != 0 && hero_us.state == 0x31) {
        vu0_q t;
        struct Moby *h;

        hero_us.vehicle_moby->position.x = 151.56f;
        hero_us.vehicle_moby->position.y = 395.59f;
        hero_us.vehicle_moby->position.z = 226.23f;
        h = hero_us.vehicle_moby;
        t = *(vu0_q *)&h->position;
        D_L11_001DEA50_00315F10[1] = 400.0f;
        D_L11_001DEA50_00315F10[0] = 200.0f;
        D_L11_001DEA50_00315F10[2] = 200.0f;
        *(vu0_q *)pp = t;
        *(vu0_q *)&hero_us.gravity_point = *(vu0_q *)D_L11_001DEA50_00315F10;
        ((ObaniGravityControllerUpdateVarsView *)h->pvar)->unk_420 = h->position;
        camera_reset_follow(0, 1);
    }
    if (point_in_cuboid_us(&hero_us.pos, v->cuboid_index, 0) != 0) {
        if (D_L11_001DEA50_00315F10[0] != 526.922f) {
            camera_reset_follow(0, 1);
        }
        D_L11_001DEA50_00315F10[0] = 526.922f;
        D_L11_001DEA50_00315F10[1] = 200.0f;
        D_L11_001DEA50_00315F10[2] = 819.262f;
        *(vu0_q *)&hero_us.gravity_point = *(vu0_q *)D_L11_001DEA50_00315F10;
    } else if (point_in_cuboid_us(&hero_us.pos, v->cuboid_index2, 0) != 0) {
        r = 0;
        if (D_L11_001DEA50_00315F10[0] != 200.0f) {
            r = D_L11_001DE940_00315F10 < 5;
            camera_reset_follow(0, 1);
        }
        D_L11_001DEA50_00315F10[1] = 400.0f;
        D_L11_001DEA50_00315F10[0] = 200.0f;
        D_L11_001DEA50_00315F10[2] = 200.0f;
        *(vu0_q *)&hero_us.gravity_point = *(vu0_q *)D_L11_001DEA50_00315F10;
        if (r != 0) {
            hero_teleport(&hero_us.pos, &hero_us.rot, 0, 1);
            camera_reset_follow(0, 1);
        }
    }
    if (D_L11_001E0544_00315F10 != D_L11_001DEA50_00315F10[1]) {
        p = D_L11_001DEE1C_00315F10;
        *(vu0_v4 *)&D_L11_001E0540_00315F10 = *(vu0_v4 *)D_L11_001DEA50_00315F10;
        for (; (u8 *)p < D_L11_001DEE20_00315F10; p++) {
            id = p->oclass;
            if (id == 0x9B9 || id == 0xF05 || id == 0x1B6C || id == 0x1BF6 || moby_is_class_500_to_540_us(p) != 0 || p->oclass == 0x1C08) {
                p->mode_flags |= 0x100;
                gravity_direction_us(&p->position, &m, 0);
                matrix_align_to_down(&p->matrix[0], &m, o);
                vec_set_length_us(&a, &p->matrix[2], 0.5f);
                vec_set_length_us(&b, &p->matrix[2], -4.0f);
                vec_add_ab(&a, &a, &p->position);
                vec_add_ab(&b, &b, &p->position);
                if (coll_line_us(&a, &b, 2, p, 0) != 0) {
                    p->position = D_L11_001E84E0_00315F10;
                    vec_set_length_us(&b, &p->matrix[2], -0.1f);
                    vec_add_ab(&p->position, &b, &p->position);
                    gravity_direction_us(&p->position, &m2, 0);
                    matrix_align_to_down(&p->matrix[0], &m2, &o2);
                }
            }
        }
    }
    if (point_in_cuboid_us(&hero_us.pos, v->cuboid_index, 0) != 0) {
        music_request_track(v->track_20, -1);
        n = 4;
        if (D_L11_001DE990_00315F10 != n) {
            overlay_screen_set_word_94(n);
            D_L11_001DE990_00315F10 = n;
        }
    } else {
        if (story_flags_us[0x7F] == 0) {
            story_flags_us[0x21] = 1;
            objectives_refresh_all_us();
            story_flags_us[0x7F] = 1;
            objectives_refresh_all_us();
        }
        music_request_track(v->track_24, -1);
        n = 3;
        if (D_L11_001DE990_00315F10 != n) {
            overlay_screen_set_word_94(n);
            D_L11_001DE990_00315F10 = n;
        }
    }
}
/* localdecomp:end func_L11_00315F10 */
