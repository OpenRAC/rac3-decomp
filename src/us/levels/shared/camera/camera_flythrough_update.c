#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/camera_types.h"
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 timer_tick_short_us(void *);
extern void vec3_cross_us(void *, void *, void *);
extern char * D_L01_001DF884 __attribute__((section(".sdata")));
extern char *D_L01_001DF884 __attribute__((section(".sdata")));
extern char *D_L01_001DF884;
extern u8 *map_path_table_veldin_us[];
extern struct FogFlashViewSettings fog_flash_view_settings_us;
extern u8 D_L01_001D667B;
extern f32 vec_distance_us(void *, void *);
extern void func_L01_004FC518_003EB2F0(s32, s32);


/* localdecomp:start func_L01_003EB2F0 */
extern s32 D_L01_001DFDB8;
extern f32 screen_fade_level_us;
__asm__(".extern D_L01_001DF9D0, 16");
extern s32 D_L01_001DF9DC;
extern char *moby_array_base_veldin_us;
extern u8 camera_matrix_us[];
extern f32 camera_half_fov_tangent_us[];
extern u8 hero_gravity_down_us[];
extern void view_projection_setup_us();
extern void camera_screen_warp_draw(void);
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 cosine_ease_us(f32, f32, f32);
extern s32 func_0039BEC0_003EB2F0(s32, s32, s32, s32, s32);
extern void camera_flythrough_start(s32);
extern void screen_fade_in_start(s32, f32);
extern void camera_timed_effect_start(s32, s32, f32, f32);
extern void frame_draw_callback_add(void *, void *);
extern s32 (**class_vtable_get(s32, s32, s32))(void *);
extern s32 spline_advance(void *, void *, s32 *, f32 *, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *cam_def;
} CameraFlythroughUpdateDataEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} CameraFlythroughUpdatePath;


/* Per-frame update of the path flythrough camera (mode 0x13): fades in, moves along the camera
   path while aiming at a moby or a second path and blending the field of view between keys, then
   fades out and restores the view. Motion states: 0 fade in, 1 following, 2 fade out, 3 done, 5
   and 6 timed waits. */
