#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L24_0034C618 */
extern void func_003C2EC0(char *, s32, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C6FE0(char *);
extern void func_003C7C38(char *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_0038D308(void *, void *);
extern void func_003C7DD8(char *);

/* Puts an arm link at the given position and turns it to line up with a joint of the previous
   link; bits of flags negate the joint's axes. The link copies the previous link's hidden state. */
void func_L24_0034C618(char *parent, char *link, s32 joint, u128_t *position, s32 flags)
{
    u128_t work[5];
    f32 *values = (f32 *)work;
    f32 dist;
    char *link_position;

    work[0] = *position;
    func_003C2EC0(parent, joint, &values[4]);
    link_position = link + 0x10;
    *(u128_t *)(link + 0x10) = work[0];
    if (flags & 1) {
        func_0038CE20(&values[4], &values[4], -1.0f);
    }
    if (flags & 2) {
        func_0038CE20(&values[8], &values[8], -1.0f);
    }
    if (flags & 4) {
        func_0038CE20(&values[12], &values[12], -1.0f);
    }
    func_003C6FE0(link);
    if ((*(u16 *)(link + 0x34) & 4) == 0) {
        func_003C7C38(link);
    }
    *(f32 *)(link + 0xF8) = func_0038D160(values[16] - *(f32 *)(link + 0x10), values[17] - *(f32 *)(link + 0x14));
    *(f32 *)(link + 0xF8) = func_0038DAB8(*(f32 *)(link + 0xF8), 3.1415927f);
    dist = func_0038CF38(link_position, &values[16]);
    *(f32 *)(link + 0xF4) = func_0038D160(dist, values[18] - *(f32 *)(link + 0x18));
    *(f32 *)(link + 0xF0) = 1.5707964f;
    func_0038D308(link + 0xC0, link + 0xF0);
    func_003C7DD8(link);
    if (*(u16 *)(parent + 0x34) & 1) {
        *(u16 *)(link + 0x34) |= 0x41;
    } else {
        *(u16 *)(link + 0x34) &= 0xFFBE;
    }
    *(u16 *)(link + 0x34) |= 6;
}
/* localdecomp:end func_L24_0034C618 */

/* localdecomp:start func_L24_0034C7A8 */
extern void func_003C2F58(void *, s32, void *);
extern void func_L24_0034C8D0(void *, void *, void *);

/* Draw callback of the chain-arm walker: scrolls the beam texture and draws a beam between each
   pair of neighboring links of both arms. */
void func_L24_0034C7A8(u8 *moby) {
    u8 from[16];
    u8 to[16];
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 j;
    void **left_links;
    void **right_links;
    f32 scroll;

    scroll = *(f32 *)(pvars + 0x580) + 0.1f;
    *(f32 *)(pvars + 0x580) = scroll;
    if (scroll >= 4.0f) {
        *(f32 *)(pvars + 0x580) = scroll - 4.0f;
    }
    left_links = (void **)(pvars + 0x540);
    right_links = (void **)(pvars + 0x560);
    for (i = 1; i < 5; i++) {
        func_003C2F58(left_links[i - 1], 0, from);
        func_003C2F58(left_links[i], 1, to);
        func_L24_0034C8D0(moby, from, to);
    }
    for (j = 1; j < 5; j++) {
        func_003C2F58(right_links[j - 1], 0, from);
        func_003C2F58(right_links[j], 1, to);
        func_L24_0034C8D0(moby, from, to);
    }
}
/* localdecomp:end func_L24_0034C7A8 */

/* localdecomp:start func_L24_0034C8D0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_34C8D0;
typedef struct { f32 u, v; } UV_34C8D0;
typedef struct { V_34C8D0 p[4]; s32 c[4]; UV_34C8D0 uv[4]; } Q_34C8D0;
__asm__(".extern D_L24_001DD3A8, 4");
__asm__(".extern D_L24_001DD3AC, 4");
__asm__(".extern D_L24_001DD3B0, 4");
__asm__(".extern D_L24_001DD3B4, 4");
extern s32 D_L24_001DD3A8;
extern s32 D_L24_001DD3AC;
extern f32 D_L24_001DD3B0;
extern f32 D_L24_001DD3B4;
extern V_34C8D0 D_L24_001E2180;
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_003D2DA0(void *, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);

/* Returns the VU0 difference of the two vectors (vec_sub_ba). */
static __inline__ V_34C8D0 vsub_34C8D0(V_34C8D0 *a, V_34C8D0 *b) {
    V_34C8D0 result;
    vec_sub_ba(&result, a, b);
    return result;
}

/* Returns the VU0 sum of the two vectors (vec_add_ba). */
static __inline__ V_34C8D0 vadd_34C8D0(V_34C8D0 *a, V_34C8D0 *b) {
    V_34C8D0 result;
    vec_add_ba(&result, a, b);
    return result;
}

/* Draws one beam segment between two points as two camera-facing textured strips, the second
   half as wide in its own color, with the texture scrolled by pvars+0x580. */
void func_L24_0034C8D0(void *moby, void *start, void *end) {
    V_34C8D0 from = *(V_34C8D0 *)start;
    V_34C8D0 to = *(V_34C8D0 *)end;
    Q_34C8D0 quad;
    char buf[32];
    V_34C8D0 from_side;
    V_34C8D0 to_side;
    V_34C8D0 along;
    V_34C8D0 *from_ptr = &from;
    V_34C8D0 *to_ptr = &to;
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    s32 color;
    s32 i;

    func_003D93B0(&quad, 0xE, 1, 0x80);
    color = D_L24_001DD3A8;
    quad.c[3] = color;
    quad.c[2] = color;
    quad.c[1] = color;
    quad.c[0] = color;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= *(f32 *)(pvars + 0x580);
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    vec_sub_ba(&along, from_ptr, to_ptr);
    func_0038CF68(&along, &along, 1.0f);
    vec_sub_ba(&from_side, from_ptr, &D_L24_001E2180);
    vec_sub_ba(&to_side, to_ptr, &D_L24_001E2180);
    func_0038CE90(&from_side, &from_side, &along);
    func_0038CF68(&from_side, &from_side, D_L24_001DD3B0);
    func_0038CE90(&to_side, &to_side, &along);
    func_0038CF68(&to_side, &to_side, D_L24_001DD3B4);
    {
        quad.p[0] = vsub_34C8D0(from_ptr, &from_side);
    }
    {
        quad.p[1] = vadd_34C8D0(from_ptr, &from_side);
    }
    {
        quad.p[2] = vsub_34C8D0(to_ptr, &to_side);
    }
    {
        quad.p[3] = vadd_34C8D0(to_ptr, &to_side);
    }
    func_003D2DA0(&quad, 0, 0);

    func_003D93B0(&quad, 0xE, 1, 0x80);
    color = D_L24_001DD3AC;
    quad.c[3] = color;
    quad.c[2] = color;
    quad.c[1] = color;
    quad.c[0] = color;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= *(f32 *)(pvars + 0x580);
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    vec_sub_ba(&along, from_ptr, to_ptr);
    func_0038CF68(&along, &along, 1.0f);
    vec_sub_ba(&from_side, from_ptr, &D_L24_001E2180);
    vec_sub_ba(&to_side, to_ptr, &D_L24_001E2180);
    func_0038CE90(&from_side, &from_side, &along);
    func_0038CF68(&from_side, &from_side, D_L24_001DD3B0 * 0.5f);
    func_0038CE90(&to_side, &to_side, &along);
    func_0038CF68(&to_side, &to_side, D_L24_001DD3B4 * 0.5f);
    {
        quad.p[0] = vsub_34C8D0(from_ptr, &from_side);
    }
    {
        quad.p[1] = vadd_34C8D0(from_ptr, &from_side);
    }
    {
        quad.p[2] = vsub_34C8D0(to_ptr, &to_side);
    }
    {
        quad.p[3] = vadd_34C8D0(to_ptr, &to_side);
    }
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L24_0034C8D0 */

/* localdecomp:start func_L24_0034CCA0 */
void func_0038CAD0(s32);
void func_0038CB00(s32);

/* Ticks the two timers at pvars+0x4B0 and +0x4B4 and counts frames in moby+0x96, stopping at
   0xFFFF. */
void func_L24_0034CCA0(void *moby) {
    s32 pvars;
    u16 frames;

    pvars = *(s32 *)((u8 *)moby + 0x68);
    func_0038CAD0(pvars + 0x4B0);
    func_0038CB00(pvars + 0x4B4);
    frames = *(u16 *)((u8 *)moby + 0x96);
    if (frames <= 0xFFFEU) {
        *(u16 *)((u8 *)moby + 0x96) = (u16) (frames + 1);
    }
}
/* localdecomp:end func_L24_0034CCA0 */
