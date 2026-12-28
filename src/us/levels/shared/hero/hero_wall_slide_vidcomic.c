#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ s32 moby_stood_on;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad20[0x20];
    /* 0x40 */ vu0_v4 unk_40;
} H_4B99D0;

/* localdecomp:start func_L30_004B99D0 */
#include "vu0.h"
extern struct Hero hero_us;
extern H_4B99D0 D_L30_001E9000_004B99D0;
__asm__(".extern D_L30_001E9000_004B99D0, 16");
extern f32 hero_frame_length_xy(void *);
extern void hero_point_local_us(f32 *, f32, f32, f32, s32);
extern f32 vec_length_xy_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void hero_set_up_component(void *dst, void *src, f32 k);
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 collision_hit_material_us(void);
extern f32 hero_frame_angle_from_up(void *);
extern f32 vec3_dot_us(void *, void *);

/* Probes for ground in front of the hero with two coll_line tests at heights set by hero mode and
 * speed, and acts on the hit slope and material; skipped when the hero is not moving. */
void hero_wall_slide_vidcomic_us(s32 force)
{
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    f32 h;
    f32 k;
    f32 f;
    f32 g;
    s32 r;

    if (hero_frame_length_xy(&hero_us.intended_vel) < 0.00166666682f) {
        return;
    }
    h = 0.395f;
    k = 0.5f;
    if ((u32)(hero_us.state_type - 0x11) < 2) {
        h = 0.0f;
        k = 0.7f;
    } else if (hero_us.body_kind == 1) {
        h = 0.35f;
        k = 0.27f;
    } else if (hero_us.body_kind == 5) {
        h = 0.4f;
        k = 0.9f;
    }
    hero_point_local_us(&a.x, 0.0f, 0.0f, h, 1);
    hero_point_local_us(&c.x, 0.0f, 0.0f, h * 0.3f, 1);
    if (force != 0 || vec_length_xy_us(&hero_us.intended_vel) < 0.01f) {
        vec_set_length_us(&b, &hero_us.facing_dir, k);
        vec_set_length_us(&d, &hero_us.facing_dir, k * 1.4f);
    } else {
        hero_set_up_component(&b, &hero_us.intended_vel, 0.0f);
        vec_set_length_us(&b, &b, k);
        vec_scale_us(&d, &b, 1.4f);
    }
    vec_add_ba(&b, &b, &a);
    vec_add_ab(&d, &d, &c);
    r = -1;
    if (coll_line_us(&c, &d, 2, hero_us.body_moby, 0) != 0 && D_L30_001E9000_004B99D0.unk_1C > 0) {
        r = collision_hit_material_us();
    }
    f = 0.0f;
    if (coll_line_us(&a, &b, 2, hero_us.body_moby, 0) != 0 && D_L30_001E9000_004B99D0.unk_1C > 0) {
        f = hero_frame_angle_from_up(&D_L30_001E9000_004B99D0.unk_40);
    }
    if (f >= DEG_TO_RAD(50.0f) || r == 8 || r == 12) {
        hero_us.moby_stood_on = D_L30_001E9000_004B99D0.moby_stood_on;
        hero_set_up_component(&D_L30_001E9000_004B99D0.unk_40, &D_L30_001E9000_004B99D0.unk_40, 0.0f);
        vec_set_length_us(&D_L30_001E9000_004B99D0.unk_40, &D_L30_001E9000_004B99D0.unk_40, 1.0f);
        g = vec3_dot_us(&D_L30_001E9000_004B99D0.unk_40, &hero_us.intended_vel);
        if (g < 0.0f) {
            vec_scale_us(&D_L30_001E9000_004B99D0.unk_40, &D_L30_001E9000_004B99D0.unk_40, -g);
            vec_add_ba(&hero_us.intended_vel, &hero_us.intended_vel, &D_L30_001E9000_004B99D0.unk_40);
        }
    }
}
/* localdecomp:end func_L30_004B99D0 */
