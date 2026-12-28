#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"

/* NTSC-U Obani Moons camera has a 300-frame timer and a threshold of 20. */
/* localdecomp:start func_L11_003C59E0 */

typedef struct {
    u8 pad_0[0x20];
    s32 state;               /* 0x20 */
    f32 distance;                 /* 0x24 */
    s32 ids[6];              /* 0x28 */
    f32 distance2;                 /* 0x40 */
    f32 height;                 /* 0x44 */
    f32 far_distance;                 /* 0x48 */
    f32 far_height;                 /* 0x4C */
    s32 timer;               /* 0x50 */
} ObaniGravityCameraVars;

typedef struct {
    f32 x, y, z;             /* 0x00 */
    u8 pad_C[0x1C - 0xC];
    ObaniGravityCameraVars *m;             /* 0x1C */
} ObaniGravityCameraRecord;


extern struct Hero hero_us;

extern u8 *camera_instances_obani_us;
extern u8 game_cameras_obani_us[];
extern s32 level_custom_gravity_obani;
extern s32 level_current_us;
extern s32 hero_state_us[];
extern struct Pad *hero_pad_us;
__asm__(".extern D_L11_001DE990, 4");
extern s32 D_L11_001DE990;
extern u8 hero_position_us[];
extern u8 hero_gravity_center[];

extern f32 D_L11_001DE4E4_sda;
__asm__(".extern D_L11_001DE4E4_sda, 4");
extern f32 D_L11_001DE4E8_sda;
__asm__(".extern D_L11_001DE4E8_sda, 4");
extern f32 D_L11_001DE4EC_sda;
__asm__(".extern D_L11_001DE4EC_sda, 4");
extern f32 D_L11_001DE4F0_sda;
__asm__(".extern D_L11_001DE4F0_sda, 4");
extern f32 D_L11_001DE4F4_sda;
__asm__(".extern D_L11_001DE4F4_sda, 4");
extern f32 D_L11_001DE4F8_sda;
__asm__(".extern D_L11_001DE4F8_sda, 4");
extern f32 D_L11_001DE4FC_sda;
__asm__(".extern D_L11_001DE4FC_sda, 4");
extern f32 D_L11_001DE500_sda;
__asm__(".extern D_L11_001DE500_sda, 4");
extern f32 D_L11_001DE504_sda;
__asm__(".extern D_L11_001DE504_sda, 4");
extern f32 D_L11_001DE508_sda;
__asm__(".extern D_L11_001DE508_sda, 4");
extern f32 D_L11_001DE50C_sda;
__asm__(".extern D_L11_001DE50C_sda, 4");
extern f32 D_L11_001DE510_sda;
__asm__(".extern D_L11_001DE510_sda, 4");

