#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct SquadOffsetVars {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} SquadOffsetVars;

/* localdecomp:start func_L39_0055A880 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0055A880;
__asm__(".extern D_L39_0024B3B0, 4");

typedef struct {
    s16 key_rows[4];
    s32 key_colours[4][4];
    f32 rate;
    V_0055A880 *verts;
    s16 (*quads)[4][2];
    f32 *uvs;
    s16 count;
    s16 pad5A;
    f32 scroll;
} WrenchTrailSequence;

typedef int Q_0055A880 __attribute__((mode(TI)));

typedef struct {
    V_0055A880 m[4];
    s32 c[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} WrenchTrailQuad;

extern WrenchTrailSequence wrench_trail_sequences_mp[];
extern s32 frame_count_mp;
extern s32 wrench_trail_last_frame;
extern f32 wrench_trail_uv_scale __attribute__((section(".sdata")));
extern u8 *guber_find(s32);
extern unsigned long texture_tex0_get(s32);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draws the glowing swing trail of the multiplayer wrench (class 0x18AB) as textured quads from
   the table for the current swing sequence (hero animation 0x17 to 0x19 or 0x27). The trail age
   at pvars +0x70 advances with the frame count and the effect stops when it runs out or the
   swing is interrupted. */
void wrench_swing_trail_draw_mp(u8 *wrench)
{
    WrenchTrailQuad s;
    u8 *vars;
    u8 *ratchet;
    WrenchTrailSequence *trail;
    s32 swing_anim;
    s32 idx = 0;
    s32 n;
    s32 shift;
    s32 key_row_0, key_row_1, key_row_2, key_row_3;
    s32 rgb;
    f32 alpha_scale;
    f32 scale;
    f32 age;
    s32 now;
    s32 frames;
    s32 i = 0;
    s32 j = 0;

    if (wrench == 0) return;
    if (*(s16 *)(wrench + 0xAA) != 0x18AB) return;
    if (wrench[0x20] == 0xFE) return;
    if (wrench[0x20] == 0xFD) return;
    vars = *(u8 **)(wrench + 0x68);
    if (vars == 0) return;
    if (*(f32 *)(vars + 0x70) == 0.0f) return;
    ratchet = guber_find(*(s32 *)(wrench + 0x90));
    if (ratchet == 0) return;
    if (*(f32 *)(vars + 0x70) == 1.0f) {
        long a = (*(u8 **)(ratchet + 0x2524))[0x42];
        if (a != (*(u8 **)(ratchet + 0x2524))[0x43] || a == 0xFF) {
            *(f32 *)(vars + 0x70) = 0.0f;
            return;
        }
    }
    swing_anim = (*(u8 **)(ratchet + 0x2524))[0x42];
    n = 0x14;
    shift = 1;
    rgb = 0x808080;
    scale = 1.0f;
    alpha_scale = 1.0f;
    if ((u32)(swing_anim - 0x17) >= 3 && swing_anim != 0x27) {
        swing_anim = *(s16 *)(vars + 0x78);
    } else {
        swing_anim = (*(u8 **)(ratchet + 0x2524))[0x42];
    }
    if (swing_anim == 0x17) {
        *(s16 *)(vars + 0x78) = swing_anim;
        idx = 0;
    } else if (swing_anim == 0x18) {
        *(s16 *)(vars + 0x78) = swing_anim;
        idx = 1;
    } else if (swing_anim == 0x19) {
        *(s16 *)(vars + 0x78) = swing_anim;
        idx = 2;
    } else {
        *(s16 *)(vars + 0x78) = 0x27;
        alpha_scale = 0.7f;
        idx = 3;
        scale = 1.25f;
        n = 0xC;
        rgb = 0x408080;
        shift = 2;
    }
    trail = &wrench_trail_sequences_mp[idx];
    key_row_0 = trail->key_rows[0];
    key_row_1 = trail->key_rows[1];
    key_row_2 = trail->key_rows[2];
    key_row_3 = trail->key_rows[3];
    if (*(f32 *)(vars + 0x70) == 1.0f) {
        *(Q_0055A880 *)(vars + 0x00) = *(Q_0055A880 *)(*(u8 **)(ratchet + 0x2524) + 0xC0);
        *(Q_0055A880 *)(vars + 0x10) = *(Q_0055A880 *)(*(u8 **)(ratchet + 0x2524) + 0xD0);
        *(Q_0055A880 *)(vars + 0x20) = *(Q_0055A880 *)(*(u8 **)(ratchet + 0x2524) + 0xE0);
        wrench_trail_last_frame = frame_count_mp;
    }
    now = frame_count_mp;
    frames = now - wrench_trail_last_frame;
    if (frames <= 0) frames = 1;
    age = *(f32 *)(vars + 0x70) + (f32)frames * trail->rate;
    *(f32 *)(vars + 0x70) = age;
    wrench_trail_last_frame = now;
    if ((f32)(trail->count * 2) <= age) {
        swing_anim = (*(u8 **)(ratchet + 0x2524))[0x42];
        if ((u32)(swing_anim - 0x17) >= 3 && swing_anim != 0x27) {
            *(f32 *)(vars + 0x70) = 0.0f;
        }
        return;
    }
    s.x78 = texture_tex0_get(n);
    s.x80 = 0xFF9000000260L;
    s.x70 = 5;
    s.x88 = ((long)shift << 2) | 0x8000000040L;
    *(Q_0055A880 *)(vars + 0x30) = *(Q_0055A880 *)(*(u8 **)(ratchet + 0x2524) + 0x10);
    for (i = 0; i < trail->count; i++) {
        for (j = 0; j < 4; j++) {
            s32 quad_alpha;
            s32 vertex;
            f32 *uv;
            f32 uv_scale;
            f32 uv_scroll;
            vertex = trail->quads[i][j][0];
            if (i == key_row_0) {
                s.c[j] = trail->key_colours[0][j];
            } else if (i == key_row_1) {
                s.c[j] = trail->key_colours[1][j];
            } else if (i == key_row_2) {
                s.c[j] = trail->key_colours[2][j];
            } else if (i == key_row_3) {
                s.c[j] = trail->key_colours[3][j];
            } else {
                s.c[j] = 0x50808080;
            }
            quad_alpha = (s8)(s.c[j] >> 24);
            quad_alpha = quad_alpha * alpha_scale;
            s.c[j] = (quad_alpha << 24) | rgb;
            vec_scale(&s.m[j], &trail->verts[vertex], scale);
            uv = (f32 *)(trail->quads[i][j][1] * 8 + (s32)trail->uvs);
            uv_scale = wrench_trail_uv_scale;
            uv_scroll = 1.0f - *(f32 *)(vars + 0x70) * trail->scroll;
            s.uv[j][0] = (uv[0] - 0.5f) * uv_scale + 0.5f;
            s.uv[j][1] = (uv[1] - 0.5f) * uv_scale + 0.5f + uv_scroll;
        }
        fx_quad_draw(&s, vars, 0);
    }
}
/* localdecomp:end func_L39_0055A880 */
