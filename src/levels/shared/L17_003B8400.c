#include "common.h"

/* localdecomp:start func_L17_003B8400 */
#include "vu0.h"

extern void func_0038D308(void *, void *);
extern f32 func_0038CEA8(void *);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00404A10(void *, void *);
extern s32 func_L01_00424B88(void *, s32, f32, f32);
extern void func_L17_003B8658(u8 *);
extern void func_L17_003B8748(u8 *);
extern void func_L17_003B8B18(u8 *);
extern s32 D_001D545C;
extern f32 D_L17_001DE5C4;
__asm__(".extern D_L17_001DE5C4, 4");
extern s32 D_L17_001DE560;
__asm__(".extern D_L17_001DE560, 4");
extern s32 D_L17_001DE5A8;
__asm__(".extern D_L17_001DE5A8, 4");
extern s32 D_L17_001DE5A4;
__asm__(".extern D_L17_001DE5A4, 4");
typedef int Q_003B8400 __attribute__((mode(TI)));
static __inline__ void qcopy_003B8400(void *d, void *s) { *(Q_003B8400 *)d = *(Q_003B8400 *)s; }
extern u8 D_L17_002A3270[];

/* Update of what is probably an electric beam. It sets the start and end points and the number
   of segments, rebuilds the jagged points, stores the last few straight ahead of the moby,
   queues the draw callback and adds its light on the first frame. */
void func_L17_003B8400(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *parent;
    s32 i;
    vu0_v4 tmp;
    vu0_v4 point;

    func_0038D308(moby + 0xC0, moby + 0xF0);
    *(vu0_v4 *)(pvars + 0x10) = *(vu0_v4 *)pvars = *(vu0_v4 *)(moby + 0x10);
    parent = *(u8 **)(moby + 0xB8);
    if (parent != 0 && *(s16 *)(parent + 0xAA) == 0x1AF1) {
        vec_sub_ba(&tmp, *(u8 **)(parent + 0x68) + 0xD50, parent + 0x10);
        D_L17_001DE5C4 = func_0038CEA8(&tmp) / 15.0f;
    }
    *(f32 *)(pvars + 0x20) += (6.0f - *(f32 *)(pvars + 0x20)) * 0.084000006f + 12.0f;
    tmp.x = 0.0f;
    tmp.y = *(f32 *)(pvars + 0x20);
    tmp.z = 0.0f;
    vec_add_ab(pvars + 0x10, pvars, &tmp);
    tmp = *(vu0_v4 *)(pvars + 0x10);
    if (*(u8 **)(moby + 0xB8) != 0 && *(s16 *)(*(u8 **)(moby + 0xB8) + 0xAA) == 0x1AF1) {
        D_L17_001DE560 = func_00382498(0xD, 0x14);
        D_L17_001DE5A8 = 0x800030;
        D_L17_001DE5A4 = 0x7F007F;
    } else {
        switch (D_001D545C) {
        default:
            D_L17_001DE560 = func_00382468(20);
            break;
        case 4:
            D_L17_001DE560 = 20;
            break;
        case 11:
            D_L17_001DE560 = 20;
            break;
        }
    }
    func_L17_003B8658(moby);
    func_L17_003B8748(moby);
    for (i = D_L17_001DE560 - 4; i < D_L17_001DE560; i++) {
        func_0038CF68(&point, moby + 0xC0, D_L17_001DE5C4 * (f32)i);
        vec_add_ab(&point, &point, moby + 0x10);
        qcopy_003B8400(D_L17_002A3270 + *(s32 *)(pvars + 0x38) * 0x280 + i * 16, &point);
    }
    func_L01_00404A10(func_L17_003B8B18, moby);
    if (moby[0x20] == 0) {
        *(s32 *)(pvars + 0x24) = func_L01_00424B88(pvars, 0, 0.0f, 0.0f);
        moby[0x20] = 1;
        *(s32 *)(pvars + 0x2C) = D_L17_001DE560;
        *(s32 *)(pvars + 0x30) = -1;
    }
}
/* localdecomp:end func_L17_003B8400 */

/* localdecomp:start func_L17_003B8658 */
#include "vu0.h"
extern s32 D_L17_001DE560;
__asm__(".extern D_L17_001DE560, 4");
extern s32 D_L17_001DE564;
__asm__(".extern D_L17_001DE564, 4");
extern f32 D_L17_001DE568;
__asm__(".extern D_L17_001DE568, 4");
extern s32 D_L17_001DE56C;
__asm__(".extern D_L17_001DE56C, 4");
extern s32 D_L17_001DE570;
__asm__(".extern D_L17_001DE570, 4");
extern s32 D_L17_001DE580;
__asm__(".extern D_L17_001DE580, 4");
extern u8 D_L17_002A3270[];
extern void func_0038CF68(void *, void *, f32);

/* When the reset flag is set, lays the beam's points out in an even straight line from start to
   end and clears the wave phases. */
void func_L17_003B8658(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 span;
    vu0_v4 step;
    s32 i;
    u32 points;

    if (D_L17_001DE564 != 0) {
        D_L17_001DE564 = 0;
        vec_sub_ab(&span, pvars + 0x10, pvars);
        func_0038CF68(&step, &span, D_L17_001DE568 / (f32)D_L17_001DE560);
        points = *(s32 *)(pvars + 0x38) * 640;
        points += (u32)D_L17_002A3270;
        *(vu0_q *)points = *(vu0_q *)pvars;
        for (i = 1; i < D_L17_001DE560; i++) {
            vec_add_ba(&((vu0_v4 *)(D_L17_002A3270 + *(s32 *)(pvars + 0x38) * 640))[i],
                       &((vu0_v4 *)(D_L17_002A3270 + *(s32 *)(pvars + 0x38) * 640))[i - 1], &step);
        }
        D_L17_001DE56C = 0;
        D_L17_001DE570 = 0;
        D_L17_001DE580 = 0;
    }
}
/* localdecomp:end func_L17_003B8658 */

