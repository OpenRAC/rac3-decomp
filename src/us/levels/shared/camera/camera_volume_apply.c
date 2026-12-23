#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_003C5310 (src/levels/shared/L02_003C5310.c) */
typedef struct {
    u8 pad0[0x50];
    u8 *p50;
    u8 pad54[0x460 - 0x54];
} Ent_003C5150;
typedef struct {
    u8 pad0[0x1C];
    u8 *st;
} LevelCameraVolumeEntry;
extern Ent_003C5150 camera_transform_florana_us[];
extern LevelCameraVolumeEntry *level_cameras_florana_us;
extern u8 hero_position_us[];

/* localdecomp:start func_L02_003C2F90 */
#include "vu0.h"

extern u8 *hero_pad_us;
extern s32 camera_follow_claim(u8 *);
extern s32 camera_follow_release(u8 *);
extern f32 func_00389468(f32, f32);
extern s32 func_0039E928(s32, s32);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388770(void *);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void camera_lock_stick(s32, s32);
extern void camera_no_push_back(s32);
extern void camera_steer_at(s32, f32 *, f32, f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_set_approach_distance(s32, f32);
extern void camera_set_height(s32, f32, f32);
extern void camera_set_look_height(s32, s32, f32, f32);
extern void camera_set_tilt(s32, f32);
extern void camera_set_arm_drag(s32, s32);
extern void camera_look_springs_h(s32, f32, f32);
extern void camera_look_blend_on(s32);
extern void camera_look_springs_v(s32, f32, f32);

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x50 - 0x1C];
    u8 *p50;
    u8 pad54[0x104 - 0x54];
    f32 f104;
    u8 pad108[0x460 - 0x108];
} CameraVolumeViewRecord;

