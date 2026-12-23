#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0037BE80 */
#include "vu0.h"
extern vu0_v4 D_L01_001D7C50[];
/* Draws a two-pass masked quad in a moby's plane: the first pass writes the mask texture's alpha
   into the frame, the second draws the other texture weighted by it. mask_zoom and texture_zoom
   scale the texture coordinates, texture_turn rotates the second pass's, and a nonzero mode
   mixes it instead of adding it. */
void func_L01_0037BE80(u8 *moby, vu0_v4 *position, s32 mask_texture, s32 texture, u32 colour, f32 size, f32 mask_zoom, f32 texture_zoom, f32 roll, f32 texture_turn, f32 push, s32 mode) {
    extern unsigned long func_00389598(s32);
    extern void func_0038D308(void *, void *);
    extern void func_0038D5F0(void *, void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038D028(void *, void *, void *);
    extern void func_003A9440(s32, unsigned long);
    extern void func_003D2DA0(void *, s32, s32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    struct {
        vu0_v4 v[4];
        u32 colors[4];
        f32 uv[8];
        unsigned long tag, tex, alpha, prim;
    } packet;
    vu0_v4 frame[4];
    vu0_v4 off;
    vu0_v4 roll_matrix[3];
    s32 i;
    f32 *u, *v;
    f32 *pu, *pv;
    unsigned long tex = func_00389598(mask_texture);
    packet.tex = tex;
    packet.alpha = 0xFF9000000260UL;
    packet.tag = 5;
    packet.prim = 0x800000006AUL;
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = colour;
    *(vu0_q *)&frame[3] = *(vu0_q *)position;
    *(vu0_q *)&frame[0] = *(vu0_q *)(moby + 0xC0);
    *(vu0_q *)&frame[1] = *(vu0_q *)(moby + 0xD0);
    *(vu0_q *)&frame[2] = *(vu0_q *)(moby + 0xE0);
    packet.uv[0] = 0; packet.uv[1] = 0; packet.uv[2] = 0; packet.uv[3] = 1;
    packet.uv[4] = 1; packet.uv[5] = 0; packet.uv[6] = 1; packet.uv[7] = 1;
    if (roll != 0.0f) {
        *(vu0_q *)&off = 0;
        off.x = roll;
        func_0038D308(roll_matrix, &off);
        func_0038D5F0(frame, frame, roll_matrix);
    }
    {
        f32 inv = 1.0f / mask_zoom;
        f32 *cv, *cu;
        s32 n;
        pu = &packet.uv[0]; pv = &packet.uv[1];
        cv = pv; cu = pu;
        for (n = 3; n >= 0; n--) {
            f32 x = *cu, y = *cv;
            *cu = (x - 0.5f) * inv + 0.5f;
            *cv = (y - 0.5f) * inv + 0.5f;
            cu += 2; cv += 2;
        }
    }
    func_0038CE20(&off, frame, push);
    vec_add_ab(&frame[3], &frame[3], &off);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&packet.v[i], &D_L01_001D7C50[i], size);
        func_0038D028(&packet.v[i], &packet.v[i], frame);
    }
    func_003A9440(0x47, 0x51001);
    func_003D2DA0(&packet, 0, 0);
    packet.tex = func_00389598(texture);

    if (mode != 0) packet.prim = 0x8000000054UL;
    else packet.prim = 0x8000000058UL;

    packet.uv[0] = 0; packet.uv[1] = 0; packet.uv[2] = 0; packet.uv[3] = 1;
    packet.uv[4] = 1; packet.uv[5] = 0; packet.uv[6] = 1; packet.uv[7] = 1;
    v = pv; u = pu;
    for (i = 3; i >= 0; i--) {
        f32 x = *u - 0.5f;
        f32 y = *v - 0.5f;
        
        *u = (x * func_0038D098(texture_turn) - y * func_0038D0B0(texture_turn)) * (1.0f / texture_zoom) + 0.5f;
        *v = (y * func_0038D098(texture_turn) + x * func_0038D0B0(texture_turn)) * (1.0f / texture_zoom) + 0.5f;
        u += 2; v += 2;
    }
    func_003D2DA0(&packet, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_0037BE80 */

/* localdecomp:start func_L01_0037C208 */
extern f32 func_0038DAB8(f32, f32);
extern void func_003D9508(u8 *, s32, u32, s32, f32, f32, f32);
extern f32 func_00382538(void);

/* Draws the Holo Shield in flight: six billboards on top of each other, rolling at different
   rates from a phase in its pvars that it advances each call. */
void func_L01_0037C208(u8 *shield) {
    u8 *pvars;

    pvars = *(u8 **)(shield + 104);
    *(f32 *)(pvars + 16) = func_0038DAB8(*(f32 *)(pvars + 16), 0.017453292f);
    func_003D9508(shield + 16, 57, 0x40505050, 1, 0.5f, 0.08f, func_0038DAB8(*(f32 *)(pvars + 16) * 2.5f, 0.0f));
    func_003D9508(shield + 16, 42, 0x207F2040, 1, 0.5f, 0.08f, func_0038DAB8(-*(f32 *)(pvars + 16) * 1.5f, 0.0f));
    func_003D9508(shield + 16, 44, 0x207F2040, 1, 0.5f, 0.08f, func_0038DAB8(*(f32 *)(pvars + 16), 0.0f));
    func_003D9508(shield + 16, 49, 0x20FF7F00, 1, 0.36f, 0.08f, *(f32 *)(pvars + 16) * 0.5f);
    func_003D9508(shield + 16, 49, 0x0020FF7F, 1, 0.36f, 0.08f, *(f32 *)(pvars + 16) * -0.5f);
    func_003D9508(shield + 16, 47, 0x507F7F7F, 1, 0.11f, 0.08f, func_00382538());
}
/* localdecomp:end func_L01_0037C208 */
