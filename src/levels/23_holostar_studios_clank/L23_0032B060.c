#include "common.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef int u128_t __attribute__((mode(TI)));

typedef struct { u8 pad0[0x18]; u8 *target; } S_1E8780;
typedef struct { u8 pad0[0x18]; u8 kind; u8 b19; s16 source_class; u8 pad1C[0x14]; } Hit_32B190;

/* localdecomp:start func_L23_0032B060 */
extern u8 *func_003C24B0(s32, s32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);

/* Spawns a projectile moby (class 0xF5D) at pos with velocity dir, the damage read from arg and
   the given scale, oriented along its flight and the local up direction. Returns the moby or 0. */
u8 *func_L23_0032B060(V4 *pos, V4 *dir, f32 *damage, f32 scale)
{
    V4 up;
    V4 fwd;
    u8 *moby;
    u8 *vars;

    func_003C5180(pos, &up, 1);
    moby = func_003C24B0(0xF5D, 0x80);
    if (moby != 0) {
        vars = *(u8 **)(moby + 0x68);
        *(f32 *)(vars + 0x1C) = *damage;
        *(s32 *)(vars + 0x10) = 0x43;
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x20] = 0;
        *(V4 *)(moby + 0x10) = *pos;
        *(V4 *)vars = *dir;
        *(s32 *)(vars + 0x18) = 0;
        *(s32 *)(vars + 0x14) = 0;
        func_0038CF68(&fwd, dir, 1.0f);
        *(f32 *)(moby + 0x2C) = scale;
        *(V4 *)(moby + 0xC0) = fwd;
        func_0038CE90(moby + 0xD0, moby + 0xC0, &up);
        func_0038CF68(moby + 0xD0, moby + 0xD0, 1.0f);
        func_0038CE90(moby + 0xE0, moby + 0xD0, moby + 0xC0);
        *(f32 *)(moby + 0xCC) = *(f32 *)(moby + 0xDC) = *(f32 *)(moby + 0xEC) = 0.0f;
    }
    return moby;
}
/* localdecomp:end func_L23_0032B060 */

/* localdecomp:start func_L23_0032B190 */
extern S_1E8780 D_L23_001E8780;
__asm__(".extern D_L23_001E8780, 16");
extern s32 D_001A71A0[];
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446978(void *, void *);
void func_L23_0032B570(u8 *a0, s32 a1, s32 a2, f32 scale);

/* Projectile hit test for the segment from the given point to the moby's position, once it has
   travelled at least 1 unit. On hitting a moby (three classes are ignored, and so is the hero
   when the damage is 50 or more) it queues the damage, explodes and moves to state 2. */
void func_L23_0032B190(u8 *moby, void *from)
{
    u8 *vars = *(u8 **)(moby + 0x68);
    V4 dir;
    Hit_32B190 hit;
    V4 pos;
    u8 *target;

    if (*(f32 *)(vars + 0x18) < 1.0f)
        return;
    if (func_003D3CB0(from, moby + 0x10, 0, moby, 0) == 0)
        return;
    target = D_L23_001E8780.target;
    if (target == 0)
        return;
    if (*(s16 *)(target + 0xAA) == 0x1B6A || *(s16 *)(target + 0xAA) == 0x1BD9 || *(s16 *)(target + 0xAA) == 0x1BC7)
        return;
    if ((s32)target == D_001A71A0[0] && 50.0f <= *(f32 *)(vars + 0x1C))
        return;
    if (50.0f <= *(f32 *)(vars + 0x1C))
        *(f32 *)(vars + 0x1C) = 50.1f;
    func_0038CF68(&dir, vars, 1.0f);
    func_L01_00446760(&hit, moby, 0x10B0003, *(f32 *)(vars + 0x1C), &dir);
    hit.kind = 5;
    hit.source_class = *(s16 *)(moby + 0xAA);
    hit.b19 = 3;
    func_L01_00446978(D_L23_001E8780.target, &hit);
    func_L23_0032B570(moby + 0x10, 10, 1, *(f32 *)(moby + 0x2C));
    if (D_L23_001E8780.target == 0) {
        pos = *(V4 *)(moby + 0x10);
        func_L23_0032B570((u8 *)&pos, 15, 0, *(f32 *)(moby + 0x2C));
    }
    moby[0x20] = 2;
}
/* localdecomp:end func_L23_0032B190 */

