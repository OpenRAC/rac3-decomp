#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct { s32 oclass; f32 x4; f32 x8; f32 xC; u8 x10; u8 pad11[3]; } PropKind;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct {
    f32 m[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    V4 axis;
    V4 r[4];
} S_3A9D00;
typedef struct {
    u8 pad0[0x140];
    f32 x140;
    f32 x144;
} S_1E1880;
typedef struct {
    s32 group_db6;
    s32 group_d9d;
} Vars_3A77F0;
typedef struct {
    f32 pos[4][4];
    u32 rgba[4];
    f32 uv[4][2];
    unsigned long count;
    unsigned long tex;
    unsigned long tex0;
    unsigned long alpha;
} Quad_3B5628;
typedef struct {
    s32 tie_group;
    s32 shrub_group;
    f32 ground_z;
    f32 health;
    u8 pad10[4];
    s32 fall_speed;
    s32 shake_timer;
    s32 sound_slot;
    s32 kind;
    f32 radius;
    f32 half_height;
    u8 pad2C[4];
    u128_t rest_position;
    u128_t x40;
    u8 links[0x10];
} Vars_3A97B8;
typedef struct {
    u8 pad0[0x10];
    V4 pos;
    u8 x20;
    u8 x21;
    u8 pad22[0xA];
    f32 scale;
    u8 pad30[4];
    u16 x34;
    u8 pad36[0x32];
    Vars_3A97B8 *vars;
    u8 pad6C[0x54];
    V4 xC0;
    V4 xD0;
    V4 xE0;
} Moby_3A97B8;
typedef struct {
    V4 a;
    V4 b;
    V4 c;
    V4 pos;
} Fx_3A7048;
typedef struct {
    u8 pad0[0xC];
    f32 xC;
    u8 pad10[6];
    u8 x16;
    u8 pad17[3];
    u8 x1A;
} Ent_3A7048;
typedef struct {
    s32 spline;
    f32 speed;
    f32 distance;
    f32 length;
    f32 segment_lengths[12];
} Vars_3A6688;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 pad30[4];
    u16 x34;
    u8 pad36[0x32];
    Vars_3A6688 *vars;
    u8 pad6C[0x2C];
    s32 x98;
    u8 pad9C[0x5C];
    f32 rotz;
} Moby_3A6688;

/* localdecomp:start func_L23_003A6688 */
#include "vu0.h"
extern f32 D_L23_001DE0B8;
__asm__(".extern D_L23_001DE0B8, 4");
extern f32 D_L23_001DE0BC;
__asm__(".extern D_L23_001DE0BC, 4");
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern s32 func_L01_00447490(void *, s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_004048D0(void *, void *);
f32 func_L23_003A6970(s32 index, f32 *lengths, s32 max);
void func_L23_003A6838(void *out, f32 dist, s32 idx, f32 *lens, s32 n);
void func_L23_003A6A60(u8 *);
void func_L23_003A6B98(u8 *self, f32 scale);

/* Update of a moby that flies along a spline at a constant step, easing toward the point on it
   and facing that way, and loops at the end. When func_L01_00447490 reports a hit it explodes,
   and from then on only queues its mark on the ground. */
void func_L23_003A6688(Moby_3A6688 *self)
{
    Vars_3A6688 *pvars = self->vars;
    vu0_v4 spline_point;
    vu0_v4 offset;

    if (self->state == 0) {
        self->scale *= 0.5f;
        pvars->distance = pvars->speed;
        pvars->length = func_L23_003A6970(pvars->spline, pvars->segment_lengths, 12);
        func_L01_004450F0(self, 1, -1);
    } else if (self->state == 1) {
        pvars->distance += D_L23_001DE0B8;
        if (pvars->distance > pvars->length)
            pvars->distance -= pvars->length;
        func_L23_003A6838(&spline_point, pvars->distance, pvars->spline, pvars->segment_lengths, 12);
        vec_sub_ab(&offset, &spline_point, &self->pos);
        func_0038CF68(&offset, &offset, D_L23_001DE0BC);
        vec_sub_ab(&self->pos, &spline_point, &offset);
        self->rotz = func_0038D160(spline_point.x - self->pos.x, spline_point.y - self->pos.y);
        if (func_L01_00447490(self, -1, 0) != 0) {
            func_L23_003A6B98((u8 *)&self->pos, 0.6f);
            self->rotz = func_003824E0(-3.1415927f, 3.1415927f);
            func_L01_004450F0(self, 2, -1);
        }
    } else if (self->state == 2) {
        if (func_L01_004561B8(self) != 0) {
            self->x98 = 0;
            self->x34 |= 0x41;
        }
        func_L01_004048D0(func_L23_003A6A60, self);
    }
}
/* localdecomp:end func_L23_003A6688 */

/* localdecomp:start func_L23_003A6838 */
#include "vu0.h"
typedef struct {
    s32 count;
    u8 pad4[0xC];
    V4 pts[1];
} Path_3A6838;
extern void *D_L23_0021D380[];
__asm__(".extern D_L23_001DE0C0, 4");
extern s32 D_L23_001DE0C0;
extern f32 func_0038CEA8(void *);
extern void func_003C4098(void *, void *, void *, f32);

/* Writes to out the point at distance dist along spline idx. Segment lengths come from lens for
   the first n segments and are measured otherwise; past the end out is left unchanged. */
void func_L23_003A6838(void *out, f32 dist, s32 spline_index, f32 *segment_lengths, s32 cached_count) {
    Path_3A6838 *spline;
    V4 start;
    V4 end;
    V4 delta;
    f32 length;
    s32 i;

    spline = D_L23_0021D380[spline_index];
    start = spline->pts[0];
    if (D_L23_001DE0C0 < spline->count) {
        D_L23_001DE0C0 = spline->count;
    }
    for (i = 1; i < spline->count; i++) {
        end = spline->pts[i];
        if (segment_lengths == 0 || cached_count < i) {
            vec_sub_ab(&delta, &end, &start);
            length = func_0038CEA8(&delta);
        } else {
            length = segment_lengths[i - 1];
        }
        if (dist < length) {
            func_003C4098(out, &start, &end, dist / length);
            return;
        }
        dist -= length;
        start = end;
    }
}
/* localdecomp:end func_L23_003A6838 */

/* localdecomp:start func_L23_003A6970 */
#include "vu0.h"
typedef struct {
    s32 count;
    u8 p4[0xC];
    vu0_v4 points[1];
} Path_003A6970;


extern void *D_L23_0021D380[];
extern f32 func_0038CEA8(void *);

/* Returns the total length of spline index, and stores the lengths of its first max segments in
   lengths when that is not null. */
f32 func_L23_003A6970(s32 spline_index, f32 *lengths, s32 max) {
    Path_003A6970 *spline = D_L23_0021D380[spline_index];
    vu0_v4 previous;
    vu0_v4 current;
    vu0_v4 delta;
    f32 total = 0.0f;
    f32 length;
    s32 i;

    previous = spline->points[0];
    for (i = 1; i < spline->count; i++) {
        current = spline->points[i];
        vec_sub_ab(&delta, &current, &previous);
        length = func_0038CEA8(&delta);
        total += length;
        if (lengths != 0 && i <= max) {
            lengths[i - 1] = length;
        }
        previous = current;
    }
    return total;
}
/* localdecomp:end func_L23_003A6970 */

/* localdecomp:start func_L23_003A6A60 */
/* 4 diff */
#include "vu0.h"


extern s32 D_L23_001DE0C8[2];
__asm__(".extern D_L23_001DE0C8, 8");
extern f32 D_L23_001DE0C4;
__asm__(".extern D_L23_001DE0C4, 4");
extern void func_0038D570(void *, void *);
extern long func_00389598(s32);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback: draws a flat textured quad at the moby's position, lifted 0.02 and turned with
   the moby. The texture is one of two, picked by the moby's address; probably a scorch mark left
   where it blew up. */
void func_L23_003A6A60(u8 *moby)
{
    f32 matrix[4][4] __attribute__((aligned(16)));
    Quad_3B5628 quad __attribute__((aligned(16)));
    f32 half_size;

    func_0038D570(matrix, moby + 0xC0);
    *(u128_t *)matrix[3] = *(u128_t *)(moby + 0x10);
    matrix[3][3] = 1.0f;
    matrix[3][2] += 0.02f;
    quad.tex = func_00389598(D_L23_001DE0C8[((s32)moby >> 8) % 2]);
    half_size = D_L23_001DE0C4;
    qzero(quad.pos[0]);
    qzero(quad.pos[1]);
    qzero(quad.pos[2]);
    qzero(quad.pos[3]);
    quad.uv[1][1] = 1.0f;
    quad.tex0 = 0xFF9000000379;
    quad.uv[0][0] = 0.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.count = 5;
    quad.uv[3][1] = 1.0f;
    quad.alpha = 0x8000000044;
    quad.uv[1][0] = 0.0f;
    quad.uv[2][1] = 0.0f;
    quad.rgba[3] = 0x50000000;
    quad.rgba[2] = 0x50000000;
    quad.pos[0][3] = 1.0f;
    quad.pos[1][3] = 1.0f;
    quad.rgba[1] = 0x50000000;
    quad.rgba[0] = 0x50000000;
    quad.pos[2][3] = 1.0f;
    quad.pos[0][0] = -half_size;
    quad.pos[2][1] = -half_size;
    quad.pos[1][1] = half_size;
    quad.pos[3][3] = 1.0f;
    quad.pos[3][0] = half_size;
    func_003D2DA0(&quad, matrix[0], 0);
}
/* localdecomp:end func_L23_003A6A60 */

/* localdecomp:start func_L23_003A6B98 */
extern u8 D_L23_001FDA19[];
extern u8 *D_L23_001FB440[];
extern s32 D_L23_001DE0D0;
__asm__(".extern D_L23_001DE0D0, 4");
extern s32 func_003A4FF8(u8 *, s32, s32, void *, s32);
extern void func_L04_004BA9F8(s32, s32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Makes an explosion of the given scale at a position: starts a sound there (with
   func_L04_004BA9F8 applied to it when scale is over 1.5) and spawns the explosion, adding more
   to it for larger scales. */
void func_L23_003A6B98(u8 *position, f32 scale)
{
    s32 sound_slot;

    sound_slot = func_003A4FF8(*(u8 **)(D_L23_001FB440[D_L23_001FDA19[0]] + 0x28), 0, 0, position, 0x400);
    if (sound_slot >= 0 && scale > 1.5f)
        func_L04_004BA9F8(sound_slot, D_L23_001DE0D0);
    func_L01_003303B8(position, scale > 1.5f, 4, 10, 2, 10, 20, 4, scale, 0.0f, 0.0f, 0.0f,
                      0, 1, scale > 2.0f, 0, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x70000000, 0x700020FF, 0x8FAF,
                      0x70303280, 0x7F004020, 0x280000FF, 0x3064FF, 0);
}
/* localdecomp:end func_L23_003A6B98 */

/* localdecomp:start func_L23_003A6D18 */
extern s32 D_L23_001DE0D8;
__asm__(".extern D_L23_001DE0D8, 4");
extern s32 D_L23_001DEC40;

/* Sets the moby's pitch (+0xF4) from the frame counter, so that it turns a full circle every
   D_L23_001DE0D8 frames. */
void func_L23_003A6D18(u8 *moby)
{
    *(f32 *)(moby + 0xF4) = (f32)(D_L23_001DEC40 % D_L23_001DE0D8) * 6.2831855f / (f32)D_L23_001DE0D8 + -3.1415927f;
}
/* localdecomp:end func_L23_003A6D18 */

/* localdecomp:start func_L23_003A6D70 */
extern f32 D_L23_001DE0DC;
extern f32 D_L23_001DE0E0;
__asm__(".extern D_L23_001DE0DC, 4");
__asm__(".extern D_L23_001DE0E0, 4");
extern s32 func_L01_00456250(void *);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_L01_00448890(u8 *a0, u8 *a1, f32 f12, f32 f13, f32 f14, f32 f15, s32 a2);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Update of a swinging part: once the moby is triggered it turns its yaw to +80 degrees, playing
   sound 0 as the turn starts, then sets bit 2 of the flags at +0x34. */
void func_L23_003A6D70(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        if (func_L01_00456250(moby) != 0) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            func_003A52A0(0, 0, moby);
            *(s32 *)pvars = 0;
        }
        if (func_L01_00448890(moby + 0xF8, pvars, 1.3962634f, D_L23_001DE0DC, D_L23_001DE0DC, D_L23_001DE0E0, 0) <= 0.0f) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
}
/* localdecomp:end func_L23_003A6D70 */

/* localdecomp:start func_L23_003A6E68 */
extern f32 D_L23_001DE0E4;
extern f32 D_L23_001DE0E8;
__asm__(".extern D_L23_001DE0E4, 4");
__asm__(".extern D_L23_001DE0E8, 4");
extern s32 func_L01_00456250(void *);
extern s32 func_L01_004561B8(u8 *);
extern f32 func_L01_00448890(u8 *a0, u8 *a1, f32 f12, f32 f13, f32 f14, f32 f15, s32 a2);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Like func_L23_003A6D70, but turns the yaw to -80 degrees and plays no sound. */
void func_L23_003A6E68(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        if (func_L01_00456250(moby) != 0) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            *(s32 *)pvars = 0;
        }
        if (func_L01_00448890(moby + 0xF8, pvars, -1.3962634f, D_L23_001DE0E4, D_L23_001DE0E4, D_L23_001DE0E8, 0) >= 0.0f) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
}
/* localdecomp:end func_L23_003A6E68 */

