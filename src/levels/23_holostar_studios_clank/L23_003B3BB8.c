#include "common.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { V4 pos[2]; s32 color0; s32 x24; s32 color1; s32 x2C; } Sparks;
typedef struct { s32 id; u8 pad4[0xC]; u128_t pos; u8 path[0x10]; } Vars_3B5068;
typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 pad20[0xC];
    f32 scale;
    u8 pad30[4];
    u16 x34;
    u8 pad36[0x32];
    Vars_3B5068 *vars;
} Moby_3B5068;
typedef struct { u8 pad0[0x12]; s16 count; u8 pad14[0xC]; s32 *ids; u8 pad24[0xC]; } Path_3B4108;
typedef struct { s32 count; u8 pad4[0x1C]; Path_3B4108 paths[1]; } Paths_3B4108;
typedef struct { u8 pad0[0x30]; V4 pos; u8 pad40[0x40]; } Node_3B4108;
typedef struct { u8 pad0[0x18]; s32 x18; u8 pad1C[4]; V4 pos; } Tgt_3B4108;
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
    u8 pad0[0xA8];
    s32 xA8;
    u8 padAC[0x2C8 - 0xAC];
    s32 x2C8;
    u8 pad2CC[0x310 - 0x2CC];
    u128_t x310;
    V4 x320;
} Vars_3B67B0;
typedef struct {
    u8 pad0[0x30]; f32 x30; s16 x34; u8 pad36[0x388 - 0x36];
    s32 x388; u8 pad38C[4]; u32 x390; u8 pad394[4]; s32 x398; u8 pad39C[4]; s32 x3A0[12];
} Vars_3B44F8;
typedef struct { u8 pad0[0x2B0]; s32 x2B0; } EVars_3B44F8;
typedef struct {
    u8 pad0[0x30]; f32 x30; s16 h34; u8 pad36[0x3]; u8 x39; u8 pad3A[0x6]; f32 x40; u8 pad44[0x14];
    u8 x58; u8 pad59[0x1]; u8 x5A; u8 pad5B[0x15]; f32 x70; f32 x74; f32 x78; f32 x7C; f32 x80; u8 pad84[0x18];
    f32 x9C; f32 xA0; f32 xA4; u8 padA8[0xC8]; u8 x170; u8 x171; u8 pad172[0xA];
    f32 x17C; f32 x180; f32 x184; f32 x188; f32 x18C; f32 x190; f32 x194; u8 pad198[0x4]; f32 x19C; f32 x1A0;
    u8 pad1A4[0x5]; u8 x1A9; u8 pad1AA[0xE]; f32 x1B8; f32 x1BC; u8 pad1C0[0xC]; u8 x1CC; u8 x1CD; u8 pad1CE[0x9];
    u8 x1D7; u8 x1D8; u8 pad1D9[0x2]; u8 x1DB; u8 pad1DC[0x220 - 0x1DC];
    V4 v220; s32 w230; s16 h234; u8 pad236[0x240 - 0x236]; u8 a240[0x80];
    s32 x2C0; s32 x2C4; s32 x2C8; s32 x2CC;
    s32 w2D0; f32 f2D4; s32 w2D8; f32 f2DC; u8 pad2E0[0x8]; s32 x2E8; u8 pad2EC[0x4]; s32 x2F0; s32 x2F4;
    u8 pad2F8[0x10]; s32 x308; s32 w30C; u8 pad310[0x10]; V4 x320; V4 x330;
} V_3B6390;
typedef struct {
    u8 pad0[0x10]; V4 pos; u8 b20; u8 pad21[0x10]; u8 b31; u8 pad32[0x68 - 0x32];
    V_3B6390 *vars; u8 pad6C[3]; u8 b6F; u8 pad70[0x25]; u8 b95;
} M_3B6390;
typedef struct { u8 pad0[0x24]; f32 x24; } Cls_3B4AD0;
typedef struct { s32 id; u8 pad4[0xC]; V4 home; u8 path[0x10]; } Vars_3B4AD0;
typedef struct {
    u8 pad0[0x10]; V4 pos; u8 b20; u8 pad21[3]; Cls_3B4AD0 *cls; u8 pad28[4]; f32 scale; u8 pad30[4]; u16 x34;
    u8 pad36[0x32]; Vars_3B4AD0 *vars; u8 pad6C[0x2A]; u16 h96; s32 x98; u8 pad9C[0xC]; u8 bA8; u8 padA9[0x47]; f32 rot[3];
} Moby_3B4AD0;
typedef struct { u8 pad0[0x44]; u16 x44; u8 pad46[2]; u8 *x48; u8 pad4C[8]; u8 *x54; u8 *x58; } Cls_3B57B8;
typedef struct { s32 count; u8 pad4[0xC]; V4 pts[1]; } Pts_3B57B8;
typedef struct {
    u8 pad0[0x30]; f32 x30; u8 pad34[0x160 - 0x34]; u8 a160[0xC0];
    V4 v220; s32 w230; s16 h234; u8 pad236[0x2C0 - 0x236];
    s32 x2C0; s32 x2C4; u8 pad2C8[4]; s32 x2CC; u8 pad2D0[0x2E0 - 0x2D0];
    s32 x2E0; s32 x2E4; s32 x2E8; f32 x2EC; u8 pad2F0[0x300 - 0x2F0];
    s32 x300; s32 x304; u8 pad308[0x320 - 0x308];
    V4 x320; V4 x330;
} Vars_3B57B8;
typedef struct {
    u8 pad0[0x10]; V4 pos; u8 b20; u8 pad21[3]; Cls_3B57B8 *cls; u8 pad28[0xC]; u16 flags;
    u8 pad36[0xC]; u8 b42; u8 b43; u8 pad44[4]; s32 x48; u8 pad4C[0x14]; u8 b60; u8 pad61[7];
    Vars_3B57B8 *vars; u8 pad6C[0x29]; u8 b95; u8 pad96[2]; s32 x98; u8 pad9C[0x20]; u8 bBC;
    u8 padBD[0x3B]; f32 fF8;
} Moby_3B57B8;
typedef struct {
    u8 pad0[0x78]; f32 f78; f32 f7C; f32 f80; u8 pad84[0x9C - 0x84]; f32 f9C;
    u8 padA0[4]; f32 fA4; s32 wA8; u8 padAC[0x110 - 0xAC]; f32 a110[2]; f32 f118;
    u8 pad11C[0x300 - 0x11C]; s32 w300; u8 pad304[0x310 - 0x304]; s32 w310; u8 a314[0x10];
    f32 f324; f32 f328; u8 pad32C[0x334 - 0x32C]; s32 w334; u8 pad338[8]; s32 w340; f32 f344;
    u8 pad348[8]; u8 a350[0x28]; f32 f378; u8 pad37C[0x39C - 0x37C]; f32 f39C;
} V_3B3BB8;
typedef struct {
    u8 pad0[0x10]; V4 pos; u8 pad20[0x48]; V_3B3BB8 *vars; u8 pad6C[0xF4 - 0x6C]; s32 wF4;
} M_3B3BB8;

