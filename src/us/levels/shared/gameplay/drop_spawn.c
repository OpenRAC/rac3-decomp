#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_L01_003F5830 */
extern void moby_class_bangles(struct Moby *, s32 *, s32 *);
extern s32 moby_has_bangle_points(struct Moby *, s32);
extern struct Moby *moby_spawn_us(s32, s32);
extern u8 *moby_reaction_vars(struct Moby *);
extern void moby_follow_parent(struct Moby *, struct Moby *);
extern void moby_set_colour_packed(struct Moby *, s32);
extern void mat3_from_euler_vu0_us(u8 *, u8 *);
extern void refresh_moby_spatial_bounds_from_basis_us(struct Moby *);
extern f32 fast_sin_us(f32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern void moby_anim_keys_us(struct Moby *);
extern void moby_anim_advance_us(struct Moby *);
extern u8 bangle_debris_update_us[];
extern void debris_init_us(struct Moby *m, s32 mode, s32 index, vu0_q *a, vu0_q *b, f32 f, s32 byte, s32 half);


/* Spawns a debris moby broken off parent: takes its lights and color, places it at pos and rot,
   gives it a random spin (spin_degrees per second) and sets its flight variables. For kinds 1 and
   2 returns 0 when the parent's class lacks that bangle (class 0xCDB excepted). Returns the new
   moby, or 0. */
struct Moby *debris_moby_spawn_us(struct Moby *parent, s32 kind, s32 id, s32 count, vu0_q *pos, vu0_q *rot, vu0_q *vel, u8 fl, f32 sa, f32 sb, s32 life, s32 z, s32 x80) {
    vu0_v4 q;
    s32 res[2];
    struct Moby *obj;
    u8 *a;
    s32 flagsw;

    if (id != 0xCDB && (u32)(kind - 1) < 2) {
        moby_class_bangles(parent, &res[0], &res[1]);
        if (((res[0] >> count) ^ 1) & 1) {
            return 0;
        }
        if (kind == 2 && moby_has_bangle_points(parent, count) == 0) {
            return 0;
        }
    }
    obj = moby_spawn_us(id, x80);
    flagsw = 0;
    a = moby_reaction_vars(parent);
    if (a != 0) {
        {
            s32 hi = 0x80000000;
            s32 t = (a[5] << 8) | hi;
            flagsw = ((a[6] << 16) | t) | a[4];
        }
    }
    if (obj != 0) {
        moby_follow_parent(obj, parent);
        if (flagsw != 0) {
            moby_set_colour_packed(obj, flagsw);
        }
        *(vu0_q *)&obj->position = *pos;
        *(vu0_q *)&obj->rotation = *rot;
        mat3_from_euler_vu0_us(obj->matrix, &obj->rotation);
        if (parent != 0) {
            obj->scale = obj->pclass->scale * (parent->scale / parent->pclass->scale);
        }
        refresh_moby_spatial_bounds_from_basis_us(obj);
        {
            u32 h = obj->mode_flags & 0xABDB;
            obj->mode_flags = h | 0x140;
            if (parent != 0) {
                if (parent->mode_flags & 0x800) {
                    obj->mode_flags = h | 0x940;
                }
                if (parent->armor_tint & 0x80) {
                    u8 b = (obj->armor_tint | 0x80) & 0x8F;
                    obj->armor_tint = b;
                    obj->armor_tint = b | (parent->armor_tint & 0x70);
                }
            }
        }
        obj->collision = 0;
        ((DebrisMobySpawnVars *)obj->pvar)->parent = parent;
        sa = fast_sin_us(sa * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME * 0.5f);
        vec_random_direction_length(&q.x, sa, sa);
        sa = sa * sa;
        q.w = sqrt_asm(1.0f - sa);
        if (kind == 1) {
            if (parent != 0) {
                obj->prev_seq = parent->cur_seq;
                obj->cur_seq = parent->cur_seq;
            }
            moby_anim_keys_us(obj);
            *(s32 *)&obj->anim_speed = 0;
            *(s32 *)&obj->anim_time = 0;
            moby_anim_advance_us(obj);
        }
        debris_init_us(obj, kind, count, vel, (vu0_q *)&q, sb, fl, life);
        if (obj->bangles & 0x8000) {
            if (obj->mode_flags & 0x10) {
                obj->mode_flags &= 0xFFEF;
            }
        }
        obj->update = bangle_debris_update_us;
        obj->mode_flags &= 0xFFFD;
    }
    return obj;
}
/* localdecomp:end func_L01_003F5830 */
