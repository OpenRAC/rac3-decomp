#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_003068B8 */
typedef int s128_003068B8 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x20];
    s128_003068B8 flame_pos[2]; /* 0x20 */
    u8 pad40[0x4F0 - 0x40];
    f32 u_speed[4];             /* 0x4F0: each flame's u scroll a frame */
    f32 u[4];                   /* 0x500 */
    f32 strength;               /* 0x510 */
    s32 active;                 /* 0x514 */
    s32 phase;                  /* 0x518: 0 growing, 2 holding, 1 falling */
    f32 rate;                   /* 0x51C: the spring's */
    s32 hold;                   /* 0x520: frames */
    u8 pad524[0x530 - 0x524];
} Pool_003068B8;

__asm__(".extern D_L01_001DC5C8, 4");
extern Pool_003068B8 *D_L01_001DC5C8; /* the 10 pools */
extern void func_L01_004CAB30(void *out, void *pos);
extern f32 func_L01_004482A0(f32 *value, f32 target, f32 *rate, f32 gain, f32 damping, f32 cap);
extern s32 func_0038CAD0(void *timer);

/* lava_pools_update: the Lava Gun's 10 burning pools: each one's flames keep to what they
   stand on and their textures scroll; its strength springs to 0.5 (game_spring 0.0024,
   0.00024, at most 0.024 a frame: NTSC's x 1.2), holds 50 frames and springs back to 0. */
void func_L01_003068B8(void)
{
    s32 i;
    s32 j;
    Pool_003068B8 *pool;
    f32 full;
    f32 none;

    for (i = 0; i < 10; i++) {
        /* the slot's address, index first */
        pool = (Pool_003068B8 *)(i * sizeof(Pool_003068B8) + (u32)D_L01_001DC5C8);
        if (pool->active != 1) {
            continue;
        }
        for (j = 0; j < 2; j++) {
            func_L01_004CAB30(&pool->flame_pos[j], &pool->flame_pos[j]);
            pool->u[j] += pool->u_speed[j];
            if (pool->u[j] <= -8.0f) {
                pool->u[j] += 8.0f;
            }
        }
        if (pool->phase == 0) {
            full = 0.5f;
            func_L01_004482A0(&pool->strength, full, &pool->rate, 0.0024f, 0.00024000001f, 0.024f);
            if (pool->strength == full) {
                pool->phase = 2;
                pool->hold = 50;
            }
        } else if (pool->phase == 1) {
            none = 0.0f;
            func_L01_004482A0(&pool->strength, none, &pool->rate, 0.0024f, 0.00024000001f, 0.024f);
            if (pool->strength == none) {
                pool->active = 0;
            }
        } else if (func_0038CAD0(&pool->hold) != 0) {
            pool->phase = 1;
        }
    }
}
/* localdecomp:end func_L01_003068B8 */

