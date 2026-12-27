#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"


/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern u8 hero_value_decode_table[];
extern void vec_scale(void *, void *, f32);

/* localdecomp:start func_L39_006314E0 */
#include "vu0.h"


extern struct CollResult coll_result;
extern f32 hero_flat_length_mp(struct MpHero *, f32 *);
extern void hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void hero_set_up_component_mp(HeroWallGravityView *, struct CollResultNormal *, struct CollResultNormal *, f32);
extern f32 hero_slope_angle_mp(struct MpHero *, struct CollResultNormal *);
extern f32 vec_length_xy(struct CollResultNormal *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);

/* Casts two lines ahead of the moving multiplayer hero. On a steep surface (50 degrees or more)
   or collision material 8 or 12, it records the moby hit and removes the velocity into that
   surface. use_facing nonzero makes the lines follow his facing instead of his velocity. */
void hero_wall_collide_mp(struct MpHero *ratchet, s32 use_facing) {
    HeroWallCollideHeroValueDecodeBuffer buf;
    f32 reach;
    f32 height;

    if (hero_flat_length_mp(ratchet, &ratchet->velocity.x) < 0.002f) {
        return;
    }
    height = 0.37f;
    reach = 0.5f;
    {
        u32 dec;
        s32 eq;

    {
        u8 *q = ratchet->state_type;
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
                *p++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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
        u8 *q = ratchet->state_type;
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
                *p++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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
            height = 0.0f;
            reach = 0.7f;
        }
    }
    {
        struct CollResultNormal high_end;
        struct CollResultNormal low_start;
        struct CollResultNormal low_end;
        f32 slope;
        s32 material;

        ((void (*)(u8 *, f32 *, f32, f32, f32, s32))hero_point_local_mp)(ratchet, buf.f, 0.0f, 0.0f, height, 1);
        ((void (*)(u8 *, f32 *, f32, f32, f32, s32))hero_point_local_mp)(ratchet, low_start.unk_00, 0.0f, 0.0f, height * 0.3f, 1);
        if (use_facing != 0 || vec_length_xy(&ratchet->velocity) < 0.01f) {
            vec_set_length(&high_end, &ratchet->matrix_x, reach);
            vec_set_length(&low_end, &ratchet->matrix_x, reach * 1.4f);
        } else {
            hero_set_up_component_mp((HeroWallGravityView *)ratchet, &high_end, &ratchet->velocity, 0.0f);
            vec_set_length(&high_end, &high_end, reach);
            vec_scale(&low_end, &high_end, 1.4f);
        }
        vec_add_ba(&high_end, &high_end, &buf);
        vec_add_ab(&low_end, &low_end, &low_start);
        material = -1;
        if (coll_line(&low_start, &low_end, 2, ratchet->body_moby, 0) != 0 && coll_result.surface > 0) {
            material = collision_hit_material();
        }
        slope = 0.0f;
        if (coll_line(&buf, &high_end, 2, (void *)ratchet->body_moby, 0) != 0 && coll_result.surface > 0) {
            slope = hero_slope_angle_mp(ratchet, &coll_result.normal);
        }
        if (slope >= 0.87266463f || material == 8 || material == 12) {
            f32 dot;
            ratchet->unk_200 = (s32)coll_result.moby;
            hero_set_up_component_mp((HeroWallGravityView *)ratchet, &coll_result.normal, &coll_result.normal, 0.0f);
            vec_set_length(&coll_result.normal, &coll_result.normal, 1.0f);
            dot = vec3_dot(&coll_result.normal, &ratchet->velocity);
            if (dot < 0.0f) {
                vec_scale(&coll_result.normal, &coll_result.normal, -dot);
                vec_add_ba(&ratchet->velocity, &ratchet->velocity, &coll_result.normal);
            }
        }
    }
}
/* localdecomp:end func_L39_006314E0 */

/* localdecomp:start func_L39_006318E8 */
#include "vu0.h"

extern void coll_segment_clip_positive(void *, void *);

/* Builds the two ends of a vertical line through the hero, at offsets start_offset and
   end_offset along up: along his body moby's up axis when use_body_up is set, otherwise along
   world z with the second end kept at or above zero. */
void hero_probe_segment_mp(struct MpHero *ratchet, f32 *start, f32 *end, s32 use_body_up, f32 start_offset, f32 end_offset) {
    struct CollResultNormal offset;
    struct CollResultNormal start_copy;

    if (use_body_up) {
        vec_set_length(&offset, (u8 *)ratchet->body_moby + 0xE0, end_offset);
        vec_add_ba(end, &ratchet->position, &offset);
        vec_set_length(&offset, (u8 *)ratchet->body_moby + 0xE0, start_offset);
        vec_add_ab(start, &ratchet->position, &offset);
        *(vu0_q *)&start_copy.unk_00 = *(vu0_q *)start;
        coll_segment_clip_positive(&start_copy, end);
    } else {
        *(vu0_q *)&offset.unk_00 = *(vu0_q *)&ratchet->position;
        *(vu0_q *)end = *(vu0_q *)&offset.unk_00;
        end[2] = end[2] + end_offset;
        if (end[2] < 0.0f) {
            end[2] = 0.0f;
        }
        *(vu0_q *)start = *(vu0_q *)&offset.unk_00;
        start[2] = start[2] + start_offset;
    }
}
/* localdecomp:end func_L39_006318E8 */