/* localdecomp:start func_L17_003B8748 */
#include "vu0.h"
extern f32 func_00382538(void);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_L01_0044AE78(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern u8 D_001D66B0;
extern f32 D_L17_001DE574;
__asm__(".extern D_L17_001DE574, 4");
extern f32 D_L17_001DE578;
__asm__(".extern D_L17_001DE578, 4");
extern f32 D_L17_001DE57C;
__asm__(".extern D_L17_001DE57C, 4");
extern f32 D_L17_001DE584;
__asm__(".extern D_L17_001DE584, 4");
extern f32 D_L17_001DE588;
__asm__(".extern D_L17_001DE588, 4");
extern f32 D_L17_001DE594;
__asm__(".extern D_L17_001DE594, 4");
extern f32 D_L17_001DE598;
__asm__(".extern D_L17_001DE598, 4");
__asm__(".extern D_L17_001DE560, 4");
__asm__(".extern D_L17_001DE568, 4");
__asm__(".extern D_L17_001DE56C, 4");
__asm__(".extern D_L17_001DE570, 4");
__asm__(".extern D_L17_001DE580, 4");
__asm__(".extern D_L17_001DE5C4, 4");
typedef struct { vu0_v4 v; u8 p10[8]; u8 b18; u8 b19; u16 h1A; u8 p1C[0x14]; } H_003B8748;
typedef struct { vu0_v4 a[20]; vu0_v4 b[20]; } R_003B8748;
extern R_003B8748 D_L17_002A3270_003B8748[];
static __inline__ void qcopy_003B8748(void *d, void *s) { *(vu0_q *)d = *(vu0_q *)s; }

/* Rebuilds the beam's two point strips for this frame: one randomly jittered along the moby's
   direction, and a second that adds a traveling wave around it. Every other point also fills a
   damage record. */
void func_L17_003B8748(u8 *moby) {
    u8 *pvars;
    vu0_v4 zero;
    vu0_v4 span;
    vu0_v4 delta;
    vu0_v4 segment;
    vu0_v4 side_offset;
    vu0_v4 point;
    H_003B8748 damage_info;
    f32 segment_fraction;
    s32 i;
    f32 index;
    f32 dz, dx, dy;
    f32 wave_phase, wave_height, side_angle, side_radius;

    segment_fraction = D_L17_001DE568 / (f32)D_L17_001DE560;
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)&D_L17_001DE56C = func_00382538();
    *(f32 *)&D_L17_001DE570 = func_00382538();
    *(f32 *)&D_L17_001DE580 = func_0038DAB8(*(f32 *)&D_L17_001DE580, D_L17_001DE584);
    qzero(&zero);
    *(s32 *)(pvars + 0x2C) = D_L17_001DE560;
    vec_sub_ba(&span, pvars + 0x10, pvars);
    func_0038CF68(&span, &span, 1.0f);
    func_0038CE20(&segment, &span, segment_fraction);
    qcopy_003B8748(&D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].a[0], moby + 0x10);
    qcopy_003B8748(&D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].b[0], moby + 0x10);
    for (i = 1; i < D_L17_001DE560; i++) {
        index = (f32)i;
        func_0038CF68(&point, moby + 0xC0, D_L17_001DE5C4 * index);
        vec_add_ab(&point, &point, moby + 0x10);
        dz = func_L01_00443A18(D_L17_001DE594, D_L17_001DE598);
        dx = func_L01_00443A18(D_L17_001DE594, D_L17_001DE598);
        dy = func_L01_00443A18(D_L17_001DE594, D_L17_001DE598);
        qcopy_003B8748(&D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].a[i], &point);
        D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].a[i].z += dz;
        D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].a[i].x += dx;
        D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].a[i].y += dy;
        vec_sub_ba(&delta, &D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].a[i],
                   &D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].a[i - 1]);
        wave_phase = func_L01_0044AE78(*(f32 *)&D_L17_001DE570 + index * D_L17_001DE574);
        wave_height = D_L17_001DE578 * func_0038D0B0(func_L01_0044AE78(*(f32 *)&D_L17_001DE580 + index * D_L17_001DE588));
        qcopy_003B8748(&D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].b[i],
                       &D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].a[i]);
        dz = wave_height * func_0038D0B0(wave_phase) + func_L01_00443A18(0.0f, 0.1f);
        D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].b[i].z += dz;
        side_angle = func_0038DAB8(func_0038D160(delta.x, delta.y), 1.5707964f);
        side_radius = D_L17_001DE57C * func_0038D098(wave_phase);
        side_offset.x = func_0038D098(side_angle) * side_radius;
        side_offset.y = func_0038D0B0(side_angle) * side_radius;
        side_offset.z = 0.0f;
        vec_add_ba(&D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].b[i],
                   &D_L17_002A3270_003B8748[*(s32 *)(pvars + 0x38)].b[i], &side_offset);
        if (i >= 2 && (i == D_L17_001DE560 - 1 || (i & 1) == 0)) {
            func_L01_00446760(&damage_info, moby, 1, 10.0f, &D_001D66B0);
            damage_info.h1A = *(u16 *)(moby + 0xAA);
        }
    }
}
/* localdecomp:end func_L17_003B8748 */
