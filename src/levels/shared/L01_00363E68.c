#include "common.h"

/* localdecomp:start func_L01_00363E68 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4]; u32 color[4]; f32 uv[4][2];
    u8 pad70[0x18]; unsigned long tag;
} Draw_00363E68;
typedef struct {
    Draw_00363E68 draw;
    vu0_v4 basis[3]; vu0_v4 pos; vu0_v4 delta; vu0_v4 matrix[3];
} Work_00363E68;
typedef int u128_00363E68 __attribute__((mode(TI)));
extern u128_00363E68 D_L01_001E2A40_00363E68[];
extern vu0_v4 D_001A4EC0;
extern vu0_v4 D_L01_001D7C50[];
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CF68_00376178(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CE20_00363E68(u128_00363E68 *, u128_00363E68 *, f32);
extern void func_0038D028(void *, void *, void *);
extern s32 func_003A9440(s32, unsigned long);
extern void func_003D2DA0(void *, s32, s32);
extern void func_00389478(void *, f32 *, f32 *);

/* Draws one refraction quad of the Suck Cannon vortex, turned toward the camera, pushed `offset`
   along that direction and rolled by `angle`. Each corner samples the screen at its projected
   position, scaled from the quad's center by `stretch`. */
void func_L01_00363E68(void *position, s32 texture, f32 size, f32 offset, f32 angle, f32 stretch) {
    Work_00363E68 work;
    s32 i;
    func_003D93B0(&work.draw, texture, 1, 0x80);
    work.draw.tag = 0x800000004A;
    work.draw.color[3] = 0x80808080;
    work.draw.color[2] = 0x80808080;
    work.draw.color[1] = 0x80808080;
    work.draw.color[0] = 0x80808080;
    *(u128_00363E68 *)&work.pos = *(u128_00363E68 *)position;
    work.draw.uv[0][0] = 0; work.draw.uv[0][1] = 0;
    work.draw.uv[1][0] = 0; work.draw.uv[1][1] = 1;
    work.draw.uv[2][0] = 1; work.draw.uv[2][1] = 0;
    work.draw.uv[3][0] = 1; work.draw.uv[3][1] = 1;
    vec_sub_ab(&work.basis[0], D_L01_001E2A40_00363E68, &work.pos);
    func_0038CF68_00376178(&work.basis[0], &work.basis[0], 1.0f);
    func_0038CE90(&work.basis[1], &work.basis[0], &D_001A4EC0);
    func_0038CF68_00376178(&work.basis[1], &work.basis[1], 1.0f);
    func_0038CE90(&work.basis[2], &work.basis[1], &work.basis[0]);
    if (angle != 0.0f) {
        *(u128_00363E68 *)&work.delta = 0;
        work.delta.x = angle;
        func_0038D308(work.matrix, &work.delta);
        func_0038D5F0(work.basis, work.basis, work.matrix);
    }
    func_0038CE20_00363E68((u128_00363E68 *)&work.delta, (u128_00363E68 *)work.basis, offset);
    vec_add_ab(&work.pos, &work.pos, &work.delta);
    for (i = 0; i < 4; i++) {
        func_0038CE20_00363E68((u128_00363E68 *)&work.draw.v[i], (u128_00363E68 *)&D_L01_001D7C50[i], size);
        func_0038D028(&work.draw.v[i], &work.draw.v[i], work.basis);
    }
    func_003A9440(0x47, 0x31001);
    func_003D2DA0(&work.draw, 0, 0);
    {
        s32 k;
        s32 j;
        *(u128_00363E68 *)&work.matrix[0] = *(u128_00363E68 *)&work.draw.v[0];
        for (k = 1; k < 4; k++) vec_add_ba(&work.matrix[0], &work.matrix[0], &work.draw.v[k]);
        func_0038CE20_00363E68((u128_00363E68 *)&work.matrix[0], (u128_00363E68 *)&work.matrix[0], 0.25f);
        for (j = 0; j < 4; j++) {
            vec_sub_ab(&work.matrix[1], &work.draw.v[j], &work.matrix[0]);
            func_0038CE20_00363E68((u128_00363E68 *)&work.matrix[1], (u128_00363E68 *)&work.matrix[1], stretch);
            vec_add_ab(&work.matrix[1], &work.matrix[0], &work.matrix[1]);
            func_00389478(&work.matrix[1], &work.draw.uv[j][0], &work.draw.uv[j][1]);
        }
    }
    func_003D93B0(&work.draw, -1, 1, 0x80);
    work.draw.tag = 0x2000000054;
    func_003A9440(0x47, 0x53001);
    func_003D2DA0(&work.draw, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00363E68 */

/* localdecomp:start func_L01_00364180 */
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;
extern void func_0038D328(s128 *, S_38C110v *);
typedef struct {
    vu0_v4 pos[4];
    s32 col[4];
    f32 uv[8];
    long w70, w78, w80, w88;
} Pkt_00364180;
/* The quad packet and the scratch rows share one frame object, as Work_00363E68 above does: the rows'
 * addresses are then frame-pointer sums, which keeps retail's order of the hoisted &m[i]. */
typedef struct {
    Pkt_00364180 p;
    vu0_v4 m[4];
} Work_00364180;
typedef struct { u8 b0; u8 b1; u8 pad[0xEE]; } Row_00364180;
/* NTSC-U uses the unsuffixed names for different data in all 34 levels. */
extern s32 D_L01_001DD760_00364180;
extern s32 D_L01_001DD764_00364180;
extern s32 D_L01_001DD768_00364180;
extern s32 D_L01_001DD76C_00364180;
extern s32 D_L01_001DD770;
extern f32 D_L01_001DD77C;
extern f32 D_L01_001DD780;
extern f32 D_L01_001DD784;
extern f32 D_L01_001DD7AC;
extern f32 D_L01_001DD7B0;
extern s32 D_L01_001DD7B4;
extern f32 D_L01_001DD7B8;
extern f32 D_L01_001DD7BC;
extern f32 D_L01_001DD7C0;
extern f32 D_L01_001DD7C4;
extern f32 D_L01_001DD7C8_00364180;
extern f32 D_L01_001DD7CC_00364180;
extern f32 D_L01_001DD7D0_00364180;
extern f32 D_L01_001DD7D4;
__asm__(".extern D_L01_001DD760_00364180, 4");
__asm__(".extern D_L01_001DD764_00364180, 4");
__asm__(".extern D_L01_001DD768_00364180, 4");
__asm__(".extern D_L01_001DD76C_00364180, 4");
__asm__(".extern D_L01_001DD770, 4");
__asm__(".extern D_L01_001DD77C, 4");
__asm__(".extern D_L01_001DD780, 4");
__asm__(".extern D_L01_001DD784, 4");
__asm__(".extern D_L01_001DD7AC, 4");
__asm__(".extern D_L01_001DD7B0, 4");
__asm__(".extern D_L01_001DD7B4, 4");
__asm__(".extern D_L01_001DD7B8, 4");
__asm__(".extern D_L01_001DD7BC, 4");
__asm__(".extern D_L01_001DD7C0, 4");
__asm__(".extern D_L01_001DD7C4, 4");
__asm__(".extern D_L01_001DD7C8_00364180, 4");
__asm__(".extern D_L01_001DD7CC_00364180, 4");
__asm__(".extern D_L01_001DD7D0_00364180, 4");
__asm__(".extern D_L01_001DD7D4, 4");
extern s32 D_L01_001DD7DC;
__asm__(".extern D_L01_001DD7DC, 4");
extern s32 D_L01_001D673C;
__asm__(".extern D_L01_001D673C, 16");
extern u8 D_001425C0[];
extern u8 *D_001A71A0[];
extern Row_00364180 D_L01_002C5600_00364180[];
extern s16 D_L01_001E1B10_00364180[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1B30_00364180[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E29C0_00364180;
extern vu0_v4 D_L01_001E2DC0;
extern vu0_v4 D_L01_0028E3A0[];
extern vu0_v4 D_L01_0028E440[][20];

static __inline__ void qcopy_00364180(vu0_v4 *d, vu0_v4 *s) { *d = *s; }

/* Draw callback for the Suck Cannon vortex tube: textured quads between neighboring rings, only
   where they face the camera, with each ring's counter as alpha and a bluer tint from upgrade
   level 2. After 30 frames it also draws the refraction quads, and it finishes with an arc
   around each ring that is still bright enough. */
void func_L01_00364180(void)
{
    extern s32 func_00389598(s32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D160(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern f32 func_0038CED8(void *);
    extern s32 func_0038DC20(void *, f32);
    extern void func_L01_00363E68(void *position, s32 texture, f32 size, f32 offset, f32 angle, f32 stretch);
    extern void func_L01_003660B0(S_38C110v *, void *, f32, f32, f32, f32, s32, f32, s32, f32);
    Work_00364180 work;
    vu0_v4 arc_angles;
    vu0_v4 ring_direction;
    f32 u_step, v_step, u, next_u, v, scroll;
    s32 ring, segment, next_segment, i, upgrade_level, base_color, color;
    Row_00364180 *weapon_row;

    work.p.w78 = func_00389598(D_L01_001DD770);
    u = D_L01_001DD77C;
    work.p.w80 = 0x8000000260L;
    work.p.w88 = (long)D_L01_001DD760_00364180 | ((long)D_L01_001DD764_00364180 << 2) | ((long)D_L01_001DD768_00364180 << 4) |
              ((long)D_L01_001DD76C_00364180 << 6) | 0x8000000000L;
    work.p.w70 = 0;
    scroll = u + 0.001f;
    D_L01_001DD77C = scroll;
    if (7.0f < scroll) {
        D_L01_001DD77C = scroll - 7.0f;
    }
    u_step = 0.3f;
    v_step = 0.05f;
    u = u + u_step;
    for (ring = 1; ring < 10; ring++) {
        v = D_L01_001DD780;
        scroll = v + D_L01_001DD784;
        D_L01_001DD780 = scroll;
        if (7.0f < scroll) {
            D_L01_001DD780 = scroll - 7.0f;
        }
        weapon_row = D_L01_002C5600_00364180 + D_001425C0[0x87];
        upgrade_level = weapon_row->b1;
        base_color = 0x404040;
        if (upgrade_level >= 2) base_color = 0x406080;
        next_u = u + u_step;
        for (segment = 0; segment < 20; segment++) {
            next_segment = (segment + 1) % 20;
            qcopy_00364180(&work.p.pos[0], D_L01_0028E440[ring] + segment);
            qcopy_00364180(&work.p.pos[1], D_L01_0028E440[ring] + next_segment);
            qcopy_00364180(&work.p.pos[2], D_L01_0028E440[ring - 1] + segment);
            qcopy_00364180(&work.p.pos[3], D_L01_0028E440[ring - 1] + next_segment);
            vec_sub_ba(&work.m[0], &work.p.pos[0], &work.p.pos[1]);
            vec_sub_ab(&work.m[1], &work.p.pos[2], &work.p.pos[1]);
            func_0038CE90(&work.m[2], &work.m[1], &work.m[0]);
            vec_sub_ab(&work.m[3], &work.p.pos[1], &D_L01_001E29C0_00364180);
            if (0.0f <= func_0038CE68(&work.m[2], &work.m[3])) {
                v = v + v_step;
            } else {
                color = D_L01_001E1B10_00364180[ring];
                for (i = 0; i < 2; i++) {
                    if (color < 0) {
                        color = 0;
                    }
                    if (color > 0x20) {
                        color = 0x20;
                    }
                    color = (color << 24) | base_color;
                    work.p.col[i * 2] = color;
                    work.p.col[i * 2 + 1] = color;
                    color = D_L01_001E1B10_00364180[ring - 1];
                }
                if (ring == 1) {
                    work.p.col[3] = 0x20404040;
                    work.p.col[2] = 0x20404040;
                } else if (ring == 9) {
                    work.p.col[1] = 0x404040;
                    work.p.col[0] = 0x404040;
                }
                work.p.uv[0] = u;
                work.p.uv[1] = v;
                work.p.uv[2] = u;
                work.p.uv[3] = v + v_step;
                work.p.uv[4] = u - u_step;
                work.p.uv[5] = v;
                work.p.uv[6] = u - u_step;
                work.p.uv[7] = v + v_step;
                v += v_step;
                func_003D2DA0(&work.p, 0, 0);
            }
        }
        u = next_u;
    }
    func_003A9440(0x47, 0x5360B);
    /* A float frame counter; the refraction quads start once it passes 30. */
    scroll = *(f32 *)&D_L01_001DD7DC + 1.0f;
    *(f32 *)&D_L01_001DD7DC = scroll;
    if (30.0f < scroll && D_L01_001D673C == 0) {
        D_L01_001DD7B8 = func_0038DAB8(D_L01_001DD7B8, func_003824E0(-1.5f, -3.0f) * 0.017453292f);
        D_L01_001DD7BC = func_0038DAB8(D_L01_001DD7BC, func_003824E0(-3.5f, -6.0f) * 0.017453292f);
        D_L01_001DD7C0 = func_0038DAB8(D_L01_001DD7C0, func_003824E0(-1.5f, -6.5f) * 0.017453292f);
        D_L01_001DD7C4 = func_0038DAB8(D_L01_001DD7C4, func_003824E0(-3.5f, -6.0f) * 0.017453292f);
        D_L01_001DD7C8_00364180 = func_0038DAB8(D_L01_001DD7C8_00364180, func_003824E0(-4.5f, -6.0f) * 0.017453292f);
        D_L01_001DD7CC_00364180 = func_0038DAB8(D_L01_001DD7CC_00364180, func_003824E0(-5.0f, -8.0f) * 0.017453292f);
        D_L01_001DD7D0_00364180 -= 0.008f;
        if (D_L01_001DD7D0_00364180 < 0.7f) {
            D_L01_001DD7D0_00364180 = 1.7f;
        }
        D_L01_001DD7D4 -= 0.008f;
        if (D_L01_001DD7D4 < 0.7f) {
            D_L01_001DD7D4 = 1.7f;
        }
        if (0.4f < func_0038CE68(&D_L01_001E2DC0, D_001A71A0[0] + 0xC0)) {
            func_L01_00363E68(&D_L01_0028E3A0[1], 0x36, 0.7f, 0.0f, D_L01_001DD7B8, 0.8f);
            func_L01_00363E68(&D_L01_0028E3A0[1], 0x36, 0.7f, 0.0f, D_L01_001DD7BC, 0.8f);
        }
        *(vu0_q *)&work.m[0] = *(vu0_q *)&D_L01_0028E3A0[4];
        work.m[0].w = 0.5f;
        if (func_0038DC20(&work.m[0], 96.0f) > 0) {
            func_L01_00363E68(&D_L01_0028E3A0[3], 0x36, 1.0f, 0.0f, D_L01_001DD7C0, 0.8f);
            func_L01_00363E68(&D_L01_0028E3A0[3], 0x36, 1.0f, 0.0f, D_L01_001DD7C4, 0.8f);
            func_L01_00363E68(&D_L01_0028E3A0[5], 0x36, 1.4f, 0.0f, D_L01_001DD7C8_00364180, 0.8f);
            func_L01_00363E68(&D_L01_0028E3A0[5], 0x36, 1.4f, 0.0f, D_L01_001DD7CC_00364180, 0.8f);
        }
    }
    D_L01_001DD7AC = func_0038DAB8(D_L01_001DD7AC, func_003824E0(-1.0f, -2.0f) * 0.017453292f);
    D_L01_001DD7B0 = func_0038DAB8(D_L01_001DD7B0, func_003824E0(-2.0f, -4.0f) * 0.017453292f);
    for (ring = 1; ring < 10 && D_L01_001E1B10_00364180[ring] > 0x20; ring++) {
        f32 *angle = &D_L01_001E1B30_00364180[ring];

        *angle = func_0038DAB8(*angle, func_003824E0(17.0f, 25.0f) * 0.017453292f);
        vec_sub_ab(&ring_direction, &D_L01_0028E3A0[ring], &D_L01_0028E3A0[ring - 1]);
        func_0038CF68(&ring_direction, &ring_direction, 1.0f);
        arc_angles.x = 0.0f;
        arc_angles.y = func_0038D160(func_0038CED8(&ring_direction), ring_direction.z) + -1.5707964f;
        arc_angles.z = func_0038D160(ring_direction.x, ring_direction.y);
        arc_angles.w = 1.0f;
        func_0038D328((s128 *)work.m, (S_38C110v *)&arc_angles);
        func_L01_003660B0((S_38C110v *)&D_L01_0028E3A0[ring], work.m, *angle, (f32)ring * 0.17f + 0.35f, 15.0f, 35.0f, D_L01_001DD7B4,
                          D_L01_001DD7AC, 0x20604040, func_003824E0(40.0f, 150.0f));
    }
}
/* localdecomp:end func_L01_00364180 */

/* localdecomp:start func_L01_003649E8 */
#include "vu0.h"
typedef struct { vu0_v4 r[3]; } M3_003649E8;
typedef struct {
    u8 pad0[0x34];
    u16 x34;
} Obj_003649E8;
typedef struct {
    u8 pad0[0x6C0];
    M3_003649E8 m6C0;
    u8 pad6F0[0x25C0 - 0x6F0];
    Obj_003649E8 *p25C0;
    s32 state;
    u8 pad25C8[0x2874 - 0x25C8];
    s16 x2874;
} Hero_003649E8;
typedef struct {
    u8 pad0[0xC0];
    vu0_v4 xC0;
    vu0_v4 xD0;
    vu0_v4 xE0;
} Moby_003649E8;
typedef struct {
    u8 pad0[0xC];
    s32 active;
    u8 pad10[0x1C - 0x10];
    void *part;
} Bolt_003649E8;
extern Hero_003649E8 D_001A4BE0_003649E8;
extern M3_003649E8 D_L01_001E29E0_003649E8;
extern vu0_v4 D_L01_001E1AC0_003649E8 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1AD0_003649E8 __attribute__((section(".sdata")));
extern f32 D_L01_001E1AE0;
extern f32 D_L01_001E1AE4;
extern s16 D_L01_001E1B10_003649E8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_0028E3A0_003649E8[];
extern Bolt_003649E8 D_L01_0028CAA0_003649E8[];
extern s32 D_L01_001DD774;
extern s32 D_L01_001DD778;
extern f32 D_L01_001DD784;
extern s32 D_L01_001DD788;
extern f32 D_L01_001DD78C;
__asm__(".extern D_L01_001DD774, 4");
__asm__(".extern D_L01_001DD778, 4");
__asm__(".extern D_L01_001DD784, 4");
__asm__(".extern D_L01_001DD788, 4");
__asm__(".extern D_L01_001DD78C, 4");

/* Resets the trail effect: the ring centres along the player's facing, the class slots and timers. */
void func_L01_003649E8(Moby_003649E8 *moby, vu0_v4 *muzzle_pos) {
    extern void func_0038CE20_003649E8(void *, void *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_00382538(void);
    extern void func_0038D890(void *, void *, void *, f32);
    M3_003649E8 aim_basis;
    vu0_v4 ring_step;
    vu0_v4 up_axis;
    vu0_v4 wobble_offset;
    vu0_v4 wobble_axis;
    f32 wobble_angle;
    s32 i;

    if (D_L01_001DD774 == 0) {
        return;
    }
    D_L01_001E1AE4 = 1.0f;
    D_L01_001DD774 = 0;
    if ((D_001A4BE0_003649E8.state == 0x1D || D_001A4BE0_003649E8.state == 1) && (D_001A4BE0_003649E8.p25C0->x34 & 1)) {
        aim_basis = D_L01_001E29E0_003649E8;
    } else if (D_001A4BE0_003649E8.x2874 == 1) {
        func_0038CE20_003649E8(&aim_basis.r[0], &moby->xD0, -1.0f);
        aim_basis.r[1] = moby->xC0;
        aim_basis.r[2] = moby->xE0;
    } else {
        aim_basis = D_001A4BE0_003649E8.m6C0;
    }
    func_0038CF68(&ring_step, &aim_basis.r[0], D_L01_001E1AE4);
    func_0038CF68(&up_axis, &aim_basis.r[2], 1.0f);
    D_L01_0028E3A0_003649E8[0] = *muzzle_pos;
    D_L01_001E1B10_003649E8[0] = 0;
    for (i = 1; i < 10; i++) {
        D_L01_001E1B10_003649E8[i] = 0;
        vec_add_ab(&D_L01_0028E3A0_003649E8[i], &D_L01_0028E3A0_003649E8[i - 1], &ring_step);
    }
    *(vu0_q *)&wobble_offset = 0;
    *(vu0_q *)&wobble_axis = 0;
    wobble_offset.z = 0.1f;
    wobble_offset.w = 1.0f;
    wobble_axis.x = 1.0f;
    wobble_axis.w = 1.0f;
    qzero(&D_L01_001E1AC0_003649E8);
    wobble_angle = func_00382538();
    func_0038D890(&D_L01_001E1AD0_003649E8, &wobble_offset, &wobble_axis, wobble_angle);
    D_L01_001E1AE0 = wobble_angle;
    D_L01_001DD784 = 0.006f;
    D_L01_001DD788 = 0;
    D_L01_001DD78C = 0;
    if (D_L01_001DD778 != 0) {
        D_L01_001DD778 = 0;
        for (i = 0; i < 200; i++) {
            D_L01_0028CAA0_003649E8[i].part = 0;
            D_L01_0028CAA0_003649E8[i].active = 0;
        }
    }
}
/* localdecomp:end func_L01_003649E8 */

/* localdecomp:start func_L01_00364C20 */
typedef struct {
    s16 ring;
    s16 seg;
    f32 dist;
    u8 pad8[4];
    s32 fast;
    f32 t;
    f32 rate;
    f32 speed;
    u8 *part;
} Bolt_00364C20;
extern Bolt_00364C20 D_L01_0028CAA0_00364C20[];
extern vu0_v4 D_L01_0028E440[][20];
extern vu0_v4 D_L01_002B3730[];
extern f32 D_L01_001E1AE8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001EAA20;
typedef struct {
    u8 pad0;
    u8 level;
    u8 pad2[0xEE];
} Row_00364C20;
extern Row_00364C20 D_L01_002C5600_00364C20[];
extern u8 *D_L01_00221098_00364C20[];
extern u8 D_001425C0[];
void func_L01_00364180(void);
__asm__(".extern D_L01_001DD788, 4");
__asm__(".extern D_L01_001DD78C, 4");

/* The Suck Cannon's vortex: bends the ten ring centres toward the aim, rebuilds the rings and moves
 * the 200 bolt particles along them. */
void func_L01_00364C20(Moby_003649E8 *moby, vu0_v4 *muzzle_pos) {
    extern void func_0038CE20(vu0_q *, vu0_q *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern void func_0038D890(void *, void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern f32 func_0038CEA8(void *);
    extern f32 func_0038CF38(void *, void *);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D0C8(f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern f32 func_00382C58(f32 *, f32, f32, f32, f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382468(s32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern void func_L01_00404A10(void *, void *);
    extern u8 *func_L01_004669B0(void *, f32, f32, f32, s32, f32, void *, u32, s32);
    extern void func_003CD250(void *);
    extern void func_003C4098(void *, void *, void *, f32);
    vu0_v4 ring_step;
    vu0_v4 fwd;
    M3_003649E8 aim_basis;
    vu0_v4 reach_point;
    vu0_v4 wander_from;
    vu0_v4 wander_to;
    vu0_v4 up;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 base_basis[3];
    vu0_v4 bend_axis;
    vu0_v4 bend;
    vu0_v4 v100;
    vu0_v4 v110;
    vu0_v4 ring_frame[3];
    vu0_v4 v150;
    vu0_v4 v160;
    vu0_v4 v170;
    f32 ring_fraction;
    f32 wander_t;
    f32 overshoot;
    f32 bend_angle;
    f32 wander_angle;
    f32 sprung_angle;
    f32 len;
    f32 bend_length;
    f32 ring_radius;
    f32 size;
    s32 hit_ring;
    s32 a;
    s32 b;
    s32 i;
    s32 j;
    s32 bolt;
    s32 spawn_ring;
    s32 seg;

    func_L01_003649E8(moby, muzzle_pos);
    if ((D_001A4BE0_003649E8.state == 0x1D || D_001A4BE0_003649E8.state == 1) && (D_001A4BE0_003649E8.p25C0->x34 & 1)) {
        aim_basis = D_L01_001E29E0_003649E8;
    } else if (D_001A4BE0_003649E8.x2874 == 1) {
        func_0038CE20((vu0_q *)&aim_basis.r[0], (vu0_q *)&moby->xD0, -1.0f);
        aim_basis.r[1] = moby->xC0;
        aim_basis.r[2] = moby->xE0;
    } else {
        aim_basis = D_001A4BE0_003649E8.m6C0;
    }
    func_0038CF68(&ring_step, &aim_basis.r[0], D_L01_001E1AE4);
    func_0038CF68(&fwd, &aim_basis.r[2], 1.0f);
    D_L01_0028E3A0_003649E8[0] = *muzzle_pos;
    func_0038CF68(&reach_point, &aim_basis.r[0], D_L01_001E1AE4 * 10.0f);
    vec_add_ab(&reach_point, &reach_point, muzzle_pos);
    /* If something blocks the reach of the vortex, the rings beyond the hit fade out. */
    if (func_003D3CB0(muzzle_pos, &reach_point, 0x14, D_001A4BE0_003649E8.p25C0, 0)) {
        hit_ring = func_0038CF38(&D_L01_001EAA20, muzzle_pos) / D_L01_001E1AE4;
        for (a = hit_ring; a < 10; a++) {
            if (D_L01_001E1B10_003649E8[a] > 0x20) {
                D_L01_001E1B10_003649E8[a] = 0x20;
            }
            D_L01_001E1B10_003649E8[a] -= 4;
            if (D_L01_001E1B10_003649E8[a] < 0) {
                D_L01_001E1B10_003649E8[a] = 0;
            }
        }
        for (b = hit_ring - 1; b >= 0; b--) {
            D_L01_001E1B10_003649E8[b] = D_L01_001E1B10_003649E8[b + 1] + 0x20;
        }
    } else {
        D_L01_001E1B10_003649E8[0] += 4;
        for (b = 1; b < 10; b++) {
            D_L01_001E1B10_003649E8[b] = D_L01_001E1B10_003649E8[b - 1] - 0x20;
        }
    }
    func_0038D000(&wander_from, &D_L01_001E1AC0_003649E8, &aim_basis);
    vec_add_ba(&wander_from, &wander_from, &ring_step);
    func_0038D000(&wander_to, &D_L01_001E1AD0_003649E8, &aim_basis);
    vec_add_ab(&wander_to, &wander_to, &ring_step);
    wander_t = (f32)D_L01_001DD788 / 50.0f;
    D_L01_001DD788++;
    ring_step.x = wander_from.x + (wander_to.x - wander_from.x) * wander_t;
    ring_step.y = wander_from.y + (wander_to.y - wander_from.y) * wander_t;
    ring_step.z = wander_from.z + (wander_to.z - wander_from.z) * wander_t;
    if (D_L01_001DD788 >= 50) {
        D_L01_001E1AC0_003649E8 = D_L01_001E1AD0_003649E8;
        func_0038CF68(&up, &aim_basis.r[0], D_L01_001E1AE4);
        *(vu0_q *)&d = 0;
        *(vu0_q *)&e = 0;
        d.z = 0.1f;
        d.w = 1.0f;
        e.x = 1.0f;
        e.w = 1.0f;
        wander_angle = func_0038DAB8(D_L01_001E1AE0, func_003824E0(45.0f, 315.0f) * 0.01745329238474369f);
        func_0038D890(&D_L01_001E1AD0_003649E8, &d, &e, wander_angle);
        D_L01_001E1AE0 = wander_angle;
        D_L01_001DD788 = 0;
    }
    D_L01_001DD78C = func_0038DAB8(D_L01_001DD78C, 0.1f);
    base_basis[2] = up = aim_basis.r[2];
    func_0038CE90(&base_basis[1], &ring_step, &base_basis[2]);
    func_0038CF68(&base_basis[1], &base_basis[1], 1.0f);
    func_0038CE90(&base_basis[0], &base_basis[2], &base_basis[1]);
    for (j = 0; j < 20; j++) {
        func_0038CE20((vu0_q *)&d, (vu0_q *)&D_L01_002B3730[j], 0.1f);
        func_0038D000(&d, &d, base_basis);
        vec_add_ab(&D_L01_0028E440[0][j], &D_L01_0028E3A0_003649E8[0], &d);
    }
    for (i = 1; i < 10; i++) {
        vec_sub_ab(&d, &D_L01_0028E3A0_003649E8[i], &D_L01_0028E3A0_003649E8[i - 1]);
        e = ring_step;
        func_0038CE90(&bend_axis, &e, &d);
        len = func_0038CE68(&d, &e);
        bend_angle = 1.5707963705062866f - func_0038D0C8(len / (func_0038CEA8(&d) * D_L01_001E1AE4));
        sprung_angle = func_00382C58(&D_L01_001E1AE8[i], 0.0f, bend_angle, 0.05999999865889549f, 0.20000000298023224f, 0.0f);
        overshoot = func_0038DB00(bend_angle, sprung_angle);
        if (fabs_asm(overshoot) > 0.3141592741012573f) {
            sprung_angle = func_0038DAB8(sprung_angle, func_0038DB00(overshoot, 0.3141592741012573f));
        }
        func_0038D890(&bend, &d, &bend_axis, sprung_angle);
        func_0038CF68(&v100, &bend, D_L01_001E1AE4);
        func_0038CDF8(&bend, &bend, &v100, 1.0f);
        bend_length = func_0038CEA8(&bend);
        if (bend_length > 2.0f) {
            func_0038CE20((vu0_q *)&bend, (vu0_q *)&bend, 2.0f / bend_length);
        }
        if (i >= 6) {
            func_0038CDF8(&bend, &bend, &d, (f32)i / 10.0f + 0.0f);
        }
        vec_add_ab(&D_L01_0028E3A0_003649E8[i], &D_L01_0028E3A0_003649E8[i - 1], &bend);
        v110 = ring_step;
        if (fabs_asm(ring_step.z) > D_L01_001E1AE4 * 0.75f) {
            ring_frame[2] = up;
            func_0038CE90(&v150, &ring_frame[2], &ring_step);
            vec_sub_ba(&v170, &D_L01_0028E3A0_003649E8[i - 2], &D_L01_0028E3A0_003649E8[i - 1]);
            func_0038CE90(&v160, &ring_frame[2], &v170);
            if (func_0038CE68(&v150, &v160) > 0.0f) {
                func_0038CE20((vu0_q *)&ring_frame[2], (vu0_q *)&ring_frame[2], -1.0f);
            }
        } else {
            ring_frame[2] = aim_basis.r[2];
        }
        func_0038CF68(&ring_frame[0], &v110, 1.0f);
        func_0038CE90(&ring_frame[1], &ring_frame[0], &ring_frame[2]);
        func_0038CF68(&ring_frame[1], &ring_frame[1], 1.0f);
        func_0038CE90(&ring_frame[2], &ring_frame[1], &ring_frame[0]);
        up = ring_frame[2];
        for (j = 0; j < 20; j++) {
            ring_radius = (f32)i * 0.20000000298023224f + 0.10000000149011612f;
            ring_radius += func_0038D0B0(func_0038DAB8(D_L01_001DD78C + (f32)i * 0.699999988079071f, 0.0f)) * 0.10000000149011612f;
            func_0038CE20((vu0_q *)&v150, (vu0_q *)&D_L01_002B3730[j], ring_radius);
            func_0038D000(&v150, &v150, ring_frame);
            vec_add_ab(&D_L01_0028E440[i][j], &D_L01_0028E3A0_003649E8[i], &v150);
        }
        func_0038CF68(&ring_step, &bend, D_L01_001E1AE4);
    }
    func_L01_00404A10(func_L01_00364180, moby);
    {
        s32 upgrade_level;
        u32 color;
        s32 spawn_count;
        u32 tint;
        u8 *particle;
        u8 *q;

        upgrade_level = (D_L01_002C5600_00364C20 + D_001425C0[0x87])->level;
        color = 0x7F7F7F7F;
        if (upgrade_level >= 2) {
            color = 0x7F406080;
        }
        spawn_count = 0;
        for (bolt = 0; bolt < 200; bolt++) {
            if (D_L01_0028CAA0_00364C20[bolt].part == 0 && spawn_count < 5) {
                for (spawn_ring = 9; spawn_ring >= 0 && D_L01_001E1B10_003649E8[spawn_ring] < 0x20; spawn_ring--) {
                }
                if (spawn_ring > 0) {
                    if (spawn_ring >= 2 && func_00382468(10) == 0) {
                        d = D_L01_0028E3A0_003649E8[spawn_ring];
                        qzero(&e);
                        tint = 0x2F7F7F7F;
                        size = func_003824E0(0.09000000357627869f, 0.20999999344348907f) * 210000.0f;
                        if (upgrade_level >= 2) {
                            size = func_003824E0(0.12999999523162842f, 0.25f) * 210000.0f;
                            tint = 0x273538;
                        }
                        particle = func_L01_004669B0(&d, 0.0f, 1.0f, 1.0f, func_00382498(1, 6), size, &e, tint, 0);
                        D_L01_0028CAA0_00364C20[bolt].part = particle;
                        if (particle != 0) {
                            u8 *qa;
                            if (upgrade_level >= 2) {
                                particle[2] = D_L01_00221098_00364C20[0x61][func_00382468(3) + 10];
                                particle[3] = 0x44;
                            } else {
                                particle[2] = D_L01_00221098_00364C20[0x61][3];
                                particle[3] = func_00382468(4) ? 0x48 : 0x44;
                            }
                            qa = particle + 0x20;
                            *(s16 *)(particle + 0xA) = 200;
                            qa[0xA] = 0x2F;
                            *(s32 *)(qa + 4) = 2;
                            qa[0xB] = 200;
                            spawn_count++;
                        }
                        D_L01_0028CAA0_00364C20[bolt].fast = 1;
                        D_L01_0028CAA0_00364C20[bolt].ring = spawn_ring;
                        D_L01_0028CAA0_00364C20[bolt].dist = 0.0f;
                        D_L01_0028CAA0_00364C20[bolt].t = 0.0f;
                        D_L01_0028CAA0_00364C20[bolt].seg = func_00382468(20);
                        D_L01_0028CAA0_00364C20[bolt].rate = func_003824E0(0.20000000298023224f, 0.5f);
                        D_L01_0028CAA0_00364C20[bolt].speed = func_003824E0(0.5f, 0.8999999761581421f);
                    } else {
                        d = D_L01_0028E3A0_003649E8[spawn_ring];
                        qzero(&e);
                        particle = func_L01_004669B0(&d, 0.0f, 1.0f, 1.0f, 6, func_003824E0(90000.0f, 270000.0f), &e, color, 0);
                        D_L01_0028CAA0_00364C20[bolt].part = particle;
                        if (particle != 0) {
                            particle[3] = func_00382468(4) ? 0x48 : 0x44;
                            *(s16 *)(particle + 0xA) = 200;
                            q = particle + 0x20;
                            *(s32 *)(q + 4) = 2;
                            q[0xA] = 0x1A;
                            q[0xB] = 200;
                            spawn_count++;
                        }
                        D_L01_0028CAA0_00364C20[bolt].ring = spawn_ring;
                        D_L01_0028CAA0_00364C20[bolt].dist = 0.0f;
                        D_L01_0028CAA0_00364C20[bolt].t = 0.0f;
                        D_L01_0028CAA0_00364C20[bolt].seg = func_00382468(20);
                        D_L01_0028CAA0_00364C20[bolt].rate = func_003824E0(0.10000000149011612f, 0.30000001192092896f);
                        D_L01_0028CAA0_00364C20[bolt].speed = func_003824E0(0.10000000149011612f, 0.4000000059604645f);
                    }
                }
            }
            if (D_L01_0028CAA0_00364C20[bolt].part != 0) {
                vec_sub_ba(&d, &D_L01_0028E3A0_003649E8[D_L01_0028CAA0_00364C20[bolt].ring - 1], &D_L01_0028E3A0_003649E8[D_L01_0028CAA0_00364C20[bolt].ring]);
                len = func_0038CEA8(&d);
                D_L01_0028CAA0_00364C20[bolt].dist += D_L01_0028CAA0_00364C20[bolt].speed;
                *(s16 *)(D_L01_0028CAA0_00364C20[bolt].part + 0xA) = 200;
                if (D_L01_0028CAA0_00364C20[bolt].dist > len) {
                    if (--D_L01_0028CAA0_00364C20[bolt].ring <= 0) {
                        func_003CD250(D_L01_0028CAA0_00364C20[bolt].part);
                        D_L01_0028CAA0_00364C20[bolt].part = 0;
                        D_L01_0028CAA0_00364C20[bolt].fast = 0;
                    } else {
                        D_L01_0028CAA0_00364C20[bolt].dist -= len;
                        vec_sub_ba(&d, &D_L01_0028E3A0_003649E8[D_L01_0028CAA0_00364C20[bolt].ring - 1], &D_L01_0028E3A0_003649E8[D_L01_0028CAA0_00364C20[bolt].ring]);
                        len = func_0038CEA8(&d);
                    }
                }
                if (D_L01_0028CAA0_00364C20[bolt].part != 0) {
                    ring_fraction = D_L01_0028CAA0_00364C20[bolt].dist / len;
                    if (D_L01_0028CAA0_00364C20[bolt].ring == 2) {
                        *(s16 *)(D_L01_0028CAA0_00364C20[bolt].part + 0xA) = 100;
                    } else if (D_L01_0028CAA0_00364C20[bolt].ring < 2) {
                        *(s16 *)(D_L01_0028CAA0_00364C20[bolt].part + 0xA) = (1.0f - ring_fraction) * 100.0f;
                        if (*(s16 *)(D_L01_0028CAA0_00364C20[bolt].part + 0xA) < 0x3D) {
                            *(s16 *)(D_L01_0028CAA0_00364C20[bolt].part + 0xA) = 0x3C;
                        }
                    }
                    if (D_L01_0028CAA0_00364C20[bolt].ring == 1) {
                        vec_sub_ba(&e, muzzle_pos, D_L01_0028CAA0_00364C20[bolt].part + 0x10);
                        func_0038CF68(&e, &e, D_L01_0028CAA0_00364C20[bolt].speed);
                        vec_add_ba(D_L01_0028CAA0_00364C20[bolt].part + 0x10, D_L01_0028CAA0_00364C20[bolt].part + 0x10, &e);
                        *(f32 *)(D_L01_0028CAA0_00364C20[bolt].part + 0xC) *= 0.9399999976158142f;
                    } else {
                        func_0038CE20((vu0_q *)&d, (vu0_q *)&d, ring_fraction);
                        vec_add_ba(D_L01_0028CAA0_00364C20[bolt].part + 0x10, &D_L01_0028E3A0_003649E8[D_L01_0028CAA0_00364C20[bolt].ring], &d);
                        seg = D_L01_0028CAA0_00364C20[bolt].seg;
                        vec_sub_ba(&e, &D_L01_0028E440[D_L01_0028CAA0_00364C20[bolt].ring][seg], &D_L01_0028E3A0_003649E8[D_L01_0028CAA0_00364C20[bolt].ring]);
                        vec_sub_ba(&bend_axis, &D_L01_0028E440[D_L01_0028CAA0_00364C20[bolt].ring - 1][seg], &D_L01_0028E3A0_003649E8[D_L01_0028CAA0_00364C20[bolt].ring - 1]);
                        func_003C4098(&bend, &e, &bend_axis, ring_fraction);
                        seg = (seg + 19) % 20;
                        vec_sub_ba(&v100, &D_L01_0028E440[D_L01_0028CAA0_00364C20[bolt].ring][seg], &D_L01_0028E3A0_003649E8[D_L01_0028CAA0_00364C20[bolt].ring]);
                        vec_sub_ba(&v110, &D_L01_0028E440[D_L01_0028CAA0_00364C20[bolt].ring - 1][seg], &D_L01_0028E3A0_003649E8[D_L01_0028CAA0_00364C20[bolt].ring - 1]);
                        func_003C4098(&ring_frame[0], &v100, &v110, ring_fraction);
                        func_003C4098(&bend, &bend, &ring_frame[0], D_L01_0028CAA0_00364C20[bolt].t);
                        D_L01_0028CAA0_00364C20[bolt].t += D_L01_0028CAA0_00364C20[bolt].rate;
                        if (D_L01_0028CAA0_00364C20[bolt].t >= 1.0f) {
                            D_L01_0028CAA0_00364C20[bolt].t -= 1.0f;
                            D_L01_0028CAA0_00364C20[bolt].seg = seg;
                        }
                        if (D_L01_0028CAA0_00364C20[bolt].fast != 0) {
                            func_0038CE20((vu0_q *)&bend, (vu0_q *)&bend, 2.0f);
                        }
                        vec_add_ba(D_L01_0028CAA0_00364C20[bolt].part + 0x10, D_L01_0028CAA0_00364C20[bolt].part + 0x10, &bend);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00364C20 */

/* localdecomp:start func_L01_00365E28 */
typedef int s128_365E28 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_365E28;
typedef struct { f32 x, y, z; } V3_365E28;
typedef struct { f32 u, v; } Uv_365E28;
extern V3_365E28 D_L01_0028F1B0[];
extern s32 D_L01_0028F3A8[];
extern Uv_365E28 D_L01_0028F450[];
extern s32 func_003A9440(s32 a, unsigned long b);
/* GetEffectTex returns the whole 64-bit TEX0, but this caller was compiled against a 32-bit
   declaration: a long one moves the register allocation of the two table addresses below. The
   value still reaches func_003A9440 whole in $v0; a native build must keep all 64 bits itself. */
extern s32 func_00389598(s32 a);
extern void func_0038C750(void);
extern f32 func_0038DB48(f32 a);
extern f32 func_0038D098(f32 a);
extern void func_00382760(V4_365E28 *v, f32 a, f32 b, f32 c);
extern void func_0038D028(void *a, void *b, void *c);
extern void func_003D3A24(s32 n, void *a, void *b, void *c, s32 d);

/* suck_arc_strip_draw: one Suck Cannon vortex arc: a strip of 21 pairs of points on a ball, drawn
   in an effect texture; the pair's two points sit at the two latitudes */
void func_L01_00365E28(s128_365E28 *matrix, f32 span, f32 from_lat, f32 to_lat, s32 texture, f32 unused_f, s32 colour, s32 added) {
    V4_365E28 local_point;
    V4_365E28 world_point;
    f32 step, longitude, u, degrees_to_radians, segment_count;
    s32 i, column;

    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260UL);
    func_003A9440(0x47, 0x513F1);
    func_003A9440(6, func_00389598(texture));
    if (added != 0) {
        func_003A9440(0x42, 0x8000000048UL);
    } else {
        func_003A9440(0x42, 0x8000000041UL);
    }
    degrees_to_radians = 0.0174532924f;
    func_0038C750();
    segment_count = 20.0f;
    step = span * degrees_to_radians / segment_count;
    for (i = 0; i < 42; i += 2) {
        column = i / 2;
        longitude = func_0038DB48((f32)column * step);
        func_0038D098(longitude);
        u = (f32)column / segment_count;
        D_L01_0028F3A8[i] = colour;
        D_L01_0028F3A8[i + 1] = colour;
        D_L01_0028F450[i].u = u;
        D_L01_0028F450[i].v = 0.0f;
        D_L01_0028F450[i + 1].u = u;
        D_L01_0028F450[i + 1].v = 1.0f;
        func_00382760(&local_point, 1.0f, longitude, from_lat * degrees_to_radians);
        local_point.w = 1.0f;
        func_0038D028(&world_point, &local_point, matrix);
        D_L01_0028F1B0[i].x = world_point.x;
        D_L01_0028F1B0[i].y = world_point.y;
        D_L01_0028F1B0[i].z = world_point.z;
        func_00382760(&local_point, 1.0f, longitude, to_lat * degrees_to_radians);
        local_point.w = 1.0f;
        func_0038D028(&world_point, &local_point, matrix);
        D_L01_0028F1B0[i + 1].x = world_point.x;
        D_L01_0028F1B0[i + 1].y = world_point.y;
        D_L01_0028F1B0[i + 1].z = world_point.z;
    }
    func_003D3A24(0x2A, D_L01_0028F1B0, D_L01_0028F3A8, D_L01_0028F450, 1);
}
/* localdecomp:end func_L01_00365E28 */

/* localdecomp:start func_L01_003660B0 */
/* s128, S_38C110v and func_0038D328 are declared above, with func_L01_00364180. */
extern void func_0038D640(s128 *, void *, s128 *);
extern void func_0038CE20(s128 *, s128 *, f32);
extern void func_L01_00365E28(s128 *, f32, f32, f32, s32, f32, s32, s32);

/* Draws one Suck Cannon vortex arc around a ring: builds a ball at `center`, in the ring's
   orientation turned by `angle` and scaled to `radius`, and draws a strip of `span` degrees
   between the two latitudes on it. */
void func_L01_003660B0(S_38C110v *center, void *ring_basis, f32 angle, f32 radius, f32 from_latitude, f32 to_latitude, s32 texture, f32 unused_value, s32 color, f32 span) {
    S_38C110v angles;
    s128 turn_matrix[4];
    s128 ball_matrix[4];

    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = angle;
    angles.w = 1.0f;
    func_0038D328(turn_matrix, &angles);
    func_0038D640(ball_matrix, ring_basis, turn_matrix);
    func_0038CE20(&ball_matrix[0], &ball_matrix[0], radius);
    func_0038CE20(&ball_matrix[1], &ball_matrix[1], radius);
    func_0038CE20(&ball_matrix[2], &ball_matrix[2], radius);
    *(S_38C110v *)&ball_matrix[3] = *center;
    func_L01_00365E28(ball_matrix, span, from_latitude, to_latitude, texture, unused_value, color, 1);
}
/* localdecomp:end func_L01_003660B0 */

/* localdecomp:start func_L01_003661D8 */
extern s16 D_L01_001E1B10;
extern void func_L01_00364180();
extern void func_L01_00404808(void *, void *);
/* Fades the Suck Cannon vortex out: while the first ring is still visible, caps every ring's
   alpha counter at 64, lowers it by 8 and keeps the tube drawing. */
void func_L01_003661D8(void *moby) {
    s32 i;
    if (D_L01_001E1B10 > 0) {
        for (i = 0; i < 10; i++) {
            if ((&D_L01_001E1B10)[i] > 64) {
                (&D_L01_001E1B10)[i] = 64;
            }
            (&D_L01_001E1B10)[i] -= 8;
        }
        func_L01_00404808(func_L01_00364180, moby);
    }
}
/* localdecomp:end func_L01_003661D8 */

/* localdecomp:start func_L01_00366240 */
#include "vu0.h"
typedef struct {
    s16 ring;
    s16 pad2;
    f32 distance;
    u8 pad8[4];
    s32 fast;
    u8 pad10[12];
    u8 *particle;
} Rope_00366240;
extern f32 D_L01_001DD784;
extern s32 D_L01_001DD778;
extern s32 D_L01_001DD7DC;
extern s32 D_L01_001DD774;
extern Rope_00366240 D_L01_0028CAA0[];
extern vu0_v4 D_L01_0028E390[];
__asm__(".extern D_L01_001DD784, 4");
__asm__(".extern D_L01_001DD778, 4");
__asm__(".extern D_L01_001DD774, 4");
__asm__(".extern D_L01_001DD7DC, 4");
/* Ends the suction: releases all 200 bolt particles with a velocity along and away from the
   rope, shortens their life, flags the vortex to restart from scratch and fades the tube. */
void func_L01_00366240(void *moby) {
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68_00366240(void *, void *, f32);
    extern void func_0038CE20(s128 *, s128 *, f32);
    extern void func_L01_003661D8(void *);
    vu0_v4 along, rope_point, drift;
    s32 i;
    u8 *particle;
    f32 length;
    D_L01_001DD784 *= 0.5f;
    D_L01_001DD7DC = 0;
    D_L01_001DD774 = 1;
    D_L01_001DD778 = 1;
    for (i = 0; i < 200; i++) {
        particle = D_L01_0028CAA0[i].particle;
        if (particle != 0) {
            D_L01_0028CAA0[i].particle = 0;
            vec_sub_ba(&along, &D_L01_0028E390[D_L01_0028CAA0[i].ring], &D_L01_0028E390[D_L01_0028CAA0[i].ring + 1]);
            length = func_0038CEA8(&along);
            func_0038CE20((s128 *)&along, (s128 *)&along, D_L01_0028CAA0[i].distance / length);
            vec_add_ba(&rope_point, &D_L01_0028E390[D_L01_0028CAA0[i].ring + 1], &along);
            vec_sub_ba(&drift, particle + 0x10, &rope_point);
            func_0038CF68_00366240(&drift, &drift, 0.03f);
            func_0038CE20((s128 *)&along, (s128 *)&along, 0.1f / length);
            vec_add_ab(particle + 0x30, &drift, &along);
            if (D_L01_0028CAA0[i].fast != 0) *(s16 *)(particle + 0xA) = 10;
            else *(s16 *)(particle + 0xA) = 70;
            D_L01_0028CAA0[i].fast = 0;
        }
    }
    func_L01_003661D8(moby);
}
/* localdecomp:end func_L01_00366240 */

LINKER_REMNANT("asm/levels", func_L01_003663F0);

/* localdecomp:start func_L01_00366400 */
/* The sound-slot checks: slot handles live in the player at 0x27D4-0x27DC; a handle is valid while
   its 128-byte slot (D_001A30B0) still names this moby as owner and is active. */
typedef int Q_00366400 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x1224];
    s32 x1224;
    u8 pad1228[0x25C0 - 0x1228];
    u8 *x25C0;
    s32 x25C4;
    u8 pad25C8[0x27D4 - 0x25C8];
    s32 x27D4;
    s32 x27D8;
    s32 x27DC;
} Hero_00366400;
extern Hero_00366400 D_001A4BE0_00366400;
extern u8 D_001A30B0[];
extern u8 *D_L01_001E1CC4;
extern s32 D_L01_001E1CC0, D_L01_001E1CC8, D_L01_001E1CCC, D_L01_001E1CD0, D_L01_001E1CD4, D_L01_001E1D00;
extern s32 D_L01_001E1B60[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1B70[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1B80_00366400, 16");
extern s32 D_L01_001E1B80_00366400[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1C20, D_L01_001E1C28, D_L01_001E1C68;
extern s32 D_L01_001E1C24, D_L01_001E1C60, D_L01_001E1C6C;
extern u8 D_L01_001E1C70_00366400[] __attribute__((section(".sdata")));
extern u8 D_L01_001E1C74_00366400[] __attribute__((section(".sdata")));
extern u8 D_L01_001E1C80_00366400[] __attribute__((section(".sdata")));
extern Q_00366400 D_L01_001E1CE0_00366400 __attribute__((section(".sdata")));
extern Q_00366400 D_L01_001E1CF0_00366400 __attribute__((section(".sdata")));
static __inline__ u8 *slot_00366400(s32 idx) {
    return D_001A30B0 + (idx << 7);
}
extern void func_003A4F28(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && *(u8 **)(slot_00366400(h) + 0xDC) == (self) && slot_00366400(h)[0xD0] != 0) { \
        func_003A4F28(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || *(u8 **)(slot_00366400(h) + 0xDC) != (self) || slot_00366400(h)[0xD0] == 0)
/* Per-frame update of what is probably the Refractor gadget: keeps its sounds playing, runs the
   unfold, active and fold states that grow and shrink its sphere, then updates the spinning
   part, muzzle, sphere, reflected beam and glow and queues the draw callback. Hero states 0x17
   to 0x1A fold it; item mode 3 or hero state 0x74 shuts it off. */
void func_L01_00366400(u8 *moby) {
    extern void *func_L01_0043B568(s32, s32, s32);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_004450F0(void *, s32, s32);
    extern s32 func_0038CAD0(void *);
    extern void func_L01_00366E48(void *, void *, void *, void *, s32);
    extern void func_L01_00366EA8(void *, void *, void *, s32, s32);
    extern void func_L01_00366DE0(void);
    extern void func_L01_00366BE0(void *);
    extern void func_L01_00366CD0(void);
    extern void func_L01_00367780(void *);
    extern void func_L01_00367EE0(void *);
    extern void func_L01_00368B30(void);
    extern void func_L01_00404A10(void *, void *);
    s32 i;

    if (D_001A4BE0_00366400.x1224 == 3 || D_001A4BE0_00366400.x25C4 == 0x74) {
        if (D_L01_001E1CC4 != 0) {
            void **vt = (void **)func_L01_0043B568(0x1860, 0, 8);
            ((void (*)(void *, void *, s32))vt[1])(D_L01_001E1CC4, moby, 0);
            D_L01_001E1CC4 = 0;
        }
        slot_free_00366400(moby, D_001A4BE0_00366400.x27D4);
        slot_free_00366400(moby, D_001A4BE0_00366400.x27D8);
        slot_free_00366400(moby, D_001A4BE0_00366400.x27DC);
        return;
    }
    if (slot_bad_00366400(moby, D_001A4BE0_00366400.x27D4)) {
        D_001A4BE0_00366400.x27D4 = func_003A52A0(1, 4, moby);
    }
    switch (moby[0x20]) {
    case 0:
        {
            s32 slot;
            for (slot = 0; slot < 4; slot++) {
                D_L01_001E1B60[slot] = 0;
                D_L01_001E1B70[slot] = -1;
                D_L01_001E1B80_00366400[slot] = 0;
            }
        }
        D_L01_001E1C28 = 0.75f;
        D_L01_001E1C68 = 1.0f;
        D_L01_001E1C20 = 0.0f;
        D_L01_001E1C24 = 0;
        D_L01_001E1C60 = 0;
        func_L01_00366E48(moby, D_L01_001E1C70_00366400, D_L01_001E1C74_00366400, D_L01_001E1C80_00366400, 0);
        D_L01_001E1CC0 = 0;
        D_L01_001E1CC4 = 0;
        D_L01_001E1CC8 = 0;
        D_L01_001E1CCC = 0;
        D_L01_001E1CD0 = 0;
        D_L01_001E1CD4 = 0;
        D_L01_001E1D00 = 0;
        D_L01_001E1CE0_00366400 = *(Q_00366400 *)(moby + 0x10);
        D_L01_001E1CF0_00366400 = *(Q_00366400 *)(moby + 0x10);
        D_L01_001E1C6C = 12;
        func_003A52A0(0, 0, moby);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_0038CAD0(&D_L01_001E1C6C) != 0) {
            func_L01_004450F0(moby, 2, -1);
        } else {
            if ((u32)(D_001A4BE0_00366400.x25C4 - 0x17) >= 4) {
                return;
            }
            func_L01_004450F0(moby, 5, -1);
            return;
        }
        break;
    case 2:
        if ((u32)(D_001A4BE0_00366400.x25C4 - 0x17) < 4) {
            func_L01_004450F0(moby, 4, -1);
        } else {
            if (D_L01_001E1C28 < 1.2000000476837158f) {
                D_L01_001E1C28 += 0.03999999910593033f;
                if (1.2000000476837158f < D_L01_001E1C28) {
                    D_L01_001E1C28 = 1.2000000476837158f;
                }
            }
            if (D_L01_001E1C68 < 14.0f) {
                D_L01_001E1C68 += 0.48000001907348633f;
                if (14.0f < D_L01_001E1C68) {
                    D_L01_001E1C68 = 14.0f;
                }
            }
            if (D_L01_001E1C28 == 1.2000000476837158f && D_L01_001E1C68 == 14.0f) {
                func_L01_004450F0(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (D_L01_001E1D00 == 1) {
            if (slot_bad_00366400(moby, D_001A4BE0_00366400.x27D8)) {
                D_001A4BE0_00366400.x27D8 = func_003A52A0(2, 4, moby);
            }
        } else {
            slot_free_00366400(moby, D_001A4BE0_00366400.x27D8);
        }
        for (i = 0; i < 4; i++) {
            if (D_L01_001E1B80_00366400[i] != 0) {
                break;
            }
        }
        if (i < 4) {
            if (slot_bad_00366400(moby, D_001A4BE0_00366400.x27DC)) {
                D_001A4BE0_00366400.x27DC = func_003A52A0(3, 4, moby);
            }
        } else {
            slot_free_00366400(moby, D_001A4BE0_00366400.x27DC);
        }
        if ((u32)(D_001A4BE0_00366400.x25C4 - 0x17) < 4) {
            func_L01_004450F0(moby, 4, -1);
            D_L01_001E1C68 -= 0.8400000333786011f;
            if (D_L01_001E1C68 < 1.0f) {
                D_L01_001E1C68 = 1.0f;
                D_L01_001E1C28 = 0.75f;
                func_L01_004450F0(moby, 5, -1);
            }
        }
        break;
    case 4:
        D_L01_001E1C68 -= 0.8400000333786011f;
        if (D_L01_001E1C68 < 1.0f) {
            D_L01_001E1C68 = 1.0f;
            D_L01_001E1C28 = 0.75f;
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 5:
        slot_free_00366400(moby, D_001A4BE0_00366400.x27D4);
        slot_free_00366400(moby, D_001A4BE0_00366400.x27D8);
        slot_free_00366400(moby, D_001A4BE0_00366400.x27DC);
        if ((u32)(D_001A4BE0_00366400.x25C4 - 0x17) < 4) {
            return;
        }
        D_L01_001E1C6C = 12;
        func_L01_004450F0(moby, 1, -1);
        break;
    default:
        break;
    }
    func_0038CAD0(&D_L01_001E1CC0);
    {
        s32 spin_up = D_L01_001E1C20 > 0.0f;
        func_L01_00366EA8(D_L01_001E1C70_00366400, D_L01_001E1C74_00366400, D_L01_001E1C80_00366400, 1, spin_up);
    }
    func_L01_00366DE0();
    func_L01_00366BE0(moby);
    func_L01_00366CD0();
    func_L01_00367780(moby);
    func_L01_00367EE0(moby);
    func_L01_00404A10(func_L01_00368B30, D_001A4BE0_00366400.x25C0);
}
/* localdecomp:end func_L01_00366400 */

/* localdecomp:start func_L01_00366BE0 */
#include "vu0.h"
extern vu0_v4 D_L01_001E1C40_00366BE0[1] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1C50_00366BE0[1] __attribute__((section(".sdata")));
typedef struct { u8 pad0[0x80]; vu0_v4 v80; u8 pad1[0x25C0 - 0x90]; u8 *object; } State_00366BE0;
extern State_00366BE0 D_001A4BE0_00366BE0;
/* Stores the muzzle point and direction from the gadget's joint 0. If that point is more than 5
   units from the hero, uses a point 1.5 along the up row of the hero's moby and that moby's
   +0xC0 row instead. */
void func_L01_00366BE0(u8 *moby) {
    extern void func_0038D308(void *, void *);
    extern void func_003C2EC0(void *, s32, void *);
    extern f32 func_0038CF00(void *, void *);
    vu0_v4 joint_matrix[4];
    vu0_q row, negated_row, c;
    func_0038D308(moby + 0xC0, moby + 0xF0);
    func_003C2EC0(moby, 0, joint_matrix);
    D_L01_001E1C40_00366BE0[0] = joint_matrix[3];
    __asm__("lqc2 %0, %1" : "=j"(row) : "m"(joint_matrix[1]));
    __asm__("vsub.xyz %0, vf0, %1" : "=j"(negated_row) : "j"(row));
    __asm__("sqc2 %1, %0" : "=m"(D_L01_001E1C50_00366BE0[0]) : "j"(negated_row));
    if (func_0038CF00(D_L01_001E1C40_00366BE0, &D_001A4BE0_00366BE0.v80) > 5.0f) {
        func_0038CE20((s128 *)D_L01_001E1C40_00366BE0, (s128 *)(D_001A4BE0_00366BE0.object + 0xE0), 1.5f);
        vec_add_ab(D_L01_001E1C40_00366BE0, D_L01_001E1C40_00366BE0, &D_001A4BE0_00366BE0.v80);
        D_L01_001E1C50_00366BE0[0] = *(vu0_v4 *)(D_001A4BE0_00366BE0.object + 0xC0);
    }
}
/* localdecomp:end func_L01_00366BE0 */

/* localdecomp:start func_L01_00366CD0 */
extern s128 D_001A4C60;
extern f32 D_L01_001E1C64;
extern s128 D_L01_001E1C30_00366CD0 __attribute__((section(".sdata")));
extern s128 D_L01_001E1C40 __attribute__((section(".sdata")));
extern s128 D_L01_001E1C50 __attribute__((section(".sdata")));
/* Places the center of the gadget's sphere half a unit up from the hero, then pulls it toward
   the muzzle point. While the blend value is above 0 it pulls further and shifts it back against
   the muzzle direction. */
void func_L01_00366CD0(void) {
    extern void func_L01_004C7D98(s128 *, s128 *);
    extern void func_0038CDF8(s128 *, s128 *, s128 *, f32);
    s128 up, offset;
    func_L01_004C7D98(&D_001A4C60, &up);
    func_0038CE20(&D_L01_001E1C30_00366CD0, &up, 0.5f);
    vec_add_ab(&D_L01_001E1C30_00366CD0, &D_L01_001E1C30_00366CD0, &D_001A4C60);
    if (D_L01_001E1C64 > 0.0f) {
        func_0038CDF8(&D_L01_001E1C30_00366CD0, &D_L01_001E1C30_00366CD0, &D_L01_001E1C40, D_L01_001E1C64 * 0.4f + 0.4f);
        func_0038CE20(&offset, &D_L01_001E1C50, D_L01_001E1C64 * -0.55f);
        vec_add_ab(&D_L01_001E1C30_00366CD0, &offset, &D_L01_001E1C30_00366CD0);
    } else {
        func_0038CDF8(&D_L01_001E1C30_00366CD0, &D_L01_001E1C30_00366CD0, &D_L01_001E1C40, 0.4f);
    }
}
/* localdecomp:end func_L01_00366CD0 */

/* localdecomp:start func_L01_00366DE0 */
extern s32 D_001A71A4[];
extern s32 D_L01_001E1C60;
extern f32 D_L01_001E1C64;

/* Moves a 0 to 33 frame counter up while D_001A71A4 is 1 and down otherwise, and stores it as a
   0 to 1 blend value. */
void func_L01_00366DE0(void) {
    s32 raised;
    s32 lowered;

    if (D_001A71A4[0] == 1) {
        raised = D_L01_001E1C60 + 1;
        D_L01_001E1C60 = raised;
        if (raised >= 0x22) {
            D_L01_001E1C60 = 0x21;
        }
    } else {
        lowered = D_L01_001E1C60 - 1;
        D_L01_001E1C60 = lowered;
        if (lowered < 0) {
            D_L01_001E1C60 = 0;
        }
    }
    D_L01_001E1C64 = (f32) D_L01_001E1C60 / 33.0f;
}
/* localdecomp:end func_L01_00366DE0 */

/* localdecomp:start func_L01_00366E48 */
extern void func_0038CB78(void *, s32, s32);
extern void func_L01_0043A430(s32, s32, void *);
/* Resets the spinning part: zeroes its speed and angle, clears its 64-byte joint modifier and
   attaches it to the moby's joint. */
void func_L01_00366E48(s32 moby, s32 *speed, s32 *angle, void *joint_mod, s32 joint) {
    *speed = 0;
    *angle = 0;
    func_0038CB78(joint_mod, 0, 64);
    func_L01_0043A430(moby, joint, joint_mod);
}
/* localdecomp:end func_L01_00366E48 */

/* localdecomp:start func_L01_00366EA8 */
/* Spins the gadget's moving part: ramps the speed up to 1 while active and otherwise settles it
   at 0.1, advances the angle and writes the rotation quaternion about axis `index` into the
   joint modifier. */
void func_L01_00366EA8(f32 *speed, f32 *angle, f32 *joint_mod, s32 index, s32 active) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D098(f32);
    if (active) {
        *speed += 0.05400000512599945f;
        if (*speed > 1.0f) *speed = 1.0f;
    } else {
        if (*speed < 0.1f) {
            *speed += 0.012f;
            if (*speed > 0.1f) *speed = 0.1f;
        } else {
            *speed -= 0.007200000341981649f;
            if (*speed < 0.1f) *speed = 0.1f;
        }
    }
    *angle = func_0038DAB8(*angle, *speed * 0.37699115f);
    joint_mod[index + 4] = func_0038D0B0(*angle * 0.5f);
    joint_mod[7] = func_0038D098(*angle * 0.5f);
}
/* localdecomp:end func_L01_00366EA8 */

/* localdecomp:start func_L01_00366FC8 */
typedef struct {
    u8 pad[0x1200];
    u8 *p1200;
    u8 pad2[0x24];
    s32 mode1228;
} State_00366240;

extern State_00366240 D_001A4BE0;

/* Returns 1 when the hero's item mode is 18 and the held moby exists and is not in state 1 or 5,
   which is when the gadget's sphere is in play. */
s32 func_L01_00366FC8(void) {
    State_00366240 *hero = &D_001A4BE0;
    if (hero->mode1228 != 18 || hero->p1200 == 0 || hero->p1200[32] == 1 || hero->p1200[32] == 5) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_00366FC8 */

/* localdecomp:start func_L01_00367018 */
extern s128 D_L01_001E1C30[1] __attribute__((section(".sdata")));
extern f32 D_L01_001E1C28;
/* When the gadget is deployed, returns 1 and writes its sphere's center and radius; otherwise
   returns 0. */
s32 func_L01_00367018(s128 *center, f32 *radius) {
    extern s32 func_L01_00366FC8(void);
    if (!func_L01_00366FC8()) return 0;
    *center = D_L01_001E1C30[0];
    *radius = D_L01_001E1C28;
    return 1;
}
/* localdecomp:end func_L01_00367018 */

LINKER_REMNANT("asm/levels", func_L01_00367078);

/* localdecomp:start func_L01_00367080 */
#include "vu0.h"
static __inline__ void sub_00367080(s128 *d, s128 *a, s128 *b) {
    vec_sub_ba(d, a, b);
}
static __inline__ void add_00367080(s128 *d, s128 *a, s128 *b) {
    vec_add_ab(d, a, b);
}
/* Clips a beam segment against the gadget's sphere. Returns 0 if it misses; otherwise bit 0
   means the segment starts before the sphere and bit 1 that it ends beyond it, with the entry
   point in the first output and the exit point in the second (copied to the first too when only
   bit 1 is set). */
s32 func_L01_00367080(s128 *start, s128 *end, s128 *entry_point, s128 *exit_point) {
    extern s32 func_L01_00367018(s128 *, f32 *);
    extern void func_L01_00446630(s128 *, s128 *, s128 *, s128 *);
    extern f32 func_L01_0040E548_00367080(s128 *, s128 *);
    extern f32 func_0038D0C8(f32);
    extern f32 func_0038D098(f32);
    extern void func_0038CF68_00367080(s128 *, s128 *, f32);
    extern f32 func_0038CE68(s128 *, s128 *);
    struct { s128 plane, direction, center; f32 radius; } local;
    f32 distance, half_chord, start_along, end_along, closest_along;
    s32 sides;
    if (!func_L01_00367018(&local.plane, &local.radius)) return 0;
    local.radius += -0.07f;
    func_L01_00446630(&local.center, start, end, &local.plane);
    distance = func_L01_0040E548_00367080(&local.center, &local.plane);
    if (distance > local.radius) return 0;
    half_chord = func_0038D098(func_0038D0C8(distance / local.radius)) * local.radius;
    sides = 0;
    sub_00367080(&local.direction, end, start);
    func_0038CF68_00367080(&local.direction, &local.direction, 1.0f);
    start_along = func_0038CE68(&local.direction, start);
    end_along = func_0038CE68(&local.direction, end);
    closest_along = func_0038CE68(&local.direction, &local.center);
    if (start_along < closest_along - half_chord) {
        func_0038CE20(entry_point, &local.direction, -half_chord);
        sides = 1;
        add_00367080(entry_point, entry_point, &local.center);
    }
    if (closest_along + half_chord < end_along) {
        func_0038CE20(exit_point, &local.direction, half_chord);
        add_00367080(exit_point, exit_point, &local.center);
        if ((sides ^ 1) & 1) *entry_point = *exit_point;
        sides |= 2;
    }
    return sides;
}
/* localdecomp:end func_L01_00367080 */

/* localdecomp:start func_L01_00367260 */
#include "vu0.h"
extern s32 D_L01_001E1B60[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1B70[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1B80[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1B90[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1BD0[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1C10[] __attribute__((section(".sdata")));
/* Adds or refreshes one of the four beams hitting the sphere, identified by source and beam
   index, with its hit point, direction, style (1 to 6) and color (-1 for the default). Style 0
   removes every beam of that source. */
void func_L01_00367260(s32 source, s32 beam_index, s32 style, vu0_v4 *start, vu0_v4 *hit_point, s32 color) {
    extern void func_0038CF68_00367260(void *, void *, f32);
    s32 i;
    if (style == 0) {
        for (i = 0; i < 4; i++) {
            if (source == D_L01_001E1B60[i]) D_L01_001E1B80[i] = 0;
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        if (source == D_L01_001E1B60[i] && beam_index == D_L01_001E1B70[i]) {
            D_L01_001E1B60[i] = source;
            D_L01_001E1B70[i] = beam_index;
            D_L01_001E1B80[i] = style;
            D_L01_001E1C10[i] = color;
            D_L01_001E1B90[i] = *hit_point;
            vec_sub_ab(&D_L01_001E1BD0[i], hit_point, start);
            func_0038CF68_00367260(&D_L01_001E1BD0[i], &D_L01_001E1BD0[i], 1.0f);
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_L01_001E1B80[i] == 0) {
            D_L01_001E1B60[i] = source;
            D_L01_001E1B70[i] = beam_index;
            D_L01_001E1B80[i] = style;
            D_L01_001E1C10[i] = color;
            D_L01_001E1B90[i] = *hit_point;
            vec_sub_ab(&D_L01_001E1BD0[i], hit_point, start);
            func_0038CF68_00367260(&D_L01_001E1BD0[i], &D_L01_001E1BD0[i], 1.0f);
            return;
        }
    }
}
/* localdecomp:end func_L01_00367260 */

/* localdecomp:start func_L01_00367430 */
extern s32 D_L01_001E1C24;
extern s32 D_L01_001E1CD4;
extern s32 D_L01_001DFB40;
extern f32 D_L01_001E1C20;
extern s32 D_L01_001E1CD0;
extern s32 D_001D545C;
extern f32 D_L01_002B3870[];
/* Lets a laser source feed the gadget so that it sends a beam back out: records the source and
   power, keeping the stronger one within a frame, for 8 frames. Power above 2 also widens the
   outgoing beam. A power of 0 or less only cancels the current source's own feed. */
void func_L01_00367430(s32 source, f32 power) {
    if (power <= 0.0f && source != D_L01_001E1C24) return;
    if (power < D_L01_001E1C20 && D_L01_001E1CD4 == D_L01_001DFB40) return;
    D_L01_001E1C24 = source;
    D_L01_001E1CD0 = 8;
    D_L01_001E1CD4 = D_L01_001DFB40;
    D_L01_001E1C20 = power;
    if (power > 2.0f) {
        if (D_001D545C == 16) D_L01_002B3870[5] = 0.08f;
        else D_L01_002B3870[5] = (power - 2.0f) * 0.05f + 0.08f;
        if (D_L01_002B3870[5] > 1.0f) D_L01_002B3870[5] = 1.0f;
        D_L01_002B3870[6] = 0.08f / D_L01_002B3870[5];
        D_L01_002B3870[7] = 0.55f;
    } else {
        D_L01_002B3870[5] = 0.08f;
        D_L01_002B3870[7] = 0.0f;
    }
}
/* localdecomp:end func_L01_00367430 */

LINKER_REMNANT("asm/levels", func_L01_00367580);

/* localdecomp:start func_L01_00367590 */
#include "vu0.h"

extern s32 D_001D545C;
extern s32 D_L01_001E1CE0;
extern s32 D_L01_001E1CF0;
extern f32 func_0038CF00(void *, void *);
extern void func_0038CF68(void *, void *, f32);

/* Limits the outgoing beam to 40 units from its start, or 80 in level 11. */
void func_L01_00367590(void) {
    f32 max_length = 40.0f;
    f32 delta[4];

    if (D_001D545C == 11) {
        max_length = 80.0f;
    }
    if (max_length <= func_0038CF00(&D_L01_001E1CE0, &D_L01_001E1CF0)) {
        vec_sub_ab(delta, &D_L01_001E1CF0, &D_L01_001E1CE0);
        func_0038CF68(delta, delta, D_001D545C == 11 ? 80.0f : 40.0f);
        vec_add_ab(&D_L01_001E1CF0, &D_L01_001E1CE0, delta);
    }
}
/* localdecomp:end func_L01_00367590 */

/* localdecomp:start func_L01_00367658 */
extern f32 D_L01_001E1C70;

/* Returns 1 once the spinning part has reached full speed. */
s32 func_L01_00367658(void) {
    s32 at_speed;

    at_speed = 0;
    if (!(D_L01_001E1C70 < 1.0f)) {
        at_speed = 1;
    }
    return at_speed;
}
/* localdecomp:end func_L01_00367658 */

/* localdecomp:start func_L01_00367688 */
#include "vu0.h"
typedef struct { u8 p0[0x10]; s32 x10; } Obj24_00367688;
typedef struct { u8 p0[0x24]; Obj24_00367688 *p24; u8 p28[0x70]; s32 x98; } Hero_00367688;
typedef struct { u8 pad[0x25C0]; Hero_00367688 *hero; } State_00367688;
extern State_00367688 D_001A4BE0_00367688;
extern s32 D_001D545C;
extern vu0_q D_L01_001EAA20_00367688;
extern void func_0038CE20(s128 *, s128 *, f32);
extern void func_L01_0040BE10_00367688(void *, void *);
extern void func_003C7C38(void *);
extern void func_L01_003F3740_00367688(s32);
extern void func_L01_003F3768_00367688(s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* Traces a line from `from` along `dir` for 40 units (80 in level 11), ignoring the hero's own
   collision, and writes the hit point, or the far end, to `out`. */
void func_L01_00367688(vu0_q *from, vu0_q *dir, vu0_q *out) {
    vu0_q end;
    f32 length = 40.0f;
    if (D_001D545C == 11) length = 80.0f;
    func_0038CE20((s128 *)&end, (s128 *)dir, length);
    vec_add_ab(&end, &end, from);
    func_L01_0040BE10_00367688(from, &end);
    D_001A4BE0_00367688.hero->x98 = 0;
    func_003C7C38(D_001A4BE0_00367688.hero);
    func_L01_003F3740_00367688(0);
    if (func_003D3CB0(from, &end, 0, 0, 0)) *out = D_L01_001EAA20_00367688;
    else *out = end;
    D_001A4BE0_00367688.hero->x98 = D_001A4BE0_00367688.hero->p24->x10;
    func_003C7C38(D_001A4BE0_00367688.hero);
    func_L01_003F3768_00367688(0);
}
/* localdecomp:end func_L01_00367688 */

/* localdecomp:start func_L01_00367780 */
extern f32 D_L01_002B3870_00367780[];
extern s32 D_L01_001E1CD0_00367780;
extern s32 D_L01_001E1C24_00367780;
extern f32 D_L01_001E1C20_00367780;
extern s32 D_L01_001DFB40_00367780;
#include "vu0.h"
typedef struct Moby_367780_00367780 {
    u8 pad0[0x24];
    struct { u8 pad[0x46]; u8 x46; } *p24;
    u8 pad28[0x34 - 0x28];
    u16 flags34;
    u8 pad36[0x68 - 0x36];
    s32 *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 oclass;
    u8 padAC[0xB8 - 0xAC];
    struct Moby_367780_00367780 *pB8;
    u8 padBC[0x100 - 0xBC];
} Moby_367780_00367780;
typedef struct {
    u8 pad[0x25C0];
    struct Obj_367780_00367780 *p25C0;
    s32 x25C4;
} State_367780_00367780;
typedef struct Obj_367780_00367780 {
    u8 pad0[0x24];
    struct { u8 pad[0x10]; s32 x10; } *p24;
    u8 pad28[0x98 - 0x28];
    s32 x98;
} Obj_367780_00367780;
typedef struct {
    void (*f0)(void *, void *);
    void (*f4)(void *, void *, s32);
} Cls1860_367780_00367780;
typedef struct {
    Moby_367780_00367780 *(*f0)(void *, void *);
    s32 (*f4)(void *, void *, void *);
} Cls_367780_00367780;
typedef struct {
    u8 pad0[0x18];
    Moby_367780_00367780 *m18;
    u8 pad1C[4];
    vu0_v4 v20;
} Target_367780_00367780;
typedef struct {
    u8 pad0[0x18];
    Moby_367780_00367780 *m18;
    s16 x1C;
} Link_367780_00367780;
typedef struct {
    s128 v;
    u8 pad10[8];
    u8 x18;
    s16 x1A;
    u8 pad1C[0x14];
} Hit_367780_00367780;
extern Moby_367780_00367780 *D_L01_001E1CC4_00367780;
extern vu0_v4 D_L01_001E1C40_00367780[1] __attribute__((section(".sdata")));
typedef struct {
    vu0_v4 pos;
    vu0_v4 v;
    s32 state;
    s32 timer;
} Cam_367780_00367780;
extern Cam_367780_00367780 D_L01_001E1CE0_00367780 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1C50_00367780[1] __attribute__((section(".sdata")));
extern u8 D_L01_001E29C0_00367780[];
extern Target_367780_00367780 D_L01_001EAA00_00367780;
extern Moby_367780_00367780 *D_L01_001E001C_00367780;
extern Moby_367780_00367780 *D_L01_001E1CC8_00367780;
extern s32 D_L01_001E1CCC_00367780;
extern u8 D_0014275B[];
extern f32 D_L01_002F1510_00367780[];
extern f32 D_L01_001DAA30_00367780;
extern Cls1860_367780_00367780 *func_L01_0043B568_00367780(s32, s32, s32);
extern Cls_367780_00367780 *func_L01_0043B548_00367780(s32, s32);
extern void func_L01_00367688_00367780(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0040BE10_00367780(void *, void *);
extern void func_003C7C38(void *);
extern void func_L01_003F3740_00367780(s32);
extern void func_L01_003F3768_00367780(s32);
extern void func_L01_00367590_00367780(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_0041A4F0_00367780(void);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_L01_00443A18_00367780(f32, f32);
extern void func_L01_00446760_00367780(void *, void *, s32, f32, void *);
extern s32 func_003D4D00(void *, s32, f32, s32, void *);
extern s32 func_003C4B50(void *);
extern Link_367780_00367780 *func_00382348(void *);
extern s32 func_L01_004AAC98_00367780(s32, s32, void *, s32);
extern s32 func_0038CAD0(void *);

/* Per-frame update of the outgoing beam. While powered and spun up, traces it, clamps it and
   acts on what it hits: hands it on to receiving objects, or damages the moby and sometimes
   plays a sound. Once power stops, keeps the beam end updated in a second state, and clears the
   power after its timer runs out. */
void func_L01_00367780(Moby_367780_00367780 *moby) {
    Moby_367780_00367780 *hit_moby;
    Moby_367780_00367780 *new_target;
    Cls_367780_00367780 *source_iface;
    Cls1860_367780_00367780 *target_iface;
    vu0_v4 tmp;
    s32 i;

    if (D_L01_001E1CC4_00367780 != 0) {
        func_L01_0043B568_00367780(0x1860, 0, 8)->f4(D_L01_001E1CC4_00367780, moby, 0);
        D_L01_001E1CC4_00367780 = 0;
    }
    if (D_L01_001E1C20_00367780 > 0.0f && func_L01_00367658_00367780()) {
        D_L01_001E1CE0_00367780.pos = D_L01_001E1C40_00367780[0];
        if (((State_367780_00367780 *)&D_001A4BE0)->x25C4 == 1) {
            func_L01_00367688_00367780(D_L01_001E29C0_00367780, D_L01_001E29C0_00367780 + 0x20, &D_L01_001E1CE0_00367780.v);
            vec_sub_ba(&tmp, &D_L01_001E1CE0_00367780.v, &D_L01_001E1CE0_00367780.pos);
            func_0038CF68(&tmp, &tmp, 1.0f);
            vec_add_ab(&D_L01_001E1CE0_00367780.v, &D_L01_001E1CE0_00367780.v, &tmp);
        } else {
            func_0038CF68(&D_L01_001E1CE0_00367780.v, D_L01_001E1C50_00367780, D_001D545C == 11 ? 80.0f : 40.0f);
            vec_add_ab(&D_L01_001E1CE0_00367780.v, &D_L01_001E1CE0_00367780.v, &D_L01_001E1CE0_00367780.pos);
        }
        func_L01_0040BE10_00367780(&D_L01_001E1CE0_00367780.pos, &D_L01_001E1CE0_00367780.v);
        ((State_367780_00367780 *)&D_001A4BE0)->p25C0->x98 = 0;
        func_003C7C38(((State_367780_00367780 *)&D_001A4BE0)->p25C0);
        func_L01_003F3740_00367780(0);
        func_L01_00367590_00367780();
        if (func_003D3CB0(&D_L01_001E1CE0_00367780.pos, &D_L01_001E1CE0_00367780.v, 0, ((State_367780_00367780 *)&D_001A4BE0)->p25C0, 0)) {
            vu0_v4 *hit_point = &D_L01_001EAA00_00367780.v20;
            D_L01_001E1CE0_00367780.v = *hit_point;
            if (D_L01_001EAA00_00367780.m18 != 0) {
                if (D_L01_001EAA00_00367780.m18->oclass == 0x1751) {
                    Moby_367780_00367780 *parent = (Moby_367780_00367780 *)D_L01_001EAA00_00367780.m18->p68[0x12C / 4];
                    if (parent != 0) D_L01_001EAA00_00367780.m18 = parent;
                }
                if (D_L01_001EAA00_00367780.m18->oclass == 0x1BA8) {
                    i = D_L01_001EAA00_00367780.m18->p68[0];
                    if (i != -1) D_L01_001EAA00_00367780.m18 = &D_L01_001E001C_00367780[i];
                }
                if (D_L01_001EAA00_00367780.m18->oclass == 0x1860 && D_L01_001E1C24_00367780 != 0
                    && ((Moby_367780_00367780 *)D_L01_001E1C24_00367780)->oclass == 0x11C1) {
                    source_iface = func_L01_0043B548_00367780(0x11C1, 8);
                    new_target = source_iface->f0((void *)D_L01_001E1C24_00367780, D_L01_001EAA00_00367780.m18);
                    if (new_target != 0) {
                        target_iface = (Cls1860_367780_00367780 *)func_L01_0043B548_00367780(0x1860, 8);
                        target_iface->f0(new_target, &tmp);
                        if (source_iface->f4(&D_L01_001E1CE0_00367780.pos, &tmp, &tmp)) {
                            D_L01_001E1CE0_00367780.v = tmp;
                            target_iface->f0(new_target, &D_L01_001E1CE0_00367780.v);
                            D_L01_001E1CC4_00367780 = new_target;
                            if (new_target->pB8 != 0 && new_target->pB8->oclass == 0x1751) {
                                func_L01_0043B568_00367780(0x1860, 0, 8)->f4(new_target, moby, 1);
                            }
                        }
                    }
                } else {
                    vu0_v4 push;
                    vu0_v4 damage_center;
                    Hit_367780_00367780 hit_info;
                    Link_367780_00367780 *damage_record;
                    f32 damage;
                    s32 play_sound;

                    hit_moby = D_L01_001EAA00_00367780.m18;
                    if (hit_moby->oclass != 0x185F && hit_moby->oclass != 0x1B92 && (hit_moby->flags34 & 0x4000)) {
                        func_0038CE20((s128 *)&damage_center, (s128 *)D_L01_001E1C50_00367780, D_L01_002B3870_00367780[5] * 0.5f);
                        vec_add_ab(&damage_center, &damage_center, &D_L01_001E1CE0_00367780.v);
                        if (func_L01_0041A4F0_00367780()) {
                            if (D_001D545C != 7 || D_0014275B[0] == 0) {
                                damage = D_L01_001E1C20_00367780 * D_L01_002F1510_00367780[D_001D545C];
                            } else {
                                damage = D_L01_001E1C20_00367780 * D_L01_001DAA30_00367780;
                            }
                        } else {
                            damage = D_L01_001E1C20_00367780;
                        }
                        play_sound = 1;
                        qzero(&tmp);
                        tmp.z = 1.0f;
                        func_0038CE90(&push, D_L01_001E1C50_00367780, &tmp);
                        func_0038CE20((s128 *)&push, (s128 *)&push, func_L01_00443A18_00367780(0.15f, 0.3f));
                        func_L01_00446760_00367780(&hit_info, moby, 0x210000, damage, &push);
                        hit_info.x18 = 9;
                        hit_info.x1A = moby->oclass;
                        func_003D4D00(&damage_center, 0, D_L01_002B3870_00367780[5] * 1.2f, 0, &hit_info);
                        if (func_L01_0043B548_00367780(0x11C1, 8) == 0) {
                            play_sound = 0;
                        } else if (func_003C4B50(hit_moby) || (hit_moby->p24 != 0 && hit_moby->p24->x46 == 0x16)
                                   || (damage_record = func_00382348(hit_moby)) == 0) {
                            if (hit_moby == D_L01_001E1CC8_00367780 && D_L01_001DFB40_00367780 - D_L01_001E1CCC_00367780 <= 0x31) play_sound = 0;
                        } else if (damage_record->m18 == moby && damage_record->x1C <= 0x30) {
                            play_sound = 0;
                        }
                        if (play_sound) {
                            D_L01_001E1CC8_00367780 = hit_moby;
                            D_L01_001E1CCC_00367780 = D_L01_001DFB40_00367780;
                            func_L01_004AAC98_00367780(2, 0, moby, 0x1937);
                        }
                    }
                }
            }
        }
        ((State_367780_00367780 *)&D_001A4BE0)->p25C0->x98 = ((State_367780_00367780 *)&D_001A4BE0)->p25C0->p24->x10;
        func_003C7C38(((State_367780_00367780 *)&D_001A4BE0)->p25C0);
        func_L01_003F3768_00367780(0);
        if (D_L01_001E1CE0_00367780.state != 1) {
            if (D_L01_001E1CE0_00367780.state == 2) D_L01_001E1CE0_00367780.timer = 0;
            else D_L01_001E1CE0_00367780.timer = D_L01_001DFB40_00367780;
            D_L01_001E1CE0_00367780.state = 1;
        }
    } else if (D_L01_001E1CE0_00367780.state != 0) {
        D_L01_001E1CE0_00367780.pos = D_L01_001E1C40_00367780[0];
        func_0038CF68(&D_L01_001E1CE0_00367780.v, D_L01_001E1C50_00367780, D_001D545C == 11 ? 80.0f : 40.0f);
        vec_add_ab(&D_L01_001E1CE0_00367780.v, &D_L01_001E1CE0_00367780.v, &D_L01_001E1CE0_00367780.pos);
        func_L01_0040BE10_00367780(&D_L01_001E1CE0_00367780.pos, &D_L01_001E1CE0_00367780.v);
        func_L01_00367590_00367780();
        if (func_003D3CB0(&D_L01_001E1CE0_00367780.pos, &D_L01_001E1CE0_00367780.v, 0, ((State_367780_00367780 *)&D_001A4BE0)->p25C0, 0)) {
            vu0_v4 *hit_point = &D_L01_001EAA00_00367780.v20;
            D_L01_001E1CE0_00367780.v = *hit_point;
        }
        if (D_L01_001E1CE0_00367780.state == 1) {
            D_L01_001E1CE0_00367780.state = 2;
            D_L01_001E1CE0_00367780.timer = D_L01_001DFB40_00367780;
        }
    }
    if (func_0038CAD0(&D_L01_001E1CD0_00367780)) D_L01_001E1C20_00367780 = 0.0f;
    D_L01_001E1C24_00367780 = 0;
}
/* localdecomp:end func_L01_00367780 */

/* localdecomp:start func_L01_00367EE0 */
extern s32 D_L01_001E1D00;
extern f32 D_L01_001E1C64;
extern f32 D_L01_001E1C70;
extern f32 D_L01_001E1C68;
extern f32 D_L01_001E1C20;
/* Spawns this frame's glow sprites at the gadget's muzzle: flares that grow as the part spins
   up, a second set in front while the blend value is above 0, and a colored flare while the
   sphere is out, purple when powered. */
void func_L01_00367EE0(void *moby) {
 extern void func_L01_0043A800(void *,s32,S_38C110v *);
 extern void func_0038CE20(s128 *,s128 *,f32);
 extern f32 func_003824E0(f32,f32);
 extern s32 func_0038DBD8(s32,s32,f32);
 extern void func_L01_00470150(void *,void *,u32,s32,s32,f32,f32,s32,s32,s32,f32,s32,s32);
 S_38C110v muzzle;
 S_38C110v front_point;
 s32 color;
 s32 mode;
 func_L01_0043A800(moby,0,&muzzle);
 muzzle.y-=0.2f;
 mode=D_L01_001E1D00;
 if(mode==1) {
  f32 spin_speed=D_L01_001E1C70;
  if(D_L01_001E1C64>0.0f) {
   func_0038CE20((s128 *)&front_point,&D_L01_001E1C50,0.75f);
   __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(*(S_38C110v *)&front_point) : "m"(*(S_38C110v *)&front_point),"i"(&D_L01_001E1C40) : "vf1","vf2","memory");
   spin_speed=D_L01_001E1C70;
  }
  if(spin_speed<1.0f) {
   s32 mask=0xFFFFFF;
   color=((s32)(spin_speed*64.0f)<<24)+0xFF2020;
   if(D_L01_001E1C64<1.0f)
    func_L01_00470150(&muzzle,moby,color,-1,1,func_003824E0(1.0f,1.0375f)*0.5625f*210000.0f,0.5f,2,5,-1,1.0f,mode,0);
   if(D_L01_001E1C64>0.0f) {
    color=(color & mask)+((s32)((f32)(s32)((u32)color>>24)*D_L01_001E1C64)<<24);
    func_L01_00470150(&front_point,0,color,-1,1,func_003824E0(1.0f,1.0375f)*1.125f*210000.0f,0.0f,2,0,-1,1.0f,mode,0);
   }
  } else {
   if(D_L01_001E1C64<1.0f)
    func_L01_00470150(&muzzle,moby,0x60FF2020,-1,1,func_003824E0(1.0f,1.0375f)*0.5625f*210000.0f,0.5f,2,5,-1,1.0f,mode,0);
   if(D_L01_001E1C64>0.0f) {
    color=((s32)(D_L01_001E1C64*96.0f)<<24)+0xFF2020;
    func_L01_00470150(&front_point,0,color,-1,1,func_003824E0(1.0f,1.0375f)*1.125f*210000.0f,0.0f,2,0,-1,1.0f,mode,0);
   }
   if(D_L01_001E1C64<1.0f)
    func_L01_00470150(&muzzle,moby,0x50FF4050,-1,0,func_003824E0(1.0f,1.0375f)*0.5625f*210000.0f,0.5f,2,5,-1,1.0f,0,0);
   if(D_L01_001E1C64>0.0f) {
    color=((s32)(D_L01_001E1C64*80.0f)<<24)+0xFF4050;
    func_L01_00470150(&front_point,0,color,-1,0,func_003824E0(1.0f,1.0375f)*1.8f*210000.0f,0.0f,2,0,-1,1.0f,mode,0);
   }
  }
 }
 if(D_L01_001E1C68>1.0f) {
  color=0x28FF2020;
  if(D_L01_001E1C20>0.0f) color=0x38D020FF;
  if(D_L01_001E1C68<14.0f) color=func_0038DBD8(color&-16777216,color,D_L01_001E1C68/14.0f);
  muzzle.y-=0.3f;
  func_L01_00470150(&muzzle,moby,color,-1,1,(func_003824E0(1.0f,1.0375f)+D_L01_001E1C64*0.25f)*0.61875f*210000.0f,0.0f,2,0,-1,1.0f,1,0);
 }
}
/* localdecomp:end func_L01_00367EE0 */

/* localdecomp:start func_L01_00368478 */
#include "vu0.h"
extern s32 D_L01_001DFB40;
extern f32 D_L01_001E1C28;
/* Draws one laser beam from the record's origin to its target as two counter-rotating ribbons,
   with a color pulsing between its two colors and a scrolling texture. */
void func_L01_00368478(u8 *beam) {
    extern f32 func_L01_0040F518(f32,f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_0038DBD8(s32,s32,f32);
    extern f32 func_0038CED8(void *);
    extern f32 func_0038D160(f32,f32);
    extern f32 func_0038DB48(f32);
    extern void func_003D9740(void *,s32,f32,s32,s32,s32);
    S_38C110v angles, delta;
    s128 ribbon_matrix[4], beam_basis[4], roll_matrix[4];
    s32 color;
    f32 scroll, roll;
    color=func_0038DBD8(*(s32 *)(beam+8),*(s32 *)(beam+12),
          (func_0038D0B0(func_L01_0040F518((f32)D_L01_001DFB40,112.83333587646484f)/112.83333587646484f*6.2831855f)+1.0f)*0.5f);
    scroll=func_L01_0040F518((f32)D_L01_001DFB40,(*(f32 *)(beam+4)*60.0f*5.0f+2.0f)/6.0f)/
             ((*(f32 *)(beam+4)*60.0f*5.0f+2.0f)/6.0f);
    roll=func_L01_0040F518((f32)D_L01_001DFB40,(*(f32 *)(beam+4)*60.0f*10.0f*5.0f+2.0f)/6.0f)/
          ((*(f32 *)(beam+4)*60.0f*10.0f*5.0f+2.0f)/6.0f)*6.2831855f;
    vec_sub_ba(&delta, (S_38C110v *)(beam+0x30), (S_38C110v *)(beam+0x20));
    angles.x=0.0f;
    angles.y=-func_0038D160(func_0038CED8(&delta),delta.z)+1.5707964f;
    angles.z=func_0038D160(delta.x,delta.y);
    angles.w=1.0f;
    func_0038D328(beam_basis,&angles);
    qzero(&angles);
    angles.z=func_0038DB48(roll);
    func_0038D328(roll_matrix,&angles);
    func_0038D640(ribbon_matrix,beam_basis,roll_matrix);
    ribbon_matrix[3]=*(s128 *)(beam+0x20);
    func_0038CE20(&ribbon_matrix[0],&ribbon_matrix[0],D_L01_001E1C28);
    func_0038CE20(&ribbon_matrix[1],&ribbon_matrix[1],D_L01_001E1C28);
    func_0038CE20(&ribbon_matrix[2],&ribbon_matrix[2],D_L01_001E1C28);
    func_003D9740(ribbon_matrix,*(s32 *)beam,scroll,color,*(s32 *)(beam+0x10),1);
    scroll+=0.5f;
    angles.z=func_0038DB48(-roll);
    func_0038D328(roll_matrix,&angles);
    func_0038D640(ribbon_matrix,beam_basis,roll_matrix);
    ribbon_matrix[3]=*(s128 *)(beam+0x20);
    func_0038CE20(&ribbon_matrix[0],&ribbon_matrix[0],D_L01_001E1C28);
    func_0038CE20(&ribbon_matrix[1],&ribbon_matrix[1],D_L01_001E1C28);
    func_0038CE20(&ribbon_matrix[2],&ribbon_matrix[2],D_L01_001E1C28);
    func_003D9740(ribbon_matrix,*(s32 *)beam,scroll,color,*(s32 *)(beam+0x10),1);
}
/* localdecomp:end func_L01_00368478 */

/* localdecomp:start func_L01_003687C8 */
#include "vu0.h"
typedef struct {
    s32 mode;
    f32 width;
    u32 color0, color1;
    s32 count;
    u8 pad[12];
    vu0_v4 origin, target;
} Params_003687C8;
extern s32 D_L01_001E1B80_003687C8[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1C10_003687C8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1B90_003687C8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1BD0_003687C8[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1C28_003687C8;
extern f32 D_L01_001E1C64;
__asm__(".extern D_L01_001E1C28_003687C8, 4");
/* Draws the beams hitting the sphere. Styles 1 to 3 are blue by default and 4 to 6 pink; styles
   2 and 5 add a second ribbon to the point mirrored past the closest approach to the center, and
   styles 3 and 6 draw only that thinner ribbon, to the hit point. */
void func_L01_003687C8(s32 unused, vu0_v4 *center) {
    extern s32 func_0038DBD8(s32, s32, f32);
    extern void func_L01_00368478_003687C8(Params_003687C8 *);
    extern void func_0038CE20(s128 *, s128 *, f32);
    extern void func_L01_00446630_003687C8(vu0_v4 *, vu0_v4 *, vu0_v4 *, vu0_v4 *);
    vu0_v4 ahead, closest, past;
    Params_003687C8 beam;
    s32 i;
    s32 *styles = D_L01_001E1B80_003687C8;
    s32 *colors = D_L01_001E1C10_003687C8;
    beam.origin = *center;
    for (i = 0; i < 4; i++) {
        if (styles[i] == 0) continue;
        switch (styles[i]) {
        case 1: case 2: case 3:
            beam.mode = 23;
            beam.width = 0.25f;
            if (colors[i] != -1) {
                beam.color0 = colors[i];
                beam.color1 = func_0038DBD8(colors[i] & 0xFFFFFF, 0, 0.25f) + (colors[i] & 0xFF000000);
            } else {
                beam.color0 = 0x306020FF;
                beam.color1 = 0x304820E0;
            }
            if (D_L01_001E1C64 > 0.0f) {
                beam.color0 -= (s32)(D_L01_001E1C64 * 16.0f) << 24;
                beam.color1 = (beam.color1 & 0xFFFFFF) + (beam.color0 & 0xFF000000);
            }
            beam.count = 6;
            break;
        case 4: case 5: case 6:
            beam.mode = 47;
            beam.width = 0.3f;
            if (colors[i] != -1) {
                beam.color0 = colors[i];
                beam.color1 = func_0038DBD8(colors[i] & 0xFFFFFF, 0, 0.25f) + (colors[i] & 0xFF000000);
            } else {
                beam.color0 = 0x68F02060;
                beam.color1 = 0x68802040;
            }
            if (D_L01_001E1C64 > 0.0f) {
                beam.color0 -= (s32)(D_L01_001E1C64 * 32.0f) << 24;
                beam.color1 = (beam.color1 & 0xFFFFFF) + (beam.color0 & 0xFF000000);
            }
            beam.count = 4;
            break;
        }
        beam.target = D_L01_001E1B90_003687C8[i];
        if (styles[i] != 3 && styles[i] != 6) {
            func_L01_00368478_003687C8(&beam);
        }
        switch (styles[i]) {
        case 2: case 3:
            beam.count -= 3;
            break;
        case 5: case 6:
            beam.count -= 1;
            break;
        default:
            continue;
        }
        if (styles[i] != 3 && styles[i] != 6) {
            vu0_v4 *hit_point = &D_L01_001E1B90_003687C8[i];
            func_0038CE20((s128 *)&ahead, (s128 *)&D_L01_001E1BD0_003687C8[i], D_L01_001E1C28_003687C8);
            vec_add_ba(&ahead, &ahead, hit_point);
            func_L01_00446630_003687C8(&closest, hit_point, &ahead, center);
            vec_sub_ab(&past, &closest, hit_point);
            vec_add_ab(&beam.target, &closest, &past);
        }
        beam.color0 += 0x20000000;
        beam.width = -beam.width;
        beam.color1 += 0x20000000;
        func_L01_00368478_003687C8(&beam);
    }
}
/* localdecomp:end func_L01_003687C8 */

/* localdecomp:start func_L01_00368B30 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_368B30;
typedef struct {
    V4_368B30 pos[4];
    u32 rgba[4];
    f32 uv[4][2];
    unsigned long count;
    unsigned long tex;
    unsigned long tex0;
    unsigned long alpha;
} Quad_368B30;
typedef struct { u8 pad0[0x150]; s16 x150; s16 x152; } S_001CFEC0_368B30;
extern s128 D_001A4C60;
extern S_001CFEC0_368B30 D_001CFEC0;
extern s32 D_L01_001DFB40;
extern f32 D_L01_001E1C28_00368B30;
extern V4_368B30 D_L01_001E1C40_00368B30 __attribute__((section(".sdata")));
extern V4_368B30 D_L01_001E1C50_00368B30 __attribute__((section(".sdata")));
extern f32 D_L01_001E1C64;
extern f32 D_L01_001E1C68;
extern s32 D_L01_001E1CC0;
extern s32 D_L01_001E1CE0;
extern s32 D_L01_001E1CF0;
extern s32 D_L01_001E1D00;
extern f32 D_L01_002B3870[];
extern V4_368B30 D_L01_001E2A40_00368B30;

/* Draw callback of the gadget: the pulsing sphere, a second inner shape while unfolded, the
   glows at the end of the outgoing beam, the incoming beams, a screen flash and a flare quad at
   the muzzle while a countdown runs. */
void func_L01_00368B30(u8 *moby) {
    extern void func_L01_004C7D98(void *, void *);
    extern f32 func_L01_0040F518(f32, f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE20(s128 *, s128 *, f32);
    extern void func_003D9740(void *, s32, f32, s32, s32, s32);
    extern void func_L01_0040B858(void *, void *);
    extern void func_003A9440_00368B30(s32, unsigned long);
    extern f32 func_00382538(void);
    extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
    extern void func_0038AF30(s32, s32, s32, s32, long);
    extern void func_003C5180(void *, void *, s32);
    extern void func_003D93B0(void *, s32, s32, s32);
    extern void func_003D2DA0(void *, s32, s32);
    V4_368B30 up;
    V4_368B30 sphere_matrix[4];
    V4_368B30 b;
    V4_368B30 flare_pos;
    Quad_368B30 quad;
    V4_368B30 from_camera;
    V4_368B30 e;
    V4_368B30 quad_center;
    V4_368B30 side;
    V4_368B30 quad_up;
    V4_368B30 k;
    f32 pulse;
    f32 phase;
    f32 flare_alpha;
    s32 color;
    s32 segments;
    s32 color_a;
    s32 color_b;

    func_L01_004C7D98(&D_001A4C60, &up);
    segments = D_L01_001E1C68;
    pulse = func_L01_0040F518((f32)D_L01_001DFB40, 150.33333f) / 150.33333f;
    pulse = (func_0038D0B0(pulse * 6.2831855f) + 1.0f) * 0.5f;
    color = func_0038DBD8(0x38B43264, 0x38801028, pulse);
    phase = func_L01_0040F518((f32)D_L01_001DFB40, 19.083334f) / 19.083334f;
    if (D_L01_001E1C64 > 0.0f) {
        color -= (s32)(D_L01_001E1C64 * 24.0f) << 24;
    }
    sphere_matrix[2] = D_L01_001E1C50_00368B30;
    func_0038CE90(&sphere_matrix[1], &up, &D_L01_001E1C50_00368B30);
    func_0038CF68(&sphere_matrix[1], &sphere_matrix[1], 1.0f);
    func_0038CE90(&sphere_matrix[0], &D_L01_001E1C50_00368B30, &sphere_matrix[1]);
    sphere_matrix[3] = *(V4_368B30 *)D_L01_001E1C30;
    func_0038CE20(&sphere_matrix[0], &sphere_matrix[0], D_L01_001E1C28_00368B30);
    func_0038CE20(&sphere_matrix[1], &sphere_matrix[1], D_L01_001E1C28_00368B30);
    func_0038CE20(&sphere_matrix[2], &sphere_matrix[2], D_L01_001E1C28_00368B30);
    func_003D9740(&sphere_matrix[0], 0x30, phase, color, segments, 1);
    if (moby[0x20] != 4) {
        color_a = 0xB43264;
        color_b = 0x801028;
        if (D_L01_001E1C64 > 0.0f) {
            color = (0x7F - (s32)(D_L01_001E1C64 * 32.0f)) << 24;
            color_a = color + color_a;
            color_b = color + color_b;
        } else {
            color_a = 0x7FB43264;
            color_b = 0x7F801028;
        }
        color = func_0038DBD8(color_a, color_b, pulse);
        phase = func_L01_0040F518((f32)D_L01_001DFB40, 14.333333f) / 14.333333f;
        vec_neg(&sphere_matrix[2], &sphere_matrix[2]);
        vec_neg(&sphere_matrix[1], &sphere_matrix[1]);
        func_0038CE20(&sphere_matrix[3], &D_L01_001E1C50_00368B30, 0.7f);
        vec_add_ab(&sphere_matrix[3], &sphere_matrix[3], &D_L01_001E1C40_00368B30);
        func_0038CF68(&sphere_matrix[0], &sphere_matrix[0], 0.5f);
        func_0038CF68(&sphere_matrix[1], &sphere_matrix[1], 0.5f);
        func_0038CF68(&sphere_matrix[2], &sphere_matrix[2], 0.5f);
        func_003D9740(&sphere_matrix[0], 0x30, phase, color, 4, 1);
    }
    func_L01_0040B858(&D_L01_001E1CE0, D_L01_002B3870);
    if (D_L01_001E1D00 == 1) {
        func_003A9440_00368B30(0x47, 0x53001);
        func_003D9508(&D_L01_001E1CF0, 0x39, 0xFFFF2040, 1, 2.0f * D_L01_002B3870[5], D_L01_002B3870[5], func_00382538());
        func_003D9508(&D_L01_001E1CF0, 0x39, 0x4FFF2040, 1, D_L01_002B3870[5] * 2.5f, D_L01_002B3870[5], func_00382538());
        func_003D9508(&D_L01_001E1CF0, 0x31, 0x60FF4060, 1, D_L01_002B3870[5] * 3.0f, D_L01_002B3870[5], func_00382538());
    }
    func_L01_003687C8((s32)moby, (vu0_v4 *)D_L01_001E1C30);
    if (D_L01_001E1CC0 != 0) {
        if (D_L01_001E1CC0 >= 0x1D) {
            func_003A9440_00368B30(0x42, 0x48);
            func_0038AF30(0, D_001CFEC0.x152, 0, D_001CFEC0.x150, (s32)0x80808080);
        }
        func_0038CE20(&flare_pos, &D_L01_001E1C50_00368B30, 0.75f);
        vec_add_ab(&flare_pos, &flare_pos, &D_L01_001E1C40_00368B30);
        func_003C5180(&flare_pos, &b, 1);
        flare_alpha = (f32)D_L01_001E1CC0 / 30.0f;
        func_003D93B0(&quad, 0xB, 4, 0x80);
        quad.uv[0][0] = 0.0f;
        quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = 0.0f;
        quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 1.0f;
        quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f;
        quad.uv[3][1] = 1.0f;
        quad.rgba[0] = quad.rgba[1] = quad.rgba[2] = quad.rgba[3] = ((s32)(flare_alpha * 255.0f) << 24) | 0xFFFFFF;
        vec_sub_ba(&from_camera, &flare_pos, &D_L01_001E2A40_00368B30);
        func_0038CF68(&e, &from_camera, 0.1f);
        vec_add_ba(&quad_center, &D_L01_001E2A40_00368B30, &e);
        func_0038CE90(&side, &from_camera, &b);
        func_0038CF68(&side, &side, 0.08f);
        func_0038CE90(&quad_up, &side, &from_camera);
        func_0038CF68(&quad_up, &quad_up, 0.08f);
        vec_add_ba(&k, &quad_center, &quad_up);
        vec_add_ab(&quad.pos[0], &k, &side);
        vec_sub_ab(&quad.pos[1], &k, &side);
        vec_sub_ab(&k, &quad_center, &quad_up);
        vec_add_ba(&quad.pos[2], &k, &side);
        vec_sub_ab(&quad.pos[3], &k, &side);
        func_003D2DA0(&quad, 0, 0);
    }
}
/* localdecomp:end func_L01_00368B30 */

LINKER_REMNANT("asm/levels", func_L01_003691D0);

/* localdecomp:start func_L01_003691D8 */
typedef struct { u8 pad0[0x24]; f32 scale; } Class_003691D8;
typedef struct {
 u8 pad0[0x10]; s128 pos; u8 state; u8 pad21[3]; Class_003691D8 *cls;
 u8 pad28[4]; f32 scale; u8 pad30[4]; u16 flags;
 u8 pad36[0x62]; s32 data; u8 pad9C[0x24]; s128 rot[3]; f32 angles[4];
} Moby_003691D8;
extern s128 D_L01_001E2A40[];
/* Update of a red glowing object. In state 1 it turns and queues its glow while within 40 units
   of view; state 2 sets off an explosion if near, hides and disables the moby and moves to state
   3. */
void func_L01_003691D8(Moby_003691D8 *moby) {
 extern void func_L01_003693F8_003691D8(void *);
 extern s32 func_0038DC20(void *,f32);
 extern f32 func_0038DAB8(f32,f32);
 extern void func_0038D308(void *,void *);
 extern void func_L01_00404A10_003691D8(void *,void *);
 extern f32 func_L01_0040E548(void *,void *);
 extern void func_L01_004AA7E8(void *,s32);
 extern void func_L01_003303B8(void *,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,f32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
 S_38C110v bounds;
 if(moby->flags & 0x80) return;
 switch(moby->state) {
 case 3: break;
 case 1:
  *(s128 *)&bounds=moby->pos;
  bounds.w=moby->scale/moby->cls->scale/1.5f*1.4f;
  if(func_0038DC20(&bounds,40.0f)==-1) return;
  moby->angles[2]=func_0038DAB8(moby->angles[2],0.03141593f);
  func_0038D308(moby->rot,moby->angles);
  func_L01_00404A10_003691D8(func_L01_003693F8_003691D8,moby);
  break;
 case 2:
  if(func_L01_0040E548(D_L01_001E2A40,&moby->pos)<1600.0f) {
   func_L01_003303B8(&moby->pos,0,25,20,20,20,0,0,0.2f,0.0f,0.0f,2.0f,
    1,1,1,0,0,1,0,0,0xF78E38,0xF76300,0xFF7F40,0xFF2000,0xFF8F00,0xFF6430,0x7FFFA060,0x28FF0000,0xFF6430,0);
  }
  moby->data=0;
  moby->state=3;
  moby->flags=(moby->flags|0x41)&0xEFFF;
  func_L01_004AA7E8(moby,1);
  break;
 }
}
/* localdecomp:end func_L01_003691D8 */

LINKER_REMNANT("asm/levels", func_L01_003693E8);

/* localdecomp:start func_L01_003693F8 */
#include "vu0.h"
/* Draw callback for that object: three red glows at its position, fading out between 32 and 40
   units, plus particles that start around it and drift inward. */
void func_L01_003693F8(Moby_003691D8 *moby) {
    extern f32 func_L01_0040E548(void *, void *);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern f32 func_00382538(void);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern void func_00382580(void *, f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    vu0_v4 spawn_point;
    vu0_v4 velocity;
    s128 *center;
    f32 distance, fade, scale, glow_size;
    s32 count, life;
    u32 color;
    distance = func_L01_0040E548(D_L01_001E2A40, &moby->pos);
    if (distance > 1600.0f) return;
    if (distance > 1024.0f) { distance = sqrt_asm(distance) - 32.0f; fade = distance * 0.125f; }
    else fade = 0.0f;
    func_003A9440(0x47, 0x53001);
    scale = moby->scale / moby->cls->scale / 1.5f * 1.4f;
    color = func_0038DBD8(0x7FFF2020, 0x7F000000, fade);
    glow_size = scale * 1.25f;
    center = &moby->pos;
    func_003D9508(center, 0x39, color, 1, glow_size, 0.05f, func_00382538());
    color = func_0038DBD8(0x4FFF2020, 0x7F000000, fade);
    func_003D9508(center, 0x39, color, 1, glow_size, 0.05f, func_00382538());
    color = func_0038DBD8(0x7F503040, 0x7F000000, fade);
    func_003D9508(center, 0x31, color, 1, glow_size, 0.05f, func_00382538());
    count = func_L01_00443A18(2.0f, 5.0f);
    func_00382580(&spawn_point, scale * 0.8f, scale);
    vec_add_ab(&spawn_point, &spawn_point, &moby->pos);
    vec_sub_ab(&velocity, &moby->pos, &spawn_point);
    func_0038CF68(&velocity, &velocity, 0.0150000006f);
    color = func_0038DBD8(0x00FF2020, 0xFF000000, fade);
    life = (func_00382498(55, 70) * 5 + 2) / 6;
    func_L01_004713C8(&spawn_point, &velocity, life, color, count, 0, 95, func_003824E0(0.025f, 0.04f) * 210000.0f,
        25200.0f, 0.0f, 6);
}
/* localdecomp:end func_L01_003693F8 */

/* localdecomp:start func_L01_00369700 */
#include "vu0.h"
typedef struct { u8 pad0; u8 kind; u8 pad2[0xEE]; } Row_00369700;
typedef struct { u8 pad0[0x1A4]; u8 *table; } Table_00369700;
extern s32 D_L01_001E1D10;
extern u16 D_001A8BB0[];
extern u8 D_001425C0[];
extern Row_00369700 D_L01_002C5600[];
__asm__(".extern D_L01_001DD7F0, 4");
extern s128 D_L01_001DD7F0[] __attribute__((section(".sdata")));

extern s32 D_L01_001D6694;
extern u8 *D_001D52FC;
extern s128 D_L01_001E29E0[];
extern Table_00369700 D_L01_00221098;
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
typedef struct {
    u8 p0[0x80];
    s128 x80;
    u8 p90[0x1210 - 0x90];
    s32 x1210;
    u8 p1214[0x1220 - 0x1214];
    s32 x1220;
    u8 p1224[0x16B0 - 0x1224];
    s32 x16B0;
    u8 p16B4[0x25C0 - 0x16B4];
    u8 *x25C0;
    s32 x25C4;
    u8 p25C8[0x25ED - 0x25C8];
    u8 x25ED;
    u8 p25EE[0x2874 - 0x25EE];
    s16 x2874;
} H_00369700;
#define H369700 (*(H_00369700 *)&D_001A4BE0)
/* Update of the Infector (class 0x1861): sets the model variant from the upgrade level, throws a
   shot and its spray when fire is pressed and ammo allows, and puffs green drips and smoke from
   the muzzle. The drip speed is the y component of the offset vector D_L01_001DD7F0. */
void func_L01_00369700(u8 *moby) {
    extern s32 func_L01_004CB2D8(u8 *);
    extern void func_L01_0041A5B0(s32, s32);
    extern void func_L01_005003D0(s32, s32);
    extern void func_0038D000(void *, void *, void *);
    extern s32 func_0038CAD0(void *);
    extern void func_L01_00444F38(u8 *, s32, s32, s32, s32);
    extern s32 func_L01_005118D0(s32, s32);
    extern s32 func_003A52A0(s32, s32, u8 *);
    extern void func_L01_004EA7D8(s32);
    extern void func_003C3A10(u8 *, s32, s32, s32);
    extern void func_L01_00369D80_00369700(void *, void *, void *) __asm__("func_L01_00369D80");
    extern void func_L01_00369E28(u8 *, void *, void *);
    extern void func_L01_004EAA80(void);
    extern s32 func_L01_005119E0(s32);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_L01_004C7D98(void *, void *);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_0013D3E0(void);
    extern void func_L01_00466F50(void *, void *, s32, f32, f32);
    Row_00369700 *weapon_row;
    s128 muzzle_pos;
    s128 direction;
    u8 *pvars = *(u8 **)(moby + 0x68);
    func_L01_004CB2D8(moby);
    if (moby[0x20] == 0) {
        *(s32 *)pvars = 0;
        moby[0x20] = 1;
        *(s32 *)(pvars + 12) = 0;
        D_L01_001E1D10 = 1;
        *(s32 *)(pvars + 24) = 25;
    }
    if (D_001A8BB0[0] == 0 && (&D_L01_002C5600[D_001425C0[0x37]])->kind == 0) func_L01_0041A5B0(0x1517, 0x122);
    if (H369700.x25C4 == 1) func_L01_005003D0(29, 1);
    func_0038D000(&muzzle_pos, D_L01_001DD7F0, moby + 0xC0);
    vec_add_ab(&muzzle_pos, &muzzle_pos, moby + 0x10);
    weapon_row = &D_L01_002C5600[D_001425C0[0x37]];
    if (weapon_row->kind >= 3) *(s16 *)(moby + 0x7C) = 7;
    if ((&D_L01_002C5600[D_001425C0[0x37]])->kind == 2) *(s16 *)(moby + 0x7C) = 3;
    else if ((&D_L01_002C5600[D_001425C0[0x37]])->kind == 1) *(s16 *)(moby + 0x7C) = 1;
    if ((&D_L01_002C5600[D_001425C0[0x37]])->kind != 0) ((f32 *)D_L01_001DD7F0)[1] = -0.8199999928474426f;
    else ((f32 *)D_L01_001DD7F0)[1] = -0.75f;
    func_0038CAD0(pvars);
    if (moby[0x42] == moby[0x43] && (moby[0x60] & 2)) func_L01_00444F38(moby, 1, 0, 2, 0);
    if (D_L01_001D6694 == 0 && H369700.x25ED == 0 &&
        ((*(s32 *)(D_001D52FC + 0x1A4) & H369700.x1210) ||
         ((*(s32 *)(D_001D52FC + 0x1A0) & 8) && H369700.x25C4 == 29)) &&
        H369700.x1220 >= 19) {
        if (*(s32 *)pvars == 0) {
            if (func_L01_005118D0(-1, 1)) {
                func_003A52A0(0, 0, moby);
                D_L01_001E1D10 = 1;
                func_L01_004EA7D8(-1);
                func_003C3A10(moby, 2, 0, 0);
                *(s32 *)pvars = 37;
                if (H369700.x2874) func_0038CE20(&direction, (s128 *)(moby + 0xD0), -1.0f);
                else if (H369700.x25C4 == 29 || H369700.x16B0 != 0) direction = D_L01_001E29E0[0];
                else direction = *(s128 *)(H369700.x25C0 + 0xC0);
                func_L01_00369D80_00369700(moby, &muzzle_pos, &direction);
                func_L01_00369E28(moby, &muzzle_pos, &direction);
            } else {
                if ((*(s32 *)(D_001D52FC + 0x1A4) & H369700.x1210) || D_L01_001E1D10 == 1) {
                    func_003A52A0(2, 0, moby);
                    D_L01_001E1D10 = 0;
                }
                func_L01_004EAA80();
            }
        }
    } else func_L01_004EAA80();
    if (H369700.x25ED == 0 && H369700.x1220 >= 19 && func_L01_005119E0(-1)) {
        s32 i;
        for (i = 0; i < 1; i++) {
            s32 life = (func_00382498(10, 20) * 5 + 2) / 6;
            u8 *particle = func_L01_004713C8(&muzzle_pos, D_L01_001D66B0, life, 0x5A182, func_00382498(1, 4), 0x30, 0, 63000.00390625f, 31500.001953125f, 0.000800000037997961f, 0);
            if (particle) particle[2] = *D_L01_00221098.table;
        }
        func_L01_004C7D98(&H369700.x80, &direction);
        func_0038CF68(&direction, &direction, func_003824E0(0.004999999888241291f, 0.014999999664723873f));
        ((f32 *)&muzzle_pos)[0] += func_003824E0(-0.07500000298023224f, 0.07500000298023224f);
        ((f32 *)&muzzle_pos)[1] += func_003824E0(-0.07500000298023224f, 0.07500000298023224f);
        ((f32 *)&muzzle_pos)[2] += func_003824E0(-0.07500000298023224f, 0.07500000298023224f);
        if (func_0013D3E0() % 12 == 0) func_L01_00466F50(&muzzle_pos, &direction, 0x4005A182, -1.0f, 0.0f);
    }
}
/* localdecomp:end func_L01_00369700 */

/* localdecomp:start func_L01_00369C48 */
#include "vu0.h"
typedef int Q_00369C48 __attribute__((mode(TI)));
/* Spawns a green gas cloud at a random point within 0.6 units around `center`. */
void func_L01_00369C48(vu0_v4 *center) {
    extern f32 func_00382538(void);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_0046B288(void *, s32, s32, f32, f32, s32);
    vu0_v4 point;
    s32 i;
    f32 angle, radius, size, b;
    s32 life;
    u8 *particle;
    for (i=0; i>=0; i--) {
        angle=func_00382538();
        radius=func_003824E0(0.0f,0.6f);
        size=func_003824E0(0.0f,1.2f);
        b=func_003824E0(1.0f,4.0f);
        life=func_00382498(70,130);
        point.x=func_0038D098(angle)*radius;
        point.y=func_0038D0B0(angle)*radius;
        point.z=0.0f;
        {
            Q_00369C48 qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*center));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(point));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qb), "j"(qa));
            __asm__("sqc2 %1, %0" : "=m"(point) : "j"(qr));
        }
        particle=func_L01_0046B288(&point,0x5005B182,0x5B182,size,b,life);
        if(particle) particle[3]=68;
    }
}
/* localdecomp:end func_L01_00369C48 */

/* localdecomp:start func_L01_00369D80 */
typedef struct {
    u8 pad[0x1C];
    s32 f1C;
} S_00369D80_1C;

typedef struct {
    u8 pad[0x68];
    S_00369D80_1C *f68;
    u8 pad2[0x4C];
    s32 fB8;
} S_00369D80;

extern s32 func_00382498(s32, s32);
extern void *func_L01_003E0058(void *, void *, s32);

/* Spawns the Infector's shot at the position with a fifth of the given direction, passes on the
   owner, and sets a random timer in the weapon's pvars. Note that it scales `direction` in
   place. */
void func_L01_00369D80(S_00369D80 *weapon, void *position, void *direction) {
    S_00369D80_1C *pvars;
    void *shot;
    s32 ticks;

    pvars = weapon->f68;
    ticks = func_00382498(15, 45);
    pvars->f1C = (ticks * 5 + 2) / 6;
    func_0038CE20(direction, direction, 0.2f);
    shot = func_L01_003E0058(position, direction, 0);
    if (shot != 0) {
        ((S_00369D80 *)shot)->fB8 = weapon->fB8;
    }
}
/* localdecomp:end func_L01_00369D80 */