/* localdecomp:start func_L23_003B3BB8 */
extern f32 D_L23_001DE2E8[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE2E8, 4");
extern f32 D_L23_001DE2F8[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE2F8, 4");
extern f32 D_L23_001DE308[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE308, 4");
extern f32 D_L23_001DE318[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE318, 4");
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern f32 func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern s32 func_L23_003B3EA8(u8 *, s32, f32 *, void *, void *, s32);
extern void func_L01_0045A898(void *, void *, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern f32 func_L01_0040E570(void *a, void *b);
extern void func_L01_0045AA10(void *, f32);
extern void func_L01_0045A748(void *, void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern f32 func_0038CEA8(f32 *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L01_00448890(u8 *a0, u8 *a1, f32 f12, f32 f13, f32 f14, f32 f15, s32 a2);

/* Moves the boss towards target in one of four movement modes, facing yaw. Mode 3 flies with a
   slowly changing height and routes around obstacles along a path; the other modes walk on the
   ground. Mode 0 turns in place. */
void func_L23_003B3BB8(M_3B3BB8 *moby, V4 *target, s32 move_mode, f32 yaw)
{
    V_3B3BB8 *pvars = moby->vars;
    V4 goal;
    f32 speed_xy;

    pvars->w300 = move_mode;
    func_L01_0045BD78(moby, D_L23_001DE2F8[move_mode], D_L23_001DE2E8[move_mode], D_L23_001DE318[move_mode], D_L23_001DE308[move_mode]);
    if (pvars->w300 == 3) {
        pvars->wA8 |= 0x514;
        pvars->f78 = 20.0f;
        pvars->f9C = 0.0f;
        pvars->f7C = 20.0f;
        pvars->f80 = 1.5707964f;
        pvars->f324 -= 0.00392f;
        func_003C41A0(&pvars->f328, &pvars->f324, pvars->f39C, 0.008f, 0.008f, 0.40000004f);
        target->z = pvars->f378 + pvars->f328;
    } else {
        pvars->wA8 &= ~0x514;
        pvars->f9C = 0.00392f;
        pvars->f78 = 1.5f;
        pvars->f7C = 1.5f;
        pvars->f80 = 1.3962634f;
    }
    goal = *target;
    if (pvars->w300 == 3) {
        func_L23_003B3EA8(moby, pvars->w310, &goal, pvars->a350, pvars->a314, 0);
        func_L01_0045A898(moby, &goal, yaw);
        func_L01_0045BD10(moby, yaw);
    } else {
        if (move_mode == 0 || func_L01_0040E570(&moby->pos, target) < pvars->fA4 * pvars->fA4) {
            func_L01_0045AA10(moby, yaw);
        } else {
            func_L01_0045A748(moby, &goal);
        }
        if (0.0f < pvars->f118) {
            pvars->f118 = 0.0f;
        }
        moby->pos.z = func_003C3D30(&moby->pos, 0, 0, 0.5f);
        speed_xy = func_0038CEA8(pvars->a110);
        if (D_L23_001DE2E8[pvars->w300] < speed_xy) {
            func_0038CE20(pvars->a110, pvars->a110, D_L23_001DE2E8[pvars->w300] / speed_xy);
        }
    }
    if (move_mode == 3) {
        if (pvars->w334 != 0) {
            func_L01_00448890((u8 *)&moby->wF4, (u8 *)&pvars->w340, pvars->f344, 0.0050265486f, 0.0050265486f, 0.25132743f, 0);
        } else {
            func_L01_00448890((u8 *)&moby->wF4, (u8 *)&pvars->w340, 0.0f, 0.0050265486f, 0.0050265486f, 0.25132743f, 0);
        }
    } else {
        pvars->w340 = 0;
        moby->wF4 = 0;
    }
}
/* localdecomp:end func_L23_003B3BB8 */

/* localdecomp:start func_L23_003B3EA8 */
#include "common.h"
#include "vu0.h"
extern Paths_3B4108 *D_L23_001DED4C;
__asm__(".extern D_L23_001DED4C, 16");
extern Node_3B4108 *D_L23_001DF240;
__asm__(".extern D_L23_001DF240, 16");
extern f32 func_L01_0040E570(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern int func_00382380(void *, int, int);

/* Picks where to head on the way to goal. If the straight line is clear (not tested when flag is
   set), keeps it and remembers it; otherwise replaces it with the reachable node of the path
   closest to it. Returns 0 only when there is no such node and the remembered point is within 1
   unit. */
s32 func_L23_003B3EA8(u8 *moby, s32 path_index, f32 *goal, void *saved_goal, void *saved_node, s32 flag)
{
    V4 *last_goal = saved_goal;
    s32 *current_node = saved_node;
    Path_3B4108 *path;
    V4 pos;
    V4 tgt;
    V4 dir;
    f32 dist_sq;
    f32 node_dist_sq;
    f32 best_dist_sq;
    s32 best;
    s32 i;
    s32 node_id;
    Node_3B4108 *node;

    if (path_index >= 0 && path_index < D_L23_001DED4C->count) {
    path = &D_L23_001DED4C->paths[path_index];
    pos = *(V4 *)(moby + 0x10);
    tgt = *(V4 *)goal;
    dist_sq = func_L01_0040E570(&pos, &tgt);
    vec_sub_ab(&dir, &tgt, &pos);
    func_0038CE20(&dir, &dir, sqrt_asm(dist_sq));
    if (flag == 0 && func_003D3CB0(&pos, &tgt, 2, moby, 0) == 0) {
        *current_node = -1;
        *last_goal = *(V4 *)goal;
        return 1;
    }
    best_dist_sq = dist_sq * 10.0f;
    best = -1;
    for (i = 0; i < path->count; i++) {
        node_id = path->ids[i];
        node = &D_L23_001DF240[node_id];
        if (node_id == *current_node)
            continue;
        if (func_00382380(&pos, node_id, 0) != 0) {
            *current_node = path->ids[i];
            continue;
        }
        node_dist_sq = func_L01_0040E570(&tgt, &node->pos);
        if (best_dist_sq < node_dist_sq)
            continue;
        if (func_003D3CB0(&pos, &node->pos, 0, moby, 0) != 0)
            continue;
        best_dist_sq = node_dist_sq;
        best = i;
    }
    if (best < 0) {
        if (func_L01_0040E570(goal, last_goal) > 1.0f)
            *(V4 *)goal = *last_goal;
        else
            return 0;
    } else {
        *(V4 *)goal = D_L23_001DF240[path->ids[best]].pos;
    }
    }
    return 1;
}
/* localdecomp:end func_L23_003B3EA8 */

/* localdecomp:start func_L23_003B4108 */
extern Paths_3B4108 *D_L23_001DED4C;
__asm__(".extern D_L23_001DED4C, 16");
extern Node_3B4108 *D_L23_001DF240;
extern Tgt_3B4108 D_L23_001E8780;
__asm__(".extern D_L23_001E8780, 16");
#include "structs/hero.h"
extern struct Hero D_001A4BE0_3B4108;
__asm__(".extern D_001A4BE0_3B4108, 16");
extern V4 D_001A4C60;
__asm__(".extern D_001A4C60, 16");
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);

/* Chooses a point to move to: the path node within max_dist of from, more than min_hero_dist
   from the hero and visible from the hero, nearest to from. If none qualifies, tries the ground
   at and around the moby instead. Writes the result to out, leaving it unchanged if everything
   fails. */
void func_L23_003B4108(V4 *out, u8 *moby, s32 path_index, V4 from, f32 min_hero_dist, f32 max_dist)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    Path_3B4108 *path = &D_L23_001DED4C->paths[path_index];
    Node_3B4108 *node;
    V4 a;
    V4 b;
    f32 min_hero_dist_sq = min_hero_dist * min_hero_dist;
    f32 max_dist_sq = max_dist * max_dist;
    f32 best_dist_sq = max_dist_sq * 4.0f;
    f32 dist_sq;
    f32 hero_dist_sq;
    s32 best = -1;
    s32 i;

    for (i = 0; i < path->count; i++) {
        node = &D_L23_001DF240[path->ids[i]];
        dist_sq = func_L01_0040E570(&from, &node->pos);
        hero_dist_sq = func_L01_0040E570(&D_001A4C60, &node->pos);
        if (dist_sq < max_dist_sq && min_hero_dist_sq < hero_dist_sq && dist_sq < best_dist_sq) {
            a = D_001A4C60;
            a.z = *(f32 *)(pvars + 0x378) + 2.0f;
            b = node->pos;
            b.z = *(f32 *)(pvars + 0x378) + 2.0f;
            if (func_003D3CB0(&a, &b, 0, D_001A4BE0_3B4108.hero_moby, 0) == 0) {
                best_dist_sq = dist_sq;
                best = path->ids[i];
            }
        }
    }
    if (best >= 0) {
        *out = D_L23_001DF240[best].pos;
        return;
    }
    a = *(V4 *)(moby + 0x10);
    a.z = 0.0f;
    if (func_003D3CB0(moby + 0x10, &a, 0, moby, 0) != 0 && fabsf(D_L23_001E8780.pos.z - *(f32 *)(pvars + 0x378)) < 0.5f) {
        *out = D_L23_001E8780.pos;
        return;
    }
    a.x += 10.0f;
    if (func_003D3CB0(moby + 0x10, &a, 0, moby, 0) != 0 && fabsf(D_L23_001E8780.pos.z - *(f32 *)(pvars + 0x378)) < 0.5f) {
        *out = D_L23_001E8780.pos;
        return;
    }
    a.x -= 20.0f;
    if (func_003D3CB0(moby + 0x10, &a, 0, moby, 0) != 0 && fabsf(D_L23_001E8780.pos.z - *(f32 *)(pvars + 0x378)) < 0.5f) {
        *out = D_L23_001E8780.pos;
        return;
    }
    a.x += 10.0f;
    a.y += 10.0f;
    if (func_003D3CB0(moby + 0x10, &a, 0, moby, 0) != 0 && fabsf(D_L23_001E8780.pos.z - *(f32 *)(pvars + 0x378)) < 0.5f) {
        *out = D_L23_001E8780.pos;
        return;
    }
    a.y -= 20.0f;
    if (func_003D3CB0(moby + 0x10, &a, 0, moby, 0) != 0 && fabsf(D_L23_001E8780.pos.z - *(f32 *)(pvars + 0x378)) < 0.5f)
        *out = D_L23_001E8780.pos;
}
/* localdecomp:end func_L23_003B4108 */

/* localdecomp:start func_L23_003B44E8 */
/* Resets the moby's fight stage (pvars+0x390) to 0. */
void func_L23_003B44E8(void *moby) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x390) = 0;
}
/* localdecomp:end func_L23_003B44E8 */

/* localdecomp:start func_L23_003B44F8 */
extern u16 *D_L23_0021C0E0[];
extern u8 *D_L23_001DF15C;
__asm__(".extern D_L23_001DF15C, 16");
extern s32 D_L23_001DF198;
__asm__(".extern D_L23_001DF198, 16");
extern s32 D_L23_001DE2DC;
__asm__(".extern D_L23_001DE2DC, 4");
extern s32 D_L23_001DE2E0;
__asm__(".extern D_L23_001DE2E0, 4");
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L23_003A4448(s32, s32, f32);
extern void func_L23_003B0010(s32);

/* Advances the boss fight by one stage when the current stage's condition is met: health falling
   below a fraction of the maximum, or the stage's enemy group being wiped out. Each new stage
   changes the boss's state and wakes another group. */
void func_L23_003B44F8(u8 *moby)
{
    Vars_3B44F8 *pvars = *(Vars_3B44F8 **)(moby + 0x68);
    u8 advance = 0;
    u16 *entry;
    u8 *enemy;
    f32 health_fraction;
    s32 stage;

    if (pvars->x390 < 12) {
        pvars->x388 = 0;
        if (pvars->x3A0[pvars->x390] >= 0) {
            entry = D_L23_0021C0E0[pvars->x3A0[pvars->x390]];
            while ((pvars->x3A0[pvars->x390] & 0xFF) != 0xFF && pvars->x3A0[pvars->x390] <= D_L23_001DF198 && entry != 0 &&
                   ((s16)entry[-1] >= 0 || entry == D_L23_0021C0E0[pvars->x3A0[pvars->x390]])) {
                enemy = D_L23_001DF15C + ((*entry & 0x7FFF) << 8);
                if (enemy == 0) {
                    break;
                }
                if (enemy[0x20] != 0xFE) {
                    if (enemy[0x20] != 0xFD) {
                        pvars->x388 += 1 + (*(EVars_3B44F8 **)(enemy + 0x68))->x2B0;
                    }
                }
                entry++;
            }
        }
        health_fraction = pvars->x30 / (f32)pvars->x34;
        switch (pvars->x390) {
        case 0:
            advance = 1;
            break;
        case 1:
            advance = health_fraction < 0.85f;
            break;
        case 2:
            advance = health_fraction < 0.65f;
            break;
        case 3:
        case 4:
            advance = pvars->x388 < 1;
            break;
        case 5:
            advance = health_fraction < 0.6f;
            break;
        case 6:
            advance = health_fraction < 0.35f;
            break;
        case 7:
            advance = health_fraction <= 0.0f;
            break;
        }
    }
    if (D_L23_001DE2E0 != 0) {
        D_L23_001DE2E0 = 0;
        D_L23_001DE2DC = pvars->x390 + 1;
    }
    if (D_L23_001DE2DC > 0) {
        pvars->x390 = D_L23_001DE2DC - 1;
        advance = 1;
        D_L23_001DE2DC = -1;
    }
    if (advance != 0) {
        stage = pvars->x390;
        pvars->x390 = stage + 1;
        switch (stage) {
        case 0:
            func_L01_004450F0(moby, 7, 3);
            func_L23_003A4448(0, 0, 1.0f);
            func_L23_003B0010(pvars->x3A0[pvars->x390]);
            break;
        case 1:
            func_L01_004450F0(moby, 7, 3);
            func_L23_003A4448(-1, 6, 1.0f);
            func_L23_003B0010(pvars->x3A0[pvars->x390]);
            break;
        case 2:
            func_L01_004450F0(moby, 2, 2);
            func_L23_003A4448(-1, 6, 1.0f);
            func_L23_003B0010(pvars->x3A0[pvars->x390]);
            break;
        case 3:
            func_L01_004450F0(moby, 2, 2);
            func_L23_003A4448(-1, 6, 1.5f);
            func_L23_003B0010(pvars->x3A0[pvars->x390]);
            break;
        case 4:
            func_L01_004450F0(moby, 7, 3);
            func_L23_003A4448(0, 0, 1.0f);
            func_L23_003B0010(pvars->x3A0[pvars->x390]);
            pvars->x398 = 1;
            break;
        case 5:
            func_L01_004450F0(moby, 7, 3);
            func_L23_003A4448(0, 0, 1.0f);
            func_L23_003B0010(pvars->x3A0[pvars->x390]);
            pvars->x398 = 1;
            break;
        case 6:
            func_L01_004450F0(moby, 7, 3);
            func_L23_003A4448(-1, 8, 1.5f);
            func_L23_003B0010(pvars->x3A0[pvars->x390]);
            pvars->x398 = 1;
            break;
        case 7:
            break;
        }
    }
}
/* localdecomp:end func_L23_003B44F8 */

/* localdecomp:start func_L23_003B48D0 */
#include "vu0.h"
extern f32 D_L23_001DE32C;
__asm__(".extern D_L23_001DE32C, 4");
extern u8 D_001A4CC0[];
extern void func_L01_0040A8C0(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Draws debug lines from the boss: to the hero (colored by whether it has line of sight), to its
   movement goal, to its aim point, and along its knockback direction. */
void func_L23_003B48D0(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4 from;
    V4 to;
    u32 sight_color;
    u32 clear_color;

    *(u128_t *)&from = *(u128_t *)(moby + 0x10);
    *(u128_t *)&to = *(u128_t *)D_001A4CC0;
    from.z += D_L23_001DE32C;
    clear_color = 0x60008000;
    sight_color = (*(s16 *)(pvars + 0x184) == 1) ? clear_color : 0x60000080;
    func_L01_0040A8C0(&from, &to, 0x16, 1, clear_color, clear_color,
                      sight_color, sight_color, 0.1f, 1.0f, 0.0f);
    *(u128_t *)&from = *(u128_t *)(moby + 0x10);
    *(u128_t *)&to = *(u128_t *)(pvars + 0x360);
    func_L01_0040A8C0(&from, &to, 0x16, 1, 0x60006060, 0x60006060, 0x60006060, 0x60006060, 0.1f, 1.0f, 0.0f);
    *(u128_t *)&from = *(u128_t *)(moby + 0x10);
    *(u128_t *)&to = *(u128_t *)(pvars + 0x170);
    func_L01_0040A8C0(&from, &to, 0x16, 1, 0x60800000, 0x60800000, 0x60800000, 0x60800000, 0.1f, 1.0f, 0.0f);
    *(u128_t *)&from = *(u128_t *)(moby + 0x10);
    from.z += 1.0f;
    to.x = func_0038D098(*(f32 *)(pvars + 0x384)) * *(f32 *)(pvars + 0x380);
    to.y = func_0038D0B0(*(f32 *)(pvars + 0x384)) * *(f32 *)(pvars + 0x380);
    to.z = 0.0f;
    vec_add_ab(&to, &to, &from);
    func_L01_0040A8C0(&from, &to, 0x16, 1, 0x60000080, 0x60000080, 0x60000080, 0x60000080, 0.1f, 1.0f, 0.0f);
}
/* localdecomp:end func_L23_003B48D0 */

/* localdecomp:start func_L23_003B4AD0 */
/* 353 diff (needs -mvu0-use-vf0-vf2 on L23_003B3BB8.c and divs row "func_L23_003B4AD0 2 2 0") */
#include "vu0.h"
extern Moby_3B5068 *D_L23_001DE410;
__asm__(".extern D_L23_001DE410, 4");
extern s32 D_L23_001DE130;
extern s32 D_L23_001DE400;
__asm__(".extern D_L23_001DE400, 4");
extern s32 D_L23_001DE3F0;
__asm__(".extern D_L23_001DE3F0, 4");
extern u16 **D_L23_001D6764;
extern u8 *D_L23_001E0014;
void func_L23_003B5318(void);
void func_L23_003B5068(Moby_3B5068 *o);
void func_L23_003B5628(u8 *obj);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_0044F450(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00463378(void *, void *, void *, u32, u32, s32, s32, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00404808(void *, void *);

/* Updates a destructible object (class 0x1D21) tied to a scenery instance. State 1 takes damage;
   state 2 shakes and sheds particles; state 3 explodes and sets flag 4 on the group's instances.
   The first such object also drives the electric arcs between them. */
void func_L23_003B4AD0(Moby_3B4AD0 *self)
{
    Vars_3B4AD0 *pvars = self->vars;
    V4 d;
    V4 a;
    V4 b;
    V4 c;
    u8 *hit;
    f32 damage;
    f32 shake_angle;
    f32 shake_amount;
    s32 i;
    u16 *p;
    u8 *e;

    if (pvars->id < 0)
        return;
    if (D_L23_001DE410 == (Moby_3B5068 *)self)
        func_L23_003B5318();
    switch (self->b20) {
    case 0:
        func_L23_003B5068((Moby_3B5068 *)self);
        break;
    case 1:
        hit = (u8 *)func_L01_00447490(self, -1, 0);
        if (hit != 0) {
            damage = *(f32 *)(hit + 0x2C);
            if (3.0f < damage) {
                if (40.0f < damage)
                    func_L01_004450F0(self, 3, -1);
                else
                    func_L01_004450F0(self, 2, -1);
            }
            self->bA8 = 0xFF;
        }
        break;
    case 2:
        shake_angle = func_003824E0(-3.1415927f, 3.1415927f);
        shake_amount = (f32)self->h96 / (f32)D_L23_001DE130;
        d.x = (pvars->home.x - self->pos.x) + shake_amount * 0.120000005f * func_0038D098(shake_angle);
        d.y = (pvars->home.y - self->pos.y) + shake_amount * 0.120000005f * func_0038D0B0(shake_angle);
        d.z = 0.0f;
        d.w = 1.0f;
        vec_add_ab(&self->pos, &self->pos, &d);
        func_L01_0044F450(self, pvars->path);
        for (i = 4; i >= 0; i--) {
            f32 th;
            func_0038CE20(&a, &D_L23_001DE3F0, self->scale / self->cls->x24);
            vec_add_ab(&a, &a, &self->pos);
            th = func_003824E0(-3.1415927f, 3.1415927f);
            b.x = func_0038D098(th) * 0.32000002f;
            b.y = func_0038D0B0(th) * 0.32000002f;
            b.z = 0.040000003f;
            vec_add_ab(&b, &b, &d);
            b.w = 1.0f;
            func_0038CE20(&c, &b, 0.25f);
            c.w = 2.0f;
            func_L01_00463378(&a, &b, &c, 0x60807070, 0x40706060, 0xC, 8, 8, -1);
        }
        if (self->h96 >= 0x33)
            func_L01_004450F0(self, 3, -1);
        break;
    case 3:
        if (func_L01_004561B8((u8 *)self) != 0) {
            self->x34 |= 0x41;
            self->x98 = 0;
            self->rot[2] = func_003824E0(-3.1415927f, 3.1415927f);
            self->pos.z = func_003C3D30(&self->pos, 0, 0, 0.5f);
            func_003A52A0(0, 0, self);
            p = D_L23_001D6764[pvars->id];
            while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764[pvars->id])) {
                e = D_L23_001E0014 + ((*p & 0x7FFF) << 5);
                if (e == 0)
                    break;
                e[0x1E] |= 4;
                p++;
            }
            func_0038CE20(&d, &D_L23_001DE400, self->scale * 0.5f / self->cls->x24);
            vec_add_ab(&d, &d, &self->pos);
            func_L01_003303B8((u8 *)&d, 1, 0xE, 0x14, 0xC, 0xA, 0x14, 8, 7.0f, 10.0f, 1.5f, 5.0f,
                              1, 1, 1, 1, 1, 1, 0x1130007, 0, 0x688EF7, 0x6363F7, 0x7000FFFF, 0x7000FFFF, 0x8FAF, 0x70303280, 0x7F004020, 0x2800FFFF, 0x3064FF, 0);
        }
        func_L01_00404808(func_L23_003B5628, self);
        break;
    }
    self->h96++;
}
/* localdecomp:end func_L23_003B4AD0 */

/* localdecomp:start func_L23_003B5068 */
extern u16 **D_L23_001D6764;
extern u8 *D_L23_001E001C;
__asm__(".extern D_L23_001E001C, 16");
extern u8 *D_L23_001E0014_3B5068;
__asm__(".extern D_L23_001E0014_3B5068, 4");
extern s16 D_L23_0023A3C0[];
extern Moby_3B5068 *D_L23_001DE410;
__asm__(".extern D_L23_001DE410, 4");
extern s32 D_L23_001DE134;
__asm__(".extern D_L23_001DE134, 4");
extern f32 func_0038CEA8(f32 *);
extern void func_L01_0044ED88(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Sets up the destructible object: moves it onto the class 0x1D21 scenery instance of its group,
   takes its size, attaches its parts and enters state 1. The first one to run becomes the arc
   controller. */
void func_L23_003B5068(Moby_3B5068 *moby)
{
    Vars_3B5068 *pvars = moby->vars;
    u16 *entry;
    u8 *matrix;
    u8 *instance_matrix = 0;

    entry = D_L23_001D6764[pvars->id];
    while (entry != 0 && ((s16)entry[-1] >= 0 || entry == D_L23_001D6764[pvars->id])) {
        matrix = D_L23_001E001C + ((*entry & 0x7FFF) << 6);
        if (matrix == 0)
            break;
        if (D_L23_0023A3C0[(D_L23_001E0014_3B5068 + ((*entry & 0x7FFF) << 5))[0x1D]] == 0x1D21) {
            instance_matrix = matrix;
            break;
        }
        entry++;
    }
    moby->pos = *(u128_t *)(instance_matrix + 0x30);
    moby->scale *= func_0038CEA8((f32 *)(instance_matrix + 0x20));
    moby->x34 |= 0x41;
    if (D_L23_001DE410 == 0)
        D_L23_001DE410 = moby;
    pvars->pos = moby->pos;
    D_L23_001DE134 = 0;
    func_L01_0044ED88(moby, pvars->path, 0x10, -1, pvars->id, -1, 7, 0);
    moby->x34 |= 0x41;
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L23_003B5068 */

/* localdecomp:start func_L23_003B51C0 */
extern u16 *D_L23_0021C0E0[];
extern u8 *D_L23_001DF15C;
__asm__(".extern D_L23_001DF15C, 16");
extern s32 D_L23_001DF198;
extern f32 func_L01_0040E570(void *a, void *b);
extern s32 func_00382498(s32 a, s32 b);

/* Returns a random moby from the given moby's group that is in a state below 3, is not skip and
   whose squared horizontal distance from it is under max_dist_sq; 0 if there is none. */
u8 *func_L23_003B51C0(u8 *moby, u8 *skip, f32 max_dist_sq) {
    u8 *candidates[64];
    s32 count = 0;
    u16 *entry;
    u8 *other;
    if (moby == 0)
        return 0;
    {
        entry = D_L23_0021C0E0[moby[0x21]];
        while (moby[0x21] != 0xFF && moby[0x21] <= D_L23_001DF198 && entry != 0 &&
               ((s16)entry[-1] >= 0 || entry == D_L23_0021C0E0[moby[0x21]])) {
            other = D_L23_001DF15C + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (count < 0x40 && other != skip && other[0x20] < 3 && func_L01_0040E570(moby + 0x10, other + 0x10) < max_dist_sq) {
                candidates[count++] = other;
            }
            entry++;
        }
    }
    if (count > 0)
        return candidates[func_00382498(0, count - 1)];
    return 0;
}
/* localdecomp:end func_L23_003B51C0 */

/* localdecomp:start func_L23_003B5318 */
__asm__(".extern D_L23_001DE3B0, 4");
__asm__(".extern D_L23_001DE400, 4");
__asm__(".extern D_L23_001DE414, 4");
__asm__(".extern D_L23_001DE418, 8");
extern s32 D_L23_001DE3B0;
extern s32 D_L23_001DE400;
extern s32 D_L23_001DE414;
extern u8 *D_L23_001DE418[2];
extern Sparks D_L23_002A3A80;
extern s32 func_0038CAD0(void *);
extern s32 func_00382468(s32);
extern void func_L01_0040C7A0(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00404808(void *, void *);
void func_L23_003B5538(void);

/* Every 8 frames picks a new pair of nearby objects for the electric arc (usually continuing
   from the last end point) and sets up its curve and colors. While there is a pair, queues the
   arc's draw callback. */
void func_L23_003B5318(void)
{
    func_0038CAD0(&D_L23_001DE414);
    if (D_L23_001DE414 <= 0) {
        D_L23_001DE418[0] = D_L23_001DE418[1];
        if (D_L23_001DE418[1] == 0 || func_00382468(10) == 0)
            D_L23_001DE418[0] = func_L23_003B51C0((u8 *)D_L23_001DE410, 0, 1000000.0f);
        D_L23_001DE418[1] = func_L23_003B51C0(D_L23_001DE418[0], D_L23_001DE418[0], 16.0f);
        if (D_L23_001DE418[0] != 0 && D_L23_001DE418[1] != 0) {
            func_L01_0040C7A0(&D_L23_002A3A80, &D_L23_001DE3B0);
            D_L23_002A3A80.color0 = 0x606060;
            D_L23_002A3A80.x24 = 0x7070;
            D_L23_002A3A80.color1 = 0x6060;
            D_L23_002A3A80.x2C = 0x204040;
            func_0038CE20(&D_L23_002A3A80.pos[0], &D_L23_001DE400,
                          *(f32 *)(D_L23_001DE418[0] + 0x2C) / *(f32 *)(*(u8 **)(D_L23_001DE418[0] + 0x24) + 0x24));
            vec_add_ab(&D_L23_002A3A80.pos[0], &D_L23_002A3A80.pos[0], D_L23_001DE418[0] + 0x10);
            func_0038CE20(&D_L23_002A3A80.pos[1], &D_L23_001DE400,
                          *(f32 *)(D_L23_001DE418[1] + 0x2C) / *(f32 *)(*(u8 **)(D_L23_001DE418[1] + 0x24) + 0x24));
            vec_add_ab(&D_L23_002A3A80.pos[1], &D_L23_002A3A80.pos[1], D_L23_001DE418[1] + 0x10);
        }
        D_L23_001DE414 = 8;
    }
    if (D_L23_001DE418[0] != 0 && D_L23_001DE418[1] != 0)
        func_L01_00404808(func_L23_003B5538, D_L23_001DE410);
}
/* localdecomp:end func_L23_003B5318 */

/* localdecomp:start func_L23_003B54A0 */
extern u16 **D_L23_001D6764;
extern u8 *D_L23_001E0014;
extern s16 D_L23_0023A3C0[];

/* Returns 1 if the placement group holds a scenery instance of class 0x1D21, else 0. */
s32 func_L23_003B54A0(s32 group) {
    u16 *entry;
    u8 *instance;

    entry = D_L23_001D6764[group];
    while (entry != 0 && ((s16)entry[-1] >= 0 || entry == D_L23_001D6764[group])) {
        instance = D_L23_001E0014 + ((*entry & 0x7FFF) << 5);
        if (instance == 0) {
            break;
        }
        if (D_L23_0023A3C0[instance[0x1D]] == 0x1D21) {
            return 1;
        }
        entry++;
    }
    return 0;
}
/* localdecomp:end func_L23_003B54A0 */

/* localdecomp:start func_L23_003B5538 */
__asm__(".extern D_L23_001DE3B0, 4");
__asm__(".extern D_L23_001DE420, 4");
__asm__(".extern D_L23_001DE424, 4");
__asm__(".extern D_L23_001DE428, 4");
extern s32 D_L23_001DE3B0;
extern s32 D_L23_001DE420;
extern f32 D_L23_001DE424;
extern f32 D_L23_001DE428;
extern Sparks D_L23_002A3A80;
extern void func_L01_0040C948(void *, void *);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback for the electric arc: draws the jagged curve and a flickering glow of random
   size and angle at each end. */
void func_L23_003B5538(void)
{
    s32 i;
    u32 color;
    f32 size;

    func_L01_0040C948(&D_L23_002A3A80, &D_L23_001DE3B0);
    for (i = 0; i < 2; i++) {
        color = func_0038DBD8(D_L23_002A3A80.color0, D_L23_002A3A80.color1, func_003824E0(0.0f, 1.0f)) | 0x60000000;
        size = D_L23_001DE428 * func_003824E0(0.75f, 1.25f);
        func_003D9508(&D_L23_002A3A80.pos[i], D_L23_001DE420, color, 1, size, D_L23_001DE424, func_003824E0(-3.1415927f, 3.1415927f));
    }
}
/* localdecomp:end func_L23_003B5538 */

/* localdecomp:start func_L23_003B5628 */
/* 4 diff */
#include "vu0.h"


extern s32 D_L23_001DE430[2];
__asm__(".extern D_L23_001DE430, 8");
extern f32 D_L23_001DE42C;
__asm__(".extern D_L23_001DE42C, 4");
extern void func_0038D570(void *, void *);
extern long func_00389598(s32);
extern void func_003D2DA0(Quad_3B5628 *, f32 *, s32);

/* Draw callback: draws a textured diamond just above the moby's position, turned with the moby.
   One of two textures is used, chosen by the moby's address. */
void func_L23_003B5628(u8 *moby)
{
    f32 matrix[4][4] __attribute__((aligned(16)));
    Quad_3B5628 quad __attribute__((aligned(16)));
    f32 half_size;

    func_0038D570(matrix, moby + 0xC0);
    *(u128_t *)matrix[3] = *(u128_t *)(moby + 0x10);
    matrix[3][3] = 1.0f;
    matrix[3][2] += 0.02f;
    quad.tex = func_00389598(D_L23_001DE430[((s32)moby >> 8) % 2]);
    half_size = D_L23_001DE42C;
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
/* localdecomp:end func_L23_003B5628 */

/* localdecomp:start func_L23_003B5760 */
extern void func_L23_003B67B0(void *owner, void *p, int z, float f, float g);

/* Keeps the enemy standing where it is at its current heading (movement mode 0). */
void func_L23_003B5760(unsigned char *moby)
{
    func_L23_003B67B0(moby, moby + 0x10, 0, *(float *)(moby + 0xF8), 0.0f);
}
/* localdecomp:end func_L23_003B5760 */

/* localdecomp:start func_L23_003B5788 */
extern void func_L23_003B67B0(void *, void *, int, float, float);

/* Moves the enemy along its jump arc towards the goal at pvars+0x320; progress is the fraction
   of the jump done, from 0 to 1. */
void func_L23_003B5788(char *moby, float progress) {
    func_L23_003B67B0(moby, *(char **)(moby + 0x68) + 0x320, 3, *(float *)(moby + 0xF8), progress);
}
/* localdecomp:end func_L23_003B5788 */

/* localdecomp:start func_L23_003B57B8 */
#include "vu0.h"

extern s32 D_L23_001D6694;
extern f32 D_L23_001DE478;
__asm__(".extern D_L23_001DE478, 4");
extern f32 D_L23_001DE4B0;
__asm__(".extern D_L23_001DE4B0, 4");
extern s32 D_L23_001DE4A4;
__asm__(".extern D_L23_001DE4A4, 4");
extern f32 D_L23_001DE4A8;
__asm__(".extern D_L23_001DE4A8, 4");
extern Pts_3B57B8 *D_L23_0021D380[];
extern s32 func_L01_0044C108(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L23_003B6390(M_3B6390 *);
extern s32 func_L01_004561E0(void *);
extern f32 func_L01_004395E0(void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L23_003B5760(unsigned char *);
extern void func_L23_003B5788(char *, float);
extern void func_L23_003B6990(u8 *);
extern void func_L23_003B6A80(void *);
extern void func_L23_003B6AD0(u8 *);
extern void func_L23_003B6C90(u8 *);
extern s32 func_L01_00454370(void *, void *);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_L01_0044E1B8(void *, f32);
extern f32 func_00382538(void);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L23_003B67B0(void *, void *, int, float, float);

/* Main update of the class 0x1BE3 enemy: applies orders from its group, then runs its states:
   idle, wandering, keeping its distance, jumping, attacking, knockback and death. */
void func_L23_003B57B8(Moby_3B57B8 *moby)
{
    Vars_3B57B8 *pvars;
    f32 angle;
    f32 d;

    if (func_L01_0044C108(&moby->pos) == 0)
        return;
    pvars = moby->vars;
    if (D_L23_001D6694 == 2) {
        moby->x98 = 0;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
    } else {
        moby->flags &= 0xFFBE;
        moby->flags |= moby->cls->x44 & 0x1000;
        moby->x98 = *(s32 *)((u8 *)moby->cls + 0x10);
    }
    func_L23_003B6390(moby);
    switch (moby->b95) {
    case 2:
        if (pvars->h234 == 1) {
            func_L01_004450F0(moby, 7, 4);
            func_L23_003B6C90(moby);
        }
        break;
    case 3:
        if (func_L01_004561E0(moby) != 0)
            pvars->x2C4 = 500;
        if (pvars->h234 == 1) {
            func_L01_004450F0(moby, 7, 4);
            func_L23_003B6C90(moby);
        }
        if (pvars->x2C4 <= 0)
            func_L01_004450F0(moby, 4, 2);
        break;
    case 4:
        if (pvars->h234 == 0)
            func_L01_004450F0(moby, 6, 3);
        break;
    case 5:
        if (func_L01_004561E0(moby) != 0)
            func_L23_003B6C90(moby);
        break;
    }
    switch (moby->b20) {
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            moby->x98 = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0 || (moby->b43 == 1 && (moby->b60 & 2) && moby->b42 == moby->b43)) {
            if (moby->b43 != 0)
                func_003C3A10(moby, 0, func_00382468(moby->cls->x48[0x10]), 8);
            pvars->x2C0 = (func_00382498(0xB4, 0x168) * 5 + 2) / 6;
        }
        if (pvars->x2C0 == 0) {
            pvars->x2C0 = -1;
            if (moby->b43 != 1)
                func_003C3A10(moby, 1, 0, 8);
        }
        if (pvars->x2E4 != 0)
            func_L01_004450F0(moby, 5, 2);
        func_L23_003B5760(moby);
        break;
    case 5:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b43 != 3)
                func_003C3A10(moby, 3, func_00382468(moby->cls->x54[0x10]), 8);
            pvars->x2C0 = (func_00382498(0x168, 0x1E0) * 5 + 2) / 6;
            pvars->x320 = moby->pos;
        }
        if (pvars->x2C0 == 0) {
            pvars->x2C0 = -1;
            if (moby->b43 != 1)
                func_003C3A10(moby, 1, 0, 8);
        }
        if (moby->b43 == 1) {
            if ((moby->b60 & 2) && moby->b42 == moby->b43) {
                if (moby->b42 != 3)
                    func_003C3A10(moby, 3, func_00382468(moby->cls->x54[0x10]), 8);
                pvars->x2C0 = (func_00382498(0x168, 0x1E0) * 5 + 2) / 6;
            }
            func_L23_003B5760(moby);
        } else {
            angle = func_0038D160(pvars->x320.x - moby->pos.x, pvars->x320.y - moby->pos.y);
            func_L23_003B67B0(moby, &pvars->x320, 1, angle, 0.0f);
            d = func_L01_0040E570(&moby->pos, &pvars->x320);
            if (d < D_L23_001DE478 * D_L23_001DE478) {
                if (pvars->x2E0 >= 0) {
                    Pts_3B57B8 *t = D_L23_0021D380[pvars->x2E0];
                    pvars->x320 = *(t->pts + pvars->x2E8);
                    pvars->x2E8++;
                    if (pvars->x2E8 >= t->count)
                        pvars->x2E8 = 0;
                } else {
                    angle = func_00382538();
                    pvars->x320.x = func_0038D098(angle) * pvars->x2EC;
                    pvars->x320.y = func_0038D0B0(angle) * pvars->x2EC;
                    pvars->x320.z = 0.0f;
                    vec_add_ab(&pvars->x320, &pvars->x320, &pvars->x330);
                }
            }
        }
        break;
    case 6:
        if (func_L01_004561B8(moby) != 0 || pvars->x2C0 <= 0) {
            if (moby->b43 != 1)
                func_003C3A10(moby, 1, 0, 5);
        }
        if (moby->b43 == 1) {
            if ((moby->b60 & 2) && moby->b42 == moby->b43) {
                if (moby->b42 != 0)
                    func_003C3A10(moby, 0, func_00382468(moby->cls->x48[0x10]), 5);
                pvars->x2C0 = (func_00382498(0x3C, 0xB4) * 5 + 2) / 6;
            }
        }
        func_L23_003B5760(moby);
        break;
    case 7:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b43 != 4)
                func_003C3A10(moby, 4, func_00382468(moby->cls->x58[0x10]), 5);
        }
        angle = func_0038D160(moby->pos.x - pvars->v220.x, moby->pos.y - pvars->v220.y);
        pvars->x320.x = func_0038D098(angle) * D_L23_001DE4B0;
        pvars->x320.y = func_0038D0B0(angle) * D_L23_001DE4B0;
        pvars->x320.z = 0.0f;
        vec_add_ba(&pvars->x320, &pvars->x320, &pvars->v220);
        func_L23_003B67B0(moby, &pvars->x320, 2, 0.0f, 0.0f);
        d = func_L01_0040E570(&moby->pos, &pvars->x320);
        if (d < D_L23_001DE478 * D_L23_001DE478)
            func_L01_004450F0(moby, 8, -1);
        break;
    case 8:
        if (func_L01_004561B8(moby) != 0) {
            pvars->x2CC = 3;
            pvars->x300 = D_L23_001DE4A4;
            pvars->x304 = 0;
            if (moby->b43 != 0)
                func_003C3A10(moby, 0, func_00382468(moby->cls->x48[0x10]), pvars->x300 >> 1);
        }
        if (pvars->x300 <= 0 && pvars->x2CC == 3) {
            pvars->x2CC = 1;
            if (moby->b43 != 5)
                func_003C3A10(moby, 5, 0, 5);
        }
        if (moby->b43 == 5 && moby->b42 == moby->b43) {
            f32 f = func_L01_004395E0(moby);
            if (func_L01_0044E1B8(moby, 2.0f) != 0) {
                angle = func_0038D160(moby->pos.x - pvars->v220.x, moby->pos.y - pvars->v220.y);
                pvars->x320.x = func_0038D098(angle) * D_L23_001DE4A8;
                pvars->x320.y = func_0038D0B0(angle) * D_L23_001DE4A8;
                pvars->x320.z = 0.0f;
                vec_add_ab(&pvars->x320, &pvars->x320, &pvars->v220);
                pvars->x320.z = func_003C3D30(&pvars->x320, 0, 0, 0.5f);
                if (fabs_asm(pvars->x320.z - moby->pos.z) > 1.0f)
                    pvars->x320 = moby->pos;
            }
            if (2.0f <= f && f <= 9.0f)
                func_L23_003B5788(moby, (f - 2.0f) / 7.0f);
            else
                func_L23_003B5760(moby);
        } else {
            func_L23_003B5760(moby);
        }
        if (moby->b43 == 5 && func_L01_0044E1B8(moby, 28.0f) != 0)
            func_L01_004450F0(moby, 9, -1);
        func_L23_003B6990(moby);
        break;
    case 9:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b43 != 6)
                func_003C3A10(moby, 6, 0, 5);
            pvars->x320 = moby->pos;
            moby->bBC = 0;
        }
        if (func_L01_0044E1B8(moby, 35.0f) != 0) {
            angle = func_0038DAB8(moby->fF8, 3.1415927f);
            pvars->x320.x = func_0038D098(angle) * 2.0f;
            pvars->x320.y = func_0038D0B0(angle) * 2.0f;
            pvars->x320.z = 0.0f;
            vec_add_ab(&pvars->x320, &pvars->x320, &moby->pos);
            pvars->x320.z = func_003C3D30(&pvars->x320, 0, 0, 0.5f);
            if (fabs_asm(pvars->x320.z - moby->pos.z) > 1.0f)
                pvars->x320 = moby->pos;
        }
        d = func_L01_004395E0(moby);
        if (35.0f <= d && d <= 49.0f)
            func_L23_003B5788(moby, (d - 35.0f) / 14.0f);
        else
            func_L23_003B5760(moby);
        if (func_L01_0044E1B8(moby, 56.0f) != 0) {
            if (pvars->x304 != 0)
                func_L01_004450F0(moby, 10, -1);
            else
                func_L01_004450F0(moby, 7, -1);
        }
        break;
    case 10:
        if (func_L01_004561B8(moby) != 0 && moby->b43 != 2)
            func_003C3A10(moby, 2, 0, 5);
        if (moby->b42 == moby->b43 && (moby->b60 & 2))
            func_L01_004450F0(moby, 7, -1);
        func_L23_003B67B0(moby, &moby->pos, 0, func_0038D160(pvars->v220.x - moby->pos.x, pvars->v220.y - moby->pos.y), 0.0f);
        break;
    case 11: {
        s32 r = func_L01_00454370(moby, pvars->a160);
        if (pvars->x30 <= 0.0f || (r & 1) != 0) {
            func_L01_004450F0(moby, 12, 5);
        } else if ((r & 2) != 0) {
            if (moby->b95 == 4)
                func_L01_004450F0(moby, 8, -1);
            else
                func_L01_004450F0(moby, 6, 3);
        }
        break;
    }
    case 12:
        if (func_L01_004561B8(moby) != 0)
            func_L23_003B6AD0(moby);
        break;
    }
    func_L23_003B6A80(moby);
}
/* localdecomp:end func_L23_003B57B8 */

/* localdecomp:start func_L23_003B6390 */
#include "vu0.h"
extern Tgt_3B4108 D_L23_001E8780;
__asm__(".extern D_L23_001E8780, 16");
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
/* 28 diff */
extern u8 D_L23_001E1A40[];
extern u8 D_L23_001D66B0;
extern void func_L23_003B65F0(void *);
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
extern void func_L01_00451DF8(void *, void *, s32, s32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern s32 func_L01_00452F78(void *, s32, s32, s32);
void func_L23_003B6C90(u8 *a0);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 *func_00382348(s32);

/* Per-frame senses and damage for the class 0x1BE3 enemy: initializes it in state 0, handles
   hits, alerts the group, and looks for a target, dropping it again if the first sight line to
   it is blocked. */
void func_L23_003B6390(M_3B6390 *moby)
{
    V_3B6390 *pvars = moby->vars;
    V4 eye;
    V4 target_eye;
    s32 had_target;
    u8 *record;

    if (moby->b20 == 0) {
        func_L23_003B65F0(moby);
    }
    if (pvars->w30C != -1 && func_00382380(&moby->pos, pvars->w30C, 0) == 0) {
        func_L01_00446A70(moby, moby, 0x10000, &moby->pos, &D_L23_001D66B0, (f32)(pvars->h34 * 2));
    }
    func_L01_00451DF8(moby, pvars->a240, 0, 1, 2.5f);
    if (moby->b31 != 0 && func_L01_0040E548(D_L23_001E1A40, &moby->pos) < 1024.0f) {
        func_L01_004472C0(moby);
        moby->b6F = 0x1E;
    }
    if (func_L01_00452F78(moby, 0, 0, 0) != 0) {
        func_L23_003B6C90((u8 *)moby);
    }
    func_L01_00456BD0(moby, 3);
    had_target = pvars->h234 == 1;
    if (moby->b95 == 2) {
        func_L01_00456C98(moby, pvars->w2D0, 0, 0, 0, 0, 1, 0, 0, 0, pvars->f2D4, 10.0f, 1.0f);
    } else {
        func_L01_00456C98(moby, pvars->w2D8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->f2DC, 10.0f, 1.0f);
    }
    if (!had_target && pvars->h234 == 1) {
        eye = moby->pos;
        eye.z += 0.5f;
        target_eye = pvars->v220;
        target_eye.z += 0.5f;
        if (func_003D3CB0(&eye, &target_eye, 0, moby, 0) != 0 && D_L23_001E8780.x18 != pvars->w230) {
            pvars->h234 = 0;
        }
    }
    if (pvars->w230 != 0) {
        record = func_00382348(pvars->w230);
        if (record != 0) {
            record[0x31] = 0xFF;
        }
    }
}
/* localdecomp:end func_L23_003B6390 */

/* localdecomp:start func_L23_003B65F0 */
/* MATCH */
extern f32 D_L23_001DE474;
__asm__(".extern D_L23_001DE474, 4");
extern f32 D_L23_001DE478;
__asm__(".extern D_L23_001DE478, 4");

/* Initializes the class 0x1BE3 enemy's pvars (default health 2, movement settings, home
   position) and starts it in state 4. */
void func_L23_003B65F0(void *moby_ptr)
{
    M_3B6390 *moby = moby_ptr;
    V_3B6390 *pvars = moby->vars;
    f32 g;
    f32 h;

    pvars->x58 = 10;
    pvars->x5A = 2;
    pvars->x40 = 0.3f;
    pvars->x39 = 1;
    if (pvars->h34 == 0) {
        pvars->h34 = 2;
        pvars->x30 = 2.0f;
    }
    g = D_L23_001DE474;
    h = D_L23_001DE478;
    pvars->x70 = g;
    pvars->x78 = 0.5f;
    pvars->xA4 = h;
    pvars->x80 = 1.553343f;
    pvars->xA0 = 0.17453292f;
    pvars->x9C = 0.00392f;
    pvars->x74 = g;
    pvars->x170 = 11;
    pvars->x7C = 1.0f;
    pvars->x190 = g;
    pvars->x194 = g;
    pvars->x19C = 0.15f;
    pvars->x1D7 = 1;
    pvars->x171 = 7;
    pvars->x1CC = 7;
    pvars->x1D8 = 0;
    pvars->x1B8 = 0.1f;
    pvars->x1BC = 1.0f;
    pvars->x1CD = 14;
    pvars->x1DB = 20;
    pvars->x184 = 0.010000001f;
    pvars->x17C = 0.3f;
    pvars->x180 = 0.030000001f;
    pvars->x1A9 = 0;
    pvars->x188 = 0.010000001f;
    pvars->x18C = 0.00080000004f;
    pvars->x1A0 = moby->pos.z - 10.0f;
    pvars->x2C0 = 0;
    pvars->x2C4 = 0;
    pvars->x2C8 = 0;
    pvars->x2CC = 0;
    pvars->x2F0 = 0;
    pvars->x2F4 = 0;
    pvars->x2E8 = 0;
    pvars->x320 = moby->pos;
    pvars->x330 = moby->pos;
    if (pvars->x308 != 0)
        func_L01_004450F0(moby, 4, 1);
    else
        func_L01_004450F0(moby, 4, 2);
}
/* localdecomp:end func_L23_003B65F0 */

/* localdecomp:start func_L23_003B67B0 */
/* MATCH: needs -mvu0-use-vf0-vf2 on L23_003B3BB8.c (vec_* helpers) */
#include "vu0.h"

extern f32 D_L23_001DE47C;
__asm__(".extern D_L23_001DE47C, 4");
extern s32 D_L23_001DE440;
__asm__(".extern D_L23_001DE440, 4");
extern f32 D_L23_001DE460[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE460, 4");
extern f32 D_L23_001DE448[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE448, 4");
extern f32 D_L23_001DE498;
__asm__(".extern D_L23_001DE498, 4");
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_0045A748(void *, void *);
extern void func_L01_0045AA10(void *, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern s32 func_L01_0045AA30(u8 *, u128_t *);
extern void func_0038CE20(void *, void *, f32);

/* Moves the enemy in the given mode: 0 turns in place to yaw, 1 and 2 walk towards target, 3
   follows a parabolic jump from where the mode began to pvars+0x320, with progress from 0 to 1.
   A change of mode reloads the walking speeds. */
void func_L23_003B67B0(void *moby_ptr, void *target, int mode, float yaw, float progress)
{
    u8 *moby = moby_ptr;
    Vars_3B67B0 *pvars = *(Vars_3B67B0 **)(moby + 0x68);
    V4 arc_pos;
    u128_t step;
    f32 height;

    if (mode != pvars->x2C8) {
        if (mode == 2) {
            *(f32 *)(moby + 0x48) = D_L23_001DE47C;
        }
        if (D_L23_001DE440 != 0) {
            *(f32 *)(moby + 0x48) = 0.1f;
        }
        func_L01_0045BD78(moby, D_L23_001DE460[mode] * *(f32 *)(moby + 0x48), D_L23_001DE448[mode] * *(f32 *)(moby + 0x48),
                          *(f32 *)(moby + 0x48) * 0.0050265486f, *(f32 *)(moby + 0x48) * 0.12566371f);
        if (mode == 3) {
            pvars->x310 = *(u128_t *)(moby + 0x10);
            pvars->xA8 = 0x514;
        } else {
            pvars->xA8 = 0;
        }
    }
    pvars->x2C8 = mode;
    switch (mode) {
    case 0:
        func_L01_0045AA10(moby, yaw);
        func_L01_0045BD10(moby, yaw);
        break;
    case 1:
    case 2:
        func_L01_0045A748(moby, target);
        break;
    case 3:
        height = progress + progress - 1.0f;
        height = (1.0f - height * height) * D_L23_001DE498;
        vec_sub_ba(&arc_pos, &pvars->x320, &pvars->x310);
        func_0038CE20(&arc_pos, &arc_pos, progress);
        vec_add_ba(&arc_pos, &arc_pos, &pvars->x310);
        arc_pos.z += height;
        vec_sub_ba(&step, &arc_pos, moby + 0x10);
        func_L01_0045AA30(moby, &step);
        break;
    }
}
/* localdecomp:end func_L23_003B67B0 */

/* localdecomp:start func_L23_003B6990 */
extern u8 D_001A4BE0[];
extern void func_003C2F58(void *, s32, void *);
extern f32 func_L01_004395E0(void *);
extern void func_L03_00433C70(void *, Vec4 *, Vec4 *, s32, f32, f32, s32, s32, s32);

/* During frames 10 to 16 of the attack, applies damage along the line between joints 1 and 2.
   Also sets pvars+0x304 once the hero records this moby at +0x2808 (probably as the last one to
   hurt him). */
void func_L23_003B6990(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    Vec4 joint1;
    Vec4 joint2;
    u8 striking = 0;
    f32 frame;

    if (*(s32 *)(pvars + 0x2CC) == 1) {
        func_003C2F58(moby, 1, &joint1);
        func_003C2F58(moby, 2, &joint2);
        frame = func_L01_004395E0(moby);
        striking = (10.0f <= frame && frame <= 16.0f);
    }
    if (*(s32 *)(pvars + 0x304) == 0 && *(u8 **)(D_001A4BE0 + 0x2808) == moby) {
        *(s32 *)(pvars + 0x304) = 1;
    }
    if (striking) {
        func_L03_00433C70(moby, &joint1, &joint2, 1, 1.0f, 1.0f, 0, 1, 0);
    }
}
/* localdecomp:end func_L23_003B6990 */

/* localdecomp:start func_L23_003B6A80 */
extern s32 func_0038CAD0(void *);

/* Counts the enemy's age at +0x96 and ticks its three timers. */
void func_L23_003B6A80(void *moby) {
    u8 *pvars;
    u16 age;

    age = *(u16 *)((u8 *)moby + 0x96);
    pvars = *(u8 **)((u8 *)moby + 0x68);
    if (age <= 0xFFFEU) {
        *(u16 *)((u8 *)moby + 0x96) = (u16) (age + 1);
    }
    func_0038CAD0(pvars + 0x2C0);
    func_0038CAD0(pvars + 0x2C4);
    func_0038CAD0(pvars + 0x300);
}
/* localdecomp:end func_L23_003B6A80 */

/* localdecomp:start func_L23_003B6AD0 */
/* 29 diff */
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L03_0043FC00(s32, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void func_L01_004443E8(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);

/* Kills the enemy: scatters debris, records the kill, plays a sound, spawns an explosion and
   removes the moby. */
void func_L23_003B6AD0(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    Vec4 debris_velocity;
    Vec4 blast_pos;

    debris_velocity.v[0] = func_0038D098(*(f32 *)(pvars + 0x2F8)) * (*(f32 *)(pvars + 0x2FC) * 0.020000001f);
    debris_velocity.v[1] = func_0038D0B0(*(f32 *)(pvars + 0x2F8)) * (*(f32 *)(pvars + 0x2FC) * 0.020000001f);
    debris_velocity.v[2] = 0.0f;
    func_L03_0043FC00((s32)moby, 0x3FF, (u8 *)&debris_velocity, 3, 3, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0.05f);
    func_L01_004443E8(moby, 0, 3);
    func_003A52A0(3, 0, moby);
    blast_pos = *(Vec4 *)(moby + 0x10);
    blast_pos.v[2] += 0.2f;
    func_L01_003303B8((u8 *)&blast_pos, 1, 10, 20, 0, 4, 20, 2, 0.2f, 0.0f, 0.0f, 0.0f,
        1, 1, 1, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    func_003C2880(moby);
}
/* localdecomp:end func_L23_003B6AD0 */

/* localdecomp:start func_L23_003B6C90 */
extern u16 *D_L23_0021C0E0[];
extern u8 *D_L23_001DF15C;
__asm__(".extern D_L23_001DF15C, 16");
extern s32 D_L23_001DF198;
extern void func_L01_004450F0(void *a0, s32 a1, s32 a2);

/* For a moby with order 2 (+0x95), puts every class 0x1BE3 moby of its group into state 6, so
   the group reacts together. */
void func_L23_003B6C90(u8 *moby) {
    u16 *entry;
    u8 *other;
    if (moby[0x21] == 0xFF) return;
    entry = D_L23_0021C0E0[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L23_001DF198 && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == D_L23_0021C0E0[moby[0x21]])) {
        other = D_L23_001DF15C + ((*entry & 0x7FFF) << 8);
        if (other == 0) break;
        if (*(s16 *)(other + 0xAA) == 0x1BE3 && moby[0x95] == 2) {
            func_L01_004450F0(other, 6, 3);
        }
        entry++;
    }
}
/* localdecomp:end func_L23_003B6C90 */

/* localdecomp:start func_L23_003B6D78 */
extern u16 *D_L23_0021C0E0[];
extern u8 *D_L23_001DF15C;
__asm__(".extern D_L23_001DF15C, 16");
extern s32 D_L23_001DF198;
__asm__(".extern D_L23_001DF198, 16");
extern void func_L01_004450F0(void *, s32, s32);

/* Puts every class 0x1BE3 moby of the group whose order byte (+0x95) is 1 into state 4. */
void func_L23_003B6D78(s32 group) {
    u16 *entry;
    u8 *moby;

    entry = D_L23_0021C0E0[group];
    if ((group & 0xFF) == 0xFF || group > D_L23_001DF198 || entry == 0) {
        return;
    }
    for (;;) {
        moby = D_L23_001DF15C + ((*entry & 0x7FFF) << 8);
        if (moby == 0) {
            return;
        }
        if (*(s16 *)(moby + 0xAA) == 0x1BE3 && moby[0x95] == 1) {
            func_L01_004450F0(moby, 4, 2);
        }
        entry++;
        if ((group & 0xFF) == 0xFF) {
            return;
        }
        if (group > D_L23_001DF198) {
            return;
        }
        if (entry == 0) {
            return;
        }
        if ((s16)entry[-1] >= 0) {
            continue;
        }
        if (entry == D_L23_0021C0E0[group]) {
            continue;
        }
        return;
    }
}
/* localdecomp:end func_L23_003B6D78 */
