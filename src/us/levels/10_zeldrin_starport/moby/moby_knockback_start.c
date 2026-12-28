#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "structs/moby.h"
#include "structs/zeldrin_starport_records.h"

#include "vu0.h"
#include "pvars/florana.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L10_003B74A0 */


extern s32 D_L10_001D673C_003B74A0;
__asm__(".extern D_L10_001D673C_003B74A0, 4");

extern s32 moby_pick_reaction_sequence_us(void *, s32, void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern void armed_walker_anim_blend(void *, s32, s32, s32);
extern void func_003BF4F8(void *, void *);
extern f32 vec_moby_space_z_us(void *, void *, s32);
extern void gravity_direction_us(void *, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void set_vector_length_xy_us(void *, void *, f32);
extern void vec_pack_scaled_bytes_us(void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_us(void *);
extern f32 vec_length_xy_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void steer_reaction_direction_us(void *, void *, void *, f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);

/* Starts a knockback reaction of the given grade: picks an animation and its speeds (class data,
   or the fallbacks in knock), starts the hit flash and computes the launch velocity and facing
   from direction. Returns 1 if a reaction started. */
s32 moby_knockback_start_us(struct Moby *m, struct MobyKnockbackStartKnock *hit, struct FloranaEnemyProjectileVars *vec, s32 type) {
    vu0_v4 buf[4];
    KnockbackMotion o;
    s32 ok;
    f32 f20;
    f32 f21;

    o.c = hit->unk_24;
    o.d = hit->unk_28;
    o.a = hit->unk_1C;
    o.b = hit->unk_20;
    ok = 1;
    o.g = hit->scale;
    switch (type) {
    default:
    case 1:
        hit->unk_07 = 0xFF;
        break;
    case 2:
        hit->unk_07 = 0xFF;
        if (m->behavior != 5) {
            if (moby_pick_reaction_sequence_us(m, 0, &o.sequence, &o.a, &o.b, &o.c, &o.d, &o.minus_one, &o.minus_one2, &o.g, &buf[0]) != 0) {
                armed_walker_anim_blend(m, o.sequence, 3, 3);
            } else if (moby_pick_reaction_sequence_us(m, 1, &o.sequence, &o.a, &o.b, &o.c, &o.d, &o.minus_one, &o.minus_one2, &o.g, &buf[0]) != 0) {
            } else if (hit->sequence_11 != 0xFF) {
                o.a = o.a * 0.5f;
                o.b = o.b * 0.5f;
                o.minus_one = (f32) hit->loop_sound;
                o.minus_one2 = (f32) hit->sound_slot;
                armed_walker_anim_blend(m, hit->sequence_11, 3, 3);
            } else {
                ok = 0;
            }
        } else {
            ok = 0;
        }
        break;
    case 3:
        hit->unk_07 = 0xFF;
        if (m->behavior != 5) {
            if (moby_pick_reaction_sequence_us(m, 1, &o.sequence, &o.a, &o.b, &o.c, &o.d, &o.minus_one, &o.minus_one2, &o.g, &buf[0]) != 0) {
                armed_walker_anim_blend(m, o.sequence, 0, 3);
            } else if (moby_pick_reaction_sequence_us(m, 0, &o.sequence, &o.a, &o.b, &o.c, &o.d, &o.minus_one, &o.minus_one2, &o.g, &buf[0]) != 0) {
                armed_walker_anim_blend(m, o.sequence, 3, 3);
            } else if (hit->sequence_12 != 0xFF) {
                o.a = o.a * 0.75f;
                o.b = o.b * 0.75f;
                o.minus_one = (f32) hit->anim_trigger_count;
                o.minus_one2 = (f32) hit->shadow_range;
                armed_walker_anim_blend(m, hit->sequence_12, 3, 3);
            } else {
                ok = 0;
            }
        } else {
            ok = 0;
        }
        break;
    case 6:
        hit->unk_07 = 0xFF;
        if (m->behavior != 5 && moby_pick_reaction_sequence_us(m, 5, &o.sequence, &o.a, &o.b, &o.c, &o.d, &o.minus_one, &o.minus_one2, &o.g, &buf[0]) != 0) {
            armed_walker_anim_blend(m, o.sequence, 0, 3);
        } else {
            ok = 0;
        }
        break;
    case 4:
        hit->unk_38 |= 1;
        hit->unk_07 = 0xFF;
        m->collision = 0;
        m->mode_flags &= 0xEFFF;
        if (m->behavior != 5) {
            if (moby_pick_reaction_sequence_us(m, 3, &o.sequence, &o.a, &o.b, &o.c, &o.d, &o.minus_one, &o.minus_one2, &o.g, &buf[0]) != 0) {
                armed_walker_anim_blend(m, o.sequence, 3, 3);
            } else if (hit->sequence_16 != 0xFF) {
                o.minus_one = (f32) hit->unk_72;
                o.minus_one2 = (f32) hit->unk_73;
                armed_walker_anim_blend(m, hit->sequence_16, 3, 3);
            } else {
                ok = 0;
            }
        } else {
            ok = 0;
        }
        break;
    case 5:
        hit->unk_38 |= 2;
        hit->unk_07 = 0xFF;
        m->collision = 0;
        m->mode_flags &= 0xEFFF;
        if (m->behavior != 5) {
            if (moby_pick_reaction_sequence_us(m, 4, &o.sequence, &o.a, &o.b, &o.c, &o.d, &o.minus_one, &o.minus_one2, &o.g, &buf[0]) != 0) {
                armed_walker_anim_blend(m, o.sequence, 0, 3);
            } else if (hit->sequence_17 != 0xFF) {
                o.a = o.a * 1.5f;
                o.b = o.b * 1.5f;
                o.minus_one = (f32) hit->unk_72;
                o.minus_one2 = (f32) hit->unk_73;
                armed_walker_anim_blend(m, hit->sequence_17, 0, 3);
            } else {
                ok = 0;
            }
        } else {
            ok = 0;
        }
        hit->unk_90 = DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME;
        hit->unk_94 = DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME;
        break;
    }
    func_003BF4F8(m, hit);
    if (type != 1 && ok != 0) {
    if (D_L10_001D673C_003B74A0 != 0) {
        f21 = 1.0f;
        f20 = vec_moby_space_z_us(m, vec, 0);
        if (f20 < f21) {
            f20 = f21;
        }
        gravity_direction_us(&m->position, &buf[1], 0);
        vec_set_length_us(&buf[3], vec, -1.0f);
        vec_pack_scaled_bytes_us(&buf[3], &hit->angle);
        {
            f32 d = vec3_dot_us(&buf[1], vec);
            vec_set_length_us(&buf[2], &buf[1], d);
        }
        vec_sub_ab(vec, vec, &buf[2]);
        if (vec_length_us(vec) < f21) {
            vec_set_length_us(vec, vec, f21);
        }
        vec_scale_us(&hit->bsphere_class, vec, o.a);
        vec_set_length_us(&buf[2], &buf[1], -o.b * f20);
        vec_add_ab(&hit->bsphere_class, &hit->bsphere_class, &buf[2]);
    } else {
        steer_reaction_direction_us(m, vec, vec, 5.0f, DEG_TO_RAD(45.0f), 4.0f);
        f20 = 1.0f;
        if (vec_length_xy_us(vec) < f20) {
            set_vector_length_xy_us(vec, vec, f20);
        }
        if (vec->from.z < f20) {
            vec->from.z = f20;
        }
        hit->bsphere_class.x = *(f32 *)vec * o.a;
        hit->bsphere_class.y = vec->from.y * o.a;
        hit->bsphere_class.z = vec->from.z * o.b;
        hit->angle = angle_add_us(fast_atan2_us(*(f32 *)vec, vec->from.y), 3.14159f);
    }
    if (hit->unk_76 != 0 && type < 4) {
        hit->anim_step = 0.0f;
        hit->unk_50 = 0.0f;
        hit->minus_one = -1.0f;
        hit->minus_one2 = -1.0f;
    } else {
        hit->minus_one = o.minus_one;
        hit->minus_one2 = o.minus_one2;
        hit->anim_step = o.c;
        hit->unk_50 = o.d;
        hit->scale = o.g;
    }
    return 1;
    }
    return 0;
}

/* localdecomp:end func_L10_003B74A0 */
