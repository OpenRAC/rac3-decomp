#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* NTSC-U version of `node_update_colour`. Constants changed from PAL to NTSC-U: 0.084 -> 0.07. */
/* localdecomp:start func_L40_0041D398 */


extern f32 node_colour_flicker_us;
extern struct Moby *moby_array_base_us;
extern u8 team_colour_red_table_us[];
extern u8 team_colour_second_rgb_us[];
extern f32 rand_range_mp_us(f32, f32);
extern s32 colour_lerp_us(s32, s32, f32);

/* Chooses a colour (low, high, or white) for a linked moby from a 0..1 value read from its source
 * moby and sets the moby's colour and target colour, with a fade toward the target using
 * colour_lerp. */
void node_update_colour_us(struct Moby *moby, s32 reset) {
    NodeColourVars *vars = moby->pvar;
    u8 *lo = team_colour_red_table_us;
    u8 *hi = team_colour_second_rgb_us;
    u8 *c;
    f32 t = 0.5f;
    s32 col;
    s32 i;
    struct Moby *mobys;
    f32 u;

    c = lo;
    if (vars->active < 0) {
        return;
    }
    if (vars->src >= 0) {
        struct Moby *src = &moby_array_base_us[vars->src];
        t = *(f32 *)src->pvar;
        if (0.5f < t) {
            t += 0.0001f;
        }
        if (1.0f < t) {
            t = 1.0f;
        }
        if (t < 0.0f) {
            t = 0.0f;
        }
    }
    col = 0x80FFFFFF;
    if (t < 0.5f) {
        c = lo;
        col = (0x80 << 24) | (lo[2] << 16) | (lo[1] << 8) | lo[0];
    } else if (0.5f < t) {
        c = hi;
        col = (0x80 << 24) | (hi[2] << 16) | (hi[1] << 8) | hi[0];
    }
    if (reset) {
        vars->target = col;
        moby->glow_color = col;
    }
    if (vars->target == moby->glow_color && (t == 0.0f || t == 0.5f || t == 1.0f)) {
        vars->target = col;
        if (col == moby->glow_color) {
            if (t != 0.5f) {
                vars->target = (0x80 << 24) | ((c[2] >> 2) << 16) | ((c[1] >> 2) << 8) | (c[0] >> 2);
            } else {
                vars->target = 0x803F3F3F;
            }
        }
    } else if (t < 0.5f && 0.0f < t) {
        u = t + 0.5f + rand_range_mp_us(-node_colour_flicker_us, node_colour_flicker_us);
        if (1.0f < u) {
            u = 1.0f;
        }
        if (u < 0.5f) {
            u = 0.5f;
        }
        vars->target = colour_lerp_us((0x80 << 24) | (lo[2] << 16) | (lo[1] << 8) | lo[0], 0x80FFFFFF, u);
    } else if (0.5f < t) {
        if (t < 1.0f) {
            u = (1.0f - t) + 0.5f + rand_range_mp_us(-node_colour_flicker_us, node_colour_flicker_us);
            if (1.0f < u) {
                u = 1.0f;
            }
            if (u < 0.5f) {
                u = 0.5f;
            }
            vars->target = colour_lerp_us((0x80 << 24) | (hi[2] << 16) | (hi[1] << 8) | hi[0], 0x80FFFFFF, u);
        }
    }
    col = colour_lerp_us(moby->glow_color, vars->target, 0.0700000003f);
    if (col == moby->glow_color) {
        col = vars->target;
    }
    moby->glow_color = col;
    mobys = moby_array_base_us;
    for (i = 0; i < 8; i++) {
        if (vars->links[i] >= 0) {
            mobys[vars->links[i]].glow_color = col;
        }
    }
}
/* localdecomp:end func_L40_0041D398 */
