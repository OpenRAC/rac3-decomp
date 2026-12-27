#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void camera_reset_follow(s32, s32);
#include "vu0.h"
extern f32 fast_asin_us(f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"


/* localdecomp:start func_L01_003E8DD8 */
#include "vu0.h"
typedef struct {
    u8 unk_00[0x50];
    MpCameraObject *unk_50;
    MpCameraObject *unk_54;
    u8 unk_58[0x90 - 0x58];
    vu0_v4 unk_90;
    u8 unk_A0[0x150 - 0xA0];
    CameraLookCondView unk_150;
    u8 unk_250[0x460 - 0x250];
} E_003EAC70;
typedef struct {
    u8 unk_00[0x1C];
    LookCameraVars *r;
} CameraInstanceEntry;
typedef struct {
    u8 unk_00[0x198];
    u16 counter;
    u16 unk_19A;
    u32 unk_19C;
    u32 unk_1A0;
} St_003EAC70;
typedef struct {
    u8 unk_00[0x18];
    s32 unk_18;
} H_003EAC70;


extern CameraInstanceEntry *D_L01_001DF884;
extern E_003EAC70 camera_transform_us[];
extern s32 D_L01_001DF740_003E8DD8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DF740_003E8DD8, 4");
extern St_003EAC70 usage_records_us;
extern s32 play_time_ticks_us;
extern s32 level_current_us;
extern H_003EAC70 *camera_collider_at(void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 timer_tick_short_us(void *);
extern void camera_steer_at(s32, f32 *, f32, f32);

/* Decides whether the look camera should take over, returning 1 when it should. While the look is
   requested the camera turns towards the hero's facing and it takes over after six frames (at
   once when class 0x20 is involved); on release the camera keeps turning for up to 30 frames, or
   is reset if it faces 80 degrees or more away from the hero. */
s32 camera_look_cond_us(MpCameraObject *o, MpCameraObject *a) {
    vu0_v4 v;
    vu0_v4 d1;
    vu0_v4 d2;
    E_003EAC70 *e;
    CameraLookCondView *f;
    LookCameraVars *r;
    MpCameraObject *p;
    s32 *slot;
    f32 len;
    s32 n;

    e = &camera_transform_us[o->player];
    slot = &D_L01_001DF740_003E8DD8[o->player];
    r = D_L01_001DF884[o->unk_84].r;
    f = &e->unk_150;
    if (*slot != 0) {
        *slot = 0;
        return 0;
    }
    *slot = 0;
    if (f->unk_FC == o->unk_86 || f->unk_FC == 0x51) {
        p = e->unk_50;
        if ((a->unk_86 == 0x20 || a->unk_86 == 0 || a->unk_86 == 10 || a->unk_86 == 14 || a->unk_86 == 2) &&
            (a->unk_86 == 0x20 || p->unk_86 == 0 || p->unk_86 == 10 || p->unk_86 == 14 || p->unk_86 == 2)) {
            H_003EAC70 *h;
            *(vu0_q *)&v = f->unk_40;
            h = camera_collider_at(&v, 0.25f);
            if (h != 0 && (h->unk_18 & 1)) {
                return 0;
            }
            r->unk_28[o->player] = 1;
            r->unk_30[o->player] = 0;
            r->unk_20[o->player]++;
            if (r->unk_20[o->player] >= 7) {
                if ((e->unk_54 != 0 && e->unk_54->unk_86 == 0x20) || p->unk_86 == 0x20) {
                    r->unk_3C[o->player] = 1;
                    return 1;
                }
                if (p->unk_86 == 0) {
                    o->unk_7C = 5;
                }
                return 1;
            }
            if ((e->unk_54 != 0 && e->unk_54->unk_86 == 0x20) || p->unk_86 == 0x20) {
                r->unk_3C[o->player] = 1;
                return 1;
            }
            v.x = fast_cos_us(f->angle);
            v.y = fast_sin_us(f->angle);
            v.z = 0.0f;
            camera_steer_at(o->player, &v.x, 0.06981317f, v.z);
        } else {
            r->unk_20[o->player] = 0;
            r->unk_28[o->player] = 0;
        }
    } else {
        r->unk_20[o->player] = 0;
        if (r->unk_28[o->player] != 0) {
            r->unk_28[o->player] = 0;
            if (e->unk_50->unk_86 == 0) {
                if (usage_records_us.counter < 0xFFFF) {
                    usage_records_us.counter++;
                }
                n = (play_time_ticks_us);
                if (usage_records_us.unk_19C < n) {
                    usage_records_us.unk_19C = n;
                }
                usage_records_us.unk_1A0 = usage_records_us.unk_1A0 | (1 << level_current_us) | 0x80000000;
                vec_scale_us(&v, &e->unk_90, vec3_dot_us(&e->unk_90, e->unk_50));
                vec_sub_ba(&d1, &e->unk_50->pos, &v);
                vec_scale_us(&v, &e->unk_90, vec3_dot_us(&e->unk_90, &f->unk_F0->unk_C0));
                vec_sub_ba(&d2, &f->unk_F0->unk_C0, &v);
                len = vec_length_us(&d2);
                if (len != 0.0f) {
                    len *= vec_length_us(&d1);
                }
                if (len != 0.0f) {
                    if (1.5707964f - fast_asin_us(vec3_dot_us(&d2, &d1) / len) >= 1.3962634f) {
                        camera_reset_follow(o->player, 1);
                        return 0;
                    }
                }
                r->unk_30[o->player] = 0x1e;
            }
        }
    }
    if (r->unk_30[o->player] != 0 && e->unk_50->unk_86 != 0x20 && (e->unk_54 == 0 || e->unk_54->unk_86 == 0x20)) {
        timer_tick_short_us(&r->unk_30[o->player]);
        v.x = fast_cos_us(f->angle);
        v.y = fast_sin_us(f->angle);
        v.z = 0.0f;
        camera_steer_at(o->player, &v.x, 0.13962634f, v.z);
    }
    return 0;
}
/* localdecomp:end func_L01_003E8DD8 */
