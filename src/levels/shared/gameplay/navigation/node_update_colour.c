#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L40_0041DC00 */


extern f32 node_colour_flicker;
extern struct Moby *moby_array;
extern u8 team_colour_red_table[];
extern u8 team_colour_second_rgb[];
extern f32 rand_range_mp(f32, f32);
extern s32 colour_lerp(s32, s32, f32);

/*
 * Colours a node and the mobys linked to it from its owner value. The source moby's first float (0
 * to 1) is the capture state: below 0.5 the first team colour (`team_colour_red_table`), above it
 * the second (`team_colour_second_rgb`), 0.5 neutral white. The target colour flickers while the
 * node is changing hands, and the moby's colour fades to it by 0.084 per frame. The result is
 * copied to the 8 linked mobys.
 * @param moby the node moby.
 * @param reset 1 to set the colour at once.
 */
void node_update_colour(struct Moby *moby, s32 reset) {
    NodeColourVars *pvar = moby->pvar;
    u8 *lo = team_colour_red_table;
    u8 *hi = team_colour_second_rgb;
    u8 *team_rgb;
    f32 capture = 0.5f;
    s32 col;
    s32 i;
    struct Moby *mobys;
    f32 flicker;

    team_rgb = lo;
    if (pvar->active < 0) {
        return;
    }
    if (pvar->src >= 0) {
        struct Moby *src = &moby_array[pvar->src];
        capture = *(f32 *)src->pvar;
        if (0.5f < capture) {
            capture += 0.0001f;
        }
        if (1.0f < capture) {
            capture = 1.0f;
        }
        if (capture < 0.0f) {
            capture = 0.0f;
        }
    }
    col = 0x80FFFFFF;
    if (capture < 0.5f) {
        team_rgb = lo;
        col = (0x80 << 24) | (lo[2] << 16) | (lo[1] << 8) | lo[0];
    } else if (0.5f < capture) {
        team_rgb = hi;
        col = (0x80 << 24) | (hi[2] << 16) | (hi[1] << 8) | hi[0];
    }
    if (reset) {
        pvar->target = col;
        moby->glow_color = col;
    }
    if (pvar->target == moby->glow_color && (capture == 0.0f || capture == 0.5f || capture == 1.0f)) {
        pvar->target = col;
        if (col == moby->glow_color) {
            if (capture != 0.5f) {
                pvar->target = (0x80 << 24) | ((team_rgb[2] >> 2) << 16) | ((team_rgb[1] >> 2) << 8) | (team_rgb[0] >> 2);
            } else {
                pvar->target = 0x803F3F3F;
            }
        }
    } else if (capture < 0.5f && 0.0f < capture) {
        flicker = capture + 0.5f + rand_range_mp(-node_colour_flicker, node_colour_flicker);
        if (1.0f < flicker) {
            flicker = 1.0f;
        }
        if (flicker < 0.5f) {
            flicker = 0.5f;
        }
        pvar->target = colour_lerp((0x80 << 24) | (lo[2] << 16) | (lo[1] << 8) | lo[0], 0x80FFFFFF, flicker);
    } else if (0.5f < capture) {
        if (capture < 1.0f) {
            flicker = (1.0f - capture) + 0.5f + rand_range_mp(-node_colour_flicker, node_colour_flicker);
            if (1.0f < flicker) {
                flicker = 1.0f;
            }
            if (flicker < 0.5f) {
                flicker = 0.5f;
            }
            pvar->target = colour_lerp((0x80 << 24) | (hi[2] << 16) | (hi[1] << 8) | hi[0], 0x80FFFFFF, flicker);
        }
    }
    col = colour_lerp(moby->glow_color, pvar->target, 0.0840000063f);
    if (col == moby->glow_color) {
        col = pvar->target;
    }
    moby->glow_color = col;
    mobys = moby_array;
    for (i = 0; i < 8; i++) {
        if (pvar->links[i] >= 0) {
            mobys[pvar->links[i]].glow_color = col;
        }
    }
}
/* localdecomp:end func_L40_0041DC00 */
