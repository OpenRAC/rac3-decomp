#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct { u8 pad[288]; u8 sub[4020 - 288]; f32 f; } S630;

typedef struct { u8 pad0[0xFB0]; f32 f0FB0; u8 pad1[0x2468 - 0xFB4]; f32 f2468; } HeroMoveSpeedView;

typedef struct {
    u8 pad0[0x474];
    s32 mode;
    s32 kind;
    u8 pad1[0x142F - 0x47C];
    u8 alternate;
    u8 pad2[0x1A07 - 0x1430];
    u8 special;
    u8 pad3[0x2468 - 0x1A08];
    f32 speed;
} HeroTurnView;

/* declared by functions of L39_00632888.c, which this file was cut from */
extern void matrix_from_angles(Vec4 *, Vec4 *);
extern void vec4_transform(Vec4 *out, void *a, void *b);

/* declared by functions of L39_00632C48.c, which this file was cut from */
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 fast_atan2(f32 x, f32 y);

/* localdecomp:start func_L39_00633748 */
#include "vu0.h"
typedef struct HeroSlideNormal {
    f32 x, y, z, w;
} __attribute__((aligned(16))) HeroSlideNormal;

extern void func_0013D528(void *, void *);
extern void vec_scale(void *, void *, f32);

/* For an airborne hero near the ground and against a surface steeper than 50 degrees, removes
   the velocity heading into it and adds a little downward speed. */
void hero_slide_off_steep_mp(u8 *hero) {
    HeroSlideNormal normal;
    f32 amount;

    if (*(s16 *)(hero + 0x2DE) == 0) {
        return;
    }
    if (!(*(f32 *)(hero + 0x2AC) < 0.15f)) {
        return;
    }
    if (!(0.0f < *(f32 *)(hero + 0x148))) {
        return;
    }
    if (hero[0x216] == 0) {
        return;
    }
    if (!(0.0f < *(f32 *)(hero + 0x1C8))) {
        return;
    }
    amount = fast_atan2(*(f32 *)(hero + 0x1C8), vec_length_xy(hero + 0x1C0));
    if (0.87266463f <= amount) {
        *(u128_t *)&normal = *(u128_t *)(hero + 0x1C0);
        normal.z = 0.0f;
        func_0013D528(&normal, &normal);
        amount = -*(f32 *)(hero + 0x120) * normal.x - *(f32 *)(hero + 0x124) * normal.y;
        if (0.0f < amount) {
            vec_scale(&normal, &normal, amount);
            vec_add_ab(hero + 0x120, hero + 0x120, &normal);
            *(f32 *)(hero + 0x128) = *(f32 *)(hero + 0x128) - 0.0432f;
        }
    }
}
/* localdecomp:end func_L39_00633748 */
