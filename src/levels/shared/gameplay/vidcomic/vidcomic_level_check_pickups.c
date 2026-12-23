#include "common.h"

/* declared by functions of L30_00358618.c, which this file was cut from */
extern u8 D_001426E0[];

/* localdecomp:start func_L30_003586A8 */
typedef struct { f32 x, y, z, w; } V_003586A8 __attribute__((aligned(16)));
typedef struct {
    u8 p0[0xE0];
    s32 token_group;
    s32 tokens_collected;
    s32 tokens_total;
    u8 *health_upgrade;
    u8 pF0[4];
    u8 *all_tokens_moby;
    u8 pF8[4];
    s32 checkpoint_group;
} P_003586A8;
typedef struct { u8 number; u8 p1[3]; s32 reached; u8 p8[4]; s32 cuboid; } R_003586A8;
extern s16 *D_L30_0021C420[];
extern u8 *D_L30_001DF71C;
__asm__(".extern D_L30_001DF71C, 16");
extern s32 D_L30_001DF758;
extern f32 D_L30_001DDAAC;
__asm__(".extern D_L30_001DDAAC, 4");
extern V_003586A8 D_001A4C60;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern u8 D_001BBB18[][8];
extern u8 D_001426E0[];
extern u8 D_00142660[];
extern u8 D_001A4BE0[];
extern s32 D_001A7430[];
extern f32 func_0038CF00(void *, void *);
extern s32 func_L30_003580F8(void *, void *);
extern void func_L30_00357DD8(void *, void *);
extern s32 func_L01_00456250(void *);
extern void func_L01_00456230(void *, s32);
extern void func_L30_003582E0(s32, s32);
extern s32 func_L30_0034CA78(void);
extern s32 func_00382380(void *, s32, s32);
extern s16 func_L30_00358360(void *);

/* Per-frame interactions of the hero with a vid-comic level: collects tokens within reach,
   triggers a moby once all are collected, gives the level's health upgrade on touch and saves a
   checkpoint when the hero enters its cuboid. */
void func_L30_003586A8(u8 *controller) {
    P_003586A8 *vars = *(P_003586A8 **)(controller + 0x68);
    V_003586A8 hero_center;
    s16 *token_entry;
    s16 *checkpoint_entry;

    hero_center = D_001A4C60;
    hero_center.z += 1.7f;
    token_entry = D_L30_0021C420[vars->token_group];
    while ((vars->token_group & 0xFF) != 0xFF && vars->token_group <= D_L30_001DF758 && token_entry != 0 && (token_entry[-1] >= 0 || token_entry == D_L30_0021C420[vars->token_group])) {
        u8 *m = D_L30_001DF71C + ((*(u16 *)token_entry & 0x7FFF) << 8);
        if (m == 0) break;
        if (func_0038CF00(m + 0x10, &hero_center) < D_L30_001DDAAC) {
            if (func_L30_003580F8(controller, m) == 0) {
                func_L30_00357DD8(controller, m);
            }
        }
        token_entry++;
    }
    if (vars->tokens_collected == vars->tokens_total && D_001BBB18[D_001D545C][0] == 0 && vars->all_tokens_moby != 0) {
        if (func_L01_00456250(vars->all_tokens_moby) == 0) {
            func_L01_00456230(vars->all_tokens_moby, 1);
        }
    }
    if ((((D_001426E0[0x51] >> (D_001D545C - 30)) ^ 1) & 1) && vars->health_upgrade != 0) {
        if (func_0038CF00(&hero_center, vars->health_upgrade + 0x10) < D_L30_001DDAAC) {
            func_L30_003582E0(0xC68, 0x53);
            D_001426E0[0x51] |= 1 << (D_001D545C - 30);
            D_001A7430[0] = func_L30_0034CA78() * 20.0f + 100.0f;
        }
    }
    if ((D_001426E0[0x51] >> (D_001D545C - 30)) & 1) {
        func_L01_00456230(vars->health_upgrade, 1);
    }
    checkpoint_entry = D_L30_0021C420[vars->checkpoint_group];
    while ((vars->checkpoint_group & 0xFF) != 0xFF && vars->checkpoint_group <= D_L30_001DF758 && checkpoint_entry != 0 && (checkpoint_entry[-1] >= 0 || checkpoint_entry == D_L30_0021C420[vars->checkpoint_group])) {
        u8 *m = D_L30_001DF71C + ((*(u16 *)checkpoint_entry & 0x7FFF) << 8);
        R_003586A8 *checkpoint_vars;
        if (m == 0) break;
        checkpoint_vars = *(R_003586A8 **)(m + 0x68);
        if (checkpoint_vars->reached == 0 && func_00382380(&hero_center, checkpoint_vars->cuboid, 0) != 0) {
            checkpoint_vars->reached = 1;
            D_00142660[0x74] = D_001A4BE0[0x1B08];
            D_00142660[0x76] = D_001A4BE0[0x1B04];
            D_00142660[0x75] = checkpoint_vars->number;
            *(s16 *)(D_00142660 + 0x72) = func_L30_00358360(controller);
            D_00142660[0x77] = D_001A4BE0[0x1B38];
        }
        checkpoint_entry++;
    }
}
/* localdecomp:end func_L30_003586A8 */

