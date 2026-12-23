#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003AF1D0 (src/levels/shared/L19_003AF1D0.c): 0.0004 -> 0.000277778; 33 -> 40 */
/* localdecomp:start func_L19_003AD580 */
typedef struct V4_003AF1D0 {
    f32 x, y, z, w;
} V4_003AF1D0;
typedef struct ClankThrowShot {
    u8 pad0[0x2C];
    f32 f2C;
} ClankThrowShot;
typedef struct HeroClankThrowView {
    u8 pad0[0x98];
    f32 f98;
    u8 pad9C[0x1A30 - 0x9C];
    V4_003AF1D0 v1A30;
    V4_003AF1D0 v1A40;
    ClankThrowShot *eff1A50;
    s32 w1A54;
    u8 pad1A58[4];
    f32 f1A5C;
    s32 w1A60;
    u8 pad1A64[0x25C0 - 0x1A64];
    void *w25C0;
    s32 w25C4;
    u8 pad25C8[4];
    s32 w25CC;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 b25E4;
} HeroClankThrowView;
extern HeroClankThrowView hero_us;
extern f32 clank_throw_max_elevation_us;
__asm__(".extern D_L19_001DE608, 4");
extern f32 clank_throw_elevation_us;
__asm__(".extern D_L19_001DE60C, 4");
extern f32 clank_throw_speed_us;
__asm__(".extern D_L19_001DE610, 4");
extern f32 clank_throw_gravity_us;
__asm__(".extern D_L19_001DE614, 16");
extern f32 D_L19_001E2098_003AD580[];
__asm__(".extern D_L19_001E2098_003AD580, 16");
extern f32 D_L19_001E2114_003AD580[];
__asm__(".extern D_L19_001E2114_003AD580, 16");
extern u8 *hero_pad_us;
extern void hero_point_local(void *, s32, f32, f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 throw_landing_find_us(f32, void *, void *, void *, void *, void *, s32, s32);
extern s32 func_00388398(void *);
extern s32 hero_play_sound(s32, s32);
extern void hero_change_state_thran_us(s32, s32);
extern void moby_reenter_state(void *);
extern ClankThrowShot *clank_throw_spawn_us(void *, void *, void *);

void clank_throw_update_us(void) {
    V4_003AF1D0 va;
    V4_003AF1D0 vb;
    V4_003AF1D0 vc;
    f32 yaw;
    f32 pitch;
    f32 roll;
    f32 scale;
    ClankThrowShot *eff;
    s32 k;

    if (hero_us.b25E4 == 1) {
        scale = clank_throw_gravity_us * 0.000277777785f;
        yaw = clank_throw_elevation_us;
        pitch = hero_us.f98;
        roll = clank_throw_speed_us;
        if (hero_us.f1A5C != 0.0f) {
            yaw = hero_us.f1A5C;
        }
        hero_point_local(&va, 1, 0.4f, -0.2f, 0.45f);
        if (hero_us.w25C4 == 1) {
            f32 lim;

            pitch = D_L19_001E2098_003AD580[0];
            yaw = func_00389380(-D_L19_001E2114_003AD580[0], yaw);
            yaw = func_00389380(yaw, 0.32f);
            lim = clank_throw_max_elevation_us;
            if (lim < yaw) {
                yaw = lim;
            }
            if (yaw < -lim) {
                yaw = -lim;
            }
        }
        func_0037E4B8(&vb, roll, pitch, yaw);
        throw_landing_find_us(scale, &va, &vb, &hero_us.v1A30, &hero_us.v1A40, hero_us.w25C0, 0, (s32)&vc);
        hero_us.w1A54 = 1;
        k = hero_us.w25CC;
        if (k == 0 || k == 4 || k == 1) {
            if (func_00388398(&hero_us.w1A60) != 0 && (*(s32 *)(hero_pad_us + 0x1A4) & 0x28) != 0) {
                hero_play_sound(0x19, 0);
                if (hero_us.w25C4 != 1 && hero_us.w25C4 != 0x1D && hero_us.w25CC != 4) {
                    hero_change_state_thran_us(0x4F, 1);
                }
                if (hero_us.eff1A50 != 0) {
                    moby_reenter_state(hero_us.eff1A50);
                    hero_us.eff1A50 = 0;
                }
                hero_us.w1A60 = 0x28;
                eff = clank_throw_spawn_us(hero_us.w25C0, &va, &vb);
                hero_us.eff1A50 = eff;
                eff->f2C = eff->f2C * 1.7f;
            }
        }
    }
}
/* localdecomp:end func_L19_003AD580 */