/* localdecomp:start func_L23_003A6F50 */
__asm__(".extern D_L23_001DE0EC, 4");
__asm__(".extern D_L23_001DE0F0, 4");
extern f32 D_L23_001DE0EC;
extern f32 D_L23_001DE0F0;
extern s32 func_L01_00456250(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern f32 func_L01_00448890(u8 *a0, u8 *a1, f32 f12, f32 f13, f32 f14, f32 f15, s32 a2);

/* Update of a flap that holds its pitch (+0xF4) at 90 degrees until the moby is triggered, then
   plays sound 0, turns it down to 0 and stays there. */
void func_L23_003A6F50(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (moby[0x20] == 0) {
        *(s32 *)pvars = 0;
        func_L01_004450F0(moby, 1, -1);
    } else if (moby[0x20] == 1) {
        *(f32 *)(moby + 0xF4) = 1.5707964f;
        if (func_L01_00456250(moby)) {
            func_003A52A0(0, 0, moby);
            func_L01_004450F0(moby, 2, -1);
        }
    } else if (moby[0x20] == 3) {
        *(f32 *)(moby + 0xF4) = 0.0f;
        *(u16 *)(moby + 0x34) |= 2;
    } else if (moby[0x20] == 2) {
        func_L01_00448890(moby + 0xF4, pvars, 0.0f, D_L23_001DE0EC, D_L23_001DE0EC, D_L23_001DE0F0, 0);
        if (*(f32 *)(moby + 0xF4) == 0.0f)
            func_L01_004450F0(moby, 3, -1);
    }
}
/* localdecomp:end func_L23_003A6F50 */

/* localdecomp:start func_L23_003A7048 */
#include "vu0.h"
#include "structs/hero.h"
extern u16 **D_L23_001D676C;
__asm__(".extern D_L23_001D676C, 16");
extern u8 *D_L23_001DFF08;
__asm__(".extern D_L23_001DFF08, 16");
extern u8 *D_L23_001DFF10;
__asm__(".extern D_L23_001DFF10, 16");
extern u8 *D_L23_001DE2D0;
extern s32 D_L23_001DEC40;
extern struct Hero D_001A4BE0;
extern void func_L23_003A7A90(u8 *);
extern f32 func_L01_0040E570(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L01_004AADE8(s32, s32, void *, s32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_L01_00404808(void (*)(u8 *), u8 *);
extern void func_L23_003A6B98(u8 *, f32);
extern void func_L23_003A77F0(u8 *);
extern u8 *func_L23_003A7908(u8 *, u8 *, vu0_q *);

/* Update of a pair of destructible shrub groups. Every third frame it checks one group against
   the hero and the moby in D_L23_001DE2D0: shrubs of the first that are touched explode and are
   rewritten with a new rotation and size; shrubs of the second are marked and replaced by a
   thrown moby with a burst of particles. */
void func_L23_003A7048(u8 *moby)
{
    s32 *groups = *(s32 **)(moby + 0x68);
    Ent_3A7048 *shrub;
    Fx_3A7048 *matrix;
    f32 scale;
    s32 i;

    if (moby[0x20] == 0) {
        func_L23_003A77F0(moby);
    } else if (moby[0x20] == 2) {
        return;
    }
    if (groups[0] >= 0 && D_L23_001DEC40 % 3 == 1) {
        u16 *member =  D_L23_001D676C[groups[0]];
        while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D676C[groups[0]])) {
            shrub = (Ent_3A7048 *)(D_L23_001DFF08 + ((*member & 0x7FFF) << 5));
            if (shrub == 0)
                break;
            if (!(shrub->x16 & 1)) {
                matrix = (Fx_3A7048 *)(D_L23_001DFF10 + ((*member & 0x7FFF) << 6));
                if ((fabs_asm(matrix->pos.z - D_001A4BE0.pos.z) < 0.5f &&
                     func_L01_0040E570(&matrix->pos, &D_001A4BE0.pos) < 4.0f) ||
                    (fabs_asm(matrix->pos.z - *(f32 *)(D_L23_001DE2D0 + 0x18)) < 0.5f &&
                     func_L01_0040E570(&matrix->pos, D_L23_001DE2D0 + 0x10) < 4.0f)) {
                    f32 ang;

                    func_L23_003A6B98((u8 *)&matrix->pos, shrub->xC * 0.75f);
                    scale = shrub->xC * 2.0f * func_003824E0(0.9f, 1.1f);
                    ang = func_003824E0(-3.1415927f, 3.1415927f);
                    matrix->a.x = func_0038D098(ang) * scale;
                    matrix->a.y = func_0038D0B0(ang) * scale;
                    matrix->a.z = 0.0f;
                    matrix->b.x = func_0038D098(func_0038DAB8(ang, 1.5707964f)) * scale;
                    matrix->b.y = func_0038D0B0(func_0038DAB8(ang, 1.5707964f)) * scale;
                    qzero(&matrix->c);
                    matrix->b.z = 0.0f;
                    matrix->c.z = scale;
                    matrix->pos.z += 0.2f / scale;
                    matrix->pos.w = 1.0f;
                    shrub->x16 |= 1;
                }
            }
            member++;
        }
    }
    if (groups[1] >= 0 && D_L23_001DEC40 % 3 == 2) {
        u16 *member;
        s32 id;
        member =  D_L23_001D676C[groups[1]];
        while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D676C[groups[1]])) {
            id = *member & 0x7FFF;
            shrub = (Ent_3A7048 *)(D_L23_001DFF08 + (id << 5));
            if (shrub == 0)
                break;
            if (!(shrub->x16 & 1)) {
                V4 vel;
                V4 start_velocity;
                V4 end_velocity;
                s32 touched = 0;

                matrix = (Fx_3A7048 *)(D_L23_001DFF10 + (id << 6));
                if (fabs_asm(matrix->pos.z - D_001A4BE0.pos.z) < 0.5f &&
                    func_L01_0040E570(&matrix->pos, &D_001A4BE0.pos) < 4.0f) {
                    f32 ang;

                    touched = 1;
                    ang = func_0038D160(matrix->pos.x - D_001A4BE0.pos.x, matrix->pos.y - D_001A4BE0.pos.y);
                    func_0038DAB8(ang, func_003824E0(-0.5235988f, 0.5235988f));
                    vel.x = func_0038D098(ang) * func_003824E0(0.080000006f, 0.16000001f);
                    vel.y = func_0038D0B0(ang) * func_003824E0(0.080000006f, 0.16000001f);
                    vel.z = 0.0f;
                    vec_add_ba(&vel, &vel, &D_001A4BE0.vel);
                    vel.z = 0.080000006f;
                } else if (fabs_asm(matrix->pos.z - *(f32 *)(D_L23_001DE2D0 + 0x18)) < 0.5f &&
                           func_L01_0040E570(&matrix->pos, D_L23_001DE2D0 + 0x10) < 4.0f) {
                    f32 ang;

                    touched = 1;
                    ang = func_0038D160(matrix->pos.x - *(f32 *)(D_L23_001DE2D0 + 0x10),
                                        matrix->pos.y - *(f32 *)(D_L23_001DE2D0 + 0x14));
                    func_0038DAB8(ang, func_003824E0(-0.5235988f, 0.5235988f));
                    vel.x = func_0038D098(ang) * func_003824E0(0.080000006f, 0.16000001f);
                    vel.y = func_0038D0B0(ang) * func_003824E0(0.080000006f, 0.16000001f);
                    vel.z = 0.0f;
                    vec_add_ab(&vel, &vel, *(u8 **)(D_L23_001DE2D0 + 0x68) + 0x110);
                    vel.z = 0.080000006f;
                }
                if (touched) {
                    shrub->x16 |= 1;
                    func_L23_003A7908((u8 *)shrub, (u8 *)matrix, (vu0_q *)&vel);
                    func_L01_004AADE8(0x10, 0, 0, 0);
                    qzero(&start_velocity);
                    qzero(&end_velocity);
                    for (i = 0; i < 12; i++) {
                        start_velocity.x = func_003824E0(-0.10000001f, 0.20000002f);
                        start_velocity.y = func_003824E0(-0.10000001f, 0.20000002f);
                        start_velocity.z = func_003824E0(0.10000001f, 0.20000002f);
                        end_velocity.w = start_velocity.w = func_003824E0(0.1f, 0.4f);
                        end_velocity.z = 0.0f;
                        func_L01_00463378(&matrix->pos, &start_velocity, &end_velocity,
                                          func_0038DBD8(0x80004080, 0x80408080, func_003824E0(0.0f, 1.0f)),
                                          func_0038DBD8(0x4080, 0x408080, func_003824E0(0.0f, 1.0f)),
                                          func_00382498(1, 8), func_00382498(8, 0x11),
                                          func_00382498(0xC, 0x19), 0x1003C);
                    }
                }
            }
            member++;
        }
    }
    /* The draw callback shows what is left of both groups. */
    func_L01_00404808(func_L23_003A7A90, moby);
}
/* localdecomp:end func_L23_003A7048 */

