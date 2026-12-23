#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003ED1F8 (src/levels/shared/L01_003EB9C8.c). */
#include "common.h"
#include "vu0.h"
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_003883C8(void *);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern char * D_L01_001DF884 __attribute__((section(".sdata")));
extern char *D_L01_001DF884 __attribute__((section(".sdata")));
extern char *D_L01_001DF884;
extern char *D_L01_001DF884;
extern u8 *map_path_table_veldin_us[];
typedef struct {
    u8 pad0[0xB0];
    f32 fB0;
} G_003ECDD0;
extern char *D_L01_001DF884;
extern G_003ECDD0 fog_flash_view_settings_us;
extern u8 D_L01_001D667B;
extern f32 func_003887C8(void *, void *);
extern void func_L01_004FC518_003EB2F0(s32, s32);


/* localdecomp:start func_L01_003EB2F0 */
/* rac3's cam_path_update_cinematic: rac2's PAL cam_path_update_cinematic_pal
 * (rac2 src/pal/levels/shared/L00_0042EA98-cc.c) with rac3's skip flags (0x54/0x55), the
 * end-of-run states 5 and 6 and the target moby's callback. */
typedef struct { s32 unused[4]; f32 vals[9]; } CamK_003ED1F8;
typedef struct { u8 pad[0x60]; f32 vals[8]; s32 ids[8]; } CameraFlythroughFovKeys;
extern char *D_L01_001DF884;
extern s32 D_L01_001DFDB8;
extern f32 screen_fade_level_us;
__asm__(".extern D_L01_001DF9D0, 16");
extern s32 D_L01_001DF9DC;
extern u8 D_L01_001D667B;
extern char *moby_array_base_veldin_us;
extern u8 camera_matrix_us[];
extern G_003ECDD0 fog_flash_view_settings_us;
extern f32 camera_half_fov_tangent_us[];
extern u8 hero_gravity_down_us[];
extern u8 *map_path_table_veldin_us[];
extern void func_003830E8();
extern void camera_screen_warp_draw(void);
extern s32 func_003883C8(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_003887C8(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_003BE6A8(f32, f32, f32);
extern s32 func_0039BEC0_003EB2F0(s32, s32, s32, s32, s32);
extern void camera_flythrough_start(s32);
extern void screen_fade_in_start(s32, f32);
extern void func_L01_003F3428(s32, s32, f32, f32);
extern void frame_draw_callback_add(void *, void *);
extern s32 (**class_vtable_get(s32, s32, s32))(void *);
extern s32 spline_advance(void *, void *, s32 *, f32 *, s32, f32);
extern void func_L01_004FC518_003EB2F0(s32, s32);

void func_L01_003EB2F0(char *moby) {
    f32 va[4] __attribute__((aligned(16)));
    f32 v1[4] __attribute__((aligned(16)));
    f32 v2[4] __attribute__((aligned(16)));
    f32 v3[4] __attribute__((aligned(16)));
    s32 ia;
    f32 ib;
    char *vars;
    char *motion;
    CamK_003ED1F8 *k;
    u8 *cam_def;
    char *path;

    vars = *(char **)(moby + 0x70);
    motion = vars + 0x40;
    k = (CamK_003ED1F8 *)(vars + 0x58);
    cam_def = *(u8 **)(D_L01_001DF884 + *(s16 *)(moby + 0x84) * 0x20 + 0x1C);
    D_L01_001DFDB8 = 1;

    if (*(s16 *)(motion + 0x14) == 0) {
        char *a;
        char *b;
        char *position;
        char *target_moby;
        f32 *look_offset;
        if (cam_def[0x54] == 0) {
            screen_fade_level_us += 0.05f;
        }
        if (1.0f <= screen_fade_level_us || cam_def[0x54] != 0) {
            a = map_path_table_veldin_us[*(s32 *)(cam_def + 0x20)];
            b = map_path_table_veldin_us[*(s32 *)(cam_def + 0x24)];
            position = moby + 0x30;
            screen_fade_level_us = 1.0f;
            a = a + 0x10;
            D_L01_001DF9DC = cam_def[0x56] == 0;
            *(s16 *)(motion + 0x14) = 1;
            *(vu0_q *)position = *(vu0_q *)a;
            if (*(s32 *)(cam_def + 0x28) >= 0) {
                target_moby = moby_array_base_veldin_us + (*(s32 *)(cam_def + 0x28) << 8);
                look_offset = (f32 *)(cam_def + 0x2C);
                v1[0] = look_offset[0];
                v1[1] = look_offset[1];
                v1[2] = look_offset[2];
                v1[3] = 0.0f;
                func_003888C8(v1, v1, camera_matrix_us + *(s32 *)(moby + 0x94) * 0x460);
                vec_add_ba(v2, target_moby + 0x10, v1);
                vec_sub_ab(va, v2, position);
            } else {
                vec_sub_ab(va, b + 0x10, position);
            }
            func_003886E8(v1, hero_gravity_down_us, -1.0f);
            func_00388830(moby, va, 1.0f);
            func_00388758(moby + 0x10, moby, v1);
            func_00388830(moby + 0x10, moby + 0x10, 1.0f);
            func_00388758(moby + 0x20, moby + 0x10, moby);
        }
        return;
    }
    if (*(s16 *)(motion + 0x14) == 2) {
        f32 x;
        f32 aa;
        f32 bb;
        if (cam_def[0x55] == 0) {
            screen_fade_level_us += 0.05f;
        }
        if (1.0f <= screen_fade_level_us || cam_def[0x55] != 0) {
            if (cam_def[0x55] == 0) {
                screen_fade_level_us = 1.0f;
            }
            *(s16 *)(motion + 0x14) = 3;
            x = k->vals[8] * 0.5f;
            aa = func_00388978(x);
            bb = func_00388960(x);
            camera_half_fov_tangent_us[0] = aa / bb;
            func_003830E8();
            cam_def[0x39] = 1;
            *(s16 *)(moby + 0x7E) = 4;
            if (cam_def[0x41] == 0) {
                func_L01_004FC518_003EB2F0(0, 1);
            }
            if (*(s16 *)(cam_def + 0x46) != -1) {
                func_0039BEC0_003EB2F0(0, 2, 0, 0, 0);
            }
            D_L01_001D667B = 0;
            if (*(s32 *)(cam_def + 0x4C) != -1) {
                camera_flythrough_start(*(s32 *)(cam_def + 0x4C));
            } else {
                if (cam_def[0x55] == 0) {
                    screen_fade_in_start(0, 15.0f);
                }
                D_L01_001DF9DC = 0;
            }
            if (cam_def[0x55] != 0 && *(s32 *)(cam_def + 0x58) != 0) {
                func_L01_003F3428(0, 1, 3.0f, 10.0f);
            }
        }
        if (cam_def[0x45] != 0) {
            frame_draw_callback_add(camera_screen_warp_draw, 0);
        }
        if (cam_def[0x40] == 0) {
            return;
        }
    } else if (*(s16 *)(motion + 0x14) == 3) {
        return;
    } else if (*(s16 *)(motion + 0x14) == 1) {
        if (cam_def[0x54] == 0) {
            screen_fade_level_us -= 0.05f;
        }
        if (screen_fade_level_us < 0.0f) {
            screen_fade_level_us = 0.0f;
        }
        if (*(s32 *)(cam_def + 0x48) != 0 || *(s16 *)(cam_def + 0x46) != -1) {
            *(s16 *)(motion + 0x14) = (*(s16 *)(cam_def + 0x46) == -1 || *(s32 *)(cam_def + 0x48) < *(s16 *)(cam_def + 0x46)) ? 5 : 6;
        }
    } else if (*(s16 *)(motion + 0x14) == 5) {
        if (cam_def[0x54] == 0) {
            screen_fade_level_us -= 0.05f;
        }
        if (screen_fade_level_us < 0.0f) {
            screen_fade_level_us = 0.0f;
        }
        if (func_003883C8(motion + 0x16) != 0) {
            if (*(s16 *)(cam_def + 0x46) == -1 || *(s16 *)(cam_def + 0x46) < *(s32 *)(cam_def + 0x48)) {
                *(s16 *)(motion + 0x14) = 4;
                *(s16 *)(motion + 0x16) = (*(s16 *)(cam_def + 0x3A));
            } else {
                *(s16 *)(motion + 0x14) = 6;
                *(s16 *)(motion + 0x16) = ((*(s16 *)(cam_def + 0x46) - *(s32 *)(cam_def + 0x48)));
            }
        }
        if (cam_def[0x45] != 0) {
            frame_draw_callback_add(camera_screen_warp_draw, 0);
        }
        if (*(s32 *)(cam_def + 0x5C) != -1) {
            char *target = moby_array_base_veldin_us + (*(s32 *)(cam_def + 0x5C) << 8);
            s32 (**cb)(void *) = class_vtable_get(*(s16 *)(target + 0xAA), 0, 4);
            if (cb != 0) {
                (*cb)(target);
            }
        }
        return;
    } else if (*(s16 *)(motion + 0x14) == 6) {
        if (cam_def[0x54] == 0) {
            screen_fade_level_us -= 0.05f;
        }
        if (screen_fade_level_us < 0.0f) {
            screen_fade_level_us = 0.0f;
        }
        if (func_003883C8(motion + 0x16) != 0) {
            func_L01_003F3428(0, 1, 3.0f, 10.0f);
            func_0039BEC0_003EB2F0(4, 2, 0xC, 0, 0);
            if (*(s32 *)(cam_def + 0x48) < *(s16 *)(cam_def + 0x46)) {
                *(s16 *)(motion + 0x14) = 4;
                *(s16 *)(motion + 0x16) = (*(s16 *)(cam_def + 0x3A));
            } else {
                *(s16 *)(motion + 0x14) = 5;
                *(s16 *)(motion + 0x16) = ((*(s32 *)(cam_def + 0x48) - *(s16 *)(cam_def + 0x46)));
            }
        }
        if (cam_def[0x45] != 0) {
            frame_draw_callback_add(camera_screen_warp_draw, 0);
        }
        if (*(s16 *)(cam_def + 0x46) < *(s32 *)(cam_def + 0x48)) {
            if (*(s32 *)(cam_def + 0x5C) != -1) {
                char *target = moby_array_base_veldin_us + (*(s32 *)(cam_def + 0x5C) << 8);
                s32 (**cb)(void *) = class_vtable_get(*(s16 *)(target + 0xAA), 0, 4);
                if (cb != 0) {
                    (*cb)(target);
                }
            }
            return;
        }
    }

    {
        f32 d;
        f32 travelled;
        s32 finished;
        s32 i;
        CameraFlythroughFovKeys *keys;

        path = map_path_table_veldin_us[*(s32 *)(cam_def + 0x20)];
        *(vu0_q *)va = *(vu0_q *)(moby + 0x30);
        finished = spline_advance(path, moby + 0x30, (s32 *)motion, (f32 *)(motion + 4), 0, *(f32 *)(cam_def + 0x3C) * 0.0166666675f);
        if (*(s16 *)(motion + 0x16) != 0) {
            if (func_003883C8(motion + 0x16) != 0) {
                finished = 1;
            } else if (cam_def[0x40] != 0) {
                s16 s = *(s16 *)(motion + 0x16);
                if (s < (20)) {
                    finished = 1;
                }
            }
        }
        if (cam_def[0x39] != 0) {
            finished = 1;
        }
        if (finished != 0) {
            *(s16 *)(motion + 0x14) = 2;
            if (cam_def[0x40] == 0) {
                return;
            }
        }
        keys = (CameraFlythroughFovKeys *)cam_def;
        i = 0;
        while (i < 7 && keys->ids[i] >= 0 && keys->ids[i + 1] >= 0) {
            if (*(s32 *)motion >= keys->ids[i] && *(s32 *)motion < keys->ids[i + 1]) {
                f32 sum = 0.0f;
                f32 fv = *(f32 *)(motion + 4);
                f32 total;
                f32 r;
                f32 m;
                f32 aa;
                f32 bb;
                s32 j;
                s32 j2;
                for (j = keys->ids[i]; j < *(s32 *)motion; j++) {
                    sum = sum + *(f32 *)(path + j * 16 + 0x1C);
                }
                total = sum;
                sum = sum + fv;
                for (j2 = *(s32 *)motion; j2 < keys->ids[i + 1]; j2++) {
                    total = total + *(f32 *)(path + j2 * 16 + 0x1C);
                }
                r = func_003BE6A8(keys->vals[i], keys->vals[i + 1], sum / total);
                m = r * 0.017453292f;
                m = m * 0.5f;
                aa = func_00388978(m);
                bb = func_00388960(m);
                fog_flash_view_settings_us.fB0 = aa / bb;
                func_003830E8();
            }
            i++;
        }
        d = func_003887C8(va, moby + 0x30);
        travelled = *(f32 *)(motion + 0x10) + d;
        *(f32 *)(motion + 0x10) = travelled;
        if (*(s32 *)(cam_def + 0x28) >= 0) {
            char *target_moby = moby_array_base_veldin_us + (*(s32 *)(cam_def + 0x28) << 8);
            f32 *look_offset = (f32 *)(cam_def + 0x2C);
            v2[0] = look_offset[0];
            v2[1] = look_offset[1];
            v2[2] = look_offset[2];
            v2[3] = 0.0f;
            func_003888C8(v2, v2, camera_matrix_us + *(s32 *)(moby + 0x94) * 0x460);
            vec_add_ba(v3, target_moby + 0x10, v2);
            vec_sub_ab(v1, v3, moby + 0x30);
        } else {
            char *h;
            d = (travelled / *(f32 *)(motion + 8)) * *(f32 *)(motion + 0xC);
            h = map_path_table_veldin_us[*(s32 *)(cam_def + 0x24)];
            ia = 0;
            ib = 0.0f;
            spline_advance(h, v2, &ia, &ib, 0, d);
            vec_sub_ab(v1, v2, moby + 0x30);
        }
        func_003886E8(v2, hero_gravity_down_us, -1.0f);
        func_00388830(moby, v1, 1.0f);
        func_00388758(moby + 0x10, moby, v2);
        func_00388830(moby + 0x10, moby + 0x10, 1.0f);
        func_00388758(moby + 0x20, moby + 0x10, moby);
    }
    if (cam_def[0x45] != 0) {
        frame_draw_callback_add(camera_screen_warp_draw, 0);
    }
    if (*(s32 *)(cam_def + 0x5C) != -1) {
        char *target = moby_array_base_veldin_us + (*(s32 *)(cam_def + 0x5C) << 8);
        s32 (**cb)(void *) = class_vtable_get(*(s16 *)(target + 0xAA), 0, 4);
        if (cb != 0) {
            (*cb)(target);
        }
    }
}
/* localdecomp:end func_L01_003EB2F0 */
