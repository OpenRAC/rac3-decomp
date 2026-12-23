#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;

__asm__(".extern D_L23_001DE274, 4");
extern s32 blade_enemy_trail_points;
typedef struct {
    V4 v[4];
    s32 c40;
    s32 c44;
    s32 c48;
    s32 c4C;
    s32 x50;
    s32 x54;
    s32 x58;
    f32 x5C;
    f32 x60;
    s32 x64;
    f32 x68;
    f32 x6C;
    long x70;
    long x78;
    long x80;
    long x88;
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
    quad.x78 = fx_tex0(texture);
    quad.x50 = 0;
    quad.x54 = 0;
    quad.x58 = 0;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x64 = 0;
    quad.x68 = 1.0f;
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 4;
    quad.x88 = 0x8000000048L;
    quad.x6C = 1.0f;
    rgb &= rgb_mask;
    x = rgb | (second_alpha << 24);
    y = rgb | (first_alpha << 24);
    quad.c48 = x;
    quad.c4C = y;
    quad.v[2] = ((V4 *)second_edge)[head];
    quad.v[3] = ((V4 *)first_edge)[head];
    if (i <= last) {
        head--;
        do {
            if (head < 0) {
                head = blade_enemy_trail_points - 1;
            }
            y = first_alpha * (last - i) / last;
            x = second_alpha * (last - i) / last;
            if (i & 1) {
                quad.c40 = rgb | (x << 24);
                quad.c44 = rgb | (y << 24);
                quad.v[0] = ((V4 *)second_edge)[head];
                quad.v[1] = ((V4 *)first_edge)[head];
            } else {
                quad.c48 = rgb | (x << 24);
                quad.c4C = rgb | (y << 24);
                quad.v[2] = ((V4 *)second_edge)[head];
                quad.v[3] = ((V4 *)first_edge)[head];
            }
            fx_quad_draw(&quad, 0, 1);
            head--;
            i++;
        } while (i <= last);
    }
}
/* localdecomp:end func_L23_003B0708 */