/* localdecomp:start func_L23_003A77F0 */
extern u16 **D_L23_001D676C;
__asm__(".extern D_L23_001D676C, 16");
extern s32 D_L23_001D6770;
__asm__(".extern D_L23_001D6770, 16");
extern u8 *D_L23_001DFF08;
__asm__(".extern D_L23_001DFF08, 16");
extern s16 D_L23_00236230[];


/* Finds the two shrub groups the moby manages, the first holding at least four shrubs of class
   0xDB6 and the second at least four of class 0xD9D, stores their indices (or -1) in pvars and
   moves to state 1. */
void func_L23_003A77F0(u8 *moby) {
    Vars_3A77F0 *groups = *(Vars_3A77F0 **)(moby + 0x68);
    s32 i;
    s32 count_db6;
    s32 count_d9d;
    u16 *member;
    u8 *shrub;
    s16 oclass;

    groups->group_db6 = -1;
    groups->group_d9d = -1;
    for (i = 0; i < D_L23_001D6770; i++) {
        member = D_L23_001D676C[i];
        count_db6 = 0;
        count_d9d = 0;
        while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D676C[i])) {
            shrub = D_L23_001DFF08 + ((*member & 0x7FFF) << 5);
            if (shrub == 0)
                break;
            oclass = D_L23_00236230[shrub[0x1A]];
            if (oclass == 0xD9D) {
                count_d9d++;
            } else if (oclass == 0xDB6) {
                count_db6++;
            }
            if (count_d9d >= 4) {
                groups->group_d9d = i;
                break;
            }
            if (count_db6 >= 4) {
                groups->group_db6 = i;
                break;
            }
            member++;
        }
        if (groups->group_db6 >= 0 && groups->group_d9d >= 0)
            break;
    }
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L23_003A77F0 */

