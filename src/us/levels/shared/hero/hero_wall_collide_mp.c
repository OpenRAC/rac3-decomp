#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"

extern u8 hero_value_decode_table_us[];
extern void vec_scale_us(void *, void *, f32);

/* localdecomp:start func_L39_0062EC98 */
#include "vu0.h"


extern struct CollResult coll_result_mp_us;
extern f32 hero_flat_length_mp(struct MpHero *, f32 *);
extern void hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void hero_set_up_component_mp(HeroWallGravityView *, struct CollResultNormal *, struct CollResultNormal *, f32);
extern f32 hero_slope_angle_mp(struct MpHero *, struct CollResultNormal *);
extern f32 vec_length_xy_us(struct CollResultNormal *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 collision_hit_material_us(void);

/* Moves a character's velocity against walls: casts two short collision lines from its position
 * and, when one hits a steep surface or material 8 or 12, removes the part of its velocity pointing
 * into the wall. */
void hero_wall_collide_mp_us(struct MpHero *s, s32 a1) {
    HeroWallCollideHeroValueDecodeBuffer buf;
    f32 sc;
    f32 len;

    if (hero_flat_length_mp(s, &s->velocity.x) < 0.00166666682f) {
        return;
    }
    len = 0.37f;
    sc = 0.5f;
    {
        u32 dec;
        s32 eq;

    {
        u8 *q = s->state_type;
        if (*q == 0) {
            dec = 0;
        } else {
            u32 x;
            u32 y;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *p;

            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            p = buf.b;
            for (i = 0; i < 40; i += 5) {
                *p++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            x = buf.w[0] ^ (u32)q;
            y = buf.w[1] ^ x;
            buf.w[0] = x;
            buf.w[1] = y;
            dec = y;
        }
    }
        eq = dec == 0x11;
        if (!eq) {
    {
        u8 *q = s->state_type;
        if (*q == 0) {
            dec = 0;
        } else {
            u32 x;
            u32 y;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *p;

            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            p = buf.b;
            for (i = 0; i < 40; i += 5) {
                *p++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            x = buf.w[0] ^ (u32)q;
            y = buf.w[1] ^ x;
            buf.w[0] = x;
            buf.w[1] = y;
            dec = y;
        }
    }
            eq = dec == 0x12;
        }
        if (eq) {
            len = 0.0f;
            sc = 0.7f;
        }
    }
    {
        struct CollResultNormal b;
        struct CollResultNormal c;
        struct CollResultNormal d;
        f32 hit;
        s32 r;

        ((void (*)(u8 *, f32 *, f32, f32, f32, s32))hero_point_local_mp)(s, buf.f, 0.0f, 0.0f, len, 1);
        ((void (*)(u8 *, f32 *, f32, f32, f32, s32))hero_point_local_mp)(s, c.unk_00, 0.0f, 0.0f, len * 0.3f, 1);
        if (a1 != 0 || vec_length_xy_us(&s->velocity) < 0.01f) {
            vec_set_length_us(&b, &s->matrix_x, sc);
            vec_set_length_us(&d, &s->matrix_x, sc * 1.4f);
        } else {
            hero_set_up_component_mp((HeroWallGravityView *)s, &b, &s->velocity, 0.0f);
            vec_set_length_us(&b, &b, sc);
            vec_scale_us(&d, &b, 1.4f);
        }
        vec_add_ba(&b, &b, &buf);
        vec_add_ab(&d, &d, &c);
        r = -1;
        if (coll_line_us(&c, &d, 2, s->body_moby, 0) != 0 && coll_result_mp_us.surface > 0) {
            r = collision_hit_material_us();
        }
        hit = 0.0f;
        if (coll_line_us(&buf, &b, 2, (void *)s->body_moby, 0) != 0 && coll_result_mp_us.surface > 0) {
            hit = hero_slope_angle_mp(s, &coll_result_mp_us.normal);
        }
        if (hit >= DEG_TO_RAD(50.0f) || r == 8 || r == 12) {
            f32 dot;
            s->unk_200 = (s32)coll_result_mp_us.moby;
            hero_set_up_component_mp((HeroWallGravityView *)s, &coll_result_mp_us.normal, &coll_result_mp_us.normal, 0.0f);
            vec_set_length_us(&coll_result_mp_us.normal, &coll_result_mp_us.normal, 1.0f);
            dot = vec3_dot_us(&coll_result_mp_us.normal, &s->velocity);
            if (dot < 0.0f) {
                vec_scale_us(&coll_result_mp_us.normal, &coll_result_mp_us.normal, -dot);
                vec_add_ba(&s->velocity, &s->velocity, &coll_result_mp_us.normal);
            }
        }
    }
}
/* localdecomp:end func_L39_0062EC98 */
