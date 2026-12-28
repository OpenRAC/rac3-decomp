#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/math/interpolate_wrapped_angle_cosine_eased.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_004453B8 */
extern f32 angle_sub(f32 a, f32 b);
extern f32 fast_cos(f32 a);
extern f32 angle_add(f32 a, f32 b);

/* Interpolates between angles a and b the short way round, with cosine ease-in and ease-out; t
   runs from 0 to 1. */
f32 interpolate_wrapped_angle_cosine_eased(f32 from_angle, f32 to_angle, f32 t) {
    f32 difference = angle_sub(to_angle, from_angle);
    f32 cos_phase = fast_cos(t * 3.1415927f);
    return angle_add(from_angle, difference * ((1.0f - cos_phase) * 0.5f));
}
/* localdecomp:end func_L01_004453B8 */

/* localdecomp:start func_L01_00445438 */
extern void vec_scale(void *, void *, f32);
/* Interpolates from a to b into out with cosine ease-in and ease-out; t exactly 0 or 1 copies
   the end point. */
void vec_lerp_cosine_eased(vu0_v4 *out, vu0_v4 *from, vu0_v4 *to, f32 t) {
    vu0_v4 delta;
    f32 eased;
    if (t == 0.0f) *out = *from;
    else if (t == 1.0f) *out = *to;
    else {
        eased = (1.0f - fast_cos(t * 3.1415927f)) * 0.5f;
        vec_sub_ab(&delta, to, from);
        vec_scale(&delta, &delta, eased);
        vec_add_ab(out, from, &delta);
    }
}
/* localdecomp:end func_L01_00445438 */

/* localdecomp:start func_L01_00445510 */
/* Interpolates three angles from a to b into out, each the short way round, with cosine ease-in
   and ease-out. */
void angles_lerp_cosine_eased(f32 *out, f32 *from, f32 *to, f32 t) {
    f32 eased = (1.0f - fast_cos(t * 3.1415927f)) * 0.5f;
    out[0] = angle_add(from[0], angle_sub(to[0], from[0]) * eased);
    out[1] = angle_add(from[1], angle_sub(to[1], from[1]) * eased);
    out[2] = angle_add(from[2], angle_sub(to[2], from[2]) * eased);
}
/* localdecomp:end func_L01_00445510 */

LINKER_REMNANT("asm/levels", func_L01_004455D0);

/* localdecomp:start func_L01_004455E8 */
/*
 * Turns a moby's yaw towards target: the turn rate gains accel (scaled down within 9 degrees of
 * the target) less damp times itself, is capped at limit unless limit is 0, and never overshoots.
 */
void moby_yaw_turn_towards(struct Moby *moby, f32 *rate, f32 target, f32 accel, f32 damp, f32 limit) {
    extern f32 angle_sub(f32 a, f32 b);
    extern f32 angle_add(f32 a, f32 b);
    f32 error = angle_sub(target, moby->rotation.z);
    f32 push = error / DEG_TO_RAD(9.0f);
    f32 a;
    if (push > 1.0f) push = 1.0f;
    else if (push < -1.0f) push = -1.0f;
    *rate += accel * push - damp * *rate;
    if (limit != 0.0f) {
        if (*rate > limit) *rate = limit;
        else if (*rate < -limit) *rate = -limit;
    }
    a = fabs_asm(error);
    if (*rate > a) *rate = a;
    else if (*rate < -a) *rate = -a;
    moby->rotation.z = angle_add(moby->rotation.z, *rate);
}
/* localdecomp:end func_L01_004455E8 */

LINKER_REMNANT("asm/levels", func_L01_00445720);

/* localdecomp:start func_L01_00445728 */
extern struct CollResult coll_result[];
extern vu0_v4 coll_hit_point_l01[];
/* Moves a sphere (radius, held height above the position) from old towards pos, sliding it along
   walls steeper than max_slope and pushing it out of geometry, and rejecting a move whose ground
   height changes by more than max_step. Corrects pos, copies its x and y into old and returns 1
   if the move went through unhindered, else 0. Flag 1 allows drops; flag 2 skips the push-out
   passes. */
