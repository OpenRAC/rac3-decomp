#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "structs/insomniac_museum_records.h"

#include "vu0.h"
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L24_00356F38 */
#include "vu0.h"
extern void moby_get_reaction_values_us(void *, s32, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, u8 *);
extern s32 moby_pick_reaction_sequence_us(void *, s32, s32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, u8 *);
extern void func_003BF4F8(void *, void *);
extern s32 side_fighter_is_blocking(void *);
extern void side_fighter_spawn_block_sparks_us(struct SideFighterSpawnRecord *);
extern f32 vec_moby_space_z_us(void *, void *, s32);
extern void gravity_direction_us(void *, void *, s32);
extern void vec_pack_scaled_bytes_us(void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_us(void *);
extern void vec_scale_us(f32 *, void *, f32);
extern void steer_reaction_direction_us(void *, void *, void *, f32, f32, f32);
extern f32 vec_length_xy_us(void *);
extern void set_vector_length_xy_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 D_L24_001D673C_00356F38;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 *unk_1C;
} HitReactionStartUnk50;


/* Starts a hit reaction of the given strength: picks and plays a hurt, knockdown or death
   animation and sets the knockback velocity and timing in the record. Returns 1 if a reaction
   started, 0 if none is available. */
s32 hit_reaction_start_us(void *moby, struct SideFighterTakeRecord *knockback, void *push, s32 lvl, s32 anim) {
    struct SideFighterSpawnRecord *obj = moby;
    struct HitReactionKnockback *r = knockback;
    f32 *dir = push;
    f32 *t;
    s32 ret;
    s32 id;
    f32 x0;
    f32 x1;
    f32 x2;
    f32 x3;
    f32 x4;
    f32 x5;
    f32 x6;
    u8 tmp[16];
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    f32 k;
    f32 k2;

    t = ((HitReactionStartUnk50 *)(*(u8 **)&obj->unk_50[24]))->unk_1C;
    if (anim != -1) {
        id = anim;
    }
    x2 = r->unk_24;
    x3 = r->unk_28;
    x0 = r->unk_1C;
    x1 = r->unk_20;
    x6 = r->unk_2C;
    if (t != 0) {
        r->unk_30 = *t;
        r->unk_34 = *t;
    }
    r->unk_14 = 0;
    ret = 1;
    switch (lvl) {
    default:
    case 1:
        ret = 0;
        r->unk_07 = 0xFF;
        break;
    case 2:
        r->unk_07 = 0xFF;
        if (anim != -1) {
            moby_get_reaction_values_us(obj, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &r->start_key);
            moby_anim_blend_us(obj, anim, r->start_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence_us(obj, 0, &id, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &r->start_key)) {
            moby_anim_blend_us(obj, id, r->start_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence_us(obj, 1, &id, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &r->start_key)) {
        } else if (r->unk_11 != 0xFF) {
            x0 *= 0.5f;
            x1 *= 0.5f;
            x4 = (s8)r->unk_6C;
            x5 = (s8)r->unk_6D;
            moby_anim_blend_us(obj, r->unk_11, r->start_key, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ret = 0;
        }
        break;
    case 3:
        r->unk_07 = 0xFF;
        if (anim != -1) {
            moby_get_reaction_values_us(obj, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &r->unk_79);
            moby_anim_blend_us(obj, anim, r->unk_79, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence_us(obj, 1, &id, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &r->unk_79)) {
            moby_anim_blend_us(obj, id, r->unk_79, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence_us(obj, 0, &id, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &r->unk_79)) {
            moby_anim_blend_us(obj, id, r->unk_79, 3);
            obj->anim_time = obj->anim_step;
        } else if (r->unk_12 != 0xFF) {
            x0 *= 0.75f;
            x1 *= 0.75f;
            x4 = (s8)r->unk_6E;
            x5 = (s8)r->unk_6F;
            moby_anim_blend_us(obj, r->unk_12, r->unk_79, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ret = 0;
        }
        break;
    case 4:
        r->unk_07 = 0xFF;
        r->unk_38 |= 1;
        obj->collision = 0;
        obj->mode_flags &= ~0x1000;
        if (anim != -1) {
            moby_get_reaction_values_us(obj, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &r->unk_7A);
            moby_anim_blend_us(obj, id, r->unk_7A, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence_us(obj, 3, &id, &x0, &x1, &x2, &x3, &x4, &x5, &x6, &r->unk_7A)) {
            moby_anim_blend_us(obj, id, r->unk_7A, 3);
            obj->anim_time = obj->anim_step;
        } else if (r->unk_16 != 0xFF) {
            x4 = (s8)r->unk_72;
            x5 = (s8)r->unk_73;
            moby_anim_blend_us(obj, r->unk_16, r->unk_7A, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ret = 0;
        }
        break;
    case 6:
        ret = 0;
        break;
    case 5:
        r->unk_07 = 0xFF;
        r->unk_38 |= 2;
        obj->collision = 0;
        obj->mode_flags &= ~0x1000;
        if (anim != -1) {
            moby_get_reaction_values_us(obj, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, tmp);
            moby_anim_blend_us(obj, id, 0, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence_us(obj, 4, &id, &x0, &x1, &x2, &x3, &x4, &x5, &x6, tmp)) {
            moby_anim_blend_us(obj, id, 0, 3);
            obj->anim_time = obj->anim_step;
        } else if (r->unk_17 != 0xFF) {
            x0 *= 1.5f;
            x1 *= 1.5f;
            x4 = (s8)r->unk_72;
            x5 = (s8)r->unk_73;
            moby_anim_blend_us(obj, r->unk_17, 0, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ret = 0;
        }
        r->unk_90 = DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME;
        r->unk_94 = DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME;
        break;
    }
    if (side_fighter_is_blocking(obj) == 0) {
        func_003BF4F8(obj, r);
    } else {
        side_fighter_spawn_block_sparks_us(obj);
    }
    if (ret != 0) {
    if (lvl != 1) {
        if (D_L24_001D673C_00356F38 != 0) {
            k = vec_moby_space_z_us(obj, dir, 0);
            if (k < 1.0f) {
                k = 1.0f;
            }
            gravity_direction_us(obj->unk_10, v30, 0);
            vec_set_length_us(v50, dir, -1.0f);
            vec_pack_scaled_bytes_us(v50, &r->angle);
            k2 = vec3_dot_us(v30, dir);
            vec_set_length_us(v40, v30, k2);
            vec_sub_ab(dir, dir, v40);
            if (vec_length_us(dir) < 1.0f) {
                vec_set_length_us(dir, dir, 1.0f);
            }
            vec_scale_us(&r->unk_80.x, dir, x0);
            vec_set_length_us(v40, v30, -x1 * k);
            vec_add_ab(&r->unk_80, &r->unk_80, v40);
        } else {
            steer_reaction_direction_us(obj, dir, dir, 5.0f, DEG_TO_RAD(45.0f), 4.0f);
            if (vec_length_xy_us(dir) < 1.0f) {
                set_vector_length_xy_us(dir, dir, 1.0f);
            }
            if (dir[2] < 1.0f) {
                dir[2] = 1.0f;
            }
            r->unk_80.x = dir[0] * x0;
            r->unk_80.y = dir[1] * x0;
            r->unk_80.z = dir[2] * x1;
            r->angle = angle_add_us(fast_atan2_us(dir[0], dir[1]), 3.14159f);
        }
        if (r->unk_76 != 0 && lvl < 4) {
            r->unk_4C = 0.0f;
            r->unk_50 = 0.0f;
            r->unk_54 = -1.0f;
            r->unk_60 = -1.0f;
        } else {
            r->unk_54 = x4;
            r->unk_60 = x5;
            r->unk_4C = x2;
            r->unk_50 = x3;
            r->unk_2C = x6;
        }
    }
    return 1;
    }
    return 0;
}
/* localdecomp:end func_L24_00356F38 */
