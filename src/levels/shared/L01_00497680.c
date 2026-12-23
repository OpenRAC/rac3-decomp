#include "common.h"

typedef struct Obj_4917A0 Obj_4917A0;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_4917A0 *);
} Vt_4917A0;
struct Obj_4917A0 {
    s32 pad;
    Vt_4917A0 *vt;
};
typedef struct S_492AF0 S_492AF0;
typedef struct { u8 pad[0xC]; void (*fC)(S_492AF0 *); } V_492AF0;
struct S_492AF0 { s32 f0; V_492AF0 *vt; };
typedef struct Obj_492EE8 Obj_492EE8;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_492EE8 *);
} Vt_492EE8;
struct Obj_492EE8 {
    s32 pad;
    Vt_492EE8 *vt;
};

/* declared by functions of L01_00494F98.c, which this file was cut from */
extern void func_L01_00517918(s32);
extern void func_L01_00497BE0(void);
extern void func_L01_004978A8(s32 a, s32 b);
extern void func_003E8630(s32, s32);
extern void func_L01_00497AC8(void *, s32, s32, s32, s32, s32, f32, f32);
extern void func_L01_004974F0(s32 a, s32 b);
extern f32 D_L01_001D91B0;
extern f32 D_L01_001D91B4;
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* localdecomp:start func_L01_00497680 */
extern f32 D_L01_001D91A8;
extern f32 D_L01_001D91B0;
extern f32 D_L01_001D91B4;
extern s32 D_L01_001D9220;
extern f32 D_L01_001D9224;
extern f32 D_L01_001D9228;
extern f32 D_L01_001D922C;
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_00518010(s32, s32);
extern s32 func_003E8898(s32, f32, f32);
extern void func_L01_00516B90(s32, s32, s32);
extern s32 func_00381FF0(s32);
extern void func_003E8A58(s32, s32, s32, s32, s32);

/* Creates a footer row: an outline with an icon at its right end, an empty right-aligned text
   before the icon and the string 0xCA7 left-aligned at the other end. */
void func_L01_00497680(s32 parent_id, s32 rect) {
    f32 *area = (f32 *)rect;
    f32 pos_x;

    func_003E9270(0x47001D, 0x332299DE, area[0], area[1], area[2], area[3], D_L01_001D91B0 * 0.001953125f, D_L01_001D91B4 / 416.0f);
    pos_x = area[0];
    pos_x += (area[2] - area[3]) * 0.5f;
    func_003E9138(0x470020, 0x8066CCFF, 0xED26, pos_x, area[1], area[3] - D_L01_001D9224, area[3] - D_L01_001D9224);
    func_L01_00516AA0(0x470020, 0x40, 1);
    pos_x -= area[3] * 0.5f;
    pos_x -= D_L01_001D91A8 * 0.001953125f;
    func_003E8FE8(0x47001E, 0, 0x8066CCFF, pos_x + D_L01_001D9228, area[1], 1.0f, 1.0f);
    func_L01_00518010(0x47001E, 1);
    func_003E8898(0x47001E, D_L01_001D922C, 0.0f);
    func_L01_00516AA0(0x47001E, 0x40, 1);
    func_L01_00516B90(0x47001E, 2, 3);
    func_003E8FE8(0x47001F, func_00381FF0(0xCA7), 0x8066CCFF, area[0] - area[2] * 0.5f + (f32)D_L01_001D9220 * 0.001953125f, area[1], 1.0f, 1.0f);
    func_L01_00516AA0(0x47001F, 0x40, 1);
    func_L01_00516B90(0x47001F, 1, 3);
    func_003E8A58(parent_id, 0x47001D, 0x470020, 0x47001E, 0x47001F);
}
/* localdecomp:end func_L01_00497680 */

/* localdecomp:start func_L01_004978A8 */
extern f32 D_L01_001D9230;
extern f32 D_L01_001D9234;
extern f32 D_L01_001D9238;
extern f32 D_L01_001D923C;
extern f32 D_L01_001D9240;
extern f32 D_L01_001D9244;
extern f32 D_L01_001D9248;
extern s32 func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E8A08(s32, s32, s32);

/* Creates a divider sprite, an outline and five evenly spaced text rows with separator sprites
   between them. */
