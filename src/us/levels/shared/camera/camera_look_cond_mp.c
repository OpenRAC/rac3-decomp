#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/camera_types.h"

extern struct GameCamera mp_game_cameras_us[];

/* localdecomp:start func_L39_0056ED40 */
#include "vu0.h"
typedef struct {
    u8 unk_00[0x50];
    MpCameraObject *current_camera;
    MpCameraObject *unk_54;
    u8 unk_58[0x90 - 0x58];
    vu0_v4 unk_90;
    u8 unk_A0[0x150 - 0xA0];
    MpCameraHeroCopy hero_copy;
    u8 unk_250[0x460 - 0x250];
} MpGameCamera;
typedef struct {
    u8 unk_00[0x1C];
    LookCameraVars *r;
} LevelCameraRowMp;


extern LevelCameraRowMp *D_L39_0024B950_rows;
extern s32 D_L39_0024B850_0056ED40[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B850_0056ED40, 4");
extern UsageRecordBlock D_L39_00200420;
extern s32 D_L39_00240508_0056ED40;
extern s32 current_level_mp_us;
extern LevelVolumeRecord *camera_collider_at(void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_asin_us(f32);
extern s32 timer_tick_short_us(void *);
extern void camera_steer_at(s32, f32 *, f32, f32);
extern void camera_reset_follow_mp(s32, s32);

/* Per-object step for a tracked-object table entry: counts hits while the linked target is in the
 * matching state (7 reached returns 1), nudges the tracked direction, and on release compares
 * angles. Returns 1 when the count is reached, else 0. */
s32 camera_look_cond_mp_us(MpCameraObject *o, MpCameraObject *a) {
    vu0_v4 v;
    vu0_v4 d1;
    vu0_v4 d2;
    MpGameCamera *e;
    MpCameraHeroCopy *f;
    LookCameraVars *r;
    MpCameraObject *p;
    s32 *slot;
    f32 len;
    s32 n;

    e = (MpGameCamera *)&mp_game_cameras_us[o->player];
    slot = &D_L39_0024B850_0056ED40[o->player];
    r = D_L39_0024B950_rows[o->record_index].r;
    f = &e->hero_copy;
    if (*slot != 0) {
        *slot = 0;
        return 0;
    }
    *slot = 0;
    if (f->unk_FC == o->cam_class || f->unk_FC == 0x51) {
        p = e->current_camera;
        if ((a->cam_class == 0x20 || a->cam_class == 0 || a->cam_class == 10 || a->cam_class == 14 || a->cam_class == 2) &&
            (a->cam_class == 0x20 || p->cam_class == 0 || p->cam_class == 10 || p->cam_class == 14 || p->cam_class == 2)) {
            LevelVolumeRecord *h;
            *(vu0_q *)&v = f->unk_40;
            h = camera_collider_at(&v, 0.25f);
            if (h != 0 && (h->unk_18 & 1)) {
                return 0;
            }
            r->was_asked[o->player] = 1;
            r->steer_frames[o->player] = 0;
            r->frames_asked[o->player]++;
            if (r->frames_asked[o->player] >= 7) {
                if ((e->unk_54 != 0 && e->unk_54->cam_class == 0x20) || p->cam_class == 0x20) {
                    r->unk_3C[o->player] = 1;
                    return 1;
                }
                if (p->cam_class == 0) {
                    o->priority = 5;
                }
                return 1;
            }
            if ((e->unk_54 != 0 && e->unk_54->cam_class == 0x20) || p->cam_class == 0x20) {
                r->unk_3C[o->player] = 1;
                return 1;
            }
            v.x = fast_cos_us(f->angle);
            v.y = fast_sin_us(f->angle);
            v.z = 0.0f;
            camera_steer_at(o->player, &v.x, DEG_TO_RAD(4.0f), v.z);
        } else {
            r->frames_asked[o->player] = 0;
            r->was_asked[o->player] = 0;
        }
    } else {
        r->frames_asked[o->player] = 0;
        if (r->was_asked[o->player] != 0) {
            r->was_asked[o->player] = 0;
            if (e->current_camera->cam_class == 0) {
                if (D_L39_00200420.counter < 0xFFFF) {
                    D_L39_00200420.counter++;
                }
                n = D_L39_00240508_0056ED40;
                if (D_L39_00200420.game_time < n) {
                    D_L39_00200420.game_time = n;
                }
                D_L39_00200420.unk_1A0 = D_L39_00200420.unk_1A0 | (1 << current_level_mp_us) | 0x80000000;
                vec_scale_us(&v, &e->unk_90, vec3_dot_us(&e->unk_90, e->current_camera));
                vec_sub_ba(&d1, &e->current_camera->pos, &v);
                vec_scale_us(&v, &e->unk_90, vec3_dot_us(&e->unk_90, &f->unk_F0->matrix[0]));
                vec_sub_ba(&d2, &f->unk_F0->matrix[0], &v);
                len = vec_length_us(&d2);
                if (len != 0.0f) {
                    len *= vec_length_us(&d1);
                }
                if (len != 0.0f) {
                    if (1.5707964f - fast_asin_us(vec3_dot_us(&d2, &d1) / len) >= DEG_TO_RAD(80.0f)) {
                        camera_reset_follow_mp(o->player, 1);
                        return 0;
                    }
                }
                r->steer_frames[o->player] = 0x1E;
            }
        }
    }
    if (r->steer_frames[o->player] != 0 && e->current_camera->cam_class != 0x20 && (e->unk_54 == 0 || e->unk_54->cam_class == 0x20)) {
        timer_tick_short_us(&r->steer_frames[o->player]);
        v.x = fast_cos_us(f->angle);
        v.y = fast_sin_us(f->angle);
        v.z = 0.0f;
        camera_steer_at(o->player, &v.x, DEG_TO_RAD(8.0f), v.z);
    }
    return 0;
}
/* localdecomp:end func_L39_0056ED40 */