/* localdecomp:start func_L01_00306A98 */
#include "vu0.h"
typedef struct { u8 pad0; u8 level; u8 pad2[0xEE]; } Row_00306A98;
typedef struct {
    f32 vertex[4][4];
    s32 color[4];
    f32 uv[4][2];
    long tag, texture, mode, clamp;
} Packet_00306A98;
__asm__(".extern D_L01_001DC5C8, 4");
extern Pool_003068B8 *D_L01_001DC5C8;
extern u8 D_001425C0[];
extern Row_00306A98 D_L01_002C5600_00306A98[];
static inline Row_00306A98 *weapon_row_00306A98(s32 item) {
    return D_L01_002C5600_00306A98 + D_001425C0[item];
}
extern vu0_v4 D_L01_001E29C0;
typedef struct {
    u8 pad0[0x20];
    s128_003068B8 flame_pos[2]; /* 0x20 */
    u8 pad40[0x60 - 0x40];
    Packet_00306A98 src[2];     /* 0x60: the quads' model vertices */
    u8 pad180[0x2A0 - 0x180];
    Packet_00306A98 dst[2];     /* 0x2A0: the quads drawn */
    u8 pad3C0[0x4E0 - 0x3C0];
    s32 flip[4];                /* 0x4E0 */
    f32 u_speed[4];             /* 0x4F0 */
    f32 u[4];                   /* 0x500 */
    f32 strength;               /* 0x510 */
    s32 active;                 /* 0x514 */
    s32 phase;                  /* 0x518 */
    u8 pad51C[0x530 - 0x51C];
} Pool_00306A98;
void func_L01_00306A98(s32 arg)
{
    extern void func_L01_00307058(s32, f32 *, f32 *, s32, f32);
    extern long func_00389598(s32);
    extern void func_003C5180(void *, void *, s32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_003D2DA0();
    f32 matrix[4][4];
    vu0_v4 delta;
    vu0_v4 direction;
    s32 i;
    Pool_00306A98 *pool;
    s32 j;
    s32 alpha;
    for (i = 0; i < 10; i++) {
        pool = (Pool_00306A98 *)(i * sizeof(Pool_00306A98) + (u32)D_L01_001DC5C8);
        if (pool->active != 1) continue;
        if (pool->phase == 1) alpha = (s32)(pool->strength * 64.0f * 2.0f);
        else alpha = 64;
        if (weapon_row_00306A98(0x11)->level >= 4) {
            func_L01_00307058(arg, (f32 *)&pool->flame_pos[0], (f32 *)pool, (alpha << 24) | 0x802020, 0.35f);
            func_L01_00307058(arg, (f32 *)&pool->flame_pos[0], (f32 *)pool, (alpha << 24) | 0xFFFFFF, 0.075f);
            continue;
        }
        func_L01_00307058(arg, (f32 *)&pool->flame_pos[0], (f32 *)pool, (alpha << 24) | 0x103080, 0.35f);
        func_L01_00307058(arg, (f32 *)&pool->flame_pos[0], (f32 *)pool, (alpha << 24) | 0xFFFFFF, 0.075f);
        for (j = 0; j < 2; j++) {
            Packet_00306A98 *dst = &pool->dst[j];
            f32 *pos;
            dst->texture = func_00389598(23);
            dst->mode = 0xFF9000000260L;
            dst->tag = 0;
            dst->clamp = ((long)(j % 2 + 1) << 2) | 0x8000000040L;
            if (weapon_row_00306A98(0x11)->level >= 4) {
                pool->dst[j].color[0] = pool->dst[j].color[2] = (alpha << 24) + 0x803010;
                pool->dst[j].color[1] = pool->dst[j].color[3] = 0x803010;
            } else {
                pool->dst[j].color[0] = pool->dst[j].color[2] = (alpha << 24) + 0x103080;
                pool->dst[j].color[1] = pool->dst[j].color[3] = 0x103080;
            }
            if (pool->flip[j] != 0) {
                pool->dst[j].uv[0][0] = pool->u[j] + 0.0f;
                pool->dst[j].uv[0][1] = 0.0f;
                pool->dst[j].uv[1][0] = pool->u[j] + 1.0f;
                pool->dst[j].uv[1][1] = 0.0f;
                pool->dst[j].uv[2][0] = pool->u[j] + 0.0f;
                pool->dst[j].uv[2][1] = 1.0f;
                pool->dst[j].uv[3][0] = pool->u[j] + 1.0f;
                pool->dst[j].uv[3][1] = 1.0f;
            } else {
                pool->dst[j].uv[0][0] = pool->u[j] + 0.0f;
                pool->dst[j].uv[0][1] = 1.0f;
                pool->dst[j].uv[1][0] = pool->u[j] + 1.0f;
                pool->dst[j].uv[1][1] = 1.0f;
                pool->dst[j].uv[2][0] = pool->u[j] + 0.0f;
                pool->dst[j].uv[2][1] = 0.0f;
                pool->dst[j].uv[3][0] = pool->u[j] + 1.0f;
                pool->dst[j].uv[3][1] = 0.0f;
            }
            pos = (f32 *)&pool->flame_pos[j];
            vec_sub_ba(&delta, &D_L01_001E29C0, pos);
            func_003C5180(pos, &direction, 1);
            func_0038CF68(matrix[0], (f32 *)&delta, 1.0f);
            func_0038CE90(matrix[1], matrix[0], &direction);
            func_0038CF68(matrix[1], matrix[1], 1.0f);
            func_0038CE90(matrix[2], matrix[1], matrix[0]);
            matrix[3][0] = pos[0];
            matrix[3][1] = pos[1];
            matrix[3][2] = pos[2];
            matrix[3][3] = 1.0f;
            if (pool->phase == 1) {
                func_0038CE20(pool->dst[j].vertex[0], pool->src[j].vertex[0], 0.5f);
                func_0038CE20(pool->dst[j].vertex[1], pool->src[j].vertex[1], 0.5f);
                func_0038CE20(pool->dst[j].vertex[2], pool->src[j].vertex[2], 0.5f);
                func_0038CE20(pool->dst[j].vertex[3], pool->src[j].vertex[3], 0.5f);
            } else {
                func_0038CE20(pool->dst[j].vertex[0], pool->src[j].vertex[0], pool->strength);
                func_0038CE20(pool->dst[j].vertex[1], pool->src[j].vertex[1], pool->strength);
                func_0038CE20(pool->dst[j].vertex[2], pool->src[j].vertex[2], pool->strength);
                func_0038CE20(pool->dst[j].vertex[3], pool->src[j].vertex[3], pool->strength);
            }
            func_003D2DA0(&pool->dst[j], matrix[0], 0);
        }
    }
}
/* localdecomp:end func_L01_00306A98 */

/* localdecomp:start func_L01_00307058 */
typedef struct {
    f32 m[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    f32 r[4][4];
    f32 rot[4];
} S_35A8A0;

extern void func_L01_00305C50(S_35A8A0 *);
extern long func_00389598(s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(f32 *);
extern void func_0038D328(f32 *, f32 *);
extern void func_0038CE20(f32 *, f32 *, f32);
extern void func_003D2DA0(S_35A8A0 *, f32 *, s32);

void func_L01_00307058(s32 unused, f32 *pos, f32 *dir, s32 color, f32 scale) {
    S_35A8A0 s;

    func_L01_00305C50(&s);
    s.x50 = 0;
    s.x5C = 1.0f;
    s.x60 = 1.0f;
    s.x68 = 1.0f;
    s.x6C = 1.0f;
    s.x54 = 0;
    s.x58 = 0;
    s.x64 = 0;
    s.x78 = func_00389598(11);
    s.x80 = 0xFF9000000260L;
    s.x88 = 0x8000000048L;
    s.x70 = 0;
    s.c4C = color;
    s.c48 = color;
    s.c44 = color;
    s.c40 = color;
    s.rot[3] = 0.0f;
    s.rot[2] = func_0038D160(dir[0], dir[1]);
    s.rot[1] = -func_0038D160(func_0038CED8(dir), dir[2]);
    s.rot[0] = 0.0f;
    func_0038D328(s.r[0], s.rot);
    s.r[3][3] = 1.0f;
    s.r[3][0] = pos[0];
    s.r[3][1] = pos[1];
    s.r[3][2] = pos[2];
    func_0038CE20(s.m[0], s.m[0], scale);
    func_0038CE20(s.m[1], s.m[1], scale);
    func_0038CE20(s.m[2], s.m[2], scale);
    func_0038CE20(s.m[3], s.m[3], scale);
    func_003D2DA0(&s, s.r[0], 0);
}
/* localdecomp:end func_L01_00307058 */

/* localdecomp:start func_L01_003071C8 */
#include "vu0.h"

typedef int s128_003071C8 __attribute__((mode(TI)));
typedef struct {
    f32 x0[3];
    f32 xC[3];
    f32 x18[3];
    f32 x24[3];
    f32 x30[3];
    f32 x3C[3];
    u8 pad48[0x50 - 0x48];
    s128_003071C8 x50;
    s128_003071C8 x60;
    u8 pad70[0x80 - 0x70];
} Spark_003071C8;
typedef struct {
    u8 pad0[0x50];
    f32 x50;
    u8 pad54[0xF0 - 0x54];
} Entry_003071C8;
typedef struct {
    f32 x0;
    s32 x4;
    s32 x8;
    f32 xC;
    f32 x10;
    u8 pad14[0x20 - 0x14];
    u8 x20[0x10];
    f32 x30;
    u8 pad34[0x3C - 0x34];
    f32 x3C;
} Vars_003071C8;

typedef struct {
    u8 pad0[0x6F0];
    u8 x6F0[0x10];
    u8 pad700[0xBD8 - 0x700];
    s32 xBD8;
    u8 padBDC[0x1210 - 0xBDC];
    s32 x1210;
    u8 pad1214[0x1220 - 0x1214];
    s32 x1220;
    u8 pad1224[0x1430 - 0x1224];
    s32 x1430;
    u8 pad1434[0x16B0 - 0x1434];
    s32 x16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 x16D4;
    s32 x16D8;
    u8 pad16DC[0x25C4 - 0x16DC];
    s32 x25C4;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 x25ED;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 x2874;
    u8 pad2876[0x28BC - 0x2876];
    s32 x28BC;
} Hero_003071C8;

extern Hero_003071C8 D_001A4BE0_003071C8;
__asm__(".extern D_001A4BE0_003071C8, 16");
extern u8 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern u8 D_001425D0 __attribute__((section(".data")));
typedef struct {
    s32 x0;
    u8 pad4[0x1C - 0x4];
    f32 x1C;
} Aim_003071C8;
extern Aim_003071C8 D_L01_001E1700_003071C8 __attribute__((section(".sdata")));
extern Spark_003071C8 D_L01_0026FB30_003071C8[];
extern Entry_003071C8 D_L01_002C5600_003071C8[];
extern u8 D_L01_001E29E0_003071C8[];
__asm__(".extern D_L01_001DC5E8_003071C8, 4");
extern s32 D_L01_001DC5E8_003071C8;
__asm__(".extern D_L01_001DC5EC_003071C8, 4");
extern f32 D_L01_001DC5EC_003071C8;
__asm__(".extern D_L01_001DC5F0_003071C8, 4");
extern f32 D_L01_001DC5F0_003071C8;
__asm__(".extern D_L01_001DC5F4_003071C8, 4");
extern f32 D_L01_001DC5F4_003071C8;
__asm__(".extern D_L01_001DC5F8_003071C8, 4");
extern f32 D_L01_001DC5F8_003071C8;
__asm__(".extern D_L01_001DC5FC_003071C8, 4");
extern f32 D_L01_001DC5FC_003071C8;
__asm__(".extern D_L01_001DC600_003071C8, 4");
extern s32 D_L01_001DC600_003071C8;
__asm__(".extern D_L01_001DC604_003071C8, 4");
extern u8 *D_L01_001DC604_003071C8;
__asm__(".extern D_L01_001DC608_003071C8, 4");
extern s32 D_L01_001DC608_003071C8;

extern s32 func_0038CAD0(void *timer);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0043A430_003071C8(void *, s32, void *);
extern s32 func_L01_004572B0_003071C8(void *, s32, void *);
extern char *func_L01_00457480_003071C8(s32, s32);
extern f32 func_L01_00443A18_003071C8(f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_005003D0_003071C8(s32, s32);
extern u32 func_L01_004CB1F0_003071C8(f32, f32);
extern void func_L01_003F6F20_003071C8(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_L01_0040E050_003071C8(void *);
extern s32 func_L01_0030A130_003071C8(void);
extern s32 func_L01_005118D0_003071C8(s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_00457588_003071C8(s32, vu0_v4 *, vu0_v4 *, f32);
extern u8 *func_L01_00309B80_003071C8(u8 *gun, s32 level, s128_003071C8 *pos, s128_003071C8 *velocity);
extern void func_L01_00404A10_003071C8(void *, void *);
extern void func_L01_00307858_003071C8(void);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

void func_L01_003071C8(u8 *obj)
{
    extern void func_0038CF68(f32 *,f32 *,f32);
    Vars_003071C8 *vars;
    s32 ready;
    s32 i;
    s32 state;
    u8 *shot;
    vu0_v4 vel;
    vu0_v4 pos;
    s128_003071C8 buf;
    f32 speed;

    ready = 1;
    vars = *(Vars_003071C8 **)(obj + 0x68);
    if (D_001A4BE0_003071C8.x25C4 == 0x1D) {
        if (func_0038CAD0(&D_001A4BE0_003071C8.x28BC) == 0) {
            ready = 0;
        }
    } else {
        D_001A4BE0_003071C8.x28BC = 0x21;
    }
    if (D_001A4BE0_003071C8.x1430 != 0) {
        D_001A4BE0_003071C8.xBD8 = D_001A4BE0_003071C8.x1430;
    }
    switch (obj[0x20]) {
    case 0:
        vars->x0 = 0.366666675f;
        obj[0x20] = 1;
        D_L01_001E1700_003071C8.x1C = -1.0f;
        D_L01_001DC600_003071C8 = 0;
        D_L01_001DC5E8_003071C8 = 0;
        if (obj[0x43] != 0 || (obj[0x60] & 2)) {
            func_003C3A10(obj, 1, 0, 0);
        }
        vars->xC = 0.0f;
        vars->x10 = 0.0f;
        func_L01_0043A430_003071C8(obj, 0, vars->x20);
        vars->x4 = func_L01_004572B0_003071C8(obj, 0, &buf);
        vars->x8 = (s32)func_L01_00457480_003071C8(*(s16 *)(obj + 0xAA), vars->x4);
        for (i = 0; i < 4; i++) {
            D_L01_0026FB30_003071C8[i].x0[0] = 0.0f;
            D_L01_0026FB30_003071C8[i].x0[1] = 0.0f;
            D_L01_0026FB30_003071C8[i].x0[2] = 0.0f;
            D_L01_0026FB30_003071C8[i].xC[0] = func_L01_00443A18_003071C8(0.05f, 0.3f);
            D_L01_0026FB30_003071C8[i].xC[1] = func_L01_00443A18_003071C8(0.05f, 0.3f);
            D_L01_0026FB30_003071C8[i].xC[2] = func_L01_00443A18_003071C8(0.05f, 0.3f);
            D_L01_0026FB30_003071C8[i].x18[0] = func_003824E0(0.25f, 0.75f);
            D_L01_0026FB30_003071C8[i].x18[1] = func_003824E0(0.25f, 0.75f);
            D_L01_0026FB30_003071C8[i].x18[2] = func_003824E0(0.25f, 0.75f);
            D_L01_0026FB30_003071C8[i].x24[0] = 0.0f;
            D_L01_0026FB30_003071C8[i].x24[1] = 0.0f;
            D_L01_0026FB30_003071C8[i].x24[2] = 0.0f;
            D_L01_0026FB30_003071C8[i].x30[0] = func_L01_00443A18_003071C8(0.05f, 0.3f);
            D_L01_0026FB30_003071C8[i].x30[1] = func_L01_00443A18_003071C8(0.05f, 0.3f);
            D_L01_0026FB30_003071C8[i].x30[2] = func_L01_00443A18_003071C8(0.05f, 0.3f);
            D_L01_0026FB30_003071C8[i].x3C[0] = func_003824E0(0.25f, 0.75f);
            D_L01_0026FB30_003071C8[i].x3C[1] = func_003824E0(0.25f, 0.75f);
            D_L01_0026FB30_003071C8[i].x3C[2] = func_003824E0(0.25f, 0.75f);
            qzero(&D_L01_0026FB30_003071C8[i].x50);
            qzero(&D_L01_0026FB30_003071C8[i].x60);
        }
        break;
    case 1:
        D_L01_001E1700_003071C8.x1C = -1.0f;
        if (D_L01_001DC5E8_003071C8 == 0) {
            vars->xC = 0.0f;
            D_L01_001DC5E8_003071C8 = 1;
        }
        if (D_001A4BE0_003071C8.x25C4 == 1) {
            func_L01_005003D0_003071C8(0x1D, 1);
        }
        if (D_001A4BE0_003071C8.x25C4 == 0x1D || D_001A4BE0_003071C8.x16B0 != 0) {
            func_L01_003F6F20_003071C8(0, obj, func_L01_004CB1F0_003071C8(1.0f, 150.0f), 0, 0x21, -1, 4,
                              0.800000012f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            D_001A4BE0_003071C8.x16D4 = 0;
            D_001A4BE0_003071C8.x16D8 = 0;
        }
        if (func_L01_0040E050_003071C8(vars) != 0 && ready != 0 && D_001A4BE0_003071C8.x25ED == 0
            && (*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0_003071C8.x1210) != 0 && func_L01_0030A130_003071C8() == 0
            && D_001A4BE0_003071C8.x1220 >= 0x13) {
            if (func_L01_005118D0_003071C8(-1, 1) != 0) {
                D_L01_001E1700_003071C8.x0 = 1;
                func_003A52A0(2, 0, obj);
                switch (D_L01_001DC600_003071C8) {
                case 0:
                    D_L01_001DC600_003071C8 = 1;
                    vars->xC = D_L01_001DC5F4_003071C8;
                    vars->x0 = 1.0f / (&D_L01_002C5600_003071C8[D_001425D0])->x50;
                    break;
                case 2:
                    D_L01_001DC600_003071C8 = 1;
                    vars->x0 = 1.0f / (&D_L01_002C5600_003071C8[D_001425D0])->x50;
                    break;
                }
            } else if ((*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0_003071C8.x1210) != 0 || D_L01_001E1700_003071C8.x0 == 1) {
                func_003A52A0(6, 0, obj);
                D_L01_001E1700_003071C8.x0 = 0;
            }
        }
        state = D_L01_001DC600_003071C8;
        switch (state) {
        case 0:
            if (vars->xC < D_L01_001DC5F4_003071C8) {
                vars->xC = vars->xC + D_L01_001DC5F8_003071C8;
                if (D_L01_001DC5F4_003071C8 < vars->xC) {
                    vars->xC = D_L01_001DC5F4_003071C8;
                }
            }
            break;
        case 1:
            vars->xC = vars->xC + D_L01_001DC5EC_003071C8;
            if (D_L01_001DC5FC_003071C8 < vars->xC) {
                func_003C2F58(obj, 0, &pos);
                speed = 0.400000036f;
                if (D_001A4BE0_003071C8.x2874 == state) {
                    func_0038CF68((f32 *)&vel, (f32 *)(obj + 0xD0), -speed);
                } else if (D_001A4BE0_003071C8.x16B0 == state) {
                    func_0038CF68((f32 *)&vel, (f32 *)D_L01_001E29E0_003071C8, speed);
                } else {
                    func_0038CF68((f32 *)&vel, (f32 *)D_001A4BE0_003071C8.x6F0, speed);
                }
                if (D_001A4BE0_003071C8.xBD8 != 0) {
                    func_L01_00457588_003071C8(D_001A4BE0_003071C8.xBD8, &pos, &vel, speed);
                }
                shot = func_L01_00309B80_003071C8(obj, vars->x4, (s128_003071C8 *)&pos, (s128_003071C8 *)&vel);
                D_L01_001DC604_003071C8 = shot;
                if (shot != 0) {
                    *(u8 **)(shot + 0xB8) = obj;
                }
                D_L01_001DC608_003071C8 = 0x2A;
                D_L01_001DC600_003071C8 = 2;
            }
            break;
        case 2:
            vars->xC = vars->xC - D_L01_001DC5F0_003071C8;
            if (vars->xC <= D_L01_001DC5F4_003071C8) {
                vars->xC = D_L01_001DC5F4_003071C8;
                D_L01_001DC600_003071C8 = 0;
            }
            break;
        }
        if (obj[0x31] != 0) {
            func_L01_00404A10_003071C8(func_L01_00307858_003071C8, obj);
        }
        vars->x10 = func_0038DAB8(vars->x10, vars->xC * 0.376991153f);
        vars->x30 = func_0038D0B0(vars->x10 * 0.5f);
        vars->x3C = func_0038D098(vars->x10 * 0.5f);
        break;
    }
}
/* localdecomp:end func_L01_003071C8 */

/* localdecomp:start func_L01_00307858 */
__asm__(".extern D_L01_001DC60C, 4");
extern f32 D_L01_001DC60C;
__asm__(".extern D_L01_001DC610, 4");
extern f32 D_L01_001DC610;
__asm__(".extern D_L01_001DC5F4, 4");
extern f32 D_L01_001DC5F4;
extern f32 D_L01_002A7EA0[];
extern u8 D_L01_0026FB30[];
extern vu0_v4 D_L01_001E1710 __attribute__((section(".sdata")));
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003CA4A0(void *, s32, void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_003A9440(int, long);
extern s32 func_0013D3E0(void);
void func_L01_003083E8(s32 a0, f32 *e, s32 n);
void func_L01_00308508(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls);
void func_L01_003086D0(u8 *object, vu0_v4 *origin, vu0_v4 *out, f32 radius);
void func_L01_00308848(s32 unused, s32 target, u32 color, s32 n, f32 scale);
void func_L01_00308DE0(u8 *obj, s32 idx, f32 *out, f32 *off);
void func_L01_00308E88(vu0_v4 *position, s32 count, f32 scale);

void func_L01_00307858(u8 *self) {
    extern void func_0038D028(f32 *, f32 *, f32 *);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68_00307858(f32 *, f32 *, f32);
    extern void func_L01_00448340(void *, void *, s32 *, f32, f32, f32);
    vu0_v4 v[5];
    vu0_v4 pts[5];
    vu0_v4 m[4];
    vu0_v4 rows[4];
    s32 id;
    s32 junk;
    u8 *p;
    s32 i;
    s32 r;

    func_003A9440(0x47, 0x53001);
    p = *(u8 **)(self + 0x68);
    func_L01_003083E8((s32)self, (f32 *)D_L01_0026FB30, 4);
    id = 0;
    func_003CA4A0(self, 1, &id, m);
    m[3].w = 1.0f;
    m[3].x = 0.0f;
    m[3].y = 0.0f;
    m[3].z = 0.0f;
    D_L01_002A7EA0[4] = func_0038D0B0(D_L01_001DC60C) * 0.015f + 0.4f;
    D_L01_002A7EA0[6] = func_0038D098(D_L01_001DC60C) * 0.0149f;
    D_L01_002A7EA0[5] = -func_0038D098(D_L01_001DC610) * 0.0151f;
    D_L01_001DC60C = func_0038DAB8(D_L01_001DC60C, 0.50265485f);
    D_L01_001DC610 = func_0038DAB8(D_L01_001DC610, 0.4956735f);
    for (i = 0; i < 5; i++) {
        func_0038D028((f32 *)&pts[i], &D_L01_002A7EA0[i * 4], (f32 *)m);
    }
    func_L01_00308DE0(self, 0, (f32 *)&v[0], (f32 *)&pts[0]);
    func_L01_00308848((s32)self, (s32)&v[0], 0x7F7F2020, 0x40, 0.11f);
    func_L01_00308848((s32)self, (s32)&v[0], 0x7FFF4040, 0x78, 0.05f);
    func_L01_00308DE0(self, 0, (f32 *)&v[1], (f32 *)&pts[1]);
    if (D_L01_001E1710.w == -1.0f) {
        D_L01_001E1710 = v[1];
        D_L01_001E1710.w = 0.0f;
    } else {
        junk = 0;
        func_L01_00448340(&D_L01_001E1710, &v[1], &junk, 0.3f, 0.24000001f, 0.6f);
    }
    func_L01_00308848((s32)self, (s32)&D_L01_001E1710, 0x7F00397F, 0x40, *(f32 *)(p + 0xC) * 2.25f * 0.082499996f);
    func_L01_00308848((s32)self, (s32)&D_L01_001E1710, 0x7F0072FF, 0x78, *(f32 *)(p + 0xC) * 2.25f * 0.0375f);
    func_L01_00308DE0(self, 1, (f32 *)&v[2], (f32 *)&pts[2]);
    func_L01_00308848((s32)self, (s32)&v[2], 0x7F7F2020, 0x40, 0.055f);
    func_L01_00308848((s32)self, (s32)&v[2], 0x7FFF4040, 0x78, 0.025f);
    func_L01_00308DE0(self, 2, (f32 *)&v[3], (f32 *)&pts[3]);
    func_L01_00308848((s32)self, (s32)&v[3], 0x7F7F2020, 0x40, 0.055f);
    func_L01_00308848((s32)self, (s32)&v[3], 0x7FFF4040, 0x78, 0.025f);
    func_L01_00308DE0(self, 3, (f32 *)&v[4], (f32 *)&pts[4]);
    func_L01_00308848((s32)self, (s32)&v[4], 0x7F7F2020, 0x40, 0.055f);
    func_L01_00308848((s32)self, (s32)&v[4], 0x7FFF4040, 0x78, 0.025f);
    func_L01_00308508((s32)self, &v[0], &D_L01_001E1710, D_L01_0026FB30);
    func_L01_003086D0(self, &D_L01_001E1710, &rows[0], *(f32 *)(p + 0xC) * 0.35f);

    vec_sub_ba(&rows[1], &D_L01_001E1710, &v[2]);
    func_0038CF68_00307858((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    func_0038CE90(&rows[1], &rows[1], &rows[0]);
    func_0038CF68_00307858((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    func_0038CE90(&rows[1], &rows[1], &rows[0]);
    func_0038CF68_00307858((f32 *)&rows[1], (f32 *)&rows[1], *(f32 *)(p + 0xC) * 0.45f);
    vec_add_ab(&rows[2], &rows[1], &D_L01_001E1710);
    func_L01_00308508((s32)self, &v[2], &rows[2], D_L01_0026FB30 + 0x80);
    func_L01_00308848((s32)self, (s32)&rows[2], 0x7F7F2020, 0x40, 0.055f);
    func_L01_00308848((s32)self, (s32)&rows[2], 0x7FFF4040, 0x78, 0.025f);
    if (func_0013D3E0() % 11 == 0 && *(f32 *)(p + 0xC) > D_L01_001DC5F4) {
        func_L01_00308E88(&rows[2], 1, 0.0f);
    }

    vec_sub_ba(&rows[1], &D_L01_001E1710, &v[3]);
    func_0038CF68_00307858((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    func_0038CE90(&rows[1], &rows[1], &rows[0]);
    func_0038CF68_00307858((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    func_0038CE90(&rows[1], &rows[1], &rows[0]);
    func_0038CF68_00307858((f32 *)&rows[1], (f32 *)&rows[1], *(f32 *)(p + 0xC) * 0.45f);
    vec_add_ab(&rows[2], &rows[1], &D_L01_001E1710);
    func_L01_00308508((s32)self, &v[3], &rows[2], D_L01_0026FB30 + 0x100);
    func_L01_00308848((s32)self, (s32)&rows[2], 0x7F7F2020, 0x40, 0.055f);
    func_L01_00308848((s32)self, (s32)&rows[2], 0x7FFF4040, 0x78, 0.025f);
    if (func_0013D3E0() % 11 == 0 && *(f32 *)(p + 0xC) > D_L01_001DC5F4) {
        func_L01_00308E88(&rows[2], 1, 0.0f);
    }

    vec_sub_ba(&rows[1], &D_L01_001E1710, &v[4]);
    func_0038CF68_00307858((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    func_0038CE90(&rows[1], &rows[1], &rows[0]);
    func_0038CF68_00307858((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    func_0038CE90(&rows[1], &rows[1], &rows[0]);
    func_0038CF68_00307858((f32 *)&rows[1], (f32 *)&rows[1], *(f32 *)(p + 0xC) * 0.45f);
    vec_add_ab(&rows[2], &rows[1], &D_L01_001E1710);
    func_L01_00308508((s32)self, &v[4], &rows[2], D_L01_0026FB30 + 0x180);
    func_L01_00308848((s32)self, (s32)&rows[2], 0x7F7F2020, 0x40, 0.055f);
    func_L01_00308848((s32)self, (s32)&rows[2], 0x7FFF4040, 0x78, 0.025f);
    if (func_0013D3E0() % 11 == 0 && *(f32 *)(p + 0xC) > D_L01_001DC5F4) {
        func_L01_00308E88(&rows[2], 1, 0.0f);
    }

    func_003C2F58(self, 1, &rows[3]);
    func_L01_00308508((s32)self, &rows[3], &v[2], D_L01_0026FB30 + 0x180);
    func_L01_00308848((s32)self, (s32)&rows[3], 0x7F7F2020, 0x40, 0.055f);
    func_L01_00308848((s32)self, (s32)&rows[3], 0x7FFF4040, 0x78, 0.025f);
    func_003C2F58(self, 2, &rows[3]);
    func_L01_00308508((s32)self, &rows[3], &v[3], D_L01_0026FB30 + 0x100);
    func_L01_00308848((s32)self, (s32)&rows[3], 0x7F7F2020, 0x40, 0.055f);
    func_L01_00308848((s32)self, (s32)&rows[3], 0x7FFF4040, 0x78, 0.025f);
    func_003C2F58(self, 3, &rows[3]);
    func_L01_00308508((s32)self, &rows[3], &v[4], D_L01_0026FB30 + 0x80);
    func_L01_00308848((s32)self, (s32)&rows[3], 0x7F7F2020, 0x40, 0.055f);
    func_L01_00308848((s32)self, (s32)&rows[3], 0x7FFF4040, 0x78, 0.025f);
    if (func_0013D3E0() % 11 == 0) {
        r = func_0013D3E0();
        func_L01_00308E88(&v[1 + r % 4], 1, 0.001f);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00307858 */

/* localdecomp:start func_L01_00308238 */
extern void func_0038CE20(f32 *, f32 *, f32);

void func_L01_00308238(void *out, void *a, void *b, f32 t) {
    vu0_v4 d;

    if (t == 0.0f) {
        *(vu0_q *)out = *(vu0_q *)a;
    } else if (t == 1.0f) {
        *(vu0_q *)out = *(vu0_q *)b;
    } else {
        vec_sub_ba(&d, b, a);
        func_0038CE20((f32 *)&d, (f32 *)&d, t);
        vec_add_ab(out, a, &d);
    }
}
/* localdecomp:end func_L01_00308238 */

/* localdecomp:start func_L01_003082D0 */
#include "vu0.h"
void func_L01_003082D0(f32 *out, f32 *start, f32 *end, f32 *control0, f32 *control1, f32 t) {
    f32 t2, t3;
    f32 a, b, c;
    if (t == 0.0f) {
        *(vu0_q *)out = *(vu0_q *)start;
        return;
    }
    if (t == 1.0f) {
        *(vu0_q *)out = *(vu0_q *)end;
        return;
    }
    t2 = t * t;
    t3 = t2 * t;
    a = (control1[0] - end[0]) - (control0[0] - start[0]);
    b = (control0[0] - start[0]) - a;
    c = end[0] - control0[0];
    out[0] = a * t3 + b * t2 + c * t + start[0];
    a = (control1[1] - end[1]) - (control0[1] - start[1]);
    b = (control0[1] - start[1]) - a;
    c = end[1] - control0[1];
    out[1] = a * t3 + b * t2 + c * t + start[1];
    a = (control1[2] - end[2]) - (control0[2] - start[2]);
    b = (control0[2] - start[2]) - a;
    c = end[2] - control0[2];
    out[2] = a * t3 + b * t2 + c * t + start[2];
    out[3] = 0.0f;
}
/* localdecomp:end func_L01_003082D0 */

/* localdecomp:start func_L01_003083E8 */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

void func_L01_003083E8(s32 a0, f32 *e, s32 n)
{
    s32 i;
    f32 *p;

    for (i = 0; i < n; i++) {
        p = &e[i * 32];
        p[0] = func_0038DAB8(p[0], p[3]);
        p[1] = func_0038DAB8(p[1], p[4]);
        p[2] = func_0038DAB8(p[2], p[5]);
        p[9] = func_0038DAB8(p[9], p[12]);
        p[10] = func_0038DAB8(p[10], p[13]);
        p[11] = func_0038DAB8(p[11], p[14]);
        p[20] = func_0038D098(p[0]) * p[6];
        p[21] = func_0038D0B0(p[1]) * p[7];
        p[22] = -func_0038D0B0(p[2]) * p[8];
        p[24] = func_0038D098(p[9]) * p[15];
        p[25] = func_0038D0B0(p[10]) * p[16];
        p[26] = -func_0038D0B0(p[11]) * p[17];
    }
}
/* localdecomp:end func_L01_003083E8 */

/* localdecomp:start func_L01_00308508 */
#include "vu0.h"
/* An arc of 10 points along the Bezier curve from start to end (controls+0x50 and controls+0x60,
   each relative to its end), each jittered by up to 0.04 u, drawn as an 11-point strip at alpha 0x80. */
void func_L01_00308508(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls) {
    extern void func_L01_00308238(void *, void *, void *, f32);
    extern void func_L01_003082D0(f32 *, f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_L01_003088D8(s32, s32, void *, s32);
    vu0_v4 points[11];
    vu0_v4 control0, control1, jitter;
    s32 i;
    f32 t;
    for (i = 0; i < 10; i++) {
        t = (f32)i / 9.0f;
        func_L01_00308238(&points[i], start, end, t);
        *(vu0_q *)&control0 = *(vu0_q *)(controls + 0x50);
        *(vu0_q *)&control1 = *(vu0_q *)(controls + 0x60);
        vec_add_ba(&control0, &control0, start);
        vec_add_ba(&control1, &control1, end);
        func_L01_003082D0((f32 *)&points[i], (f32 *)start, (f32 *)end, (f32 *)&control0, (f32 *)&control1, t);
        jitter.w = 0.0f;
        jitter.x = func_003824E0(-1.0f, 1.0f);
        jitter.y = func_003824E0(-1.0f, 1.0f);
        jitter.z = func_003824E0(-1.0f, 1.0f);
        func_0038CF68((f32 *)&jitter, (f32 *)&jitter, 0.04f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    func_L01_003088D8(owner, 0x80, points, 11);
}
/* localdecomp:end func_L01_00308508 */

LINKER_REMNANT("asm/levels", func_L01_003086C8);

/* localdecomp:start func_L01_003086D0 */
void func_L01_003086D0(u8 *object, vu0_v4 *origin, vu0_v4 *out, f32 radius) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68_003086D0(f32 *, f32 *, f32);
    /* Retail reserves 0xD0 bytes for this point workspace. */
    vu0_v4 scratch[13];
    vu0_v4 a, b;
    vu0_v4 *p = (vu0_v4 *)&scratch;
    s32 i;
    f32 angle = 0.0f;
    for (i = 1; i >= 0; i--, p++) {
        angle = func_0038DAB8(angle, 0.5711987018585205f);
        p->w = 0.0f;
        p->y = 0.0f;
        p->x = func_0038D098(angle) * radius;
        p->z = -func_0038D0B0(angle) * radius;
        func_0038D000(p, p, object + 0xC0);
        vec_add_ab(p, p, origin);
    }
    vec_sub_ba(&a, &((vu0_v4 *)&scratch)[0], origin);
    vec_sub_ba(&b, &((vu0_v4 *)&scratch)[1], origin);
    func_0038CE90(out, &a, &b);
    func_0038CF68_003086D0((f32 *)out, (f32 *)out, 1.0f);
}
/* localdecomp:end func_L01_003086D0 */

/* localdecomp:start func_L01_00308808 */
void func_L01_00308808(vu0_v4 *base, s32 i) {
    vu0_v4 tmp;
    vec_sub_ab(&tmp, &base[i - 2], &base[i - 3]);
    vec_add_ab(&base[i - 1], &base[i - 2], &tmp);
}
/* localdecomp:end func_L01_00308808 */

/* localdecomp:start func_L01_00308848 */
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_003D9508(s32, s32, s32, s32, f32, f32, f32);

void func_L01_00308848(s32 unused, s32 target, u32 color, s32 n, f32 scale) {
    f32 size;
    color |= func_00382498(n >> 1, n) << 24;
    size = func_003824E0(scale * 0.75f, scale);
    size = size + size;
    func_003D9508(target, 44, color, 1, size, 0.08f, func_00382538());
}
/* localdecomp:end func_L01_00308848 */

/* localdecomp:start func_L01_003088D8 */
extern vu0_v4 D_L01_001E29C0;
void func_L01_003088D8(s32 unused, s32 colour, f32 (*pts)[4], s32 count) {
    extern unsigned long func_00389598_003088D8(s32);
    extern void func_L01_00308808_003088D8(f32 (*)[4], s32);
    extern void func_L01_00308D50_003088D8(f32 *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    extern void func_0038D028(f32 *, f32 *, f32 *);
    extern void func_003D2DA0();
    f32 a[36] __attribute__((aligned(16)));
    f32 b[36] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 eye[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 inner[4] __attribute__((aligned(16)));
    f32 outer[4] __attribute__((aligned(16)));
    s32 i;
    s32 edgeColour = 0x7FFF0000;
    unsigned long texture;
    f32 u, v;
    f32 k;
    texture = func_00389598_003088D8(43);
    *(unsigned long *)(a + 28) = 0;
    *(unsigned long *)(a + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(a + 34) = ((unsigned long)(u32)colour << 32) | 104;
    *(s32 *)(a + 17) = 0x7F7F7F7F;
    *(s32 *)(a + 16) = 0x7F7F7F7F;
    *(unsigned long *)(a + 30) = texture;
    texture = func_00389598_003088D8(14);
    *(unsigned long *)(b + 28) = 0;
    *(unsigned long *)(b + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(b + 34) = ((unsigned long)(u32)(colour / 3) << 32) | 104;
    *(unsigned long *)(b + 30) = texture;
    *(vu0_q *)inner = 0;
    *(vu0_q *)outer = 0;
    inner[2] = 0.0125f;
    outer[2] = 0.053125f;
    *(s32 *)(a + 17) = edgeColour;
    *(s32 *)(b + 16) = edgeColour;
    inner[3] = 1.0f; outer[3] = 1.0f;
    func_L01_00308808_003088D8(pts, count);
    func_L01_00308D50_003088D8(a);
    func_L01_00308D50_003088D8(b);
    a[20]=0.0f; a[21]=0.0f; a[22]=0.0f; a[23]=1.0f;
    a[24]=1.0f; a[25]=0.0f; a[26]=1.0f; a[27]=1.0f;
    b[20]=0.0f; b[21]=0.0f; b[22]=0.0f; b[23]=1.0f;
    b[24]=0.33f; b[25]=0.0f; b[26]=0.33f; b[27]=1.0f;
    vec_sub_ba(axis, pts[1], pts[0]);
    func_0038CF68(axis, axis, 1.0f);
    vec_sub_ab(eye, (f32 *)&D_L01_001E29C0, pts[0]);
    func_0038CE90(side, eye, axis);
    func_0038CF68(side, side, 1.0f);
    func_0038CE90(eye, axis, side);
    *(vu0_q *)pos = *(vu0_q *)pts[0];
    *(vu0_q *)a = *(vu0_q *)inner;
    func_0038CE20(a + 4, a, -1.0f);
    func_0038D028(a, a, axis);
    func_0038D028(a + 4, a + 4, axis);
    *(vu0_q *)b = *(vu0_q *)outer;
    func_0038CE20(b + 4, b, -1.0f);
    func_0038D028(b, b, axis);
    func_0038D028(b + 4, b + 4, axis);
    for (i = 1; i < count - 1; i++) {
        *(vu0_q *)(a + 8) = *(vu0_q *)inner;
        func_0038CE20(a + 12, a + 8, -1.0f);
        *(vu0_q *)(b + 8) = *(vu0_q *)outer;
        func_0038CE20(b + 12, b + 8, -1.0f);
        vec_sub_ab(axis, pts[i + 1], pts[i]);
        func_0038CF68(axis, axis, 1.0f);
        vec_sub_ab(eye, (f32 *)&D_L01_001E29C0, pts[i]);
        func_0038CE90(side, eye, axis);
        func_0038CF68(side, side, 1.0f);
        func_0038CE90(eye, axis, side);
        *(vu0_q *)pos = *(vu0_q *)pts[i];
        func_0038D028(a + 8, a + 8, axis);
        func_0038D028(a + 12, a + 12, axis);
        func_0038D028(b + 8, b + 8, axis);
        k = 0.33f;
        func_0038D028(b + 12, b + 12, axis);
        *(s32 *)(a + 19) = 0x7F7F7F7F;
        *(s32 *)(a + 18) = 0x7F7F7F7F;
        *(s32 *)(b + 19) = edgeColour;
        *(s32 *)(b + 18) = edgeColour;
        func_003D2DA0(a, 0, 0);
        func_003D2DA0(b, 0, 0);
        u = i * k;
        v = u + k;
        if (u >= 1.0f) { u -= 1.0f; v -= 1.0f; }
        b[20] = u; b[24] = v; b[22] = u; b[26] = v;
        *(vu0_q *)a = *(vu0_q *)(a + 8);
        *(vu0_q *)(a + 4) = *(vu0_q *)(a + 12);
        *(vu0_q *)b = *(vu0_q *)(b + 8);
        *(vu0_q *)(b + 4) = *(vu0_q *)(b + 12);
    }
}
/* localdecomp:end func_L01_003088D8 */

/* localdecomp:start func_L01_00308D50 */
typedef struct {
    f32 v[4][4];
    u8 pad40[0x10];
    f32 w[4][2];
    unsigned long d70;
    u8 pad78[8];
    unsigned long d80;
} Obj317488;

void func_L01_00308D50(Obj317488 *o) {
    o->d80 = 0xFF9000000260;
    o->d70 = 0;
    o->w[0][0] = 0;
    o->w[1][0] = 0;
    o->w[2][0] = 1.0f;
    o->w[3][0] = 1.0f;
    o->w[0][1] = 0;
    o->w[1][1] = 1.0f;
    o->w[2][1] = 0;
    o->w[3][1] = 1.0f;
    o->v[0][2] = -2.0f;
    o->v[1][2] = 2.0f;
    o->v[2][2] = -2.0f;
    o->v[3][2] = 2.0f;
    o->v[0][1] = -2.0f;
    o->v[1][1] = -2.0f;
    o->v[2][1] = 2.0f;
    o->v[3][1] = 2.0f;
    o->v[0][0] = 0;
    o->v[1][0] = 0;
    o->v[2][0] = 0;
    o->v[3][0] = 0;
    o->v[0][3] = 1.0f;
    o->v[1][3] = 1.0f;
    o->v[2][3] = 1.0f;
    o->v[3][3] = 1.0f;
}
/* localdecomp:end func_L01_00308D50 */

/* localdecomp:start func_L01_00308DE0 */
extern void func_003CA4A0(void *, s32, void *, void *);
extern void func_0038CE20(f32 *, f32 *, f32);
extern void func_0038D000(void *, void *, void *);

void func_L01_00308DE0(u8 *obj, s32 idx, f32 *out, f32 *off) {
    f32 m[4][4];
    s32 id = idx;
    f32 s = *(f32 *)(obj + 0x2C) * 0.0009765625f;

    func_003CA4A0(obj, 1, &id, m);
    func_0038CE20(out, m[3], s);
    vec_add_ba(out, out, off);
    func_0038D000(out, out, obj + 0xC0);
    vec_add_ba(out, out, obj + 0x10);
}
/* localdecomp:end func_L01_00308DE0 */

/* localdecomp:start func_L01_00308E88 */
#include "vu0.h"
extern vu0_v4 D_L01_001E29C0;
extern vu0_v4 D_001A4C90;
extern s32 D_L01_001D673C;
extern f32 D_L01_001DC614,D_L01_001DC618,D_L01_001DC61C,D_L01_001DC620,D_L01_001DC624,D_L01_001DC628;
__asm__(".extern D_L01_001DC614, 4");
__asm__(".extern D_L01_001DC618, 4");
__asm__(".extern D_L01_001DC61C, 4");
__asm__(".extern D_L01_001DC620, 4");
__asm__(".extern D_L01_001DC624, 4");
__asm__(".extern D_L01_001DC628, 4");
void func_L01_00308E88(vu0_v4 *position, s32 count, f32 scale) {
    extern void func_0038CF68(f32 *,f32 *,f32);
    extern f32 func_0038CE68(void *,void *);
    extern void func_0038CE20(f32 *,f32 *,f32);
    extern f32 func_003824E0(f32,f32);
    extern s32 func_00382468(s32);
    extern void func_0038D890(void *,void *,void *,f32);
    extern u8 *func_L01_0046B458(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    vu0_v4 velocity, direction, axis, temp;
    f32 size, angle, brightness;
    s32 sign;
    s32 i;
    u8 *particle;
    vec_sub_ab(&direction,&D_L01_001E29C0,position);
    if (!D_L01_001D673C) {
        direction.z=0;
        axis.x=0;
        axis.y=0;
        axis.z=1;
        axis.w=1;
    } else {
        vec_sub_ab(&temp,position,&D_001A4C90);
        func_0038CF68((f32 *)&axis,(f32 *)&temp,1.0f);
        func_0038CE20((f32 *)&temp,(f32 *)&axis,func_0038CE68(&axis,&direction));
        vec_sub_ab(&direction,&direction,&temp);
    }
    for (i=0;i<count;i++) {
        size=func_003824E0(D_L01_001DC624,D_L01_001DC628);
        sign=func_00382468(2);
        if (!sign) sign--;
        angle=func_003824E0(-1.0471976f,1.0471976f);
        func_0038D890(&velocity,&direction,&axis,angle);
        func_0038CF68((f32 *)&velocity,(f32 *)&velocity,func_003824E0(D_L01_001DC614,D_L01_001DC618)*0.020000001415610313f);
        velocity.z=func_003824E0(D_L01_001DC61C,D_L01_001DC620)*0.020000001415610313f;
        qzero(&velocity);
        brightness=scale*1.44f;
        particle=func_L01_0046B458(position,50,size*0.1f,size,0x7F7F2020,0,sign,&velocity,brightness,1);
        if(particle) particle[9]=116;
        particle=func_L01_0046B458(position,50,size*0.07f,size*0.7f,0x7FFF4040,1,-sign,&velocity,brightness,1);
        if(particle) particle[9]=116;
    }
}
/* localdecomp:end func_L01_00308E88 */

/* localdecomp:start func_L01_003090E0 */
typedef int q128_003090E0 __attribute__((mode(TI)));
typedef struct {
    union {
        q128_003090E0 q;
        f32 f[4];
    } v;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
} Query_003090E0;

extern void func_0038CFB8(void *, void *, f32);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern u8 *D_001A71A0[];

void func_L01_003090E0(u8 *obj, u8 *src, void *target) {
    Query_003090E0 p;

    p.owner = obj;
    p.flags = 0x10000;
    p.f1C = *(f32 *)(src + 0x2C);
    p.w20 = 1;
    p.v.q = *(q128_003090E0 *)src;
    func_0038CFB8(&p, &p, 1.0f);
    p.v.f[2] = 1.0f;
    p.v.f[3] = 5627.9248046875f;
    p.b18 = 3;
    p.b19 = 2;
    p.h1A = *(u16 *)(obj + 0xAA);
    func_003D4D00(target, 1, D_001A71A0[0], &p, *(f32 *)(src + 0x30));
}
/* localdecomp:end func_L01_003090E0 */

/* localdecomp:start func_L01_003091A8 */
#include "vu0.h"
extern u8 D_001A4BE0[];
extern vu0_q D_L01_001EAA20[];
typedef struct { u8 pad[0x25C0]; void *moby; } Hero_003091A8;
/* A shot's tick: move by its velocity (state+0x00); on a hit (a ray against the hero's moby, or
   func_L01_003FB640's test) throw blast pieces and damage, outside the 2..1021 box just die, and
   when its life (state+0x14) runs out without the stay flag (state+0x34) throw pieces and die. */
void func_L01_003091A8(u8 *obj) {
    extern void func_00382760(vu0_v4 *, f32, f32, f32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern s32 func_L01_003FB640(void *, s32, void *, f32);
    extern void func_L01_0040E790(void *, void *, void *);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_L01_0044AF78(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
    extern void func_L01_003090E0(u8 *, u8 *, void *);
    extern s32 func_0038CB00(void *);
    extern void func_003C2880(void *);
    extern void func_L01_004471A8(void *, f32);
    struct { vu0_q old, direction, hit; } stack;
    Hero_003091A8 *hero;
    vu0_q *old;
    vu0_q *dir;
    u8 *state;
    u8 *pos;
    state = *(u8 **)(obj + 0x68);
    pos = obj + 0x10;
    old = &stack.old;
    *old = *(vu0_q *)(obj + 0x10);
    stack.direction = 0;
    ((f32 *)&stack.direction)[2] = 0.1600000113248825f; /* 0x3E23D70B, one ulp above 0.16f */
    func_00382760((vu0_v4 *)state, *(f32 *)(state + 0x18), *(f32 *)(obj + 0xF8), -*(f32 *)(obj + 0xF4));
    vec_add_ab(obj + 0x10, obj + 0x10, state);
    hero = (Hero_003091A8 *)D_001A4BE0;
    if (func_003D3CB0(old, pos, 0, hero->moby, 0) ||
        func_L01_003FB640(pos, 1, hero->moby, 0.3f)) {
        dir = &stack.direction;
        stack.hit = D_L01_001EAA20[0];
        func_L01_0040E790(dir, state, D_L01_001EAA20 + 2);
        func_0038CF68((f32 *)dir, (f32 *)dir, 0.04000000283122063f); /* 0x3D23D70B */
        func_L01_0044AF78(obj, dir, &stack.hit, 0.0f, 0.0f, 0, 0, 4, 0.0f, 0.0f, -1, 9.0f, 0.4f, 0.0f, 0, 0, -1, 0, 0x1010001);
        func_L01_003090E0(obj, state, &stack.hit);
        func_003C2880(obj);
        return;
    }
    if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f ||
        *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f ||
        *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) {
        func_003C2880(obj);
        return;
    }
    if (*(s32 *)(state + 0x34) == 0 &&
        (func_0038CB00(state + 0x26) || *(f32 *)(state + 0x14) < 0.0f)) {
        func_L01_0044AF78(obj, &stack.direction, 0, 0.0f, 0.0f, 0, 0, 4, 0.0f, 0.0f, -1, 9.0f, 0.4f, 0.0f, 0, 0, -1, 0, 0x1010001);
        func_003C2880(obj);
        return;
    }
    *(f32 *)(state + 0x14) -= *(f32 *)(state + 0x18);
    func_L01_004471A8(obj, 0.2f);
}
/* localdecomp:end func_L01_003091A8 */

/* localdecomp:start func_L01_003094A0 */
typedef int s128_003094A0 __attribute__((mode(TI)));
typedef union {
    s128_003094A0 q;
    f32 f[4];
} Dir_003094A0;
/* struct CameraVolumeSlot (structs/camera.h) */
typedef struct {
    f32 distance;
    f32 height;
    f32 look_height;
    f32 tilt;
    f32 fov;
    f32 drag;
    u8 look_blend;
    u8 look_blend2;
    s16 stick_lock;
    u8 priority;
    u8 in_use;
    u8 steer;
    u8 steer_idle;
    Dir_003094A0 direction;
    s16 rest_timer;
    s16 rest_frames;
} VolumeSlot_003094A0;
/* struct CameraVolumePvars (structs/camera.h) */
typedef struct {
    s32 cuboid;
    f32 distance;
    f32 height;
    f32 look_height;
    f32 tilt;
    f32 fov;
    f32 drag;
    s16 stiff_look;
    s16 stick_lock;
    u8 priority;
    u8 in_use;
    u8 steer;
    u8 steer_idle;
    s16 rest_timer;
    s16 rest_frames;
    s32 inside;
    VolumeSlot_003094A0 *slot;
    Dir_003094A0 direction;
    s32 group;
} VolumePvars_003094A0;

/* camera_volume_fill: copies a camera volume moby's pvars that are set (-1 or 0 meaning
   unset) into the follow camera's override slot it holds. */
void func_L01_003094A0(u8 *volume)
{
    VolumePvars_003094A0 *pv = *(VolumePvars_003094A0 **)(volume + 0x68);
    f32 unset = -1.0f;

    if (pv->distance != unset) {
        pv->slot->distance = pv->distance;
    }
    if (pv->height != unset) {
        pv->slot->height = pv->height;
    }
    if (pv->look_height != unset) {
        pv->slot->look_height = pv->look_height;
    }
    if (pv->tilt != unset) {
        pv->slot->tilt = pv->tilt;
    }
    if (pv->fov != unset) {
        pv->slot->fov = pv->fov;
    }
    if (pv->drag != unset) {
        pv->slot->drag = pv->drag;
    }
    if (pv->stiff_look != -1) {
        pv->slot->look_blend = pv->stiff_look;
    }
    if (pv->stick_lock != -1) {
        pv->slot->stick_lock = pv->stick_lock;
    }
    if (pv->priority != 0) {
        pv->slot->priority = pv->priority;
    }
    if (pv->in_use != 0) {
        pv->slot->in_use = pv->in_use;
    }
    if (pv->steer != 0) {
        pv->slot->steer = pv->steer;
    }
    if (pv->steer_idle != 0) {
        pv->slot->steer_idle = pv->steer_idle;
    }
    if (pv->rest_timer != -1) {
        pv->slot->rest_timer = pv->rest_timer;
    }
    if (pv->rest_frames != -1) {
        pv->slot->rest_frames = pv->rest_frames;
    }
    if (pv->direction.f[0] != unset) {
        pv->slot->direction.q = pv->direction.q;
    }
}
/* localdecomp:end func_L01_003094A0 */

/* localdecomp:start func_L01_00309628 */
extern u8 D_001A4C60[];
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_L01_003F2A50(s32, s32);
extern void func_L01_003F2AF8(s32, s32);
extern void func_L01_003094A0(u8 *);

void func_L01_00309628(u8 *a0) {
    s32 *p = *(s32 **)(a0 + 104);
    if (func_00382380(D_001A4C60, p[0], 0) != 0 && p[10] == 0) {
        if (func_L01_00445AD0(p[16], -1, 0) != 0) {
            p[11] = func_L01_003F2A50(0, 5);
            p[10] = 1;
            func_L01_003094A0(a0);
            return;
        }
    }
    if (p[10] != 0) {
        if (func_00382380(D_001A4C60, p[0], 0) == 0 || func_L01_00445AD0(p[16], -1, 0) == 0) {
            func_L01_003F2AF8(0, p[11]);
            p[10] = 0;
        }
    }
}
/* localdecomp:end func_L01_00309628 */

/* localdecomp:start func_L01_00309708 */
typedef struct { s32 a,b,c; } Filter_00309708;
typedef struct { u8 pad0[0x6C]; f32 f6C; u8 pad70[0xF0-0x70]; } Weapon_00309708;
extern Filter_00309708 D_L01_001DC638;
extern Weapon_00309708 D_L01_002C5600_00309708[];
extern s32 D_L01_001DC630;
__asm__(".extern D_L01_001DC630, 4");
void func_L01_00309708(u8 *obj) {
    extern u8 *func_L01_00309D28(u8 *);
    extern void func_0038CF68_00309708(void *, void *, f32);
    extern void func_L01_00446760(void *, void *, s32, f32, void *);
    extern void func_L01_00446978(void *, void *);
    extern void func_L01_0031B090(void *, s32, s32);
    extern u8 *func_L01_004501E8(void *, void *, f32, f32, f32, f32, void *, void *, s32, void *, f32, s32, void *, s32, s32, s32);
    extern s32 func_L01_004C8258(u8 *,u8 *);
    extern void func_L01_004C81F0(u8 *,u8 *,s32);
    extern void func_L01_0030A3E8(u8 *,u8 *,s32);
    extern s32 func_0038CAD0(void *);
    extern f32 func_003824E0(f32,f32);
    extern u8 *func_L01_0046B458(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    extern void func_L01_004C7D98(void *,void *);
    extern void func_L01_0030BF20(f32 *,f32 *,s32,u32);
    extern void func_L01_004C8668(s32);
    extern void func_L01_004C8598(u8 *);
    extern void func_L01_00424D88(s32);
    extern void func_003C2880(void *);
    extern void func_L01_0030A670(u8 *);
    extern void func_L01_0030B670(u8 *);
    extern void func_L01_0030A198(u8 *);
    extern void func_L01_00404A10(void *, void *);
    Filter_00309708 filter=D_L01_001DC638;
    u8 *targets[15];
    vu0_v4 direction;
    Query_003090E0 query;
    s32 hit_count;
    u8 *state=*(u8 **)(obj+0x68);
    u8 *target;
    s32 i;
    u8 **hit;
    switch(obj[0x20]) {
    case 0: case 1:
        *(f32 *)(state+0x4C)+=(0.6f-*(f32 *)(state+0x4C))*0.125f;
        target=func_L01_00309D28(obj);
        if(target) {
            *(vu0_q *)&direction=*(vu0_q *)state;
            func_0038CF68_00309708(&direction,&direction,0.04000000283f);
            func_L01_00446760(&query,obj,0x410000,((Weapon_00309708 *)((s32)D_L01_002C5600_00309708+D_001425D0*0xF0))->f6C,&direction);
            query.b18=1;query.b19=3;
            query.h1A=*(u16 *)(obj+0xAA);
            func_L01_00446978(target,&query);
            func_L01_0031B090(target,0xA0,*(s32 *)(obj+0xB8));
        }
        hit=targets;
        func_L01_004501E8(obj+0x10,obj+0xC0,6.283185482f,6.283185482f,15.0f,0.0f,&hit_count,hit,15,0,0.0f,0,&filter,1,-1,0);
        for(i=0;i<hit_count;i++,hit++) {
            if(*(s32 *)(state+0x54)<15 && func_L01_004C8258(obj,*hit)) {
                func_L01_004C81F0(obj,*hit,120);
                func_L01_0030A3E8(obj,*hit,10);
                func_003A52A0(0,0,obj);
            }
        }
        if(func_0038CAD0(state+0x34)) { obj[0x20]=2; *(s32 *)(state+0x34)=33; }
        break;
    case 2:
        func_L01_00309D28(obj);
        *(f32 *)(state+0x4C)=((f32)*(s32 *)(state+0x34)/40.0f)*0.59000003338f+0.01f;
        *(f32 *)(obj+0x10)+=func_003824E0(-0.1f,0.1f);
        *(f32 *)(obj+0x14)+=func_003824E0(-0.1f,0.1f);
        *(f32 *)(obj+0x18)+=func_003824E0(-0.1f,0.1f);
        qzero(&direction);
        func_L01_0046B458(obj+0x10,50,0.15f,1.5f,0x4FFF0000,0,2,&direction,0.002f,1);
        func_L01_0046B458(obj+0x10,50,0.125f,1.25f,0x7FFFFFFF,0,2,&direction,0.002f,1);
        if(func_0038CAD0(state+0x34)) obj[0x20]=3;
        break;
    case 3:
        if(*(s32 *)(state+0x54)==0 && *(s32 *)(state+0x58)==0) {
            func_L01_004C7D98(obj+0x10,&query);
            func_L01_0030BF20((f32 *)(obj+0x10),(f32 *)&query,6,0x72FF);
            func_L01_0030BF20((f32 *)(obj+0x10),(f32 *)&query,6,0xFF0000);
            func_L01_004C8668(*(s32 *)(state+0x50));
            func_L01_004C8598(obj);
            { s32 light=*(s32 *)(state+0x5C);
            D_L01_001DC630--;
            if(light!=-1) func_L01_00424D88(light); }
            func_003C2880(obj);
            return;
        }
        break;
    }
    func_L01_0030A670(obj);
    func_L01_0030B670(obj);
    func_L01_00404A10(func_L01_0030A198,obj);
}
/* localdecomp:end func_L01_00309708 */

/* localdecomp:start func_L01_00309B70 */
void func_L01_00309B70(u8 *a) {
    a[32] = 3;
}
/* localdecomp:end func_L01_00309B70 */

/* localdecomp:start func_L01_00309B80 */
typedef int s128_00309B80 __attribute__((mode(TI)));
typedef struct {
    s128_00309B80 velocity; /* u a frame */
    u8 pad10[0x10];
    s128_00309B80 start_velocity;
    u8 pad30[4];
    s32 fly_ticks;          /* 0x34 */
    u8 pad38[8];
    s32 level;              /* 0x40 */
    s32 gun_class;          /* 0x44 */
    u8 pad48[4];
    f32 x4C;
    s32 x50;
    s32 x54;
    s32 x58;
    s32 light;              /* 0x5C */
} StormVars_00309B80;

__asm__(".extern D_L01_001DC630, 4");
extern s32 D_L01_001DC630;
extern u8 D_001A4BE0[];
extern u8 *func_003C24B0(s32, s32);
extern f32 func_0038CEA8(void *);
extern void func_L01_004CAC78(f32 speed, f32 range, f32 max_angle, void *out, void *from);
extern s32 func_L01_004C85C8(u8 *ball, s32 a1, f32 x, f32 y, f32 z);
extern s32 func_L01_00424CB0(void *pos, f32 radius, f32 x, f32 r, f32 g, f32 b);
extern f32 func_00382538(void);
extern void func_0038D308(void *matrix, void *rotation);

/* storm_ball_spawn: throws the Plasma Storm's ball (class 0x9A9) from pos at velocity (1/3
   u a frame along the aim), for 100 frames (120 at 60 Hz); in the aiming camera modes the
   velocity is bent toward the aim point. A light and a random spin go with it. */
u8 *func_L01_00309B80(u8 *gun, s32 level, s128_00309B80 *pos, s128_00309B80 *velocity)
{
    u8 *ball = func_003C24B0(0x9A9, 0x80);
    StormVars_00309B80 *vars;
    f32 one;
    f32 zero;

    if (ball != 0) {
        ball[0x30] = 0xFF;
        *(u16 *)(ball + 0x32) = 0x1FF;
        *(u16 *)(ball + 0x34) |= 0x100;
        vars = *(StormVars_00309B80 **)(ball + 0x68);
        vars->gun_class = *(s16 *)(gun + 0xAA);
        vars->level = level;
        vars->fly_ticks = 100;
        vars->x4C = 0.01f;
        *(s128_00309B80 *)(ball + 0x10) = *pos;
        /* the hero's camera mode (hero + 0x16B0): not the follow camera */
        if (*(s32 *)(D_001A4BE0 + 0x16B0) != 0) {
            /* within 35 u, turned at most 80 degrees */
            func_L01_004CAC78(func_0038CEA8(velocity), 35.0f, 1.3962634f, velocity, ball + 0x10);
        }
        vars->velocity = *velocity;
        one = 1.0f;
        zero = 0.0f;
        vars->start_velocity = *velocity;
        vars->x50 = func_L01_004C85C8(ball, 0, one, one, one);
        vars->x54 = 0;
        vars->x58 = 0;
        ball[0x20] = 0;
        D_L01_001DC630++;
        /* a light in (0.25, 0.14, 1.0) */
        vars->light = func_L01_00424CB0(ball + 0x10, zero, zero, 0.25f, 0.14f, one);
        *(f32 *)(ball + 0xF0) = func_00382538();
        *(f32 *)(ball + 0xF4) = func_00382538();
        *(f32 *)(ball + 0xF8) = func_00382538();
        *(f32 *)(ball + 0xFC) = zero;
        func_0038D308(ball + 0xC0, ball + 0xF0);
    }
    return ball;
}
/* localdecomp:end func_L01_00309B80 */

/* localdecomp:start func_L01_00309D28 */
/* func_L01_00309D28: a storm ball's update: spins, moves, bounces off what it hits with sparks (returning
   the moby it hit, if any), keeps its light flickering and dies outside the level's bounds. */
extern s32 D_L01_001D673C;
extern u8 *D_L01_001EAA18[];
typedef struct { vu0_v4 other, position, normal; } C_00309D28;
extern C_00309D28 D_L01_001EAA20_00309D28[1];
typedef struct { f32 r, g, b; s32 flags; vu0_v4 position; } L_00309D28;
extern L_00309D28 D_L01_001F1B40[];
u8 *func_L01_00309D28(u8 *ball) {
    extern f32 func_0038DB00(f32, f32);
    extern void func_L01_004C8688(s32, void *, s32);
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_004CAC40(void *, void *);
    extern void func_L01_0044C280(void *, void *, void *, s32, f32);
    extern s32 func_L01_003FB640(void *, s32, void *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_0040E790(void *, void *, void *);
    extern f32 func_0038CE68(void *, void *);
    extern void func_L01_0030BF20(void *, void *, s32, u32);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_0030B400(u8 *, s32);
    vu0_v4 old, normal, component, tangent;
    StormVars_00309B80 *v = *(StormVars_00309B80 **)(ball + 0x68);
    u8 *hit = 0, *target;
    L_00309D28 *light;
    f32 jitter;
    *(f32 *)(ball + 0xF0) = func_0038DAB8(*(f32 *)(ball + 0xF0), 0.06283185631036758f);
    *(f32 *)(ball + 0xF4) = func_0038DB00(*(f32 *)(ball + 0xF4), 0.015707964077591896f);
    *(s32 *)(ball + 0xFC) = 0;
    func_0038D308(ball + 0xC0, ball + 0xF0);
    *(vu0_q *)&old = *(vu0_q *)(ball + 0x10);
    func_L01_004C8688(v->x50, v, 0);
    vec_add_ab(ball + 0x10, v, ball + 0x10);
    if (func_L01_004CB2D8()) func_L01_004CAB30(ball + 0x10, ball + 0x10);
    func_L01_004CAC40(v, v);
    if (D_L01_001D673C == 0 && func_0038CEA8(v) != 0.0f && func_0038CEA8(&v->start_velocity) != 0.0f) {
        func_L01_0044C280(v, v, &v->start_velocity, 0, 0.075f);
    }
    if (func_L01_003FB640(ball + 0x10, 0, ball, v->x4C)) {
        target = D_L01_001EAA18[0];
        if (target != 0 && target != D_001A71A0[0] && *(s16 *)(target + 0xAA) != 0x5CA) {
            if (*(u16 *)(target + 0x34) & 0x1000) hit = target;
        }
        *(vu0_q *)(ball + 0x10) = *(vu0_q *)&D_L01_001EAA20_00309D28[0].position;
        func_0038CE20((f32 *)&normal, (f32 *)&D_L01_001EAA20_00309D28[0].normal, 0.0009765625f);
        func_0038CF68((void *)&normal, (void *)&normal, 1.0f);
        func_L01_0040E790(v, v, &normal);
        { f32 dot = func_0038CE68(v, &normal);
          func_0038CE20((f32 *)&component, (f32 *)&normal, dot); }
        vec_sub_ba(&tangent, v, &component);
        func_0038CE20((f32 *)v, (f32 *)&component, 0.85f);
        vec_add_ab(v, &tangent, v);
        func_0038CE20((f32 *)&v->start_velocity, (f32 *)&v->start_velocity, 0.95f);
        func_L01_0030BF20(&D_L01_001EAA20_00309D28[0].other, &normal, 6, 0x72FF);
        func_L01_0030BF20(&D_L01_001EAA20_00309D28[0].other, &normal, 6, 0xFF0000);
        func_003A52A0(1, 0, ball);
    }
    if (v->light != -1) {
        light = D_L01_001F1B40 + v->light;
        *(vu0_q *)&light->position = *(vu0_q *)(ball + 0x10);
        light->position.w = 4.0f;
        light->r = 0.25f;
        light->g = 0.14f;
        light->b = 1.0f;
        light->flags = 0;
        jitter = func_003824E0(-0.1f, 0.1f);
        light->r += jitter;
        light->g += jitter;
        light->b += jitter;
    }
    if (*(f32 *)(ball + 0x10) < 2.0f || *(f32 *)(ball + 0x10) > 1021.0f ||
        *(f32 *)(ball + 0x14) < 2.0f || *(f32 *)(ball + 0x14) > 1021.0f ||
        *(f32 *)(ball + 0x18) < 2.0f || *(f32 *)(ball + 0x18) > 1021.0f) {
        ball[0x20] = 3;
        *(vu0_q *)(ball + 0x10) = *(vu0_q *)&old;
    }
    if (v->x58 < 8) func_L01_0030B400(ball, (func_00382498(8, 20) * 5 + 2) / 6);
    return hit;
}
/* localdecomp:end func_L01_00309D28 */

/* localdecomp:start func_L01_0030A130 */
extern s32 D_L01_001DC630;
__asm__(".extern D_L01_001DC630, 4");
s32 func_L01_0030A130(void) {
    return D_L01_001DC630 == 2;
}
/* localdecomp:end func_L01_0030A130 */

/* localdecomp:start func_L01_0030A140 */
typedef struct {
    u8 pad0[140];
    s32 a;
    u8 pad1[16];
} A00309EA0;

typedef struct {
    u8 pad0[160];
    s32 a;
    u8 pad1[12];
} B00309EA0;

extern A00309EA0 D_L01_0026FD30[30];
extern B00309EA0 D_L01_00270FF0[16];
extern s32 D_L01_001DC630;

void func_L01_0030A140(void) {
    s32 i;
    for (i = 29; i >= 0; i--) {
        D_L01_0026FD30[i].a = 0;
    }
    for (i = 15; i >= 0; i--) {
        D_L01_00270FF0[i].a = 0;
    }
    D_L01_001DC630 = 0;
}
/* localdecomp:end func_L01_0030A140 */

/* localdecomp:start func_L01_0030A198 */
extern void func_003D9508(s32, s32, s32, s32, f32, f32, f32);
extern void func_003A9440(int, long);
extern int func_00382498(int, int);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_L01_0030AA38(void *);
extern void func_L01_0030B818(void *);

void func_L01_0030A198(u8 *m) {
    u8 *p = *(u8 **)(m + 104);

    func_003A9440(71, 0x53001);
    ((void (*)(void *, int, int, int, f32, f32, f32))func_003D9508)(m + 16, 44, (func_00382498(128, 200) << 24) | 0x72FF, 1,
                  func_003824E0(0.38500002f, 0.415f) * *(f32 *)(p + 76), -0.01f, func_00382538());
    ((void (*)(void *, int, int, int, f32, f32, f32))func_003D9508)(m + 16, 45, (func_00382498(4, 40) << 24) | 0xDDB973, 1,
                  *(f32 *)(p + 76) * 1.225f, 0.0f, func_00382538());
    ((void (*)(void *, int, int, int, f32, f32, f32))func_003D9508)(m + 16, 41, (func_00382498(4, 40) << 24) | 0xDDB973, 1,
                  *(f32 *)(p + 76) * 0.6f, 0.0f, func_00382538());
    ((void (*)(void *, int, int, int, f32, f32, f32))func_003D9508)(m + 16, 42, (func_00382498(4, 45) << 24) | 0xDDB973, 1,
                  func_003824E0(0.975f, 1.025f) * *(f32 *)(p + 76), 0.0f, func_00382538());
    ((void (*)(void *, int, int, int, f32, f32, f32))func_003D9508)(m + 16, 42, (func_00382498(4, 45) << 24) | 0xDDB973, 1,
                  func_003824E0(0.975f, 1.025f) * *(f32 *)(p + 76), 0.0f, func_00382538());
    func_L01_0030AA38(m);
    func_L01_0030B818(m);
    func_003A9440(71, 0x5360B);
}
/* localdecomp:end func_L01_0030A198 */

/* localdecomp:start func_L01_0030A3E8 */
#include "vu0.h"
extern A00309EA0 D_L01_0026FD30[30];
void func_L01_0030A3E8(u8 *m, u8 *target, s32 value) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern u8 *func_00382348(void *);
    extern void func_L01_00451290(u8 *, f32 *, s32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    u8 *vars=*(u8 **)(m+0x68);
    u8 *r;
    u8 *base=(u8 *)D_L01_0026FD30;
    u8 *info;
    f32 tmp[4];
    s32 i;
    for(i=0;i<30;i++) {
        r=(u8 *)(i*0xa0+(u32)base);
        if (*(s32 *)(r+0x8c)) continue;
        *(u8 **)(r+0x8c)=m;
        ++*(s32 *)(vars+0x54);
        *(vu0_q *)(r+0x20)=*(vu0_q *)(m+0x10);
        *(f32 *)(r+0x40)=func_003824E0(-3.1415927f,3.1415927f);
        *(f32 *)(r+0x44)=func_003824E0(-3.1415927f,3.1415927f);
        *(f32 *)(r+0x48)=func_003824E0(-3.1415927f,3.1415927f);
        *(f32 *)(r+0x64)=func_003824E0(-3.1415927f,3.1415927f);
        *(f32 *)(r+0x68)=func_003824E0(-3.1415927f,3.1415927f);
        *(f32 *)(r+0x6c)=func_003824E0(-3.1415927f,3.1415927f);
        *(f32 *)(r+0x4c)=func_L01_00443A18(0.001f,0.005f);
        *(f32 *)(r+0x50)=func_L01_00443A18(0.001f,0.005f);
        *(f32 *)(r+0x54)=func_L01_00443A18(0.001f,0.005f);
        *(f32 *)(r+0x70)=func_L01_00443A18(0.001f,0.005f);
        *(f32 *)(r+0x74)=func_L01_00443A18(0.001f,0.005f);
        *(f32 *)(r+0x78)=func_L01_00443A18(0.001f,0.005f);
        *(f32 *)(r+0x58)=func_003824E0(3.25f,4.75f);
        *(f32 *)(r+0x5c)=func_003824E0(3.25f,4.75f);
        *(f32 *)(r+0x60)=func_003824E0(3.25f,4.75f);
        *(f32 *)(r+0x7c)=func_003824E0(3.25f,4.75f);
        *(f32 *)(r+0x80)=func_003824E0(3.25f,4.75f);
        *(f32 *)(r+0x84)=func_003824E0(3.25f,4.75f);
        *(s32 *)(r+0x94)=value;
        *(s32 *)(r+0x98)=value;
        qzero(r);
        qzero(r+0x10);
        *(s32 *)(r+0x88)=17;
        *(u8 **)(r+0x90)=target;
        *(s32 *)(r+0x9c)=0;
        info=func_00382348(target);
        if (info) {
            func_L01_00451290(target,tmp,1);
            func_0038CE20(tmp,tmp,*(f32 *)(info+0x10));
            vec_add_ba(r+0x30,tmp,target+0x10);
        } else {
            *(vu0_q *)(r+0x30)=*(vu0_q *)(target+0x10);
        }
        break;
    }
}
/* localdecomp:end func_L01_0030A3E8 */

/* localdecomp:start func_L01_0030A670 */
typedef struct {
    vu0_v4 first, second, start, end;
    f32 phase[3], rate[3], scale[3];
    f32 phase2[3], rate2[3], scale2[3];
    s32 delay; u8 *owner, *target;
    s32 timer, duration, done;
} Arc_0030A670;
typedef struct { u8 pad[0x70]; f32 damage; u8 tail[0x7C]; } Weapon_0030A670;
typedef struct { u8 pad[0x10]; u8 weapon; } Selection_0030A670;
extern A00309EA0 D_L01_0026FD30[30];
extern Weapon_0030A670 D_L01_002C5600_0030A670[];
extern Selection_0030A670 D_001425C0_0030A670;
void func_L01_0030A670(u8 *object) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern u8 *func_00382348_0030A670(void *);
    extern void func_L01_00451290(u8 *, f32 *, s32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern s32 func_0038CAD0(void *);
    extern void func_0038CF68_0030A670(void *, void *, f32);
    extern void func_L01_00446760_0030A670(void *, u8 *, s32, f32, void *);
    extern void func_L01_00446978_0030A670(u8 *, void *);
    extern void func_L01_0031B090_0030A670(u8 *, s32, s32);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_0030BF20_0030A670(void *, void *, s32, s32);
    vu0_v4 delta;
    Query_003090E0 packet;
    u8 *state = *(u8 **)(object + 0x68);
    s32 i;
    Arc_0030A670 *e;
    u8 *info;
    for (i = 0; i < 30; i++) {
        e = (Arc_0030A670 *)(i * sizeof(Arc_0030A670) + (u32)D_L01_0026FD30);
        if (e->owner != object) continue;
        *(vu0_q *)&e->start = *(vu0_q *)(object + 0x10);
        if (e->timer) {
            e->phase[0] = func_0038DAB8(e->phase[0], e->rate[0] * 100.0f);
            e->phase[1] = func_0038DAB8(e->phase[1], e->rate[1] * 100.0f);
            e->phase[2] = func_0038DAB8(e->phase[2], e->rate[2] * 100.0f);
            e->phase2[0] = func_0038DAB8(e->phase2[0], e->rate2[0] * 100.0f);
            e->phase2[1] = func_0038DAB8(e->phase2[1], e->rate2[1] * 100.0f);
            e->phase2[2] = func_0038DAB8(e->phase2[2], e->rate2[2] * 100.0f);
        } else {
            e->phase[0] = func_0038DAB8(e->phase[0], e->rate[0]);
            e->phase[1] = func_0038DAB8(e->phase[1], e->rate[1]);
            e->phase[2] = func_0038DAB8(e->phase[2], e->rate[2]);
            e->phase2[0] = func_0038DAB8(e->phase2[0], e->rate2[0]);
            e->phase2[1] = func_0038DAB8(e->phase2[1], e->rate2[1]);
            e->phase2[2] = func_0038DAB8(e->phase2[2], e->rate2[2]);
        }
        e->first.x = func_0038D098(e->phase[0]) * e->scale[0];
        e->first.y = func_0038D0B0(e->phase[1]) * e->scale[1];
        e->first.z = -func_0038D0B0(e->phase[2]) * e->scale[2];
        e->second.x = func_0038D098(e->phase2[0]) * e->scale2[0];
        e->second.y = func_0038D0B0(e->phase2[1]) * e->scale2[1];
        e->second.z = -func_0038D0B0(e->phase2[2]) * e->scale2[2];
        if (e->target) {
            info = func_00382348_0030A670(e->target);
            if (info != 0) {
                func_L01_00451290(e->target, (f32 *)&delta, 1);
                func_0038CE20((f32 *)&delta, (f32 *)&delta, *(f32 *)(info + 0x10));
                vec_add_ab(&e->end, &delta, e->target + 0x10);
            } else {
                *(vu0_q *)&e->end = *(vu0_q *)(e->target + 0x10);
            }
            func_0038CDF8(&e->end, &e->start, &e->end, 1.0f - (f32)e->timer / (f32)e->duration);
        }
        if (func_0038CAD0(&e->timer)) {
            if (*(s32 *)(e->target + 0x98) && !e->done) {
                vec_sub_ab(&delta, &e->end, &e->start);
                func_0038CF68_0030A670(&delta, &delta, 0.040000002831220627f);
                func_L01_00446760_0030A670(&packet, object, 0x410000, ((Weapon_0030A670 *)(D_001425C0_0030A670.weapon * sizeof(Weapon_0030A670) + (u32)D_L01_002C5600_0030A670))->damage, &delta);
                packet.b18 = 1;
                packet.b19 = 3;
                packet.h1A = *(u16 *)(object + 0xAA);
                func_L01_00446978_0030A670(e->target, &packet);
                func_L01_0031B090_0030A670(e->target, 160, *(s32 *)(object + 0xB8));
                func_003A52A0(1, 0, object);
                func_0038CF68_0030A670(&delta, &delta, -1.0f);
                func_L01_0030BF20_0030A670(&e->end, &delta, 9, 0xFF0000);
                e->done = 1;
            }
            if (func_0038CAD0(&e->delay)) {
                e->owner = 0;
                (*(s32 *)(state + 0x54))--;
            }
        }
    }
}
/* localdecomp:end func_L01_0030A670 */

/* localdecomp:start func_L01_0030AA38 */
extern A00309EA0 D_L01_0026FD30[30];
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
extern void func_003D9508(s32, s32, s32, s32, f32, f32, f32);

void func_L01_0030AA38(void *owner) {
    extern void func_L01_0030AD10(void *, A00309EA0 *);
    A00309EA0 *entry;
    u32 mask = 0x103080;
    u32 white = 0xFFFFFF;
    s32 i;
    s32 color, color2;

    for (i = 0; i < 30; i++) {
        entry = &D_L01_0026FD30[i];
        if (*(void **)((u8 *)entry + 0x8C) == owner) {
            func_L01_0030AD10(owner, entry);
            if (*(s32 *)((u8 *)entry + 0x94) == 0) {
                color = (func_00382498(80, 96) << 24) | mask;
                func_003D9508((s32)((u8 *)entry + 0x30), 49, color, 1, 0.5f, 0.15f, func_00382538());
                color2 = (func_00382498(80, 96) << 24) | white;
                func_003D9508((s32)((u8 *)entry + 0x30), 49, color2, 1, 0.3f, 0.151f, func_00382538());
            }
        }
    }
}
/* localdecomp:end func_L01_0030AA38 */

/* localdecomp:start func_L01_0030AB70 */
void func_L01_0030AB70(u8 *p)
{
    *(unsigned long *)(p + 128) = 0xFF9000000260;
    *(unsigned long *)(p + 112) = 0;
    *(f32 *)(p + 80) = 0.0f;
    *(f32 *)(p + 84) = 0.0f;
    *(f32 *)(p + 88) = 1.0f;
    *(f32 *)(p + 92) = 0.0f;
    *(f32 *)(p + 96) = 0.0f;
    *(f32 *)(p + 100) = 1.0f;
    *(f32 *)(p + 104) = 1.0f;
    *(f32 *)(p + 108) = 1.0f;
    *(f32 *)(p + 8) = -1.0f;
    *(f32 *)(p + 24) = 1.0f;
    *(f32 *)(p + 40) = -1.0f;
    *(f32 *)(p + 56) = 1.0f;
    *(f32 *)(p + 4) = -1.0f;
    *(f32 *)(p + 36) = 1.0f;
    *(f32 *)(p + 52) = 1.0f;
    *(f32 *)(p + 0) = 0.0f;
    *(f32 *)(p + 16) = 0.0f;
    *(f32 *)(p + 32) = 0.0f;
    *(f32 *)(p + 48) = 0.0f;
    *(f32 *)(p + 12) = 1.0f;
    *(f32 *)(p + 28) = 1.0f;
    *(f32 *)(p + 20) = -1.0f;
    *(f32 *)(p + 44) = 1.0f;
    *(f32 *)(p + 60) = 1.0f;
}
/* localdecomp:end func_L01_0030AB70 */

/* localdecomp:start func_L01_0030ABF8 */
typedef int Q_0030ABF8 __attribute__((mode(TI)));
void func_L01_0030ABF8(f32 *out, f32 *start, f32 *end, f32 *control0, f32 *control1, f32 t)
{
    f32 t2, t3, a, b, c;
    if (t == 0.0f) {
        *(Q_0030ABF8 *)out = *(Q_0030ABF8 *)start;
        return;
    }
    if (t == 1.0f) {
        *(Q_0030ABF8 *)out = *(Q_0030ABF8 *)end;
        return;
    }
    t2 = t * t;
    t3 = t2 * t;
    a = (control1[0] - end[0]) - (control0[0] - start[0]);
    b = (control0[0] - start[0]) - a;
    c = end[0] - control0[0];
    out[0] = a * t3 + b * t2 + c * t + start[0];
    a = (control1[1] - end[1]) - (control0[1] - start[1]);
    b = (control0[1] - start[1]) - a;
    c = end[1] - control0[1];
    out[1] = a * t3 + b * t2 + c * t + start[1];
    a = (control1[2] - end[2]) - (control0[2] - start[2]);
    b = (control0[2] - start[2]) - a;
    c = end[2] - control0[2];
    out[2] = a * t3 + b * t2 + c * t + start[2];
    out[3] = 0.0f;
}
/* localdecomp:end func_L01_0030ABF8 */

/* localdecomp:start func_L01_0030AD10 */
#include "vu0.h"
/* An arc of 16 points along the Bezier curve from state+0x20 to state+0x30 (controls state+0x00 and
   state+0x10, each relative to its end), each jittered by up to 0.075 * 0.5 u, drawn as a 17-point
   strip whose alpha is 64..128 at strength 8 and up (state+0x88), else 0..64. */
void func_L01_0030AD10(u8 *obj, u8 *state)
{
    extern void func_L01_0030ABF8(f32 *, f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_0030AF18(u8 *, s32, vu0_v4 *, s32);
    vu0_v4 points[17];
    vu0_v4 control0, control1, jitter;
    s32 i;
    for (i = 0; i < 16; i++) {
        *(vu0_q *)&control0 = *(vu0_q *)state;
        *(vu0_q *)&control1 = *(vu0_q *)(state + 0x10);
        vec_add_ba(&control0, &control0, state + 0x20);
        vec_add_ba(&control1, &control1, state + 0x30);
        func_L01_0030ABF8((f32 *)&points[i], (f32 *)(state + 0x20), (f32 *)(state + 0x30),
                          (f32 *)&control0, (f32 *)&control1, (f32)i / 15.0f);
        jitter.w = 0;
        jitter.x = func_003824E0(-0.5f, 0.5f);
        jitter.y = func_003824E0(-0.5f, 0.5f);
        jitter.z = func_003824E0(-0.5f, 0.5f);
        func_0038CF68((f32 *)&jitter, (f32 *)&jitter, 0.075f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    if (*(s32 *)(state + 0x88) >= 8)
        func_L01_0030AF18(obj, func_00382498(64, 128), points, 17);
    else
        func_L01_0030AF18(obj, func_00382498(0, 64), points, 17);
}
/* localdecomp:end func_L01_0030AD10 */

/* localdecomp:start func_L01_0030AED8 */
void func_L01_0030AED8(vu0_v4 *a, s32 i) {
    vu0_v4 d;
    vec_sub_ab(&d, &a[i - 2], &a[i - 3]);
    vec_add_ab(&a[i - 1], &a[i - 2], &d);
}
/* localdecomp:end func_L01_0030AED8 */

/* localdecomp:start func_L01_0030AF18 */
/* func_L01_0030AF18: draws a blue lightning bolt along points[0..count) as two ribbons (a thin core and a
   wider glow at a third of the alpha), the colours shading toward the tip and the glow's u scrolling. */
typedef struct {
    vu0_v4 v[4];
    u32 color[4];
    f32 uv[4][2];
    long tag70, texture, tag80, tag88;
} Packet_0030AF18;
extern vu0_v4 D_L01_001E29C0;
void func_L01_0030AF18(u8 *owner, s32 alpha, vu0_v4 *points, s32 count) {
    extern long func_00389598(s32);
    extern f32 func_003824E0(f32, f32);
    extern void func_L01_0030AED8(vu0_v4 *, s32);
    extern void func_L01_0030AB70(u8 *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038D028(void *, void *, void *);
    extern u32 func_0038DBD8(u32, u32, f32);
    extern void func_003D2DA0(S_35A8A0 *, f32 *, s32);
    Packet_0030AF18 a, b;
    vu0_v4 basis[4];
    vu0_v4 width, width2;
    s32 i;
    u32 kc;
    f32 u0, u1, t;
    kc = 0x400072FF;
    a.texture = func_00389598(43);
    a.tag80 = 0xFF9000000260L;
    a.tag88 = ((unsigned long)alpha << 32) | 0x68;
    a.tag70 = 0;
    a.color[1] = 0x7F0072FF;
    a.color[0] = 0x7F0072FF;
    i = 1;
    b.texture = func_00389598(43);
    b.tag88 = ((unsigned long)(alpha / 3) << 32) | 0x68;
    b.tag80 = 0xFF9000000260L;
    b.color[1] = kc;
    b.color[0] = kc;
    b.tag70 = 0;
    *(vu0_q *)&width = 0;
    *(vu0_q *)&width2 = 0;
    width.w = 1.0f;
    width2.w = 1.0f;
    width.z = func_003824E0(0.005f, 0.085f) * 2.0f;
    width2.z = func_003824E0(0.1f, 0.25f) * 2.0f;
    func_L01_0030AED8(points, count);
    func_L01_0030AB70((u8 *)&a);
    func_L01_0030AB70((u8 *)&b);
    a.uv[0][0] = 0.0f;
    a.uv[0][1] = 0.0f;
    a.uv[1][0] = 0.0f;
    a.uv[1][1] = 1.0f;
    a.uv[2][0] = 1.0f;
    a.uv[2][1] = 0.0f;
    a.uv[3][0] = 1.0f;
    a.uv[3][1] = 1.0f;
    b.uv[0][0] = 0.0f;
    b.uv[0][1] = 0.0f;
    b.uv[1][0] = 0.0f;
    b.uv[1][1] = 1.0f;
    b.uv[2][0] = 0.33f;
    b.uv[2][1] = 0.0f;
    b.uv[3][0] = 0.33f;
    b.uv[3][1] = 1.0f;
    vec_sub_ba(&basis[0], &points[1], &points[0]);
    func_0038CF68(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &D_L01_001E29C0, &points[0]);
    func_0038CE90((f32 *)&basis[2], (f32 *)&basis[1], (f32 *)&basis[0]);
    func_0038CF68(&basis[2], &basis[2], 1.0f);
    func_0038CE90((f32 *)&basis[1], (f32 *)&basis[0], (f32 *)&basis[2]);
    *(vu0_q *)&basis[3] = *(vu0_q *)&points[0];
    *(vu0_q *)&a.v[0] = *(vu0_q *)&width;
    func_0038CE20((f32 *)&a.v[1], (f32 *)&a.v[0], -1.0f);
    func_0038D028(&a.v[0], &a.v[0], basis);
    func_0038D028(&a.v[1], &a.v[1], basis);
    *(vu0_q *)&b.v[0] = *(vu0_q *)&width2;
    func_0038CE20((f32 *)&b.v[1], (f32 *)&b.v[0], -1.0f);
    func_0038D028(&b.v[0], &b.v[0], basis);
    func_0038D028(&b.v[1], &b.v[1], basis);
    for (; i < count - 1; i++) {
        *(vu0_q *)&a.v[2] = *(vu0_q *)&width;
        func_0038CE20((f32 *)&a.v[3], (f32 *)&a.v[2], -1.0f);
        *(vu0_q *)&b.v[2] = *(vu0_q *)&width2;
        func_0038CE20((f32 *)&b.v[3], (f32 *)&b.v[2], -1.0f);
        vec_sub_ab(&basis[0], &points[i + 1], &points[i]);
        func_0038CF68(&basis[0], &basis[0], 1.0f);
        vec_sub_ab(&basis[1], &D_L01_001E29C0, &points[i]);
        func_0038CE90((f32 *)&basis[2], (f32 *)&basis[1], (f32 *)&basis[0]);
        func_0038CF68(&basis[2], &basis[2], 1.0f);
        func_0038CE90((f32 *)&basis[1], (f32 *)&basis[0], (f32 *)&basis[2]);
        *(vu0_q *)&basis[3] = *(vu0_q *)(&points[i]);
        func_0038D028(&a.v[2], &a.v[2], basis);
        func_0038D028(&a.v[3], &a.v[3], basis);
        func_0038D028(&b.v[2], &b.v[2], basis);
        func_0038D028(&b.v[3], &b.v[3], basis);
        t = (f32)i / ((f32)count - 2.0f);
        a.color[2] = a.color[3] = func_0038DBD8(0x7F0072FF, 0x7FDDB973, t);
        b.color[2] = b.color[3] = func_0038DBD8(0x7F0072FF, 0x40FF0000, t);
        func_003D2DA0((S_35A8A0 *)&a, 0, 0);
        func_003D2DA0((S_35A8A0 *)&b, 0, 0);
        u0 = (f32)i * 0.33f;
        u1 = u0 + 0.33f;
        if (u0 >= 1.0f) { u0 -= 1.0f; u1 -= 1.0f; }
        a.color[0] = a.color[1] = a.color[2];
        b.color[0] = b.color[1] = b.color[2];
        b.uv[0][0] = u0;
        b.uv[2][0] = u1;
        b.uv[1][0] = u0;
        b.uv[3][0] = u1;
        a.v[0] = a.v[2];
        a.v[1] = a.v[3];
        b.v[0] = b.v[2];
        b.v[1] = b.v[3];
    }
}
/* localdecomp:end func_L01_0030AF18 */

/* localdecomp:start func_L01_0030B400 */
#include "vu0.h"
typedef struct {
    vu0_v4 start;
    vu0_v4 end;
    u8 pad20[0x20];
    vu0_v4 direction;
    f32 angle[3];
    f32 rate[3];
    f32 size[3];
    f32 angle2[3];
    f32 rate2[3];
    f32 size2[3];
    s32 value98;
    s32 value9C;
    u8 *owner;
    u8 padA4[0xC];
} Record_0030B400;
extern B00309EA0 D_L01_00270FF0[16];

void func_L01_0030B400(u8 *moby, s32 value) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_00382538(void);
    extern void func_00382760(vu0_v4 *, f32, f32, f32);
    u8 *vars = *(u8 **)(moby + 0x68);
    Record_0030B400 *r;
    f32 a, b;
    vu0_v4 *direction;
    Record_0030B400 *table = (Record_0030B400 *)D_L01_00270FF0;
    s32 i;
    for (i = 0; i < 16; i++) {
        r = &table[i];
        if (r->owner == 0) {
            direction = &r->direction;
            r->owner = moby;
            (*(s32 *)(vars + 0x58))++;
            r->angle[0] = func_003824E0(-3.141592741f, 3.141592741f);
            r->angle[1] = func_003824E0(-3.141592741f, 3.141592741f);
            r->angle[2] = func_003824E0(-3.141592741f, 3.141592741f);
            r->angle2[0] = func_003824E0(-3.141592741f, 3.141592741f);
            r->angle2[1] = func_003824E0(-3.141592741f, 3.141592741f);
            r->angle2[2] = func_003824E0(-3.141592741f, 3.141592741f);
            r->rate[0] = func_L01_00443A18(0.1f, 0.5f);
            r->rate[1] = func_L01_00443A18(0.1f, 0.5f);
            r->rate[2] = func_L01_00443A18(0.1f, 0.5f);
            r->rate2[0] = func_L01_00443A18(0.1f, 0.5f);
            r->rate2[1] = func_L01_00443A18(0.1f, 0.5f);
            r->rate2[2] = func_L01_00443A18(0.1f, 0.5f);
            r->size[0] = func_003824E0(3.25f, 4.75f) * 0.25f;
            r->size[1] = func_003824E0(3.25f, 4.75f) * 0.25f;
            r->size[2] = func_003824E0(3.25f, 4.75f) * 0.25f;
            r->size2[0] = func_003824E0(3.25f, 4.75f) * 0.25f;
            r->size2[1] = func_003824E0(3.25f, 4.75f) * 0.25f;
            r->size2[2] = func_003824E0(3.25f, 4.75f) * 0.25f;
            qzero(&r->start);
            qzero(&r->end);
            r->value9C = value;
            r->value98 = value;
            a = func_00382538();
            b = func_00382538();
            func_00382760(direction, *(f32 *)(vars + 0x4C), a, b);
            break;
        }
    }
}
/* localdecomp:end func_L01_0030B400 */

/* localdecomp:start func_L01_0030B670 */
#include "vu0.h"
typedef struct {
    vu0_v4 a, b, start, end, rotation;
    f32 phase0[3], step0[3], size0[3];
    f32 phase1[3], step1[3], size1[3];
    s32 timer, pad9c;
    u8 *owner;
    u8 pada4[12];
} Arc_0030B670;
extern Arc_0030B670 D_L01_00270FF0_0030B670[16];
static __inline__ Arc_0030B670 *arc_at_0030B670(Arc_0030B670 *base, s32 i) {
    return &base[i];
}
void func_L01_0030B670(u8 *obj) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038D000(void *, void *, void *);
    extern s32 func_0038CAD0(void *);
    vu0_v4 v;
    u8 *vars = *(u8 **)(obj + 0x68);
    s32 i;
    Arc_0030B670 *a;
    for (i = 0; i < 16; i++) {
        a = arc_at_0030B670(D_L01_00270FF0_0030B670, i);
        if (a->owner != obj) continue;
        a->phase0[0] = func_0038DAB8(a->phase0[0], a->step0[0]);
        a->phase0[1] = func_0038DAB8(a->phase0[1], a->step0[1]);
        a->phase0[2] = func_0038DAB8(a->phase0[2], a->step0[2]);
        a->phase1[0] = func_0038DAB8(a->phase1[0], a->step1[0]);
        a->phase1[1] = func_0038DAB8(a->phase1[1], a->step1[1]);
        a->phase1[2] = func_0038DAB8(a->phase1[2], a->step1[2]);
        a->a.x = func_0038D098(a->phase0[0]) * a->size0[0];
        a->a.y = func_0038D0B0(a->phase0[1]) * a->size0[1];
        a->a.z = -func_0038D0B0(a->phase0[2]) * a->size0[2];
        a->b.x = func_0038D098(a->phase1[0]) * a->size1[0];
        a->b.y = func_0038D0B0(a->phase1[1]) * a->size1[1];
        a->b.z = -func_0038D0B0(a->phase1[2]) * a->size1[2];
        func_0038D000(&v, &a->rotation, obj + 0xc0);
        *(vu0_q *)&a->start = *(vu0_q *)(obj + 0x10);
        vec_add_ab(&a->end, &v, obj + 0x10);
        if (func_0038CAD0(&a->timer)) {
            a->owner = 0;
            (*(s32 *)(vars + 0x58))--;
        }
    }
}
/* localdecomp:end func_L01_0030B670 */

/* localdecomp:start func_L01_0030B818 */
extern void func_L01_0030B880(s32, void *);

void func_L01_0030B818(void *o) {
    s32 owner = (s32)o;
    s32 i = 0;
    do {
        B00309EA0 *r = &D_L01_00270FF0[i];
        if (r->a == owner) {
            func_L01_0030B880(owner, r);
        }
        i++;
    } while (i < 16);
}
/* localdecomp:end func_L01_0030B818 */

/* localdecomp:start func_L01_0030B880 */
#include "vu0.h"
static __inline__ void gp_add_lo2_0030B880(void *d, void *a, void *b) {
    vu0_q qr, qb;
    __asm__("lqc2 %1, %2\n\tlqc2 %0, %3\n\tvadd.xyz %1, %1, %0" : "=&j"(qb), "=&j"(qr) : "m"(*(vu0_v4 *)a), "m"(*(vu0_v4 *)b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
extern void func_L01_0030ABF8(f32 *out, f32 *start, f32 *end, f32 *control0, f32 *control1, f32 t);
extern s32 func_00382498(s32, s32);
extern void func_L01_0030B9C8(s32, s32, vu0_v4 *, s32);

void func_L01_0030B880(s32 a0, void *vp) {
    u8 *p = vp;
    vu0_v4 pts[9];
    vu0_v4 a, b, c;
    s32 i;

    for (i = 0; i < 8; i++) {
        *(vu0_q *)&a = *(vu0_q *)(p + 0x0);
        {
            vu0_q qc, q2, qa, qr, tb;
            tb = *(vu0_q *)(p + 0x10);
            __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*(vu0_v4 *)(p + 0x30)));
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)(p + 0x20)));
            __asm__("sqc2 %1, %0" : "=m"(c) : "j"(qc), "j"(q2));
            *(vu0_q *)&b = tb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(a));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(q2));
            __asm__("sqc2 %1, %0" : "=m"(a) : "j"(qr));
        }
        gp_add_lo2_0030B880(&b, &b, &c);
        func_L01_0030ABF8((f32 *)&pts[i], (f32 *)(p + 0x20), (f32 *)(p + 0x30), (f32 *)&a, (f32 *)&b, i / 7.0f);
    }
    if (*(s32 *)(p + 0x98) >= *(s32 *)(p + 0x9C) >> 1) {
        func_L01_0030B9C8(a0, func_00382498(0x40, 0x80), pts, 9);
    } else {
        func_L01_0030B9C8(a0, func_00382498(0, 0x40), pts, 9);
    }
}
/* localdecomp:end func_L01_0030B880 */

/* localdecomp:start func_L01_0030B9C8 */
/* func_L01_0030B9C8: the same bolt at a quarter of the width, its last segment folded to its midpoint */
typedef struct {
    vu0_v4 v[4];
    u32 color[4];
    f32 uv[4][2];
    long tag70, texture, tag80, tag88;
} Packet_0030B9C8;
extern vu0_v4 D_L01_001E29C0;
void func_L01_0030B9C8(s32 owner, s32 alpha, vu0_v4 *points, s32 count) {
    extern long func_00389598(s32);
    extern f32 func_003824E0(f32, f32);
    extern void func_L01_0030AED8(vu0_v4 *, s32);
    extern void func_L01_0030AB70(u8 *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038D028(void *, void *, void *);
    extern u32 func_0038DBD8(u32, u32, f32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern void func_003D2DA0(S_35A8A0 *, f32 *, s32);
    Packet_0030B9C8 a, b;
    vu0_v4 basis[4];
    vu0_v4 width, width2;
    s32 i;
    u32 kc;
    f32 u0, u1, t;
    kc = 0x400072FF;
    a.texture = func_00389598(43);
    a.tag80 = 0xFF9000000260L;
    a.tag88 = ((unsigned long)alpha << 32) | 0x68;
    a.tag70 = 0;
    a.color[1] = 0x7F0072FF;
    a.color[0] = 0x7F0072FF;
    i = 1;
    b.texture = func_00389598(43);
    b.tag88 = ((unsigned long)(alpha / 3) << 32) | 0x68;
    b.tag80 = 0xFF9000000260L;
    b.color[1] = kc;
    b.color[0] = kc;
    b.tag70 = 0;
    *(vu0_q *)&width = 0;
    *(vu0_q *)&width2 = 0;
    width.w = 1.0f;
    width2.w = 1.0f;
    width.z = func_003824E0(0.005f, 0.085f) * 0.25f;
    width2.z = func_003824E0(0.1f, 0.25f) * 0.25f;
    func_L01_0030AED8(points, count);
    func_L01_0030AB70((u8 *)&a);
    func_L01_0030AB70((u8 *)&b);
    a.uv[0][0] = 0.0f;
    a.uv[0][1] = 0.0f;
    a.uv[1][0] = 0.0f;
    a.uv[1][1] = 1.0f;
    a.uv[2][0] = 1.0f;
    a.uv[2][1] = 0.0f;
    a.uv[3][0] = 1.0f;
    a.uv[3][1] = 1.0f;
    b.uv[0][0] = 0.0f;
    b.uv[0][1] = 0.0f;
    b.uv[1][0] = 0.0f;
    b.uv[1][1] = 1.0f;
    b.uv[2][0] = 0.33f;
    b.uv[2][1] = 0.0f;
    b.uv[3][0] = 0.33f;
    b.uv[3][1] = 1.0f;
    vec_sub_ba(&basis[0], &points[1], &points[0]);
    func_0038CF68(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &D_L01_001E29C0, &points[0]);
    func_0038CE90((f32 *)&basis[2], (f32 *)&basis[1], (f32 *)&basis[0]);
    func_0038CF68(&basis[2], &basis[2], 1.0f);
    func_0038CE90((f32 *)&basis[1], (f32 *)&basis[0], (f32 *)&basis[2]);
    *(vu0_q *)&basis[3] = *(vu0_q *)&points[0];
    *(vu0_q *)&a.v[0] = *(vu0_q *)&width;
    func_0038CE20((f32 *)&a.v[1], (f32 *)&a.v[0], -1.0f);
    func_0038D028(&a.v[0], &a.v[0], basis);
    func_0038D028(&a.v[1], &a.v[1], basis);
    *(vu0_q *)&b.v[0] = *(vu0_q *)&width2;
    func_0038CE20((f32 *)&b.v[1], (f32 *)&b.v[0], -1.0f);
    func_0038D028(&b.v[0], &b.v[0], basis);
    func_0038D028(&b.v[1], &b.v[1], basis);
    for (; i < count - 1; i++) {
        *(vu0_q *)&a.v[2] = *(vu0_q *)&width;
        func_0038CE20((f32 *)&a.v[3], (f32 *)&a.v[2], -1.0f);
        *(vu0_q *)&b.v[2] = *(vu0_q *)&width2;
        func_0038CE20((f32 *)&b.v[3], (f32 *)&b.v[2], -1.0f);
        vec_sub_ab(&basis[0], &points[i + 1], &points[i]);
        func_0038CF68(&basis[0], &basis[0], 1.0f);
        vec_sub_ab(&basis[1], &D_L01_001E29C0, &points[i]);
        func_0038CE90((f32 *)&basis[2], (f32 *)&basis[1], (f32 *)&basis[0]);
        func_0038CF68(&basis[2], &basis[2], 1.0f);
        func_0038CE90((f32 *)&basis[1], (f32 *)&basis[0], (f32 *)&basis[2]);
        *(vu0_q *)&basis[3] = *(vu0_q *)(&points[i]);
        func_0038D028(&a.v[2], &a.v[2], basis);
        func_0038D028(&a.v[3], &a.v[3], basis);
        func_0038D028(&b.v[2], &b.v[2], basis);
        func_0038D028(&b.v[3], &b.v[3], basis);
        t = (f32)i / ((f32)count - 2.0f);
        a.color[2] = a.color[3] = func_0038DBD8(0x7F0072FF, 0x7FDDB973, t);
        b.color[2] = b.color[3] = func_0038DBD8(0x7F0072FF, 0x40FF0000, t);
        if (i == count - 2) {
            func_0038CDF8(&a.v[2], &a.v[2], &a.v[3], 0.5f);
            func_0038CDF8(&b.v[2], &b.v[2], &b.v[3], 0.5f);
            *(vu0_q *)&a.v[3] = *(vu0_q *)&a.v[2];
            *(vu0_q *)&b.v[3] = *(vu0_q *)&b.v[2];
        }
        func_003D2DA0((S_35A8A0 *)&a, 0, 0);
        func_003D2DA0((S_35A8A0 *)&b, 0, 0);
        u0 = (f32)i * 0.33f;
        u1 = u0 + 0.33f;
        if (u0 >= 1.0f) { u0 -= 1.0f; u1 -= 1.0f; }
        a.color[0] = a.color[1] = a.color[2];
        b.color[0] = b.color[1] = b.color[2];
        b.uv[0][0] = u0;
        b.uv[2][0] = u1;
        b.uv[1][0] = u0;
        b.uv[3][0] = u1;
        a.v[0] = a.v[2];
        a.v[1] = a.v[3];
        b.v[0] = b.v[2];
        b.v[1] = b.v[3];
    }
}
/* localdecomp:end func_L01_0030B9C8 */

/* localdecomp:start func_L01_0030BF20 */
/* coil_arc_sparks: the sparks where a Plasma Storm arc strikes its target, count pairs of a
   coloured spark and a white one flying out of direction in a cone of +-90 degrees */
void func_L01_0030BF20(f32 *position, f32 *direction, s32 count, u32 colour) {
    extern f32 func_003824E0(f32,f32);
    extern s32 func_00382468(s32);
    extern void func_0038D308(void *,void *);
    extern void func_0038D000(void *,void *,void *);
    extern void func_0038CF68(f32 *,f32 *,f32);
    extern f32 func_L01_00443A18(f32,f32);
    extern s32 func_0013D3E0(void);
    extern u8 *func_L01_0046B458(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    vu0_v4 velocity;
    vu0_v4 original;
    vu0_v4 angles;
    vu0_v4 matrix[3];
    f32 size;
    s32 sign;
    s32 i;
    u8 *particle;

    for (i = 0; i < count; i++) {
        size = func_003824E0(1.75f, 2.0f);
        sign = func_00382468(2);
        if (!sign) sign--;
        angles.w = 0.0f;
        angles.y = func_003824E0(-1.5707964f, 1.5707964f);
        angles.x = func_003824E0(-1.5707964f, 1.5707964f);
        angles.z = func_003824E0(-1.5707964f, 1.5707964f);
        func_0038D308(matrix, &angles);
        func_0038D000(&velocity, direction, matrix);
        func_0038CF68((f32 *)&velocity, (f32 *)&velocity, 0.05f);
        velocity.z += 0.060000002f;
        *(vu0_q *)&original = *(vu0_q *)position;
        position[0] += func_L01_00443A18(0.0f, 0.15f);
        position[1] += func_L01_00443A18(0.0f, 0.15f);
        position[2] += func_L01_00443A18(0.0f, 0.15f);
        /* both halves of this coin toss spawn the same pair (retail keeps only the andi) */
        if ((u32)func_0013D3E0() % 2) {
            particle = func_L01_0046B458(position, 50, size * 0.1f, size, colour | 0x4F000000, 0, sign, &velocity, 0.0028800003f, 1);
            if (particle) particle[9] = 116;
            particle = func_L01_0046B458(position, 50, size * 0.07f, size * 0.7f, 0x7FFFFFFF, 1, -sign, &velocity, 0.0028800003f, 1);
            if (particle) particle[9] = 116;
        } else {
            particle = func_L01_0046B458(position, 50, size * 0.1f, size, colour | 0x4F000000, 0, sign, &velocity, 0.0028800003f, 1);
            if (particle) particle[9] = 116;
            particle = func_L01_0046B458(position, 50, size * 0.07f, size * 0.7f, 0x7FFFFFFF, 1, -sign, &velocity, 0.0028800003f, 1);
            if (particle) particle[9] = 116;
        }
    }
}
/* localdecomp:end func_L01_0030BF20 */

/* localdecomp:start func_L01_0030C1B8 */
/* func_L01_0030C1B8: a Lava Gun projectile's update: flies, sticks to the first moby it hits
   (damage, burn) or a wall, then bursts and burns up to 3 targets around it. */
typedef struct { s32 a, b, c; } V12_0030C1B8;
typedef struct { s32 a, b; } Pair_0030C1B8;
typedef struct { u8 pad[0x6C]; f32 damage; u8 tail[0x80]; } Weapon_0030C1B8;
typedef struct { u8 pad[0x10]; u8 weapon; } Selection_0030C1B8;
extern u8 D_001A30B0[];
typedef struct { u8 pad[0x25C0]; u8 *target; } Hero_0030C1B8;
extern Hero_0030C1B8 D_001A4BE0_0030C1B8;
typedef struct { u8 pad[0xD4]; s32 dD4; } Rec_0030C1B8;
extern Weapon_0030C1B8 D_L01_002C5600_0030C1B8[];
extern Selection_0030C1B8 D_001425C0_0030C1B8;
extern u8 *D_L01_001EEA80[];
extern const V12_0030C1B8 D_L01_001DC658;
extern s32 D_L01_001DC64C;
__asm__(".extern D_L01_001DC64C, 4");

void func_L01_0030C1B8(u8 *obj) {
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_004C8688(s32, void *, s32);
    extern void func_L01_004AB048_0030C1B8(s32, s32);
    extern s32 func_003D4D00_0030C1B8(void *, s32, void *, void *, f32);
    extern u8 *func_00382348(void *);
    extern void func_L01_00451290(void *, void *, s32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00446760(void *, void *, s32, f32, void *);
    extern void func_L01_00446978(void *, void *);
    extern void func_L01_0030E630(void *, s32, s32);
    extern void func_L01_0031B090(void *, s32, s32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern s32 func_L01_003FB640(void *, s32, void *, f32);
    extern s32 func_0038CAD0(void *);
    extern u8 *func_L01_004501E8(void *, void *, f32, f32, f32, f32, void *, void *, s32, void *, f32, s32, void *, s32, s32, s32);
    extern void func_L01_0030C878(u8 *, u8 *, s32);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_0030D6B8(u8 *);
    extern s32 func_L01_004AA710(void *, s32);
    extern void func_003A4F28(s32);
    extern void func_L01_0030CB20(u8 *);
    extern void func_L01_0030D0D8(u8 *);
    extern s32 func_L01_00457458(s32, s32);
    extern void func_L01_004C8668(s32);
    extern void func_003C2880(void *);
    extern void func_L01_00404A10(void *, void *);
    extern void func_L01_0030D928(u8 *);
    u8 *vars = *(u8 **)(obj + 0x68);
    vu0_v4 start;
    vu0_v4 delta;
    u8 *cand;
    s32 i, n, t, hit_wall;

    if (func_L01_004CB2D8() != 0) {
        func_L01_004CAB30(obj + 0x10, obj + 0x10);
    }
    switch (obj[0x20]) {
    case 0:
        obj[0x20] = 1;
        *(s32 *)(vars + 0x20) = -1;
        *(s32 *)(vars + 0x24) = -1;
    case 1: {
        *(vu0_q *)&start = *(vu0_q *)(obj + 0x10);
        func_L01_004C8688(*(s32 *)(vars + 0x44), vars, 0);
        vec_add_ab(obj + 0x10, obj + 0x10, vars);
        if (*(s32 *)(vars + 0x20) != -1) {
            u8 *rec = D_001A30B0 + (*(s32 *)(vars + 0x20) << 7);
            if (*(u8 **)(rec + 0xDC) == obj && rec[0xD0] != 0) {
                func_L01_004AB048_0030C1B8(*(s32 *)(vars + 0x20), *(s32 *)(vars + 0x24) + func_00382498(-200, 200));
            }
        }
        n = func_003D4D00_0030C1B8(obj + 0x10, 0, obj, 0, 0.45f);
        for (i = 0; i < n; i++) {
            u8 *info;
            cand = D_L01_001EEA80[i];
            info = func_00382348(cand);
            if (*(s16 *)(cand + 0xAA) == 0xC4A) continue;
            if (cand == D_001A4BE0_0030C1B8.target) continue;
            if (*(u16 *)(cand + 0x34) & 0x1000) {
                Query_003090E0 hit;
                if (info != 0) {
                    *(vu0_q *)(obj + 0x10) = *(vu0_q *)(cand + 0x10);
                    func_L01_00451290(cand, &delta, 1);
                    func_0038CE20((f32 *)&delta, (f32 *)&delta, *(f32 *)(info + 0x10));
                    vec_add_ab(obj + 0x10, obj + 0x10, &delta);
                }
                *(u8 **)(vars + 0x38) = cand;
                *(s32 *)(vars + 0x10) = 12;
                obj[0x20] = 2;
                *(vu0_q *)&delta = *(vu0_q *)vars;
                qzero(vars);
                func_0038CF68(&delta, &delta, 0.040000002831220627f);
                func_L01_00446760(&hit, obj, 0x410000, ((Weapon_0030C1B8 *)(D_001425C0_0030C1B8.weapon * sizeof(Weapon_0030C1B8) + (u32)D_L01_002C5600_0030C1B8))->damage,
                    &delta);
                hit.b18 = 1;
                hit.b19 = 3;
                hit.h1A = *(u16 *)(obj + 0xAA);
                func_L01_00446978(cand, &hit);
                func_L01_0030E630(obj + 0x10, 10, 1);
                func_L01_0031B090(cand, 0x10, *(s32 *)(obj + 0xB8));
                break;
            }
        }
        if (*(u8 **)(vars + 0x38) == 0) {
            if (func_003D3CB0(&start, obj + 0x10, 2, obj, 0) != 0) {
                hit_wall = 1;
            } else {
                hit_wall = func_L01_003FB640(obj + 0x10, 2, obj, 0.1f) != 0;
            }
            if (hit_wall == 1) {
                *(vu0_q *)(obj + 0x10) = D_L01_001EAA20[0];
                func_0038CE20((f32 *)&delta, (f32 *)&D_L01_001EAA20[2], 0.0009765625f);
                func_0038CF68(&delta, &delta, 0.1f);
                vec_add_ba(obj + 0x10, &delta, obj + 0x10);
                *(s32 *)(vars + 0x10) = 12;
                obj[0x20] = 2;
                func_L01_0030E630(obj + 0x10, 15, 0);
            }
        }
        if (func_0038CAD0(vars + 0x10) != 0) {
            obj[0x20] = 4;
            *(s32 *)(vars + 0x10) = 0x86;
        }
        break;
    }
    case 2:
        if (*(u8 **)(vars + 0x38) != 0) {
            u8 *info = func_00382348(*(u8 **)(vars + 0x38));
            if (info != 0) {
                func_L01_00451290(*(u8 **)(vars + 0x38), &delta, 1);
                func_0038CE20((f32 *)&delta, (f32 *)&delta, *(f32 *)(info + 0x10));
                vec_add_ab(obj + 0x10, &delta, *(u8 **)(vars + 0x38) + 0x10);
            }
        }
        if (func_0038CAD0(vars + 0x10) != 0) {
            u8 *hits[4];
            obj[0x20] = 4;
            *(V12_0030C1B8 *)&delta = D_L01_001DC658;
            {
                Pair_0030C1B8 excl = { *(s32 *)(vars + 0x38), 0 };
                s32 count;
                s32 k;
                func_L01_004501E8(obj + 0x10, obj + 0xC0, 6.2831855f, 6.2831855f, 10.0f, 0.0f,
                                  &count, hits, 3, &excl, 0.0f, 0, (V12_0030C1B8 *)&delta, 1, -1, 0);
                for (i = 0; i < count; i++) {
                    for (k = 4; k >= 0; k--) {
                        func_L01_0030C878(obj, hits[i], 10);
                    }
                    func_003A52A0(1, 0, obj);
                }
            }
        }
        break;
    case 3:
        break;
    case 4:
        if (*(u8 **)(vars + 0x38) != 0) {
            u8 *info;
            if (D_L01_001DC64C == 0) {
                D_L01_001DC64C = 1;
                func_003A52A0(3, 0, obj);
            }
            info = func_00382348(*(u8 **)(vars + 0x38));
            if (info != 0) {
                func_L01_00451290(*(u8 **)(vars + 0x38), &delta, 1);
                func_0038CE20((f32 *)&delta, (f32 *)&delta, *(f32 *)(info + 0x10));
                vec_add_ab(obj + 0x10, &delta, *(u8 **)(vars + 0x38) + 0x10);
            }
        }
        if (*(s32 *)(vars + 0x1C) == 0) {
            func_L01_0030D6B8(obj);
            if (*(u8 **)(vars + 0x38) == 0) {
                func_L01_0030E630(obj + 0x10, 10, 1);
                func_003A52A0(2, 0, obj);
            }
        }
        break;
    }

    if (obj[0x20] != 4) {
        if (func_L01_004AA710(obj, *(s32 *)(vars + 0x20)) == 0) {
            *(s32 *)(vars + 0x20) = func_003A52A0(0, 4, obj);
        }
        if (*(s32 *)(vars + 0x24) == -1) {
            *(s32 *)(vars + 0x24) = ((Rec_0030C1B8 *)((*(s32 *)(vars + 0x20) << 7) + (u32)D_001A30B0))->dD4;
        }
    } else {
        t = *(s32 *)(vars + 0x20);
        if (t != -1) {
            u8 *rec = D_001A30B0 + (t << 7);
            if (*(u8 **)(rec + 0xDC) == obj && rec[0xD0] != 0) {
                func_003A4F28(t);
            }
            *(s32 *)(vars + 0x20) = -1;
        }
    }
    func_L01_0030CB20(obj);
    func_L01_0030D0D8(obj);
    if (func_L01_00457458(*(s32 *)(vars + 0x40), *(s32 *)(vars + 0x3C)) == 0) {
        func_L01_004C8668(*(s32 *)(vars + 0x44));
        func_003C2880(obj);
    } else {
        func_L01_00404A10(func_L01_0030D928, obj);
    }
}
/* localdecomp:end func_L01_0030C1B8 */

/* localdecomp:start func_L01_0030C860 */
void func_L01_0030C860(u8 *a) {
    a[32] = 4;
}
/* localdecomp:end func_L01_0030C860 */

LINKER_REMNANT("asm/levels", func_L01_0030C870);

/* localdecomp:start func_L01_0030C878 */
#include "vu0.h"
typedef struct {
 vu0_v4 a,b,position,attached;
 f32 angle[3],rate[3],size[3],angle2[3],rate2[3],size2[3];
 s32 kind;
 u8 *owner,*attachment;
 s32 timer,duration,finished;
} Arc_0030C878;
extern u8 *D_L01_001E1724;
void func_L01_0030C878(u8 *m, u8 *attachment, s32 life) {
 extern f32 func_003824E0(f32,f32);
 extern f32 func_L01_00443A18(f32,f32);
 extern u8 *func_00382348(u8 *);
 extern void func_L01_00451290(u8 *,f32 *,s32);
 extern void func_0038CE20(f32 *,f32 *,f32);
 vu0_v4 offset;
 Arc_0030C878 *base=(Arc_0030C878 *)D_L01_001E1724;
 u8 *vars=*(u8 **)(m+0x68);
 Arc_0030C878 *p;
 u8 *obj;
 s32 i;
 for(i=0;i<12;i++) {
  p=&base[i];
  if(p->owner) continue;
  p->owner=m;
  (*(s32 *)(vars+0x1c))++;
  *(vu0_q *)&p->position=*(vu0_q *)(m+0x10);
  p->angle[0]=func_003824E0(-3.141592741f,3.141592741f);
  p->angle[1]=func_003824E0(-3.141592741f,3.141592741f);
  p->angle[2]=func_003824E0(-3.141592741f,3.141592741f);
  p->angle2[0]=func_003824E0(-3.141592741f,3.141592741f);
  p->angle2[1]=func_003824E0(-3.141592741f,3.141592741f);
  p->angle2[2]=func_003824E0(-3.141592741f,3.141592741f);
  p->rate[0]=func_L01_00443A18(0.001f,0.05f);
  p->rate[1]=func_L01_00443A18(0.001f,0.05f);
  p->rate[2]=func_L01_00443A18(0.001f,0.05f);
  p->rate2[0]=func_L01_00443A18(0.001f,0.05f);
  p->rate2[1]=func_L01_00443A18(0.001f,0.05f);
  p->rate2[2]=func_L01_00443A18(0.001f,0.05f);
  p->size[0]=func_003824E0(3.25f,6.75f);
  p->size[1]=func_003824E0(3.25f,6.75f);
  p->size[2]=func_003824E0(3.25f,6.75f);
  p->size2[0]=func_003824E0(1.25f,4.75f);
  p->size2[1]=func_003824E0(1.25f,4.75f);
  p->size2[2]=func_003824E0(1.25f,4.75f);
  qzero(&p->a);
  qzero(&p->b);
  p->timer=life;
  p->duration=life;
  p->attachment=attachment;
  p->finished=0;
  p->kind=17;
  obj=func_00382348(attachment);
  if(obj) {
   func_L01_00451290(attachment,(f32 *)&offset,1);
   func_0038CE20((f32 *)&offset,(f32 *)&offset,*(f32 *)(obj+0x10));
   vec_add_ba(&p->attached,&offset,attachment+0x10);
  } else {
   *(vu0_q *)&p->attached=*(vu0_q *)(attachment+0x10);
  }
  break;
 }
}
/* localdecomp:end func_L01_0030C878 */

/* localdecomp:start func_L01_0030CB20 */
typedef struct {
    f32 v[4];
    s32 w16;
    f32 f20;
    s32 w24;
    s32 w28;
    f32 f32_;
    s32 w36;
    f32 f40;
    f32 f44;
} S_0030CD20_CB20;
#include "vu0.h"
typedef struct {
    vu0_v4 a, b, start, end;
    f32 phase0[3], step0[3], size0[3];
    f32 phase1[3], step1[3], size1[3];
    s32 timer;
    u8 *owner, *target;
    s32 remaining, duration, done;
} Arc_0030CB20;
extern u8 *D_L01_001E1724;
extern u8 D_001425C0[];
extern u8 D_L01_002C5600[];
void func_L01_0030CB20(u8 *obj) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern u8 *func_00382348_0030CB20(void *);
    extern void func_L01_00451290_0030CB20(void *, void *, s32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern s32 func_0038CAD0(void *);
    extern void func_0038CF68_0030CB20(S_0030CD20_CB20 *, S_0030CD20_CB20 *, f32);
    extern void func_L01_00446760(void *, void *, s32, f32, void *);
    extern void func_L01_00446978(void *, void *);
    extern void func_L01_0030E630(void *, s32, s32);
    extern void func_L01_0031B090(void *, s32, void *);
    vu0_v4 delta;
    Query_003090E0 hit;
    u8 *vars=*(u8 **)(obj+0x68);
    Arc_0030CB20 *a;
    s32 i;
    u8 *rec;
    for (i=0;i<12;i++) {
        a=(Arc_0030CB20 *)(i*160+(s32)D_L01_001E1724);
        if (a->owner != obj) continue;
        *(vu0_q *)&a->start=*(vu0_q *)(obj+0x10);
        if (a->remaining) {
            a->phase0[0]=func_0038DAB8(a->phase0[0],a->step0[0]*100.0f);
            a->phase0[1]=func_0038DAB8(a->phase0[1],a->step0[1]*100.0f);
            a->phase0[2]=func_0038DAB8(a->phase0[2],a->step0[2]*100.0f);
            a->phase1[0]=func_0038DAB8(a->phase1[0],a->step1[0]*100.0f);
            a->phase1[1]=func_0038DAB8(a->phase1[1],a->step1[1]*100.0f);
            a->phase1[2]=func_0038DAB8(a->phase1[2],a->step1[2]*100.0f);
        } else {
            a->phase0[0]=func_0038DAB8(a->phase0[0],a->step0[0]);
            a->phase0[1]=func_0038DAB8(a->phase0[1],a->step0[1]);
            a->phase0[2]=func_0038DAB8(a->phase0[2],a->step0[2]);
            a->phase1[0]=func_0038DAB8(a->phase1[0],a->step1[0]);
            a->phase1[1]=func_0038DAB8(a->phase1[1],a->step1[1]);
            a->phase1[2]=func_0038DAB8(a->phase1[2],a->step1[2]);
        }
        a->a.x=func_0038D098(a->phase0[0])*a->size0[0];
        a->a.y=func_0038D0B0(a->phase0[1])*a->size0[1];
        a->a.z=-func_0038D0B0(a->phase0[2])*a->size0[2];
        a->b.x=func_0038D098(a->phase1[0])*a->size1[0];
        a->b.y=func_0038D0B0(a->phase1[1])*a->size1[1];
        a->b.z=-func_0038D0B0(a->phase1[2])*a->size1[2];
        if (a->target) {
            u8 *state=func_00382348_0030CB20(a->target);
            if (state) {
                func_L01_00451290_0030CB20(a->target,&delta,1);
                func_0038CE20((f32 *)&delta,(f32 *)&delta,*(f32 *)(state+0x10));
                vec_add_ab(&a->end,&delta,a->target+0x10);
            } else {
                *(vu0_q *)&a->end=*(vu0_q *)(a->target+0x10);
            }
            func_0038CDF8(&a->end,&a->start,&a->end,1.0f-(f32)a->remaining/(f32)a->duration);
        }
        if (func_0038CAD0(&a->remaining)) {
            if (*(s32 *)(a->target+0x98) && !a->done) {
                vec_sub_ab(&delta,&a->end,&a->start);
                func_0038CF68_0030CB20((S_0030CD20_CB20 *)&delta,(S_0030CD20_CB20 *)&delta,0.040000003f);
                rec=D_L01_002C5600+D_001425C0[0x10]*240;
                func_L01_00446760(&hit,obj,0x410000,*(f32 *)(rec+0x70),&delta);
                hit.b18=1;
                hit.b19=3;
                hit.h1A=*(u16 *)(obj+0xAA);
                func_L01_00446978(a->target,&hit);
                a->done=1;
                func_L01_0030E630(&a->end,10,1);
                func_L01_0031B090(a->target,0x10,*(void **)(obj+0xB8));
            }
            if (func_0038CAD0(&a->timer)) {
                a->owner=0;
                --*(s32 *)(vars+0x1C);
            }
        }
    }
}
/* localdecomp:end func_L01_0030CB20 */

/* localdecomp:start func_L01_0030CEB8 */
extern u8 *D_L01_001E1724;
extern void func_L01_0030DF88(u8 *, u8 *);
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
extern void func_L01_0030DAD0(u8 *, s32, s32, s32, s32, f32, f32);

void func_L01_0030CEB8(u8 *m) {
    s32 off = 0;
    s32 i = 11;
    u8 *e;
    s32 a;

    do {
        e = (u8 *)(off + (s32)D_L01_001E1724);
        i--;
        off += 160;
        if (*(u8 **)(e + 140) == m) {
            func_L01_0030DF88(m, e);
            if (*(s32 *)(e + 148) == 0) {
                a = func_00382498(80, 96);
                func_L01_0030DAD0(e + 48, 0x103080, a, 49, 2, 0.5f, func_00382538());
                a = func_00382498(80, 96);
                func_L01_0030DAD0(e + 48, 0xFFFFFF, a, 49, 2, 0.3f, func_00382538());
            }
        }
    } while (i >= 0);
}
/* localdecomp:end func_L01_0030CEB8 */

/* localdecomp:start func_L01_0030CFC0 */
typedef struct {
    f32 v[4];
    s32 w16;
    f32 f20;
    s32 w24;
    s32 w28;
    f32 f32_;
    s32 w36;
    f32 f40;
    f32 f44;
} S_0030CD20;
extern S_0030CD20 *D_L01_001E1720;
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(S_0030CD20 *, S_0030CD20 *, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_0013D3E0(void);
void func_L01_0030CFC0(s32 a0) {
    S_0030CD20 *p;
    s32 i;
    s32 v;
    for (i = 0; i < 64; i++) {
        p = &D_L01_001E1720[i];
        if (p->w16 == 0) {
            p->v[0] = func_003824E0(-1.0f, 1.0f);
            p->v[1] = func_003824E0(-1.0f, 1.0f);
            p->v[2] = func_003824E0(-1.0f, 1.0f);
            func_0038CF68(p, p, p->f20);
            v = func_00382498(20, 50);
            p->w24 = v;
            p->w28 = v;
            p->f32_ = func_003824E0(-1.0f, 1.0f);
            p->w16 = a0;
            p->w36 = 0;
            p->f40 = (func_0013D3E0() & 1) ? -1.0f : 1.0f;
            p->f44 = 1.0f;
            p->f20 = func_003824E0(0.7f, 0.9f);
            return;
        }
    }
}
/* localdecomp:end func_L01_0030CFC0 */