/* localdecomp:start func_L23_0032B328 */
extern u32 D_L23_001DCB70;
__asm__(".extern D_L23_001DCB70, 4");
extern u32 D_L23_001DCB74;
__asm__(".extern D_L23_001DCB74, 4");
extern u32 D_L23_001DCB78;
__asm__(".extern D_L23_001DCB78, 4");
extern u32 D_L23_001DCB7C;
__asm__(".extern D_L23_001DCB7C, 4");
extern s32 D_L23_001DCB80;
__asm__(".extern D_L23_001DCB80, 4");
extern u32 D_L23_001DCB84;
__asm__(".extern D_L23_001DCB84, 4");
extern s32 D_L23_001DCB88;
__asm__(".extern D_L23_001DCB88, 4");
extern u32 D_L23_001DCB8C;
__asm__(".extern D_L23_001DCB8C, 4");
extern s32 D_L23_001DCB90;
__asm__(".extern D_L23_001DCB90, 4");
extern float D_L23_001DCB94;
__asm__(".extern D_L23_001DCB94, 4");
extern float func_0038CEA8(void *);
extern float func_00382538(void);
extern void func_003D9508(void *, s32, u32, s32, float, float, float);
extern void func_L01_0040A4A0(void *, void *, s32, u32, s32, s32, float, float, float);

/* Draw callback for the projectile: advances the trail's scroll phase and the distance
   travelled, draws three glows, and after 1 unit of travel three trail quads. */
void func_L23_0032B328(u8 *moby) {
    float zero_vec[4];
    u8 *vars = *(u8 **)(moby + 0x68);
    float scroll;
    float step_length;
    float glow_size;

    *(u128_t *)zero_vec = 0;
    zero_vec[3] = 1.0f;
    scroll = *(float *)(vars + 0x14) - 0.1f;
    *(float *)(vars + 0x14) = scroll;
    if (scroll <= -8.0f) {
        *(float *)(vars + 0x14) = scroll + 8.0f;
    }
    step_length = func_0038CEA8(vars);
    glow_size = D_L23_001DCB94 * 0.2f;
    *(float *)(vars + 0x18) = *(float *)(vars + 0x18) + step_length;
    glow_size = glow_size * *(float *)(moby + 0x2C);
    func_003D9508(moby + 0x10, 0x31, D_L23_001DCB70, 1, glow_size, 0.0f, func_00382538());
    func_003D9508(moby + 0x10, 0x31, D_L23_001DCB74, 1, D_L23_001DCB94 * 0.1f * *(float *)(moby + 0x2C), 0.0f, func_00382538());
    func_003D9508(moby + 0x10, 0x2F, D_L23_001DCB78, 1, D_L23_001DCB94 * 0.05f * *(float *)(moby + 0x2C), 0.0f, func_00382538());
    if (*(float *)(vars + 0x18) > 1.0f) {
        func_L01_0040A4A0(moby, zero_vec, 1, D_L23_001DCB7C, D_L23_001DCB80, 0x17, D_L23_001DCB94 * 0.02f * *(float *)(moby + 0x2C),
                          D_L23_001DCB94 * 0.4f, *(float *)(vars + 0x14));
        func_L01_0040A4A0(moby, zero_vec, 1, D_L23_001DCB84, D_L23_001DCB88, 0x17, D_L23_001DCB94 * 0.07f * *(float *)(moby + 0x2C),
                          D_L23_001DCB94 * 0.4f, *(float *)(vars + 0x14));
        func_L01_0040A4A0(moby, zero_vec, 1, D_L23_001DCB8C, D_L23_001DCB90, 0x17, D_L23_001DCB94 * 0.07f * *(float *)(moby + 0x2C),
                          D_L23_001DCB94 * 0.4f, *(float *)(vars + 0x14));
    }
}
/* localdecomp:end func_L23_0032B328 */

/* localdecomp:start func_L23_0032B570 */
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Spawns the projectile's small explosion at a point, with a random size between 0.8 and 1.2
   times scale. The second and third arguments are not used. */
void func_L23_0032B570(u8 *position, s32 unused_count, s32 unused_flag, f32 scale) {
    func_L01_003303B8(position, 0, 1, 4, 1, 4, 0, 0, func_003824E0(0.8f, 1.2f) * scale, 0.0f, 0.0f, 0.0f,
                      0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0x63F7, 0x402FFF, 0x20FF, 0x2FFF, 0x3024FF, 0x7F60A0FF, 0x680000FF, 0x3064FF, 1);
}
/* localdecomp:end func_L23_0032B570 */
