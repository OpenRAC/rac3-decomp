#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "vu0.h"


/* localdecomp:start func_L39_0055A880 */
__asm__(".extern D_L39_0024B3B0, 4");

typedef struct {
    s16 key_rows[4];
    s32 key_colours[4][4];
    f32 rate;
    vu0_v4 *verts;
    s16 (*quads)[4][2];
    f32 *uvs;
    s16 count;
    s16 pad5A;
    f32 scroll;
} WrenchTrailSequence;


typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 uv[4][2];
    long unk_70, tex0, unk_80, unk_88;
} WrenchTrailQuad;

extern WrenchTrailSequence wrench_trail_sequences_mp[];
extern s32 frame_count_mp;
extern s32 wrench_trail_last_frame;
extern f32 wrench_trail_uv_scale __attribute__((section(".sdata")));
extern struct MpHero *guber_find(s32);
extern unsigned long texture_tex0_get(s32);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draws the glowing swing trail of the multiplayer wrench (class 0x18AB) as textured quads from
   the table for the current swing sequence (hero animation 0x17 to 0x19 or 0x27). The trail age
   at pvars +0x70 advances with the frame count and the effect stops when it runs out or the
   swing is interrupted. */
void wrench_swing_trail_draw_mp(struct Moby *wrench)
{
    WrenchTrailQuad s;
    struct WrenchSwingTrailVars *vars;
    struct MpHero *ratchet;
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
    if (wrench->oclass != 0x18AB) return;
    if (wrench->state == 0xFE) return;
    if (wrench->state == 0xFD) return;
    vars = wrench->pvar;
    if (vars == 0) return;
    if (vars->age == 0.0f) return;
    ratchet = guber_find((s32)wrench->guber);
    if (ratchet == 0) return;
    if (vars->age == 1.0f) {
        long a = ratchet->body_moby->prev_seq;
        if (a != ratchet->body_moby->cur_seq || a == 0xFF) {
            vars->age = 0.0f;
            return;
        }
    }
    swing_anim = ratchet->body_moby->prev_seq;
    n = 0x14;
    shift = 1;
    rgb = 0x808080;
    scale = 1.0f;
    alpha_scale = 1.0f;
    if ((u32)(swing_anim - 0x17) >= 3 && swing_anim != 0x27) {
        swing_anim = vars->swing_anim;
    } else {
        swing_anim = ratchet->body_moby->prev_seq;
    }
    if (swing_anim == 0x17) {
        vars->swing_anim = swing_anim;
        idx = 0;
    } else if (swing_anim == 0x18) {
        vars->swing_anim = swing_anim;
        idx = 1;
    } else if (swing_anim == 0x19) {
        vars->swing_anim = swing_anim;
        idx = 2;
    } else {
        vars->swing_anim = 0x27;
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
    if (vars->age == 1.0f) {
        vars->unk_00 = ratchet->body_moby->matrix[0];
        vars->unk_10 = ratchet->body_moby->matrix[1];
        *(vu0_q *)&vars->unk_20 = *(vu0_q *)&ratchet->body_moby->matrix[2];
        wrench_trail_last_frame = frame_count_mp;
    }
    now = frame_count_mp;
    frames = now - wrench_trail_last_frame;
    if (frames <= 0) frames = 1;
    age = vars->age + (f32)frames * trail->rate;
    vars->age = age;
    wrench_trail_last_frame = now;
    if ((f32)(trail->count * 2) <= age) {
        swing_anim = ratchet->body_moby->prev_seq;
        if ((u32)(swing_anim - 0x17) >= 3 && swing_anim != 0x27) {
            vars->age = 0.0f;
        }
        return;
    }
    s.tex0 = texture_tex0_get(n);
    s.unk_80 = 0xFF9000000260L;
    s.unk_70 = 5;
    s.unk_88 = (shift << 2) | 0x8000000040L;
    vars->position = ratchet->body_moby->position;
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
            uv_scroll = 1.0f - vars->age * trail->scroll;
            s.uv[j][0] = (uv[0] - 0.5f) * uv_scale + 0.5f;
            s.uv[j][1] = (uv[1] - 0.5f) * uv_scale + 0.5f + uv_scroll;
        }
        fx_quad_draw(&s, vars, 0);
    }
}
/* localdecomp:end func_L39_0055A880 */