s32 coll_sphere_sweep(void *skip_moby, vu0_v4 *old, vu0_v4 *pos, s32 flags,
                     f32 height, f32 radius, f32 max_step, f32 max_slope) {
    extern f32 ground_height_under(void *);
    extern void vec_set_length(void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    extern void func_0012FE98(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern s32 coll_sphere_push(void *, f32, s32, void *);
    extern f32 vec_distance_xy(void *, void *);
    vu0_v4 delta, probe, start, end, offset, centre;
    f32 ground_z, angle, into_wall, distance;
    s32 i;
    s32 unhindered = 1;
    s32 line_flags;
    line_flags = flags & 2;
    pos->z += height;
    ground_z = ground_height_under(pos);
    pos->z -= height;
    if (max_step < fabs_asm(ground_z - old->z)) {
        if ((((flags ^ 1) & 1) && ground_z < old->z) || old->z < ground_z) {
            *(vu0_q *)pos = *(vu0_q *)old;
            unhindered = 0;
        }
    }
    vec_sub_ba(&delta, pos, old);
    vec_set_length(&probe, &delta, radius * 1.2f);
    *(vu0_q *)&offset = 0;
    offset.z = height;
    vec_add_ab(&start, old, &offset);
    vec_add_ab(&end, &start, &probe);
    if (unhindered && coll_line(&start, &end, line_flags | 0x24, skip_moby, 0)) {
        struct CollResult *hit;
        hit = coll_result;
        if (hit->surface > 0) {
            distance = vec_length_xy(&hit->normal);
            angle = fast_atan2(hit->normal.z, distance);
            if (max_slope <= angle) {
                hit->normal.z = 0;
                func_0012FE98(&hit->normal, &hit->normal);
                into_wall = -delta.x * hit->normal.x - delta.y * hit->normal.y;
                if (0.0f < into_wall) {
                    unhindered = 0;
                    vec_scale(&hit->normal, &hit->normal, into_wall);
                    vec_add_ba(&delta, &delta, &hit->normal);
                }
            }
            vec_add_ab(pos, old, &delta);
        }
    }
    if ((flags & 2) == 0) {
        f32 sphere_offset = height + radius;
        struct CollResult *hit;
        i = 0;
        do {
            centre = *pos;
            centre.z += sphere_offset;
            if (!coll_sphere_push(&centre, radius, 0x24, skip_moby)) break;
            distance = vec_distance_xy(pos, coll_hit_point_l01);
            hit = (struct CollResult *)((u8 *)coll_hit_point_l01 - 0x20);
            angle = fast_atan2(distance, hit->pos.z - pos->z);
            if (hit->moby != 0) goto push;
            if (max_slope < angle) {
            push:
                *(vu0_q *)pos = *(vu0_q *)&hit->corrected;
                unhindered = 0;
                pos->z -= sphere_offset;
            }
            i++;
        } while (i < 6);
    }
    pos->z += height;
    ground_z = ground_height_under(pos);
    pos->z -= height;
    if (max_step < fabs_asm(ground_z - old->z)) {
        if ((((flags ^ 1) & 1) && ground_z < old->z) || old->z < ground_z) {
            *(vu0_q *)pos = *(vu0_q *)old;
            unhindered = 0;
        }
    }
    old->x = pos->x;
    old->y = pos->y;
    return unhindered;
}
/* localdecomp:end func_L01_00445728 */

LINKER_REMNANT("asm/levels", func_L01_00445AA8);

/* localdecomp:start func_L01_00445AD0 */
extern s16 *moby_groups[];
extern u8 *moby_array;
extern struct DamageRecord *moby_damage_record(struct Moby *moby);

/*
 * Counts a moby group's members (lists at 0x21DE20, the last entry's top bit set) whose state is
 * not negative and not state (-1 for any), only those with health left (or no damage record) if
 * alive is set; 0 for group -1 or 0xFF.
 */
s32 moby_group_count(s32 group, s32 state, s32 alive) {
    s16 *list;
    s16 *entry;
    s32 count;

    if (group == -1 || group == 0xFF) return 0;
    list = moby_groups[group];
    count = 0;
    if (list == 0) return 0;
    entry = list;
    do {
        struct Moby *moby = (struct Moby *)(((*(u16 *)entry & 0x7FFF) << 8) + (s32)moby_array);
        if ((s8)moby->state >= 0 && (state == -1 || moby->state != state)) {
            if (alive) {
                struct DamageRecord *health = moby_damage_record(moby);
                if (health == 0 || 0.0f < health->health) count++;
            } else {
                count++;
            }
        }
    } while (*entry++ >= 0);
    return count;
}
/* localdecomp:end func_L01_00445AD0 */

/* localdecomp:start func_L01_00445BE0 */

/* Writes value to byte +0xBC of every moby in the group. */
void alert_group_e81e0(s32 group, s32 value) {
    s16 *members = moby_groups[group];
    s16 *entry;

    if (members != 0) {
        entry = members;
        do {
            struct Moby *moby = (struct Moby *)(((*(u16 *)entry & 0x7FFF) << 8) + (s32)moby_array);
            moby->class_byte = value;
        } while (*entry++ >= 0);
    }
}
/* localdecomp:end func_L01_00445BE0 */

LINKER_REMNANT("asm/levels", func_L01_00445C38);

/* localdecomp:start func_L01_00445C48 */
extern u8 *moby_group_iter_current;
extern s32 moby_group_total;
extern s16 *moby_group_iter_cursor;
extern u16 moby_group_iter_index;
extern s32 GetNextMobyInGroup(u8 **out, u8 *start, s32 a2, s32 a3);

/* Starts an iteration over a moby group: stores the first member that passes the filter in out
   and returns 0, or -1 when there is none. Live members pass by default; include_dead also lets
   those with a negative state through, and exclude_live then leaves only those. */
s32 GetFirstMobyInGroup(u8 **out, s32 group, s32 include_dead, s32 exclude_live) {
    s16 *entry;
    s32 moby_index;
    s32 dead;

    if (group < 0 || moby_group_total < group) {
        *out = 0;
        return -1;
    }
    *out = 0;
    moby_group_iter_current = 0;
    entry = moby_groups[group];
    moby_group_iter_cursor = entry;
    if (entry == 0) {
        return -1;
    }
    moby_index = *(u16 *)entry & 0x7FFF;
    moby_group_iter_index = moby_index;
    moby_group_iter_current = moby_array + (moby_index << 8);
    *out = moby_group_iter_current;
    dead = (s8)moby_group_iter_current[32] < 0;
    if (!include_dead) {
        if (!exclude_live && !dead) goto found;
    } else if (!exclude_live || dead) {
        goto found;
    }
    return GetNextMobyInGroup(out, moby_group_iter_current, include_dead, exclude_live);
found:
    return 0;
}
/* localdecomp:end func_L01_00445C48 */

/* localdecomp:start func_L01_00445D30 */
/* Continues a moby group iteration after the moby start, with the same filter as the
   first-member call; if start is not where the iterator stands, it first finds start again in
   its group's list. Returns 0 with the next member in out, or -1 at the end. */
s32 GetNextMobyInGroup(u8 **out, u8 *start, s32 include_dead, s32 exclude_live) {
    s16 *cursor;
    s32 dead;
    s32 moby_index;
    *out = 0;
    if (start != moby_group_iter_current) {
        if (moby_group_total < start[33]) {
            goto fail;
        }
        moby_group_iter_current = 0;
        moby_group_iter_cursor = moby_groups[start[33]];
        if (moby_group_iter_cursor == 0) {
        fail:
            return -1;
        }
        moby_group_iter_cursor = moby_group_iter_cursor - 1;
        do {
            cursor = moby_group_iter_cursor;
            moby_group_iter_cursor = cursor + 1;
            moby_index = cursor[1] & 0x7FFF;
            moby_group_iter_index = moby_index;
            moby_group_iter_current = moby_array + (moby_index << 8);
            if (cursor[1] < 0) {
                goto fail;
            }
        } while (start != moby_group_iter_current);
    } else if (*moby_group_iter_cursor < 0) {
        goto fail;
    }
    do {
        cursor = moby_group_iter_cursor;
        moby_group_iter_cursor = cursor + 1;
        moby_index = cursor[1] & 0x7FFF;
        moby_group_iter_index = moby_index;
        moby_group_iter_current = moby_array + (moby_index << 8);
        *out = moby_group_iter_current;
        dead = (s8)moby_group_iter_current[32] < 0;
        if (!include_dead) {
            if (exclude_live) {
                continue;
            }
            if (!dead) {
                goto ret0;
            }
        } else if (!exclude_live || dead) {
        ret0:
            return 0;
        }
    } while (*moby_group_iter_cursor >= 0);
    *out = 0;
    return -1;
}
/* localdecomp:end func_L01_00445D30 */

LINKER_REMNANT("asm/levels", func_L01_00445E98);

/* localdecomp:start func_L01_00445EA8 */
/* Takes amount off the counter held in the top byte of the word, stopping at 0, and returns 1
   when it has reached 0. */
s32 decrement_packed_countdown(s32 *packed, s32 amount) {
    s32 word = *packed;
    s32 count = (word >> 24) - amount;
    if (count < 0) {
        count = 0;
    }
    *packed = (word & 0xFFFFFF) | (count << 24);
    return count == 0;
}
/* localdecomp:end func_L01_00445EA8 */

/* localdecomp:start func_L01_00445EE0 */
/* Returns the highest z a jump reaches when it moves up by the vertical speed once a tick and
   loses gravity each time, and stores the number of ticks to the top in ticks_out if given.
   Probably used to predict jump apexes. */
f32 jump_apex_height(f32 *position, f32 *velocity, s32 *ticks_out, f32 gravity) {
    f32 speed_z = velocity[2];
    f32 start_z = position[2];
    s32 ticks = (s32)(speed_z / gravity);
    f32 apex_z = start_z + speed_z * (f32)ticks - (f32)((ticks * ticks + ticks) >> 1) * gravity;
    if (ticks_out != 0) {
        *ticks_out = ticks;
    }
    return apex_z;
}
/* localdecomp:end func_L01_00445EE0 */

/* localdecomp:start func_L01_00445F40 */
extern u8 moby_class_slots_l01[];
extern u8 *moby_class_table[];
extern void moby_anim_keys(struct Moby *);
extern void moby_update_bounds(struct Moby *);
/* Gives a moby another class and that class's model, keyframes, scale and flags. Returns 0 if it
   already has that class, else 1. */
s32 moby_set_class(struct Moby *moby, s32 oclass) {
    struct MobyClass *class_data;
    struct MobyClass *new_class_data;

    if (moby->oclass == oclass) {
        return 0;
    }
    moby->oclass = oclass;
    moby->class_slot = moby_class_slots_l01[(s16)oclass];

    moby->pclass = moby_class_table[moby->class_slot];
    moby_anim_keys(moby);
    class_data = (struct MobyClass *)moby->pclass;
    moby->lod_dist = class_data->lod_dist;
    moby->scale = class_data->scale;
    if (moby->collision != 0) {
        moby->collision = class_data->collision;
    }
    moby->bounds_seq = 255;
    new_class_data = (struct MobyClass *)moby->pclass;
    if (new_class_data != 0) {
        if (new_class_data->glow_color != 0) {
            moby->mode_flags |= 0x10;
            moby->glow_color = new_class_data->glow_color;
        }
        if (moby->pclass->shadow_qw != 0) {
            moby->shadow_range = 24;
            moby->mode_flags |= 0x400;
            *(s32 *)&moby->ground_offset = 0;
            *(s32 *)&moby->shadow_depth = 0;
            moby->shadow_dir = 0;
        }
        if (moby->pclass->metal_count != 0) {
            moby->metal_dist = 24;
        }
    }
    moby_update_bounds(moby);
    return 1;
}
/* localdecomp:end func_L01_00445F40 */

/* localdecomp:start func_L01_00446058 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x6];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[7];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x2C];
    /* 0x40 */ s32 unk_40;
} MobyClassDef;
typedef struct {
    /* 0x00 */ u8 unk_00[0x22];
    /* 0x22 */ u8 moby_class_index;
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ MobyClassDef *unk_24;
    /* 0x28 */ u8 unk_28[0xC];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x2B];
    /* 0x61 */ u8 unk_61;
    /* 0x62 */ u8 unk_62;
    /* 0x63 */ u8 unk_63;
    /* 0x64 */ u8 unk_64[0xB];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[4];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ u8 unk_7E[0x1A];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0xE];
    /* 0xAA */ s16 oclass;
} ClassChangeMoby;
extern void moby_class_copy_anims(s32, s32);
extern void moby_class_bangles(ClassChangeMoby *, u16 *, s32 *);

