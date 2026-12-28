#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `lobber_enemy_draw_marker` in
 * src/levels/03_starship_phoenix/enemies/lobber_enemy_approach.c. Constants changed from PAL to
 * NTSC-U: 0.072 -> 0.06.
 */
/* localdecomp:start func_L03_0039FE18 */
typedef struct {
    /* 0x000 */ char pad[0x2F0];
    /* 0x2F0 */ vu0_v4 pos;
    /* 0x300 */ char pad2[0x304 - 0x300];
    /* 0x304 */ float t;
} LobberMarkerVars;
extern int world_up_axis_phoenix_us;
__asm__(".extern D_L03_001D9C20, 16");
int colour_lerp_us(float, int, int);
void landing_marker_draw_us(void *, void *, void *, int, float);

/* Draws a pulsing landing marker (landing_marker_draw) at the saved position raised 0.15, advancing
 * a 0..2 phase each frame and blending the marker colour back and forth. */
void lobber_enemy_draw_marker_us(struct Moby *moby) {
    LobberMarkerVars *s;
    vu0_v4 v;
    int c[2];
    float t, f, g;

    RETURN_IF_REMOVED(moby);
    s = moby->pvar;
    v = s->pos;
    v.z += 0.15f;
    t = s->t + 0.0599999987f;
    s->t = t;
    if (2.0f < t) {
        s->t = t - 2.0f;
    }
    c[0] = 0x80802020;
    f = s->t;
    c[1] = colour_lerp_us((f < 1.0f) == 0 ? 2.0f - f : f, 0x80A0A0A0, 0x80202080);
    landing_marker_draw_us(&v, &world_up_axis_phoenix_us, c, 1, 1.0f);
}
/* localdecomp:end func_L03_0039FE18 */
