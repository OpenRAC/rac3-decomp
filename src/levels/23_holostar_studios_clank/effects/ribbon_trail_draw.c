#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "vu0.h"

__asm__(".extern D_L23_001DE274, 4");
extern s32 blade_enemy_trail_points;
typedef struct {
    vu0_v4 v[4];
    s32 unk_40;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    f32 unk_5C;
    f32 unk_60;
    s32 unk_64;
    f32 unk_68;
    f32 unk_6C;
    long unk_70;
    long tex0;
    long unk_80;
    long unk_88;
} RibbonTrailQuad;

extern long fx_tex0(s32);
extern void fx_quad_draw(void *, void *, s32);

/* localdecomp:start func_L23_003B0708 */
/* Draws a ribbon trail as count - 1 quads between two ring buffers of edge points, starting at
   entry idx and going backwards, with each edge's alpha fading linearly to 0. a8 is the effect
   texture; a4 is not used. */
void ribbon_trail_draw(void *first_edge, void *second_edge, s32 point_count, s32 head, s32 unused, s32 rgb, s32 first_alpha, s32 second_alpha, s32 texture) {
    RibbonTrailQuad quad;
    s32 i;
    s32 last;
    s32 x;
    s32 y;
    s32 rgb_mask = 0xFFFFFF;

    last = point_count - 1;
    i = 1;
    quad.tex0 = fx_tex0(texture);
    quad.unk_50 = 0;
    quad.unk_54 = 0;
    quad.unk_58 = 0;
    quad.unk_5C = 1.0f;
    quad.unk_60 = 1.0f;
    quad.unk_64 = 0;
    quad.unk_68 = 1.0f;
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_70 = 4;
    quad.unk_88 = 0x8000000048L;
    quad.unk_6C = 1.0f;
    rgb &= rgb_mask;
    x = rgb | (second_alpha << 24);
    y = rgb | (first_alpha << 24);
    quad.unk_48 = x;
    quad.unk_4C = y;
    quad.v[2] = ((vu0_v4 *)second_edge)[head];
    quad.v[3] = ((vu0_v4 *)first_edge)[head];
    if (i <= last) {
        head--;
        do {
            if (head < 0) {
                head = blade_enemy_trail_points - 1;
            }
            y = first_alpha * (last - i) / last;
            x = second_alpha * (last - i) / last;
            if (i & 1) {
                quad.unk_40 = rgb | (x << 24);
                quad.unk_44 = rgb | (y << 24);
                quad.v[0] = ((vu0_v4 *)second_edge)[head];
                quad.v[1] = ((vu0_v4 *)first_edge)[head];
            } else {
                quad.unk_48 = rgb | (x << 24);
                quad.unk_4C = rgb | (y << 24);
                quad.v[2] = ((vu0_v4 *)second_edge)[head];
                quad.v[3] = ((vu0_v4 *)first_edge)[head];
            }
            fx_quad_draw(&quad, 0, 1);
            head--;
            i++;
        } while (i <= last);
    }
}
/* localdecomp:end func_L23_003B0708 */