void func_L01_004978A8(s32 parent_id, s32 rect) {
    f32 *area = (f32 *)rect;
    f32 row_step;
    s32 i;

    func_003E9138(0x470023, 0x332299DE, 0, D_L01_001D9238, D_L01_001D923C, D_L01_001D9240, D_L01_001D9244);
    func_003E8630(parent_id, 0x470023);
    func_003E9270(0x470022, 0x332299DE, area[0], area[1], area[2], area[3], D_L01_001D91B0 * 0.001953125f, D_L01_001D91B4 / 416.0f);
    func_003E8630(parent_id, 0x470022);
    row_step = area[3] / 5.0f - D_L01_001D9248;
    for (i = 0; i < 5; i++) {
        func_003E8FE8(i + 0x470024, 0, 0x8066CCFF, area[0], area[1] + row_step * ((f32)i - 2.0f), 1.0f, 1.0f);
        func_L01_00516AA0(i + 0x470024, 0x40, 1);
        if (i > 0) {
            func_003E9138(i + 0x47002A, 0x202299DE, 0, area[0], area[1] + row_step * ((f32)i - 2.5f), area[2] - D_L01_001D9234 * 0.001953125f, D_L01_001D9230);
            func_003E8A08(parent_id, i + 0x470024, i + 0x47002A);
        } else {
            func_003E8630(parent_id, i + 0x470024);
        }
    }
}
/* localdecomp:end func_L01_004978A8 */

/* localdecomp:start func_L01_00497AC8 */
extern f32 D_L01_001D91A8;
extern f32 D_L01_001D91AC;
extern f32 func_L01_00497C08(s32 a0, f32 a, f32 b);
extern f32 func_L01_00497C38(s32 a0, f32 a, f32 b, f32 c);

/* Fills out (center x, center y, width, height) with the child placed inside parent by the two
   anchors and size fractions. */
static __inline__ void place_00497AC8(f32 *out, f32 *parent, u8 x_anchor, u8 y_anchor, f32 width_scale, f32 height_scale) {
    out[2] = func_L01_00497C08(x_anchor, parent[2], width_scale);
    out[3] = func_L01_00497C08(y_anchor, parent[3], height_scale);
    out[0] = func_L01_00497C38(x_anchor, parent[0], parent[2], out[2]);
    out[1] = func_L01_00497C38(y_anchor, parent[1], parent[3], out[3]);
}

/* Computes a child rectangle inside rect from per-axis anchors (0 start, 1 center, 2 end) and
   size fractions, optionally inset by a margin, and passes it with the parent id to build. */
void func_L01_00497AC8(void *build, s32 parent_id, s32 rect, s32 anchor_x, s32 anchor_y, s32 inset, f32 width_scale, f32 height_scale) {
    f32 child[4];
    u8 x_anchor = anchor_x;
    u8 y_anchor = anchor_y;
    u8 has_inset = inset;

    place_00497AC8(child, (f32 *)rect, x_anchor, y_anchor, width_scale, height_scale);
    if (has_inset) {
        child[2] -= D_L01_001D91A8 * 0.001953125f;
        child[3] -= D_L01_001D91AC / 416.0f;
    }
    ((void (*)(s32, f32 *))build)(parent_id, child);
}
/* localdecomp:end func_L01_00497AC8 */

/* localdecomp:start func_L01_00497BE0 */
extern void func_L01_00517918(int);

/* Releases GUI slots 13 and 14. */
void func_L01_00497BE0(void)
{
    func_L01_00517918(13);
    func_L01_00517918(14);
}
/* localdecomp:end func_L01_00497BE0 */

/* localdecomp:start func_L01_00497C08 */
/* Returns a child's length along one axis: size times fraction, or the remainder size times (1 -
   fraction) when anchored at the end. */
f32 func_L01_00497C08(s32 anchor, f32 size, f32 fraction) {
    if (anchor == 2) {
        return size * (1.0f - fraction);
    }
    return size * fraction;
}
/* localdecomp:end func_L01_00497C08 */

/* localdecomp:start func_L01_00497C38 */
/* Returns a child's center along one axis: flush with the parent's start (anchor 0) or end
   (anchor 2), otherwise the parent's center. Positions are centers. */
f32 func_L01_00497C38(s32 anchor, f32 parent_center, f32 parent_size, f32 child_size) {
    if (anchor == 0) {
        return parent_center - parent_size * 0.5f + child_size * 0.5f;
    }
    if (anchor == 2) {
        return parent_center + parent_size * 0.5f - child_size * 0.5f;
    }
    return parent_center;
}
/* localdecomp:end func_L01_00497C38 */
