#include "common.h"

/* declared by functions of L07_003CDE48.c, which this file was cut from */
extern int func_L07_003CE2B8(int n);

/* localdecomp:start func_L07_003CE2B8 */
extern int D_001A71A0[];
extern int D_L07_001ECC80_003CE2B8[];

/* Returns 1 if the hero's moby is among the first n entries of the hit list D_L07_001ECC80. */
int func_L07_003CE2B8(int count) {
    int i;
    int *entry;
    int hero_moby;
    i = 0;
    if (count > 0) {
        hero_moby = D_001A71A0[0];
        entry = D_L07_001ECC80_003CE2B8;
        for (; ; ) {
            if (*entry == hero_moby) return 1;
            i++;
            if (i >= count) break;
            entry++;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_003CE2B8 */

/* localdecomp:start func_L07_003CE2F8 */
void func_0038CF38(void *, s32);

/* Returns the ground-plane distance from the moby to the point at 0x130 of its private data (its
   target). */
void func_L07_003CE2F8(void *moby) {
    func_0038CF38(moby + 0x10, (*(s32 *)((u8 *)moby + 0x68)) + 0x130);
}
/* localdecomp:end func_L07_003CE2F8 */

/* localdecomp:start func_L07_003CE320 */
/* Empties the blade trail. */
void func_L07_003CE320(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    vars[0x408] = 0;
    vars[0x409] = 0;
}
/* localdecomp:end func_L07_003CE320 */

/* localdecomp:start func_L07_003CE330 */
typedef int Q_3CE330 __attribute__((mode(TI)));

static __inline__ void copy_3CE330(Q_3CE330 *d, Q_3CE330 *s) {
    *d = *s;
}

typedef struct {
    u8 pad0[0x2C0];
    Q_3CE330 a[10];
    Q_3CE330 b[10];
    u8 pad400[0x8];
    u8 head;
    u8 count;
} S_3CE330;

/* Appends the blade's two end points to the trail, a ring buffer of 10 samples. */
void func_L07_003CE330(u8 *moby, Q_3CE330 *base, Q_3CE330 *tip) {
    S_3CE330 *vars = *(S_3CE330 **)(moby + 0x68);
    int slot;

    vars->count++;
    if (vars->count > 10) {
        vars->head = (vars->head + 1) % 10;
        vars->count = 10;
    }
    slot = (vars->head + vars->count - 1) % 10;
    copy_3CE330(&vars->a[slot], base);
    copy_3CE330(&vars->b[slot], tip);
}
/* localdecomp:end func_L07_003CE330 */

/* localdecomp:start func_L07_003CE3A8 */
typedef int Q_3CE3A8 __attribute__((mode(TI)));
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_0040A8C0(void *, void *, s32, s32, f32, f32, u32, u32, u32, u32, f32);
extern void func_L07_003CE330(u8 *, Q_3CE3A8 *, Q_3CE3A8 *);
extern s32 func_L07_003CECD0(s32, s32);
extern void func_L07_003CE618(void *, void *, s32, s32, s32, u32, u32);

static __inline__ u32 pack_3CE3A8(s32 red, s32 blue, u32 alpha) {
    u32 c = (blue << 8) | alpha;
    return (blue << 16) | c | red;
}

/* Draw callback for the robot's two blades: two beam layers each, plus a fading trail behind the
   first blade while the trail is on. */
void func_L07_003CE3A8(u8 *moby) {
    Q_3CE3A8 base, tip;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 width, glow_size, core_size;
    u32 color, trail_color;
    s32 r, g, bl;

    if (*(u16 *)(moby + 0x34) & 1) return;
    width = 0.75f;
    func_003C2F58(moby, 0, &base);
    glow_size = 0.08f;
    func_003C2F58(moby, 1, &tip);
    core_size = 0.025f;
    color = pack_3CE3A8(vars[0x41D], vars[0x41F], 0x7F000000);
    func_L01_0040A8C0(&base, &tip, 14, 1, glow_size, width, color, color, color, color, *(f32 *)(vars + 0x400));
    func_L01_0040A8C0(&base, &tip, 14, 1, core_size, width, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, *(f32 *)(vars + 0x400));
    if (vars[0x407]) {
        func_L07_003CE330(moby, &base, &tip);
        trail_color = pack_3CE3A8(vars[0x41D], vars[0x41F], 0x40000000);
        r = func_L07_003CECD0(vars[0x41D], 128);
        g = func_L07_003CECD0(vars[0x41E], 128);
        bl = func_L07_003CECD0(vars[0x41F], 128);
        func_L07_003CE618(vars + 0x2C0, vars + 0x360, vars[0x409], vars[0x408], vars[0x40A] + 100, trail_color, (bl << 16) | (g << 8) | r);
    }
    func_003C2F58(moby, 2, &base);
    func_003C2F58(moby, 3, &tip);
    func_L01_0040A8C0(&base, &tip, 14, 1, glow_size, width, color, color, color, color, *(f32 *)(vars + 0x400));
    func_L01_0040A8C0(&base, &tip, 14, 1, core_size, width, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, *(f32 *)(vars + 0x400));
}
/* localdecomp:end func_L07_003CE3A8 */

/* localdecomp:start func_L07_003CE618 */
typedef struct { f32 xyz[3]; f32 other[3]; } Vertex_003CE618;
typedef struct { f32 x, y, z, w; } UV_003CE618;
extern Vertex_003CE618 D_L07_002A2BD0[];
extern u32 D_L07_002A2CC0[][2];
extern UV_003CE618 D_L07_002A2D10[];
extern f32 D_L07_001E17A0[] __attribute__((section(".sdata")));
extern void func_0038C750(void);
extern long func_00389598(s32);
extern s32 func_003A9440(long, unsigned long);
extern f32 func_0038CF00(void *, void *);
extern void *func_0038CC88(void *, void *, s32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_003D3A24(s32, void *, void *, void *, s32);

/* Draws a textured ribbon through count samples of the two point rings, starting at index start,
   with the color blended along its length. */
void func_L07_003CE618(void *edge_a, void *edge_b, s32 count, s32 start, s32 texture, u32 color1, u32 color2) {
    s32 i;
    s32 index;
    s32 next;
    s32 remaining;
    f32 inv_length;
    f32 along;
    s32 color;
    if (count < 2) return;
    func_0038C750();
    inv_length = 0.0f;
    func_003A9440(6, func_00389598(texture));
    func_003A9440(20, 0x0000FF9000000260UL);
    func_003A9440(8, 0);
    func_003A9440(0x42, 0x4000000044UL);
    for (i = 0; i < count; i++) {
        index = (i + start) % count;
        next = (index + 1) % count;
        if (i != count - 1) {
            f32 segment = func_0038CF00((u8 *)edge_a + index * 16, (u8 *)edge_a + next * 16);
            inv_length += segment;
            D_L07_001E17A0[i] = segment;
        }
        func_0038CC88(D_L07_002A2BD0[i].xyz, (u8 *)edge_a + index * 16, 12);
        func_0038CC88(D_L07_002A2BD0[i].other, (u8 *)edge_b + index * 16, 12);
    }
    inv_length = 1.0f / inv_length;
    along = 0.0f;
    remaining = count;
    i = 0;
    if (remaining > 0) do {
        color = func_0038DBD8(color2, color1, along);
        D_L07_002A2CC0[i][1] = color;
        D_L07_002A2CC0[i][0] = color;
        D_L07_002A2D10[i].x = along;
        D_L07_002A2D10[i].y = 0.0f;
        D_L07_002A2D10[i].z = along;
        D_L07_002A2D10[i].w = 1.0f;
        along += D_L07_001E17A0[i] * inv_length;
        i++;
    } while (--remaining != 0);
    func_003D3A24(count * 2, D_L07_002A2BD0, D_L07_002A2CC0, D_L07_002A2D10, 1);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L07_003CE618 */

/* localdecomp:start func_L07_003CE858 */
extern u16 *D_L07_0021C020[];
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 D_L07_001DF458;

/* Returns the robot's place in its group's attack queue, giving it one if it has none. As
   written it compares only its own empty slot, so a new place is always 0. */
s32 func_L07_003CE858(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 slot = *(s32 *)(vars + 0x418);
    s32 t;
    s32 best;
    u16 *member;
    u8 *other;

    if (slot != -1) return slot;
    best = -1;
    member = D_L07_0021C020[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L07_001DF458 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L07_0021C020[moby[0x21]])) {
        other = D_L07_001DF41C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && *(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA) && other[0x20] != 1) {
            t = *(s32 *)(vars + 0x418);
            if (best < t) best = t;
        }
        member++;
    }
    return best + 1;
}
/* localdecomp:end func_L07_003CE858 */

/* localdecomp:start func_L07_003CE940 */
extern u16 *D_L07_0021C020[];
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 D_L07_001DF458;

/* Gives up the robot's place in the attack queue, setting its slot to -1. */
void func_L07_003CE940(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 slot = *(s32 *)(vars + 0x418);
    s32 t;
    u16 *member;
    u8 *other;
    if (slot == -1) return;
    member = D_L07_0021C020[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L07_001DF458 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L07_0021C020[moby[0x21]])) {
        other = D_L07_001DF41C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && *(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA) && other[0x20] != 1) {
            t = *(s32 *)(vars + 0x418);
            if (t != -1 && t >= slot) *(s32 *)(vars + 0x418) = t - 1;
        }
        member++;
    }
    *(s32 *)(vars + 0x418) = -1;
}
/* localdecomp:end func_L07_003CE940 */

/* localdecomp:start func_L07_003CEA38 */
/* Returns 1 if the robot holds the front place (0) in the attack queue. */
s32 func_L07_003CEA38(void *moby) {
    s32 slot;

    slot = *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x418);
    if (slot == -1) {
        return 0;
    }
    return slot < 1;
}
/* localdecomp:end func_L07_003CEA38 */

