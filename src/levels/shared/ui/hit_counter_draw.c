#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L19_003557B0 */
typedef struct {
    vu0_v4 corner[4];
    s32 colour[4];
    f32 uv[4][2];
    long unk_70, tex, unk_80, unk_88;
} QuadPacket;

typedef struct {
    f32 u, v;
} HitCounterRingUv;

extern f32 D_L19_001E2098[];
extern f32 D_L19_001DD72C;
extern f32 D_L19_001DD730;
extern f32 D_L19_001DD734;
extern f32 D_L19_001DD738;
__asm__(".extern D_L19_001DD72C, 4");
__asm__(".extern D_L19_001DD730, 4");
__asm__(".extern D_L19_001DD734, 4");
__asm__(".extern D_L19_001DD738, 4");
__asm__(".extern D_L19_001DD6C8, 4");
__asm__(".extern D_L19_001DD708, 4");
extern s32 D_L19_001DD6C8[4][4] __attribute__((section(".sdata")));
extern s32 D_L19_001DD708[] __attribute__((section(".sdata")));
extern vu0_v4 D_L19_002B5750[];
extern HitCounterRingUv D_L19_002B57E0[];

extern void func_0038D308(void *, void *);
extern long func_00389598(s32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback for the object: a box-like ring of four textured quads turned with the camera's
   yaw, with a scrolling texture, plus one quad that grows and fades out in a loop. The fade
   value at pvars +0x24 scales the width. */
void func_L19_003557B0(struct Moby *moby) {
    vu0_v4 rotation[3];
    vu0_v4 angles;
    QuadPacket quad;
    vu0_v4 corners[4];
    struct HitCounterVars *pvars;
    s32 i;
    s32 j;
    s32 k;
    f32 phase;
    f32 low_edge;
    f32 high_edge;
    f32 z0;
    f32 z1;
    s32 colour;

    pvars = moby->pvar;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = D_L19_001E2098[0];
    func_0038D308(rotation, &angles);

    D_L19_001DD734 += 0.01f;
    if (D_L19_001DD734 > 1.0f) {
        D_L19_001DD734 -= 1.0f;
    }
    D_L19_001DD738 += 0.02f;
    if (D_L19_001DD738 > 1.0f) {
        D_L19_001DD738 = 0.0f;
    }

    quad.unk_80 = 1;
    quad.unk_88 = 0x4000000044L;
    quad.unk_70 = 0;
    quad.tex = func_00389598(0x18);
    for (i = 0; i < 4; i++) {
        func_0038D000(&corners[0], &D_L19_002B5750[D_L19_001DD6C8[i][0]], rotation);
        func_0038D000(&corners[1], &D_L19_002B5750[D_L19_001DD6C8[i][1]], rotation);
        func_0038D000(&corners[2], &D_L19_002B5750[D_L19_001DD6C8[i][2]], rotation);
        func_0038D000(&corners[3], &D_L19_002B5750[D_L19_001DD6C8[i][3]], rotation);
        for (j = 0; j < 4; j++) {
            func_0038CE20(&corners[j], &corners[j], D_L19_001DD72C);
        }
        quad.corner[0].x = moby->position.x + corners[0].x * pvars->timer;
        quad.corner[0].y = moby->position.y + corners[0].y * pvars->timer;
        quad.corner[0].z = moby->position.z + corners[0].z - 1.0f + D_L19_001DD730;
        quad.corner[1].x = moby->position.x + corners[1].x * pvars->timer;
        quad.corner[1].y = moby->position.y + corners[1].y * pvars->timer;
        quad.corner[1].z = moby->position.z + corners[1].z - 1.0f + D_L19_001DD730;
        quad.corner[2].x = moby->position.x + corners[2].x * pvars->timer;
        quad.corner[2].y = moby->position.y + corners[2].y * pvars->timer;
        quad.corner[2].z = moby->position.z + corners[2].z - 1.0f + D_L19_001DD730;
        quad.corner[3].x = moby->position.x + corners[3].x * pvars->timer;
        quad.corner[3].y = moby->position.y + corners[3].y * pvars->timer;
        quad.corner[3].z = moby->position.z + corners[3].z - 1.0f + D_L19_001DD730;
        quad.colour[0] = D_L19_001DD708[D_L19_001DD6C8[i][0]];
        quad.colour[1] = D_L19_001DD708[D_L19_001DD6C8[i][1]];
        quad.colour[2] = D_L19_001DD708[D_L19_001DD6C8[i][2]];
        quad.colour[3] = D_L19_001DD708[D_L19_001DD6C8[i][3]];
        quad.uv[0][0] = D_L19_002B57E0[D_L19_001DD6C8[i][0]].u;
        quad.uv[0][1] = D_L19_002B57E0[D_L19_001DD6C8[i][0]].v + D_L19_001DD734;
        quad.uv[1][0] = D_L19_002B57E0[D_L19_001DD6C8[i][1]].u;
        quad.uv[1][1] = D_L19_002B57E0[D_L19_001DD6C8[i][1]].v + D_L19_001DD734;
        quad.uv[2][0] = D_L19_002B57E0[D_L19_001DD6C8[i][2]].u;
        quad.uv[2][1] = D_L19_002B57E0[D_L19_001DD6C8[i][2]].v + D_L19_001DD734;
        quad.uv[3][0] = D_L19_002B57E0[D_L19_001DD6C8[i][3]].u;
        quad.uv[3][1] = D_L19_002B57E0[D_L19_001DD6C8[i][3]].v + D_L19_001DD734;
        func_003D2DA0(&quad, 0, 1);
    }

    /* The second effect: one quad that expands with the phase, its alpha falling as 1 - phase
       squared. */
    quad.tex = func_00389598(0x1B);
    phase = D_L19_001DD738;
    {
        vu0_v4 local_corners[4] = {
            { (-phase * 1.2f) * pvars->timer, (-phase * 1.2f) * pvars->timer, (phase * 1.4f + 1.1f) },
            { (phase * 1.2f) * pvars->timer, (-phase * 1.2f) * pvars->timer, ((phase * 1.4f + 1.1f) - 0.2f) },
            { (-phase * 1.2f) * pvars->timer, (phase * 1.2f) * pvars->timer, (phase * 1.4f + 1.1f) },
            { (phase * 1.2f) * pvars->timer, (phase * 1.2f) * pvars->timer, ((phase * 1.4f + 1.1f) - 0.2f) },
        };
        func_0038D000(&corners[0], &local_corners[0], rotation);
        func_0038D000(&corners[1], &local_corners[1], rotation);
        func_0038D000(&corners[2], &local_corners[2], rotation);
        func_0038D000(&corners[3], &local_corners[3], rotation);
    }
    for (k = 0; k < 4; k++) {
        func_0038CE20(&corners[k], &corners[k], D_L19_001DD72C);
    }
    quad.corner[0].x = moby->position.x + corners[0].x;
    quad.corner[0].y = moby->position.y + corners[0].y;
    quad.corner[0].z = moby->position.z + corners[0].z - 1.0f + D_L19_001DD730;
    quad.corner[1].x = moby->position.x + corners[1].x;
    quad.corner[1].y = moby->position.y + corners[1].y;
    quad.corner[1].z = moby->position.z + corners[1].z - 1.0f + D_L19_001DD730;
    quad.corner[2].x = moby->position.x + corners[2].x;
    quad.corner[2].y = moby->position.y + corners[2].y;
    quad.corner[2].z = moby->position.z + corners[2].z - 1.0f + D_L19_001DD730;
    quad.corner[3].x = moby->position.x + corners[3].x;
    quad.corner[3].y = moby->position.y + corners[3].y;
    quad.corner[3].z = moby->position.z + corners[3].z - 1.0f + D_L19_001DD730;
    quad.colour[3] = ((s32)((1.0f - D_L19_001DD738 * D_L19_001DD738) * 255.0f) << 24) | 0x204080;
    quad.colour[2] = ((s32)((1.0f - D_L19_001DD738 * D_L19_001DD738) * 255.0f) << 24) | 0x204080;
    quad.colour[1] = ((s32)((1.0f - D_L19_001DD738 * D_L19_001DD738) * 255.0f) << 24) | 0x204080;
    quad.colour[0] = ((s32)((1.0f - D_L19_001DD738 * D_L19_001DD738) * 255.0f) << 24) | 0x204080;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 1.0f;
    quad.uv[1][1] = 0.0f;
    quad.uv[2][0] = 0.0f;
    quad.uv[2][1] = 1.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    func_003D2DA0(&quad, 0, 1);
}
/* localdecomp:end func_L19_003557B0 */
