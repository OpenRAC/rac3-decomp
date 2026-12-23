#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

/* NTSC-U Obani Moons camera has a 300-frame timer and a threshold of 20. */
/* localdecomp:start func_L11_003C59E0 */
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
    f32 f24;                 /* 0x24 */
    s32 ids[6];              /* 0x28 */
    f32 f40;                 /* 0x40 */
    f32 f44;                 /* 0x44 */
    f32 f48;                 /* 0x48 */
    f32 f4C;                 /* 0x4C */
    s32 timer;               /* 0x50 */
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
    u8 *f25C0;               /* 0x25C0 */
    s32 f25C4;               /* 0x25C4 */
    u8 pad_25C8[0x25CC - 0x25C8];
    s32 f25CC;               /* 0x25CC */
    u8 pad_25D0[0x25E4 - 0x25D0];
    u8 vehicle_mode;         /* 0x25E4 */
} ObaniGravityCameraHeroView;

extern ObaniGravityCameraHeroView hero_us;
typedef struct { u8 pad_100[0x100]; f32 right_x; f32 right_y; } CameraRightStickPad;

extern u8 *camera_instances_obani_us;
extern u8 game_cameras_obani_us[];
extern s32 level_custom_gravity_obani;
extern s32 level_current_us;
extern s32 hero_state_us[];
extern CameraRightStickPad *hero_pad_us;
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

extern f32 func_003887C8(void *, void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 func_00388398(void *);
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
extern void func_L11_003C1500(s32, f32, f32);
extern void camera_set_look_height(s32, s32, f32, f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_set_height(s32, f32, f32);
extern void camera_set_tilt(s32, f32);

void obani_gravity_camera_apply_us(ObaniGravityCameraObject *cam)
{
    ObaniGravityCameraRecord *r;
    ObaniGravityCameraVars *m;
    ObaniGravityCameraObject *u2;
    u8 *u;
    u8 *gc;
    CameraRightStickPad *pad;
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
        m->f24 = func_003887C8(v, hero_gravity_center);
        m->state = 1;
        return;
    }

    gc = (u8 *)game_cameras_obani_us + cam->player * 0x460;
    u = *(u8 **)(gc + 0x50);
    if (*(s16 *)(u + 0x86) != 0 ||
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
        if (func_0037E0F0(hero_position_us, id, 0) != 0) {
            camera_look_springs_v(cam->player, 0.04f, 0.2f);
            camera_set_distance(cam->player, 0, m->f40, 0.003f);
            camera_set_height(cam->player, m->f44, 0.003f);
            return;
        }
        i++;
    } while (i < 6);

    if (hero_us.vehicle_mode == 2) {
        if (hero_us.h1434 != 0 || hero_us.f25C4 == 0x5F ||
            __builtin_fabsf(hero_pad_us->right_x) >= 0.3f ||
            __builtin_fabsf(hero_pad_us->right_y) >= 0.3f) {
            camera_no_push_back(cam->player);
            camera_set_arm_drag(cam->player, 0);
        }
    } else {
        camera_no_push_back(cam->player);
        camera_set_arm_drag(cam->player, 0);
    }
    camera_look_blend_on(cam->player);
    camera_look_springs_h(cam->player, D_L11_001DE4E8_sda, 0.2f);
    if (func_00388398(&m->timer) != 0 && !(0.005f < hero_us.f170)) {
        camera_steer_at(cam->player, (f32 *)((u8 *)hero_us.f25C0 + 0xC0),
                          0.0052359877f, 0.0f);
    }
    if (__builtin_fabsf(hero_pad_us->right_x) >= 0.3f ||
        __builtin_fabsf(hero_pad_us->right_y) >= 0.3f)
        m->timer = 300;

    {

        if (hero_us.vehicle_mode == 2) {
            /* Retail reads the player index through the incoming $s3 before it loads
             * the camera into that register. Florana's func_L02_003C5310 has the same lookup. */
            u8 *gc2 = (u8 *)game_cameras_obani_us + u2->player * 0x460;
            u2 = *(ObaniGravityCameraObject **)(gc2 + 0x50);
            *(s32 *)(u2->follow + 0x270) = 2;
            n = 0;
            if (hero_us.b46E)
                n = (s32)hero_ticks_to_land(90.0f, hero_us.f4F0, -1.0f);
            if (hero_us.f25C4 == 0x5F &&
                (!hero_us.b46E || n >= 20)) {
                camera_look_springs_h(u2->player, 0.5f, 1.0f);
                camera_look_springs_v(u2->player, 0.05f, 0.2f);
                func_L11_003C1500(u2->player, 0.04f, 0.0f);
                camera_set_look_height(u2->player, 0, D_L11_001DE508_sda, 0.005f);
                camera_set_distance(u2->player, 1, D_L11_001DE4FC_sda, 0.01f);
                camera_set_height(u2->player, D_L11_001DE500_sda, 0.01f);
                {
                    f32 radians_per_degree = 0.017453292f;
                    camera_set_tilt(u2->player, D_L11_001DE50C_sda * radians_per_degree);
                }
            } else {
                f32 f;
                f32 a;
                f32 b;
                f32 t;
                camera_set_look_height(u2->player, 0, D_L11_001DE504_sda, 0.03f);
                if (hero_us.f25CC == 2)
                    camera_look_springs_v(u2->player, 0.04f, 0.2f);
                else
                    camera_look_springs_v(u2->player, 0.015f, 0.2f);
                f = func_003887C8(hero_position_us, hero_position_us + 0x30);
                f = f - m->f24;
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

        if (hero_us.f25C4 == 0x86) {
            camera_look_springs_v(cam->player, 0.05f, 0.2f);
            func_L11_003C1500(cam->player, 0.04f, 0.0f);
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

        if (hero_us.f25CC == 2) {
            if (level_current_us == 0xB) {
                camera_set_distance(cam->player, 0, 4.0f, 0.003f);
                camera_set_height(cam->player, 7.5f, 0.003f);
            }
            camera_look_springs_v(cam->player, 0.04f, 0.2f);
        } else {
            camera_look_springs_v(cam->player, 0.015f, 0.2f);
        }

        if (hero_us.f25CC == 5) {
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
        f = func_003887C8(hero_us.pos, hero_us.posB0);
        f = f - m->f24;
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
            m->f40 = 7.0f;
            m->f44 = 4.0f;
        }
        a = (m->f48 - m->f40) * t + m->f40;
        b = (m->f4C - m->f44) * t + m->f44;
        camera_set_distance(cam->player, 0, a, 0.003f);
        camera_set_height(cam->player, b, 0.003f);
    }
    return;
}
/* localdecomp:end func_L11_003C59E0 */
