#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"


LINKER_REMNANT("asm/levels", func_L02_00429828);

/* localdecomp:start func_L02_00429840 */
#include "vu0.h"


extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_angle(void);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern void shiny_drop_piece_update(void);
extern struct Moby *debris_moby_spawn(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);

/* Throws count glint debris pieces (class 0x1C32) from random points within radius of origin,
   each with a random velocity added to the base velocity, random rotation unless one is given,
   random size in [low, high] and the given color. */
void glint_pieces_spawn(void *owner, void *origin, f32 radius, s32 count, s32 kind, void *base_velocity,
                       f32 speed, f32 low, f32 high, s32 color, vu0_v4 *fixed_rotation, s32 extra) {
    vu0_v4 velocity, position, rotation, random_rotation;
    struct Moby *piece;
    struct GlintPiecesVars *piece_vars;
    s32 variant;
    s32 r, g, b, t;
    u32 packed;
    s32 i;
    f32 life;

    for (i = 0; i < count; i++) {
        vec_random_direction_length(&velocity, 0.0f, speed * 0.020000001f);
        vec_add_ab(&velocity, &velocity, base_velocity);
        vec_random_direction_length(&position, 0.0f, radius);
        vec_add_ba(&position, &position, origin);
        *(vu0_q *)&random_rotation = 0;
        random_rotation.x = rand_angle();
        random_rotation.z = rand_angle();
        rotation = random_rotation;
        if (fixed_rotation != 0)
            rotation = *fixed_rotation;
        variant = rand_below(4);
        life = rand_range(10.0f, 20.0f);
        piece = debris_moby_spawn(owner, kind ? 2 : 1,0x1C32, variant, &position, &rotation, &velocity, 0xFF, life,
                                   rand_range(10.0f, 20.0f), extra, 0, 0x80);
        if (piece != 0) {
            piece->update = shiny_drop_piece_update;
            r = color & 0xFF;
            t = (u32)color >> 24;
            piece->scale = piece->pclass->scale * rand_range(low, high);
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            piece_vars = piece->pvar;
            moby_set_colour(piece, r, g, b);
            piece->opacity = t;
            if (r != g || r != b)
                t = 1;
            else
                t = 0;
            packed = t << 24;
            packed |= b << 16;
            packed |= g << 8;
            packed |= r;
            piece_vars->packed = packed;
        }
    }
}
/* localdecomp:end func_L02_00429840 */
