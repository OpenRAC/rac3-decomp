#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "structs/moby.h"


/* localdecomp:start func_L21_003AFCF0 */
#include "vu0.h"
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 unk_50, unk_54, unk_58, unk_5C, unk_60, unk_64, unk_68, unk_6C;
    long unk_70, tex0, unk_80, unk_88;
} ObaniTeleporterSquareQuad;
extern long fx_tex0(s32);
extern void moby_point_position(void *, s32, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback: draws a flat additive square (texture 0x65, half-diagonal 1.8) centered under
   the moby at the height of its joint 1, with its corners turned toward that joint. */
void obani_teleporter_square_draw(struct Moby *moby) {
    ObaniTeleporterSquareQuad quad;
    vu0_v4 joint_pos;
    vu0_v4 center;
    vu0_v4 corners[4];
    vu0_v4 offset;
    s32 i;

    quad.tex0 = fx_tex0(0x65);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_88 = 0xFF00000048L;
    quad.unk_70 = 0;
    quad.c[3] = 0xFFFF004F;
    quad.c[2] = 0xFFFF004F;
    quad.c[1] = 0xFFFF004F;
    quad.c[0] = 0xFFFF004F;
    quad.unk_50 = 0.0f;
    quad.unk_54 = 0.0f;
    quad.unk_58 = 1.0f;
    quad.unk_5C = 0.0f;
    quad.unk_60 = 0.0f;
    quad.unk_64 = 1.0f;
    quad.unk_68 = 1.0f;
    quad.unk_6C = 1.0f;
    moby_point_position(moby, 1, &joint_pos);
    center = moby->position;
    center.z = joint_pos.z;
    for (i = 0; i < 4; i++) {
        f32 r = fast_atan2(joint_pos.x - moby->position.x, joint_pos.y - moby->position.y);
        f32 a = (f32)(i * 90) * DEG_TO_RAD(1.0f);
        offset.x = fast_cos(angle_add(r, a)) * 1.8f;
        offset.y = fast_sin(angle_add(fast_atan2(joint_pos.x - moby->position.x, joint_pos.y - moby->position.y), a)) * 1.8f;
        offset.z = 0;
        vec_add_ab(&corners[i], &center, &offset);
    }
    quad.m[0] = corners[0];
    quad.m[2] = corners[1];
    quad.m[3] = corners[2];
    quad.m[1] = corners[3];
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L21_003AFCF0 */