/* Changes a moby's class and resets everything that follows from the class: model, collision,
   mode flags, joint layers and bounds. Returns 0 if it already has that class, else 1. */
s32 moby_class_change(struct Moby *moby, s32 oclass, s32 mode) {
    struct { u16 h; u16 pad; s32 w; } tmp;
    if (moby->oclass == oclass) {
        return 0;
    }
    moby->oclass = oclass;
    moby->class_slot = moby_class_slots_l01[(s16)oclass];
    moby->pclass = ((MobyClassDef * *)&moby_class_table)[moby->class_slot];
    moby->bounds_seq = 0xFF;
    moby_class_copy_anims(oclass, mode);
    ((void (*)(ClassChangeMoby *))moby_anim_keys)(moby);
    moby->lod_dist = moby->pclass->lod_dist;
    if (moby->collision != 0) {
        moby->collision = moby->pclass->collision;
    }
    if (moby->pclass != 0) {
        if (moby->pclass->glow_color != 0) {
            moby->mode_flags |= 0x10;
            moby->glow_color = moby->pclass->glow_color;
        } else {
            moby->glow_color = 0;
            moby->mode_flags &= ~0x10;
        }
        if (moby->pclass->shadow_qw != 0) {
            moby->shadow_range = 0x18;
            moby->mode_flags |= 0x400;
        } else {
            moby->shadow_range = 0;
            moby->mode_flags &= ~0x400;
            *(s32 *)&moby->shadow_depth = 0;
        }
        if (moby->pclass->metal_count != 0) {
            moby->metal_dist = 0x18;
        } else {
            moby->metal_dist = 0;
        }
        if (moby->bangles != 0) {
            moby_class_bangles(moby, &tmp.h, &tmp.w);
            moby->bangles = tmp.h;
        }
    }
    ((void (*)(ClassChangeMoby *))moby_update_bounds)(moby);
    return 1;
}
/* localdecomp:end func_L01_00446058 */

LINKER_REMNANT("asm/levels", func_L01_004461B0);

/* localdecomp:start func_L01_004461B8 */
/* Solves a x^2 + b x + c = 0. A zero discriminant gives one root in root1 and returns 1;
   otherwise both roots are stored, the larger first, and it returns 2 if the discriminant is
   positive or 0 if negative (the roots then come from the absolute value). */
s32 quadratic_solve(f32 *root1, f32 *root2, f32 a, f32 b, f32 c) {
    f32 discriminant = b * b - a * 4.0f * c;
    f32 root_of_discriminant;
    f32 x1;
    f32 x2;
    f32 t;
    if (discriminant == 0.0f) {
        *root1 = -b / (a + a);
        return 1;
    }
    root_of_discriminant = sqrt_asm(fabs_asm(discriminant));
    x1 = (-b + root_of_discriminant) / (a + a);
    x2 = (-b - root_of_discriminant) / (a + a);
    *root1 = x1;
    *root2 = x2;
    t = *root1;
    if (t < x2) {
        *root2 = t;
        *root1 = x2;
    }
    return discriminant > 0.0f ? 2 : 0;
}
/* localdecomp:end func_L01_004461B8 */