void camera_flythrough_update_us(struct Moby *moby) {
    f32 va[4] __attribute__((aligned(16)));
    f32 v1[4] __attribute__((aligned(16)));
    f32 v2[4] __attribute__((aligned(16)));
    f32 v3[4] __attribute__((aligned(16)));
    s32 ia;
    f32 ib;
    char *vars;
    struct ClassL01_003eb2f0Motion *motion;
    CamK *k;
    struct ClassL01_003eb2f0CamDef *cam_def;
    char *path;

    vars = *(char **)&moby->ground_offset;
    motion = vars + 0x40;
    k = (CamK *)(vars + 0x58);
    cam_def = ((CameraFlythroughUpdateDataEntry *)D_L01_001DF884)[*(s16 *)&moby->bsphere_class.y].cam_def;
    D_L01_001DFDB8 = 1;

    if (*(s16 *)&motion->unk_14 == 0) {
        char *a;
        char *b;
        char *position;
        char *target_moby;
        f32 *look_offset;
        if (cam_def->unk_54 == 0) {
            screen_fade_level_us += 0.05f;
        }
        if (1.0f <= screen_fade_level_us || cam_def->unk_54 != 0) {
            a = map_path_table_veldin_us[cam_def->map_path_index];
            b = map_path_table_veldin_us[cam_def->unk_24];
            position = &moby->update_dist;
            screen_fade_level_us = 1.0f;
            a = a + 0x10;
            D_L01_001DF9DC = cam_def->unk_56 == 0;
            motion->unk_14 = 1;
            *(vu0_q *)position = *(vu0_q *)a;
            if (cam_def->moby_index >= 0) {
                target_moby = moby_array_base_veldin_us + (cam_def->moby_index << 8);
                look_offset = (f32 *)cam_def->look_offset;
                v1[0] = look_offset[0];
                v1[1] = look_offset[1];
                v1[2] = look_offset[2];
                v1[3] = 0.0f;
                vec_rotate_by_matrix_us(v1, v1, camera_matrix_us + *(s32 *)&moby->prev_state * 0x460);
                vec_add_ba(v2, target_moby + 0x10, v1);
                vec_sub_ab(va, v2, position);
            } else {
                vec_sub_ab(va, b + 0x10, position);
            }
            vec_scale_us(v1, hero_gravity_down_us, -1.0f);
            vec_set_length_us(moby, va, 1.0f);
            vec3_cross_us(&moby->position, moby, v1);
            vec_set_length_us(&moby->position, &moby->position, 1.0f);
            vec3_cross_us(&moby->state, &moby->position, moby);
        }
        return;
    }
    if (motion->unk_14 == 2) {
        f32 x;
        f32 aa;
        f32 bb;
        if (cam_def->unk_55 == 0) {
            screen_fade_level_us += 0.05f;
        }
        if (1.0f <= screen_fade_level_us || cam_def->unk_55 != 0) {
            if (cam_def->unk_55 == 0) {
                screen_fade_level_us = 1.0f;
            }
            motion->unk_14 = 3;
            x = k->vals[8] * 0.5f;
            aa = fast_sin_us(x);
            bb = fast_cos_us(x);
            camera_half_fov_tangent_us[0] = aa / bb;
            view_projection_setup_us();
            cam_def->unk_39 = 1;
            *(s16 *)&moby->armor_tint = 4;
            if (cam_def->unk_41 == 0) {
                func_L01_004FC518_003EB2F0(0, 1);
            }
            if (cam_def->unk_46 != -1) {
                func_0039BEC0_003EB2F0(0, 2, 0, 0, 0);
            }
            D_L01_001D667B = 0;
            if (cam_def->record_index != -1) {
                camera_flythrough_start(cam_def->record_index);
            } else {
                if (cam_def->unk_55 == 0) {
                    screen_fade_in_start(0, 15.0f);
                }
                D_L01_001DF9DC = 0;
            }
            if (cam_def->unk_55 != 0 && cam_def->unk_58 != 0) {
                camera_timed_effect_start(0, 1, 3.0f, 10.0f);
            }
        }
        if (cam_def->unk_45 != 0) {
            frame_draw_callback_add(camera_screen_warp_draw, 0);
        }
        if (cam_def->unk_40 == 0) {
            return;
        }
    } else if (motion->unk_14 == 3) {
        return;
    } else if (motion->unk_14 == 1) {
        if (cam_def->unk_54 == 0) {
            screen_fade_level_us -= 0.05f;
        }
        if (screen_fade_level_us < 0.0f) {
            screen_fade_level_us = 0.0f;
        }
        if (cam_def->unk_48 != 0 || cam_def->unk_46 != -1) {
            motion->unk_14 = (cam_def->unk_46 == -1 || cam_def->unk_48 < cam_def->unk_46) ? 5 : 6;
        }
    } else if (motion->unk_14 == 5) {
        if (cam_def->unk_54 == 0) {
            screen_fade_level_us -= 0.05f;
        }
        if (screen_fade_level_us < 0.0f) {
            screen_fade_level_us = 0.0f;
        }
        if (timer_tick_short_us(&motion->timer) != 0) {
            if (cam_def->unk_46 == -1 || cam_def->unk_46 < cam_def->unk_48) {
                motion->unk_14 = 4;
                motion->timer = (cam_def->timer);
            } else {
                motion->unk_14 = 6;
                motion->timer = ((cam_def->unk_46 - cam_def->unk_48));
            }
        }
        if (cam_def->unk_45 != 0) {
            frame_draw_callback_add(camera_screen_warp_draw, 0);
        }
        if (cam_def->unk_5C != -1) {
            struct Moby *target = moby_array_base_veldin_us + (cam_def->unk_5C << 8);
            s32 (**cb)(void *) = class_vtable_get(target->oclass, 0, 4);
            if (cb != 0) {
                (*cb)(target);
            }
        }
        return;
    } else if (motion->unk_14 == 6) {
        if (cam_def->unk_54 == 0) {
            screen_fade_level_us -= 0.05f;
        }
        if (screen_fade_level_us < 0.0f) {
            screen_fade_level_us = 0.0f;
        }
        if (timer_tick_short_us(&motion->timer) != 0) {
            camera_timed_effect_start(0, 1, 3.0f, 10.0f);
            func_0039BEC0_003EB2F0(4, 2, 0xC, 0, 0);
            if (cam_def->unk_48 < cam_def->unk_46) {
                motion->unk_14 = 4;
                motion->timer = (cam_def->timer);
            } else {
                motion->unk_14 = 5;
                motion->timer = ((cam_def->unk_48 - cam_def->unk_46));
            }
        }
        if (cam_def->unk_45 != 0) {
            frame_draw_callback_add(camera_screen_warp_draw, 0);
        }
        if (cam_def->unk_46 < cam_def->unk_48) {
            if (cam_def->unk_5C != -1) {
                struct Moby *target = moby_array_base_veldin_us + (cam_def->unk_5C << 8);
                s32 (**cb)(void *) = class_vtable_get(target->oclass, 0, 4);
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

        path = map_path_table_veldin_us[cam_def->map_path_index];
        *(vu0_q *)va = *(vu0_q *)&moby->update_dist;
        finished = spline_advance(path, &moby->update_dist, (s32 *)motion, &motion->offset, 0, cam_def->unk_3C * NTSC_FRAME_TIME);
        if (motion->timer != 0) {
            if (timer_tick_short_us(&motion->timer) != 0) {
                finished = 1;
            } else if (cam_def->unk_40 != 0) {
                s16 s = motion->timer;
                if (s < (20)) {
                    finished = 1;
                }
            }
        }
        if (cam_def->unk_39 != 0) {
            finished = 1;
        }
        if (finished != 0) {
            motion->unk_14 = 2;
            if (cam_def->unk_40 == 0) {
                return;
            }
        }
        keys = (CameraFlythroughFovKeys *)cam_def;
        i = 0;
        while (i < 7 && keys->ids[i] >= 0 && keys->ids[i + 1] >= 0) {
            if (motion->segment >= keys->ids[i] && motion->segment < keys->ids[i + 1]) {
                f32 sum = 0.0f;
                f32 fv = motion->offset;
                f32 total;
                f32 r;
                f32 m;
                f32 aa;
                f32 bb;
                s32 j;
                s32 j2;
                for (j = keys->ids[i]; j < motion->segment; j++) {
                    sum = sum + ((CameraFlythroughUpdatePath *)(path + j * 16))->unk_1C;
                }
                total = sum;
                sum = sum + fv;
                for (j2 = motion->segment; j2 < keys->ids[i + 1]; j2++) {
                    total = total + ((CameraFlythroughUpdatePath *)(path + j2 * 16))->unk_1C;
                }
                r = cosine_ease_us(keys->vals[i], keys->vals[i + 1], sum / total);
#ifdef VERSION_KR
                m = r * DEG_TO_RAD(0.5f);
#else
                m = r * DEG_TO_RAD(1.0f);
                m = m * 0.5f;
#endif
                aa = fast_sin_us(m);
                bb = fast_cos_us(m);
                fog_flash_view_settings_us.unk_B0 = aa / bb;
                view_projection_setup_us();
            }
            i++;
        }
        d = vec_distance_us(va, &moby->update_dist);
        travelled = motion->travelled + d;
        motion->travelled = travelled;
        if (cam_def->moby_index >= 0) {
            char *target_moby = moby_array_base_veldin_us + (cam_def->moby_index << 8);
            f32 *look_offset = (f32 *)cam_def->look_offset;
            v2[0] = look_offset[0];
            v2[1] = look_offset[1];
            v2[2] = look_offset[2];
            v2[3] = 0.0f;
            vec_rotate_by_matrix_us(v2, v2, camera_matrix_us + *(s32 *)&moby->prev_state * 0x460);
            vec_add_ba(v3, target_moby + 0x10, v2);
            vec_sub_ab(v1, v3, &moby->update_dist);
        } else {
            char *h;
            d = (travelled / motion->unk_08) * motion->unk_0C;
            h = map_path_table_veldin_us[cam_def->unk_24];
            ia = 0;
            ib = 0.0f;
            spline_advance(h, v2, &ia, &ib, 0, d);
            vec_sub_ab(v1, v2, &moby->update_dist);
        }
        vec_scale_us(v2, hero_gravity_down_us, -1.0f);
        vec_set_length_us(moby, v1, 1.0f);
        vec3_cross_us(&moby->position, moby, v2);
        vec_set_length_us(&moby->position, &moby->position, 1.0f);
        vec3_cross_us(&moby->state, &moby->position, moby);
    }
    if (cam_def->unk_45 != 0) {
        frame_draw_callback_add(camera_screen_warp_draw, 0);
    }
    if (cam_def->unk_5C != -1) {
        struct Moby *target = moby_array_base_veldin_us + (cam_def->unk_5C << 8);
        s32 (**cb)(void *) = class_vtable_get(target->oclass, 0, 4);
        if (cb != 0) {
            (*cb)(target);
        }
    }
}
/* localdecomp:end func_L01_003EB2F0 */