extern f32 vec_distance_us(void *, void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 timer_tick_us(void *);
extern s32 camera_follow_release(u8 *);
extern s32 camera_follow_claim(u8 *);
extern f32 gravity_height_at(void *);
extern void camera_no_push_back(s32);
extern void camera_set_arm_drag(s32, s32);
extern void camera_look_blend_on(s32);
extern void camera_look_springs_h(s32, f32, f32);
extern void camera_steer_at(s32, f32 *, f32, f32);
extern f32 hero_ticks_to_land(f32, f32, f32);
extern void camera_look_springs_v(s32, f32, f32);
extern void follow_camera_set_lateral_spring(s32, f32, f32);
extern void camera_set_look_height(s32, s32, f32, f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_set_height(s32, f32, f32);
extern void camera_set_tilt(s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 class;
} ObaniGravityCameraApplyDataView;


/* Applies a camera volume while its conditions hold (the special gravity flag, or hero state 0x86
   on level 16): claims the follow camera and sets its distance, height, spring and tilt values,
   from the override cuboid the hero is in, from his movement or vehicle state, or blended by how
   far he has moved since the volume started. Releases the camera when the conditions fail. */
void obani_gravity_camera_apply_us(ObaniGravityCameraObject *cam)
{
    ObaniGravityCameraRecord *r;
    ObaniGravityCameraVars *m;
    ObaniGravityCameraObject *u2;
    ObaniGravityCameraApplyDataView *u;
    ObaniGravityCameraApplyCamera *gc;
    struct Pad *pad;
    f32 v[4];
    s32 n;
    s32 i;
    s32 id;

    r = (ObaniGravityCameraRecord *)(cam->record_index * 0x20 + (u32)camera_instances_obani_us);
    m = r->m;
    if (m->state == 0) {
        if (!level_custom_gravity_obani &&
            (level_current_us != 0x10 || hero_state_us[0] != 0x86))
            return;
        v[0] = r->x;
        v[1] = r->y;
        v[2] = r->z;
        v[3] = 0.0f;
        m->distance = vec_distance_us(v, hero_gravity_center);
        m->state = 1;
        return;
    }

    gc = (u8 *)game_cameras_obani_us + cam->player * 0x460;
    u = gc->camera_obj;
    if (u->class != 0 ||
        !(level_custom_gravity_obani ||
          (level_current_us == 0x10 && hero_state_us[0] == 0x86))) {
        if (gravity_height_at((u8 *)game_cameras_obani_us + cam->player * 0x460) >
            D_L11_001DE510_sda) {
            if (level_current_us != 0xB)
                D_L11_001DE990 = 3;
        } else if (level_current_us != 0xB) {
            D_L11_001DE990 = 0;
        }
        camera_follow_release((u8 *)cam);
        return;
    }

    if (camera_follow_claim((u8 *)cam) <= 0)
        return;
    i = 0;
    do {
        id = m->ids[i];
        if (id < 0)
            break;
        if (point_in_cuboid_us(hero_position_us, id, 0) != 0) {
            camera_look_springs_v(cam->player, 0.04f, 0.2f);
            camera_set_distance(cam->player, 0, m->distance2, 0.003f);
            camera_set_height(cam->player, m->height, 0.003f);
            return;
        }
        i++;
    } while (i < 6);

    if (hero_us.body_kind == 2) {
        if (hero_us.lockon_strafing != 0 || hero_us.state == 0x5F ||
            __builtin_fabsf(hero_pad_us->rx) >= 0.3f ||
            __builtin_fabsf(hero_pad_us->ry) >= 0.3f) {
            camera_no_push_back(cam->player);
            camera_set_arm_drag(cam->player, 0);
        }
    } else {
        camera_no_push_back(cam->player);
        camera_set_arm_drag(cam->player, 0);
    }
    camera_look_blend_on(cam->player);
    camera_look_springs_h(cam->player, D_L11_001DE4E8_sda, 0.2f);
    if (timer_tick_us(&m->timer) == 0 || 0.005f < hero_us.speed_own_a) {
    } else {
        camera_steer_at(cam->player, (f32 *)((u8 *)hero_us.body_moby + 0xC0),
                          DEG_TO_RAD(0.3f), 0.0f);
    }
    if (__builtin_fabsf(hero_pad_us->rx) >= 0.3f ||
        __builtin_fabsf(hero_pad_us->ry) >= 0.3f)
        m->timer = 300;

    {

        if (hero_us.body_kind == 2) {
            /* Retail reads the player index through the incoming $s3 before it loads
             * the camera into that register. Florana's func_L02_003C5310 has the same lookup. */
            ObaniGravityCameraApplyGc2 *gc2 = (u8 *)game_cameras_obani_us + u2->player * 0x460;
            u2 = ((ObaniGravityCameraObject *)gc2->follow_camera);
            ((ObaniGravityCameraObjectFollow *)u2->follow)->unk_270 = 2;
            n = 0;
            if (hero_us.past_jump_apex)
                n = (s32)hero_ticks_to_land(90.0f, hero_us.air_gravity, -1.0f);
            if (hero_us.state == 0x5F &&
                (!hero_us.past_jump_apex || n >= 20)) {
                camera_look_springs_h(u2->player, 0.5f, 1.0f);
                camera_look_springs_v(u2->player, 0.05f, 0.2f);
                follow_camera_set_lateral_spring(u2->player, 0.04f, 0.0f);
                camera_set_look_height(u2->player, 0, D_L11_001DE508_sda, 0.005f);
                camera_set_distance(u2->player, 1, D_L11_001DE4FC_sda, 0.01f);
                camera_set_height(u2->player, D_L11_001DE500_sda, 0.01f);
                {
                    f32 radians_per_degree = DEG_TO_RAD(1.0f);
                    camera_set_tilt(u2->player, D_L11_001DE50C_sda * radians_per_degree);
                }
            } else {
                f32 f;
                f32 a;
                f32 b;
                f32 t;
                camera_set_look_height(u2->player, 0, D_L11_001DE504_sda, 0.03f);
                if (hero_us.state_type == 2)
                    camera_look_springs_v(u2->player, 0.04f, 0.2f);
                else
                    camera_look_springs_v(u2->player, 0.015f, 0.2f);
                f = vec_distance_us(hero_position_us, hero_position_us + 0x30);
                f = f - m->distance;
                if (D_L11_001DE4E4_sda < f)
                    f = D_L11_001DE4E4_sda;
                else if (f < 0.0f)
                    f = 0.0f;
                t = f / D_L11_001DE4E4_sda;
                a = (D_L11_001DE4F4_sda - D_L11_001DE4EC_sda) * t + D_L11_001DE4EC_sda;
                b = (D_L11_001DE4F8_sda - D_L11_001DE4F0_sda) * t + D_L11_001DE4F0_sda;
                camera_set_distance(u2->player, 1, a, 0.005f);
                camera_set_height(u2->player, b, 0.005f);
            }
            {
                f32 f;
                f = gravity_height_at((u8 *)game_cameras_obani_us + u2->player * 0x460);
                if (D_L11_001DE510_sda < f)
                    D_L11_001DE990 = 3;
                else
                    D_L11_001DE990 = 0;
            }
            return;
        }

        if (hero_us.state == 0x86) {
            camera_look_springs_v(cam->player, 0.05f, 0.2f);
            follow_camera_set_lateral_spring(cam->player, 0.04f, 0.0f);
            if (level_current_us == 0x10) {
                camera_set_look_height(cam->player, 0, 0.5f, 0.04f);
                camera_set_distance(cam->player, 0, 4.0f, 0.002f);
                camera_set_height(cam->player, 2.0f, 0.04f);
            } else {
                camera_set_look_height(cam->player, 0, 1.0f, 0.04f);
                camera_set_distance(cam->player, 0, 2.0f, 0.002f);
                camera_set_height(cam->player, 7.0f, 0.04f);
            }
            return;
        }

        if (hero_us.state_type == 2) {
            if (level_current_us == 0xB) {
                camera_set_distance(cam->player, 0, 4.0f, 0.003f);
                camera_set_height(cam->player, 7.5f, 0.003f);
            }
            camera_look_springs_v(cam->player, 0.04f, 0.2f);
        } else {
            camera_look_springs_v(cam->player, 0.015f, 0.2f);
        }

        if (hero_us.state_type == 5) {
            camera_set_distance(cam->player, 0, 4.0f, 0.003f);
            camera_set_height(cam->player, 6.0f, 0.003f);
            if (level_current_us == 0xB) {
                camera_set_distance(cam->player, 0, 4.0f, 0.003f);
                camera_set_height(cam->player, 7.5f, 0.003f);
            }
            return;
        }

    }
    {
        f32 f;
        f32 a;
        f32 b;
        f32 t;
        f = vec_distance_us(&hero_us.pos.x, &hero_us.gravity_point.x);
        f = f - m->distance;
        if (level_current_us == 0xB) {
            if (f > 31.0f)
                f -= 31.0f;
            else if (f > 29.0f)
                f -= 29.0f;
            else if (f > 17.0f)
                f -= 17.0f;
        }
        if (f > D_L11_001DE4E4_sda)
            f = D_L11_001DE4E4_sda;
        else if (f < 0.0f)
            f = 0.0f;
        t = f / D_L11_001DE4E4_sda;
        if (level_current_us == 0xB) {
            m->distance2 = 7.0f;
            m->height = 4.0f;
        }
        a = (m->far_distance - m->distance2) * t + m->distance2;
        b = (m->far_height - m->height) * t + m->height;
        camera_set_distance(cam->player, 0, a, 0.003f);
        camera_set_height(cam->player, b, 0.003f);
    }
    return;
}
/* localdecomp:end func_L11_003C59E0 */