/* localdecomp:start func_L23_003A7908 */
#include "vu0.h"
extern s16 D_L23_00236230[];
extern s32 D_L23_001DE120;
__asm__(".extern D_L23_001DE120, 4");
extern s32 D_L23_001DE124;
__asm__(".extern D_L23_001DE124, 4");
extern s32 D_L23_001DE128;
__asm__(".extern D_L23_001DE128, 4");
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(void *, void *);
extern void func_L01_0044E820(void *, s32);
extern f32 func_0038CEA8(void *);
extern void func_0038D308(void *, void *);
extern void func_003C7DD8(void *);
extern f32 func_0038D0B0(f32);
extern void func_L01_00443B88(f32 *, f32, f32);
extern void func_L01_003F7CE0(u8 *, s32, s32, vu0_q *, vu0_q *, s32, s32, f32);
extern void func_L01_002FFF00(u8 *);

/* Spawns the loose moby that replaces a knocked-over shrub (class 0x1BD6 or 0x1BD7, chosen by
   the shrub's class), placed, scaled and colored, and throws it as debris with the given
   velocity and a small spin. Returns it, or null. */
u8 *func_L23_003A7908(u8 *shrub, u8 *matrix, vu0_q *velocity)
{
    s32 oclass = -1;
    s16 shrub_class = D_L23_00236230[shrub[0x1A]];
    u8 *moby;
    f32 spin_sine;
    f32 spin[4];

    if (shrub_class == D_L23_001DE124) {
        oclass = 0x1BD6;
    }
    if (shrub_class == D_L23_001DE128) {
        oclass = 0x1BD7;
    }
    if (oclass < 0) {
        return 0;
    }
    moby = func_003C24B0(oclass, 0x80);
    if (moby != 0) {
        func_L01_00456160(moby, 0);
        func_L01_0044E820(moby, D_L23_001DE120);
        *(f32 *)(moby + 0x2C) *= func_0038CEA8(matrix + 0x20);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(matrix + 0x30);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        func_003C7DD8(moby);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x100) & ~0x30;
        *(void (**)(u8 *))(moby + 0x64) = func_L01_002FFF00;
        *(s32 *)(moby + 0x98) = 0;
        *(s32 *)(*(u8 **)(moby + 0x68) + 0x54) = 0;
        spin_sine = func_0038D0B0(0.0069813174f);
        func_L01_00443B88(spin, spin_sine, spin_sine);
        spin[3] = sqrt_asm(1.0f - spin_sine * spin_sine);
        func_L01_003F7CE0(moby, 2, 0, velocity, (vu0_q *)spin, 0xFF, 0x96, 15.0f);
        *(u16 *)(moby + 0x34) &= ~2;
    }
    return moby;
}
/* localdecomp:end func_L23_003A7908 */

/* localdecomp:start func_L23_003A7A90 */
extern u16 **D_L23_001D676C_3A7A90;
__asm__(".extern D_L23_001D676C_3A7A90, 4");
extern u8 *D_L23_001DFF10;
__asm__(".extern D_L23_001DFF10, 16");
extern u8 D_L23_001E1A40[];
extern s32 D_L23_001DE118[2];
__asm__(".extern D_L23_001DE118, 8");
extern f32 D_L23_001DE0F8;
__asm__(".extern D_L23_001DE0F8, 4");
extern f32 D_L23_001DE0FC;
__asm__(".extern D_L23_001DE0FC, 4");
extern f32 D_L23_001DE100;
__asm__(".extern D_L23_001DE100, 4");
extern s32 D_L23_001DE104;
__asm__(".extern D_L23_001DE104, 4");
extern s32 D_L23_001DE108;
__asm__(".extern D_L23_001DE108, 4");
extern f32 D_L23_001DE10C;
__asm__(".extern D_L23_001DE10C, 4");
extern f32 D_L23_001DE110;
__asm__(".extern D_L23_001DE110, 4");
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_L01_0040E570(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern long func_00389598(s32);
extern void func_003D2DA0(void *, void *, s32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);

/* Draw callback for the two shrub groups: a flat quad on each broken shrub of the first group,
   and a camera-facing quad in front of each still standing shrub of the second, colored by its
   class. Both fade out with distance and are skipped when far to the side of the view. */
void func_L23_003A7A90(u8 *moby)
{
    s32 *groups = *(s32 **)(moby + 0x68);
    Quad_3B5628 quad;
    V4 axis;
    V4 matrix[4];
    u16 *member;
    u8 *shrub;
    u8 *shrub_matrix;
    s32 index = 0;
    s32 last_texture = -1;
    s32 texture;
    s32 color;
    s32 base_color;
    f32 direction;
    f32 view_angle;
    f32 height;

    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    qzero(quad.pos[0]);
    quad.tex0 = 0xFF9000000379L;
    qzero(quad.pos[2]);
    quad.count = 5;
    quad.alpha = 0x8000000044L;
    quad.pos[0][0] = -1.0f;
    qzero(quad.pos[1]);
    quad.pos[0][3] = 1.0f;
    quad.pos[2][1] = -1.0f;
    quad.pos[1][1] = 1.0f;
    quad.pos[1][3] = 1.0f;
    quad.pos[2][3] = 1.0f;
    qzero(quad.pos[3]);
    quad.pos[3][0] = 1.0f;
    quad.pos[3][3] = 1.0f;
    if (groups[0] >= 0) {
        member = D_L23_001D676C_3A7A90[groups[0]];
        while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D676C[groups[0]])) {
            shrub = D_L23_001DFF08 + ((*member & 0x7FFF) << 5);
            if (shrub == 0)
                break;
            index++;
            if (shrub[0x16] & 1) {
                f32 dist;

                shrub_matrix = D_L23_001DFF10 + ((*member & 0x7FFF) << 6);
                direction = func_0038D160(*(f32 *)(shrub_matrix + 0x30) - *(f32 *)&D_L23_001E1A40[0],
                                    *(f32 *)(shrub_matrix + 0x34) - *(f32 *)&D_L23_001E1A40[4]);
                view_angle = func_0038DBA0(*(f32 *)&D_L23_001E1A40[0x18], direction);
                dist = func_L01_0040E570(shrub_matrix + 0x30, D_L23_001E1A40);
                if (!(view_angle > 1.2217305f && dist > 64.0f) && !(dist > 1600.0f)) {
                    if (dist > 1024.0f) {
                        color = func_0038DBD8(0x50000000, 0, (dist - 1024.0f) / (1600.0f - 1024.0f));
                        quad.rgba[3] = color;
                        quad.rgba[2] = color;
                        quad.rgba[1] = color;
                        quad.rgba[0] = color;
                    } else {
                        quad.rgba[3] = 0x50000000;
                        quad.rgba[2] = 0x50000000;
                        quad.rgba[1] = 0x50000000;
                        quad.rgba[0] = 0x50000000;
                    }
                    texture = D_L23_001DE118[index % 2];
                    if (texture != last_texture) {
                        quad.tex = func_00389598(texture);
                        last_texture = texture;
                    }
                    func_003D2DA0(&quad, shrub_matrix, 0);
                }
            }
            member++;
        }
    }
    quad.tex = func_00389598(0x6B);
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 1.0f;
    quad.uv[1][1] = 0.0f;
    quad.uv[2][0] = 0.0f;
    quad.uv[2][1] = 1.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    quad.pos[0][0] = -0.5f;
    *(u128_t *)&axis = 0;
    quad.pos[2][0] = -0.5f;
    quad.pos[0][1] = 1.0f;
    quad.pos[1][0] = 0.5f;
    quad.pos[3][0] = 0.5f;
    quad.pos[1][1] = 1.0f;
    quad.pos[2][1] = 0.0f;
    quad.pos[3][1] = 0.0f;
    axis.z = 1.0f;
    axis.w = 1.0f;
    if (groups[1] >= 0) {
        member = D_L23_001D676C_3A7A90[groups[1]];
        while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D676C[groups[1]])) {
            shrub = D_L23_001DFF08 + ((*member & 0x7FFF) << 5);
            if (shrub == 0)
                break;
            if (!(shrub[0x16] & 1)) {
                f32 dist;

                height = D_L23_001DE10C;
                base_color = D_L23_001DE104;
                if (D_L23_00236230[shrub[0x1A]] == 0xD9D) {
                    height = D_L23_001DE110;
                    base_color = D_L23_001DE108;
                }
                shrub_matrix = D_L23_001DFF10 + ((*member & 0x7FFF) << 6);
                direction = func_0038D160(*(f32 *)(shrub_matrix + 0x30) - *(f32 *)&D_L23_001E1A40[0],
                                    *(f32 *)(shrub_matrix + 0x34) - *(f32 *)&D_L23_001E1A40[4]);
                view_angle = func_0038DBA0(*(f32 *)&D_L23_001E1A40[0x18], direction);
                dist = func_L01_0040E570(shrub_matrix + 0x30, D_L23_001E1A40);
                if (!(view_angle > 1.2217305f && dist > 64.0f) && !(dist > D_L23_001DE100)) {
                    if (dist > D_L23_001DE0FC) {
                        color = func_0038DBD8(base_color, 0, (dist - D_L23_001DE0FC) / (D_L23_001DE100 - D_L23_001DE0FC));
                        quad.rgba[3] = color;
                        quad.rgba[2] = color;
                        quad.rgba[1] = color;
                        quad.rgba[0] = color;
                    } else {
                        quad.rgba[3] = base_color;
                        quad.rgba[2] = base_color;
                        quad.rgba[1] = base_color;
                        quad.rgba[0] = base_color;
                    }
                    matrix[2].x = func_0038D098(direction);
                    matrix[2].y = func_0038D0B0(direction);
                    matrix[2].z = 0.0f;
                    func_0038CE20(&matrix[1], &axis, height);
                    func_0038CE90(&matrix[0], &matrix[1], &matrix[2]);
                    matrix[3].x = func_0038D098(direction) * -D_L23_001DE0F8;
                    matrix[3].y = func_0038D0B0(direction) * -D_L23_001DE0F8;
                    matrix[3].z = 0.0f;
                    vec_add_ba(&matrix[3], &matrix[3], shrub_matrix + 0x30);
                    func_003D2DA0(&quad, &matrix[0], 0);
                }
            }
            member++;
        }
    }
}
/* localdecomp:end func_L23_003A7A90 */