void camera_volume_apply(u8 *moby) {
    u8 *st = level_cameras_florana_us[*(s16 *)(moby + 0x84)].st;
    u8 *hero8;
    u8 *hero6;
    u8 *hero5;
    u8 *hero10;
    u8 *hero54;
    u8 *hero56;
    s32 flag;
    f32 scale;
    f32 ang;
    s16 type;
    vu0_v4 v;

    if (*(s16 *)(st + 0x2C) == 8) {
        hero8 = ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)(hero8 + 0x94) * 0x460))->p50;
        if (*(s32 *)(*(u8 **)(hero8 + 0x70) + 0x270) == 0) return;
    }
    if (*(s16 *)(st + 0x2C) == 6) {
        hero6 = ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)(hero6 + 0x94) * 0x460))->p50;
        if (*(s32 *)(*(u8 **)(hero6 + 0x70) + 0x270) != 0) return;
    }
    if (!camera_volume_triggered(moby)) {
        if (*(s16 *)(st + 0x2E)) *(s16 *)(st + 0x4A) = 1;
        *(s16 *)(st + 0x2E) = 0;
        camera_follow_release(moby);
        return;
    }
    if (camera_follow_claim(moby) <= 0) {
        if (*(s16 *)(st + 0x2E)) *(s16 *)(st + 0x4A) = 1;
        *(s16 *)(st + 0x2E) = 0;
        return;
    }
    if (*(s16 *)(st + 0x36) &&
        func_00389468(*(f32 *)((u8 *)&level_cameras_florana_us[*(s16 *)(moby + 0x84)] + 0x18),
                      ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)(moby + 0x94) * 0x460))->f18) >= 1.3962634f) {
        if (*(s16 *)(st + 0x2E)) *(s16 *)(st + 0x4A) = 1;
        *(s16 *)(st + 0x2E) = 0;
        camera_follow_release(moby);
        return;
    }
    if (*(s16 *)(st + 0x48) && *(s16 *)(st + 0x2C) == 5 &&
        (*(s32 *)(hero_pad_us + 0x1A0) & func_0039E928(4, 0))) {
        if (*(s16 *)(st + 0x2E)) *(s16 *)(st + 0x4A) = 1;
        *(s16 *)(st + 0x2E) = 0;
        camera_follow_release(moby);
        return;
    }
    if (*(s16 *)(st + 0x2E) == 0) {
        *(f32 *)(st + 0x40) = *(f32 *)(*(u8 **)(((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)(moby + 0x94) * 0x460))->p50 + 0x70) + 0x15C);
        *(f32 *)(st + 0x44) = *(f32 *)(*(u8 **)(((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)(moby + 0x94) * 0x460))->p50 + 0x70) + 0x160);
    }
    if (*(s32 *)(st + 0x2C) == 5) { /* retail: one lw of 0x2C/0x2E against 5 */
        u8 *pv;
        u8 *a;
        u8 *b;
        u8 *c;
        u8 *d;

        *(f32 *)(st + 0) = 0.0f;
        hero5 = ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)(hero5 + 0x94) * 0x460))->p50;
        pv = *(u8 **)(hero5 + 0x70);
        a = pv + 0x180;
        b = pv + 0x60;
        func_00388830(a, a, *(f32 *)(st + 0x24));
        c = pv + 0x210;
        *(f32 *)(a + 0x2C) = *(f32 *)(st + 0x24);
        d = pv + 0x20;
        *(f32 *)(a + 0x30) = *(f32 *)(st + 0x28);
        *(f32 *)(b + 0xD0) = *(f32 *)(st + 0x30);
        *(vu0_v4 *)(pv + 0x190) = *(vu0_v4 *)(pv + 0x180);
        func_003886E8(&v, hero_position_us + 0x260, -*(f32 *)(a + 0x30));
        vec_add_ba(pv + 0xB0, hero_position_us, &v);
        vec_add_ba(hero5 + 0x30, pv + 0xB0, pv + 0x180);
        func_003886E8(&v, hero_position_us + 0x260, -*(f32 *)(b + 0xD0));
        vec_add_ab(pv + 0xA0, hero_position_us, &v);
        *(vu0_v4 *)(pv + 0x110) = *(vu0_v4 *)(pv + 0xA0);
        *(vu0_v4 *)(pv + 0xC0) = *(vu0_v4 *)(pv + 0x60) = *(vu0_v4 *)hero_position_us;
        *(vu0_v4 *)(pv + 0) = *(vu0_v4 *)(hero5 + 0x30);
        *(vu0_v4 *)(pv + 0x230) = *(vu0_v4 *)(hero5 + 0x30);
        *(f32 *)(c + 0x30) = *(f32 *)(a + 0x2C) - func_00388770(a);
        *(s32 *)(d + 0x14) = 0;
        *(f32 *)(d + 4) = *(f32 *)(b + 0xD0);
        *(f32 *)(d + 8) = *(f32 *)(a + 0x30);
        *(f32 *)(d + 0x18) = *(f32 *)(d + 0x14);
        *(f32 *)(d + 0x10) = *(f32 *)(d + 0x14);
        *(f32 *)(d + 0xC) = *(f32 *)(d + 0x14);
    }
    flag = 0;
    *(s16 *)(st + 0x2E) += 1;
    scale = 200.0f;
    if (*(s16 *)(st + 0x2C) == 10) {
        camera_lock_stick(*(s32 *)(moby + 0x94), -1);
        hero10 = ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)(hero10 + 0x94) * 0x460))->p50;
        *(s32 *)(*(u8 **)(hero10 + 0x70) + 0x270) = 0x14D;
    }
    if (*(s16 *)(st + 0x2C) == 11) {
        camera_lock_stick(*(s32 *)(moby + 0x94), -1);
        *(s32 *)(*(u8 **)(((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)(moby + 0x94) * 0x460))->p50 + 0x70) + 0x270) = 2;
    }
    if (*(s16 *)(st + 0x2C) == 2 || *(s16 *)(st + 0x2C) == 4) {
        {
            u8 *f = *(u8 **)(((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)(moby + 0x94) * 0x460))->p50 + 0x70) + 0x1E0;
            *(u32 *)(f + 0x10) |= 3;
        }
        if (*(s16 *)(st + 0x2E) >= 0xC9) {
            flag = 1;
            *(s16 *)(st + 0x2E) = 0xC8;
        }
        camera_no_push_back(*(s32 *)(moby + 0x94));
    } else if (*(s16 *)(st + 0x2C) == 1 || *(s16 *)(st + 0x2C) == 7 || *(s16 *)(st + 0x2C) == 10 || *(s16 *)(st + 0x2C) == 9) {
        if (*(f32 *)(hero_pad_us + 0x100) != 0.0f || *(f32 *)(hero_pad_us + 0x104) != 0.0f) {
            *(s16 *)(st + 0x2E) = 0xC8;
        }
        if (*(s16 *)(st + 0x2E) >= 0xC8) {
            flag = 1;
            if (((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)(moby + 0x94) * 0x460))->f104 > 0.0f) {
                *(s16 *)(st + 0x2E) = 0xC8;
            }
        }
        if (*(s16 *)(st + 0x2E) >= 0x190) {
            flag = 0;
            *(s16 *)(st + 0x2E) = 1;
        }
    } else if (*(s16 *)(st + 0x2C) == 3) {
        scale = 1.0f;
        if (*(s16 *)(st + 0x2E) >= 2) {
            *(s16 *)(st + 0x2E) = 1;
            flag = 1;
        }
    } else {
        if (*(s16 *)(st + 0x2E) >= 0xC9) {
            *(s16 *)(st + 0x2E) = 0xC8;
            flag = 1;
        }
    }
    *(f32 *)((u8 *)&v + 0) = func_00388960(*(f32 *)((u8 *)&level_cameras_florana_us[*(s16 *)(moby + 0x84)] + 0x18));
    *(f32 *)((u8 *)&v + 4) = func_00388978(*(f32 *)((u8 *)&level_cameras_florana_us[*(s16 *)(moby + 0x84)] + 0x18));
    *(f32 *)((u8 *)&v + 8) = 0.0f;
    ang = *(f32 *)(st + 0) * 0.017453292f * ((f32)*(s16 *)(st + 0x2E) / scale);
    type = *(s16 *)(st + 0x2C);
    if ((type != 1 && type != 7 && type != 9) || !flag) {
        camera_steer_at(*(s32 *)(moby + 0x94), (f32 *)&v, ang, *(f32 *)(st + 0x20) * 0.017453292f);
    }
    if (*(f32 *)(st + 0x24) != 0.0f) {
        if (*(s16 *)(st + 0x2C) == 6 || *(s16 *)(st + 0x2C) == 8) {
            camera_set_distance(*(s32 *)(moby + 0x94), 0, *(f32 *)(st + 0x24), 0.002f);
            camera_set_approach_distance(*(s32 *)(moby + 0x94), *(f32 *)(st + 0x24) + 1.36f);
        } else {
            camera_set_distance(*(s32 *)(moby + 0x94), 0, *(f32 *)(st + 0x24), 0.003f);
            camera_no_push_back(*(s32 *)(moby + 0x94));
        }
    }
    if (*(f32 *)(st + 0x28) != 0.0f) {
        if (*(s16 *)(st + 0x2C) == 6 || *(s16 *)(st + 0x2C) == 8) {
            camera_set_height(*(s32 *)(moby + 0x94), *(f32 *)(st + 0x28), 0.002f);
        } else {
            camera_set_height(*(s32 *)(moby + 0x94), *(f32 *)(st + 0x28), 0.003f);
        }
    }
    if (*(f32 *)(st + 0x30) != 0.0f) {
        if (*(s16 *)(st + 0x2C) == 6 || *(s16 *)(st + 0x2C) == 8) {
            camera_set_look_height(*(s32 *)(moby + 0x94), 0, *(f32 *)(st + 0x30), 0.002f);
        } else {
            camera_set_look_height(*(s32 *)(moby + 0x94), 0, *(f32 *)(st + 0x30), 0.005f);
        }
    }
    if (*(f32 *)(st + 0x50) != 0.0f) {
        camera_set_tilt(*(s32 *)(moby + 0x94), *(f32 *)(st + 0x50) * 0.017453292f);
    }
    if (*(s16 *)(st + 0x54)) {
        hero54 = ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)(hero54 + 0x94) * 0x460))->p50;
        {
            u8 *f = *(u8 **)(hero54 + 0x70) + 0x1E0;
            *(u32 *)(f + 0x10) |= 2;
        }
    }
    if (*(s16 *)(st + 0x56)) {
        hero56 = ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)(hero56 + 0x94) * 0x460))->p50;
        {
            u8 *f = *(u8 **)(hero56 + 0x70) + 0x1E0;
            *(u32 *)(f + 0x10) |= 1;
        }
    }
    if (*(s16 *)(st + 0x34) == 0) {
        camera_set_arm_drag(*(s32 *)(moby + 0x94), 0);
    }
    if (*(f32 *)(st + 0x38) != 0.0f || *(f32 *)(st + 0x3C) != 0.0f) {
        if (*(s16 *)(st + 0x2E) >= 120) {
            camera_look_springs_h(*(s32 *)(moby + 0x94), *(f32 *)(st + 0x38), *(f32 *)(st + 0x3C));
        } else {
            f32 t = (f32)*(s16 *)(st + 0x2E) / 120.0f;
            f32 a = *(f32 *)(st + 0x40);
            f32 b = *(f32 *)(st + 0x44);
            camera_look_springs_h(*(s32 *)(moby + 0x94), a + (*(f32 *)(st + 0x38) - a) * t,
                              b + (*(f32 *)(st + 0x3C) - b) * t);
        }
    }
    if (*(s16 *)(st + 0x2C) == 1 || *(s16 *)(st + 0x2C) == 7 || *(s16 *)(st + 0x2C) == 10) {
        camera_no_push_back(*(s32 *)(moby + 0x94));
        camera_look_blend_on(*(s32 *)(moby + 0x94));
        camera_look_springs_v(*(s32 *)(moby + 0x94), 0.01f, 0.2f);
    }
}
/* localdecomp:end func_L02_003C2F90 */