/* localdecomp:start func_L30_00358A18 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x78];
    long f78;
    u8 pad80[0x8];
    long f88;
} Q_00358A18;

extern u8 D_001A4BE0[];
extern f32 D_L30_001E2240[];
extern f32 D_L30_001E1440[] __attribute__((section(".sdata")));
extern Q_00358A18 D_L30_00283E80;
__asm__(".extern D_L30_001DDABC, 4");
__asm__(".extern D_L30_001DDAC4, 4");
__asm__(".extern D_L30_001DDB00, 4");
__asm__(".extern D_L30_001DDAC8, 4");
__asm__(".extern D_L30_001DDACC, 4");
extern f32 D_L30_001DDABC;
extern f32 D_L30_001DDAC4;
extern f32 D_L30_001DDB00;
extern s32 D_L30_001DDAC8;
extern s32 D_L30_001DDACC;
extern void func_L30_0034CDC0(f32 *, f32 *, f32 *, f32 *, f32);
extern void func_L24_00358F70(f32 *m, s32 a1, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void func_L30_0034C460(void *, s32, s32, s32, s32);
extern void func_L30_0034C428(void *);
extern long func_00389598(s32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003D2DA0(void *, void *, s32);
extern void func_003A9440(s32, unsigned long);

/* Draw callback for the iris transition: draws a mask whose window shrinks from well outside the
   view to a small area around D_L30_001E1440 as pvars +0xD0 goes from 0 to 1. */