/* localdecomp:start func_L23_003A8028 */
typedef struct { u8 pad0[0x24]; f32 x24; } Cls_3A8028;
typedef struct { u8 pad0[0x2C]; f32 damage; } Hit_3A8028;
typedef struct {
    u8 pad0[0x10];
    V4 pos;
    u8 x20;
    u8 pad21[2];
    u8 x23;
    Cls_3A8028 *cls;
    u8 pad28[4];
    f32 scale;
    u8 x30;
    u8 pad31[3];
    u16 x34;
    u8 pad36[0x46];
    u16 x7C;
    u8 pad7E[0x18];
    u16 timer;
    u8 pad98[0x10];
    u8 xA8;
    u8 padA9;
    s16 xAA;
    u8 padAC[0x14];
    V4 xC0;
    u8 padD0[0x28];
    f32 xF8;
} Moby_3A8028;
typedef struct {
    s32 tie_group;
    s32 shrub_group;
    f32 ground_z;
    f32 health;
    u8 pad10[4];
    f32 fall_speed;
    s32 shake_timer;
    s32 sound_slot;
    s32 kind;
    u8 pad24[8];
    s32 dust_alpha;
    f32 rest_x;
    f32 rest_y;
    u8 pad38[0x18];
    u8 links[0x10];
} Vars_3A8028;

