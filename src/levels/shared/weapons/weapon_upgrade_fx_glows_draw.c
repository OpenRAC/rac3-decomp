#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_upgrade_fx_glows_draw.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} G391938A;
typedef struct {
    u8 pad0[336];
    s16 unk150;
    s16 unk152;
} G391938B;
typedef struct {
    u8 pad0[36];
    s32 unk24;
} V391938;
typedef struct {
    u8 pad0[104];
    V391938 *pVars;
} M391938;
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    f32 f[4];
} V_003919E0;
typedef struct { u8 pad0[48]; s32 id; u8 pad1[28]; } ExplosionEmitterEntry;
typedef struct {
    u8 pad0[52];
    f32 f34;
    u8 pad38[72 - 56];
    f32 f48;
    u8 pad4C[96 - 76];
    s32 w60;
    u8 pad64[104 - 100];
    s32 w68;
    u8 pad6C[112 - 108];
    s32 w70;
    u8 pad74[124 - 116];
    s32 w7C;
} S_393258;

/* localdecomp:start func_L01_00391EC8 */
#include "vu0.h"
typedef int Q_00391EC8 __attribute__((mode(TI)));
typedef struct {
    Q_00391EC8 pos, vel;
    f32 inner_size, outer_size, spin_step, angle;
    s32 start_alpha, alpha, color, life, start_life;
    u8 *owner;
    s32 f48, f4C;
} WeaponUpgradeGlow;
extern WeaponUpgradeGlow weapon_upgrade_glows[];
__asm__(".extern D_L01_001DDFF4, 4");
extern s32 weapon_upgrade_glow_texture;
extern void billboard_l01_draw(void *, f32, s32, s32, f32, s32, s32, f32);
/* Draws every glow owned by owner, at its offset from the owner's position, as two camera-facing
   quads: a white one and a half-opacity colored one. */
void weapon_upgrade_fx_glows_draw(u8 *owner) {
    WeaponUpgradeGlow *glow = weapon_upgrade_glows;
    while (1) {
        if (glow->owner == owner) {
            vu0_v4 pos;
            vec_add_ab(&pos, &glow->pos, owner + 0x10);
            billboard_l01_draw(&pos, glow->inner_size, 0x7F7F7F, glow->alpha, glow->angle, weapon_upgrade_glow_texture, 2, 0.001f);
            billboard_l01_draw(&pos, glow->outer_size, glow->color, glow->alpha >> 1, glow->angle, weapon_upgrade_glow_texture, 2, 0.001f);
        }
        glow++;
        if ((s32)glow >= (s32)(weapon_upgrade_glows + 128)) break;
    }
}
/* localdecomp:end func_L01_00391EC8 */
