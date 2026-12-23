#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_003F79D8 */
extern void moby_class_bangles(u8 *, s32 *, s32 *);
extern s32 moby_has_bangle_points(u8 *, s32);
extern u8 *moby_spawn(s32, s32);
extern u8 *moby_reaction_vars(u8 *);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_set_colour_packed(u8 *, s32);
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void refresh_moby_spatial_bounds_from_basis(u8 *);
extern f32 fast_sin(f32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern void moby_anim_keys(u8 *);
extern void moby_anim_advance(u8 *);
extern u8 bangle_debris_update[];
extern void debris_init(u8 *m, s32 mode, s32 index, vu0_q *a, vu0_q *b, f32 f, s32 byte, s32 half);

/* Spawns a debris moby broken off parent: takes its lights and color, places it at pos and rot,
   gives it a random spin (spin_degrees per second) and sets its flight variables. For kinds 1
   and 2 returns 0 when the parent's class lacks that bangle (class 0xCDB excepted). Returns the
   new moby, or 0. */
u8 *func_L01_003F79D8(u8 *parent, s32 kind, s32 class_id, s32 bangle, vu0_q *pos, vu0_q *rot, vu0_q *vel, u8 sound, f32 spin_degrees, f32 gravity, s32 life, s32 z, s32 pvar_size) {
    vu0_v4 spin;
    s32 bangle_info[2];
    u8 *moby;
    u8 *colour_bytes;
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
            s32 t = (colour_bytes[5] << 8) | hi;
            colour = ((colour_bytes[6] << 16) | t) | colour_bytes[4];
        }
    }
    if (moby != 0) {
        moby_follow_parent(moby, parent);
        if (colour != 0) {
            moby_set_colour_packed(moby, colour);
        }
        *(vu0_q *)(moby + 0x10) = *pos;
        *(vu0_q *)(moby + 0xF0) = *rot;
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        if (parent != 0) {
            *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * (*(f32 *)(parent + 0x2C) / *(f32 *)(*(u8 **)(parent + 0x24) + 0x24));
        }
        refresh_moby_spatial_bounds_from_basis(moby);
        {
            u32 h = *(u16 *)(moby + 0x34) & 0xABDB;
            *(u16 *)(moby + 0x34) = h | 0x140;
            if (parent != 0) {
                if (*(u16 *)(parent + 0x34) & 0x800) {
                    *(u16 *)(moby + 0x34) = h | 0x940;
                }
                if (parent[0x7E] & 0x80) {
                    u8 b = (moby[0x7E] | 0x80) & 0x8F;
                    moby[0x7E] = b;
                    moby[0x7E] = b | (parent[0x7E] & 0x70);
                }
            }
        }
        *(s32 *)(moby + 0x98) = 0;
        *(u8 **)(*(u8 **)(moby + 0x68) + 0x54) = parent;
        spin_degrees = fast_sin(spin_degrees * 0.017453292f * 0.020000001f * 0.5f);
        vec_random_direction_length(&spin.x, spin_degrees, spin_degrees);
        spin_degrees = spin_degrees * spin_degrees;
        spin.w = sqrt_asm(1.0f - spin_degrees);
        if (kind == 1) {
            if (parent != 0) {
                moby[0x42] = parent[0x43];
                moby[0x43] = parent[0x43];
            }
            moby_anim_keys(moby);
            *(s32 *)(moby + 0x48) = 0;
            *(s32 *)(moby + 0x44) = 0;
            moby_anim_advance(moby);
        }
        debris_init(moby, kind, bangle, vel, (vu0_q *)&spin, gravity, sound, life);
        if (*(u16 *)(moby + 0x7C) & 0x8000) {
            if (*(u16 *)(moby + 0x34) & 0x10) {
                *(u16 *)(moby + 0x34) &= 0xFFEF;
            }
        }
        *(u8 **)(moby + 0x64) = bangle_debris_update;
        *(u16 *)(moby + 0x34) &= 0xFFFD;
    }
    return moby;
}
/* localdecomp:end func_L01_003F79D8 */