void func_L30_00358A18(u8 *controller) {
    Q_00358A18 backdrop_quad;
    f32 bounds[4];
    f32 margin;
    f32 view_width;
    f32 amount;
    f32 x0, x1, x2, x3;
    u8 *vars = *(u8 **)(controller + 0x68);

    margin = D_L30_001DDAC4 * (fabs_asm(*(f32 *)(D_001A4BE0 + 0x84) - D_L30_001E2240[1]) - D_L30_001DDABC);
    func_L30_0034CDC0(&bounds[0], &bounds[1], &bounds[2], &bounds[3], 1.0f);
    view_width = bounds[1] - bounds[0];
    bounds[0] -= view_width;
    bounds[1] += view_width;
    bounds[2] = (bounds[2] + bounds[3]) * 0.5f - D_L30_001DDB00 * (view_width * 1.5f);
    bounds[3] = (bounds[2] + bounds[3]) * 0.5f + D_L30_001DDB00 * (view_width * 1.5f);
    amount = *(f32 *)(vars + 0xD0);
    func_L24_00358F70((f32 *)&D_L30_00283E80, 1, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    func_L30_0034C460(&D_L30_00283E80, ((s32)(amount * amount * 128.0f) << 24) | 0x808080, -1, -1, -1);
    func_L30_0034C428(&D_L30_00283E80);
    D_L30_00283E80.f88 = (0x8000L << 24) | 0x44;
    D_L30_00283E80.f78 = func_00389598(D_L30_001DDAC8);
    x0 = func_003C4088(bounds[0], D_L30_001E1440[0] - margin, amount);
    x1 = func_003C4088(bounds[1], D_L30_001E1440[0] + margin, amount);
    x2 = func_003C4088(bounds[2], D_L30_001E1440[2] - D_L30_001DDB00 * margin, amount);
    x3 = func_003C4088(bounds[3], D_L30_001E1440[2] + D_L30_001DDB00 * margin, amount);
    func_L24_00358F70((f32 *)&D_L30_00283E80, 0, x0, x1, x3, x2, D_L30_001E1440[1] - D_L30_001DDABC);
    func_003D2DA0(&D_L30_00283E80, 0, 0);
    func_L24_00358F70((f32 *)&backdrop_quad, 1, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    func_L30_0034C460(&backdrop_quad, 0x80808080, -1, -1, -1);
    func_L30_0034C428(&backdrop_quad);
    backdrop_quad.f88 = (0x8000L << 24) | 0x4A;
    backdrop_quad.f78 = func_00389598(0x16);
    func_003A9440(0x47, 0x31001);
    func_L24_00358F70((f32 *)&backdrop_quad, 0, bounds[0], bounds[1], bounds[3], bounds[2], D_L30_001E1440[1] - D_L30_001DDABC);
    func_003D2DA0(&backdrop_quad, 0, 0);
    func_L30_0034C460(&D_L30_00283E80, 0x80808080, -1, -1, -1);
    D_L30_00283E80.f78 = func_00389598(D_L30_001DDACC);
    func_003D2DA0(&D_L30_00283E80, 0, 0);
    func_L30_0034C460(&backdrop_quad, 0x80000000, -1, -1, -1);
    backdrop_quad.f88 = (0x8000L << 24) | 0x54;
    func_003A9440(0x47, 0x53001);
    func_003D2DA0(&backdrop_quad, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L30_00358A18 */

/* localdecomp:start func_L30_00358DA8 */
typedef struct {
    f32 x, y, z, w;
} V_00358DA8;

__asm__(".extern D_L30_001DDAD0, 4");
__asm__(".extern D_L30_001DDB04, 4");
__asm__(".extern D_L30_001DDAC0, 4");
__asm__(".extern D_L30_001DDACC, 4");
extern s32 D_L30_001DDAD0;
extern f32 D_L30_001DDB04;
extern f32 D_L30_001DDAC0;
extern s32 D_L30_001DDACC;

/* Draw callback for the start of a vid-comic level: an iris that opens from the middle of the
   screen as the countdown at pvars +0x13C runs out. */
void func_L30_00358DA8(u8 *controller) {
    Q_00358A18 backdrop_quad;
    V_00358DA8 bounds;
    f32 progress;
    f32 center_x, center_z, size;
    Q_00358A18 *mask_quad;
    u8 *hero;

    progress = 1.0f - (f32)*(s32 *)(*(u8 **)(controller + 0x68) + 0x13C) / (f32)D_L30_001DDAD0;
    func_L30_0034CDC0(&bounds.x, &bounds.y, &bounds.z, &bounds.w, 1.5f);
    size = D_L30_001DDB04 * (bounds.y - bounds.x) * progress;
    center_x = (bounds.x + bounds.y) * 0.5f;
    center_z = (bounds.z + bounds.w) * 0.5f;
    func_L24_00358F70((f32 *)&backdrop_quad, 1, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    func_L30_0034C460(&backdrop_quad, 0x80808080, -1, -1, -1);
    func_L30_0034C428(&backdrop_quad);
    backdrop_quad.f88 = 0x800000004AL;
    backdrop_quad.f78 = func_00389598(0x16);
    func_003A9440(0x47, 0x31001);
    hero = D_001A4BE0;
    func_L24_00358F70((f32 *)&backdrop_quad, 0, bounds.x, bounds.y, bounds.w, bounds.z, *(f32 *)(hero + 0x84) - D_L30_001DDAC0);
    func_003D2DA0(&backdrop_quad, 0, 0);
    mask_quad = &D_L30_00283E80;
    func_L30_0034C428(mask_quad);
    func_L24_00358F70((f32 *)mask_quad, 1, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    func_L24_00358F70((f32 *)mask_quad, 0, center_x - size * 0.5f, center_x + size * 0.5f, center_z + size * 0.5f, center_z - size * 0.5f, *(f32 *)(hero + 0x84) - D_L30_001DDAC0);
    func_L30_0034C460(mask_quad, 0x80808080, -1, -1, -1);
    mask_quad->f88 = 0x8000000044L;
    mask_quad->f78 = func_00389598(D_L30_001DDACC);
    func_003D2DA0(mask_quad, 0, 0);
    func_L30_0034C460(&backdrop_quad, 0x80000000, -1, -1, -1);
    backdrop_quad.f88 = 0x8000000054L;
    func_003A9440(0x47, 0x53001);
    func_003D2DA0(&backdrop_quad, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L30_00358DA8 */
