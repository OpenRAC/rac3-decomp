#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_003F79D8 */
extern void moby_class_bangles(struct Moby *, s32 *, s32 *);
extern s32 moby_has_bangle_points(struct Moby *, s32);
extern struct Moby *moby_spawn(s32, s32);
extern struct HitReaction *moby_reaction_vars(struct Moby *);
extern void moby_follow_parent(struct Moby *, struct Moby *);
extern void moby_set_colour_packed(struct Moby *, s32);
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void refresh_moby_spatial_bounds_from_basis(struct Moby *);
extern f32 fast_sin(f32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern void moby_anim_keys(struct Moby *);
extern void moby_anim_advance(struct Moby *);
extern u8 bangle_debris_update[];
extern void debris_init(struct Moby *m, s32 mode, s32 index, vu0_q *a, vu0_q *b, f32 f, s32 byte, s32 half);


/* Spawns a debris moby broken off parent: takes its lights and color, places it at pos and rot,
   gives it a random spin (spin_degrees per second) and sets its flight variables. For kinds 1
   and 2 returns 0 when the parent's class lacks that bangle (class 0xCDB excepted). Returns the
   new moby, or 0. */
struct Moby *debris_moby_spawn(struct Moby *parent, s32 kind, s32 class_id, s32 bangle, vu0_q *pos, vu0_q *rot, vu0_q *vel, u8 sound, f32 spin_degrees, f32 gravity, s32 life, s32 z, s32 pvar_size) {
    vu0_v4 spin;
    s32 bangle_info[2];
    struct Moby *moby;
    struct HitReaction *colour_bytes;
    s32 colour;

    if (class_id != 0xCDB && (u32)(kind - 1) < 2) {
        moby_class_bangles(parent, &bangle_info[0], &bangle_info[1]);
        if (((bangle_info[0] >> bangle) ^ 1) & 1) {
            return 0;
        }
        if (kind == 2 && moby_has_bangle_points(parent, bangle) == 0) {
            return 0;
        }
    }
    moby = moby_spawn(class_id, pvar_size);
    colour = 0;
    colour_bytes = moby_reaction_vars(parent);
    if (colour_bytes != 0) {
        {
            s32 hi = 0x80000000;
            s32 t = (colour_bytes->pulse.from[1] << 8) | hi;
            colour = ((colour_bytes->pulse.from[2] << 16) | t) | colour_bytes->pulse.from[0];
        }
    }
    if (moby != 0) {
        moby_follow_parent(moby, parent);
        if (colour != 0) {
            moby_set_colour_packed(moby, colour);
        }
        *(vu0_q *)&moby->position = *pos;
        *(vu0_q *)&moby->rotation = *rot;
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        if (parent != 0) {
            moby->scale = moby->pclass->scale * (parent->scale / parent->pclass->scale);
        }
        refresh_moby_spatial_bounds_from_basis(moby);
        {
            u32 h = moby->mode_flags & 0xABDB;
            moby->mode_flags = h | 0x140;
            if (parent != 0) {
                if (parent->mode_flags & 0x800) {
                    moby->mode_flags = h | 0x940;
                }
                if (parent->armor_tint & 0x80) {
                    u8 b = (moby->armor_tint | 0x80) & 0x8F;
                    moby->armor_tint = b;
                    moby->armor_tint = b | (parent->armor_tint & 0x70);
                }
            }
        }
        moby->collision = 0;
        ((DebrisMobySpawnVars *)moby->pvar)->parent = parent;
        spin_degrees = fast_sin(spin_degrees * 0.017453292f * 0.020000001f * 0.5f);
        vec_random_direction_length(&spin.x, spin_degrees, spin_degrees);
        spin_degrees = spin_degrees * spin_degrees;
        spin.w = sqrt_asm(1.0f - spin_degrees);
        if (kind == 1) {
            if (parent != 0) {
                moby->prev_seq = parent->cur_seq;
                moby->cur_seq = parent->cur_seq;
            }
            moby_anim_keys(moby);
            *(s32 *)&moby->anim_speed = 0;
            *(s32 *)&moby->anim_time = 0;
            moby_anim_advance(moby);
        }
        debris_init(moby, kind, bangle, vel, (vu0_q *)&spin, gravity, sound, life);
        if (moby->bangles & 0x8000) {
            if (moby->mode_flags & 0x10) {
                moby->mode_flags &= 0xFFEF;
            }
        }
        moby->update = bangle_debris_update;
        moby->mode_flags &= 0xFFFD;
    }
    return moby;
}
/* localdecomp:end func_L01_003F79D8 */