/* localdecomp:start func_L07_003CEA60 */
extern u16 *D_L07_0021C020[];
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 D_L07_001DF458;
/* Works out the angle around the target that the robot should move to, leaning away from the
   nearer of the other group members on either side. */
void func_L07_003CEA60(u8 *moby)
{
    extern f32 func_0038D160(f32, f32);
    extern f32 func_L07_003BB328(f32);
    extern f32 func_0038DAB8(f32, f32);
    u8 *vars = *(u8 **)(moby + 0x68);
    u16 *member;
    u8 *other;
    f32 gap_ccw = 100.0f, gap_cw = 100.0f;
    f32 angle, delta, a, b;
    *(f32 *)(vars + 0x414) = func_0038D160(*(f32 *)(moby+0x10)-*(f32 *)(vars+0x130), *(f32 *)(moby+0x14)-*(f32 *)(vars+0x134));
    angle = func_L07_003BB328(*(f32 *)(vars+0x414));
    if (moby[0x21] != 0xFF) {
        member = D_L07_0021C020[moby[0x21]];
        while (moby[0x21] != 0xFF && moby[0x21] <= D_L07_001DF458 && member != 0 &&
               ((s16)member[-1] >= 0 || member == D_L07_0021C020[moby[0x21]])) {
            other = D_L07_001DF41C + ((*member & 0x7FFF) << 8);
            if (other == 0) break;
            if (other != moby && *(s16 *)(other+0xAA) == *(s16 *)(moby+0xAA) && other[0x20] != 1) {
                delta = angle - func_L07_003BB328(*(f32 *)(*(u8 **)(other+0x68)+0x414));
                a = func_L07_003BB328(delta);
                b = func_L07_003BB328(-delta);
                if (a < gap_ccw) gap_ccw = a;
                if (b < gap_cw) gap_cw = b;
            }
            member++;
        }
        if (gap_ccw > 10.0f) *(f32 *)(vars+0x410) = *(f32 *)(vars+0x414);
        else *(f32 *)(vars+0x410) = func_0038DAB8(*(f32 *)(vars+0x414), (gap_cw-gap_ccw)*0.5f);
    } else *(f32 *)(vars+0x410) = *(f32 *)(vars+0x414);
}
/* localdecomp:end func_L07_003CEA60 */
