#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_00426140 */
#include "vu0.h"


extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_angle_us(void);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern void shiny_drop_piece_update(void);
extern struct Moby *debris_moby_spawn_us(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);

/* Throws count glint debris pieces (class 0x1C32) from random points within radius of origin,
   each with a random velocity added to the base velocity, random rotation unless one is given,
   random size in [low, high] and the given color. */
void glint_pieces_spawn_us(void *owner, void *origin, f32 radius, s32 count, s32 mode, void *vorigin,
                       f32 speed, f32 low, f32 high, s32 color, vu0_v4 *fixed, s32 extra) {
    vu0_v4 velocity, position, rotation, rnd;
    struct Moby *effect;
    struct ClassL02_00426140Vars *payload;
    s32 variant;
    s32 r, g, b, t;
    u32 packed;
    s32 i;
    f32 life;

    for (i = 0; i < count; i++) {
        vec_random_direction_length(&velocity, 0.0f, speed * 0.016666668f);
        vec_add_ab(&velocity, &velocity, vorigin);
        vec_random_direction_length(&position, 0.0f, radius);
        vec_add_ba(&position, &position, origin);
        *(vu0_q *)&rnd = 0;
        rnd.x = rand_angle_us();
        rnd.z = rand_angle_us();
        rotation = rnd;
        if (fixed != 0)
            rotation = *fixed;
        variant = rand_below_us(4);
        life = rand_range_us(10.0f, 20.0f);
        effect = debris_moby_spawn_us(owner, mode ? 2 : 1,0x1C32, variant, &position, &rotation, &velocity, 0xFF, life,
                                   rand_range_us(10.0f, 20.0f), extra, 0, 0x80);
        if (effect != 0) {
            effect->update = shiny_drop_piece_update;
            r = color & 0xFF;
            t = (u32)color >> 24;
            effect->scale = effect->pclass->scale * rand_range_us(low, high);
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            payload = effect->pvar;
            moby_set_colour(effect, r, g, b);
            effect->opacity = t;
            if (r != g || r != b)
                t = 1;
            else
                t = 0;
            packed = t << 24;
            packed |= b << 16;
            packed |= g << 8;
            packed |= r;
            payload->packed = packed;
        }
    }
}
/* localdecomp:end func_L02_00426140 */
