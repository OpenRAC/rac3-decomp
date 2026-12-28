#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"

extern s32 current_view_index_us;
extern struct CameraTransform camera_transform_rilgar_us[];
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_camera.h"
#include "structs/globals_render.h"
#include "structs/weapons_types.h"
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void homing_rocket_flash_draw_us(struct Moby *);

/* localdecomp:start func_L12_003D4ED0 */
extern s32 homing_rocket_screen_flash_enabled_us;
__asm__(".extern D_L12_001DF00C, 4");
extern f32 D_L12_001DF040_003D4ED0;
__asm__(".extern D_L12_001DF040_003D4ED0, 4");
extern f32 D_L12_001DF044_003D4ED0;
__asm__(".extern D_L12_001DF044_003D4ED0, 4");
extern s32 D_L12_001DF010_003D4ED0;
__asm__(".extern D_L12_001DF010_003D4ED0, 4");
extern f32 homing_rocket_blast_quad_alpha_step_us;
__asm__(".extern D_L12_001DF048, 4");
__asm__(".extern D_001D52F0, 16");
extern struct ScreenState screen_state_us;
extern void random_point_near_us(s32, u32);
extern void fx_screen_rect_us(s32, s32, s32, s32, unsigned long);
extern void homing_rocket_glow_draw(void *, s32, f32, f32);
extern void gravity_direction_us(void *, void *, s32);
extern void fx_quad_setup_us(void *, s32, s32, s32);
extern void fx_quad_draw_us(ExplosionFlashQuad *, vu0_v4 *, s32);

/* Draw callback for the explosion: flashes the whole screen for the first frames when flagged,
   draws a growing then shrinking glow quad, and a fading camera-facing quad at the blast. */
void homing_rocket_flash_draw_us(struct Moby *o) {
    ExplosionFlashQuad s;
    struct HomingRocketFlashRecord *d;
#ifdef VERSION_KR
    f32 f;
    s32 n;
#else
    s32 n;
    s32 col;
    f32 f;
    f32 k;
#endif

    d = o->pvar;
    if (homing_rocket_screen_flash_enabled_us != 0) {
        if (0x3C - d->unk_24 < 2 && d->size != 0) {
            random_point_near_us(0x42, 0x48);
            fx_screen_rect_us(0, screen_state_us.height, 0, screen_state_us.width, (s32)0x80808080);
        }
    }
    if (d->unk_30 != 0) {
        n = 0x3C - d->unk_24;
        if (n < 10) {
#ifdef VERSION_KR
            {
                f32 part = n / 10.0f;
                f = D_L12_001DF040_003D4ED0 + (D_L12_001DF044_003D4ED0 - D_L12_001DF040_003D4ED0) * part;
            }
#else
            f = D_L12_001DF040_003D4ED0 + (D_L12_001DF044_003D4ED0 - D_L12_001DF040_003D4ED0) * ((f32)n / 10.0f);
#endif
            homing_rocket_glow_draw(&o->position, 0x3B, f, 0.5f);
        } else if ((u32)(d->unk_24 - 0x2E) < 4) {
            n = d->unk_24 - 0x2D;
#ifdef VERSION_KR
            {
                f32 part = n / 10.0f;
                f = D_L12_001DF040_003D4ED0 + (D_L12_001DF044_003D4ED0 - D_L12_001DF040_003D4ED0) * part;
            }
#else
            f = D_L12_001DF040_003D4ED0 + (D_L12_001DF044_003D4ED0 - D_L12_001DF040_003D4ED0) * ((f32)n / 10.0f);
#endif
            homing_rocket_glow_draw(&o->position, 0x3B, f, 0.5f);
        }
    }
    if (D_L12_001DF010_003D4ED0 != 0) {
        if (d->size != 0) {
            gravity_direction_us(&o->position, &s.axis, 1);
            f = (f32)d->size;
            f = f * homing_rocket_blast_quad_alpha_step_us;
            fx_quad_setup_us(&s, 0xB, 4, 0x80);
#ifndef VERSION_KR
            col = ((s32)(f * 255.0f) << 24) | 0xFFFFFF;
            k = 0.075f;
#endif
            s.unk_50 = 0;
            s.unk_54 = 0;
            s.unk_58 = 0;
            s.unk_5C = 1.0f;
            s.unk_60 = 1.0f;
#ifdef VERSION_KR
            s.unk_4C = ((s32)(f * 255.0f) << 24) | 0xFFFFFF;
            s.unk_48 = ((s32)(f * 255.0f) << 24) | 0xFFFFFF;
            {
                f32 alpha = f * 255.0f;
                s.unk_44 = ((s32)alpha << 24) | 0xFFFFFF;
            }
#else
            s.unk_4C = col;
            s.unk_48 = col;
            s.unk_44 = col;
            s.unk_40 = col;
#endif
            s.unk_64 = 0;
            s.unk_68 = 1.0f;
#ifdef VERSION_KR
            s.unk_40 = ((s32)(f * 255.0f) << 24) | 0xFFFFFF;
            s.unk_6C = s.unk_68;
#else
            s.unk_6C = 1.0f;
#endif
            vec_sub_ab(&s.r[0], &o->position, &camera_transform_rilgar_us[current_view_index_us]);
            vec_set_length_us(&s.r[1], &s.r[0], 0.1f);
            vec_add_ba(&s.r[2], &camera_transform_rilgar_us[current_view_index_us], &s.r[1]);
            vec3_cross_us(&s.r[3], &s.r[0], &s.axis);
            vec_set_length_us(&s.r[3], &s.r[3], BY_VERSION(k, k, 0.075f));
            vec3_cross_us(&s.r[4], &s.r[3], &s.r[0]);
            vec_set_length_us(&s.r[4], &s.r[4], BY_VERSION(k, k, 0.075f));
            vec_add_ab(&s.r[5], &s.r[2], &s.r[4]);
            vec_add_ab(&s.m[0], &s.r[5], &s.r[3]);
            vec_sub_ab(&s.m[1], &s.r[5], &s.r[3]);
            vec_sub_ab(&s.r[5], &s.r[2], &s.r[4]);
            vec_add_ba(&s.m[2], &s.r[5], &s.r[3]);
            vec_sub_ab(&s.m[3], &s.r[5], &s.r[3]);
            fx_quad_draw_us(&s, 0, 0);
        }
    }
}
/* localdecomp:end func_L12_003D4ED0 */