extern struct Hero D_001A4BE0;
extern u8 D_001A30B0[];
extern PropKind D_L23_002BC7F8[];
extern u8 D_L23_001E1A40[];
extern s32 D_L23_001DEC40;
__asm__(".extern D_L23_001DEC40, 16");
extern s32 D_L23_001DEC40_3A8028;
__asm__(".extern D_L23_001DEC40_3A8028, 4");
extern s32 D_L23_001DE130;
__asm__(".extern D_L23_001DE130, 4");
extern s32 D_L23_001DE134;
__asm__(".extern D_L23_001DE134, 4");
extern V4 D_L23_001DE140[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE140, 4");
extern s32 D_L23_001D66B0[2];
__asm__(".extern D_L23_001D66B0, 16");
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern u16 **D_L23_001D676C;
__asm__(".extern D_L23_001D676C, 16");
extern u8 *D_L23_001DFF08;
__asm__(".extern D_L23_001DFF08, 16");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");

extern void func_L23_003A97B8(Moby_3A97B8 *);
extern void func_L23_003A9D00(u8 *);
extern u8 *func_L23_00453470(void *, void *, s32, s32, float, float, s32, float);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D160(f32, f32);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_00448070(s32, s32, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L01_004561B8(u8 *);
extern void func_L02_00429840(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void func_L01_0044F450(void *, void *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L01_00404808(void (*)(u8 *), u8 *);
extern void func_003A4F28(s32);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_004398C8(void *, s32, void *);
extern void func_L01_00439880(void *, s32 *, s32 *);
extern u8 *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_0013D3E0(void);

/* Update of a breakable hanging prop that takes the place of a tie. Hits shake it and shed
   pieces and particles; at no health it drops, trailing debris, and once on the ground it
   settles with dust, marking its shrub group and tie group. */
void func_L23_003A8028(Moby_3A8028 *moby)
{
    Vars_3A8028 *pvars = (Vars_3A8028 *)*(void **)((u8 *)moby + 0x68);
    Hit_3A8028 *hit;
    V4 a, b, c, d, e, g, f, m, k;
    s32 i, alpha, bangle, j, k5, i2b, i3b;
    s32 bangle_mask, bangle_count;
    f32 half_width, base_width, size, direction, fade, fade_in, fade_out, spin;
    u16 *member;
    u8 *sound_slot_entry;

    if (pvars->tie_group < 0)
        return;
    switch (moby->x20) {
    case 0:
        func_L23_003A97B8((Moby_3A97B8 *)moby);
        break;
    case 1:
        func_0038CAD0(&pvars->shake_timer);
        if (D_L23_002BC7F8[pvars->kind].oclass == 0x1D20 &&
            (D_L23_001DEC40 & 3) == (((s32)moby >> 8) & 3)) {
            for (i = 0; i < 3; i++) {
                func_0038CE20(&a, &D_L23_001DE140[i], moby->scale / moby->cls->x24);
                func_0038D000(&a, &a, &moby->xC0);
                vec_add_ab(&a, &a, &moby->pos);
                b.x = func_L01_00443A18(0.0f, 0.0060000005f);
                b.y = func_L01_00443A18(0.0f, 0.0060000005f);
                b.z = 0.080000006f;
                b.w = 0.8f;
                c = b;
                c.w = 1.6f;
                func_L01_00463378(&a, &b, &c, 0x80000000, 0x60202020, 1, 0x32, 0x19, -1);
            }
        }
        hit = (Hit_3A8028 *)func_L01_00447490(moby, -1, 0);
        if (hit != 0) {
            if (D_L23_001DEC40_3A8028 >= D_L23_001DE134 && pvars->shake_timer <= 0 && 3.0f < hit->damage) {
                func_003A52A0(1, 0x10, moby);
                pvars->health -= hit->damage;
                pvars->shake_timer = D_L23_001DE130;
                D_L23_001DE134 = D_L23_001DEC40 + pvars->shake_timer;
                moby->x34 &= ~0x10;
                if (D_001A4BE0.pos.z - pvars->ground_z < 0.5f) {
                    f32 hero_direction, half_size, corner_distance;

                    hero_direction = func_0038D160(D_001A4BE0.hand_history[14][1].x - moby->pos.x, D_001A4BE0.hand_history[14][1].y - moby->pos.y);
                    half_size = moby->scale * 0.5f / moby->cls->x24;
                    corner_distance = half_size * half_size;
                    corner_distance = sqrt_asm(corner_distance + corner_distance);
                    a.x = moby->pos.x + corner_distance * func_0038D098(hero_direction);
                    a.y = moby->pos.y + corner_distance * func_0038D0B0(hero_direction);
                    a.z = D_001A4BE0.hand_history[14][1].z < moby->pos.z + half_size * 20.0f ? D_001A4BE0.hand_history[14][1].z : moby->pos.z + half_size * 20.0f;
                    vec_sub_ab(&b, &D_001A4BE0.hand_history[14][1], &a);
                    func_0038CF68(&b, &b, 1.0f);
                    *(u128_t *)&c = 0;
                    c.z = 1.0f;
                    c.w = 1.0f;
                    g = b;
                    func_0038CE90(&d, &c, &g);
                    func_0038CE90(&e, &g, &d);
                    qzero(&c);
                    vec_sub_ab(&f, &a, &moby->pos);
                    func_L02_00429840(moby, &a, 1.0f, 10, 1, D_L23_001D66B0, 3.0f, 1.75f, 2.25f, 0x50604040, 0, 0xB4);
                    for (j = 7; j >= 0; j--) {
                        f32 angle = func_003824E0(-3.1415927f, 3.1415927f);
                        f32 floor_z;

                        m.x = func_003824E0(0.10000001f, 0.20000002f) * func_0038D098(angle);
                        m.y = func_003824E0(0.10000001f, 0.20000002f) * func_0038D0B0(angle);
                        m.z = func_003824E0(0.020000001f, 0.040000003f);
                        func_0038D000(&m, &m, &d);
                        func_0038CE20(&k, &m, 0.25f);
                        k.z = -0.10000001f;
                        func_L01_00463378(&a, &m, &k, func_0038DBD8(0x80202020, 0x80707070, func_003824E0(0.0f, 1.0f)), 0x40707070, 4, ((func_00382468(0x1E) + 0x1E) * 5 + 2) / 6, 4, -1);
                        size = func_003824E0(0.05f, 0.2f);
                        floor_z = pvars->ground_z - 1.0f;
                        func_L23_00453470(&a, &m, 0, 0x80606060, size, floor_z, func_00382498(1, 2), 0.004f);
                    }
                }
            }
            moby->xA8 = 0xFF;
        }
        if (pvars->shake_timer > 0) {
            f32 angle = func_003824E0(-3.1415927f, 3.1415927f);
            f32 half_extent;
            f32 shake = (f32)(pvars->shake_timer - 1) / (f32)D_L23_001DE130;
            shake = shake * 0.24000001f;
            a.x = pvars->rest_x - moby->pos.x + shake * func_0038D098(angle);
            a.y = pvars->rest_y - moby->pos.y + shake * func_0038D0B0(angle);
            a.z = 0.0f;
            a.w = 1.0f;
            vec_add_ab(&moby->pos, &moby->pos, &a);
            func_L01_0044F450(moby, pvars->links);
            half_extent = moby->scale * 0.5f / moby->cls->x24;
            for (k5 = 5; k5 >= 0; k5--) {
                a = moby->pos;
                a.z = func_003824E0(pvars->ground_z, moby->pos.z);
                if (func_00382468(2) != 0) {
                    a.x += (f32)(func_00382498(0, 1) * 2 - 1) * (half_extent + 0.24000001f);
                    a.y += func_003824E0(-half_extent, half_extent);
                } else {
                    a.y += (f32)(func_00382498(0, 1) * 2 - 1) * (half_extent + 0.24000001f);
                    a.x += func_003824E0(-half_extent, half_extent);
                }
                vec_sub_ab(&b, &a, &moby->pos);
                b.z = 0.0f;
                func_0038CF68(&b, &b, func_003824E0(0.0f, 0.020000001f));
                qzero(&c);
                b.w = 0.6f;
                c.z = -0.16000001f;
                c.w = 0.75f;
                func_L01_00463378(&a, &b, &c, func_0038DBD8(0x60202020, 0x60707070, func_003824E0(0.0f, 1.0f)), 0x30707070, 4, ((func_00382468(0x1E) + 0x1E) * 5 + 2) / 6, 4, -1);
            }
        }
        if (pvars->health <= 0.0f)
            func_L01_004450F0((u8 *)moby, 2, -1);
        break;
    case 2:
        if (func_L01_004561B8((u8 *)moby) != 0) {
            u8 *st;

            pvars->sound_slot = func_003A52A0(0, 0x14, moby);
            pvars->fall_speed = 0;
            st = D_L23_001E1A40;
            moby->x30 = 0xFF;
            *(f32 *)(st + 0x20) = 0.1f;
            *(s32 *)(st + 0x28) = 250;
            *(s32 *)(st + 0x2C) = 0;
        }
        direction = func_003824E0(-3.1415927f, 3.1415927f);
        pvars->fall_speed += 0.0024f;
        a.x = pvars->rest_x - moby->pos.x + func_0038D098(direction) * 0.24000001f;
        a.y = pvars->rest_y - moby->pos.y + func_0038D0B0(direction) * 0.24000001f;
        a.z = -pvars->fall_speed;
        a.w = 1.0f;
        vec_add_ab(&moby->pos, &moby->pos, &a);
        func_L01_0044F450(moby, pvars->links);
        half_width = moby->scale * 0.5f / moby->cls->x24;
        if ((D_L23_001DEC40 & 7) == (((s32)moby >> 8) & 7)) {
            f32 z;

            func_L01_00439880(moby, &bangle_mask, &bangle_count);
            bangle = func_00382498(0, bangle_count - 1);
            func_L01_004398C8(moby, bangle, &b);
            c = moby->pos;
            z = func_003824E0(pvars->ground_z, moby->pos.z);
            qzero(&d);
            c.z = z - (b.z - moby->pos.z);
            b.z = z;
            vec_sub_ab(&e, &b, &moby->pos);
            e.z = -pvars->fall_speed * 0.5f;
            func_0038CF68(&e, &e, func_003824E0(0.020000001f, 0.16000001f));
            e.w = 1.0f;
            spin = func_003824E0(-10.0f, 10.0f);
            if (D_L23_002BC7F8[pvars->kind].x10 != 0 && func_00382468(2) != 0) {
                func_L01_003F79D8(moby, 2, moby->xAA, bangle, &c, &d, &e, 0xFF, spin, 10.0f, 0xB4, 0, 0x80);
            } else {
                g = c;
                if (func_00382468(2) != 0) {
                    g.x += (f32)(func_00382498(0, 1) * 2 - 1) * half_width;
                    g.y += func_003824E0(-half_width, half_width);
                } else {
                    g.y += (f32)(func_00382498(0, 1) * 2 - 1) * half_width;
                    g.x += func_003824E0(-half_width, half_width);
                }
                func_L02_00429840(moby, &g, 1.0f, 2, 1, D_L23_001D66B0, 3.0f, 1.75f, 3.25f, 0x50604040, 0, 0xB4);
            }
            if (func_00382468(2) != 0) {
                func_L01_003303B8((u8 *)&b, 0, 10, 10, 0, 10, 10, 1, func_003824E0(0.2f, 0.5f), 0.0f, 0.0f, 0.0f,
                                  0, 0, 0, 0, 0, 0, 0, 0, 0x80F7F7, 0xF0F7, 0x70000000, 0x700020FF,
                                  0x8FAF, 0x70303280, 0x7F103030, 0x280000FF, 0x3064FF, 0);
            }
        }
        for (i2b = 0; i2b < 3; i2b++) {
            b = moby->pos;
            b.z = func_003824E0(pvars->ground_z, moby->pos.z);
            if (func_00382468(2) != 0) {
                b.x += (f32)(func_00382498(0, 1) * 2 - 1) * half_width;
                b.y += func_003824E0(-half_width, half_width);
            } else {
                b.y += (f32)(func_00382498(0, 1) * 2 - 1) * half_width;
                b.x += func_003824E0(-half_width, half_width);
            }
            vec_sub_ab(&c, &b, &moby->pos);
            c.z = func_003824E0(-pvars->fall_speed, half_width);
            func_0038CF68(&c, &c, func_003824E0(0.020000001f, 0.16000001f));
            qzero(&d);
            c.w = 0.4f;
            d.w = 3.0f;
            vec_sub_ab(&e, &b, &moby->pos);
            vec_add_ab(&e, &e, &a);
            e.z = func_003824E0(-pvars->fall_speed, 0.0f);
            func_0038CF68(&e, &e, func_003824E0(0.0f, 0.16000001f));
            e.w = func_003824E0(0.05f, 0.2f);
            func_L01_00463378(&b, &c, &d, 0x75000000, 0x60404040, 4, 8, 8, -1);
            if (D_L23_001DEC40 & 1) {
                f32 floor_z = pvars->ground_z - 1.0f;

                func_L23_00453470(&b, &e, 0, 0x80606060, e.w, floor_z, func_00382498(1, 2), 0.004f);
            } else {
                f32 floor_z;

                b.z = pvars->ground_z;
                e.z = func_003824E0(0.0f, 0.16000001f);
                floor_z = pvars->ground_z - 1.0f;
                func_L23_00453470(&b, &e, 0, 0x80606060, e.w, floor_z, func_00382498(1, 2), 0.004f);
            }
            b.z = pvars->ground_z + func_003824E0(0.0f, (moby->pos.z - pvars->ground_z) * 0.5f);
            c.z = 0.0f;
            func_L01_00463378(&b, &c, &d, func_0038DBD8(0x80202020, 0x80707070, func_003824E0(0.0f, 1.0f)), 0x40707070, 4, ((func_00382468(0x1E) + 0x1E) * 5 + 2) / 6, 4, -1);
        }
        if (moby->pos.z < pvars->ground_z)
            func_L01_004450F0((u8 *)moby, 3, -1);
        fade_in = (f32)moby->timer / 60.0f;
        fade_in = 1.0f < fade_in ? 1.0f : fade_in;
        pvars->dust_alpha = func_L01_00448070(0, 0x70, fade_in);
        func_L01_00404808(func_L23_003A9D00, (u8 *)moby);
        break;
    case 3:
        if (func_L01_004561B8((u8 *)moby) != 0) {
            u8 *st = D_L23_001E1A40;

            *(s32 *)(st + 0x28) = 0x32;
            *(f32 *)(st + 0x20) = 0.25f;
            moby->x23 = 0;
            moby->x34 = (moby->x34 & 0xFEFF) | 0x2800;
            moby->xF8 = func_00382538();
            moby->x7C = 0;
            moby->x34 &= 0xFFBE;
            moby->pos.z = pvars->ground_z + moby->scale / moby->cls->x24 * 0.094f;
            moby->scale *= D_L23_002BC7F8[pvars->kind].xC;
            if (pvars->sound_slot != -1) {
                sound_slot_entry = D_001A30B0 + (pvars->sound_slot << 7);
                if (*(void **)(sound_slot_entry + 0xDC) == moby && sound_slot_entry[0xD0] != 0)
                    func_003A4F28(pvars->sound_slot);
            }
            pvars->sound_slot = -1;
            if (pvars->shrub_group >= 0) {
                member = D_L23_001D676C[pvars->shrub_group];
                while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D676C[pvars->shrub_group])) {
                    u8 *ent = D_L23_001DFF08 + ((*member & 0x7FFF) << 5);

                    if (ent == 0)
                        break;
                    ent[0x16] |= 1;
                    member++;
                }
            }
            member = D_L23_001D6764[pvars->tie_group];
            while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[pvars->tie_group])) {
                u8 *ent = D_L23_001E0014 + ((*member & 0x7FFF) << 5);

                if (ent == 0)
                    break;
                ent[0x1E] |= 4;
                member++;
            }
        }
        fade = (f32)moby->timer / 50.0f;
        fade = 1.0f < fade ? 1.0f : fade;
        alpha = func_L01_00448070(0, 0x80, fade);
        moby->x23 = alpha;
        base_width = moby->scale * 0.5f / moby->cls->x24;
        if ((s8)alpha >= 0) {
            for (i3b = 0; i3b < 3; i3b++) {
                a = moby->pos;
                a.x += func_003824E0(-base_width, base_width) * 0.8f;
                a.y += func_003824E0(-base_width, base_width) * 0.8f;
                a.z = pvars->ground_z;
                vec_sub_ab(&b, &a, &moby->pos);
                b.z = func_003824E0(1.0f, 4.0f * base_width);
                func_0038CF68(&b, &b, func_003824E0(0.020000001f, 0.16000001f) * 2.0f);
                qzero(&c);
                b.w = 0.5f;
                c.w = func_003824E0(1.5f, 3.0f);
                func_L01_00463378(&a, &b, &c, func_0038DBD8(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 1, ((func_00382468(0x14) + 0x1E) * 5 + 2) / 6, ((func_00382468(0xA) + 0x1E) * 5 + 2) / 6, -1);
            }
        }
        a = moby->pos;
        a.x += func_003824E0(-base_width, base_width) * 0.5f;
        a.y += func_003824E0(-base_width, base_width) * 0.5f;
        a.z = pvars->ground_z;
        vec_sub_ab(&b, &moby->pos, &a);
        func_0038CE20(&b, &b, 1.0f / 60.0f);
        b.z = func_003824E0(0.020000001f, 0.16000001f);
        qzero(&c);
        b.w = 0.5f;
        c.z = b.z;
        c.w = func_003824E0(1.5f, 3.0f);
        func_L01_00463378(&a, &b, &c, func_0038DBD8(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 1, ((func_00382468(0x14) + 0x1E) * 5 + 2) / 6, ((func_00382468(0xA) + 0x1E) * 5 + 2) / 6, -1);
        if (moby->timer >= 0xA8)
            moby->x34 = (moby->x34 & 0xD7FF) | 2;
        fade_out = (f32)moby->timer / 100.0f;
        fade_out = 1.0f < fade_out ? 1.0f : fade_out;
        pvars->dust_alpha = func_L01_00448070(0x70, 0, fade_out);
        func_L01_00404808(func_L23_003A9D00, (u8 *)moby);
        break;
    }
    moby->timer++;
}
/* localdecomp:end func_L23_003A8028 */

/* localdecomp:start func_L23_003A97B8 */
/* MATCH: needs Rec14 at the top of L23_003A6688.c changed to { s32 id; f32 x4; f32 x8; s32 xC[2]; } (same 0x14 size; only .id is used elsewhere). Verified: whole file with that change, all 16 functions MATCH (full_file_check.c). */
#include "vu0.h"
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern u8 *D_L23_001E001C;
__asm__(".extern D_L23_001E001C, 16");
extern s16 D_L23_0023A3C0[];
extern PropKind D_L23_002BC7F8[];
extern u16 **D_L23_001D676C;
__asm__(".extern D_L23_001D676C, 16");
extern s32 D_L23_001D6770;
__asm__(".extern D_L23_001D6770, 16");
extern u8 *D_L23_001DFF10;
__asm__(".extern D_L23_001DFF10, 16");
extern s32 D_L23_001DE134;
__asm__(".extern D_L23_001DE134, 4");
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003C3D30(void *, s32, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L01_0044ED88(void *, void *, s32, s32, s32, s32, s32, s32);



/* Sets up a breakable hanging prop: takes size, rotation and position from the highest tie of
   its group whose class is in the prop table, picks health by height, finds the shrub group
   lying around it and builds the list of attached objects. */
void func_L23_003A97B8(Moby_3A97B8 *moby)
{
    Vars_3A97B8 *pvars = moby->vars;
    u8 *tie_matrix = 0;
    f32 best_z = 0.0f;
    u16 *member;
    u16 *shrub_member;
    u8 *shrub;
    u8 *matrix;
    s32 oclass;
    s32 j;
    s32 i;
    s32 count;
    s32 best_group;
    f32 best_distance;
    f32 distance;
    f32 reach;
    V4 centre;

    member = D_L23_001D6764[pvars->tie_group];
    while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[pvars->tie_group])) {
        matrix = D_L23_001E001C + ((*member & 0x7FFF) << 6);
        if (matrix == 0)
            break;
        if (!(*(f32 *)(matrix + 0x38) < best_z)) {
            oclass = D_L23_0023A3C0[(D_L23_001E0014 + ((*member & 0x7FFF) << 5))[0x1D]];
            for (j = 0; D_L23_002BC7F8[j].oclass >= 0 && oclass != D_L23_002BC7F8[j].oclass; j++)
                ;
            if (D_L23_002BC7F8[j].oclass >= 0) {
                pvars->kind = j;
                tie_matrix = matrix;
                best_z = *(f32 *)(matrix + 0x38);
            }
        }
        member++;
    }
    pvars->radius = func_0038CEA8(tie_matrix) > func_0038CEA8(tie_matrix + 0x10) ? func_0038CEA8(tie_matrix) : func_0038CEA8(tie_matrix + 0x10);
    pvars->half_height = func_0038CEA8(tie_matrix + 0x20);
    if (pvars->kind >= 0) {
        pvars->radius *= D_L23_002BC7F8[pvars->kind].x4;
        pvars->half_height *= D_L23_002BC7F8[pvars->kind].x8;
    }
    moby->scale *= pvars->radius;
    func_0038CF68(&moby->xC0, tie_matrix, 1.0f);
    func_0038CF68(&moby->xD0, tie_matrix + 0x10, 1.0f);
    func_0038CF68(&moby->xE0, tie_matrix + 0x20, 1.0f);
    moby->pos = *(V4 *)(tie_matrix + 0x30);
    pvars->ground_z = func_003C3D30(&moby->pos, 2, moby, 2.0f);
    moby->pos.z = *(f32 *)(tie_matrix + 0x38) + pvars->half_height;
    reach = pvars->radius * 0.5f + 1.0f;
    reach = reach * reach;
    best_distance = reach + reach;
    best_group = -1;
    for (i = 0; i < D_L23_001D6770; i++) {
        qzero(&centre);
        count = 0;
        shrub_member = D_L23_001D676C[i];
        while (shrub_member != 0 && ((s16)shrub_member[-1] >= 0 || shrub_member == D_L23_001D676C[i])) {
            shrub = D_L23_001DFF10 + ((*shrub_member & 0x7FFF) << 6);
            if (shrub == 0)
                break;
            vec_add_ab(&centre, shrub + 0x30, &centre);
            count++;
            shrub_member++;
            if (count > 16)
                break;
        }
        if (count != 0) {
            func_0038CE20(&centre, &centre, 1.0f / count);
            if (count < 0x10) {
                distance = func_L01_0040E570(&centre, tie_matrix + 0x30);
                if (distance < best_distance) {
                    best_distance = distance;
                    best_group = i;
                }
            }
        }
    }
    pvars->shrub_group = best_group;
    pvars->sound_slot = -1;
    pvars->fall_speed = 0;
    pvars->shake_timer = 0;
    if (pvars->half_height < 6.0f)
        pvars->health = 25.0f;
    else if (pvars->half_height < 9.0f)
        pvars->health = 60.0f;
    else
        pvars->health = 101.0f;
    pvars->rest_position = *(u128_t *)&moby->pos;
    qzero(&pvars->x40);
    moby->x21 = 0xFF;
    moby->x34 |= 0x110;
    D_L23_001DE134 = 0;
    func_L01_0044ED88(moby, pvars->links, 0x10, -1, pvars->tie_group, pvars->shrub_group, 7, 0);
    moby->x34 |= 0x41;
    func_L01_004450F0((u8 *)moby, 1, -1);
}
/* localdecomp:end func_L23_003A97B8 */

/* localdecomp:start func_L23_003A9C40 */
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *D_L23_001E0014;
__asm__(".extern D_L23_001E0014, 16");
extern s16 D_L23_0023A3C0[];
extern PropKind D_L23_002BC7F8[];

/* Returns 1 if tie group idx has a tie whose class is in the breakable prop table, else 0. */
s32 func_L23_003A9C40(s32 tie_group)
{
    u16 *member = D_L23_001D6764[tie_group];
    u8 *tie;
    s32 oclass;
    s32 i;

    while (member != 0 && ((s16)member[-1] >= 0 || member == D_L23_001D6764[tie_group])) {
        tie = D_L23_001E0014 + ((*member & 0x7FFF) << 5);
        if (tie == 0)
            break;
        oclass = D_L23_0023A3C0[tie[0x1D]];
        for (i = 0; D_L23_002BC7F8[i].oclass >= 0; i++) {
            if (oclass == D_L23_002BC7F8[i].oclass)
                return 1;
        }
        member++;
    }
    return 0;
}
/* localdecomp:end func_L23_003A9C40 */

/* localdecomp:start func_L23_003A9D00 */
#include "vu0.h"
extern S_1E1880 D_L23_001E1880;
extern long func_00389598(s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback for a falling or landed prop: draws a ring of tilted translucent quads around
   its rest position, just above the ground, with the alpha in pvars+0x2C. Probably a dust cloud. */
void func_L23_003A9D00(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    S_3A9D00 quad;
    s32 i;
    s32 count;
    s32 color;
    f32 camera_direction;
    f32 ring_angle;
    f32 tilt;

    quad.x78 = func_00389598(0x6A);
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 4;
    quad.x88 = 0x8000000044L;
    quad.x50 = 0;
    quad.x54 = 0;
    quad.x58 = 0;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x64 = 0;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    color = (*(s32 *)(pvars + 0x2C) << 24) | 0x303030;
    qzero(quad.m[0]);
    qzero(quad.m[1]);
    qzero(quad.m[2]);
    qzero(quad.m[3]);
    *(u128_t *)&quad.axis = 0;
    quad.m[0][0] = 3.0f;
    quad.m[0][3] = 1.0f;
    quad.c4C = color;
    quad.m[1][1] = 3.0f;
    quad.c48 = color;
    quad.m[1][3] = 1.0f;
    quad.c44 = color;
    quad.c40 = color;
    quad.m[2][3] = 1.0f;
    quad.m[2][1] = -3.0f;
    quad.m[3][0] = -3.0f;
    quad.m[3][3] = 1.0f;
    quad.axis.z = 1.0f;
    quad.axis.w = 1.0f;
    count = *(f32 *)(pvars + 0x24) * 8.0f / 3.0f;
    for (i = 0; i < count; ) {
        camera_direction = func_0038D160(D_L23_001E1880.x140 - *(f32 *)(moby + 0x10),
                            D_L23_001E1880.x144 - *(f32 *)(moby + 0x14));
        ring_angle = func_0038DB48((f32)i * 2 * 3.1415927f / (f32)count);
        tilt = (f32)((D_L23_001DEC40 + i * 16) % 100) / 100.0f * 6.2831855f - 1.5707964f;
        if (func_0038DB48(camera_direction - ring_angle) > 0.0f) {
            tilt = -tilt;
        }
        i++;
        quad.r[2].x = func_0038D098(camera_direction);
        quad.r[2].y = func_0038D0B0(camera_direction);
        quad.r[2].z = 0.0f;
        func_0038D890(&quad.r[0], &quad.axis, &quad.r[2], tilt);
        func_0038CE90(&quad.r[1], &quad.r[0], &quad.r[2]);
        quad.r[3].x = func_0038D098(ring_angle) * (*(f32 *)(pvars + 0x24) * 0.6f);
        quad.r[3].y = func_0038D0B0(ring_angle) * (*(f32 *)(pvars + 0x24) * 0.6f);
        quad.r[3].z = 0.0f;
        vec_add_ab(&quad.r[3], &quad.r[3], pvars + 0x30);
        quad.r[3].z = *(f32 *)(pvars + 0x8) + 0.6f;
        func_003D2DA0(&quad, &quad.r[0], 1);
    }
}
/* localdecomp:end func_L23_003A9D00 */
